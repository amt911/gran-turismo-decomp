// Structured rewrites of functions from 08C05FCC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CCF.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/08C0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C05FCC {

using namespace gt::game::structured;

namespace {

// A pointer to member function {pointer, flags} applied to an object: flags >> 1 moves `this`; flags & 1 makes the
// pointer an offset into the vtable at +0 of the moved object (`slot` is then the entry's address, else 0).
struct BoundMember_153 {
    u32 self;
    u32 pointer;
    u32 flags;
    u32 target;
    u32 slot;
};
static BoundMember_153 bind_member_153(Game &game, u32 member, u32 object) {
    const u32 flags = word(game, member + 4u);
    const u32 pointer = word(game, member);
    const u32 self = object + static_cast<u32>(signed_of(flags) >> 1);
    if ((flags & 1u) == 0u) return {self, pointer, flags, pointer, 0u};
    const u32 slot = word(game, self) + pointer;
    return {self, pointer, flags, word(game, slot), slot};
}

} // namespace

} // namespace st_08C05FCC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C05FCC;

// Calls the member bound at binding+0x14 on the object, then the member bound at binding+0x1C on what it answered,
// with that answer as the argument too.
static u32 call_bound_pair_153(Game &game, u32 binding, u32 object) {
    GT_FRAME(0x10u);
    const BoundMember_153 first = bind_member_153(game, binding + 0x14u, object);
    const u32 answer = call_pointer(game, first.target, {first.self, object, first.pointer, first.target}).v0;
    const BoundMember_153 second = bind_member_153(game, binding + 0x1Cu, answer);
    return call_pointer(game, second.target, {second.self, answer}).v0;
}

// Builds a 0x2C-byte object with the given vtable from a name and three word pairs, wraps it in a holder, hands the
// holder to 0x08A7C5C8 for the owner and destroys the local holder. Arguments: owner, text, pair, pair, pair.
static void make_held_object_153(Game &game, u32 owner, u32 text, u32 pair, u32 third, u32 fourth, u32 vtable) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 name = frame.at(8u);
    GT_LOCAL(Object_08A7C5C8_1, holder, 4u);
    put(game, frame.at(0x10u), owner);  // read back after the calls
    const u32 first = word(game, pair);
    const u32 second = word(game, pair + 4u);
    const u32 third_first = word(game, third);
    const u32 fourth_first = word(game, fourth);
    const u32 third_second = word(game, third + 4u);
    const u32 fourth_second = word(game, fourth + 4u);
    Symbol_from_text(game, name, text);
    const u32 object = allocate_memory(game, 0x2Cu, 4u);
    Class_08CD4730_construct(game, object, name);
    put(game, object, vtable);
    put(game, object + 0x18u, second);
    put(game, object + 0x14u, first);
    put(game, object + 0x20u, third_second);
    put(game, object + 0x1Cu, third_first);
    put(game, object + 0x28u, fourth_second);
    put(game, object + 0x24u, fourth_first);
    Symbol_release(game, name);
    local_0 = object;
    func_08A5D414(game, &holder.value_holder, address_of(local_0));
    call_method_with_resolved_value(game, word(game, frame.at(0x10u)), &holder);
    gt_core_holder_destroy(game, &holder.value_holder);
}

// Calls the member bound at binding+0x14 on `object`, then the one at binding+0x1C on its answer to fill `result`.
// Arguments: result, binding, object. Returns result.
GT_FUNCTION(0x08C05FCCu, Class_08CCF4A8_call_bound_member_chain, Word, (Game &game, Ptr<Object_08C04620> result, u32 binding, u32 object)) {
    GT_FRAME(0x10u);
    const BoundMember_153 first = bind_member_153(game, binding + 0x14u, object);
    const u32 answer = call_pointer(game, first.target, {first.self, first.pointer, object}).v0;
    const BoundMember_153 second = bind_member_153(game, binding + 0x1Cu, answer);
    call_pointer(game, second.target, {result, second.self});
    return result;
}

