// Structured rewrites of functions from 08A954B8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8F.hpp"
#include "gt/globals/08CB2.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/08BF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A954B8 {

using namespace gt::game::structured;

namespace {

// The object held at `operand`, asked through its virtual +0x3C; a null one is reported first.
static u32 operand_value_101(Runtime &rt, AllegrexContext &ctx, u32 operand) {
    const u32 object = word(rt, operand);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {text_08CB2328});
    return call_virtual(rt, ctx, object, 0x3Cu, {object});
}

// Copies an 8-byte value to `to`, leaving its two words in `low` and `high`.
static void copy_pair_101(Runtime &rt, u32 from, u32 to, u32 &low, u32 &high) {
    low = word(rt, from);
    high = word(rt, from + 4u);
    put(rt, to, low);
    put(rt, to + 4u, high);
}

} // namespace

} // namespace st_08A954B8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A954B8;

// Allocates a 0x18-byte object, constructs it from the signed byte in byte_value and hands it to `self` (a0) through 0x08A76AB4.
GT_FUNCTION(0x08A96060u, make_holder_from_value, Word, (Game &game, Ptr<u32> self, u32 byte_value)) {
    const u32 number = static_cast<u32>(static_cast<s32>(static_cast<s8>(byte_value)));
    GT_FRAME(0x20u);
    const Ptr<hByte> block = allocate_memory(game, 0x18u, 4u);
    hByte_construct(game, block, number);
    put(game, frame.at(0u), block);
    return Holder_copy(game, self, frame.at(0u));
}

// Method (result, -, args): makes a boolean object from what args[0] answers through virtual +0x30, hands it to `result`
// and returns `result`.
GT_FUNCTION(0x08A97ACCu, hBool_converted, Word, (Game &game, Ptr<hBool> value, u32, Ptr<Object_08A97ACC_2> arguments)) {
    const Ptr<hBool> result = value;
    const Ptr<Object_08A97ACC_2> args = arguments;
    GT_FRAME(0x20u);
    const u32 object = args->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 answer = call_virtual(game, object, 0x30u, {object}).v0;
    GT_LOCAL(u32, holder, 0u);
    adhoc_new_bool_object(game, address_of(holder), answer);
    Holder_copy_3(game, result, &holder);
    gt_core_holder_destroy(game, &holder);
    return result;
}

// Sets up `object`: runs its virtual +0x108 with a temporary string, stores a new weakly held handle at +0x38, registers three
// handlers and then each entry of a constant table of 0xC-byte entries, up to the sentinel. Returns the sentinel.
GT_FUNCTION(0x08A97FF8u, hBool_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x90u);
    const u32 text = frame.at(4u);
    const u32 method = object->method_table->registration_method;
    String_from_text(game, text, text_08CB2310, frame.at(1u));
    call_address(game, method, {object, text});
    const u32 characters = word(game, text);
    const u32 header = characters - 0xCu;
    if (header != &g_empty_string_sentinel) {
        const s32 uses = signed_of(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu));
        if (uses <= 0) String_free_block(game, header);
    }
    const Ptr<Object_08808D54> handle = hObject_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, handle);
    register_method_by_symbol(game, object, &g_method_symbol, 0x08A97C30u);
    register_value_member_with_pair(game, object, table_member_registrations, 0x08A978D4u);
    register_attribute(game, object, text_08CB2318, 0x08A974C8u, 0x08A974C8u);

    const u32 table = frame.at(8u);
    for (u32 offset = 0u; offset < 0x60u; offset += 4u) put(game, table + offset, word(game, data_hbool_member_entries + offset));
    for (Ptr<Object_08A97FF8_entry> entry = table; word(game, entry->symbol) != g_empty_symbol; ++entry) {
        construct_record_with_method_pair(game, object, entry->symbol, address_of(entry->method_pair));
    }
    return g_empty_symbol;
}

// Binary search over the items at table+0x14, indices [first, last), for the 64-bit key key_high:key_low that each item
// answers through virtual +0x50. Returns the index, or -1.
GT_FUNCTION(0x08A986F4u, find_index_by_key_2, Word, (Game &game, Ptr<Object_08A986F4> table, Ptr<Object_08A986F4>, u32 key_low, u32 key_high, u32 first, u32 last)) {
    GT_FRAME(0x30u);
    while (first != last) {
        const u32 middle = first + static_cast<u32>(signed_of(last - first) / 2);
        const u32 item = table->begin[middle];
        if (item == 0u) gt_core_null_object_check(game);
        const GuestResult item_key = call_virtual(game, item, 0x50u, {item});
        const u32 low = item_key.v0;
        const u32 high = item_key.v1;
        if (low == key_low && high == key_high) {
            return middle;
        }
        if (key_high < high || (key_high == high && key_low < low)) {
            last = middle;
        } else {
            first = middle + 1u;
        }
    }
    return 0xFFFFFFFFu;
}

