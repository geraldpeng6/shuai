# Quorum PSI 性能对比测试框架

## 概述

本测试框架用于对比分析三个 Quorum PSI 方案（Ours、CCS21、CCS24）在不同参数配置下的计算开销。测试采用控制变量法，分别研究参与方数量 t、数据集大小 n、门限大小 k 对性能的影响。

## 文件结构

```
benchmark/
├── performance_comparison.cpp   # 主测试程序（C++）
├── plot_results.py              # 结果可视化脚本（Python）
├── run_benchmark.sh             # 一键运行脚本
├── README.md                    # 本文档
└── benchmark_results/           # 测试结果目录（自动生成）
    ├── test1_varying_t.csv      # 场景1数据
    ├── test2_varying_n.csv      # 场景2数据
    ├── test3_varying_k.csv      # 场景3数据
    ├── fig_varying_t.png        # 场景1图表
    ├── fig_varying_n.png        # 场景2图表
    ├── fig_varying_k.png        # 场景3图表
    └── latex_table.tex          # LaTeX表格代码
```

## 测试场景

### 场景1：变化参与方数量 t
- **固定参数**：n = 2^20, k = 0.9t
- **变化范围**：t = {10, 15, 20, 25, 30, 35, 40}
- **研究目标**：评估方案对参与方数量增长的可扩展性

### 场景2：变化数据集大小 n
- **固定参数**：t = 20, k = 18
- **变化范围**：n = {2^10, 2^11, ..., 2^20}
- **研究目标**：分析方案的计算复杂度与数据规模的关系

### 场景3：变化门限大小 k
- **固定参数**：t = 20, n = 2^20
- **变化范围**：k = {3, 5, 7, 9, 11, 13, 15, 17}
- **研究目标**：考察门限参数对性能的影响

### 备选场景：大规模门限测试
- **固定参数**：t = 40, n = 2^20
- **变化范围**：k = {4, 8, 12, 16, 20, 24, 28, 32, 36}
- **研究目标**：评估大规模场景下的性能表现

## 快速开始

### 方法一：使用一键脚本（推荐）

```bash
cd tests/benchmark
chmod +x run_benchmark.sh
./run_benchmark.sh
```

脚本将自动完成：
1. 编译 C++ 测试程序
2. 运行所有测试场景
3. 生成 CSV 数据文件
4. 创建性能对比图表（需要 Python3）
5. 输出分析报告

### 方法二：手动运行

#### 1. 编译测试程序

```bash
cd tests/benchmark
mkdir -p build
cd build
g++ -std=c++17 -O3 -march=native -pthread ../performance_comparison.cpp -o performance_comparison
```

#### 2. 运行性能测试

```bash
./performance_comparison
```

程序会提示是否运行大规模备选测试，根据需要选择 y 或 n。

#### 3. 生成图表（可选）

需要 Python3 和以下包：
- pandas
- matplotlib
- numpy

安装依赖：
```bash
pip3 install pandas matplotlib numpy
```

生成图表：
```bash
cd tests/benchmark
python3 plot_results.py
```

## 输出说明

### CSV 数据文件
每个测试场景生成一个 CSV 文件，格式如下：
```csv
参数名,Ours,CCS21,CCS24
10,12.345,23.456,18.789
15,18.234,35.678,27.345
...
```

### 图表文件
- **PNG 格式**：适合论文插图
- **PDF 格式**：矢量图，适合高质量打印
- 每个图表展示三个方案的性能曲线对比

### 分析报告
自动生成的报告包含：
1. 参数敏感度分析
2. 复杂度估算
3. 性能排名
4. LaTeX 表格代码

## 方案实现说明

### Ours 方案
- **Phase 1**：布谷鸟哈希构建 - O(n)
- **Phase 2**：同态加密计算 - O(tn)
- **Phase 3**：阈值比较 - O(tk)

### CCS21 方案
- **Phase 1**：OPRF 计算 - O(tn)
- **Phase 2**：多项式插值 - O(t²n)
- **Phase 3**：安全聚合 - O(tk)

### CCS24 方案
- **Phase 1**：改进的 OPRF - O(tn)
- **Phase 2**：优化编码 - O(tn log t)
- **Phase 3**：批量验证 - O(tk)

## 性能优化建议

1. **编译优化**：使用 `-O3 -march=native` 启用最高级别优化
2. **多次运行**：每个测试点运行 3 次取平均值，减少误差
3. **单线程测试**：确保公平对比，所有方案均在单线程环境下运行
4. **内存预分配**：使用 `reserve()` 预分配向量空间，减少动态分配开销

## 扩展方案

如需添加新的对比方案：

1. 继承 `QuorumPSIScheme` 基类
2. 实现 `get_name()`、`setup()` 和 `compute()` 方法
3. 在 `BenchmarkRunner` 构造函数中添加新方案实例
4. 重新编译运行即可

示例：
```cpp
class NewScheme : public QuorumPSIScheme {
public:
    std::string get_name() const override { return "NewScheme"; }
    void setup(int t, int n, int k) override { /* ... */ }
    double compute() override { /* ... */ }
};

// 在 BenchmarkRunner 构造函数中添加：
schemes.push_back(std::make_unique<NewScheme>());
```

## 注意事项

1. **内存需求**：大规模测试（n=2^20）需要充足内存
2. **运行时间**：完整测试可能需要 5-10 分钟
3. **Python 依赖**：图表生成需要 matplotlib，确保正确安装
4. **结果稳定性**：建议在系统负载较低时运行测试

## 故障排除

### 问题：编译失败
- 检查 g++ 版本，需要支持 C++17
- 确保使用命令：`g++ -std=c++17 ...`

### 问题：Python 图表生成失败
- 安装缺失的包：`pip3 install pandas matplotlib numpy`
- 检查 Python 版本：需要 Python 3.6+

### 问题：性能数据异常
- 关闭其他占用 CPU 的程序
- 多运行几次取平均值
- 检查系统是否开启了节能模式

## 联系方式

如有问题或建议，请提交 Issue 或 Pull Request。
