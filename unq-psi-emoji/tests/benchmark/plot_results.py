#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
性能测试结果可视化脚本
用于生成Quorum PSI三个方案的性能对比图表
"""

import pandas as pd
import matplotlib.pyplot as plt
import numpy as np
import os
import sys

# 设置中文字体支持
plt.rcParams['font.sans-serif'] = ['Arial Unicode MS', 'SimHei', 'DejaVu Sans']
plt.rcParams['axes.unicode_minus'] = False

def plot_varying_t(csv_file='benchmark_results/test1_varying_t.csv'):
    """绘制参与方数量t变化的性能对比图"""
    if not os.path.exists(csv_file):
        print(f"警告：文件 {csv_file} 不存在，跳过该图表生成")
        return
    
    df = pd.read_csv(csv_file)
    
    plt.figure(figsize=(10, 6))
    
    # 绘制三个方案的曲线
    plt.plot(df['t'], df['Ours'], 'o-', label='Ours', linewidth=2, markersize=8)
    plt.plot(df['t'], df['CCS21'], 's-', label='CCS21', linewidth=2, markersize=8)
    plt.plot(df['t'], df['CCS24'], '^-', label='CCS24', linewidth=2, markersize=8)
    
    plt.xlabel('参与方数量 t', fontsize=12)
    plt.ylabel('计算时间 (ms)', fontsize=12)
    plt.title('计算开销 vs 参与方数量 (n=2^20, k=0.9t)', fontsize=14)
    plt.legend(fontsize=11)
    plt.grid(True, alpha=0.3)
    
    # 设置y轴为对数刻度（如果数据范围较大）
    if df[['Ours', 'CCS21', 'CCS24']].max().max() / df[['Ours', 'CCS21', 'CCS24']].min().min() > 100:
        plt.yscale('log')
    
    plt.tight_layout()
    plt.savefig('benchmark_results/fig_varying_t.png', dpi=300, bbox_inches='tight')
    plt.savefig('benchmark_results/fig_varying_t.pdf', bbox_inches='tight')
    print("已生成图表: fig_varying_t.png/pdf")

def plot_varying_n(csv_file='benchmark_results/test2_varying_n.csv'):
    """绘制数据集大小n变化的性能对比图"""
    if not os.path.exists(csv_file):
        print(f"警告：文件 {csv_file} 不存在，跳过该图表生成")
        return
    
    df = pd.read_csv(csv_file)
    
    plt.figure(figsize=(10, 6))
    
    # 计算2的幂次
    n_powers = [int(np.log2(n)) for n in df['n']]
    
    # 绘制三个方案的曲线
    plt.plot(n_powers, df['Ours'], 'o-', label='Ours', linewidth=2, markersize=8)
    plt.plot(n_powers, df['CCS21'], 's-', label='CCS21', linewidth=2, markersize=8)
    plt.plot(n_powers, df['CCS24'], '^-', label='CCS24', linewidth=2, markersize=8)
    
    plt.xlabel('数据集大小 (2^x)', fontsize=12)
    plt.ylabel('计算时间 (ms)', fontsize=12)
    plt.title('计算开销 vs 数据集大小 (t=20, k=18)', fontsize=14)
    plt.legend(fontsize=11)
    plt.grid(True, alpha=0.3)
    
    # 设置x轴刻度
    plt.xticks(n_powers, [f'2^{p}' for p in n_powers])
    
    # 设置y轴为对数刻度
    plt.yscale('log')
    
    plt.tight_layout()
    plt.savefig('benchmark_results/fig_varying_n.png', dpi=300, bbox_inches='tight')
    plt.savefig('benchmark_results/fig_varying_n.pdf', bbox_inches='tight')
    print("已生成图表: fig_varying_n.png/pdf")

def plot_varying_k(csv_file='benchmark_results/test3_varying_k.csv'):
    """绘制门限大小k变化的性能对比图"""
    if not os.path.exists(csv_file):
        print(f"警告：文件 {csv_file} 不存在，跳过该图表生成")
        return
    
    df = pd.read_csv(csv_file)
    
    plt.figure(figsize=(10, 6))
    
    # 绘制三个方案的曲线
    plt.plot(df['k'], df['Ours'], 'o-', label='Ours', linewidth=2, markersize=8)
    plt.plot(df['k'], df['CCS21'], 's-', label='CCS21', linewidth=2, markersize=8)
    plt.plot(df['k'], df['CCS24'], '^-', label='CCS24', linewidth=2, markersize=8)
    
    plt.xlabel('门限大小 k', fontsize=12)
    plt.ylabel('计算时间 (ms)', fontsize=12)
    plt.title('计算开销 vs 门限大小 (t=20, n=2^20)', fontsize=14)
    plt.legend(fontsize=11)
    plt.grid(True, alpha=0.3)
    
    plt.tight_layout()
    plt.savefig('benchmark_results/fig_varying_k.png', dpi=300, bbox_inches='tight')
    plt.savefig('benchmark_results/fig_varying_k.pdf', bbox_inches='tight')
    print("已生成图表: fig_varying_k.png/pdf")

def plot_varying_k_large(csv_file='benchmark_results/test3_varying_k_large.csv'):
    """绘制大规模门限大小k变化的性能对比图"""
    if not os.path.exists(csv_file):
        print(f"警告：文件 {csv_file} 不存在，跳过该图表生成")
        return
    
    df = pd.read_csv(csv_file)
    
    plt.figure(figsize=(10, 6))
    
    # 绘制三个方案的曲线
    plt.plot(df['k'], df['Ours'], 'o-', label='Ours', linewidth=2, markersize=8)
    plt.plot(df['k'], df['CCS21'], 's-', label='CCS21', linewidth=2, markersize=8)
    plt.plot(df['k'], df['CCS24'], '^-', label='CCS24', linewidth=2, markersize=8)
    
    plt.xlabel('门限大小 k', fontsize=12)
    plt.ylabel('计算时间 (ms)', fontsize=12)
    plt.title('计算开销 vs 门限大小 (大规模: t=40, n=2^20)', fontsize=14)
    plt.legend(fontsize=11)
    plt.grid(True, alpha=0.3)
    
    plt.tight_layout()
    plt.savefig('benchmark_results/fig_varying_k_large.png', dpi=300, bbox_inches='tight')
    plt.savefig('benchmark_results/fig_varying_k_large.pdf', bbox_inches='tight')
    print("已生成图表: fig_varying_k_large.png/pdf")

def generate_comparison_table():
    """生成性能对比表格"""
    print("\n========== 性能对比分析报告 ==========\n")
    
    # 分析参与方数量t的敏感度
    if os.path.exists('benchmark_results/test1_varying_t.csv'):
        df_t = pd.read_csv('benchmark_results/test1_varying_t.csv')
        print("1. 参与方数量t敏感度分析:")
        for scheme in ['Ours', 'CCS21', 'CCS24']:
            times = df_t[scheme].values
            growth_rate = (times[-1] / times[0]) ** (1/(len(times)-1)) - 1
            print(f"   {scheme}: 平均增长率 {growth_rate*100:.1f}%")
        print()
    
    # 分析数据集大小n的敏感度
    if os.path.exists('benchmark_results/test2_varying_n.csv'):
        df_n = pd.read_csv('benchmark_results/test2_varying_n.csv')
        print("2. 数据集大小n敏感度分析:")
        for scheme in ['Ours', 'CCS21', 'CCS24']:
            times = df_n[scheme].values
            # 计算复杂度（假设为O(n^α)）
            n_values = df_n['n'].values
            log_n = np.log(n_values)
            log_t = np.log(times)
            alpha = np.polyfit(log_n, log_t, 1)[0]
            print(f"   {scheme}: 复杂度约为 O(n^{alpha:.2f})")
        print()
    
    # 分析门限大小k的敏感度
    if os.path.exists('benchmark_results/test3_varying_k.csv'):
        df_k = pd.read_csv('benchmark_results/test3_varying_k.csv')
        print("3. 门限大小k敏感度分析:")
        for scheme in ['Ours', 'CCS21', 'CCS24']:
            times = df_k[scheme].values
            # 计算线性相关系数
            k_values = df_k['k'].values
            correlation = np.corrcoef(k_values, times)[0, 1]
            print(f"   {scheme}: 线性相关系数 {correlation:.3f}")
        print()
    
    # 生成性能对比总结
    print("4. 性能对比总结:")
    schemes_performance = []
    
    for csv_file in ['benchmark_results/test1_varying_t.csv', 
                     'benchmark_results/test2_varying_n.csv',
                     'benchmark_results/test3_varying_k.csv']:
        if os.path.exists(csv_file):
            df = pd.read_csv(csv_file)
            for scheme in ['Ours', 'CCS21', 'CCS24']:
                avg_time = df[scheme].mean()
                schemes_performance.append((scheme, avg_time))
    
    if schemes_performance:
        # 计算每个方案的平均性能
        scheme_avg = {}
        for scheme, time in schemes_performance:
            if scheme not in scheme_avg:
                scheme_avg[scheme] = []
            scheme_avg[scheme].append(time)
        
        # 排序并输出
        sorted_schemes = sorted([(s, np.mean(times)) for s, times in scheme_avg.items()], 
                              key=lambda x: x[1])
        
        print("   整体性能排名（从优到劣）:")
        for i, (scheme, avg) in enumerate(sorted_schemes, 1):
            print(f"   {i}. {scheme}: 平均时间 {avg:.2f} ms")
        
        # 计算相对性能
        best_time = sorted_schemes[0][1]
        print("\n   相对性能比较（以最优方案为基准）:")
        for scheme, avg in sorted_schemes:
            ratio = avg / best_time
            print(f"   {scheme}: {ratio:.2f}x")

def generate_latex_table():
    """生成LaTeX格式的表格"""
    print("\n========== LaTeX表格代码 ==========\n")
    
    # 生成测试结果表格
    latex_code = r"""
