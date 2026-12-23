// Structured rewrites of functions from 08B6300C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B6300C {

using namespace gt::game::structured;

// __vmi_class_type_info::__do_dyncast (libstdc++): a0 type, a1 src2dst, a2 access path, a3 dst type, t0 object, t1 src type, t2 src pointer,
// t3 result {+0 dst_ptr, +4 whole2dst, +8 whole2src, +0xC dst2src, +0x10 details}. Walks the bases, last first; returns "ambiguous".
void func_08B6300C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 src2dst = argument(ctx, 1);
    const u32 access_path = argument(ctx, 2);
    const u32 dst_type = argument(ctx, 3);
    const u32 object = argument(ctx, 4);
    const u32 src_type = argument(ctx, 5);
    const u32 src_ptr = argument(ctx, 6);
    const u32 result = argument(ctx, 7);
    GuestFrame frame(ctx, 0x70u);
    const u32 inner = frame.at(0u);  // the result record of one base

    if ((word(rt, result + 0x10u) & 0x10u) != 0u) put(rt, result + 0x10u, word(rt, self + 8u));

    if (object == src_ptr && word(rt, self + 4u) == word(rt, src_type + 4u)) {
        put(rt, result + 8u, access_path);
        give(ctx, 0u);
        return;
    }
    if (word(rt, self + 4u) == word(rt, dst_type + 4u)) {
        put(rt, result + 4u, access_path);
        put(rt, result, object);
        if (signed_of(src2dst) >= 0) {
            put(rt, result + 0xCu, src_ptr != object + src2dst ? 1u : 6u);
        } else if (src2dst == 0xFFFFFFFEu) {
            put(rt, result + 0xCu, 1u);
        }
        give(ctx, 0u);
        return;
    }

    // What kind of path leads from `candidate` to src_ptr, when the other side's kind is `other`.
    const auto settle = [&](u32 other, u32 candidate) -> u32 {
        if (signed_of(other) >= 4 && !((other & 1u) != 0u && (word(rt, self + 8u) & 2u) != 0u)) return 1u;
        if (signed_of(src2dst) >= 0) return src_ptr == candidate + src2dst ? 6u : 1u;
        if (src2dst == 0xFFFFFFFEu) return 1u;
        return call_virtual(rt, ctx, dst_type, 0x20u, {dst_type, src2dst, candidate, src_type, src_ptr});
    };

    const u32 base_count = word(rt, self + 0xCu);
    u32 ambiguous = 0u;
    for (u32 done = 0u; done != base_count; ++done) {
        const u32 base = self + 0x10u + (base_count - 1u - done) * 8u;  // {+0 type, +4 offset and flags}
        const u32 offset_flags = word(rt, base + 4u);
        const u32 details = word(rt, result + 0x10u);
        put(rt, inner, 0u);
        put(rt, inner + 4u, 0u);
        put(rt, inner + 8u, 0u);
        put(rt, inner + 0xCu, 0u);
        put(rt, inner + 0x10u, details);
        u32 path = access_path;
        u32 offset = static_cast<u32>(signed_of(offset_flags) >> 8);
        if ((offset_flags & 1u) != 0u) {  // virtual base: the offset is in the vtable
            path |= 1u;
            offset = word(rt, word(rt, object) + offset);
        }
        const u32 base_ptr = object + offset;
        if ((offset_flags & 2u) == 0u) {  // not a public base
            if (src2dst == 0xFFFFFFFEu && (details & 3u) == 0u) continue;
            path &= ~2u;
        }

        const u32 base_type = word(rt, base);
        const u32 base_ambiguous = call_virtual(rt, ctx, base_type, 0x1Cu,
                                                {base_type, src2dst, path, dst_type, base_ptr, src_type, src_ptr, inner});
        const u32 whole2src = word(rt, result + 8u) | word(rt, inner + 8u);
        u32 new_kind = word(rt, inner + 0xCu);
        put(rt, result + 8u, whole2src);
        if (new_kind == 6u || new_kind == 2u) {
            const u32 found = word(rt, inner);
            const u32 whole2dst = word(rt, inner + 4u);
            put(rt, result + 0xCu, new_kind);
            put(rt, result, found);
            put(rt, result + 4u, whole2dst);
            give(ctx, base_ambiguous);
            return;
        }

        const u32 dst = word(rt, result);
        const u32 found = word(rt, inner);
        if (ambiguous == 0u && dst == 0u) {  // the first candidate
            const u32 whole2dst = word(rt, inner + 4u);
            put(rt, result, found);
            put(rt, result + 4u, whole2dst);
            if (found != 0u && whole2src != 0u && (word(rt, self + 8u) & 1u) == 0u) {
                give(ctx, base_ambiguous);
                return;
            }
            ambiguous = base_ambiguous;
            if (whole2src == 4u) {
                give(ctx, ambiguous);
                return;
            }
            continue;
        }
        if (dst != 0u && found == dst) {  // the same destination again
            const u32 previous = word(rt, result + 4u);
            put(rt, result + 4u, previous | word(rt, inner + 4u));
            if (whole2src == 4u) {
                give(ctx, ambiguous);
                return;
            }
            continue;
        }
        const bool conflict = dst != 0u ? found != 0u || (base_ambiguous & 1u) != 0u : found != 0u && (ambiguous & 1u) != 0u;
        if (!conflict) {
            if (whole2src == 4u) {
                give(ctx, ambiguous);
                return;
            }
            continue;
        }

        u32 old_kind = word(rt, result + 0xCu);
        if (signed_of(whole2src) < 4 || ((whole2src & 1u) != 0u && (word(rt, result + 0x10u) & 2u) != 0u)) {
            if (signed_of(old_kind) <= 0) old_kind = settle(new_kind, dst);
            if (signed_of(new_kind) <= 0) new_kind = settle(old_kind, word(rt, inner));
        } else {
            if (old_kind == 0u) old_kind = 1u;
            if (new_kind == 0u) new_kind = 1u;
        }

        if (signed_of(old_kind ^ new_kind) < 4) {
            if (signed_of(old_kind & new_kind) >= 4) {
                put(rt, result + 0xCu, 2u);
                put(rt, result, 0u);
                give(ctx, 1u);
                return;
            }
            const u32 current = word(rt, result + 8u);
            ambiguous = 1u;
            put(rt, result + 0xCu, 1u);
            put(rt, result, 0u);
            if (current == 4u) {
                give(ctx, ambiguous);
                return;
            }
            continue;
        }
        if (signed_of(new_kind) >= 4) {
            old_kind = new_kind;
            put(rt, result, word(rt, inner));
            ambiguous = 0u;
            put(rt, result + 4u, word(rt, inner + 4u));
        }
        put(rt, result + 0xCu, old_kind);
        if ((old_kind & 2u) != 0u || (old_kind & 1u) == 0u) {
            give(ctx, 0u);
            return;
        }
        if (word(rt, result + 8u) == 4u) {
            give(ctx, ambiguous);
            return;
        }
    }
    give(ctx, ambiguous);
}

