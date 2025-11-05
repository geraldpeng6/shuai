#pragma once
#include <array>
#include <vector>
#include <random>
#include <cstdint>
#include <limits>

namespace unqpsi {
// 中文：简化版 2 选择布谷鸟哈希集合（每桶 BucketN 个槽）。
// 特点：
// - header-only，便于教学与替换；
// - 装载因子控制在 ~0.5，插入失败会尝试重散列；
// - 仅用于存在性查询（set），未存储值。
// 注意：该实现为教学演示用，未做极致性能与边界优化。
template <size_t BucketN = 4, size_t HashK = 2>
class CuckooMap {
public:
    CuckooMap() : buckets_(0), seed_(0) {}

    // 中文：从 key 集合构建哈希表。会在需要时扩大容量并重散列，最多尝试若干次。
    static CuckooMap Build(const std::vector<uint64_t>& keys) {
        CuckooMap m;
        size_t cap = 1;
        while (cap < (keys.size() * 2 + 1)) cap <<= 1; // load factor <= 0.5
        m.init(cap);
        std::mt19937_64 rng{std::random_device{}()};
        for (int attempt = 0; attempt < 5; ++attempt) {
            m.clear();
            m.seed_ = rng();
            bool ok = true;
            for (auto k : keys) {
                if (!m.Insert(k)) { ok = false; break; }
            }
            if (ok) return m;
            // rehash with larger table occasionally
            if (attempt == 3) { m.init(cap << 1); }
        }
        // Fallback: return possibly partially filled map (demo purpose)
        return m;
    }

    // 中文：插入 key；若已存在则返回 true；若经过踢出与重试仍失败则返回 false。
    bool Insert(uint64_t key) {
        if (Contains(key)) return true;
        size_t i1 = idx1(key);
        size_t i2 = idx2(key);
        if (place_in_bucket_(i1, key)) return true;
        if (place_in_bucket_(i2, key)) return true;
        // eviction loop
        size_t idx = (rand_() & 1) ? i1 : i2;
        uint64_t cur = key;
        for (size_t kick = 0; kick < max_kicks_; ++kick) {
            // pick slot
            size_t s = rand_() % BucketN;
            std::swap(cur, buckets_[idx].keys[s]);
            std::swap(buckets_[idx].used[s], used_tmp_);
            buckets_[idx].used[s] = true;
            // move evicted
            idx = (idx == idx1(cur)) ? idx2(cur) : idx1(cur);
            if (place_in_bucket_(idx, cur)) return true;
        }
        return false; // insertion failed
    }

    // 中文：是否包含 key 的存在性查询（O(1) 期望）。
    bool Contains(uint64_t key) const {
        size_t i1 = idx1(key);
        size_t i2 = idx2(key);
        const auto& b1 = buckets_[i1];
        for (size_t s = 0; s < BucketN; ++s) if (b1.used[s] && b1.keys[s] == key) return true;
        const auto& b2 = buckets_[i2];
        for (size_t s = 0; s < BucketN; ++s) if (b2.used[s] && b2.keys[s] == key) return true;
        return false;
    }

private:
    struct Bucket { std::array<uint64_t, BucketN> keys{}; std::array<bool, BucketN> used{}; };
    std::vector<Bucket> buckets_;
    uint64_t seed_{};
    static constexpr size_t max_kicks_ = 500;
    mutable bool used_tmp_ = false; // helper for swap

    void init(size_t bucket_count) {
        buckets_.assign(bucket_count, Bucket{});
    }
    void clear() {
        for (auto& b : buckets_) { b.keys = {}; b.used = {}; }
    }

    // 中文：简单混合函数，基于种子生成两个索引。
    inline uint64_t mix(uint64_t x) const {
        x ^= seed_;
        x += 0x9e3779b97f4a7c15ull;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ull;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebull;
        x ^= (x >> 31);
        return x;
    }
    inline size_t idx1(uint64_t key) const { return static_cast<size_t>(mix(key)) & (buckets_.size() - 1); }
    inline size_t idx2(uint64_t key) const { return static_cast<size_t>(mix(~key)) & (buckets_.size() - 1); }

    bool place_in_bucket_(size_t idx, uint64_t key) {
        auto& b = buckets_[idx];
        for (size_t s = 0; s < BucketN; ++s) {
            if (!b.used[s]) { b.keys[s] = key; b.used[s] = true; return true; }
        }
        return false;
    }

    inline uint64_t rand_() const {
        static thread_local std::mt19937_64 g{std::random_device{}()};
        return g();
    }
};

} // namespace unqpsi
