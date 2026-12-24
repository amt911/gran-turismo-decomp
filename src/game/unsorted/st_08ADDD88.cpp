// Structured rewrites of functions from 08ADDD88 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ADDD88 {

using namespace gt::game::structured;

namespace {

// A list node, or 0 when its key at +8 is negative (the end of the list). v0 is left at that test's result.
static u32 live_node_615(Runtime &rt, AllegrexContext &ctx, u32 node) {
    const bool ended = s32_at(rt, node + 8u) < 0;
    give(ctx, ended ? 1u : 0u);
    return ended ? 0u : node;
}

// Takes `node` out of the ring it links itself into (a node that links to itself is alone).
static void unlink_node_615(Runtime &rt, u32 node) {
    const u32 first = word(rt, node);
    if (first == node) return;
    const u32 next = word(rt, node + 4u);
    put(rt, first + 4u, next);
    const u32 previous = word(rt, node + 4u);
    put(rt, node + 4u, node);
    put(rt, previous, first);
    put(rt, node, node);
}

// Links the (already unlinked) `node` in before the sentinel `ring`.
static void link_front_615(Runtime &rt, u32 ring, u32 node) {
    const u32 head = word(rt, ring);
    put(rt, node + 4u, ring);
    put(rt, head + 4u, node);
    const u32 back = word(rt, node + 4u);
    put(rt, node, head);
    put(rt, back, node);
}

} // namespace

// Initialises the pool at 0x08D40674 for `self` (a0): clears it, asks 0x08AD8960 for the block count of the table
// 0x08C9100C, fills 32 size-range slots, allocates a count*0x100 buffer, sets up the two list heads and fills the free
// list. Answers 1, or 0 when the buffer allocation fails.
void func_08ADDE30(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kPool = 0x08D40674u;
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, guest::memset, {kPool, 0u, 0x2BCu});
    call(rt, ctx, 0x08AD8960u, {self, 0x08C9100Cu, frame.at(0u), 0x20u});
    const u32 count = word(rt, frame.at(0u));
    put(rt, kPool + 0x30u, 0x1000u);
    put(rt, kPool + 0x2Cu, 0x1000u);
    for (u32 slot = 0u; slot < 32u; ++slot) {
        put(rt, kPool + slot * 8u + 0x34u, 0x1000u);
        put(rt, kPool + slot * 8u + 0x38u, 0x1000u);
        put(rt, kPool + slot * 8u + 0x134u, 0u);
        put(rt, kPool + slot * 8u + 0x138u, count - 1u);
    }
    put(rt, kPool + 0x28u, count);
    const u32 buffer = call(rt, ctx, 0x08AD84B4u, {count << 8, 1u});
    put(rt, kPool + 0x24u, buffer);
    if (buffer == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 head_a = kPool + 4u;
    const u32 head_b = kPool + 0x14u;
    put(rt, head_a, head_a);
    put(rt, head_a + 4u, head_a);
    put(rt, head_a + 8u, 0xFFFFFFFFu);
    put(rt, head_a + 0xCu, 0u);
    put(rt, head_b, head_b);
    put(rt, head_b + 4u, head_b);
    put(rt, head_b + 8u, 0xFFFFFFFFu);
    put(rt, head_b + 0xCu, 0u);
    call(rt, ctx, 0x08AD8C18u, {head_b, buffer, word(rt, kPool + 0x28u), 0x100u});
    put(rt, kPool, 1u);
    give(ctx, 1u);
}

// 0x08ADFDE0 (a0 = table index, a1 = value): 0x08ADDCD4(a0, 0x08C91144) names the record; 0x08ADFCEC(record, a1)
// when set. v0 = that answer (0 when the name is not found).
void func_08ADFDE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 found = call(rt, ctx, 0x08ADDCD4u, {argument(ctx, 0), 0x08C91144u});
    if (found != 0u) {
        call(rt, ctx, 0x08ADFCECu, {found, value});
        return;
    }
    give(ctx, found);
}

// Looks up the record that 0x08ADDCD4 finds (key 0x08C9121C). When it exists, the record's byte (signed), halfword (signed),
// word, word and byte (unsigned) go to the pointers a1..t1 that are set; returns 1 when found, else 0.
void func_08AE0BAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 out_byte = argument(ctx, 1);
    const u32 out_half = argument(ctx, 2);
    const u32 out_word = argument(ctx, 3);
    const u32 out_word2 = argument(ctx, 4);
    const u32 out_byte2 = argument(ctx, 5);
    GuestFrame frame(ctx, 0x20u);
    const u32 record = call(rt, ctx, 0x08ADDCD4u, {argument(ctx, 0), 0x08C9121Cu});
    if (record == 0u) {
        give(ctx, 0u);
        return;
    }
    if (out_byte != 0u) put(rt, out_byte, static_cast<u32>(s8_at(rt, record + 0x10u)));
    if (out_half != 0u) put(rt, out_half, static_cast<u32>(s16_at(rt, record + 0x12u)));
    if (out_word != 0u) put(rt, out_word, word(rt, record + 0x14u));
    if (out_word2 != 0u) put(rt, out_word2, word(rt, record + 0x18u));
    if (out_byte2 != 0u) put(rt, out_byte2, u8_at(rt, record + 0x11u));
    give(ctx, 1u);
}

// 0x08AE0CD8 (a0 = the object, a1 = an argument): calls 0x08ADDCD4(object, 0). A zero result returns 0. Otherwise the word at +0xD0 of
// that result is the next object: a zero one returns 0, a nonzero one calls 0x08AD9A04(0, 0, it, object, argument) and
// returns its v0.
void func_08AE0CD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 arg = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 record = call(rt, ctx, 0x08ADDCD4u, {object, 0u});
    if (record == 0u) return;
    const u32 inner = word(rt, record + 0xD0u);
    if (inner == 0u) {
        give(ctx, inner);
        return;
    }
    call(rt, ctx, 0x08AD9A04u, {0u, 0u, inner, object, arg});
}

// 0x08AE1CBC (a0 = table index, a1 = 16-bit value): 0x08ADDCD4(a0, 0x08C913AC) names the record; its half +0xEA = a1.
void func_08AE1CBC(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 found = call(rt, ctx, 0x08ADDCD4u, {argument(ctx, 0), 0x08C913ACu});
    if (found != 0u) put16(rt, found + 0xEAu, value);
    give(ctx, found);
}

} // namespace st_08ADDD88
} // namespace gt::game

GT_DECOMP(0x08ADDE30u, gt::game::st_08ADDD88::func_08ADDE30, gt::ReturnKind::Word);
GT_DECOMP(0x08ADFDE0u, gt::game::st_08ADDD88::func_08ADFDE0, gt::ReturnKind::Word);
GT_DECOMP(0x08AE0BACu, gt::game::st_08ADDD88::func_08AE0BAC, gt::ReturnKind::Word);
GT_DECOMP(0x08AE0CD8u, gt::game::st_08ADDD88::func_08AE0CD8, gt::ReturnKind::Word);
GT_DECOMP(0x08AE1CBCu, gt::game::st_08ADDD88::func_08AE1CBC, gt::ReturnKind::Word);