// __pbase_type_info::__do_catch-like: a0 = this type, a1 = the thrown type, a2 = the thrown object pointer (in/out). Dereferences the
// pointer when the thrown type answers slot 8, asks this type through slot 0x10, and on success stores the adjusted pointer; returns 1 or 0.
void func_08B639D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 thrown_type = argument(ctx, 1);
    const u32 object_slot = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 local = frame.at(0u);
    const u32 value = word(rt, object_slot);
    put(rt, local, value);
    if (call_virtual(rt, ctx, thrown_type, 8u, {thrown_type, value, object_slot}) != 0u) put(rt, local, word(rt, word(rt, local)));
    if (call_virtual(rt, ctx, self, 0x10u, {self, thrown_type, local, 1u}) == 0u) {
        give(ctx, 0u);
        return;
    }
    put(rt, object_slot, word(rt, local));
    give(ctx, 1u);
}

// One-time initialisation guarded by the byte at 0x08D721C4 (+1 counts the threads that entered): the first one runs 0x08B641D0, the others
// wait for the flag. Then tail-calls 0x08C7AAC8(handle at 0x08D721B8, 1, 0). No arguments.
void func_08B64260(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 flag = 0x08D721C4u;
    {
        GuestFrame frame(ctx, 0x10u);
        if (s8_at(rt, flag) == 0) {
            const u32 caller = call(rt, ctx, 0x08C7A888u);
            const s32 entered = static_cast<s8>(u8_at(rt, flag + 1u) + 1u);
            put8(rt, flag + 1u, static_cast<u32>(entered));
            give(ctx, flag);
            call(rt, ctx, 0x08C7A8A8u, {caller});
            if (entered == 1) {
                call(rt, ctx, 0x08B641D0u);
                put8(rt, flag, static_cast<u32>(entered));
            } else {
                while (s8_at(rt, flag) == 0) {
                    give(ctx, 0x08D70000u);
                    call(rt, ctx, 0x08C7A988u, {100u});
                }
            }
        }
        give(ctx, 0x08D70000u);
    }
    tail_call(ctx, 0x08C7AAC8u, {word(rt, 0x08D721B8u), 1u, 0u});
}

