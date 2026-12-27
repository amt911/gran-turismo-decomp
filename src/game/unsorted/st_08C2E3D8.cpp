// Structured rewrites of functions from 08C2E3D8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08AA.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/08C3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C2E3D8 {

using namespace gt::game::structured;

namespace {

// Drops one reference of a library string (its header is the 0xC bytes before the text); the shared empty one is left alone.
static void release_text_203(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

// The object held at `holder`, reporting to the null-object check when there is none.
static u32 checked_container_203(Runtime &rt, AllegrexContext &ctx, u32 holder) {
    const u32 container = word(rt, holder);
    if (container == 0u) call(rt, ctx, guest::null_object_check, {0x08CB30B8u});
    return container;
}

} // namespace

} // namespace st_08C2E3D8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C2E3D8;

// Insertion sort of the 4-byte holders in [first, last); the owner's virtual +8 says whether an element goes before the
// first one. Arguments: first, last, owner.
GT_FUNCTION(0x08C2E7C4u, func_08C2E7C4, Void, (Game &game, Ptr<Object_08C2E7C4> first, Ptr<Object_08808608> last, Ptr<Object_08A997D0_1> owner)) {
    Frame frame(game, 0x40u);
    if (last == first) return;
    const u32 held = frame.at(4u);
    for (u32 current = first + 4u; current != last; current += 4u) {
        func_08A76ABC(game, held, current);
        const u32 goes_first = call_virtual(game, owner, 8u, {owner, held, first}).v0;
        if (goes_first != 0u) {
            const s32 count = signed_of(current - first) >> 2;
            u32 target = current;
            u32 source = current;
            for (s32 moved = 0; moved < count; ++moved) {
                source -= 4u;
                if (target != source) gt_core_holder_reset(game, target, word(game, source));
                target -= 4u;
            }
            if (first != held) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(first), word(game, held));
        } else {
            const u32 copy = frame.at(0u);
            func_08A76ABC(game, copy, held);
            func_08C2E724(game, current, copy, owner);
            gt_core_holder_destroy(game, copy);
        }
        gt_core_holder_destroy(game, held);
    }
}

// Insertion sort of [first, last): up to 16 holders in one call of 0x08C2E7C4, else the first 16 that way and each later
// one placed with 0x08C2E724. Arguments: first, last, owner.
GT_FUNCTION(0x08C2E8F4u, func_08C2E8F4, Void, (Game &game, Ptr<Object_08C2E7C4> first, Ptr<Object_08808608> last, Ptr<Object_08A997D0_1> owner)) {
    Frame frame(game, 0x30u);
    if ((signed_of(last - first) >> 2) < 17) {
        func_08C2E7C4(game, first, last, owner);
        return;
    }
    u32 current = first + 0x40u;
    func_08C2E7C4(game, first, current, owner);
    const u32 copy = frame.at(0u);
    while (current != last) {
        func_08A76ABC(game, copy, current);
        func_08C2E724(game, current, copy, owner);
        current += 4u;
        gt_core_holder_destroy(game, copy);
    }
}

// Sifts `holder` up the heap of 4-byte holders at `array` from slot `size` while it is above `top`; the comparator's
// virtual +8 decides. Arguments: array, size, top, holder, comparator.
GT_FUNCTION(0x08C2EA68u, func_08C2EA68, Void, (Game &game, Ptr<Object_08808608> array, u32 size, s32 top, Ptr<Object_08C2EA68_3> holder, Ptr<Object_08A997D0_1> comparator)) {
    Ptr<Object_08808608> slot = array + size * 4u;
    {
        Frame frame(game, 0x20u);
        u32 parent = static_cast<u32>(signed_of(size - 1u) / 2);
        u32 hole = size;
        u32 result = (size - 1u) + ((size - 1u) >> 31);
        if (top < signed_of(size)) {
            for (;;) {
                slot = array + parent * 4u;
                const u32 goes_down = call_virtual(game, comparator, 8u, {comparator, slot, holder}).v0;
                const Ptr<Object_08808608> hole_slot = array + hole * 4u;
                if (goes_down == 0u) {
                    slot = hole_slot;
                    result = 0u;
                    break;
                }
                if (hole_slot != slot) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(hole_slot), slot->f0[0u]);
                hole = parent;
                result = static_cast<u32>(signed_of(parent - 1u) / 2);
                if (top >= signed_of(hole)) break;
                parent = result;
            }
        }
    }
    if (holder != slot) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(slot), holder->f0);
}

