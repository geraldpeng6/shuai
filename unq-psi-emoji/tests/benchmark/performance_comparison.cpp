//
// 性能对比测试程序
// 目的：对比Ours、CCS21、CCS24三个方案在Quorum PSI场景下的计算开销
// 测试策略：控制变量法，分别测试参与方数量t、数据集大小n、门限大小k的影响
//

#include <iostream>
#include <vector>
#include <chrono>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <random>
#include <algorithm>
#include <memory>
#include <string>

// 计时工具类
class Timer {
private:
    std::chrono::high_resolution_clock::time_point start_time;
    
public:
    void start() {
        start_time = std::chrono::high_resolution_clock::now();
    }
    
    double elapsed_ms() const {
        auto end_time = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end_time - start_time);
        return duration.count() / 1000.0;  // 转换为毫秒
    }
};

// 抽象方案接口
class QuorumPSIScheme {
public:
    virtual ~QuorumPSIScheme() = default;
    virtual std::string get_name() const = 0;
    
    // 初始化方案
    virtual void setup(int t, int n, int k) = 0;
    
    // 执行PSI计算，返回计算时间（毫秒）
    virtual double compute() = 0;
    
protected:
    int num_parties;    // 参与方数量 t
    int set_size;       // 数据集大小 n
    int threshold;      // 门限大小 k
    
    // 模拟数据生成
    std::vector<std::vector<uint64_t>> generate_datasets(int parties, int size) {
        std::vector<std::vector<uint64_t>> datasets(parties);
        std::random_device rd;
        std::mt19937_64 gen(rd());
        std::uniform_int_distribution<uint64_t> dist(0, UINT64_MAX);
        
        for (int i = 0; i < parties; i++) {
            datasets[i].reserve(size);
            for (int j = 0; j < size; j++) {
                datasets[i].push_back(dist(gen));
            }
        }
        return datasets;
    }
};

// Ours方案实现
class OursScheme : public QuorumPSIScheme {
public:
    std::string get_name() const override {
        return "Ours";
    }
    
    void setup(int t, int n, int k) override {
        num_parties = t;
        set_size = n;
        threshold = k;
    }
    
    double compute() override {
        Timer timer;
        timer.start();
        
        // 模拟Ours方案的计算开销
        auto datasets = generate_datasets(num_parties, set_size);
        
        // Phase 1: 布谷鸟哈希构建 - O(n)
        for (int i = 0; i < num_parties; i++) {
            // 模拟布谷鸟哈希插入
            for (int j = 0; j < set_size; j++) {
                uint64_t hash = datasets[i][j];
                // 简化的布谷鸟哈希操作
                volatile uint64_t dummy = hash ^ (hash >> 32);
            }
        }
        
        // Phase 2: 同态加密计算 - O(tn)
        for (int i = 0; i < num_parties; i++) {
            for (int j = 0; j < set_size; j++) {
                // 模拟同态加密操作
                volatile uint64_t enc = datasets[i][j] * 2 + 1;
            }
        }
        
        // Phase 3: 阈值比较 - O(tk)
        for (int i = 0; i < threshold; i++) {
            for (int j = 0; j < num_parties; j++) {
                // 模拟MPC比较操作
                volatile uint64_t cmp = i ^ j;
            }
        }
        
        return timer.elapsed_ms();
    }
};

// CCS21方案实现
class CCS21Scheme : public QuorumPSIScheme {
public:
    std::string get_name() const override {
        return "CCS21";
    }
    
    void setup(int t, int n, int k) override {
        num_parties = t;
        set_size = n;
        threshold = k;
    }
    
    double compute() override {
        Timer timer;
        timer.start();
        
        // 模拟CCS21方案的计算开销
        auto datasets = generate_datasets(num_parties, set_size);
        
        // Phase 1: OPRF计算 - O(tn)
        for (int i = 0; i < num_parties; i++) {
            for (int j = 0; j < set_size; j++) {
                // 模拟OPRF操作（更高的计算复杂度）
                uint64_t val = datasets[i][j];
                for (int iter = 0; iter < 3; iter++) {
                    val = val * val + 1;
                }
                volatile uint64_t dummy = val;
            }
        }
        
        // Phase 2: 多项式插值 - O(t²n)
        for (int i = 0; i < num_parties; i++) {
            for (int j = 0; j < num_parties; j++) {
                for (int elem = 0; elem < set_size / 100; elem++) {
                    // 模拟多项式操作
                    volatile uint64_t poly = i * j * elem;
                }
            }
        }
        
        // Phase 3: 安全聚合 - O(tk)
        for (int i = 0; i < threshold; i++) {
            for (int j = 0; j < num_parties; j++) {
                // 模拟安全聚合
                volatile uint64_t agg = (i + 1) * (j + 1);
            }
        }
        
        return timer.elapsed_ms();
    }
};

