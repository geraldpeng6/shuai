# 🧩 非平衡 Quorum-PSI 教学框架设计  
> C++17 | 解耦 | Emoji 测试数据 | 可替换任意模块

## 1 目标
- 输入：客户端集合 C（|C| 很小，Emoji 字符串）；  
  n 个服务器集合 S₁…Sₙ（|Sᵢ| 很大，Emoji 字符串）；阈值 k.  
- 输出：客户端得到 C 中 **至少在 k 个服务器出现** 的元素，  
  服务器 **不泄露任何额外信息**。

## 2 模块一览（零依赖头文件 + cpp 实现）

| 模块 | 文件名 | 职责 | 依赖 |
|---|---|---|---|
| 🌈 EmojiHash | `common/emoji_hash.hpp` | 任意字符串 → `uint64_t` | 仅 `<string>` |
| 🪺 CuckooMap | `common/cuckoo.hpp` | 插入/查询/失败重试 | 仅 `<vector> <random>` |
| 🌐 Network | `common/network.hpp` | 阻塞式 TCP 收发 | 头文件实现（BSD sockets） |
| 🔐 HE-Dummy | `server/he_dummy.hpp` | 模拟“同态”加法/乘法 | 仅 `<cstdint>` |
| 🧮 ShamirShare | `mpc/shamir.hpp` | (t,n) 加性分享 | 仅 `<vector> <random>` |
| 🤐 PrivateCmp | `mpc/cmp.hpp` | 秘密比较 ≥k | 仅 `shamir.hpp` |
| 🎯 ClientEngine | `client/client_engine.cpp` | 构造查询包 | 以上全部 |
| 🗄️ ServerEngine | `server/server_engine.cpp` | 构造多项式 + 回答 | 以上全部 |

## 3 数据流（时序）

1. 离线预处理  
   for each server i:  
   - 读入 Emoji 集合 → `vector<uint64_t> raw`  
   - `CuckooMap::Build(raw)` → 内存结构（可序列化）

2. 在线阶段  
   client:  
   - 对每个 emoji e ∈ C  
     - `h = EmojiHash(e)`  
     - 构造 `Query{h}` 并序列化 → TCP 发送给所有服务器  
   server i:  
   - 收到 Query → 在 `CuckooMap` 中查 h  
     - 命中 → 返回 `Enc(1)`（dummy HE）  
     - 未命中 → 返回 `Enc(0)`  
   client:  
   - 收到 n 个回答 → 解密得 `vector<uint8_t> hits`  
   - `auto shares = ShamirShare(hits, t, n)`  
   - `bool ok = PrivateCmpGreaterEqual(shares, k)`  
   - 若 ok → 输出 e

## 4 接口约定（类图）

```cpp
namespace unqpsi {
// 1. 哈希
uint64_t EmojiHash(std::string_view sv) noexcept;

// 2. 布谷鸟
template<size_t BucketN, size_t HashK>
class CuckooMap {
public:
    bool Insert(uint64_t key);
    bool Contains(uint64_t key) const;
    static CuckooMap Build(const std::vector<uint64_t>& keys);
};

// 3. 网络
std::string SendRecv(const std::string& ip, uint16_t port,
                     const std::string& payload, int timeout_ms);

// 4. 同态模拟
namespace he {
struct Ctxt { uint64_t noise; };
Ctxt Enc(uint8_t m);
uint8_t Dec(const Ctxt& c);
Ctxt Add(const Ctxt& a, const Ctxt& b);
}

// 5. 秘密共享
struct Share { std::vector<uint64_t> s; };
std::vector<Share> ShamirShare(const std::vector<uint8_t>& secret, size_t t, size_t n);
std::vector<uint8_t> ShamirReconstruct(const std::vector<Share>& shares);

// 6. 比较
bool PrivateCmpGreaterEqual(const std::vector<Share>& shr, size_t k);
} // namespace unqpsi
```

## 5 编译 & 运行

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j

# 终端 1：启动 3 个服务器
./build/server/server 0 127.0.0.1 9000
./build/server/server 1 127.0.0.1 9001
./build/server/server 2 127.0.0.1 9002

# 终端 2：客户端查询
./build/client/client 127.0.0.1:9000,127.0.0.1:9001,127.0.0.1:9002 2 \
                      😀 😎 🔑 😎 🎉
# 输出：
# 😎 出现在 ≥2 台服务器
# 其余 emoji 不满足阈值
```

## 6 替换模块 Cookbook

| 想替换... | 只需... |
|---|---|
| 真同态加密 | 把 `he_dummy.hpp` 换成 SEAL/BFV，接口保持 `Ctxt Add(const Ctxt&)` 即可 |
| 网络层 | `SendRecv` 保持签名，内部替换为 TLS/Asio 均可 |
| 哈希函数 | 修改 `EmojiHash` 内部，返回 `uint64_t` 不变 |
| 秘密共享 | 保持 `Share` 结构，重新实现 `ShamirShare` 函数 |
