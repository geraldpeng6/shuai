// 中文：服务器入口。
// 两种用法：
// 1) 传统参数：server_id bind_ip port
//    例如：./server 0 127.0.0.1 9000
// 2) TOML 配置：--config path/to/servers.toml --index i
//    例如：./server --config config/servers.toml --index 0
#include <iostream>
#include <string>
#include <vector>
#include <cstdint>
#include <cstdlib>
#include <stdexcept>

// 解析 TOML
#include "common/toml_min.hpp"

namespace unqpsi {
int RunServer(int server_id, const std::string& ip, uint16_t port);
int RunServerConfig(const std::vector<std::string>& dataset, const std::string& ip, uint16_t port);
}

int main(int argc, char** argv) {
    try {
        if (argc >= 5 && std::string(argv[1]) == "--config") {
            std::string toml = argv[2];
            if (std::string(argv[3]) != "--index") {
                std::cerr << "用法：" << argv[0] << " --config <toml> --index <i>\n"; return 1;
            }
            size_t idx = static_cast<size_t>(std::stoul(argv[4]));
            auto d = unqpsi::tomlmin::parse_file(toml);
            auto servers = unqpsi::tomlmin::get_array(d, "servers");
            if (servers.empty()) throw std::runtime_error("TOML 缺少 servers 数组");
            if (idx >= servers.size()) throw std::runtime_error("--index 超界");
            // 解析 ip:port
            std::string ep = servers[idx];
            auto pos = ep.find(':'); if (pos == std::string::npos) throw std::runtime_error("服务器地址缺少端口：" + ep);
            std::string ip = ep.substr(0, pos);
            uint16_t port = static_cast<uint16_t>(std::stoi(ep.substr(pos+1)));
            // 数据集：dataset{index}
            std::string key = std::string("dataset") + std::to_string(idx);
            auto dataset = unqpsi::tomlmin::get_array(d, key);
            if (dataset.empty()) throw std::runtime_error("TOML 缺少 " + key + " 数组");
            // LOG_DIR（可选）
#if !defined(_WIN32)
            auto log_dir = unqpsi::tomlmin::get_scalar(d, "log_dir", "");
            if (!log_dir.empty()) setenv("LOG_DIR", log_dir.c_str(), 1);
#endif
            return unqpsi::RunServerConfig(dataset, ip, port);
        } else if (argc == 4) {
            int sid = std::stoi(argv[1]);
            std::string ip = argv[2];
            uint16_t port = static_cast<uint16_t>(std::stoi(argv[3]));
            return unqpsi::RunServer(sid, ip, port);
        } else {
            std::cerr << "用法：\n  " << argv[0] << " <server_id> <bind_ip> <port>\n  "
                      << argv[0] << " --config <toml> --index <i>\n";
            return 1;
        }
    } catch (const std::exception& e) {
        std::cerr << "[server fatal] " << e.what() << "\n";
        return 2;
    }
}