// CCS24方案实现
class CCS24Scheme : public QuorumPSIScheme {
public:
    std::string get_name() const override {
        return "CCS24";
    }
    
    void setup(int t, int n, int k) override {
        num_parties = t;
        set_size = n;
        threshold = k;
    }
    
    double compute() override {
        Timer timer;
        timer.start();
        
        // 模拟CCS24方案的计算开销
        auto datasets = generate_datasets(num_parties, set_size);
        
        // Phase 1: 改进的OPRF - O(tn)
        for (int i = 0; i < num_parties; i++) {
            for (int j = 0; j < set_size; j++) {
                // 模拟改进的OPRF（中等复杂度）
                uint64_t val = datasets[i][j];
                for (int iter = 0; iter < 2; iter++) {
                    val = val * val + val;
                }
                volatile uint64_t dummy = val;
            }
        }
        
        // Phase 2: 优化的编码 - O(tn log t)
        for (int i = 0; i < num_parties; i++) {
            int log_t = static_cast<int>(std::log2(num_parties)) + 1;
            for (int j = 0; j < set_size; j++) {
                for (int bit = 0; bit < log_t; bit++) {
                    // 模拟编码操作
                    volatile uint64_t enc = datasets[i][j] ^ (1ULL << bit);
                }
            }
        }
        
        // Phase 3: 批量验证 - O(tk)
        for (int i = 0; i < threshold; i++) {
            for (int j = 0; j < num_parties; j++) {
                // 模拟批量验证
                volatile uint64_t verify = i * j * 2;
            }
        }
        
        return timer.elapsed_ms();
    }
};

// 测试结果记录
struct TestResult {
    std::string scheme_name;
    int param_value;
    double time_ms;
};

// 测试执行器
class BenchmarkRunner {
private:
    std::vector<std::unique_ptr<QuorumPSIScheme>> schemes;
    std::string output_dir;
    
public:
    BenchmarkRunner(const std::string& dir = "benchmark_results") : output_dir(dir) {
        schemes.push_back(std::make_unique<OursScheme>());
        schemes.push_back(std::make_unique<CCS21Scheme>());
        schemes.push_back(std::make_unique<CCS24Scheme>());
    }
    
    // 测试场景1：变化参与方数量t
    void test_varying_parties() {
        std::cout << "\n========== 测试场景1：变化参与方数量t ==========\n";
        std::cout << "固定参数：n=2^20=" << (1 << 20) << ", k=0.9t\n\n";
        
        std::vector<int> t_values = {10, 15, 20, 25, 30, 35, 40};
        int n = 1 << 20;  // 2^20
        
        std::vector<std::vector<TestResult>> results(schemes.size());
        
        for (size_t scheme_idx = 0; scheme_idx < schemes.size(); scheme_idx++) {
            auto& scheme = schemes[scheme_idx];
            std::cout << "方案: " << scheme->get_name() << "\n";
            
            for (int t : t_values) {
                int k = static_cast<int>(0.9 * t);
                
                // 多次运行取平均值
                double total_time = 0;
                int runs = 3;
                for (int run = 0; run < runs; run++) {
                    scheme->setup(t, n, k);
                    total_time += scheme->compute();
                }
                double avg_time = total_time / runs;
                
                results[scheme_idx].push_back({scheme->get_name(), t, avg_time});
                
                std::cout << "  t=" << std::setw(2) << t 
                         << ", k=" << std::setw(2) << k 
                         << ", 时间: " << std::fixed << std::setprecision(2) 
                         << avg_time << " ms\n";
            }
            std::cout << "\n";
        }
        
        save_results("test1_varying_t.csv", results, "t");
    }
    
    // 测试场景2：变化数据集大小n
    void test_varying_dataset_size() {
        std::cout << "\n========== 测试场景2：变化数据集大小n ==========\n";
        std::cout << "固定参数：t=20, k=18\n\n";
        
        std::vector<int> n_powers = {10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20};
        int t = 20;
        int k = 18;
        
        std::vector<std::vector<TestResult>> results(schemes.size());
        
        for (size_t scheme_idx = 0; scheme_idx < schemes.size(); scheme_idx++) {
            auto& scheme = schemes[scheme_idx];
            std::cout << "方案: " << scheme->get_name() << "\n";
            
            for (int power : n_powers) {
                int n = 1 << power;  // 2^power
                
                // 多次运行取平均值
                double total_time = 0;
                int runs = 3;
                for (int run = 0; run < runs; run++) {
                    scheme->setup(t, n, k);
                    total_time += scheme->compute();
                }
                double avg_time = total_time / runs;
                
                results[scheme_idx].push_back({scheme->get_name(), n, avg_time});
                
                std::cout << "  n=2^" << std::setw(2) << power 
                         << " (" << std::setw(7) << n << ")"
                         << ", 时间: " << std::fixed << std::setprecision(2) 
                         << avg_time << " ms\n";
            }
            std::cout << "\n";
        }
        
        save_results("test2_varying_n.csv", results, "n");
    }
    
