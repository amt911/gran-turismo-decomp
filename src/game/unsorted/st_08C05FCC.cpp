// Structured rewrites of functions from 08C05FCC on, in address order (each was a register-style body before; same address, same behaviour).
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
    u32 self, pointer, flags, target, slot;
};
static BoundMember_153 bind_member_153(Runtime &rt, u32 member, u32 object) {
    const u32 flags = word(rt, member + 4u);
    const u32 pointer = word(rt, member);
    const u32 self = object + static_cast<u32>(signed_of(flags) >> 1);
    if ((flags & 1u) == 0u) return {self, pointer, flags, pointer, 0u};
    const u32 slot = word(rt, self) + pointer;
    return {self, pointer, flags, word(rt, slot), slot};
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
    Frame frame(game, 0x10u);
    const BoundMember_153 first = bind_member_153(game, binding + 0x14u, object);
    const u32 answer = call_pointer(game, first.target, {first.self, object, first.pointer, first.target}).v0;
    const BoundMember_153 second = bind_member_153(game, binding + 0x1Cu, answer);
    return call_pointer(game, second.target, {second.self, answer}).v0;
}

// Builds a 0x2C-byte object with the given vtable from a name and three word pairs, wraps it in a holder, hands the
// holder to 0x08A7C5C8 for the owner and destroys the local holder. Arguments: owner, text, pair, pair, pair.
static void make_held_object_153(Game &game, u32 owner, u32 text, u32 pair, u32 third, u32 fourth, u32 vtable) {
    Frame frame(game, 0x50u);
    const u32 name = frame.at(8u);
    const u32 holder = frame.at(4u);
    put(game, frame.at(0x10u), owner);  // read back after the calls
    const u32 first = word(game, pair);
    const u32 second = word(game, pair + 4u);
    const u32 third_first = word(game, third);
    const u32 fourth_first = word(game, fourth);
    const u32 third_second = word(game, third + 4u);
    const u32 fourth_second = word(game, fourth + 4u);
    func_08A69B3C(game, name, text);
    const u32 object = func_08A5BC20(game, 0x2Cu, 4u);
    func_08A98220(game, object, name);
    put(game, object, vtable);
    put(game, object + 0x18u, second);
    put(game, object + 0x14u, first);
    put(game, object + 0x20u, third_second);
    put(game, object + 0x1Cu, third_first);
    put(game, object + 0x28u, fourth_second);
    put(game, object + 0x24u, fourth_first);
    func_08A69D68(game, name);
    put(game, frame.at(0u), object);
    func_08A5D414(game, holder, frame.at(0u));
    func_08A7C5C8(game, word(game, frame.at(0x10u)), holder);
    gt_core_holder_destroy(game, holder);
}

// Calls the member bound at binding+0x14 on `object`, then the one at binding+0x1C on its answer to fill `result`.
// Arguments: result, binding, object. Returns result.
GT_FUNCTION(0x08C05FCCu, func_08C05FCC, Word, (Game &game, u32 result, u32 binding, u32 object)) {
    Frame frame(game, 0x10u);
    const BoundMember_153 first = bind_member_153(game, binding + 0x14u, object);
    const u32 answer = call_pointer(game, first.target, {first.self, first.pointer, object}).v0;
    const BoundMember_153 second = bind_member_153(game, binding + 0x1Cu, answer);
    call_pointer(game, second.target, {result, second.self});
    return result;
}

// Erases [first, last) from a vector of 0x10-byte entries (end pointer at +4): moves the tail down, destroys the
// leftovers and lowers the end. Arguments: vector, first, last. Returns first.
GT_FUNCTION(0x08C06570u, func_08C06570, Void, (Game &game, u32 vector, u32 first, u32 last)) {
    Frame frame(game, 0x40u);
    const s32 count = signed_of(word(game, vector + 4u) - last) >> 4;
    u32 target = first;
    u32 source = last;
    for (s32 index = 0; index < count; ++index) {
        func_089641C4(game, target, source);
        source += 0x10u;
        target += 0x10u;
    }
    func_08C06560(game, target, word(game, vector + 4u));
    put(game, vector + 4u, word(game, vector + 4u) - ((last - first) & ~0xFu));
}

// Converts the three words at `values` with 0x08AA2AFC, calls the member bound at binding+0x14 on *source, then
// tail-calls the one at binding+0x1C on its answer with the three results. Arguments: binding, -, source, -, values.
GT_FUNCTION(0x08C07510u, func_08C07510, Word, (Game &game, u32 binding, u32, u32 source, u32, u32 values)) {
    u32 x, y, z;
    BoundMember_153 second;
    {
        Frame frame(game, 0x20u);
        x = func_08AA2AFC(game, values);
        y = func_08AA2AFC(game, values + 4u);
        z = func_08AA2AFC(game, values + 8u);
        const BoundMember_153 first = bind_member_153(game, binding + 0x14u, word(game, source));
        const u32 answer = call_pointer(game, first.target, {first.self, first.flags, first.pointer, first.target}).v0;
        second = bind_member_153(game, binding + 0x1Cu, answer);
    }
    low_word_before(game, second.slot);
    return call_address(game, second.target, {second.self, x, y, z}).v0;
}

// Two chained bound member calls (see call_bound_pair_153). Arguments: binding, object.
GT_FUNCTION(0x08C07A2Cu, func_08C07A2C, Word, (Game &game, u32 binding, u32 object)) {
    return call_bound_pair_153(game, binding, object);
}

// Makes a held object with vtable 0x08CCF910. Arguments: owner, text, pair, pair, pair.
GT_FUNCTION(0x08C09C5Cu, func_08C09C5C, Void, (Game &game, u32 owner, u32 text, u32 pair, u32 third, u32 fourth)) {
    make_held_object_153(game, owner, text, pair, third, fourth, 0x08CCF910u);
}

