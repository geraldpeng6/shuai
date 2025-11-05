#!/usr/bin/env bash
# 中文：快速运行脚本 - 一键构建并运行演示

set -euo pipefail

# 颜色输出
GREEN='\033[0;32m'
BLUE='\033[0;34m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

echo -e "${BLUE}[INFO] 快速运行 Quorum-PSI 演示${NC}"

# 检查是否已构建
if [ ! -f "build/server/server" ] || [ ! -f "build/client/client" ]; then
    echo -e "${YELLOW}[WARN] 未找到可执行文件，开始构建...${NC}"
    cmake -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build -j
    echo -e "${GREEN}[OK] 构建完成${NC}"
else
    echo -e "${GREEN}[OK] 可执行文件已存在${NC}"
fi

# 运行演示
echo -e "\n${BLUE}[INFO] 运行 TOML 配置演示...${NC}"
./scripts/run_toml_demo.sh

echo -e "\n${GREEN}=== 完成 ===${NC}"
echo -e "${BLUE}日志位置:${NC} logs/"
echo -e "${BLUE}配置文件:${NC} config/"
echo -e "${BLUE}说明文档:${NC} README.md, AGENTS.md"
