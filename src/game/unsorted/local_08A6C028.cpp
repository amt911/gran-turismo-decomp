// Functions that share the helpers of this file.
#include "gt/types/08AD.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

namespace {

u32 query_slot(Game &game, u32 a0, u32 slot) {
    put(game, slot, 0u);
    return func_08A9FCD8(game, word(game, a0 + 0x14u), slot);
}

u32 query_member(Game &game, u32 a0, u32 a1) {
    return func_08B7E4CC(game, word(game, a0 + 0x14u), 0u, a1);
}

s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<s32>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

} // namespace

GT_FUNCTION(0x08A6C028u, func_08A6C028, Word, (Game &game, Ptr<Object_08A6BF88> a0)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 raw = query_slot(game, a0, address_of(local_0));
    return static_cast<u32>(static_cast<s32>(static_cast<s8>(raw)));
}

GT_FUNCTION(0x08A6C050u, func_08A6C050, Word, (Game &game, Ptr<Object_08A6BF88> a0)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 raw = query_slot(game, a0, address_of(local_0));
    return static_cast<u32>(static_cast<s32>(static_cast<s16>(raw)));
}

GT_FUNCTION(0x08A6C0C0u, func_08A6C0C0, Word, (Game &game, Ptr<Object_08A6BF88> a0)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 raw = query_slot(game, a0, address_of(local_0));
    return raw & 0xFFu;
}

GT_FUNCTION(0x08A6C0E8u, func_08A6C0E8, Word, (Game &game, Ptr<Object_08A6BF88> a0)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 raw = query_slot(game, a0, address_of(local_0));
    return raw & 0xFFFFu;
}

GT_FUNCTION(0x08A6C188u, func_08A6C188, Word, (Game &game, Ptr<Object_08A6C188> a0, u32 a1)) {
    GT_FRAME(0x10u);
    const u32 raw = query_member(game, a0, a1);
    return static_cast<u32>(static_cast<s32>(static_cast<s8>(raw)));
}

GT_FUNCTION(0x08A6C1B0u, func_08A6C1B0, Word, (Game &game, Ptr<Object_08A6C188> a0, u32 a1)) {
    GT_FRAME(0x10u);
    const u32 raw = query_member(game, a0, a1);
    return raw & 0xFFu;
}

GT_FUNCTION(0x08A6C1D8u, func_08A6C1D8, Word, (Game &game, Ptr<Object_08A6C188> a0, u32 a1)) {
    GT_FRAME(0x10u);
    const u32 raw = query_member(game, a0, a1);
    return static_cast<u32>(static_cast<s32>(static_cast<s16>(raw)));
}

GT_FUNCTION(0x08A6C200u, func_08A6C200, Word, (Game &game, Ptr<Object_08A6C188> a0, u32 a1)) {
    GT_FRAME(0x10u);
    const u32 raw = query_member(game, a0, a1);
    return raw & 0xFFFFu;
}

// 0x08AD45C4: indexes self by a1 (a1 * 16 + 0x90), stores a2 & 0xFF at +0xC and the pair (f13, trunc(f12)) at
// +0x18 / +0x10 of that entry, then tail-jumps to 0x08AD44B4 (v0 = the entry, v1 = entry + 0xC, f0 = trunc(f12)).
GT_FUNCTION(0x08AD45C4u, func_08AD45C4, Word, (Game &game, Ptr<Object_08AD44B4> a0, u32 a1, u32 a2, float f0, float f1)) {
    float kept_f0 = 0.0f;
    const Ptr<Object_08AD45C4_entry> entry = a0 + ((a1 << 4) + 0x90u);
    const Ptr<Object_08AD45C4_pair_value> pair_value = address_of(entry->fC);
    kept_f0 = std::bit_cast<float>(trunc_w_s(f0));
    const u32 value = a2 & 0xFFu;
    entry->fC.f0 = value;
    bits(pair_value->fC) = bits_of(f1);
    pair_value->f4 = bits_of(kept_f0);
    return func_08AD44B4(game, a0);
}

} // namespace gt::game
