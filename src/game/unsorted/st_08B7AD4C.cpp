// Structured rewrites of functions from 08B7AD4C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B7AD4C {

using namespace gt::game::structured;

// Advances the 64-bit state at self + 0xA8 by one LCG step (multiplier 0x5851F42D4C957F2D, +1) and returns bit 31 of the
// new high word masked off (the high word with its sign bit cleared). self comes from 0x08B796C4 (a reentrancy helper).
void func_08B7AD4C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B796C4u);
    const u32 self = call(rt, ctx, 0x08B796C4u);
    const u32 low = word(rt, self + 0xA8u);
    const u32 high = word(rt, self + 0xACu);
    const u64 product = static_cast<u64>(low) * 0x4C957F2Du;
    const u32 product_low = static_cast<u32>(product);
    const u32 product_high = static_cast<u32>(product >> 32);
    const u32 next_low = product_low + 1u;
    const u32 carry = next_low < product_low ? 1u : 0u;
    const u32 accumulated = product_high + low * 0x5851F42Du + high * 0x4C957F2Du;
    const u32 next_high = carry + accumulated;
    put(rt, self + 0xA8u, next_low);
    put(rt, self + 0xACu, next_high);
    call(rt, ctx, 0x08B796C4u, {next_low, next_high, carry, product_high, accumulated, 0x4C957F2Du, low, high});
    const u32 high_now = word(rt, given(ctx) + 0xACu);
    give(ctx, high_now & 0x7FFFFFFFu);
}

// newlib __srefill(fp): ensures the FILE's reent is initialised (0x08B796C4 / 0x08B78430), then refills its read buffer:
// EOF or not-readable flags give -1; a write stream is flushed (0x08B7807C) and switched to reading; a pending ungetc buffer
// (+0x30, not the inline one at +0x40) is freed (0x08B354A4) and its saved count (+0x3C) resumed; the buffer is made
// (0x08B797F0) if missing, line/unbuffered streams flush the others (0x08B794F4), and the read hook (+0x20) fills it.
// Returns 0 on success, -1 on EOF (flag 0x20) or error (flag 0x40).
void func_08B7B0CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 fp = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 reent = call(rt, ctx, 0x08B796C4u, {fp});
    if (word(rt, reent + 0x38u) == 0u) {
        const u32 again = call(rt, ctx, 0x08B796C4u);
        call(rt, ctx, 0x08B78430u, {again});
    }
    const u32 flags = u16_at(rt, fp + 0xCu);
    put(rt, fp + 0x4u, 0u);
    if ((flags & 0x20u) != 0u) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    if ((flags & 0x4u) == 0u) {
        if ((flags & 0x10u) == 0u) {
            give(ctx, 0xFFFFFFFFu);
            return;
        }
        if ((flags & 0x8u) != 0u) {
            if (call(rt, ctx, 0x08B7807Cu, {fp}) != 0u) {
                give(ctx, 0xFFFFFFFFu);
                return;
            }
            const u32 now = u16_at(rt, fp + 0xCu);
            put(rt, fp + 0x8u, 0u);
            const u32 cleared = now & ~0x8u;
            put16(rt, fp + 0xCu, cleared);
            put(rt, fp + 0x18u, 0u);
            put16(rt, fp + 0xCu, cleared | 0x4u);
        } else {
            put16(rt, fp + 0xCu, flags | 0x4u);
        }
    } else {
        const u32 ungetc = word(rt, fp + 0x30u);
        if (ungetc != 0u) {
            if (ungetc != fp + 0x40u) {
                const u32 owner = call(rt, ctx, 0x08B796C4u, {fp});
                call(rt, ctx, 0x08B354A4u, {owner, word(rt, fp + 0x30u)});
            }
            const u32 saved_count = word(rt, fp + 0x3Cu);
            put(rt, fp + 0x30u, 0u);
            put(rt, fp + 0x4u, saved_count);
            if (saved_count != 0u) {
                put(rt, fp + 0x0u, word(rt, fp + 0x38u));
                give(ctx, 0u);
                return;
            }
        }
    }
    if (word(rt, fp + 0x10u) == 0u) call(rt, ctx, 0x08B797F0u, {fp});
    if ((u16_at(rt, fp + 0xCu) & 0x3u) != 0u) {
        call(rt, ctx, 0x08B794F4u, {word(rt, 0x08CE0E60u), 0x08B7B0A8u});
    }
    const u32 base = word(rt, fp + 0x10u);
    put(rt, fp + 0x0u, base);
    const u32 hook = word(rt, fp + 0x20u);
    const u32 got = call_pointer(rt, ctx, hook, {word(rt, fp + 0x1Cu), base, word(rt, fp + 0x14u)});
    put(rt, fp + 0x4u, got);
    u32 bits = static_cast<u32>(s16_at(rt, fp + 0xCu)) & ~0x2000u;
    put16(rt, fp + 0xCu, bits);
    if (static_cast<s32>(got) > 0) {
        give(ctx, 0u);
        return;
    }
    if (got != 0u) {
        bits |= 0x40u;
        put16(rt, fp + 0xCu, bits);
        put(rt, fp + 0x4u, 0u);
    } else {
        bits |= 0x20u;
        put16(rt, fp + 0xCu, bits);
    }
    give(ctx, 0xFFFFFFFFu);
}

