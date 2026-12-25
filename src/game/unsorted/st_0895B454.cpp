// Structured rewrites of functions from 0895B454 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0895B454 {

using namespace gt::game::structured;

// Unpacks the byte settings at 0x08CDE508 + 0x1C5..0x1D7 into the record at 0x08CF35A0: plain values as words,
// percentages as fractions of 1, and four bytes scaled by the float 0x3E8E38E4. Takes no arguments.
void func_0895B454(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 source = 0x08CDE508u, target = 0x08CF35A0u;
    const auto byte = [&](u32 offset) { return u8_at(rt, source + offset); };
    const auto percent = [&](u32 offset) { return static_cast<float>(byte(offset)) / 100.0f; };
    const float scale = float_of(0x3E8E38E4u);
    const auto scaled = [&](u32 offset) { return static_cast<float>(byte(offset)) * scale; };

    put(rt, target, byte(0x1C5u));
    put_float(rt, target + 0x34u, scaled(0x1D2u));
    put_float(rt, target + 0x38u, scaled(0x1D3u));
    put(rt, target + 4u, byte(0x1C6u));
    put_float(rt, target + 8u, percent(0x1C7u));
    put_float(rt, target + 0xCu, percent(0x1C8u));
    put_float(rt, target + 0x10u, percent(0x1C9u));
    put(rt, target + 0x14u, byte(0x1CAu));
    put_float(rt, target + 0x18u, percent(0x1CBu));
    put_float(rt, target + 0x1Cu, percent(0x1CCu));
    put_float(rt, target + 0x20u, percent(0x1CDu));
    put(rt, target + 0x24u, byte(0x1CEu));
    put(rt, target + 0x28u, byte(0x1CFu));
    put(rt, target + 0x2Cu, byte(0x1D0u));
    put(rt, target + 0x30u, byte(0x1D1u));
    put(rt, target + 0x3Cu, byte(0x1D4u));
    put(rt, target + 0x40u, byte(0x1D5u));
    put_float(rt, target + 0x48u, scaled(0x1D7u));
    put_float(rt, target + 0x44u, scaled(0x1D6u));
    give(ctx, target);
}

} // namespace st_0895B454
} // namespace gt::game

GT_DECOMP_NESTED(0x0895B454u, gt::game::st_0895B454::func_0895B454, gt::ReturnKind::Word);
