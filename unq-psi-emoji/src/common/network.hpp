#pragma once
#include <string>
#include <stdexcept>
#include <cstdint>
#include <cstring>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/time.h>
#include <unistd.h>

namespace unqpsi {
// 中文：阻塞式 TCP 短连接客户端。用于向服务器发送一次请求并读取完整响应（直到对端关闭）。
// 参数：
//  - ip/port：IPv4 地址与端口。
//  - payload：原样发送的字节序列（此处为 ASCII 十进制 uint64 + 换行）。
//  - timeout_ms：收发超时（毫秒）。
// 返回：服务器响应的全部字节（字符串形式）。
inline std::string SendRecv(const std::string& ip, uint16_t port,
                            const std::string& payload, int timeout_ms) {
    // 解析并建立连接
    int sock = ::socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) throw std::runtime_error("socket() failed");

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    if (::inet_pton(AF_INET, ip.c_str(), &addr.sin_addr) <= 0) {
        ::close(sock);
        throw std::runtime_error("inet_pton failed");
    }

    // 设置收发超时
    timeval tv{}; tv.tv_sec = timeout_ms / 1000; tv.tv_usec = (timeout_ms % 1000) * 1000;
    ::setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));
    ::setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv));

    if (::connect(sock, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) != 0) {
        ::close(sock);
        throw std::runtime_error("connect() failed");
    }

    // 发送全部请求字节
    size_t sent = 0; const char* buf = payload.c_str(); size_t len = payload.size();
    while (sent < len) {
        ssize_t n = ::send(sock, buf + sent, len - sent, 0);
        if (n <= 0) { ::close(sock); throw std::runtime_error("send() failed"); }
        sent += static_cast<size_t>(n);
    }
    ::shutdown(sock, SHUT_WR);

    // 读取响应直至对端关闭连接
    std::string resp; resp.reserve(64);
    char rbuf[512];
    while (true) {
        ssize_t n = ::recv(sock, rbuf, sizeof(rbuf), 0);
        if (n < 0) { ::close(sock); throw std::runtime_error("recv() failed"); }
        if (n == 0) break;
        resp.append(rbuf, rbuf + n);
    }
    ::close(sock);
    return resp;
}

} // namespace unqpsi