// Erases [first, last) from a vector of 0x10-byte entries (end pointer at +4): moves the tail down, destroys the
// leftovers and lowers the end. Arguments: vector, first, last. Returns first.
GT_FUNCTION(0x08C06570u, erase_vector_range_2, Void, (Game &game, Ptr<Object_089E8408_current> vector, u32 first, u32 last)) {
    GT_FRAME(0x40u);
    const s32 count = signed_of(vector->f0[1u] - last) >> 4;
    u32 target = first;
    u32 source = last;
    for (s32 index = 0; index < count; ++index) {
        Vector4_assign(game, target, source);
        source += 0x10u;
        target += 0x10u;
    }
    func_08C06560(game, target, vector->f0[1u]);
    vector->f0[1u] -= ((last - first) & ~0xFu);
}

// Converts the three words at `values` with 0x08AA2AFC, calls the member bound at binding+0x14 on *source, then
// tail-calls the one at binding+0x1C on its answer with the three results. Arguments: binding, -, source, -, values.
GT_FUNCTION(0x08C07510u, Class_08CCF730_call_member_chain_with_bools, Word, (Game &game, u32 binding, u32, Ptr<u32> source, u32, u32 values)) {
    u32 x;
    u32 y;
    u32 z;
    BoundMember_153 second;
    {
        GT_FRAME(0x20u);
        x = get_held_bool(game, values);
        y = get_held_bool(game, values + 4u);
        z = get_held_bool(game, values + 8u);
        const BoundMember_153 first = bind_member_153(game, binding + 0x14u, *source);
        const u32 answer = call_pointer(game, first.target, {first.self, first.flags, first.pointer, first.target}).v0;
        second = bind_member_153(game, binding + 0x1Cu, answer);
    }
    low_word_before(game, second.slot);
    return call_address(game, second.target, {second.self, x, y, z}).v0;
}

// Two chained bound member calls (see call_bound_pair_153). Arguments: binding, object.
GT_FUNCTION(0x08C07A2Cu, Class_08CCF6A0_call_bound_member_pair, Word, (Game &game, u32 binding, u32 object)) {
    return call_bound_pair_153(game, binding, object);
}

// Makes a held object with vtable 0x08CCF910. Arguments: owner, text, pair, pair, pair.
GT_FUNCTION(0x08C09C5Cu, make_held_object, Void, (Game &game, u32 owner, u32 text, u32 pair, u32 third, u32 fourth)) {
    make_held_object_153(game, owner, text, pair, third, fourth, methods_08CCF910);
}

// Two chained bound member calls (see call_bound_pair_153). Arguments: binding, object.
GT_FUNCTION(0x08C0A51Cu, Class_08CCF958_call_bound_member_pair, Word, (Game &game, u32 binding, u32 object)) {
    return call_bound_pair_153(game, binding, object);
}

// Makes a held object with vtable 0x08CCFC00. Arguments: owner, text, pair, pair, pair.
GT_FUNCTION(0x08C0B6BCu, make_held_object_2, Void, (Game &game, u32 owner, u32 text, u32 pair, u32 third, u32 fourth)) {
    make_held_object_153(game, owner, text, pair, third, fourth, methods_08CCFC00);
}

// Converts `value` with 0x08AA2A30, runs the two bound members of `binding` on *source, turns the answer into a holder
// through a temporary and stores it in `result`. Arguments: binding, result, source, -, value.
GT_FUNCTION(0x08C0C414u, Class_08CCFCF8_store_bound_call_result, Void, (Game &game, u32 binding, u32 result, Ptr<u32> source, u32, u32 value)) {
    GT_FRAME(0x40u);
    const u32 converted = get_held_integer(game, value);
    const BoundMember_153 first = bind_member_153(game, binding + 0x14u, *source);
    const u32 answer = call_pointer(game, first.target, {first.self, first.flags, first.pointer, first.target}).v0;
    const BoundMember_153 second = bind_member_153(game, binding + 0x1Cu, answer);
    const Ptr<Object_089F9B34> product = call_pointer(game, second.target, {second.self, converted}).v0;
    const u32 temporary = frame.at(4u);
    GT_LOCAL(u32, holder, 0u);
    copy_color_array_storage(game, temporary, product);
    build_color_array_from_copy(game, address_of(holder), temporary);
    if (result != address_of(holder)) gt_core_holder_reset(game, result, holder);
    gt_core_holder_destroy(game, &holder);
    destroy_range_and_free(game, temporary);
}

