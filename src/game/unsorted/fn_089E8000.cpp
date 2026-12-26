// Functions from 089E8000 on, in address order.
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// func_089E81CC(this, x) -> 1: func_089702C8(this, x); with a pending index (+0x1A4 >= 0), func_089E6EEC(this,
// x) and func_089E7C4C(this, it); then func_089E7C4C(this, +0x19C).
GT_FUNCTION(0x089E81CCu, func_089E81CC, Word, (Game &game, u32 self, u32 x, u32 a2)) {
    Frame frame(game, 0x10u);
    (void)func_089702C8(game, self, x, a2);
    const u32 pending = word(game, self + 420u);
    if (static_cast<s32>(pending) >= 0) {
        (void)func_089E6EEC(game, self, x);
        (void)func_089E7C4C(game, self, pending);
    }
    (void)func_089E7C4C(game, self, word(game, self + 412u));
    return 1u;
}

GT_FUNCTION(0x089E8408u, func_089E8408, Void, (Game &game, u32 self, u32 flag, u32 width, u32 height)) {
    constexpr u32 kMutexA = 0x08CF5734u;
    constexpr u32 kMutexB = 0x08CF575Cu;
    const u32 count = width * height;
    Frame frame(game, 0x90u);

    const u32 record = (self + word(game, self + 0x180u) * 12u + 0x160u);
    const u32 current = record + 8u;
    put(game, frame.at(0x48u), width);
    put(game, frame.at(0x4Cu), height);
    put(game, frame.at(0x44u), current);
    const u32 old_size = static_cast<u32>(static_cast<s32>(word(game, current + 4u) - word(game, current)) >> 2);
    put(game, frame.at(0x40u), old_size);
    if (count == old_size) {
        return;
    }

    gt_libc_page_heap_heap_lock(game, kMutexA);
    const u32 other = (self + (1u - word(game, self + 0x180u)) * 12u + 0x160u) + 8u;
    const u32 fresh = func_08A5BC20(game, 0x24u, 4u);
    func_08A1A720(game, fresh);
    put(game, frame.at(8u), fresh);
    gt_core_holder_copy_2(game, frame.at(0xCu), frame.at(8u));
    const u32 other_begin = word(game, other);
    const u32 other_end = word(game, other + 4u);
    const u32 other_size = static_cast<u32>(static_cast<s32>(other_end - other_begin) >> 2);
    if (count < other_size) {
        put(game, frame.at(0x50u), count << 2);
        func_08C028F0(game, other, other_begin + (count << 2), other_end);  // a2 = the end the asm loaded
    } else {
        func_08C02A4C(game, other, other_end, count - other_size, frame.at(0xCu));
        put(game, frame.at(0x50u), count << 2);
    }
    gt_core_holder_destroy(game, frame.at(0xCu));

    if (static_cast<s32>(count) > 0) {
        u32 offset = 0u;
        for (u32 index = 0; index != count; ++index, offset += 4u) {
            if (static_cast<s32>(index) < static_cast<s32>(word(game, frame.at(0x40u)))) {
                const u32 destination = offset + word(game, other);
                const u32 source = offset + word(game, word(game, frame.at(0x44u)));
                if (destination != source) gt_core_holder_reset(game, destination, word(game, source));
            } else {
                const u32 begin = word(game, other);
                const u32 element = func_08A5BC20(game, 0x24u, 4u);
                func_08A1A720(game, element);
                put(game, frame.at(4u), element);
                const u32 destination = offset + begin;
                gt_core_holder_copy_2(game, frame.at(0x14u), frame.at(4u));
                if (destination != frame.at(0x14u)) gt_core_holder_reset(game, destination, word(game, frame.at(0x14u)));
                gt_core_holder_destroy(game, frame.at(0x14u));
            }
        }
    }

    gt_libc_page_heap_heap_lock(game, kMutexB);
    const u32 mark = word(game, self + 0x19Cu);
    put(game, self + 0x180u, 1u - word(game, self + 0x180u));
    func_089E7C4C(game, self, mark);
    put(game, self + 0x1A8u, 0xFFFFFFFFu);
    if (flag != 0u) {
        put(game, frame.at(0x20u), 0x08CCFD88u);
        put(game, frame.at(0x38u), 0u);
        put(game, frame.at(0x28u), 0u);
        put(game, frame.at(0x2Cu), 0u);
        put(game, frame.at(0x30u), frame.at(0x28u));
        put(game, frame.at(0x34u), frame.at(0x28u));
        const u32 key = func_089B9E60(game);
        put(game, frame.at(0u), key);
        const u32 node = func_08BF9104(game, frame.at(0x24u), frame.at(0u));
        u32 entry = node;
        if (node == frame.at(0x28u) || word(game, frame.at(0u)) < word(game, node + 0x10u)) {
            put(game, frame.at(0x18u), word(game, frame.at(0u)));
            put(game, frame.at(0x1Cu), 0u);
            entry = func_08BF99BC(game, frame.at(0x24u), node, frame.at(0x18u));
        }
        const u32 block = static_cast<u32>(func_08B62344(game, 0xCu));
        put(game, block, 0x08CCF8F8u);
        put(game, block + 4u, 0x08C096B0u);
        put(game, block + 8u, 0u);
        put(game, entry + 0x14u, block);
        put(game, frame.at(0x20u), 0x08CCF8E8u);
        put(game, frame.at(0x3Cu), self);
        func_089A9314(game, flag, frame.at(0x20u));
        put(game, frame.at(0x20u), 0x08CCF8E8u);
        func_089FD82C(game, frame.at(0x20u));
    }
    put(game, self + 0x154u, word(game, frame.at(0x48u)));
    put(game, self + 0x158u, word(game, frame.at(0x4Cu)));
    u32 offset = word(game, frame.at(0x50u));
    gt_libc_page_heap_heap_unlock(game, kMutexB);
    func_08B1C47C(game);

    const u32 surplus = (self + (1u - word(game, self + 0x180u)) * 12u + 0x160u) + 8u;
    for (u32 index = count;
         index < static_cast<u32>(static_cast<s32>(word(game, surplus + 4u) - word(game, surplus)) >> 2);
         ++index, offset += 4u) {
        u32 element = word(game, offset + word(game, surplus));
        if (element == 0u) gt_core_null_object_check(game);
        func_08969178(game, frame.at(0x20u), element + 0xCu);
        element = word(game, offset + word(game, surplus));
        if (element == 0u) gt_core_null_object_check(game);
        element += 0xCu;
        func_08969188(game, frame.at(0x10u), 0x08CF6ED8u);
        if (element != frame.at(0x10u)) gt_core_holder_reset(game, element, word(game, frame.at(0x10u)));
        gt_core_holder_destroy(game, frame.at(0x10u));
        u32 holder = word(game, frame.at(0x20u));
        if (holder != 0u) {
            if (flag != 0u) {
                func_089BA4D8(game, holder, flag);
                holder = word(game, frame.at(0x20u));
            }
            if (holder == 0u) gt_core_null_object_check(game);
            func_089BA6CC(game, holder, 0u);
        }
        gt_core_holder_destroy(game, frame.at(0x20u));
    }
    gt_libc_page_heap_heap_unlock(game, kMutexA);
}

