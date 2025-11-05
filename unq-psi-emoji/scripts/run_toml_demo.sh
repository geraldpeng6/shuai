#!/usr/bin/env bash
# 中文：使用 TOML 配置运行完整演示
# 职责：
# 1) 启动 3 个服务器（使用 TOML 配置）
# 2) 运行客户端查询（使用 TOML 配置）
# 3) 生成完整日志
# 4) 展示运行结果

set -euo pipefail

# 颜色输出
GREEN='\033[0;32m'
BLUE='\033[0;34m'
RED='\033[0;31m'
NC='\033[0m' # No Color

echo -e "${BLUE}[INFO] 清理旧日志...${NC}"
rm -rf logs
mkdir -p logs

echo -e "${BLUE}[INFO] 启动 5 个电商平台服务器...${NC}"
# 启动 5 个服务器实例（电商平台）
platforms=("淘宝" "京东" "拼多多" "苏宁" "唯品会")
for i in 0 1 2 3 4; do
    echo "  启动 ${platforms[$i]} 服务器 (端口 2000$i)..."
    ./build/server/server --config config/servers.toml --index $i &
    PIDS[$i]=$!
done

# 清理函数
cleanup() {
    echo -e "\n${BLUE}[INFO] 清理服务器进程...${NC}"
    for pid in ${PIDS[@]}; do
        kill $pid 2>/dev/null || true
    done
    wait ${PIDS[@]} 2>/dev/null || true
}
trap cleanup EXIT

# 等待服务器就绪
echo -e "${BLUE}[INFO] 等待服务器就绪...${NC}"
sleep 3

echo -e "${GREEN}[OK] 所有服务器已就绪${NC}"

# 运行客户端查询
echo -e "${BLUE}[INFO] 运行电商联盟黑名单检测...${NC}"
./build/client/client --config config/client.toml

echo -e "\n${GREEN}=== 黑名单检测完成 ===${NC}"
echo -e "${BLUE}[INFO] 查看日志文件:${NC}"
echo "  - logs/server-20000.log  # 淘宝服务器日志"
echo "  - logs/server-20001.log  # 京东服务器日志"
echo "  - logs/server-20002.log  # 拼多多服务器日志"
echo "  - logs/server-20003.log  # 苏宁服务器日志"
echo "  - logs/server-20004.log  # 唯品会服务器日志"
echo "  - logs/client.log        # 风险检测客户端日志"

echo -e "\n${BLUE}[INFO] 客户端日志预览:${NC}"
tail -n 20 logs/client.log

echo -e "\n${GREEN}[OK] 演示完成${NC}"
