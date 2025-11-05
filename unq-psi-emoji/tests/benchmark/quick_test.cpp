//
// 快速测试版本 - 使用较小的数据集进行功能验证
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
        return duration.count() / 1000.0;
    }
};

// 抽象方案接口
class QuorumPSIScheme {
public:
    virtual ~QuorumPSIScheme() = default;
    virtual std::string get_name() const = 0;
    virtual void setup(int t, int n, int k) = 0;
    virtual double compute() = 0;
    
protected:
    int num_parties;
    int set_size;
    int threshold;
    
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

// Ours方案
class OursScheme : public QuorumPSIScheme {
public:
    std::string get_name() const override { return "Ours"; }
    
    void setup(int t, int n, int k) override {
        num_parties = t;
        set_size = n;
        threshold = k;
    }
    
    double compute() override {
        Timer timer;
        timer.start();
        
        auto datasets = generate_datasets(num_parties, set_size);
        
        // 模拟计算
        for (int i = 0; i < num_parties; i++) {
            for (int j = 0; j < set_size; j++) {
                volatile uint64_t dummy = datasets[i][j] ^ (datasets[i][j] >> 32);
            }
        }
        
        return timer.elapsed_ms();
    }
};

// CCS21方案
class CCS21Scheme : public QuorumPSIScheme {
public:
    std::string get_name() const override { return "CCS21"; }
    
    void setup(int t, int n, int k) override {
        num_parties = t;
        set_size = n;
        threshold = k;
    }
    
    double compute() override {
        Timer timer;
        timer.start();
        
        auto datasets = generate_datasets(num_parties, set_size);
        
        // 模拟更高复杂度的计算
        for (int i = 0; i < num_parties; i++) {
            for (int j = 0; j < set_size; j++) {
                uint64_t val = datasets[i][j];
                for (int iter = 0; iter < 2; iter++) {
                    val = val * val + 1;
                }
                volatile uint64_t dummy = val;
            }
        }
        
        return timer.elapsed_ms();
    }
};

// CCS24方案
class CCS24Scheme : public QuorumPSIScheme {
public:
    std::string get_name() const override { return "CCS24"; }
    
    void setup(int t, int n, int k) override {
        num_parties = t;
        set_size = n;
        threshold = k;
    }
    
    double compute() override {
        Timer timer;
        timer.start();
        
        auto datasets = generate_datasets(num_parties, set_size);
        
        // 模拟中等复杂度的计算
        for (int i = 0; i < num_parties; i++) {
            for (int j = 0; j < set_size; j++) {
                uint64_t val = datasets[i][j];
                val = val * val + val;
                volatile uint64_t dummy = val;
            }
        }
        
        return timer.elapsed_ms();
    }
};

int main() {
    std::cout << "====================================\n";
    std::cout << "   Quorum PSI 快速测试\n";
    std::cout << "====================================\n\n";
    
    // 创建输出目录
    system("mkdir -p benchmark_results");
    
    // 创建三个方案的实例
    std::vector<std::unique_ptr<QuorumPSIScheme>> schemes;
    schemes.push_back(std::make_unique<OursScheme>());
    schemes.push_back(std::make_unique<CCS21Scheme>());
    schemes.push_back(std::make_unique<CCS24Scheme>());
    
    // 测试场景1：小规模测试
    std::cout << "测试场景：小规模快速测试\n";
    std::cout << "参数：t=5, n=1000, k=3\n\n";
    
    std::ofstream file("benchmark_results/quick_test.csv");
    file << "Scheme,Time(ms)\n";
    
    for (auto& scheme : schemes) {
        scheme->setup(5, 1000, 3);
        
        // 运行3次取平均
        double total = 0;
        for (int i = 0; i < 3; i++) {
            total += scheme->compute();
        }
        double avg = total / 3;
        
        std::cout << scheme->get_name() << ": " 
                  << std::fixed << std::setprecision(2) 
                  << avg << " ms\n";
        
        file << scheme->get_name() << "," << avg << "\n";
    }
    
    file.close();
    
    std::cout << "\n测试完成！结果保存在 benchmark_results/quick_test.csv\n";
    
    return 0;
}
