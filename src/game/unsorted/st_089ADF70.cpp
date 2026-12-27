// Structured rewrites of functions from 089ADF70 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0880.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/089B.hpp"
#include "gt/types/08BF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089ADF70 {

using namespace gt::game::structured;

namespace {

// Drops one reference to the string whose characters start at `data` (its header is 0xC bytes before, the count 4 bytes
// before). The shared empty string at 0x08D74FD0 is never released.
static void release_string_067(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 header = data - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

} // namespace st_089ADF70
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089ADF70;

// Reads two floats from the object prepared from argument 1, boxes each into a new float object stored in the two words
// at +0x14 of a new two-entry holder, and stores that holder in the destination (argument 0).
GT_FUNCTION(0x089ADF70u, MRenderContext_getMousePosition, Word, (Game &game, u32 destination, u32 a1)) {
    Frame frame(game, 0x40u);
    const u32 second_box = frame.at(0u);
    const u32 first_box = frame.at(4u);
    const u32 prepared = frame.at(8u);
    const u32 first_float = frame.at(0xCu);
    const u32 second_float = frame.at(0x10u);
    const u32 entries = frame.at(0x14u);

    func_089AB370(game, prepared, a1);
    const Ptr<Object_08809BB0_1> object = word(game, prepared);
    if (object == 0u) gt_core_null_object_check(game);
    func_089AA95C(game, object, first_float, second_float);
    gt_core_holder_destroy(game, prepared);
    func_08A98C1C(game, entries, 2u);

    const u32 first_slot = word(game, word(game, entries) + 0x14u);
    adhoc_new_float_object(game, first_box, float_at(game, first_float));
    if (first_slot != first_box) gt_core_holder_reset(game, first_slot, word(game, first_box));
    gt_core_holder_destroy(game, first_box);

    const float second_value = float_at(game, second_float);
    const u32 second_slot = word(game, word(game, entries) + 0x14u) + 4u;
    adhoc_new_float_object(game, second_box, second_value);
    if (second_slot != second_box) gt_core_holder_reset(game, second_slot, word(game, second_box));
    gt_core_holder_destroy(game, second_box);

    if (destination != entries) gt_core_holder_reset(game, destination, word(game, entries));
    return gt_core_holder_destroy(game, entries);
}

// Only when argument 2 is 1: asks the object behind *argument 3 for a string (virtual +0xC), hands it to virtual +0x188
// of the object prepared from argument 1, and releases both.
GT_FUNCTION(0x089AEB0Cu, MRenderContext_shotScreen, Word, (Game &game, u32, u32 a1, u32 mode, Ptr<Object_089AEB0C_3> source)) {
    Frame frame(game, 0x20u);
    if (mode != 1u) {
        return 1u;
    }
    const u32 prepared = frame.at(4u);
    const u32 text = frame.at(8u);

    func_089AB370(game, prepared, a1);
    const u32 object = source->f0;
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0xCu, {text, object});
    const u32 target = word(game, prepared);
    if (target == 0u) gt_core_null_object_check(game);
    call_virtual(game, target, 0x188u, {target, word(game, text)});

    const u32 data = word(game, text);
    release_string_067(game.rt, game.ctx, data, frame.at(0u));
    return gt_core_holder_destroy(game, prepared);
}

// When argument 2 is positive: gets the string of the object behind *argument 3, turns it into an integer through
// 0x089C677C on the object 0x089C9C34 returns, and stores that integer object in the holder of argument 0.
GT_FUNCTION(0x089AEBE4u, MRenderContext_existGpbBinary, Void, (Game &game, u32 destination, u32, u32 a2, Ptr<Object_089AEBE4_3> source)) {
    Frame frame(game, 0x30u);
    if (signed_of(a2) <= 0) return;
    const u32 text = frame.at(4u);
    const u32 owner_holder = frame.at(8u);
    const u32 number = frame.at(0xCu);

    func_089C9C34(game, owner_holder);
    const Ptr<Object_089C677C> owner = word(game, owner_holder);
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 object = source->f0;
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0xCu, {text, object});
    const u32 parsed = func_089C677C(game, owner, text);
    adhoc_new_integer_object(game, number, parsed);
    const u32 boxed = word(game, number);
    if (destination != number) gt_core_holder_reset(game, destination, boxed);
    gt_core_holder_destroy(game, number);

    const u32 data = word(game, text);
    release_string_067(game.rt, game.ctx, data, frame.at(0u));
    gt_core_holder_destroy(game, owner_holder);
}