// Makes a 0x24-byte object with vtable 0x08CCFD40 from a name and two word pairs, wraps it in a holder, hands the
// holder to 0x08A7C5C8 for the owner and destroys the local holder. Arguments: owner, text, pair, pair.
GT_FUNCTION(0x08C0C8F4u, func_08C0C8F4, Word, (Game &game, Ptr<Object_08808D54> owner, u32 text, Ptr<Object_08C0C8F4_2> pair, Ptr<Object_08C0C8F4_3> third)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08A69B3C, name, 8u);
    GT_LOCAL(Object_08A7C5C8_1, holder, 4u);
    const u32 first = pair->f0;
    const u32 second = pair->f4;
    const u32 third_first = third->f0;
    const u32 third_second = third->f4;
    Symbol_from_text(game, &name, text);
    const Ptr<Object_08C0C3EC> object = allocate_memory(game, 0x24u, 4u);
    Class_08CD4120_construct(game, address_of(object->method_table), address_of(name));
    object->method_table = methods_08CCFD40;
    object->first_adjust = second;
    object->first_member = first;
    object->second_adjust = third_second;
    object->table_offset = third_first;
    Symbol_release(game, &name.symbol);
    local_0 = object;
    func_08A5D414(game, &holder.value_holder, address_of(local_0));
    call_method_with_resolved_value(game, owner, &holder);
    return gt_core_holder_destroy(game, &holder.value_holder);
}

// Inserts a 0x40-byte record before `position` in a vector {begin, end, capacity}: appends in place when position is the
// end and there is room, else 0x08C0D100 does it. Arguments: vector, position, record. Returns the record's new address.
GT_FUNCTION(0x08C0D458u, insert_record_at_3, Word, (Game &game, Ptr<Object_08BE5A78> vector, Ptr<Object_089F7908> position, Ptr<Object_08BE5988> record)) {
    GT_FRAME(0x20u);
    Ptr<Object_08C0CE08_2> begin = pointer_cast<Object_08C0CE08_2>(vector->begin);
    Ptr<Object_089F7908> end = pointer_cast<Object_089F7908>(vector->end);
    const Ptr<Object_0897434C> capacity = vector->capacity;
    const s32 index = signed_of(position - begin) >> 6;
    if (end == capacity || end != position) {
        insert_record(game, vector, position, record);
        begin = pointer_cast<Object_08C0CE08_2>(vector->begin);
    } else {
        if (end != 0u) {
            // All fields are read before the first store: the two records may overlap.
            const u32 field_4 = record->f4;
            const u32 field_8 = record->f8;
            const float field_c = record->fC[0u];
            const float field_10 = record->fC[1u];
            const float field_14 = record->fC[2u];
            const float field_18 = record->fC[3u];
            const float field_1c = record->fC[4u];
            end->f4 = field_4;
            end->f8 = field_8;
            end->fC = field_c;
            end->f10 = field_10;
            end->f14 = field_14;
            end->f18 = field_18;
            end->f1C = field_1c;
            end->method_table = methods_08CCFC90;
            copy_color_array_storage(game, end + 0x20u, address_of(record->f20));
            copy_color_array_storage(game, end + 0x30u, record + 0x30u);
            end = pointer_cast<Object_089F7908>(vector->end);
            begin = pointer_cast<Object_08C0CE08_2>(vector->begin);
        }
        vector->end = end + 0x40u;
    }
    return begin + static_cast<u32>(index) * 0x40u;
}

// Copies the 0x20-byte records in [first, last) to `destination` (0x0896418C, then the word at +0x10); a null
// destination slot is skipped. Returns the advanced destination.
GT_FUNCTION(0x08C0D880u, copy_20_byte_records_on_grow, Word, (Game &game, Ptr<Object_08C0D880> source, u32 last, Ptr<Object_08C0D880_2> destination)) {
    GT_FRAME(0x20u);
    for (; source != last; ++source, ++destination) {
        if (destination != 0u) {
            copy_vec4_over_default_2(game, destination, source);
            destination->f10 = source->f10;
        }
    }
    return destination;
}

} // namespace gt::game