\begin{table}[htbp]
\centering
\caption{Quorum PSI方案性能对比结果}
\label{tab:performance}
\begin{tabular}{|c|c|c|c|c|}
\hline
\multirow{2}{*}{测试场景} & \multirow{2}{*}{参数设置} & \multicolumn{3}{c|}{计算时间 (ms)} \\
\cline{3-5}
 & & Ours & CCS21 & CCS24 \\
\hline
"""
    
    # 添加测试场景1的数据
    if os.path.exists('benchmark_results/test1_varying_t.csv'):
        df = pd.read_csv('benchmark_results/test1_varying_t.csv')
        latex_code += f"变化$t$ & $n=2^{{20}}, k=0.9t$ & {df['Ours'].mean():.1f} & {df['CCS21'].mean():.1f} & {df['CCS24'].mean():.1f} \\\\\n"
    
    # 添加测试场景2的数据
    if os.path.exists('benchmark_results/test2_varying_n.csv'):
        df = pd.read_csv('benchmark_results/test2_varying_n.csv')
        latex_code += f"变化$n$ & $t=20, k=18$ & {df['Ours'].mean():.1f} & {df['CCS21'].mean():.1f} & {df['CCS24'].mean():.1f} \\\\\n"
    
    # 添加测试场景3的数据
    if os.path.exists('benchmark_results/test3_varying_k.csv'):
        df = pd.read_csv('benchmark_results/test3_varying_k.csv')
        latex_code += f"变化$k$ & $t=20, n=2^{{20}}$ & {df['Ours'].mean():.1f} & {df['CCS21'].mean():.1f} & {df['CCS24'].mean():.1f} \\\\\n"
    
    latex_code += r"""
\hline
\end{tabular}
\end{table}
"""
    
    print(latex_code)
    
    # 保存到文件
    with open('benchmark_results/latex_table.tex', 'w') as f:
        f.write(latex_code)
    print("\nLaTeX代码已保存到: benchmark_results/latex_table.tex")

def main():
    """主函数"""
    print("开始生成性能测试图表...")
    
    # 确保输出目录存在
    os.makedirs('benchmark_results', exist_ok=True)
    
    # 生成所有图表
    plot_varying_t()
    plot_varying_n()
    plot_varying_k()
    plot_varying_k_large()
    
    # 生成分析报告
    generate_comparison_table()
    
    # 生成LaTeX表格
    generate_latex_table()
    
    print("\n所有图表和报告生成完成！")
    print("图表文件位于: benchmark_results/")

if __name__ == "__main__":
    main()
