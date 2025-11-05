// 中文：客户端入口。
// 两种用法：
// 1) 传统参数：csv_endpoints k emojis...
//    例如：./client 127.0.0.1:9000,127.0.0.1:9001 2 😀 😎
// 2) TOML 配置：--config path/to/conf.toml
//    例如：./client --config config/example.toml
#include <iostream>
#include <string>
#include <vector>
#include <cstdint>
#include <cstdlib>
#include <stdexcept>

// 解析 TOML
#include "common/toml_min.hpp"

namespace unqpsi { int RunClient(const std::string& csv_endpoints, size_t k, const std::vector<std::string>& emojis); }

int main(int argc, char** argv) {
    try {
        if (argc >= 3 && std::string(argv[1]) == "--config") {
            std::string path = argv[2];
            auto d = unqpsi::tomlmin::parse_file(path);
            auto servers = unqpsi::tomlmin::get_array(d, "servers");
            if (servers.empty()) throw std::runtime_error("TOML 缺少 servers 数组");
            std::string csv;
            for (size_t i = 0; i < servers.size(); ++i) { csv += servers[i]; if (i + 1 < servers.size()) csv += ","; }
            size_t k = static_cast<size_t>(unqpsi::tomlmin::get_integer(d, "threshold", 1));
            auto emojis = unqpsi::tomlmin::get_array(d, "emojis");
            if (emojis.empty()) throw std::runtime_error("TOML 缺少 emojis 数组");
            return unqpsi::RunClient(csv, k, emojis);
        } else if (argc >= 4) {
            std::string eps = argv[1];
            size_t k = static_cast<size_t>(std::stoul(argv[2]));
            std::vector<std::string> emj;
            for (int i = 3; i < argc; ++i) emj.emplace_back(argv[i]);
            return unqpsi::RunClient(eps, k, emj);
        } else {
            std::cerr << "用法：\n  " << argv[0] << " <ip:port,ip:port,...> <k> <emoji...>\n  "
                      << argv[0] << " --config <path/to/conf.toml>\n";
            return 1;
        }
    } catch (const std::exception& e) {
        std::cerr << "[client fatal] " << e.what() << "\n";
        return 2;
    }
}