// truncf: f12 rounded toward zero by masking the fraction bits below the binary point.
void func_08B66684(Runtime &rt, AllegrexContext &ctx) {
    const float value = float_argument(ctx, 0);
    const u32 bits = bits_of(value);
    const s32 exponent = static_cast<s32>(bit_field(bits, 23u, 8u)) - 127;
    const u32 sign = bits & 0x80000000u;
    if (exponent < 23) {
        if (exponent < 0) {
            give_float(ctx, float_of(sign));
            return;
        }
        const u32 fraction = 0x7FFFFFu >> (static_cast<u32>(exponent) & 31u);
        give_float(ctx, float_of((bits & ~fraction) | sign));
        return;
    }
    // never true with an 8-bit exponent; kept as the original has it
    give_float(ctx, exponent == 0xFF ? value + value : value);
}

// a0:a1 = a 64-bit request. Returns the 64-bit value of 0x08B67E04, replaced by the answer of a request record run through 0x08B6E524
// when the mode at 0x08C96698 is set and the time left is positive; failures and the record's error go to the errno of 0x08B77D40.
void func_08B666E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    const u64 initial = call_wide(rt, ctx, 0x08B67E04u, {first, second});
    u32 low = static_cast<u32>(initial);
    u32 high = static_cast<u32>(initial >> 32);
    const s32 mode = s32_at(rt, 0x08C96698u);
    if (mode != -1 && call(rt, ctx, 0x08B6E4FCu, {first, second}) == 0u) {
        const u64 next = call_wide(rt, ctx, 0x08B6E268u, {first, second});
        const u32 limit_low = word(rt, 0x08CB65D8u), limit_high = word(rt, 0x08CB65DCu);
        const u32 compared = call(rt, ctx, 0x08B71A90u,
                                  {static_cast<u32>(next), static_cast<u32>(next >> 32), limit_low, limit_high});
        if (signed_of(compared) > 0) {
            put(rt, frame.at(0u), 1u);
            put(rt, frame.at(4u), 0x08CB5E30u);
            put(rt, frame.at(8u), first);
            put(rt, frame.at(0xCu), second);
            put(rt, frame.at(0x20u), 0u);
            put(rt, frame.at(0x10u), first);
            put(rt, frame.at(0x14u), second);
            put(rt, frame.at(0x18u), 0u);
            put(rt, frame.at(0x1Cu), 0u);
            if (mode == 2 || call(rt, ctx, 0x08B6E524u, {frame.at(0u)}) == 0u) {
                const u32 error_slot = call(rt, ctx, 0x08B77D40u);
                put(rt, error_slot, 0x21u);
            }
            if (word(rt, frame.at(0x20u)) != 0u) {
                const u32 error_slot = call(rt, ctx, 0x08B77D40u);
                put(rt, error_slot, word(rt, frame.at(0x20u)));
            }
            low = word(rt, frame.at(0x18u));
            high = word(rt, frame.at(0x1Cu));
        }
    }
    give_pair(ctx, low, high);
}

} // namespace st_08B6300C
} // namespace gt::game

GT_DECOMP(0x08B6300Cu, gt::game::st_08B6300C::func_08B6300C, gt::ReturnKind::Word);
GT_DECOMP(0x08B639D8u, gt::game::st_08B6300C::func_08B639D8, gt::ReturnKind::Word);
GT_DECOMP(0x08B64260u, gt::game::st_08B6300C::func_08B64260, gt::ReturnKind::Word);
GT_DECOMP(0x08B66684u, gt::game::st_08B6300C::func_08B66684, gt::ReturnKind::Float);
GT_DECOMP(0x08B666E8u, gt::game::st_08B6300C::func_08B666E8, gt::ReturnKind::DoubleWord);
