#pragma once
#include <cstdint>

namespace unqpsi { namespace he {

// 中文：同态加法“占位实现”。
// 说明：为了教学简化，我们将密文视为简单的整数封装，并用普通加法模拟同态加法。
// 接口：保持 Enc/Dec/Add，即可在后续接入 SEAL/BFV 时无缝替换。
struct Ctxt { uint64_t noise; };

inline Ctxt Enc(uint8_t m) { return Ctxt{ static_cast<uint64_t>(m) }; }
inline uint8_t Dec(const Ctxt& c) { return static_cast<uint8_t>(c.noise & 0xffu); }
inline Ctxt Add(const Ctxt& a, const Ctxt& b) { return Ctxt{ a.noise + b.noise }; }

}} // namespace unqpsi::he