// 0x089E8848 (a0, a1, a2): 0x089BD668(a0, a1, a2) gives the second argument of a tail call to 0x089E8408.
GT_FUNCTION(0x089E8848u, func_089E8848, Void, (Game &game, u32 first, u32 second, u32 third)) {
    u32 result;
    {
        Frame frame(game, 0x10u);
        result = func_089BD668(game, first);
    }
    func_089E8408(game, first, result, second, third);
}

GT_FUNCTION(0x089E8964u, func_089E8964, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        func_0899A930(game, self);
        put(game, self, 0x08CC93B0u);
        const u32 flags = (word(game, self + 0x150u) | 1u) & ~0x1Eu;
        put(game, self + 0x38u, 0x08CC9608u);
        put(game, self + 0x134u, 0x3E4CCCCDu);
        put(game, self + 0x150u, flags);
        put(game, self + 0x130u, 1u);
        put(game, self + 0x13Cu, 0x3F800000u);
        put(game, self + 0x144u, 0x3F000000u);
        put(game, self + 0x12Cu, 1u);
        put(game, self + 0x138u, 0x3F800000u);
        put(game, self + 0x140u, 0x3F000000u);
        put(game, self + 0x148u, 0u);
        put(game, self + 0x14Cu, 0u);
        put(game, self + 0x154u, 0u);
        put(game, self + 0x158u, 0u);
        func_08969188(game, self + 0x15Cu, 0x08CF6ED8u);
        put(game, self + 0x164u, 0x41800000u);
        put(game, self + 0x160u, 0x41800000u);
        for (u32 i = 0; i < 6u; ++i) put(game, self + 0x168u + 4u * i, 0u);
        put(game, self + 0x180u, 0u);
        func_08A76AA0(game, self + 0x184u);
        func_08A76AA0(game, self + 0x188u);
        func_08A76AA0(game, self + 0x18Cu);
        func_08969188(game, self + 0x190u, 0x08CF6ED8u);
        const u32 e0 = word(game, self + 0xE0u);
        put(game, self + 0x1D4u, 0xFFFFFFFFu);
        put(game, self + 0x1E0u, 0x08D74FDCu);
        put(game, self + 0xE0u, e0 & ~(1u << 24));
        put(game, self + 0x194u, 0u);
        put(game, self + 0x198u, 0u);
        put(game, self + 0x19Cu, 0xFFFFFFFFu);
        put(game, self + 0x1A0u, 0xFFFFFFFFu);
        put(game, self + 0x1A4u, 0xFFFFFFFFu);
        put(game, self + 0x1A8u, 0xFFFFFFFFu);
        put(game, self + 0x1ACu, 0xFFFFFFFFu);
        put(game, self + 0x1B0u, 0xFFFFFFFFu);
        put(game, self + 0x1B8u, 0u);
        put(game, self + 0x1BCu, 0xFFFFFFFFu);
        put(game, self + 0x1C0u, 0u);
        put(game, self + 0x1C4u, 0xFFFFFFFFu);
        put(game, self + 0x1C8u, 0u);
        put(game, self + 0x1CCu, 0xFFFFFFFFu);
        put(game, self + 0x1D0u, 0u);
        put(game, self + 0x1D8u, 0u);
        put8(game, self + 0x1DCu, 0u);
    }
    func_089689C8(game, self, 1u);
}

