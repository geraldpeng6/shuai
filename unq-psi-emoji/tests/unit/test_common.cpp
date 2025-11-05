// 中文：基础单元测试（使用 <cassert>）。
#include <cassert>
#include <string>
#include <vector>
#include <cstdint>
#include <algorithm>

#include "common/emoji_hash.hpp"
#include "common/cuckoo.hpp"
#include "mpc/shamir.hpp"
#include "mpc/cmp.hpp"

using namespace unqpsi;

int main() {
    // 1) EmojiHash：同输入哈希相等
    {
        uint64_t h1 = EmojiHash("😎");
        uint64_t h2 = EmojiHash("😎");
        assert(h1 == h2);
    }

    // 2) CuckooMap：包含性查询
    {
        std::vector<uint64_t> keys;
        for (uint64_t i = 0; i < 200; ++i) keys.push_back(1000003ull * (i + 1));
        auto map = CuckooMap<4,2>::Build(keys);
        for (auto k : keys) assert(map.Contains(k));
        for (uint64_t i = 0; i < 50; ++i) assert(!map.Contains(99999991ull + i));
    }

    // 3) Shamir：分享与重构一致（t=3, n=5）
    {
        std::vector<uint8_t> secret = {1,0,1,1,0,1,0,0,1,0};
        size_t t = 3, n = 5;
        auto shares = ShamirShare(secret, t, n);
        auto rec = ShamirReconstruct(shares);
        assert(rec.size() == secret.size());
        for (size_t i = 0; i < secret.size(); ++i) assert(rec[i] == secret[i]);
    }

    // 4) PrivateCmp ≥k：命中数=2 时，k=2 为真，k=3 为假
    {
        std::vector<uint8_t> hits = {1,0,1,0}; // count=2
        auto shares = ShamirShare(hits, /*t=*/2, /*n=*/4);
        assert(PrivateCmpGreaterEqual(shares, 2) == true);
        assert(PrivateCmpGreaterEqual(shares, 3) == false);
    }

    return 0;
}