// Multiplies the count words of the growable array `record` (count +0x10, capacity +8, data +0x14) by `multiplier` with a
// carry `carry` through the 16-bit halves; a nonzero final carry is appended (growing via 0x08B82260 / memcpy / 0x08B82318).
// `owner` is the allocator object. Returns the array (its new block after a growth).
void func_08B81378(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    u32 record = argument(ctx, 1);
    const u32 multiplier = argument(ctx, 2);
    u32 carry = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{20u, 0x10u}, {19u, 0xCu}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0x14u}, {16u, 0x0u}});
    const u32 count = word(rt, record + 0x10u);
    u32 data = record + 0x14u;
    u32 index = 0u;
    bool more;
    do {
        const u32 element = word(rt, data);
        index += 1u;
        more = index < count;
        const u64 low_product = static_cast<u64>(carry) + static_cast<u64>(element & 0xFFFFu) * multiplier;
        const u32 low_part = static_cast<u32>(low_product);
        const u64 high_product_sum = static_cast<u64>(low_part >> 16) + static_cast<u64>(element >> 16) * multiplier;
        const u32 product = static_cast<u32>(high_product_sum);
        put(rt, data, (product << 16) + (low_part & 0xFFFFu));
        carry = product >> 16;
        data += 4u;
    } while (more);
    if (carry != 0u) {
        if (!(static_cast<s32>(count) < static_cast<s32>(word(rt, record + 8u)))) {
            const u32 block = call(rt, ctx, 0x08B82260u, {owner, word(rt, record + 4u) + 1u});
            call(rt, ctx, guest::memcpy, {block + 0xCu, record + 0xCu, (count << 2) + 8u});
            call(rt, ctx, 0x08B82318u, {owner, record});
            record = block;
        }
        put(rt, record + count * 4u + 0x14u, carry);
        put(rt, record + 0x10u, count + 1u);
    }
    give(ctx, record);
}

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

// Forwards to 0x08C7B020(0x08D74100, a0, a1, a2, a3, t0, t1, t2) when the module at 0x08D740F8 is up, else returns 0x80420100.
void func_08B840F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 arg0 = argument(ctx, 0), arg1 = argument(ctx, 1), arg2 = argument(ctx, 2), arg3 = argument(ctx, 3);
    const u32 arg4 = argument(ctx, 4), arg5 = argument(ctx, 5), arg6 = argument(ctx, 6);
    GuestFrame frame(ctx, 0x10u);
    if (word(rt, 0x08D740F8u) == 0u) {
        give(ctx, 0x80420100u);
        return;
    }
    call(rt, ctx, 0x08C7B020u, {0x08D74100u, arg0, arg1, arg2, arg3, arg4, arg5, arg6});
}

// Forwards to 0x08C7B090(0x08D74100, a0, a1, a2, a3, t0, t1, t2) when the module at 0x08D740F8 is up, else returns 0x80420100.
void func_08B84164(Runtime &rt, AllegrexContext &ctx) {
    const u32 arg0 = argument(ctx, 0), arg1 = argument(ctx, 1), arg2 = argument(ctx, 2), arg3 = argument(ctx, 3);
    const u32 arg4 = argument(ctx, 4), arg5 = argument(ctx, 5), arg6 = argument(ctx, 6);
    GuestFrame frame(ctx, 0x10u);
    if (word(rt, 0x08D740F8u) == 0u) {
        give(ctx, 0x80420100u);
        return;
    }
    call(rt, ctx, 0x08C7B090u, {0x08D74100u, arg0, arg1, arg2, arg3, arg4, arg5, arg6});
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

GT_DECOMP(0x08B7AD4Cu, gt::game::st_08B7AD4C::func_08B7AD4C, gt::ReturnKind::Word);
GT_DECOMP(0x08B7B0CCu, gt::game::st_08B7AD4C::func_08B7B0CC, gt::ReturnKind::Word);
GT_DECOMP(0x08B81378u, gt::game::st_08B7AD4C::func_08B81378, gt::ReturnKind::Word);
GT_DECOMP(0x08B81F40u, gt::game::st_08B7AD4C::func_08B81F40, gt::ReturnKind::Word);
GT_DECOMP(0x08B83B24u, gt::game::st_08B7AD4C::func_08B83B24, gt::ReturnKind::Word);
GT_DECOMP(0x08B83F40u, gt::game::st_08B7AD4C::func_08B83F40, gt::ReturnKind::Word);
GT_DECOMP(0x08B840F8u, gt::game::st_08B7AD4C::func_08B840F8, gt::ReturnKind::Word);
GT_DECOMP(0x08B84164u, gt::game::st_08B7AD4C::func_08B84164, gt::ReturnKind::Word);
GT_DECOMP(0x08B8509Cu, gt::game::st_08B7AD4C::func_08B8509C, gt::ReturnKind::Word);
GT_DECOMP(0x08B85200u, gt::game::st_08B7AD4C::func_08B85200, gt::ReturnKind::Word);
GT_DECOMP(0x08B85860u, gt::game::st_08B7AD4C::func_08B85860, gt::ReturnKind::Word);
