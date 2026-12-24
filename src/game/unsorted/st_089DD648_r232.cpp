// Structured rewrites of functions from 089DD648 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089DD648_r232 {

using namespace gt::game::structured;

namespace {

static u32 take_flag_r232(Runtime &rt, u32 address) {
    const u32 old = word(rt, address);
    if (old == 1u) put(rt, address, 0u);
    return old;
}

} // namespace

// Applies the one-shot events of `self` (flags +0x1B8/+0x1BC, bit fields of +0x140) to `target` and runs the draw
// passes (virtual calls 0x108/0x10C/0x110/0x114); ends with 0x089A8C0C(target, f12 = scale) unless the item list is tiny.
void func_089DD648(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    float scale = 0.0f;
    {
        GuestFrame frame(ctx, 0x30u);
        if (take_flag_r232(rt, self + 0x1B8u) == 1u) {
            call(rt, ctx, guest::heap_lock, {0x08CF5428u});
            call(rt, ctx, 0x089AB194u, {target, self + 0x138u, self + 0x13Cu});
            call(rt, ctx, guest::heap_unlock, {0x08CF5428u});
        }
        const u32 second = take_flag_r232(rt, self + 0x1BCu);
        if (second == 1u) {
            call(rt, ctx, guest::heap_lock, {0x08CF5400u});
            u32 flags = word(rt, self + 0x140u);
            if ((flags & 0x400u) != 0u) {
                flags = with_bit_field(flags, 0u, 10u, 1u);
                flags = with_bit_field(flags, second - bit_field(flags, 7u, 1u), 7u, 1u);
                put(rt, self + 0x140u, flags);
            }
            if ((flags & 0x800u) != 0u) {
                flags = with_bit_field(flags, 0u, 11u, 1u);
                flags = with_bit_field(flags, second - bit_field(flags, 8u, 1u), 8u, 1u);
                put(rt, self + 0x140u, flags);
            }
            if ((flags & 0x1000u) != 0u) {
                flags = with_bit_field(flags, 0u, 12u, 1u);
                flags = with_bit_field(flags, second - bit_field(flags, 9u, 1u), 9u, 1u);
                put(rt, self + 0x140u, flags);
            }
            call(rt, ctx, guest::heap_unlock, {0x08CF5400u});
        }
        u32 flags = word(rt, self + 0x140u);
        const u32 buffer = self + bit_field(flags, 7u, 1u) * 12u + 0xE0u;
        const u32 begin = word(rt, buffer + 0xCu);
        const s32 count = signed_of(word(rt, buffer + 0x10u) - begin) >> 3;
        const u32 item_a = word(rt, self + 0xE8u);
        if (static_cast<u32>(count) < 2u) {
            give(ctx, 1u);
            return;
        }
        u32 exact = 0u;
        if (word(rt, self + 0x138u) != 0u) {
            const u32 range = self + bit_field(flags, 8u, 1u) * 12u + 0x100u;
            const u32 first = word(rt, range + 4u);
            const s32 size = signed_of(word(rt, range + 8u) - first) >> 3;
            if (count == size) exact = first;
        }
        scale = call_float(rt, ctx, 0x089A8BF4u, {target});
        flags = word(rt, self + 0x140u);
        if ((flags & 0x10u) != 0u) {
            call(rt, ctx, 0x089A8C0Cu, {target}, {scale * scale});
            call_virtual(rt, ctx, target, 0x108u, {target, self + 0x170u});
            if (exact != 0u) {
                put8(rt, target + 0x118u, 1u);
                put(rt, target + 0x11Cu, word(rt, self + 0x138u));
            }
            const float offset_x = float_at(rt, self + 0x1B0u);
            const float offset_y = float_at(rt, self + 0x1B4u);
            call_virtual(rt, ctx, target, 0x110u, {target, 0u});
            const u32 holder = call(rt, ctx, 0x089A8B20u, {target});
            call(rt, ctx, 0x089C3DA8u, {holder}, {offset_x, offset_y});
            call_virtual(rt, ctx, target, 0x10Cu, {target, item_a, static_cast<u32>(count), begin, exact, 0u});
            const u32 holder2 = call(rt, ctx, 0x089A8B20u, {target});
            call(rt, ctx, 0x089C3DA8u, {holder2}, {-offset_x, -offset_y});
            call_virtual(rt, ctx, target, 0x114u, {target});
            if (exact != 0u) call(rt, ctx, 0x089A8C24u, {target});
            flags = word(rt, self + 0x140u);
        }
        const u32 range = self + bit_field(flags, 9u, 1u) * 12u + 0x110u;
        const u32 range_end = word(rt, range + 0x10u);
        const u32 range_begin = word(rt, range + 0xCu);
        u32 item_b = 0u;
        if (range_begin == range_end) {
            call_virtual(rt, ctx, target, 0x108u, {target, self + 0x150u});
        } else {
            const s32 items = signed_of(range_end - range_begin) >> 4;
            if (items == 1) {
                call_virtual(rt, ctx, target, 0x108u, {target, range_begin});
            } else if ((static_cast<u32>(count) ^ static_cast<u32>(items)) == 0u) {
                item_b = range_begin;
            }
        }
        if (exact != 0u) {
            put8(rt, target + 0x118u, 1u);
            put8(rt, target + 0x150u, bit_field(word(rt, self + 0x140u), 5u, 1u));
            put8(rt, target + 0x151u, bit_field(word(rt, self + 0x140u), 6u, 1u));
            put(rt, target + 0x11Cu, word(rt, self + 0x138u));
        }
        call_virtual(rt, ctx, target, 0x110u, {target, word(rt, self + 0x144u)});
        call_virtual(rt, ctx, target, 0x10Cu, {target, item_a, static_cast<u32>(count), begin, exact, item_b});
        if ((word(rt, self + 0x140u) & 8u) != 0u) {
            call_virtual(rt, ctx, target, 0x108u, {target, self + 0x190u});
            call_virtual(rt, ctx, target, 0x10Cu, {target, word(rt, 0x08C8CC1Cu), static_cast<u32>(count), begin, 0u, 0u});
        }
        call_virtual(rt, ctx, target, 0x114u, {target});
        if (exact != 0u) call(rt, ctx, 0x089A8C24u, {target});
    }
    // The original's closing jump, made as a call because the scale goes in f12.
    call(rt, ctx, 0x089A8C0Cu, {target}, {scale});
}

