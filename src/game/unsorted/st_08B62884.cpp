// Structured rewrites of functions from 08B62884 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B62884 {

using namespace gt::game::structured;

// Compares the words at +4 of a0 and a1: when they differ returns 0; when equal writes 6 at a3+4, 8 at a3+0xC and a2 at a3, and returns 1.
void func_08B62884(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    const u32 base = argument(ctx, 2);
    const u32 out = argument(ctx, 3);
    if (word(rt, first + 4u) != word(rt, second + 4u)) {
        give(ctx, 0u);
        return;
    }
    put(rt, out + 4u, 6u);
    put(rt, out + 0xCu, 8u);
    put(rt, out, base);
    give(ctx, 1u);
}

// a0 = list owner, a1 = key, a2 = optional base object, a3 = result block {+0 kind, +4 status, +8 flags, +0xC object}.
// Asks 0x08B62884 first (non-zero: done, v0 = 1); otherwise walks the owner's entries (count at +0xC, entry i = {object +0x10+8i,
// info +0x14+8i}) from the last one down, asking each entry's object (virtual +0x18) to fill a stack record, and merges it into a3.
// v0 = 1 on every early exit, otherwise (status word at a3 + 4) != 0.
void func_08B62A04(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 base = argument(ctx, 2);
    const u32 out = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    if (call(rt, ctx, 0x08B62884u, {owner, key, base, out}) != 0u) {
        give(ctx, 1u);
        return;
    }
    u32 flags = word(rt, out + 8u);
    if ((flags & 0x10u) != 0u) flags = word(rt, owner + 8u);
    const u32 count = word(rt, owner + 0xCu);
    for (u32 done = 0u; done != count; ++done) {
        const u32 entry = owner + 0x10u + 8u * (count - 1u - done);
        const u32 info = word(rt, entry + 4u);
        const u32 delta = static_cast<u32>(static_cast<s32>(info) >> 8);
        const u32 bit1 = (info >> 1) & 1u;
        const u32 bit0 = info & 1u;
        put(rt, frame.at(0u), 0u);
        put(rt, frame.at(4u), 0u);
        put(rt, frame.at(8u), flags);
        put(rt, frame.at(0xCu), 0u);
        if (bit1 == 0u && (flags & 1u) == 0u) continue;
        u32 adjusted = 0u;
        if (base != 0u) {
            adjusted = base + delta;
            if (bit0 != 0u) adjusted = base + word(rt, word(rt, base) + delta);
        }
        const u32 object = word(rt, entry);
        if (call_virtual(rt, ctx, object, 0x18u, {object, key, adjusted, frame.at(0u)}) == 0u) continue;
        if (word(rt, frame.at(0xCu)) == 8u && bit0 != 0u) put(rt, frame.at(0xCu), object);
        u32 record_flags = word(rt, frame.at(4u));
        if (static_cast<s32>(record_flags) >= 4 && bit1 == 0u) {
            record_flags &= ~2u;
            put(rt, frame.at(4u), record_flags);
        }
        const u32 previous = word(rt, out + 0xCu);
        if (previous == 0u) {
            const u32 kind = word(rt, frame.at(0u));
            const u32 merged_flags = word(rt, frame.at(4u));
            const u32 merged_object = word(rt, frame.at(0xCu));
            put(rt, out + 8u, word(rt, frame.at(8u)));
            put(rt, out, kind);
            put(rt, out + 0xCu, merged_object);
            put(rt, out + 4u, merged_flags);
            if (static_cast<s32>(merged_flags) < 4) {
                give(ctx, 1u);
                return;
            }
            if ((merged_flags & 2u) != 0u) {
                if ((word(rt, owner + 8u) & 1u) == 0u) {
                    give(ctx, 1u);
                    return;
                }
            } else {
                if ((merged_flags & 1u) == 0u || (word(rt, owner + 8u) & 2u) == 0u) {
                    give(ctx, 1u);
                    return;
                }
            }
            continue;
        }
        const u32 current_kind = word(rt, out);
        const u32 record_kind = word(rt, frame.at(0u));
        if (current_kind != record_kind) {
            put(rt, out + 4u, 2u);
            put(rt, out, 0u);
            give(ctx, 1u);
            return;
        }
        if (current_kind == 0u) {
            const u32 record_object = word(rt, frame.at(0xCu));
            if (record_object == 8u || previous == 8u || word(rt, record_object + 4u) != word(rt, previous + 4u)) {
                put(rt, out + 4u, 2u);
                give(ctx, 1u);
                return;
            }
        }
        put(rt, out + 4u, word(rt, out + 4u) | word(rt, frame.at(4u)));
    }
    give(ctx, word(rt, out + 4u) != 0u ? 1u : 0u);
}

