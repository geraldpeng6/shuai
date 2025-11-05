#!/bin/bash
# 性能测试运行脚本
# 用于编译和运行Quorum PSI性能对比测试

set -e

echo "======================================"
echo "   Quorum PSI 性能对比测试脚本"
echo "======================================"

# 检查当前目录
SCRIPT_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )"
PROJECT_ROOT="$( cd "${SCRIPT_DIR}/../.." && pwd )"

echo "项目根目录: ${PROJECT_ROOT}"

# 切换到项目根目录
cd "${PROJECT_ROOT}"

# 1. 编译测试程序
echo ""
echo "步骤1: 编译性能测试程序..."
echo "----------------------------------------"

# 创建独立的编译目录
mkdir -p tests/benchmark/build
cd tests/benchmark/build

# 使用g++直接编译（不依赖CMake）
echo "正在编译 performance_comparison.cpp..."
g++ -std=c++17 -O3 -march=native -pthread \
    ../performance_comparison.cpp \
    -o performance_comparison

if [ $? -eq 0 ]; then
    echo "✅ 编译成功！"
else
    echo "❌ 编译失败！"
    exit 1
fi

# 2. 运行性能测试
echo ""
echo "步骤2: 运行性能测试..."
echo "----------------------------------------"

# 创建结果目录
mkdir -p ../benchmark_results

# 运行测试程序
echo "开始运行测试（可能需要几分钟）..."
./performance_comparison

# 3. 生成图表和报告
echo ""
echo "步骤3: 生成性能分析图表..."
echo "----------------------------------------"

# 检查Python环境
if command -v python3 &> /dev/null; then
    echo "检测到Python3，正在生成图表..."
    
    # 切换到benchmark目录
    cd ..
    
    # 安装必要的Python包（如果没有）
    echo "检查Python依赖..."
    python3 -c "import pandas" 2>/dev/null || {
        echo "安装 pandas..."
        pip3 install pandas --user
    }
    python3 -c "import matplotlib" 2>/dev/null || {
        echo "安装 matplotlib..."
        pip3 install matplotlib --user
    }
    python3 -c "import numpy" 2>/dev/null || {
        echo "安装 numpy..."
        pip3 install numpy --user
    }
    
    # 运行图表生成脚本
    python3 plot_results.py
    
    echo "✅ 图表生成完成！"
else
    echo "⚠️ 未检测到Python3，跳过图表生成"
    echo "   您可以手动运行: python3 plot_results.py"
fi

# 4. 显示结果摘要
echo ""
echo "======================================"
echo "   测试完成 - 结果摘要"
echo "======================================"

# 显示生成的文件
echo ""
echo "生成的文件:"
echo "----------------------------------------"
cd "${PROJECT_ROOT}/tests/benchmark"

if [ -d "benchmark_results" ]; then
    echo "📊 CSV数据文件:"
    ls -la benchmark_results/*.csv 2>/dev/null | awk '{print "   - " $NF}' || echo "   无CSV文件"
    
    echo ""
    echo "📈 图表文件:"
    ls -la benchmark_results/*.png 2>/dev/null | awk '{print "   - " $NF}' || echo "   无PNG文件"
    ls -la benchmark_results/*.pdf 2>/dev/null | awk '{print "   - " $NF}' || echo "   无PDF文件"
    
    echo ""
    echo "📄 其他文件:"
    ls -la benchmark_results/*.tex 2>/dev/null | awk '{print "   - " $NF}' || echo "   无LaTeX文件"
fi

# 显示简要性能对比
echo ""
echo "性能对比简要结果:"
echo "----------------------------------------"

if [ -f "benchmark_results/test1_varying_t.csv" ]; then
    echo "场景1 - 变化参与方数量t:"
    tail -n 1 benchmark_results/test1_varying_t.csv | awk -F',' '{
        printf "  最大t=%s时: Ours=%.1fms, CCS21=%.1fms, CCS24=%.1fms\n", $1, $2, $3, $4
    }'
fi

if [ -f "benchmark_results/test2_varying_n.csv" ]; then
    echo "场景2 - 变化数据集大小n:"
    tail -n 1 benchmark_results/test2_varying_n.csv | awk -F',' '{
        printf "  最大n=%s时: Ours=%.1fms, CCS21=%.1fms, CCS24=%.1fms\n", $1, $2, $3, $4
    }'
fi

if [ -f "benchmark_results/test3_varying_k.csv" ]; then
    echo "场景3 - 变化门限大小k:"
    tail -n 1 benchmark_results/test3_varying_k.csv | awk -F',' '{
        printf "  最大k=%s时: Ours=%.1fms, CCS21=%.1fms, CCS24=%.1fms\n", $1, $2, $3, $4
    }'
fi

echo ""
echo "======================================"
echo "✅ 所有测试完成！"
echo "结果文件位于: ${PROJECT_ROOT}/tests/benchmark/benchmark_results/"
echo "======================================"
