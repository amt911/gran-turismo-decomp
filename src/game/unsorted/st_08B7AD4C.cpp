// Structured rewrites of functions from 08B7AD4C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B7AD4C {

using namespace gt::game::structured;

// Allocates a record (0x08B82260(object, 1, count, packed)) at `base` and stores its packed field (bits 20..30 give e, low
// 20 bits plus bit 20 when e != 0), shifted per the count via 0x08B815E4. Writes two out pointers (t0 / t1): out_a gets
// e != 0 ? offset + e - 0x433 : offset - 0x432; out_b gets e != 0 ? 0x35 - offset : level * 32 - 0x08B815DC(entry[level-1], offset).
// `object` is the allocator. Returns base.
void func_08B81F40(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 count = argument(ctx, 2);
    const u32 packed = argument(ctx, 3);
    const u32 out_a = argument(ctx, 4);
    const u32 out_b = argument(ctx, 5);
    GuestFrame frame(ctx, 0x30u);
    const Saved saved(rt, ctx, frame, {{17u, 0x14u}, {22u, 0x28u}, {21u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {16u, 0x10u},
                                    {31u, 0x2Cu}});
    const u32 base = call(rt, ctx, 0x08B82260u, {object, 1u, count, packed});
    const u32 entry = base + 0x14u;
    const u32 e = (packed & 0x7FFFFFFFu) >> 20;
    u32 word4 = packed & 0x000FFFFFu;
    if (e != 0u) word4 |= 0x00100000u;
    put(rt, frame.at(0x4u), word4);
    u32 level;
    u32 offset;
    if (count != 0u) {
        put(rt, frame.at(0x0u), count);
        offset = call(rt, ctx, 0x08B815E4u, {frame.at(0x0u)});
        if (offset == 0u) {
            put(rt, entry, word(rt, frame.at(0x0u)));
            const u32 w4 = word(rt, frame.at(0x4u));
            level = w4 == 0u ? 1u : 2u;
            put(rt, entry + 0x4u, w4);
            put(rt, base + 0x10u, level);
        } else {
            const u32 shifted_low = (word(rt, frame.at(0x4u)) << ((0u - offset) & 31u)) | word(rt, frame.at(0x0u));
            put(rt, entry, shifted_low);
            const u32 shifted = word(rt, frame.at(0x4u)) >> (offset & 31u);
            level = shifted == 0u ? 1u : 2u;
            put(rt, frame.at(0x4u), shifted);
            put(rt, base + 0x10u, level);
            put(rt, entry + 0x4u, shifted);
        }
    } else {
        offset = call(rt, ctx, 0x08B815E4u, {frame.at(0x4u)}) + 0x20u;
        put(rt, base + 0x10u, 1u);
        level = 1u;
        put(rt, entry, word(rt, frame.at(0x4u)));
    }
    if (e != 0u) {
        put(rt, out_a, offset + e - 0x433u);
        put(rt, out_b, 0x35u - offset);
        give(ctx, base);
        return;
    }
    const u32 high_entry = word(rt, entry + level * 4u - 4u);
    put(rt, out_a, offset - 0x432u);
    const u32 adjusted = call(rt, ctx, 0x08B815DCu, {high_entry, offset});
    put(rt, out_b, level * 32u - adjusted);
    give(ctx, base);
}

// Copies `count` (a2) bytes from source (a1) to destination (a0); does nothing when count is zero.
void func_08B83B24(Runtime &rt, AllegrexContext &ctx) {
    u32 source = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    u32 destination = argument(ctx, 0);
    if (count == 0u) return;
    u32 index = 0u;
    do {
        const u32 value = u8_at(rt, source);
        index += 1u;
        const u32 more = index < count ? 1u : 0u;
        put8(rt, destination, value);
        source += 1u;
        destination += 1u;
        if (more == 0u) break;
    } while (true);
    return;
}

// Calls 0x08C7B050(0x08D74100, a, b, c, d, e) when the word at 0x08D740F8 is nonzero, else returns 0x80420100.
void func_08B83F40(Runtime &rt, AllegrexContext &ctx) {
    const u32 a = argument(ctx, 0), b = argument(ctx, 1), c = argument(ctx, 2), d = argument(ctx, 3), e = argument(ctx, 4);
    GuestFrame frame(ctx, 0x10u);
    if (word(rt, 0x08D740F8u) == 0u) {
        give(ctx, 0x80420100u);
        return;
    }
    call(rt, ctx, 0x08C7B050u, {0x08D74100u, a, b, c, d, e});
}

// Asks the object's vtable slots +0x78, then +0x90 and +0xAC (each only while the earlier ones answered 0) and returns 1
// when one of them answered non-zero, else 0.
void func_08B8509C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    if (call_virtual(rt, ctx, self, 0x78u, {self}) != 0u) {
        give(ctx, 1u);
        return;
    }
    if (call_virtual(rt, ctx, self, 0x90u, {self}) != 0u) {
        give(ctx, 1u);
        return;
    }
    if (call_virtual(rt, ctx, self, 0xACu, {self}) != 0u) {
        give(ctx, 1u);
        return;
    }
    give(ctx, 0u);
    return;
}

// Tail-calls the object's virtual function at vtable slot +0xA0 with the same arguments (the object in a0).
void func_08B85200(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 target = word(rt, word(rt, self) + 0xA0u);
    tail_call(ctx, target, {self});
}

// this (a0) has a member at +0x14; holder (a1) holds the object (its word), which must exist (0x08C97BA4 checks otherwise).
// The object's virtual at vtable +0x5C fills a stack record with (record, object); the member takes it (0x08A6A23C) and
// the record is released (0x08A69D68, whose v0 is returned).
void func_08B85860(Runtime &rt, AllegrexContext &ctx) {
    const u32 member = argument(ctx, 0) + 0x14u;
    const u32 holder = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{17u, 0x14u}, {31u, 0x18u}, {16u, 0x10u}});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C97BA4u});
    call_virtual(rt, ctx, object, 0x5Cu, {frame.at(0u), object});
    call(rt, ctx, 0x08A6A23Cu, {member, frame.at(0u)});
    call(rt, ctx, 0x08A69D68u, {frame.at(0u)});
}

} // namespace st_08B7AD4C
} // namespace gt::game

GT_DECOMP(0x08B81F40u, gt::game::st_08B7AD4C::func_08B81F40, gt::ReturnKind::Word);
GT_DECOMP(0x08B83B24u, gt::game::st_08B7AD4C::func_08B83B24, gt::ReturnKind::Word);
GT_DECOMP(0x08B83F40u, gt::game::st_08B7AD4C::func_08B83F40, gt::ReturnKind::Word);
GT_DECOMP(0x08B8509Cu, gt::game::st_08B7AD4C::func_08B8509C, gt::ReturnKind::Word);
GT_DECOMP(0x08B85200u, gt::game::st_08B7AD4C::func_08B85200, gt::ReturnKind::Word);
GT_DECOMP(0x08B85860u, gt::game::st_08B7AD4C::func_08B85860, gt::ReturnKind::Word);
