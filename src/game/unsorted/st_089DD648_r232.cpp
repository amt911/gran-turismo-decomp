// Structured rewrites of functions from 089DD648 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/089A.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_089DD648_r232
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089DD648_r232;

// Applies the one-shot events of `self` (flags +0x1B8/+0x1BC, bit fields of +0x140) to `target` and runs the draw
// passes (virtual calls 0x108/0x10C/0x110/0x114); ends with 0x089A8C0C(target, f12 = scale) unless the item list is tiny.
GT_FUNCTION(0x089DD648u, func_089DD648, Word, (Game &game, u32 self, u32 target)) {
    float scale = 0.0f;
    {
        Frame frame(game, 0x30u);
        if (take_flag_r232(game, self + 0x1B8u) == 1u) {
            gt_libc_page_heap_heap_lock(game, 0x08CF5428u);
            func_089AB194(game, target, self + 0x138u, self + 0x13Cu);
            gt_libc_page_heap_heap_unlock(game, 0x08CF5428u);
        }
        const u32 second = take_flag_r232(game, self + 0x1BCu);
        if (second == 1u) {
            gt_libc_page_heap_heap_lock(game, 0x08CF5400u);
            u32 flags = word(game, self + 0x140u);
            if ((flags & 0x400u) != 0u) {
                flags = with_bit_field(flags, 0u, 10u, 1u);
                flags = with_bit_field(flags, second - bit_field(flags, 7u, 1u), 7u, 1u);
                put(game, self + 0x140u, flags);
            }
            if ((flags & 0x800u) != 0u) {
                flags = with_bit_field(flags, 0u, 11u, 1u);
                flags = with_bit_field(flags, second - bit_field(flags, 8u, 1u), 8u, 1u);
                put(game, self + 0x140u, flags);
            }
            if ((flags & 0x1000u) != 0u) {
                flags = with_bit_field(flags, 0u, 12u, 1u);
                flags = with_bit_field(flags, second - bit_field(flags, 9u, 1u), 9u, 1u);
                put(game, self + 0x140u, flags);
            }
            gt_libc_page_heap_heap_unlock(game, 0x08CF5400u);
        }
        u32 flags = word(game, self + 0x140u);
        const u32 buffer = self + bit_field(flags, 7u, 1u) * 12u + 0xE0u;
        const u32 begin = word(game, buffer + 0xCu);
        const s32 count = signed_of(word(game, buffer + 0x10u) - begin) >> 3;
        const u32 item_a = word(game, self + 0xE8u);
        if (static_cast<u32>(count) < 2u) {
            return 1u;
        }
        u32 exact = 0u;
        if (word(game, self + 0x138u) != 0u) {
            const u32 range = self + bit_field(flags, 8u, 1u) * 12u + 0x100u;
            const u32 first = word(game, range + 4u);
            const s32 size = signed_of(word(game, range + 8u) - first) >> 3;
            if (count == size) exact = first;
        }
        scale = func_089A8BF4(game, target);
        flags = word(game, self + 0x140u);
        if ((flags & 0x10u) != 0u) {
            func_089A8C0C(game, target, scale * scale);
            call_virtual(game, target, 0x108u, {target, self + 0x170u});
            if (exact != 0u) {
                put8(game, target + 0x118u, 1u);
                put(game, target + 0x11Cu, word(game, self + 0x138u));
            }
            const float offset_x = float_at(game, self + 0x1B0u);
            const float offset_y = float_at(game, self + 0x1B4u);
            call_virtual(game, target, 0x110u, {target, 0u});
            const u32 holder = func_089A8B20(game, target);
            func_089C3DA8(game, holder, offset_x, offset_y);
            call_virtual(game, target, 0x10Cu, {target, item_a, static_cast<u32>(count), begin, exact, 0u});
            const u32 holder2 = func_089A8B20(game, target);
            func_089C3DA8(game, holder2, -offset_x, -offset_y);
            call_virtual(game, target, 0x114u, {target});
            if (exact != 0u) func_089A8C24(game, target);
            flags = word(game, self + 0x140u);
        }
        const u32 range = self + bit_field(flags, 9u, 1u) * 12u + 0x110u;
        const u32 range_end = word(game, range + 0x10u);
        const u32 range_begin = word(game, range + 0xCu);
        u32 item_b = 0u;
        if (range_begin == range_end) {
            call_virtual(game, target, 0x108u, {target, self + 0x150u});
        } else {
            const s32 items = signed_of(range_end - range_begin) >> 4;
            if (items == 1) {
                call_virtual(game, target, 0x108u, {target, range_begin});
            } else if ((static_cast<u32>(count) ^ static_cast<u32>(items)) == 0u) {
                item_b = range_begin;
            }
        }
        if (exact != 0u) {
            put8(game, target + 0x118u, 1u);
            put8(game, target + 0x150u, bit_field(word(game, self + 0x140u), 5u, 1u));
            put8(game, target + 0x151u, bit_field(word(game, self + 0x140u), 6u, 1u));
            put(game, target + 0x11Cu, word(game, self + 0x138u));
        }
        call_virtual(game, target, 0x110u, {target, word(game, self + 0x144u)});
        call_virtual(game, target, 0x10Cu, {target, item_a, static_cast<u32>(count), begin, exact, item_b});
        if ((word(game, self + 0x140u) & 8u) != 0u) {
            call_virtual(game, target, 0x108u, {target, self + 0x190u});
            call_virtual(game, target, 0x10Cu, {target, word(game, 0x08C8CC1Cu), static_cast<u32>(count), begin, 0u, 0u});
        }
        call_virtual(game, target, 0x114u, {target});
        if (exact != 0u) func_089A8C24(game, target);
    }
    // The original's closing jump, made as a call because the scale goes in f12.
    return func_089A8C0C(game, target, scale);
}