// Under the lock at 0x08CF4A04: retains the object (argument 1), marks it (+0x138 bit 9), finds or inserts the node of
// this owner's (argument 0) key in a tree, gives the node a new callback block, and notifies around the object's virtual +0x164.
GT_FUNCTION(0x089AFC78u, func_089AFC78, Void, (Game &game, Ptr<Object_08809BB0_1> self, Ptr<Object_089AFC78_1> object)) {
    Frame frame(game, 0x50u);
    const u32 key_slot = frame.at(0u);
    const u32 entry = frame.at(4u);
    const u32 record = frame.at(0xCu);
    const u32 tree = frame.at(0x10u);
    const u32 end_node = frame.at(0x14u);

    gt_libc_page_heap_heap_lock(game, 0x08CF4A04u);
    gt_core_object_retain(game, object);
    object->f138 |= 0x200u;
    func_089AFA10(game, self, self + 0x30u, address_of(self->f18));
    put(game, record, 0x08CCFD88u);
    put(game, frame.at(0x24u), 0u);
    put(game, end_node, 0u);
    put(game, frame.at(0x18u), 0u);
    put(game, frame.at(0x1Cu), end_node);
    put(game, frame.at(0x20u), end_node);
    put(game, key_slot, func_089B9E60(game));  // a0 is not set for this call
    Ptr<Object_08B5F174> node = func_08BF9104(game, tree, key_slot);
    if (node == end_node || word(game, key_slot) < node->f10.f0) {
        put(game, entry, word(game, key_slot));
        put(game, frame.at(8u), 0u);
        node = func_08BF99BC(game, tree, node, entry);
    }
    const Ptr<Object_08BF8BFC> block = static_cast<u32>(func_08B62344(game, 0xCu));
    block->f0 = 0x08CCEA88u;
    block->f4 = 0x08BF8A7Cu;
    block->f8 = 0u;
    node->f10.f4 = block;
    put(game, record, 0x08CCEA78u);
    put(game, frame.at(0x28u), object);
    func_089A931C(game, self, record);
    call_virtual(game, object, 0x164u, {object, self});
    func_089A9314(game, self, record);
    gt_core_object_release(game, pointer_cast<Object_08A5B970>(object));
    func_08A5BC6C(game);
    put(game, record, 0x08CCEA78u);
    func_089FD82C(game, record);
    gt_libc_page_heap_heap_unlock(game, 0x08CF4A04u);
}