// Heap sort of the holders in [first, last): the top goes to the end and 0x08C2EB94 sifts the displaced one into the
// smaller heap. Arguments: first, last, comparator. Returns 1.
GT_FUNCTION(0x08C2ECE8u, func_08C2ECE8, Void, (Game &game, Ptr<Object_08808608> first, u32 last, Ptr<Object_08A997D0_1> comparator)) {
    const u32 bytes = last - first;
    Frame frame(game, 0x30u);
    if ((signed_of(bytes) >> 2) >= 2) {
        const u32 value = frame.at(0u);
        const u32 held = frame.at(4u);
        u32 remaining = bytes - 4u;
        s32 count;
        do {
            last -= 4u;
            count = signed_of(remaining) >> 2;
            func_08A76ABC(game, held, last);
            remaining -= 4u;
            if (last != first) gt_core_holder_reset(game, last, first->f0[0u]);
            func_08A76ABC(game, value, held);
            func_08C2EB94(game, first, 0u, static_cast<u32>(count), value, comparator);
            gt_core_holder_destroy(game, value);
            gt_core_holder_destroy(game, held);
        } while (count >= 2);
    }
}

// Partial sort of holders: heaps [first, middle), lets every later element that compares before the top replace it, then
// heap sorts the range. Arguments: first, middle, last, comparator (virtual +8).
GT_FUNCTION(0x08C2EDC4u, func_08C2EDC4, Void, (Game &game, Ptr<Object_08808608> first, Ptr<Object_08808608> middle, Ptr<Object_08808608> last, Ptr<Object_08A997D0_1> comparator)) {
    Frame frame(game, 0x40u);
    const s32 count = signed_of(middle - first) >> 2;
    const u32 size = static_cast<u32>(count);
    if (count >= 2) {
        const u32 parent = (size - 2u) / 2u;
        const u32 value = frame.at(4u);
        u32 slot = first + parent * 4u;
        for (u32 done = 0u;; ++done) {
            func_08A76ABC(game, value, slot);
            func_08C2EB94(game, first, parent - done, size, value, comparator);
            gt_core_holder_destroy(game, value);
            if (parent == done) break;
            slot -= 4u;
        }
    }
    if (middle < last) {
        const u32 held = frame.at(8u);
        u32 current = middle;
        do {
            if (call_virtual(game, comparator, 8u, {comparator, current, first}).v0 != 0u) {
                const u32 value = frame.at(0u);
                func_08A76ABC(game, held, current);
                if (current != first) gt_core_holder_reset(game, current, first->f0[0u]);
                func_08A76ABC(game, value, held);
                func_08C2EB94(game, first, 0u, size, value, comparator);
                gt_core_holder_destroy(game, value);
                gt_core_holder_destroy(game, held);
            }
            current += 4u;
        } while (current < last);
    }
    func_08C2ECE8(game, first, middle, comparator);
}

// Builds a 0x24-byte object from a tag and two word pairs, wraps it in a holder and hands it to `self`.
// Arguments: self, tag, first pair, second pair.
GT_FUNCTION(0x08C2F6A4u, func_08C2F6A4, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<u8> tag, Ptr<Object_08C2F6A4_2> first_pair, Ptr<Object_08C2F6A4_3> second_pair)) {
    Frame frame(game, 0x40u);
    const u32 name = frame.at(8u);
    const u32 shared = frame.at(4u);
    const u32 first_low = first_pair->f0;
    const u32 first_high = first_pair->f4;
    const u32 second_low = second_pair->f0;
    const u32 second_high = second_pair->f4;
    func_08A69B3C(game, name, tag);
    const Ptr<Object_08C154EC> object = func_08A5BC20(game, 0x24u, 4u);
    func_08A80214(game, address_of(object->f0), name);
    object->f0 = 0x08CD47B8u;
    object->f18 = first_high;
    object->f14 = first_low;
    object->f20 = second_high;
    object->f1C = second_low;
    func_08A69D68(game, name);
    put(game, frame.at(0u), object);
    func_08A5D414(game, shared, frame.at(0u));
    func_08A7C5C8(game, self, shared);
    gt_core_holder_destroy(game, shared);
}