// Stores the float pair (f12, f13) at offset 8 and 12 of entry `index` (a1) in the array at a0 + 0x1E0, then tail-jumps
// to 0x089E00E4 with v0 pointing at the entry.
void func_089E0428(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const float low = float_argument(ctx, 0);
    const float high = float_argument(ctx, 1);
    const u32 entry = base + index * 8u + 0x1E0u;
    put_float(rt, entry + 0xCu, high);
    put_float(rt, entry + 8u, low);
    give(ctx, entry);
    tail_call(ctx, 0x089E00E4u, {base, index * 8u + 0x1E0u});
}

// Returns the object that 0x08C0919C gives for a0; when its field at +0x14 is zero, goes on into 0x08A08EF8(a0), v0 still the object.
void func_089E2EE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = call(rt, ctx, 0x08C0919Cu, {self});
        if (word(rt, object + 0x14u) != 0u) return;
    }
    tail_call(ctx, 0x08A08EF8u, {self});
}

// Takes over up to `count` entries of `self`, walking its indices upwards from the current one (wrapping when flag 2 of +0x150
// is set), then hands the entry reached to 0x089E7C4C. Returns 1 when it did, 0 when the walk ran out.
void func_089E7F74(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    s32 remaining = signed_of(argument(ctx, 1));
    GuestFrame frame(ctx, 0x20u);
    s32 index = signed_of(call(rt, ctx, 0x089E4EA0u, {self}));
    const u32 span = call(rt, ctx, 0x089E4EC8u, {self});
    while (remaining > 0 && index >= 0) {
        index += 1;
        if (index == s32_at(rt, self + 0x154u)) index = (word(rt, self + 0x150u) & 2u) != 0u ? 0 : -1;
        if (index < 0) continue;
        const u32 entry = call(rt, ctx, 0x089E4DE0u, {self, static_cast<u32>(index), span});
        if (call(rt, ctx, 0x089E6C80u, {self, entry}) == 0u && call(rt, ctx, 0x089E7520u, {self, entry}) != 0u) {
            remaining -= 1;
            if (call(rt, ctx, 0x089E4EA0u, {self}) == static_cast<u32>(index)) index = -1;
        }
    }
    if (index < 0) {
        give(ctx, 0u);
        return;
    }
    const u32 entry = call(rt, ctx, 0x089E4DE0u, {self, static_cast<u32>(index), span});
    call(rt, ctx, 0x089E7C4Cu, {self, entry});
    give(ctx, 1u);
}

// Returns the object that 0x08C0C010 gives for a0; when its field at +0x14 is zero, goes on into 0x08A10154(a0), v0 still the object.
void func_089F6EF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = call(rt, ctx, 0x08C0C010u, {self});
        if (word(rt, object + 0x14u) != 0u) return;
    }
    tail_call(ctx, 0x08A10154u, {self});
}

// Returns the object that 0x08C0C7A0 gives for a0; when its field at +0x14 is zero, goes on into 0x089D7D14(a0), v0 still the object.
void func_089F89E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = call(rt, ctx, 0x08C0C7A0u, {self});
        if (word(rt, object + 0x14u) != 0u) return;
    }
    tail_call(ctx, 0x089D7D14u, {self});
}

} // namespace st_089DD648_r232
} // namespace gt::game

GT_DECOMP(0x089DD648u, gt::game::st_089DD648_r232::func_089DD648, gt::ReturnKind::Word);
GT_DECOMP(0x089E0428u, gt::game::st_089DD648_r232::func_089E0428, gt::ReturnKind::Word);
GT_DECOMP(0x089E2EE4u, gt::game::st_089DD648_r232::func_089E2EE4, gt::ReturnKind::Word);
GT_DECOMP(0x089E7F74u, gt::game::st_089DD648_r232::func_089E7F74, gt::ReturnKind::Word);
GT_DECOMP(0x089F6EF0u, gt::game::st_089DD648_r232::func_089F6EF0, gt::ReturnKind::Word);
GT_DECOMP(0x089F89E4u, gt::game::st_089DD648_r232::func_089F89E4, gt::ReturnKind::Word);