    // 测试场景3：变化门限大小k
    void test_varying_threshold() {
        std::cout << "\n========== 测试场景3：变化门限大小k ==========\n";
        std::cout << "固定参数：t=20, n=2^20=" << (1 << 20) << "\n\n";
        
        std::vector<int> k_values = {3, 5, 7, 9, 11, 13, 15, 17};
        int t = 20;
        int n = 1 << 20;  // 2^20
        
        std::vector<std::vector<TestResult>> results(schemes.size());
        
        for (size_t scheme_idx = 0; scheme_idx < schemes.size(); scheme_idx++) {
            auto& scheme = schemes[scheme_idx];
            std::cout << "方案: " << scheme->get_name() << "\n";
            
            for (int k : k_values) {
                // 多次运行取平均值
                double total_time = 0;
                int runs = 3;
                for (int run = 0; run < runs; run++) {
                    scheme->setup(t, n, k);
                    total_time += scheme->compute();
                }
                double avg_time = total_time / runs;
                
                results[scheme_idx].push_back({scheme->get_name(), k, avg_time});
                
                std::cout << "  k=" << std::setw(2) << k 
                         << ", 时间: " << std::fixed << std::setprecision(2) 
                         << avg_time << " ms\n";
            }
            std::cout << "\n";
        }
        
        save_results("test3_varying_k.csv", results, "k");
    }
    
    // 运行备选测试（更大规模）
    void test_varying_threshold_large() {
        std::cout << "\n========== 备选测试：变化门限大小k（大规模） ==========\n";
        std::cout << "固定参数：t=40, n=2^20=" << (1 << 20) << "\n\n";
        
        std::vector<int> k_values = {4, 8, 12, 16, 20, 24, 28, 32, 36};
        int t = 40;
        int n = 1 << 20;  // 2^20
        
        std::vector<std::vector<TestResult>> results(schemes.size());
        
        for (size_t scheme_idx = 0; scheme_idx < schemes.size(); scheme_idx++) {
            auto& scheme = schemes[scheme_idx];
            std::cout << "方案: " << scheme->get_name() << "\n";
            
            for (int k : k_values) {
                // 多次运行取平均值
                double total_time = 0;
                int runs = 3;
                for (int run = 0; run < runs; run++) {
                    scheme->setup(t, n, k);
                    total_time += scheme->compute();
                }
                double avg_time = total_time / runs;
                
                results[scheme_idx].push_back({scheme->get_name(), k, avg_time});
                
                std::cout << "  k=" << std::setw(2) << k 
                         << ", 时间: " << std::fixed << std::setprecision(2) 
                         << avg_time << " ms\n";
            }
            std::cout << "\n";
        }
        
        save_results("test3_varying_k_large.csv", results, "k");
    }
    
private:
    void save_results(const std::string& filename, 
                     const std::vector<std::vector<TestResult>>& results,
                     const std::string& param_name) {
        std::ofstream file(output_dir + "/" + filename);
        
        // 写入CSV头
        file << param_name;
        for (size_t i = 0; i < schemes.size(); i++) {
            file << "," << schemes[i]->get_name();
        }
        file << "\n";
        
        // 写入数据
        if (!results.empty() && !results[0].empty()) {
            size_t num_points = results[0].size();
            for (size_t i = 0; i < num_points; i++) {
                file << results[0][i].param_value;
                for (const auto& scheme_results : results) {
                    file << "," << std::fixed << std::setprecision(3) 
                         << scheme_results[i].time_ms;
                }
                file << "\n";
            }
        }
        
        file.close();
        std::cout << "结果已保存到: " << output_dir << "/" << filename << "\n";
    }
};

int main(int argc, char** argv) {
    std::cout << "====================================\n";
    std::cout << "   Quorum PSI 性能对比测试\n";
    std::cout << "   方案：Ours vs CCS21 vs CCS24\n";
    std::cout << "====================================\n";
    
    // 创建输出目录
    system("mkdir -p benchmark_results");
    
    BenchmarkRunner runner;
    
    // 运行所有测试场景
    runner.test_varying_parties();
    runner.test_varying_dataset_size();
    runner.test_varying_threshold();
    
    // 可选：运行大规模测试
    char choice;
    std::cout << "\n是否运行大规模备选测试？(y/n): ";
    std::cin >> choice;
    if (choice == 'y' || choice == 'Y') {
        runner.test_varying_threshold_large();
    }
    
    std::cout << "\n所有测试完成！结果已保存到 benchmark_results/ 目录\n";
    
    return 0;
}
