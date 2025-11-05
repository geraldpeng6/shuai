// 中文：服务器引擎。职责：
// 1) 根据 server_id 加载示例数据并构建布谷鸟哈希集合；
// 2) 启动阻塞式 TCP 监听；
// 3) 接收请求（十进制 uint64 哈希），查询并返回 "1"/"0"。

#include <string>
#include <vector>
#include <iostream>
#include <stdexcept>
#include <cstdint>
#include <cstring>
#include <algorithm>
#include <cctype>

#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#include "common/emoji_hash.hpp"
#include "common/cuckoo.hpp"
#include "common/logger.hpp"
#include "demo_data.hpp"

namespace unqpsi {

// 简单服务器循环，单线程、一次请求/连接。
class ServerEngine {
public:
    using MapT = CuckooMap<4, 2>;

    // 中文：从示例数据集中按 server_id 构建（兼容旧用法）。
    explicit ServerEngine(int server_id) {
        // 选择示例数据集
        const auto& all = testdata::Servers();
        const auto& vec = all[static_cast<size_t>(server_id % static_cast<int>(all.size()))];
        std::vector<uint64_t> keys; keys.reserve(vec.size());
        for (const auto& s : vec) keys.push_back(EmojiHash(s));
        map_ = MapT::Build(keys);
    }

    // 中文：从外部提供的数据集构建。
    explicit ServerEngine(const std::vector<std::string>& dataset) {
        std::vector<uint64_t> keys; keys.reserve(dataset.size());
        for (const auto& s : dataset) keys.push_back(EmojiHash(s));
        map_ = MapT::Build(keys);
    }

    // 启动监听并处理连接
    int serve(const std::string& ip, uint16_t port) {
        ip_ = ip; port_ = port;
        int listen_fd = ::socket(AF_INET, SOCK_STREAM, 0);
        if (listen_fd < 0) throw std::runtime_error("socket() 失败");
        int on = 1; ::setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &on, sizeof(on));

        sockaddr_in addr{}; addr.sin_family = AF_INET; addr.sin_port = htons(port);
        if (::inet_pton(AF_INET, ip.c_str(), &addr.sin_addr) <= 0) {
            ::close(listen_fd); throw std::runtime_error("inet_pton 失败");
        }
        if (::bind(listen_fd, (sockaddr*)&addr, sizeof(addr)) != 0) {
            ::close(listen_fd); throw std::runtime_error("bind() 失败");
        }
        if (::listen(listen_fd, 64) != 0) {
            ::close(listen_fd); throw std::runtime_error("listen() 失败");
        }

        std::cout << "[server] 监听 " << ip << ":" << port << "，等待连接…\n";
        log::write_line("server-" + std::to_string(port_) + ".log", "listen=" + ip + ":" + std::to_string(port));
        while (true) {
            int fd = ::accept(listen_fd, nullptr, nullptr);
            if (fd < 0) { std::cerr << "accept() 失败\n"; continue; }
            handle_one(fd);
            ::close(fd);
        }
        return 0;
    }

private:
    MapT map_{};
    std::string ip_{};
    uint16_t port_{};

    void handle_one(int fd) {
        // 读取到 EOF
        std::string req; req.reserve(64);
        char buf[256];
        while (true) {
            ssize_t n = ::recv(fd, buf, sizeof(buf), 0);
            if (n < 0) { std::cerr << "recv() 失败\n"; return; }
            if (n == 0) break;
            req.append(buf, buf + n);
        }
        // 解析十进制 uint64
        trim(req);
        uint64_t h = 0;
        try {
            h = std::stoull(req);
        } catch (...) {
            std::cerr << "请求解析失败：" << req << "\n";
            (void)::send(fd, "0", 1, 0);
            log::write_line("server.log", std::string("bad request: ") + req);
            return;
        }
        bool hit = map_.Contains(h);
        const char* resp = hit ? "1" : "0";
        (void)::send(fd, resp, 1, 0);
        // 记录日志
        log::write_line("server-" + std::to_string(port_) + ".log",
                        std::string("query=") + std::to_string(h) + ", hit=" + (hit?"1":"0"));
    }

    static void trim(std::string& s) {
        auto not_space = [](char ch){ return !std::isspace(static_cast<unsigned char>(ch)); };
        s.erase(s.begin(), std::find_if(s.begin(), s.end(), not_space));
        s.erase(std::find_if(s.rbegin(), s.rend(), not_space).base(), s.end());
    }
};

int RunServer(int server_id, const std::string& ip, uint16_t port) {
    ServerEngine eng(server_id);
    return eng.serve(ip, port);
}

int RunServerConfig(const std::vector<std::string>& dataset, const std::string& ip, uint16_t port) {
    ServerEngine eng(dataset);
    return eng.serve(ip, port);
}

} // namespace unqpsi