// Tail-calls 0x08C7AAC0(word at 0x08D721B8, 1).
void func_08B64344(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    give(ctx, 0x08D70000u);
    tail_call(ctx, 0x08C7AAC0u, {word(rt, 0x08D721B8u), 1u});
}

// this = a0. When byte this[0] is 0: 0x08B64260(), 0x08B643A8(this) and, when that answers 0, 0x08B64344(); v0 = v1 = 1 when
// 0x08B643A8 answered non-zero, else 0. A non-zero byte leaves with v0 = v1 = 0 at once.
void func_08B6441C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    if (s8_at(rt, self) != 0) {
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, 0x08B64260u);
    if (call(rt, ctx, 0x08B643A8u, {self}) != 0u) {
        give_pair(ctx, 1u, 1u);
        return;
    }
    call(rt, ctx, 0x08B64344u);
    give_pair(ctx, 0u, 0u);
}

// size = a0. The allocator: n = size or 1; guest::malloc(n) answers the block; while it answers 0 the new-handler word at
// 0x08D721B4 is called when set (otherwise v0 = 0) and the allocation retried.
void func_08B644BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 size = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 count = size != 0u ? size : 1u;
    u32 block = call(rt, ctx, guest::malloc, {count});
    while (block == 0u) {
        const u32 handler = word(rt, 0x08D721B4u);
        if (handler == 0u) {
            give(ctx, 0u);
            return;
        }
        give(ctx, handler);
        call_pointer(rt, ctx, handler);
        block = call(rt, ctx, guest::malloc, {count});
    }
}

// object = a0. The item [0x08B5C2B0(0x08D721D4) * 4 + object[0][1]] of the array (object[0] is a descriptor whose word 1 points
// to the table). v0 = that item.
void func_08B64C80(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 index = call(rt, ctx, 0x08B5C2B0u, {0x08D721D4u});
    const u32 descriptor = word(rt, object);
    const u32 table = word(rt, descriptor + 4u);
    give(ctx, word(rt, table + index * 4u));
}

// object = a0. Installs the vtable at 0x08CDC170, initialises the member at object + 8 through 0x08B61BC8, releases the pointer
// at object + 0x18 through 0x08B61FC0 when the byte at object + 0xC is set and the pointer is there, calls 0x08B5C280 on the
// object and tail-calls 0x08B64654 with a0 = the object.
void func_08B64F08(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, object, 0x08CDC170u);
        call(rt, ctx, 0x08B61BC8u, {object + 8u});
        if (u8_at(rt, object + 0xCu) != 0u) {
            const u32 pointer = word(rt, object + 0x18u);
            if (pointer != 0u) call(rt, ctx, 0x08B61FC0u, {pointer});
        }
        call(rt, ctx, 0x08B5C280u, {object});
    }
    tail_call(ctx, 0x08B64654u, {object});
}

// Calls 0x08B60804(0x08D72B98, 1) and returns its result plus 4.
void func_08B655C4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    give(ctx, call(rt, ctx, 0x08B60804u, {0x08D72B98u, 1u}) + 4u);
}

