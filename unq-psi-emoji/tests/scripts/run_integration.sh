#!/usr/bin/env bash
# 中文：端到端集成测试脚本
# 职责：
# 1) 启动 3 个 server 实例并写入日志；
# 2) 运行 client 查询并将输出写入日志；
# 3) 校验输出包含预期文案；
# 4) 安全清理后台进程。

set -euo pipefail

LOG_DIR="${PWD}/logs"
mkdir -p "${LOG_DIR}"

S0_IP=127.0.0.1; S0_PORT=19000
S1_IP=127.0.0.1; S1_PORT=19001
S2_IP=127.0.0.1; S2_PORT=19002

# 启动服务器到后台
./server/server 0 ${S0_IP} ${S0_PORT} >"${LOG_DIR}/server0.log" 2>&1 & PID0=$!
./server/server 1 ${S1_IP} ${S1_PORT} >"${LOG_DIR}/server1.log" 2>&1 & PID1=$!
./server/server 2 ${S2_IP} ${S2_PORT} >"${LOG_DIR}/server2.log" 2>&1 & PID2=$!

cleanup() {
  set +e
  kill ${PID0} ${PID1} ${PID2} 2>/dev/null || true
  wait ${PID0} ${PID1} ${PID2} 2>/dev/null || true
}
trap cleanup EXIT

wait_port() {
  local ip=$1; local port=$2
  for i in {1..50}; do
    (exec 3<>/dev/tcp/${ip}/${port}) >/dev/null 2>&1 && { exec 3>&-; return 0; }
    sleep 0.1
  done
  echo "等待端口 ${ip}:${port} 超时" >&2
  return 1
}

wait_port ${S0_IP} ${S0_PORT}
wait_port ${S1_IP} ${S1_PORT}
wait_port ${S2_IP} ${S2_PORT}

# 运行客户端并收集日志（stdout 与内部日志分离，避免重复匹配）
./client/client \
  ${S0_IP}:${S0_PORT},${S1_IP}:${S1_PORT},${S2_IP}:${S2_PORT} \
  2 \
  "😀" "😎" "🔑" "🎉" | tee "${LOG_DIR}/client_stdout.log"

# 断言：至少包含 1 行结果，且包含“😎 出现在 ≥2 台服务器”
if ! grep -q "😎 出现在 ≥2 台服务器" "${LOG_DIR}/client_stdout.log"; then
  echo "[FAIL] 未发现预期输出：😎 出现在 ≥2 台服务器" >&2
  exit 1
fi

# 如果出现其他“出现在”行，确保数量为 1（只有 😎）
CNT=$(grep -c " 出现在 " "${LOG_DIR}/client_stdout.log" || true)
if [ "${CNT}" -ne 1 ]; then
  echo "[FAIL] 出现结果行数量异常：${CNT}" >&2
  exit 1
fi

echo "[OK] 集成测试通过，日志位于 ${LOG_DIR}" >&2
exit 0
