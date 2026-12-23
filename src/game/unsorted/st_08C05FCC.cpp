// Structured rewrites of functions from 08C05FCC on, in address order (each was a register-style body before; same address, same behaviour).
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

// Calls the member bound at binding+0x14 on the object, then the member bound at binding+0x1C on what it answered,
// with that answer as the argument too.
static void call_bound_pair_153(Runtime &rt, AllegrexContext &ctx) {
    const u32 binding = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const BoundMember_153 first = bind_member_153(rt, binding + 0x14u, object);
    const u32 answer = call_pointer(rt, ctx, first.target, {first.self, object, first.pointer, first.target});
    const BoundMember_153 second = bind_member_153(rt, binding + 0x1Cu, answer);
    call_pointer(rt, ctx, second.target, {second.self, answer});
}

// Builds a 0x2C-byte object with the given vtable from a name and three word pairs, wraps it in a holder, hands the
// holder to 0x08A7C5C8 for the owner and destroys the local holder. Arguments: owner, text, pair, pair, pair.
static void make_held_object_153(Runtime &rt, AllegrexContext &ctx, u32 vtable) {
    const u32 owner = argument(ctx, 0);
    const u32 text = argument(ctx, 1);
    const u32 pair = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    const u32 fourth = argument(ctx, 4);
    GuestFrame frame(ctx, 0x50u);
    const u32 name = frame.at(8u);
    const u32 holder = frame.at(4u);
    put(rt, frame.at(0x10u), owner);  // read back after the calls
    const u32 first = word(rt, pair);
    const u32 second = word(rt, pair + 4u);
    const u32 third_first = word(rt, third);
    const u32 fourth_first = word(rt, fourth);
    const u32 third_second = word(rt, third + 4u);
    const u32 fourth_second = word(rt, fourth + 4u);
    call(rt, ctx, 0x08A69B3Cu, {name, text});
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x2Cu, 4u});
    call(rt, ctx, 0x08A98220u, {object, name});
    put(rt, object, vtable);
    put(rt, object + 0x18u, second);
    put(rt, object + 0x14u, first);
    put(rt, object + 0x20u, third_second);
    put(rt, object + 0x1Cu, third_first);
    put(rt, object + 0x28u, fourth_second);
    put(rt, object + 0x24u, fourth_first);
    give(ctx, second);
    call(rt, ctx, 0x08A69D68u, {name, first, 0x08B80000u});
    put(rt, frame.at(0u), object);
    call(rt, ctx, 0x08A5D414u, {holder, frame.at(0u)});
    call(rt, ctx, 0x08A7C5C8u, {word(rt, frame.at(0x10u)), holder});
    call(rt, ctx, guest::holder_destroy, {holder});
}

} // namespace

// Calls the member bound at binding+0x14 on `object`, then the one at binding+0x1C on its answer to fill `result`.
// Arguments: result, binding, object. Returns result.
void func_08C05FCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 binding = argument(ctx, 1);
    const u32 object = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const BoundMember_153 first = bind_member_153(rt, binding + 0x14u, object);
    const u32 answer = call_pointer(rt, ctx, first.target, {first.self, first.pointer, object});
    const BoundMember_153 second = bind_member_153(rt, binding + 0x1Cu, answer);
    call_pointer(rt, ctx, second.target, {result, second.self});
    give(ctx, result);
}

// Erases [first, last) from a vector of 0x10-byte entries (end pointer at +4): moves the tail down, destroys the
// leftovers and lowers the end. Arguments: vector, first, last. Returns first.
void func_08C06570(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 last = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    const s32 count = signed_of(word(rt, vector + 4u) - last) >> 4;
    u32 target = first;
    u32 source = last;
    for (s32 index = 0; index < count; ++index) {
        call(rt, ctx, 0x089641C4u, {target, source});
        source += 0x10u;
        target += 0x10u;
    }
    call(rt, ctx, 0x08C06560u, {target, word(rt, vector + 4u), frame.at(0u)});
    put(rt, vector + 4u, word(rt, vector + 4u) - ((last - first) & ~0xFu));
    give(ctx, first);
}