GT_FUNCTION(0x089E8C54u, func_089E8C54, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 0x1F0u, 0x4u);
    func_089E8ADC(game, object);
    put(game, frame.at(0u), object);
    func_0899AE08(game, out, frame.at(0u));
}

GT_FUNCTION(0x089E9504u, func_089E9504, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_089E8C54(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

GT_FUNCTION(0x089E9620u, MIconBox_moveRight, Word, (Game &game, u32 result_slot, u32 holder, s32 argc, u32 argv)) {
    Frame frame(game, 0x30u);
    const u32 self_ref = frame.at(4);
    u32 number = 1u;
    func_089E5E50(game, self_ref, holder);  // cast of self into the Ref at sp+4
    if (argc > 0) {
        const u32 object = word(game, argv);
        if (object == 0u) gt_core_null_object_check(game);
        const u32 table = word(game, object);
        const u32 method = word(game, table + 0x3Cu);
        number = call_pointer(game, method, {object}).v0;
    }
    const u32 self = word(game, self_ref);
    if (self == 0u) gt_core_null_object_check(game);
    const u32 entry = func_089E7F74(game, self, number);
    adhoc_new_integer_object(game, frame.at(0), entry);
    if (result_slot != frame.at(0)) gt_core_holder_reset(game, result_slot, word(game, frame.at(0)));
    gt_core_holder_destroy(game, frame.at(0));
    return gt_core_holder_destroy(game, self_ref);
}

// func_089EB580(self, input, event): key handling of a list view; func_0896ED94(self, input, event) answers first.
// The key event+0x28 (X11 keysym values) moves the cursor under the lock D_08CF575C: up func_089E7E4C (0xFF52,
// 0xFF97, 0xFEE4, 0xFEE5), down func_089E7D1C (0xFF54, 0xFF99, 0xFEE6, 0xFEE7) by the vertical step, left
// func_089E80A4 (0xFF51, 0xFF96) and right func_089E7F74 (0xFF53, 0xFF98) by the horizontal one. A step is
// self+0x12C, or self+0x130 once the key has been held (event+0x3C set) and the position func_089E4EA0 (horizontal) /
// func_089E4EC8 (vertical) moved 10 or more from the one stored at self+0x1AC / +0x1B0 (stored when the key is first
// pressed). A move calls func_089EB244(self, input), sets self+0x1D8 and plays the sound named at self+0x1E0
// (func_08A36C3C's object, func_08A34DA8) and answers 1; no move stores both positions again and answers 0 — 1
// anyway for a held key of either axis.
GT_FUNCTION(0x089EB580u, func_089EB580, Word, (Game &game, u32 self, u32 input, u32 event)) {
    Frame frame(game, 0x30u);
    const u32 handled = func_0896ED94(game, self, input, event);
    if (handled != 0u) {
        low_word_before(game, handled); return handled;
    }
    const u32 key = word(game, event + 0x28u);
    const bool held = u8_at(game, event + 0x3Cu) != 0u;
    const bool diagonal = key - 0xFEE4u < 4u;
    const bool up = key == 0xFF52u || key == 0xFF97u || key == 0xFEE4u || key == 0xFEE5u;
    const bool down = key == 0xFF54u || key == 0xFF99u || key == 0xFEE6u || key == 0xFEE7u;
    const bool left = key == 0xFF51u || key == 0xFF96u;
    const bool right = key == 0xFF53u || key == 0xFF98u;
    const bool horizontal = diagonal || left || right;
    const bool vertical = up || down;
    // the step of one axis: +0x12C, or +0x130 for a held key that already moved 10 or more from `stored`
    const auto step = [&](bool axis, u32 stored, u32 position) {
        if (!axis) return word(game, self + 0x12Cu);
        if (!held) put(game, self + stored, call_address(game, position, {self}).v0);
        const s32 start = signed_of(word(game, self + stored));
        if (start < 0) return word(game, self + 0x12Cu);
        const s32 moved = signed_of(call_address(game, position, {self}).v0) - start;
        const s32 distance = std::max(moved, static_cast<s32>(0u - static_cast<u32>(moved)));
        return word(game, self + (distance < 10 ? 0x12Cu : 0x130u));
    };
    const u32 across = step(horizontal, 0x1ACu, 0x089E4EA0u);
    const u32 along = step(vertical, 0x1B0u, 0x089E4EC8u);
    gt_libc_page_heap_heap_lock(game, 0x08CF575Cu);
    u32 moved = 0u;
    if (up) moved = func_089E7E4C(game, self, along);
    else if (down) moved = func_089E7D1C(game, self, along);
    else if (left) moved = func_089E80A4(game, self, across);
    else if (right) moved = func_089E7F74(game, self, across);
    gt_libc_page_heap_heap_unlock(game, 0x08CF575Cu);
    u32 result;
    if (moved != 0u) {
        func_089EB244(game, self, input);
        put(game, self + 0x1D8u, 1u);
        if (word(game, word(game, self + 0x1E0u) - 0xCu) != 0u) {
            func_08A36C3C(game, frame.at(0u));
            const u32 sound = word(game, frame.at(0u));
            if (sound == 0u) (void)gt_core_null_object_check(game);
            func_08A34DA8(game, sound, word(game, self + 0x1E0u));
            gt_core_holder_destroy(game, frame.at(0u));
        }
        result = 1u;
    } else {
        if (horizontal) put(game, self + 0x1ACu, func_089E4EA0(game, self));
        if (vertical) put(game, self + 0x1B0u, func_089E4EC8(game, self));
        result = 0u;
    }
    if ((horizontal || vertical) && held) result = 1u;
    return result;
}

GT_FUNCTION(0x089EBB00u, func_089EBB00, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 member = a0 + 0x184u;
    if (member == a1) return;
    gt_core_holder_reset(game, member, word(game, a1));
}

GT_FUNCTION(0x089EBC08u, func_089EBC08, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 member = a0 + 0x188u;
    if (member == a1) return;
    gt_core_holder_reset(game, member, word(game, a1));
}

GT_FUNCTION(0x089EBD10u, func_089EBD10, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 member = a0 + 0x18Cu;
    if (member == a1) return;
    gt_core_holder_reset(game, member, word(game, a1));
}

} // namespace gt::game
