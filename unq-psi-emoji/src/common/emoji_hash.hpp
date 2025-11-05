#pragma once
#include <string_view>
#include <cstdint>

namespace unqpsi {
// 中文：将任意 UTF-8 字符串（含 Emoji）映射为 64 位哈希。
// 说明：使用 FNV-1a 64-bit，对教学/演示足够，冲突率低、实现简单。
// 输入：std::string_view（按字节处理，不做 Unicode 规范化）。
// 输出：uint64_t 哈希值。
inline uint64_t EmojiHash(std::string_view sv) noexcept {
    const uint64_t FNV_offset_basis = 14695981039346656037ull;
    const uint64_t FNV_prime = 1099511628211ull;
    uint64_t h = FNV_offset_basis;
    for (unsigned char c : sv) {
        h ^= static_cast<uint64_t>(c);
        h *= FNV_prime;
    }
    return h;
}
} // namespace unqpsi