// Stores the float pair (f12, f13) at offset 8 and 12 of entry `index` (a1) in the array at a0 + 0x1E0, then tail-jumps
// to 0x089E00E4 with v0 pointing at the entry.
GT_FUNCTION(0x089E0428u, func_089E0428, Void, (Game &game, u32 base, u32 index, float low, float high)) {
    const u32 entry = base + index * 8u + 0x1E0u;
    put_float(game, entry + 0xCu, high);
    put_float(game, entry + 8u, low);
    func_089E00E4(game, base);
}

// Returns the object that 0x08C0919C gives for a0; when its field at +0x14 is zero, goes on into 0x08A08EF8(a0), v0 still the object.
GT_FUNCTION(0x089E2EE4u, func_089E2EE4, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        const u32 object = func_08C0919C(game);
        if (word(game, object + 0x14u) != 0u) return object;
    }
    return func_08A08EF8(game, self);
}

// Takes over up to `count` entries of `self`, walking its indices upwards from the current one (wrapping when flag 2 of +0x150
// is set), then hands the entry reached to 0x089E7C4C. Returns 1 when it did, 0 when the walk ran out.
GT_FUNCTION(0x089E7F74u, func_089E7F74, Word, (Game &game, u32 self, s32 remaining)) {
    Frame frame(game, 0x20u);
    s32 index = signed_of(func_089E4EA0(game, self));
    const u32 span = func_089E4EC8(game, self);
    while (remaining > 0 && index >= 0) {
        index += 1;
        if (index == s32_at(game, self + 0x154u)) index = (word(game, self + 0x150u) & 2u) != 0u ? 0 : -1;
        if (index < 0) continue;
        const u32 entry = func_089E4DE0(game, self, static_cast<u32>(index), span);
        if (func_089E6C80(game, self, entry) == 0u && func_089E7520(game, self, entry) != 0u) {
            remaining -= 1;
            if (func_089E4EA0(game, self) == static_cast<u32>(index)) index = -1;
        }
    }
    if (index < 0) {
        return 0u;
    }
    const u32 entry = func_089E4DE0(game, self, static_cast<u32>(index), span);
    func_089E7C4C(game, self, entry);
    return 1u;
}

// Returns the object that 0x08C0C010 gives for a0; when its field at +0x14 is zero, goes on into 0x08A10154(a0), v0 still the object.
GT_FUNCTION(0x089F6EF0u, func_089F6EF0, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        const u32 object = func_08C0C010(game);
        if (word(game, object + 0x14u) != 0u) return object;
    }
    return func_08A10154(game, self);
}

// Returns the object that 0x08C0C7A0 gives for a0; when its field at +0x14 is zero, goes on into 0x089D7D14(a0), v0 still the object.
GT_FUNCTION(0x089F89E4u, func_089F89E4, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        const u32 object = func_08C0C7A0(game);
        if (word(game, object + 0x14u) != 0u) return object;
    }
    return func_089D7D14(game, self);
}

} // namespace gt::game