// The float math wrapper around exp (f12 = x): reports overflow and underflow through matherr or errno.
void func_08B67100(Runtime &rt, AllegrexContext &ctx) {
    const float x = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x50u);
    float result = call_float(rt, ctx, 0x08B6AB30u, {}, {x});
    const u32 version = word(rt, 0x08C96698u);
    if (version == 0xFFFFFFFFu || call(rt, ctx, 0x08B6EC94u, {}, {x}) == 0u) {
        give_float(ctx, result);
        return;
    }
    bool overflow = false;
    if (float_at(rt, 0x08CB62BCu) < x) {
        put(rt, frame.at(0u), 3u);
        put(rt, frame.at(4u), 0x08CB5E54u);
        put(rt, frame.at(0x20u), 0u);
        const u32 low = call(rt, ctx, 0x08B70F28u, {}, {x});
        const u32 high = given_high(ctx);
        put(rt, frame.at(8u), low);
        put(rt, frame.at(0xCu), high);
        put(rt, frame.at(0x10u), low);
        put(rt, frame.at(0x14u), high);
        if (version == 0u) {
            put(rt, frame.at(0x18u), word(rt, 0x08CB6600u));
            put(rt, frame.at(0x1Cu), word(rt, 0x08CB6604u));
        } else {
            put(rt, frame.at(0x18u), word(rt, 0x08C96690u));
            put(rt, frame.at(0x1Cu), word(rt, 0x08C96694u));
            overflow = true;
        }
    } else if (x < float_at(rt, 0x08CB62C0u)) {
        put(rt, frame.at(0u), 4u);
        put(rt, frame.at(4u), 0x08CB5E54u);
        put(rt, frame.at(0x20u), 0u);
        const u32 low = call(rt, ctx, 0x08B70F28u, {}, {x});
        const u32 high = given_high(ctx);
        put(rt, frame.at(8u), low);
        put(rt, frame.at(0xCu), high);
        put(rt, frame.at(0x10u), low);
        put(rt, frame.at(0x14u), high);
        put(rt, frame.at(0x18u), 0u);
        put(rt, frame.at(0x1Cu), 0u);
        overflow = true;
    } else {
        give_float(ctx, result);
        return;
    }
    if (!overflow) {
        if (call(rt, ctx, 0x08B6E524u, {frame.at(0u)}) != 0u && word(rt, frame.at(0x20u)) != 0u) {
            const u32 errno_address = call(rt, ctx, 0x08B77D40u);
            const u32 error = word(rt, frame.at(0x20u));
            const u32 low = word(rt, frame.at(0x18u));
            const u32 high = word(rt, frame.at(0x1Cu));
            put(rt, errno_address, error);
            result = call_float(rt, ctx, 0x08B71EC8u, {low, high});
            give_float(ctx, result);
            return;
        }
    }
    const u32 errno_address = call(rt, ctx, 0x08B77D40u);
    put(rt, errno_address, 0x22u);
    if (word(rt, frame.at(0x20u)) != 0u) {
        const u32 second_address = call(rt, ctx, 0x08B77D40u);
        const u32 error = word(rt, frame.at(0x20u));
        const u32 low = word(rt, frame.at(0x18u));
        const u32 high = word(rt, frame.at(0x1Cu));
        put(rt, second_address, error);
        result = call_float(rt, ctx, 0x08B71EC8u, {low, high});
        give_float(ctx, result);
        return;
    }
    result = call_float(rt, ctx, 0x08B71EC8u, {word(rt, frame.at(0x18u)), word(rt, frame.at(0x1Cu))});
    give_float(ctx, result);
}

