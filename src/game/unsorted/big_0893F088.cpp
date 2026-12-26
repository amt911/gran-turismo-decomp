// Main-session batch 1078 (draft): func_0893F088, a per-frame float update of a car's steering/ slide state (v0 is not
// part of its contract, the result is the float in $f0 = f26 + f22). Written from tools.disasm block by block; the
// float registers keep their asm names (fNN) because most of them live across the whole body.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_0893F088 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

inline float K(u32 bits) { return std::bit_cast<float>(bits); }
inline float mul(float a, float b) { return psp_mul(a, b); }
inline u32 byte_at(Runtime &rt, u32 a) { return rt.memory().load8(a); }
inline void put_byte(Runtime &rt, u32 a, u32 v) { rt.memory().store8(a, static_cast<std::uint8_t>(v)); }

constexpr float kTick = std::bit_cast<float>(0x38DBC304u);
constexpr float kTwoPi = std::bit_cast<float>(0x40C90FDBu);
constexpr float kSixty = 60.0f;
constexpr u32 kSteerTable = 0x08CDDF9Cu;

float table(Runtime &rt, AllegrexContext &ctx, u32 address, float x) {
    return call_guest(rt, ctx, 0x089468C0u, {address}, {x}).f0;  // 0x089468C0(table, x): the table lookup
}
float curve(Runtime &rt, AllegrexContext &ctx, u32 self, float x) {
    return call_guest(rt, ctx, 0x0893ECC4u, {self}, {x}).f0;
}

} // namespace
} // namespace big_0893F088
} // namespace gt::game

#define BIGF(address, name, kind) GT_DECOMP(address, gt::game::big_0893F088::name, gt::ReturnKind::kind)
