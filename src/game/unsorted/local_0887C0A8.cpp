// Functions that share the helpers of this file.
#include "gt/functions/0887.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

struct CallResult {
    u32 v0;
    float f0;
};

CallResult call_result(Game &game, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_address(game, target, arguments, {});
    return {result.v0, result.f0};
}

void copy_words(Runtime &rt, u32 destination, u32 source, u32 bytes) {
    for (u32 at = 0u; at < bytes; at += 4u) put(rt, destination + at, word(rt, source + at));
}

} // namespace

// 0x0887C0A8 (a0 = state, a1 = owner): two lookups through owner+0x60's +0xF0 table become the floats at +8 / +0xC;
// owner+0x60's +0xF4 word is diffed against the state's old +0x18 (only-this-side bits at +0x20, shared at +0x1C), the
// three per-slot counters at +0x28..+0x30 are refreshed, the four +0x34..+0x40 counters are clamped to 60, and the two
// deltas are squared / 60, clamped to 0.25 and signed into +0x10 / +0x14. The second delta (i = 1: +0x3C - +0x34) is
// v0; the sign comes from `movz v0, -1, t0` — -1 for i = 0, +1 for i = 1 (the old draft had it the other way, hence
// v0 = -60 where the original answers 60).
GT_FUNCTION(0x0887C0A8u, func_0887C0A8, Word, (Game &game, u32 self, u32 owner)) {
    Frame frame(game, 0x10u);

    const u32 table = word(game, word(game, owner + 0x60u) + 0xF0u);
    const u32 first = func_08B21590(game, table, 0u);
    put_float(game, self + 0x08u, call_result(game, 0x0887BF80u, {first, 0x7Fu, 0x7Fu, 0x28u}).f0);
    const u32 second = func_08B21590(game, table, 1u);
    put_float(game, self + 0x0Cu, call_result(game, 0x0887BF80u, {second, 0x7Fu, 0x7Fu, 0x28u}).f0);

    const u32 previous = word(game, self + 0x18u);
    const u32 flags = func_08B214D8(game, word(game, word(game, owner + 0x60u) + 0xF4u), 0u);
    const u32 changed = previous ^ flags;
    const u32 shared = flags & changed;
    put(game, self + 0x20u, changed & ~flags);
    put(game, self + 0x18u, flags);
    put(game, self + 0x1Cu, shared);
    put(game, self + 0x24u, 0u);
    // Three flag words: a shared bit forces the slot to 0x1C and marks +0x24; a slot only this side owns counts down
    // to zero and is then set to 9.
    for (u32 i = 0u; i < 3u; ++i) {
        const u32 mask = word(game, 0x08C8983Cu + 4u * i);
        const u32 own = mask & flags;
        if ((shared & mask) != 0u) {
            put(game, self + 0x24u, word(game, self + 0x24u) | own);
            put(game, self + 0x28u + 4u * i, 0x1Cu);
        } else if (own != 0u) {
            const u32 left = word(game, self + 0x28u + 4u * i) - 1u;
            put(game, self + 0x28u + 4u * i, left);
            if (static_cast<s32>(left) <= 0) {
                put(game, self + 0x24u, word(game, self + 0x24u) | own);
                put(game, self + 0x28u + 4u * i, 9u);
            }
        }
    }
    // Bits 4..7 of the flags: bump the counter at +0x34..+0x40, capped at 60 (`min`, signed).
    for (u32 bit = 4u; bit < 8u; ++bit) {
        const u32 address = self + 0x34u + 4u * (bit - 4u);
        u32 value = 0u;
        if ((flags & (1u << bit)) != 0u) {
            const s32 bumped = s32_at(game, address) + 1;
            value = static_cast<u32>(bumped < 0x3C ? bumped : 0x3C);
        }
        put(game, address, value);
    }
    // Two signed deltas: i = 0 is +0x38 - +0x40, i = 1 is +0x3C - +0x34; squared / 60, at least 0.25, sign restored.
    s32 last = 0;
    for (u32 i = 0u; i < 2u; ++i) {
        const s32 high = s32_at(game, self + 0x40u - 4u * i);
        const s32 low = s32_at(game, self + 0x38u - 4u * i);
        const s32 delta = (i == 0u) ? (low - high) : (high - low);
        last = delta;
        put(game, self + 0x10u + 4u * i, 0u);
        if (delta != 0) {
            float value = static_cast<float>(delta) / 60.0f;
            value = value * value;
            if (value < 0.25f) value = 0.25f;
            value = delta < 0 ? value * -1.0f : value * 1.0f;
            put_float(game, self + 0x10u + 4u * i, value);
        }
    }
    return static_cast<u32>(last);
}

