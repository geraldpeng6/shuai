// 中文：客户端引擎。
// 职责：
// 1) 解析服务器地址列表；
// 2) 对每个 emoji 计算哈希并并行（串行实现）查询所有服务器；
// 3) 收集命中向量 hits，做 Shamir 分享并进行阈值比较（教学版）。

#include <string>
#include <vector>
#include <iostream>
#include <sstream>
#include <utility>
#include <cstdint>
#include <algorithm>

#include "common/emoji_hash.hpp"
#include "common/network.hpp"
#include "common/logger.hpp"
#include "mpc/shamir.hpp"
#include "mpc/cmp.hpp"

namespace unqpsi {

// 解析 "ip:port,ip:port" → vector<pair<string,uint16_t>>
static std::vector<std::pair<std::string,uint16_t>> parse_endpoints(const std::string& csv) {
    std::vector<std::pair<std::string,uint16_t>> out;
    std::stringstream ss(csv);
    std::string item;
    while (std::getline(ss, item, ',')) {
        auto pos = item.find(':');
        if (pos == std::string::npos) throw std::invalid_argument("endpoint 缺少端口: " + item);
        std::string ip = item.substr(0, pos);
        uint16_t port = static_cast<uint16_t>(std::stoi(item.substr(pos+1)));
        out.emplace_back(ip, port);
    }
    if (out.empty()) throw std::invalid_argument("没有有效 endpoint");
    return out;
}

int RunClient(const std::string& csv_endpoints, size_t k, const std::vector<std::string>& emojis) {
    auto eps = parse_endpoints(csv_endpoints);
    if (eps.size() == 0) throw std::invalid_argument("无服务器端点");
    size_t n = eps.size();
    size_t t = k;
    std::cout << "查询 " << n << " 台服务器（阈值 k=" << k << "）\n";
    log::write_line("client.log", "开始查询 servers=" + csv_endpoints + ", k=" + std::to_string(k));
    if (k > n) { std::cerr << "k 大于服务器数，自动裁剪为 n\n"; k = n; }

    // Shamir 参数：教学目的，取 t=k，份额数 n
    t = std::min(k, n);

    for (const auto& e : emojis) {
        uint64_t h = EmojiHash(e);
        log::write_line("client.log", "查询 emoji=" + e + ", hash=" + std::to_string(h));
        // 构建 hits
        std::vector<uint8_t> hits(n, 0);
        for (size_t i = 0; i < n; ++i) {
            const auto& [ip, port] = eps[i];
            std::string payload = std::to_string(h) + "\n";
            try {
                std::string resp = SendRecv(ip, port, payload, 3000);
                // 服务器返回 "1" 或 "0"
                uint8_t v = (resp.find('1') != std::string::npos) ? 1 : 0;
                hits[i] = v;
                log::write_line("client.log", "服务器 " + ip + ":" + std::to_string(port) + " 响应=" + (v?"命中":"未命中"));
            } catch (const std::exception& ex) {
                std::cerr << "[warn] 请求 " << ip << ":" << port << " 失败：" << ex.what() << "\n";
                hits[i] = 0; // 视为未命中
                log::write_line("client.log", "服务器 " + ip + ":" + std::to_string(port) + " 请求失败：" + ex.what());
            }
        }
        // 分享与比较
        auto shares = ShamirShare(hits, t, n);
        bool ok = PrivateCmpGreaterEqual(shares, k);
        if (ok) {
            std::cout << e << " 出现在 ≥" << k << " 台服务器" << "\n"; // ≥
            log::write_line("client.log", "结果：" + e + " 出现在 ≥" + std::to_string(k) + " 台服务器");
        } else {
            log::write_line("client.log", "结果：" + e + " 未达到阈值 k=" + std::to_string(k));
        }
    }
    return 0;
}

} // namespace unqpsi