// log2 of the float x = f12 in two steps: the exponent is split out of the bit pattern (a denormal is first scaled by the
// constant at 0x08CB63FC, exponent offset -25) and 0x08B6AF7C gives the mantissa part; the answer is
// mantissa * 0x08CB6400 + exponent * 0x08CB6404 + exponent * 0x08CB6408. Zero, negative values and inf/NaN take the
// PSP's special-value paths.
void func_08B6B238(Runtime &rt, AllegrexContext &ctx) {
    const float x = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    u32 bits = bits_of(x);
    if ((bits & 0x7FFFFFFFu) == 0u) {
        give_float(ctx, float_at(rt, 0x08CB63F8u) / 0.0f);
        return;
    }
    if (static_cast<s32>(bits) < 0) {
        give_float(ctx, (x - x) / 0.0f);
        return;
    }
    if (static_cast<s32>(0x7F7FFFFFu) < static_cast<s32>(bits)) {
        give_float(ctx, x + x);
        return;
    }
    u32 adjust = 0u;
    if (static_cast<s32>(0x007FFFFFu) < static_cast<s32>(bits)) {
        const float scaled = x * float_at(rt, 0x08CB63FCu);
        bits = bits_of(scaled);
        adjust = 0xFFFFFFE7u;
    }
    u32 exponent = adjust + static_cast<u32>(static_cast<s32>(bits) >> 23);
    exponent -= 0x7Fu;
    const u32 underflow = exponent >> 31;
    const u32 mantissa_bits = (bits & 0x7FFFFFu) | ((0x7Fu - underflow) << 23);
    exponent += underflow;
    const float exponent_float = static_cast<float>(static_cast<s32>(exponent));
    give_float(ctx, float_of(exponent));
    const float mantissa = call_float(rt, ctx, 0x08B6AF7Cu, {}, {float_of(mantissa_bits), exponent_float});
    give_float(ctx, exponent_float * float_at(rt, 0x08CB6400u) + mantissa * float_at(rt, 0x08CB6404u) +
                         exponent_float * float_at(rt, 0x08CB6408u));
}

// (a0, a1): returns the pair v0 = a0, v1 = a3 = a1 & 0x7FFFFFFF.
void func_08B6E268(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    const u32 low = argument(ctx, 0);
    const u32 high = argument(ctx, 1) & 0x7FFFFFFFu;
    give_pair(ctx, low, high);
}

// Returns ((a1 & 0x7FFFFFFF) + 0x80100000) >> 31 (the new a1 is the masked value plus 0x80100000).
void func_08B6E27C(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    const u32 value = (argument(ctx, 1) & 0x7FFFFFFFu) + 0x80100000u;
    give(ctx, value >> 31);
}

} // namespace st_08B62884
} // namespace gt::game

GT_DECOMP(0x08B62884u, gt::game::st_08B62884::func_08B62884, gt::ReturnKind::Word);
GT_DECOMP(0x08B62A04u, gt::game::st_08B62884::func_08B62A04, gt::ReturnKind::Word);
GT_DECOMP(0x08B64344u, gt::game::st_08B62884::func_08B64344, gt::ReturnKind::Word);
GT_DECOMP(0x08B6441Cu, gt::game::st_08B62884::func_08B6441C, gt::ReturnKind::Word);
GT_DECOMP(0x08B644BCu, gt::game::st_08B62884::func_08B644BC, gt::ReturnKind::Word);
GT_DECOMP(0x08B64C80u, gt::game::st_08B62884::func_08B64C80, gt::ReturnKind::Word);
GT_DECOMP(0x08B64F08u, gt::game::st_08B62884::func_08B64F08, gt::ReturnKind::Word);
GT_DECOMP(0x08B655C4u, gt::game::st_08B62884::func_08B655C4, gt::ReturnKind::Word);
GT_DECOMP(0x08B67100u, gt::game::st_08B62884::func_08B67100, gt::ReturnKind::Float);
GT_DECOMP(0x08B6B238u, gt::game::st_08B62884::func_08B6B238, gt::ReturnKind::Float);
GT_DECOMP(0x08B6E268u, gt::game::st_08B62884::func_08B6E268, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08B6E27Cu, gt::game::st_08B62884::func_08B6E27C, gt::ReturnKind::Word);