// With argument 2 (count) of 2 or more: collects values of the source (argument 3) into a temporary vector (its own items
// if virtual +0x78 says so, else the count - 1 words from +4) and passes it to 0x089B1CC8 on the object of argument 1.
GT_FUNCTION(0x089B1D10u, MRenderContext_insertPage, Word, (Game &game, u32, u32 destination, u32 count, Ptr<Object_089B1D10_3> source)) {
    Frame frame(game, 0x60u);
    if (signed_of(count) < 2) {
        return 1u;
    }
    const u32 prepared = frame.at(0xCu);
    const u32 copy = frame.at(0x1Cu);
    const u32 vector = frame.at(0x20u);  // begin, end, capacity end
    const u32 vector_end = frame.at(0x24u);
    const u32 vector_capacity = frame.at(0x28u);

    func_089A354C(game, copy, address_of(source->f0));
    const u32 list = source->f4.f0;
    put(game, vector, 0u);
    put(game, vector_end, 0u);
    put(game, vector_capacity, 0u);
    if (list == 0u) gt_core_null_object_check(game);
    if (call_virtual(game, list, 0x78u, {list}).v0 != 0u) {
        const u32 counted = source->f4.f0;
        if (counted == 0u) gt_core_null_object_check(game);
        const u32 wanted = call_virtual(game, counted, 0x7Cu, {counted}).v0;
        const Ptr<u8> end = word(game, vector_end);
        const Ptr<u8> begin = word(game, vector);
        const u32 size = static_cast<u32>(signed_of(end - begin) >> 2);
        const u32 zero = frame.at(8u);
        put(game, zero, 0u);
        if (wanted < size) {
            func_08BF9B6C(game, vector, begin + wanted * 4u, end);
        } else {
            func_08BFB68C(game, vector, end, wanted - size, zero);
        }
        const u32 item = frame.at(0x14u);
        const u32 item_copy = frame.at(0x18u);
        for (u32 index = 0u; index != wanted; ++index) {
            const Ptr<u32> slot = word(game, vector) + index * 4u;
            const u32 items = source->f4.f0;
            if (items == 0u) gt_core_null_object_check(game);
            call_virtual(game, items, 0x84u, {item, items, index});
            func_089A354C(game, item_copy, item);
            *slot = word(game, item_copy);
            gt_core_holder_destroy(game, item_copy);
            gt_core_holder_destroy(game, item);
        }
    } else {
        const Ptr<u8> end = word(game, vector_end);
        const Ptr<u8> begin = word(game, vector);
        const u32 wanted = count - 1u;
        const u32 size = static_cast<u32>(signed_of(end - begin) >> 2);
        const u32 zero = frame.at(4u);
        put(game, zero, 0u);
        if (wanted < size) {
            func_08BF9B6C(game, vector, begin + wanted * 4u, end);
        } else {
            func_08BFB68C(game, vector, end, wanted - size, zero);
        }
        const u32 item_copy = frame.at(0x10u);
        Ptr<Object_0880B184_2> from = address_of(source->f4);
        u32 offset = 0u;
        for (u32 next = 1u; next != count; ++next, offset += 4u, ++from) {
            const u32 base = word(game, vector);
            func_089A354C(game, item_copy, from);
            put(game, base + offset, word(game, item_copy));
            gt_core_holder_destroy(game, item_copy);
        }
    }
    func_089AB370(game, prepared, destination);
    const Ptr<Object_08809BB0_1> target = word(game, prepared);
    if (target == 0u) gt_core_null_object_check(game);
    func_089B1CC8(game, target, word(game, copy), vector);
    gt_core_holder_destroy(game, prepared);
    func_08BF8B48(game, word(game, vector), word(game, vector_end));
    const u32 storage = word(game, vector);
    if (storage != 0u) func_08A5BC54(game, storage);
    return gt_core_holder_destroy(game, copy);
}

// Static initialiser shape: only for (argument 0, argument 1) == (1, 0xFFFF) it registers three static objects, the last
// with a copy of the two words at 0x08C8C914.
GT_FUNCTION(0x089B35BCu, func_089B35BC, Word, (Game &game, u32 initialise, u32 priority)) {
    Frame frame(game, 0x20u);
    if (initialise != 1u) {
        return 1u;
    }
    if (priority != 0xFFFFu) return 0xFFFFu;
    func_08A92114(game, 0x08CF4B78u, 0x08CA5630u, 0x130u, 0x089B3418u, 0x089B3CD8u, 0x089B343Cu);
    func_0897D534(game, 0x08CF4B68u, 0x08CA5630u, 0x089B437Cu, 0x089B3A58u);
    const u32 high = word(game, 0x08C8C918u);
    const u32 low = word(game, 0x08C8C914u);
    const u32 pair = frame.at(0u);
    put(game, pair, low);
    put(game, pair + 4u, high);
    return func_08BFD208(game, 0x08CF4B94u, 0x08CA563Cu, pair);
}

