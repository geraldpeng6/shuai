#pragma once
#include <vector>
#include <cstddef>
#include "shamir.hpp"

namespace unqpsi {
// 中文：教学版“私有比较”≥k。
// 说明：真实协议会在分享态执行比较电路；此处为便于演示，
//      直接在本地重构得到命中位向量，并统计 1 的个数与 k 比较。
// 警告：仅限教学用途，非生产安全。
inline bool PrivateCmpGreaterEqual(const std::vector<Share>& shr, size_t k) {
    auto rec = ShamirReconstruct(shr);
    size_t cnt = 0; for (auto v : rec) if (v) ++cnt;
    return cnt >= k;
}

} // namespace unqpsi
