// Structured rewrites of functions from 08AC4B78 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AC4B78 {

using namespace gt::game::structured;

// Advances the float level at object+0x25A0 by delta f12 against the up rate (+0x25A8) or down rate (+0x25AC), clamped to
// [0, 1]; returns the product of the floats at +0x2598, +0x259C, the level and +0x25A4.
void func_08AC4B78(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const float delta = float_argument(ctx, 0);
    float level;
    const float up_rate = float_at(rt, object + 0x25A8u);
    if (0.0f < up_rate) {
        const float raised = float_at(rt, object + 0x25A0u) + psp_mul(up_rate, delta);
        if (!(1.0f <= raised)) {
            put_float(rt, object + 0x25A0u, raised);
            level = raised;
        } else {
            put_float(rt, object + 0x25A8u, 0.0f);
            put_float(rt, object + 0x25A0u, 1.0f);
            level = 1.0f;
        }
    } else {
        const float down_rate = float_at(rt, object + 0x25ACu);
        level = float_at(rt, object + 0x25A0u);
        if (0.0f < down_rate) {
            const float lowered = level - psp_mul(down_rate, delta);
            if (!(lowered <= 0.0f)) {
                put_float(rt, object + 0x25A0u, lowered);
                level = lowered;
            } else {
                put_float(rt, object + 0x25ACu, 0.0f);
                put_float(rt, object + 0x25A0u, 0.0f);
                put8(rt, object + 0x25B2u, 0u);
                level = 0.0f;
            }
        }
    }
    const float a = float_at(rt, object + 0x2598u);
    const float b = float_at(rt, object + 0x259Cu);
    const float d = float_at(rt, object + 0x25A4u);
    give_float(ctx, psp_mul(psp_mul(a, b), level) * d);
}

// Tail-calls the virtual slot +0x2C of the object at a0 with (object, a1, low byte of a2, 0) and f14 = 0.0; v0 keeps the table.
void func_08AC6C48(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + 0x2Cu);
    give(ctx, table);
    tail_call(ctx, target, {object, argument(ctx, 1), argument(ctx, 2) & 0xFFu, 0u});
}

// Feeds the motion of the object (a0): its target at +0x10 receives +0x1C * +0x20 and +0x1C * +0x24 (0x08AE0520,
// 0x08AE0620), the hook at 0x08CDFA84 gets 0.25 * +0x14, then tail-jumps to 0x08AE06B8(target, f12 = +0x18).
void func_08AD56AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 target = word(rt, self + 0x10u);
    const float scale = float_at(rt, self + 0x1Cu);
    float final_value;
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    call(rt, ctx, 0x08AE0520u, {target}, {scale * float_at(rt, self + 0x20u)});
    call(rt, ctx, 0x08AE0620u, {target}, {scale * float_at(rt, self + 0x24u)});
    const u32 hook = word(rt, 0x08CDFA84u);
    call_pointer(rt, ctx, hook, {target}, {float_at(rt, self + 0x14u) * float_of(0x3E800000u)});
    final_value = float_at(rt, self + 0x18u);
    give(ctx, given(ctx));  // v0 is left as the hook returned it
    call_full(rt, ctx, 0x08AE06B8u, {target}, {final_value});  // the tail jump to 0x08AE06B8 with f12 = +0x18
}