// When argument 2 is positive: gets an object from 0x089B3840 and passes it to 0x089B34B0 with whether virtual +0x3C of
// the object behind *argument 3 answered non-zero.
GT_FUNCTION(0x089B3880u, MProject_exportRootWindow, Void, (Game &game, u32, u32 a1, u32 a2, Ptr<Object_089B3880_3> source)) {
    Frame frame(game, 0x20u);
    if (signed_of(a2) <= 0) return;
    const u32 owner_holder = frame.at(0u);
    func_089B3840(game, owner_holder, a1);
    const Ptr<Object_089B34B0> owner = word(game, owner_holder);
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 object = source->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 answer = call_virtual(game, object, 0x3Cu, {object}).v0;
    func_089B34B0(game, owner, answer != 0u ? 1u : 0u);
    gt_core_holder_destroy(game, owner_holder);
}

// Walks the nodes from object (argument 0) +0xF4 and returns the last one whose name equals the string at *argument 1
// (compare the common length, then the lengths); 0 when none does.
GT_FUNCTION(0x089B3A9Cu, func_089B3A9C, Word, (Game &game, Ptr<Object_089B3A9C> object, Ptr<Object_089B3A9C_1> wanted)) {
    Frame frame(game, 0x40u);
    const u32 name = frame.at(4u);
    const u32 wanted_length = frame.at(8u);
    const u32 name_length = frame.at(0xCu);
    Ptr<Object_08808D54> found = 0u;
    for (Ptr<Object_08808D54> node = object->fF4; node != 0u; node = func_08968A38(game, node)) {
        const Ptr<u8> value = func_08A7BDB0(game, pointer_cast<Object_08A7BDB0>(node));
        func_08B85EB8(game, name, value, frame.at(1u));
        const Ptr<Object_08838DA8_1> head = wanted->f0;
        const Ptr<Object_08838DA8_1> data = word(game, name);
        const u32 length = word(game, head - 0xCu);
        put(game, wanted_length, length);
        const u32 other = word(game, data - 0xCu);
        const Ptr<Object_089B3A9C_shorter> shorter = other < length ? name_length : wanted_length;
        put(game, name_length, other);
        u32 difference = length - other;
        const u32 compared = gt_libc_memcmp(game, head, data, shorter->f0);
        if (compared != 0u) difference = compared;
        if (difference == 0u) found = node;
        release_string_067(game.rt, game.ctx, data, frame.at(0u));
    }
    return found;
}

// When argument 2 is positive: looks up (0x089B3A9C) the node named by the string of the object behind *argument 3 in the
// object from 0x089B3840, boxes it with 0x089A32B4 and stores the box in the holder of argument 0.
GT_FUNCTION(0x089B3DC0u, MProject_findPage, Void, (Game &game, u32 destination, u32 a1, u32 a2, Ptr<Object_089B3DC0_3> source)) {
    Frame frame(game, 0x40u);
    if (signed_of(a2) <= 0) return;
    const u32 node_slot = frame.at(4u);
    const u32 box = frame.at(8u);
    const u32 text = frame.at(0xCu);
    const u32 owner_holder = frame.at(0x10u);

    func_089B3840(game, owner_holder, a1);
    const Ptr<Object_089B3A9C> owner = word(game, owner_holder);
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 object = source->f0;
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0xCu, {text, object});
    const Ptr<Object_08808D54> node = func_089B3A9C(game, owner, text);

    const u32 data = word(game, text);
    release_string_067(game.rt, game.ctx, data, frame.at(0u));
    put(game, node_slot, node);
    func_089A32B4(game, box, node_slot);
    const u32 boxed = word(game, box);
    if (destination != box) gt_core_holder_reset(game, destination, boxed);
    gt_core_holder_destroy(game, box);
    gt_core_holder_destroy(game, owner_holder);
}

} // namespace gt::game