// 0x0897B364 (a0 = object, a1 = a pointer stored at +0x14): constructor — two vtables, a self-linked pair at +0x18, two
// 0x58-byte tables copied from .rodata into +0x94 and +0xEC, the descriptor fields at +0x14A..+0x158, four one-argument
// initialisers at +0x19C..+0x1A8 and blocks of zeroed / 1.0f fields. v0 ends as the 0xFFFFFFFF stored at +0x1F0. The
// mask stored at +0x17C is 0x00FFFFFF (`lui 0xFF; ori 0xFFFF`), not 0xFFFFFFFF: the gate's byte at +0x17F was FF where
// the original had 0.
GT_FUNCTION(0x0897B364u, func_0897B364, Word, (Game &game, u32 self, u32 argument_value)) {
    Frame frame(game, 0x10u);

    func_08A76ACC(game, self);
    const u32 link = self + 0x18u;
    const u32 slot = self + 0x74u;
    put(game, self + 0x00u, 0x08CBB740u);
    put(game, self + 0x18u, link);
    put(game, self + 0x14u, argument_value);
    put(game, link + 4u, link);
    func_08B28DCC(game, self + 0x20u);
    func_08B28D34(game, self + 0x48u);
    put(game, slot + 4u, 0u);
    put(game, slot + 0u, 0u);
    put(game, self + 0x7Cu, 0u);
    put(game, self + 0x80u, 0u);
    put(game, slot + 0x10u, 0u);
    put8(game, self + 0x88u, 0u);
    put(game, self + 0x8Cu, 0u);
    put(game, self + 0x90u, 0u);
    copy_words(game, self + 0x94u, 0x08C8BEACu, 0x50u + 8u);
    copy_words(game, self + 0xECu, 0x08C8BE54u, 0x50u + 8u);
    put16(game, self + 0x14Au, u16_at(game, 0x08C8BE50u));
    put(game, self + 0x14Cu, word(game, 0x08C8BE48u));
    put16(game, self + 0x154u, u16_at(game, 0x08C8BE44u));
    put(game, self + 0x150u, word(game, 0x08C8BE48u + 4u));
    put(game, self + 0x158u, word(game, 0x08C8BE40u));
    put(game, self + 0x168u, 0x0Au);
    put16(game, self + 0x174u, 0x14u);
    put(game, self + 0x16Cu, 0x12Cu);
    put16(game, self + 0x176u, 6u);
    put_float(game, self + 0x170u, 1.0f);
    put(game, self + 0x17Cu, 0x00FFFFFFu);
    put(game, self + 0x144u, 0u);
    put8(game, self + 0x148u, 0u);
    put8(game, self + 0x149u, 0u);
    put16(game, self + 0x156u, 0u);
    put(game, self + 0x15Cu, 0u);
    put8(game, self + 0x160u, 0u);
    put(game, self + 0x164u, 0u);
    put(game, self + 0x178u, 0u);
    put(game, self + 0x180u, 0u);
    put(game, self + 0x184u, self + 0x184u);
    put(game, self + 0x184u + 4u, self + 0x184u);
    put(game, self + 0x18Cu, self + 0x18Cu);
    put(game, self + 0x18Cu + 4u, self + 0x18Cu);
    put(game, self + 0x194u, 0u);
    put8(game, self + 0x198u, 0u);
    for (u32 i = 0u; i < 4u; ++i) func_08A76AA0(game, self + 0x19Cu + 4u * i);
    put_float(game, self + 0x1D4u, 1.0f);
    put(game, self + 0x1ACu, 0u);
    put(game, self + 0x1B0u, 0u);
    put8(game, self + 0x1B4u, 0u);
    put8(game, self + 0x1B5u, 0u);
    put(game, self + 0x1B8u, 0u);
    put_float(game, self + 0x1BCu, 1.0f);
    put(game, self + 0x1C0u, 0u);
    put_float(game, self + 0x1C4u, 1.0f);
    put(game, self + 0x1C8u, 0u);
    put(game, self + 0x1CCu, 0u);
    put_float(game, self + 0x1D0u, 1.0f);
    put(game, self + 0x1E0u, 0u);
    put(game, self + 0x1E0u + 4u, 0u);
    put(game, self + 0x1E0u + 8u, 0u);
    put(game, self + 0x1E0u + 0xCu, 0u);
    put(game, self + 0x1E0u + 0x10u, 0xFFFFFFFFu);
    put8(game, self + 0x200u, 0u);
    put8(game, self + 0x201u, 0u);
    put8(game, self + 0x202u, 0u);
    put8(game, self + 0x203u, 0u);
    put8(game, self + 0x204u, 0u);
    return 0xFFFFFFFFu;
}

} // namespace gt::game