// Registers the record block of `self` (16-byte aligned, accepted by 0x08ADB314): takes the block at 0x08D40648 when its word
// +8 is negative, fills it with the records 0x08ADB33C returns, links it at the head of 0x08D40634. v0 = block[8], or -1.
void func_08ADB508(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    constexpr u32 kFile = 0x08C90D44u;
    constexpr u32 kList = 0x08D40634u;
    constexpr u32 kLogFile = 0x08C90DB0u;
    constexpr u32 kLogAccept = 0x08C90D94u;
    constexpr u32 kLogBlock = 0x08C90D7Cu;
    // The list at kList is circular through +0 and +4.
    const auto unlink = [&](u32 node) {
        const u32 next = word(rt, node);
        if (next == node) return;
        put(rt, next + 4u, word(rt, node + 4u));
        const u32 previous = word(rt, node + 4u);
        put(rt, node + 4u, node);
        put(rt, previous, next);
        put(rt, node, node);
    };
    if ((self & 0xFu) != 0u) {
        if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u)
            call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), kFile, 0x12Eu, kLogFile, self});
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    if (call(rt, ctx, 0x08ADB314u, {self}) == 0u) {
        if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u)
            call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), kFile, 0x136u, kLogAccept, self});
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    call(rt, ctx, 0x08AEB808u);
    const u32 head = word(rt, 0x08D40648u);
    const u32 block = s32_at(rt, head + 8u) < 0 ? head : 0u;
    if (block != 0u) unlink(block);
    call(rt, ctx, 0x08AEB82Cu);
    if (block == 0u) {
        if ((word(rt, 0x08CDFB3Cu) & 2u) != 0u)
            call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB44u), kFile, 0x147u, kLogBlock});
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    put(rt, block + 0xCu, 1u);
    put8(rt, block + 0x10u, 0u);
    put(rt, block + 0x14u, self);
    const u32 base = word(rt, self + 4u);
    put(rt, block + 0x18u, base != 0u ? self + base : 0u);
    const auto lookup = [&](u32 tag, u32 out) { return call(rt, ctx, 0x08ADB33Cu, {self, tag, out}); };
    // The record at record_offset and a copy of its word +4 at value_offset.
    const auto lookup_pair = [&](u32 record_offset, u32 value_offset, u32 tag) {
        const u32 record = lookup(tag, 0u);
        put(rt, block + record_offset, record);
        put(rt, block + value_offset, record != 0u ? word(rt, record + 4u) : 0u);
    };
    lookup_pair(0x1Cu, 0x20u, 0x444E4752u);  // "RNGD"
    put(rt, block + 0x24u, lookup(0x45564157u, 0u));  // "WAVE": its +4 copy is made after the next two lookups
    put(rt, block + 0x2Cu, lookup(0x52555357u, 0u));  // "WSUR"
    const u32 marker = lookup(0x4B524D57u, 0u);       // "WMRK"
    const u32 wave = word(rt, block + 0x24u);
    put(rt, block + 0x28u, marker);
    put(rt, block + 0x30u, wave != 0u ? word(rt, wave + 4u) : 0u);
    lookup_pair(0x34u, 0x38u, 0x44514553u);  // "SEQD"
    const u32 found_name = lookup(0x454D414Eu, frame.at(0u));  // "NAME", size written to the stack
    put(rt, block + 0x3Cu, found_name);
    const u32 field = found_name != 0u ? word(rt, found_name + 4u) : 0u;
    const u32 name = word(rt, block + 0x3Cu);
    put(rt, block + 0x40u, field);
    put(rt, block + 0x44u, name != 0u ? (word(rt, name) & 1u) : 0u);
    put(rt, block + 0x48u, name != 0u && (word(rt, name) & 2u) != 0u ? name + field * 8u + 8u : 0u);
    put(rt, block + 0x4Cu, name + word(rt, frame.at(0u)));
    // The "ADSR" lookup still has the name record in a3.
    const u32 adsr = call(rt, ctx, 0x08ADB33Cu, {self, 0x52534441u, 0u, name});
    put(rt, block + 0x50u, adsr);
    put(rt, block + 0x54u, adsr != 0u ? word(rt, adsr + 4u) : 0u);
    lookup_pair(0x58u, 0x5Cu, 0x53535542u);  // "BUSS"
    lookup_pair(0x60u, 0x64u, 0x50535542u);  // "BUSP"
    lookup_pair(0x68u, 0x6Cu, 0x464E4F43u);  // "CONF"
    lookup_pair(0x70u, 0x74u, 0x454E5554u);  // "TUNE"
    for (u32 offset = 0x78u; offset <= 0x88u; offset += 4u) put(rt, block + offset, 0u);
    call(rt, ctx, 0x08B36018u, {block + 0x8Cu, 0u, 0x10Cu});
    put(rt, block + 0x198u, 0u);
    for (u32 i = 0u; i < 4u; ++i) put16(rt, block + 0x19Cu + i * 2u, u16_at(rt, block + 8u));
    put16(rt, block + 0x12u, 0xFFFFu);
    put(rt, block + 0x1A4u, 0u);
    call(rt, ctx, 0x08AEB808u);
    unlink(block);
    const u32 first = word(rt, kList);
    put(rt, block + 4u, kList);
    put(rt, first + 4u, block);
    const u32 link = word(rt, block + 4u);
    put(rt, block, first);
    put(rt, link, block);
    call(rt, ctx, 0x08ADD5E0u, {block, 0x08D40000u, kList});
    call(rt, ctx, 0x08AEB82Cu);
    const u32 found = call(rt, ctx, 0x08ADDB18u, {self});
    if (found != 0u) call(rt, ctx, 0x08ADB938u, {word(rt, block + 8u), found});
    if (word(rt, block + 0x70u) != 0u) call(rt, ctx, 0x08AE2088u, {1u});
    give(ctx, word(rt, block + 8u));
}

// Walks from the node at self+4 while its +8 word is non-negative, calling 0x08AE6DCC on it; v0 = 1 when the loop ends.
void func_08AE6E4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    for (;;) {
        const u32 node = word(rt, self + 0x4u);
        if (static_cast<s32>(word(rt, node + 0x8u)) < 0) break;
        call(rt, ctx, 0x08AE6DCCu, {node});
    }
    give(ctx, 1u);
}

// (object): tail-jumps to the virtual method at slot +8 of the object's vtable, with the same argument; v0 keeps the table.
void func_08AF26B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + 8u);
    give(ctx, table);
    tail_call(ctx, target, {object});
}

} // namespace st_08AC4B78
} // namespace gt::game

GT_DECOMP(0x08AC4B78u, gt::game::st_08AC4B78::func_08AC4B78, gt::ReturnKind::Float);
GT_DECOMP(0x08AC6C48u, gt::game::st_08AC4B78::func_08AC6C48, gt::ReturnKind::Word);
GT_DECOMP(0x08AD56ACu, gt::game::st_08AC4B78::func_08AD56AC, gt::ReturnKind::Word);
GT_DECOMP(0x08ADB508u, gt::game::st_08AC4B78::func_08ADB508, gt::ReturnKind::Word);
GT_DECOMP(0x08AE6E4Cu, gt::game::st_08AC4B78::func_08AE6E4C, gt::ReturnKind::Word);
GT_DECOMP(0x08AF26B0u, gt::game::st_08AC4B78::func_08AF26B0, gt::ReturnKind::Word);