// Two chained bound member calls (see call_bound_pair_153). Arguments: binding, object.
GT_FUNCTION(0x08C0A51Cu, func_08C0A51C, Word, (Game &game, u32 binding, u32 object)) {
    return call_bound_pair_153(game, binding, object);
}

// Makes a held object with vtable 0x08CCFC00. Arguments: owner, text, pair, pair, pair.
GT_FUNCTION(0x08C0B6BCu, func_08C0B6BC, Void, (Game &game, u32 owner, u32 text, u32 pair, u32 third, u32 fourth)) {
    make_held_object_153(game, owner, text, pair, third, fourth, 0x08CCFC00u);
}

// Converts `value` with 0x08AA2A30, runs the two bound members of `binding` on *source, turns the answer into a holder
// through a temporary and stores it in `result`. Arguments: binding, result, source, -, value.
GT_FUNCTION(0x08C0C414u, func_08C0C414, Void, (Game &game, u32 binding, u32 result, u32 source, u32, u32 value)) {
    Frame frame(game, 0x40u);
    const u32 converted = func_08AA2A30(game, value);
    const BoundMember_153 first = bind_member_153(game, binding + 0x14u, word(game, source));
    const u32 answer = call_pointer(game, first.target, {first.self, first.flags, first.pointer, first.target}).v0;
    const BoundMember_153 second = bind_member_153(game, binding + 0x1Cu, answer);
    const u32 product = call_pointer(game, second.target, {second.self, converted}).v0;
    const u32 temporary = frame.at(4u);
    const u32 holder = frame.at(0u);
    func_089FA280(game, temporary, product);
    func_08C0C384(game, holder, temporary);
    if (result != holder) gt_core_holder_reset(game, result, word(game, holder));
    gt_core_holder_destroy(game, holder);
    func_089F9B74(game, temporary);
}

// Makes a 0x24-byte object with vtable 0x08CCFD40 from a name and two word pairs, wraps it in a holder, hands the
// holder to 0x08A7C5C8 for the owner and destroys the local holder. Arguments: owner, text, pair, pair.
GT_FUNCTION(0x08C0C8F4u, func_08C0C8F4, Word, (Game &game, u32 owner, u32 text, u32 pair, u32 third)) {
    Frame frame(game, 0x40u);
    const u32 name = frame.at(8u);
    const u32 holder = frame.at(4u);
    const u32 first = word(game, pair);
    const u32 second = word(game, pair + 4u);
    const u32 third_first = word(game, third);
    const u32 third_second = word(game, third + 4u);
    func_08A69B3C(game, name, text);
    const u32 object = func_08A5BC20(game, 0x24u, 4u);
    func_08A80214(game, object, name);
    put(game, object, 0x08CCFD40u);
    put(game, object + 0x18u, second);
    put(game, object + 0x14u, first);
    put(game, object + 0x20u, third_second);
    put(game, object + 0x1Cu, third_first);
    func_08A69D68(game, name);
    put(game, frame.at(0u), object);
    func_08A5D414(game, holder, frame.at(0u));
    func_08A7C5C8(game, owner, holder);
    return gt_core_holder_destroy(game, holder);
}

// Inserts a 0x40-byte record before `position` in a vector {begin, end, capacity}: appends in place when position is the
// end and there is room, else 0x08C0D100 does it. Arguments: vector, position, record. Returns the record's new address.
GT_FUNCTION(0x08C0D458u, func_08C0D458, Word, (Game &game, u32 vector, u32 position, u32 record)) {
    Frame frame(game, 0x20u);
    u32 begin = word(game, vector);
    u32 end = word(game, vector + 4u);
    const u32 capacity = word(game, vector + 8u);
    const s32 index = signed_of(position - begin) >> 6;
    if (end == capacity || end != position) {
        func_08C0D100(game, vector, position, record);
        begin = word(game, vector);
    } else {
        if (end != 0u) {
            // All fields are read before the first store: the two records may overlap.
            const u32 field_4 = word(game, record + 4u);
            const u32 field_8 = word(game, record + 8u);
            const float field_c = float_at(game, record + 0xCu);
            const float field_10 = float_at(game, record + 0x10u);
            const float field_14 = float_at(game, record + 0x14u);
            const float field_18 = float_at(game, record + 0x18u);
            const float field_1c = float_at(game, record + 0x1Cu);
            put(game, end + 4u, field_4);
            put(game, end + 8u, field_8);
            put_float(game, end + 0xCu, field_c);
            put_float(game, end + 0x10u, field_10);
            put_float(game, end + 0x14u, field_14);
            put_float(game, end + 0x18u, field_18);
            put_float(game, end + 0x1Cu, field_1c);
            put(game, end, 0x08CCFC90u);
            func_089FA280(game, end + 0x20u, record + 0x20u);
            func_089FA280(game, end + 0x30u, record + 0x30u);
            end = word(game, vector + 4u);
            begin = word(game, vector);
        }
        put(game, vector + 4u, end + 0x40u);
    }
    return begin + static_cast<u32>(index) * 0x40u;
}

// Copies the 0x20-byte records in [first, last) to `destination` (0x0896418C, then the word at +0x10); a null
// destination slot is skipped. Returns the advanced destination.
GT_FUNCTION(0x08C0D880u, func_08C0D880, Word, (Game &game, u32 source, u32 last, u32 destination)) {
    Frame frame(game, 0x20u);
    for (; source != last; source += 0x20u, destination += 0x20u) {
        if (destination != 0u) {
            func_0896418C(game, destination, source);
            put(game, destination + 0x10u, word(game, source + 0x10u));
        }
    }
    return destination;
}

} // namespace gt::game
