// Structured rewrites of functions from 08C2E3D8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB3.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A7.hpp"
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
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

// The object held at `holder`, reporting to the null-object check when there is none.
static u32 checked_container_203(Runtime &rt, AllegrexContext &ctx, u32 holder) {
    const u32 container = word(rt, holder);
    if (container == 0u) call(rt, ctx, guest::null_object_check, {text_08CB30B8});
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
GT_FUNCTION(0x08C2E7C4u, insertion_sort_holders, Void, (Game &game, Ptr<Object_08C2E7C4> first, Ptr<u32> last, Ptr<Object_08A997D0_1> owner)) {
    GT_FRAME(0x40u);
    if (last == first) return;
    GT_LOCAL(u32, held, 4u);
    for (u32 current = first + 4u; current != last; current += 4u) {
        Holder_copy_3(game, address_of(held), current);
        const u32 goes_first = call_virtual(game, owner, 8u, {owner, address_of(held), first}).v0;
        if (goes_first != 0u) {
            const s32 count = signed_of(current - first) >> 2;
            u32 target = current;
            u32 source = current;
            for (s32 moved = 0; moved < count; ++moved) {
                source -= 4u;
                if (target != source) gt_core_holder_reset(game, target, word(game, source));
                target -= 4u;
            }
            if (first != address_of(held)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(first), held);
        } else {
            GT_LOCAL(Object_08C2E724_1, copy, 0u);
            Holder_copy_3(game, address_of(copy), &held);
            insert_holder_backward(game, current, &copy, owner);
            gt_core_holder_destroy(game, &copy.holder);
        }
        gt_core_holder_destroy(game, &held);
    }
}

// Insertion sort of [first, last): up to 16 holders in one call of 0x08C2E7C4, else the first 16 that way and each later
// one placed with 0x08C2E724. Arguments: first, last, owner.
GT_FUNCTION(0x08C2E8F4u, insertion_sort_holder_range, Void, (Game &game, Ptr<Object_08C2E7C4> first, Ptr<u32> last, Ptr<Object_08A997D0_1> owner)) {
    GT_FRAME(0x30u);
    if ((signed_of(last - first) >> 2) < 17) {
        insertion_sort_holders(game, first, last, owner);
        return;
    }
    u32 current = first + 0x40u;
    insertion_sort_holders(game, first, current, owner);
    GT_LOCAL(Object_08C2E724_1, copy, 0u);
    while (current != last) {
        Holder_copy_3(game, address_of(copy), current);
        insert_holder_backward(game, current, &copy, owner);
        current += 4u;
        gt_core_holder_destroy(game, &copy.holder);
    }
}

// Sifts `holder` up the heap of 4-byte holders at `array` from slot `size` while it is above `top`; the comparator's
// virtual +8 decides. Arguments: array, size, top, holder, comparator.
GT_FUNCTION(0x08C2EA68u, sift_up_holder_heap, Void, (Game &game, Ptr<u32> array, u32 size, s32 top, Ptr<Object_08C2EA68_3> holder, Ptr<Object_08A997D0_1> comparator)) {
    Ptr<u32> slot = array + size * 4u;
    {
        GT_FRAME(0x20u);
        u32 parent = static_cast<u32>(signed_of(size - 1u) / 2);
        u32 hole = size;
        u32 result = (size - 1u) + ((size - 1u) >> 31);
        if (top < signed_of(size)) {
            for (;;) {
                slot = array + parent * 4u;
                const u32 goes_down = call_virtual(game, comparator, 8u, {comparator, slot, holder}).v0;
                const Ptr<u32> hole_slot = array + hole * 4u;
                if (goes_down == 0u) {
                    slot = hole_slot;
                    result = 0u;
                    break;
                }
                if (hole_slot != slot) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(hole_slot), *slot);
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
GT_FUNCTION(0x08C2ECE8u, sort_holder_heap, Void, (Game &game, Ptr<u32> first, u32 last, Ptr<Object_08A997D0_1> comparator)) {
    const u32 bytes = last - first;
    GT_FRAME(0x30u);
    if ((signed_of(bytes) >> 2) >= 2) {
        GT_LOCAL(u32, value, 0u);
        GT_LOCAL(u32, held, 4u);
        u32 remaining = bytes - 4u;
        s32 count;
        do {
            last -= 4u;
            count = signed_of(remaining) >> 2;
            Holder_copy_3(game, address_of(held), last);
            remaining -= 4u;
            if (last != first) gt_core_holder_reset(game, last, *first);
            Holder_copy_3(game, address_of(value), &held);
            adjust_holder_heap(game, first, 0u, static_cast<u32>(count), address_of(value), comparator);
            gt_core_holder_destroy(game, &value);
            gt_core_holder_destroy(game, &held);
        } while (count >= 2);
    }
}

// Partial sort of holders: heaps [first, middle), lets every later element that compares before the top replace it, then
// heap sorts the range. Arguments: first, middle, last, comparator (virtual +8).
GT_FUNCTION(0x08C2EDC4u, partial_sort_holders, Void, (Game &game, Ptr<u32> first, Ptr<u32> middle, Ptr<u32> last, Ptr<Object_08A997D0_1> comparator)) {
    GT_FRAME(0x40u);
    const s32 count = signed_of(middle - first) >> 2;
    const u32 size = static_cast<u32>(count);
    if (count >= 2) {
        const u32 parent = (size - 2u) / 2u;
        GT_LOCAL(u32, value, 4u);
        u32 slot = first + parent * 4u;
        for (u32 done = 0u;; ++done) {
            Holder_copy_3(game, address_of(value), slot);
            adjust_holder_heap(game, first, parent - done, size, address_of(value), comparator);
            gt_core_holder_destroy(game, &value);
            if (parent == done) break;
            slot -= 4u;
        }
    }
    if (middle < last) {
        GT_LOCAL(u32, held, 8u);
        u32 current = middle;
        do {
            if (call_virtual(game, comparator, 8u, {comparator, current, first}).v0 != 0u) {
                GT_LOCAL(u32, value, 0u);
                Holder_copy_3(game, address_of(held), current);
                if (current != first) gt_core_holder_reset(game, current, *first);
                Holder_copy_3(game, address_of(value), &held);
                adjust_holder_heap(game, first, 0u, size, address_of(value), comparator);
                gt_core_holder_destroy(game, &value);
                gt_core_holder_destroy(game, &held);
            }
            current += 4u;
        } while (current < last);
    }
    sort_holder_heap(game, first, middle, comparator);
}

// Builds a 0x24-byte object from a tag and two word pairs, wraps it in a holder and hands it to `self`.
// Arguments: self, tag, first pair, second pair.
GT_FUNCTION(0x08C2F6A4u, construct_array_property_object, Void, (Game &game, Ptr<Object_08808D54> self, u32 tag, Ptr<Object_08C2F6A4_2> first_pair, Ptr<Object_08C2F6A4_3> second_pair)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08A69B3C, name, 8u);
    GT_LOCAL(Object_08A7C5C8_1, shared, 4u);
    const u32 first_low = first_pair->f0;
    const u32 first_high = first_pair->f4;
    const u32 second_low = second_pair->f0;
    const u32 second_high = second_pair->f4;
    Symbol_from_text(game, &name, tag);
    const Ptr<Object_08C154EC> object = allocate_memory(game, 0x24u, 4u);
    Class_08CD4120_construct(game, address_of(object->method_table), address_of(name));
    object->method_table = methods_08CD47B8;
    object->first_high = first_high;
    object->first_low = first_low;
    object->second_high = second_high;
    object->second_low = second_low;
    Symbol_release(game, &name.symbol);
    local_0 = object;
    func_08A5D414(game, &shared.value_holder, address_of(local_0));
    call_method_with_resolved_value(game, self, &shared);
    gt_core_holder_destroy(game, &shared.value_holder);
}

// Releases the library strings held in the 4-byte entries [first, last).
GT_FUNCTION(0x08C309E8u, release_string_range_3, Void, (Game &game, Ptr<u32> first, u32 last)) {
    GT_FRAME(0x30u);
    for (Ptr<u32> entry = first; entry != last; ++entry) {
        const u32 text = *entry;
        release_text_203(game.rt, game.ctx, text, frame.at(0u));
    }
}

// Reads a count and that many key/value string pairs from `stream` into the container held at `holder`, creating it when
// there is none; an existing one may refuse them (virtual +0x90). Arguments: unused, stream, holder. Returns 0.
GT_FUNCTION(0x08C32D1Cu, Class_08CD5588_read_map_entries, Word, (Game &game, Ptr<Object_08C32D1C>, Ptr<Object_08AA8F38> stream, Ptr<Object_08C32D1C_2> holder)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08AA1C2C_1, count_slot, 8u);
    read_length_and_byte_buffer(game, pointer_cast<Object_08AA91F8>(stream), &count_slot);
    const u32 existing = holder->f0;
    if (existing == 0u) {
        GT_LOCAL(u32, made, 4u);
        hMap_new_object(game, &made);
        if (holder != address_of(made)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(holder), made);
        gt_core_holder_destroy(game, &made);
        GT_LOCAL(Object_08AA9B68_1, key, 0xCu);
        GT_LOCAL(Object_08AA9B68_1, value, 0x10u);
        for (u32 index = 0u; index < count_slot.f0; ++index) {
            Holder_make_empty(game, address_of(key));
            Holder_make_empty(game, address_of(value));
            invoke_handler_and_return_self(game, stream, &key);
            invoke_handler_and_return_self(game, stream, &value);
            const u32 container = checked_container_203(game.rt, game.ctx, holder);
            call_virtual(game, container, 0xA0u, {container, address_of(key), address_of(value)});
            gt_core_holder_destroy(game, &value.f0);
            gt_core_holder_destroy(game, &key.f0);
        }
    } else if (call_virtual(game, existing, 0x90u, {existing}).v0 == 0u) {
        GT_LOCAL(Object_08AA9B68_1, key, 0xCu);
        GT_LOCAL(Object_08AA9B68_1, value, 0x10u);
        for (u32 index = 0u; index < count_slot.f0; ++index) {
            Holder_make_empty(game, address_of(key));
            Holder_make_empty(game, address_of(value));
            invoke_handler_and_return_self(game, stream, &key);
            invoke_handler_and_return_self(game, stream, &value);
            gt_core_holder_destroy(game, &value.f0);
            gt_core_holder_destroy(game, &key.f0);
        }
    } else {
        GT_LOCAL(u32, found, 0u);
        GT_LOCAL(Object_08AA9B68_1, value, 0xCu);
        GT_LOCAL(Object_08AA9B68_1, key, 0x10u);
        for (u32 index = 0u; index < count_slot.f0; ++index) {
            Holder_make_empty(game, address_of(key));
            Holder_make_empty(game, address_of(value));
            invoke_handler_and_return_self(game, stream, &key);
            const u32 container = checked_container_203(game.rt, game.ctx, holder);
            call_virtual(game, container, 0xA4u, {address_of(found), container, address_of(key)});
            gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(&value), found);
            gt_core_holder_destroy(game, &found);
            if (value.f0 != 0u) {
                invoke_handler_and_return_self(game, stream, &value);
            } else {
                invoke_handler_and_return_self(game, stream, &value);
                const u32 target = checked_container_203(game.rt, game.ctx, holder);
                call_virtual(game, target, 0xA0u, {target, address_of(key), address_of(value)});
            }
            gt_core_holder_destroy(game, &value.f0);
            gt_core_holder_destroy(game, &key.f0);
        }
    }
    return 0u;
}

} // namespace gt::game