// Releases the library strings held in the 4-byte entries [first, last).
GT_FUNCTION(0x08C309E8u, func_08C309E8, Void, (Game &game, Ptr<u32> first, u32 last)) {
    Frame frame(game, 0x30u);
    for (Ptr<u32> entry = first; entry != last; ++entry) {
        const u32 text = *entry;
        release_text_203(game.rt, game.ctx, text, frame.at(0u));
    }
}

// Reads a count and that many key/value string pairs from `stream` into the container held at `holder`, creating it when
// there is none; an existing one may refuse them (virtual +0x90). Arguments: unused, stream, holder. Returns 0.
GT_FUNCTION(0x08C32D1Cu, func_08C32D1C, Word, (Game &game, Ptr<Object_08C32D1C>, Ptr<Object_08AA8F38> stream, Ptr<Object_08C32D1C_2> holder)) {
    Frame frame(game, 0x40u);
    const u32 count_slot = frame.at(8u);
    func_08C319D8(game, pointer_cast<Object_08AA91F8>(stream), count_slot);
    const u32 existing = holder->f0;
    if (existing == 0u) {
        const u32 made = frame.at(4u);
        func_08A813F4(game, made);
        if (holder != made) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(holder), word(game, made));
        gt_core_holder_destroy(game, made);
        const u32 key = frame.at(0xCu);
        const u32 value = frame.at(0x10u);
        for (u32 index = 0u; index < word(game, count_slot); ++index) {
            func_08A76AA0(game, key);
            func_08A76AA0(game, value);
            func_08C32AD4(game, stream, key);
            func_08C32AD4(game, stream, value);
            const u32 container = checked_container_203(game.rt, game.ctx, holder);
            call_virtual(game, container, 0xA0u, {container, key, value});
            gt_core_holder_destroy(game, value);
            gt_core_holder_destroy(game, key);
        }
    } else if (call_virtual(game, existing, 0x90u, {existing}).v0 == 0u) {
        const u32 key = frame.at(0xCu);
        const u32 value = frame.at(0x10u);
        for (u32 index = 0u; index < word(game, count_slot); ++index) {
            func_08A76AA0(game, key);
            func_08A76AA0(game, value);
            func_08C32AD4(game, stream, key);
            func_08C32AD4(game, stream, value);
            gt_core_holder_destroy(game, value);
            gt_core_holder_destroy(game, key);
        }
    } else {
        const u32 found = frame.at(0u);
        const u32 value = frame.at(0xCu);
        const u32 key = frame.at(0x10u);
        for (u32 index = 0u; index < word(game, count_slot); ++index) {
            func_08A76AA0(game, key);
            func_08A76AA0(game, value);
            func_08C32AD4(game, stream, key);
            const u32 container = checked_container_203(game.rt, game.ctx, holder);
            call_virtual(game, container, 0xA4u, {found, container, key});
            gt_core_holder_reset(game, value, word(game, found));
            gt_core_holder_destroy(game, found);
            if (word(game, value) != 0u) {
                func_08C32AD4(game, stream, value);
            } else {
                func_08C32AD4(game, stream, value);
                const u32 target = checked_container_203(game.rt, game.ctx, holder);
                call_virtual(game, target, 0xA0u, {target, key, value});
            }
            gt_core_holder_destroy(game, value);
            gt_core_holder_destroy(game, key);
        }
    }
    return 0u;
}

} // namespace gt::game