// Method (out, -, mode, args): calls 0x08A99CB0 on a temporary object with up to two numbers taken from args[1] and args[2]
// as `mode` (1-3) says, and gives `out` an integer object with the result (-1 for any other mode).
GT_FUNCTION(0x08A99E1Cu, Array_indexOf, Word, (Game &game, u32 destination, Ptr<Object_0881E0AC_3> array, u32 argument_count, Ptr<u32> arguments)) {
    const u32 out = destination;
    const u32 mode = argument_count;
    const Ptr<u32> args = arguments;
    GT_FRAME(0x30u);
    u32 value = 0xFFFFFFFFu;
    if (mode == 2u) {
        GT_LOCAL(u32, source, 8u);
        hArray_holder_from(game, &source, array);
        const Ptr<Object_08A99CB0> target = source;
        if (target == 0u) gt_core_null_object_check(game);
        const u32 first = operand_value_101(game.rt, game.ctx, args + 4u);
        value = find_matching_index_2(game, target, args, first, 0xFFFFFFFFu);
        gt_core_holder_destroy(game, &source);
    } else if (mode == 3u) {
        GT_LOCAL(u32, source, 4u);
        hArray_holder_from(game, &source, array);
        const Ptr<Object_08A99CB0> target = source;
        if (target == 0u) gt_core_null_object_check(game);
        const u32 first = operand_value_101(game.rt, game.ctx, args + 4u);
        const u32 second = operand_value_101(game.rt, game.ctx, args + 8u);
        value = find_matching_index_2(game, target, args, first, second);
        gt_core_holder_destroy(game, &source);
    } else if (mode == 1u) {
        GT_LOCAL(u32, source, 0xCu);
        hArray_holder_from(game, &source, array);
        const Ptr<Object_08A99CB0> target = source;
        if (target == 0u) gt_core_null_object_check(game);
        value = find_matching_index_2(game, target, args, 0u, 0xFFFFFFFFu);
        gt_core_holder_destroy(game, &source);
    }
    GT_LOCAL(u32, holder, 0u);
    adhoc_new_integer_object(game, address_of(holder), value);
    if (out != address_of(holder)) gt_core_holder_reset(game, out, holder);
    return gt_core_holder_destroy(game, &holder);
}

// Refills the vector of smart pointers at self+0x14 from the object at *source_slot: resizes it to the count of virtual +0x7C, then
// sets each element to what virtual +0x84 makes for its index.
GT_FUNCTION(0x08A9ACC8u, hArray_fill_from_source, Word, (Game &game, Ptr<hArray> value, Ptr<Object_08A9ACC8_1> source_slot)) {
    const Ptr<hArray> self = value;
    const Ptr<Object_08A9ACC8_1> source = source_slot;
    GT_FRAME(0x30u);
    u32 object = source->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 count = call_virtual(game, object, 0x7Cu, {object}).v0;
    const Ptr<Object_089E8408_current> elements = address_of(self->elements);
    GT_LOCAL(u32, blank, 0u);
    Holder_make_empty(game, address_of(blank));
    const Ptr<Object_08BF0C9C_1> begin = elements->f0[0u];
    const Ptr<Object_08BF0C9C_1> end = elements->f0[1u];
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 2);
    if (count < size) {
        erase_holder_range(game, elements, begin + count * 4u, address_of(end->elements[0u].f0));
    } else {
        fill_insert_holder_copies(game, elements, end, count - size, &blank);
    }
    u32 result = gt_core_holder_destroy(game, &blank);

    GT_LOCAL(u32, item, 4u);
    for (u32 index = 0u; index != count; ++index) {
        object = source->f0;
        if (object == 0u) gt_core_null_object_check(game);
        call_virtual(game, object, 0x84u, {address_of(item), object, index});
        const Ptr<Object_08A9ACC8_element> element = elements->f0[0u] + index * 4u;
        if (element != address_of(item)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(element), item);
        result = gt_core_holder_destroy(game, &item);
    }
    return result;
}

// (destination, owner, target*, source*, three more): if the object at target's +0x30 has a non-empty list, links the two objects
// and has 0x08A64008 build a result that is assigned to `destination`, which is returned.
GT_FUNCTION(0x08A9C1C0u, run_function_with_receiver, Void, (Game &game, u32 destination, Ptr<Object_08A9BED4> owner, Ptr<u32> target, Ptr<Object_08A9C1C0_3> source, u32 first_extra, u32 second_extra, u32 third_extra)) {
    GT_FRAME(0x40u);
    Holder_make_empty(game, destination);
    Ptr<Object_08A90BF4> receiver = *target;
    if (receiver == 0u) {
        return;
    }
    const Ptr<Object_08A9C1C0_list_owner> list_owner = receiver->list_owner;
    if (list_owner == 0u) gt_core_null_object_check(game);
    const u32 list_begin = list_owner->list_begin;
    const u32 list_end = list_owner->list_end;
    if ((signed_of(list_end - list_begin) >> 2) == 0) {
        return;
    }
    u32 object = source->f0;
    if (object == 0u) gt_core_null_object_check(game);
    if (get_live_attached_object(game, object) == 0u) {
        object = source->f0;
        if (object == 0u) gt_core_null_object_check(game);
        set_attached_object(game, object, owner->attached_object);
    }
    receiver = *target;
    if (receiver == 0u) gt_core_null_object_check(game);
    set_weak_smart_pointer(game, receiver, source->f0);

    GT_LOCAL(u32, context, 4u);
    hThread_new_object(game, &context);
    const Ptr<Object_08A61584> machine = context;
    if (machine == 0u) gt_core_null_object_check(game);
    GT_LOCAL(u32, built, 0u);
    run_function_to_completion(game, address_of(built), machine, target, first_extra, second_extra, third_extra);
    if (destination != address_of(built)) gt_core_holder_reset(game, destination, built);
    gt_core_holder_destroy(game, &built);
    gt_core_holder_destroy(game, &context);
}

} // namespace gt::game

