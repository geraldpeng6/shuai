#pragma once
#include <vector>
#include <random>
#include <cstdint>
#include <stdexcept>

namespace unqpsi {

// 中文：Shamir 秘密分享（教学实现）。
// 语义：对一个“向量秘密”（本框架中为命中位向量 hits）按元素独立分享。
// 有限域：使用 2^61-1 素数域，便于 128 位乘法降模。
// 注意：教学实现未做恒定时间与抗侧信道处理。
struct Share { std::vector<uint64_t> s; };

namespace detail {
    static constexpr uint64_t MOD = 2305843009213693951ull; // 2^61-1 prime

    inline uint64_t mod_add(uint64_t a, uint64_t b) {
        __uint128_t t = static_cast<__uint128_t>(a) + b;
        t %= MOD; return static_cast<uint64_t>(t);
    }
    inline uint64_t mod_sub(uint64_t a, uint64_t b) {
        return (a >= b) ? (a - b) : (MOD - (b - a) % MOD);
    }
    inline uint64_t mod_mul(uint64_t a, uint64_t b) {
        __uint128_t t = static_cast<__uint128_t>(a) * b; t %= MOD; return static_cast<uint64_t>(t);
    }
    inline uint64_t mod_pow(uint64_t a, uint64_t e) {
        uint64_t r = 1;
        while (e) { if (e & 1) r = mod_mul(r, a); a = mod_mul(a, a); e >>= 1; }
        return r;
    }
    inline uint64_t mod_inv(uint64_t a) { // Fermat since MOD is prime
        if (a == 0) throw std::runtime_error("mod_inv(0)");
        return mod_pow(a, MOD - 2);
    }
}

// 中文：向量秘密分享。
// 输入：secret — 每个元素为 0/1 的字节（如命中位）；t — 阈值；n — 份额数。
// 输出：长度为 n 的 Share 数组；第 i 份对应 x=i+1 的评估值。
inline std::vector<Share> ShamirShare(const std::vector<uint8_t>& secret, size_t t, size_t n) {
    if (t == 0 || n == 0 || t > n) throw std::invalid_argument("bad (t,n)");
    std::mt19937_64 rng{std::random_device{}()};
    // For each secret element, build polynomial f_j(x) = a0 + a1 x + ... + a_{t-1} x^{t-1}
    // with a0 = secret[j].
    std::vector<std::vector<uint64_t>> poly_coeffs(secret.size(), std::vector<uint64_t>(t));
    for (size_t j = 0; j < secret.size(); ++j) {
        poly_coeffs[j][0] = static_cast<uint64_t>(secret[j]) % detail::MOD;
        for (size_t d = 1; d < t; ++d) {
            poly_coeffs[j][d] = rng() % detail::MOD;
        }
    }
    std::vector<Share> shares(n);
    for (size_t i = 0; i < n; ++i) {
        uint64_t x = static_cast<uint64_t>(i + 1);
        shares[i].s.resize(secret.size());
        for (size_t j = 0; j < secret.size(); ++j) {
            uint64_t y = 0, xp = 1;
            for (size_t d = 0; d < t; ++d) {
                y = detail::mod_add(y, detail::mod_mul(poly_coeffs[j][d], xp));
                xp = detail::mod_mul(xp, x);
            }
            shares[i].s[j] = y;
        }
    }
    return shares;
}

// 中文：用拉格朗日插值重构向量秘密（取 f(0)）。
// 说明：用于教学演示，实际在线协议中不会在本地重构（应分布式比较）。
inline std::vector<uint8_t> ShamirReconstruct(const std::vector<Share>& shares) {
    if (shares.empty()) return {};
    size_t m = shares.size();
    size_t L = shares[0].s.size();
    for (const auto& sh : shares) if (sh.s.size() != L) throw std::invalid_argument("shares length mismatch");
    std::vector<uint8_t> secret(L, 0);

    // Reconstruct f(0) with Lagrange on points (x_i=i+1, y_i)
    for (size_t j = 0; j < L; ++j) {
        uint64_t s0 = 0;
        for (size_t i = 0; i < m; ++i) {
            uint64_t xi = static_cast<uint64_t>(i + 1);
            uint64_t yi = shares[i].s[j];
            uint64_t li = 1;
            for (size_t r = 0; r < m; ++r) if (r != i) {
                uint64_t xr = static_cast<uint64_t>(r + 1);
                uint64_t denom = detail::mod_sub(xr, xi);
                uint64_t term = detail::mod_mul(xr, detail::mod_inv(denom));
                li = detail::mod_mul(li, term);
            }
            s0 = detail::mod_add(s0, detail::mod_mul(yi, li));
        }
        secret[j] = static_cast<uint8_t>(s0 % 256ull); // original secrets are small (0/1)
    }
    return secret;
}

} // namespace unqpsi