// Converts the three words at `values` with 0x08AA2AFC, calls the member bound at binding+0x14 on *source, then
// tail-calls the one at binding+0x1C on its answer with the three results. Arguments: binding, -, source, -, values.
void func_08C07510(Runtime &rt, AllegrexContext &ctx) {
    const u32 binding = argument(ctx, 0);
    const u32 source = argument(ctx, 2);
    const u32 values = argument(ctx, 4);
    u32 x, y, z;
    BoundMember_153 second;
    {
        GuestFrame frame(ctx, 0x20u);
        x = call(rt, ctx, 0x08AA2AFCu, {values});
        y = call(rt, ctx, 0x08AA2AFCu, {values + 4u});
        z = call(rt, ctx, 0x08AA2AFCu, {values + 8u});
        const BoundMember_153 first = bind_member_153(rt, binding + 0x14u, word(rt, source));
        const u32 answer = call_pointer(rt, ctx, first.target, {first.self, first.flags, first.pointer, first.target});
        second = bind_member_153(rt, binding + 0x1Cu, answer);
    }
    give(ctx, second.slot);
    tail_call(ctx, second.target, {second.self, x, y, z});
}

// Two chained bound member calls (see call_bound_pair_153). Arguments: binding, object.
void func_08C07A2C(Runtime &rt, AllegrexContext &ctx) {
    call_bound_pair_153(rt, ctx);
}

// Makes a held object with vtable 0x08CCF910. Arguments: owner, text, pair, pair, pair.
void func_08C09C5C(Runtime &rt, AllegrexContext &ctx) {
    make_held_object_153(rt, ctx, 0x08CCF910u);
}

// Two chained bound member calls (see call_bound_pair_153). Arguments: binding, object.
void func_08C0A51C(Runtime &rt, AllegrexContext &ctx) {
    call_bound_pair_153(rt, ctx);
}

// Makes a held object with vtable 0x08CCFC00. Arguments: owner, text, pair, pair, pair.
void func_08C0B6BC(Runtime &rt, AllegrexContext &ctx) {
    make_held_object_153(rt, ctx, 0x08CCFC00u);
}

// Two chained bound member calls (see call_bound_pair_153). Arguments: binding, object.
void func_08C0BCDC(Runtime &rt, AllegrexContext &ctx) {
    call_bound_pair_153(rt, ctx);
}

// Converts `value` with 0x08AA2A30, runs the two bound members of `binding` on *source, turns the answer into a holder
// through a temporary and stores it in `result`. Arguments: binding, result, source, -, value.
void func_08C0C414(Runtime &rt, AllegrexContext &ctx) {
    const u32 binding = argument(ctx, 0);
    const u32 result = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    const u32 value = argument(ctx, 4);
    GuestFrame frame(ctx, 0x40u);
    const u32 converted = call(rt, ctx, 0x08AA2A30u, {value});
    const BoundMember_153 first = bind_member_153(rt, binding + 0x14u, word(rt, source));
    const u32 answer = call_pointer(rt, ctx, first.target, {first.self, first.flags, first.pointer, first.target});
    const BoundMember_153 second = bind_member_153(rt, binding + 0x1Cu, answer);
    const u32 product = call_pointer(rt, ctx, second.target, {second.self, converted});
    const u32 temporary = frame.at(4u);
    const u32 holder = frame.at(0u);
    call(rt, ctx, 0x089FA280u, {temporary, product});
    call(rt, ctx, 0x08C0C384u, {holder, temporary});
    if (result != holder) call(rt, ctx, guest::holder_reset, {result, word(rt, holder)});
    call(rt, ctx, guest::holder_destroy, {holder});
    call(rt, ctx, 0x089F9B74u, {temporary});
}

// Makes a 0x24-byte object with vtable 0x08CCFD40 from a name and two word pairs, wraps it in a holder, hands the
// holder to 0x08A7C5C8 for the owner and destroys the local holder. Arguments: owner, text, pair, pair.
void func_08C0C8F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 text = argument(ctx, 1);
    const u32 pair = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    const u32 name = frame.at(8u);
    const u32 holder = frame.at(4u);
    const u32 first = word(rt, pair);
    const u32 second = word(rt, pair + 4u);
    const u32 third_first = word(rt, third);
    const u32 third_second = word(rt, third + 4u);
    call(rt, ctx, 0x08A69B3Cu, {name, text, pair, third});
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x24u, 4u});
    call(rt, ctx, 0x08A80214u, {object, name});
    put(rt, object, 0x08CCFD40u);
    put(rt, object + 0x18u, second);
    put(rt, object + 0x14u, first);
    put(rt, object + 0x20u, third_second);
    put(rt, object + 0x1Cu, third_first);
    give(ctx, second);
    call(rt, ctx, 0x08A69D68u, {name, first, 0x08B80000u});
    put(rt, frame.at(0u), object);
    call(rt, ctx, 0x08A5D414u, {holder, frame.at(0u)});
    call(rt, ctx, 0x08A7C5C8u, {owner, holder});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Inserts a 0x40-byte record before `position` in a vector {begin, end, capacity}: appends in place when position is the
// end and there is room, else 0x08C0D100 does it. Arguments: vector, position, record. Returns the record's new address.
void func_08C0D458(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 record = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    u32 begin = word(rt, vector);
    u32 end = word(rt, vector + 4u);
    const u32 capacity = word(rt, vector + 8u);
    const s32 index = signed_of(position - begin) >> 6;
    if (end == capacity || end != position) {
        call(rt, ctx, 0x08C0D100u, {vector, position, record});
        begin = word(rt, vector);
    } else {
        if (end != 0u) {
            // All fields are read before the first store: the two records may overlap.
            const u32 field_4 = word(rt, record + 4u);
            const u32 field_8 = word(rt, record + 8u);
            const float field_c = float_at(rt, record + 0xCu);
            const float field_10 = float_at(rt, record + 0x10u);
            const float field_14 = float_at(rt, record + 0x14u);
            const float field_18 = float_at(rt, record + 0x18u);
            const float field_1c = float_at(rt, record + 0x1Cu);
            put(rt, end + 4u, field_4);
            put(rt, end + 8u, field_8);
            put_float(rt, end + 0xCu, field_c);
            put_float(rt, end + 0x10u, field_10);
            put_float(rt, end + 0x14u, field_14);
            put_float(rt, end + 0x18u, field_18);
            put_float(rt, end + 0x1Cu, field_1c);
            put(rt, end, 0x08CCFC90u);
            call(rt, ctx, 0x089FA280u, {end + 0x20u, record + 0x20u});
            call(rt, ctx, 0x089FA280u, {end + 0x30u, record + 0x30u});
            end = word(rt, vector + 4u);
            begin = word(rt, vector);
        }
        put(rt, vector + 4u, end + 0x40u);
    }
    give(ctx, begin + static_cast<u32>(index) * 0x40u);
}

// Copies the 0x20-byte records in [first, last) to `destination` (0x0896418C, then the word at +0x10); a null
// destination slot is skipped. Returns the advanced destination.
void func_08C0D880(Runtime &rt, AllegrexContext &ctx) {
    u32 source = argument(ctx, 0);
    const u32 last = argument(ctx, 1);
    u32 destination = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    for (; source != last; source += 0x20u, destination += 0x20u) {
        if (destination != 0u) {
            call(rt, ctx, 0x0896418Cu, {destination, source});
            put(rt, destination + 0x10u, word(rt, source + 0x10u));
        }
    }
    give(ctx, destination);
}

} // namespace st_08C05FCC
} // namespace gt::game

GT_DECOMP(0x08C05FCCu, gt::game::st_08C05FCC::func_08C05FCC, gt::ReturnKind::Word);
GT_DECOMP(0x08C06570u, gt::game::st_08C05FCC::func_08C06570, gt::ReturnKind::Word);
GT_DECOMP(0x08C07510u, gt::game::st_08C05FCC::func_08C07510, gt::ReturnKind::Word);
GT_DECOMP(0x08C07A2Cu, gt::game::st_08C05FCC::func_08C07A2C, gt::ReturnKind::Word);
GT_DECOMP(0x08C09C5Cu, gt::game::st_08C05FCC::func_08C09C5C, gt::ReturnKind::Word);
GT_DECOMP(0x08C0A51Cu, gt::game::st_08C05FCC::func_08C0A51C, gt::ReturnKind::Word);
GT_DECOMP(0x08C0B6BCu, gt::game::st_08C05FCC::func_08C0B6BC, gt::ReturnKind::Word);
GT_DECOMP(0x08C0BCDCu, gt::game::st_08C05FCC::func_08C0BCDC, gt::ReturnKind::Word);
GT_DECOMP(0x08C0C414u, gt::game::st_08C05FCC::func_08C0C414, gt::ReturnKind::Word);
GT_DECOMP(0x08C0C8F4u, gt::game::st_08C05FCC::func_08C0C8F4, gt::ReturnKind::Word);
GT_DECOMP(0x08C0D458u, gt::game::st_08C05FCC::func_08C0D458, gt::ReturnKind::Word);
GT_DECOMP(0x08C0D880u, gt::game::st_08C05FCC::func_08C0D880, gt::ReturnKind::Word);
