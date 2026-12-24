// Structured rewrites of functions from 0883046C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0883046C {

using namespace gt::game::structured;

namespace {

// The script's running context, read through 0x088297A8 into the stack slot `holder` (which is destroyed again).
static u32 script_context_010(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 source) {
    call(rt, ctx, 0x088297A8u, {holder, source});
    const u32 held = word(rt, holder);
    if (held == 0u) call(rt, ctx, guest::null_object_check, {0x08C9A2F8u});
    const u32 context = call(rt, ctx, 0x088294D0u, {held});
    call(rt, ctx, guest::holder_destroy, {holder});
    return context;
}

// The object a smart pointer holds, reported through the release-build check when it is null.
static u32 checked_object_010(Runtime &rt, AllegrexContext &ctx, u32 pointer) {
    const u32 object = word(rt, pointer);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9A2B4u});
    return object;
}

// Assigns the holder in the stack slot `holder` to `destination` (unless they are the same) and destroys the slot.
static void move_holder_010(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 holder) {
    if (destination != holder) call(rt, ctx, guest::holder_reset, {destination, word(rt, holder)});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Drops one use of a reference-counted string given its characters; the shared empty string is left alone.
static void release_string_010(Runtime &rt, AllegrexContext &ctx, u32 characters, u32 scratch) {
    const u32 header = characters - 0xCu;
    give(ctx, 0x08D74FD0u);
    if (header == 0x08D74FD0u) return;
    const u32 uses = call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu});
    if (signed_of(uses) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

// A boolean from two virtual getters of the object (slots 0xDC and 0xD8), combined with the context by `combine`.
static void combine_getters_010(Runtime &rt, AllegrexContext &ctx, u32 combine) {
    const u32 destination = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 pointer = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (count <= 0) return;
    const u32 context = script_context_010(rt, ctx, frame.at(4u), source);
    const u32 first_object = checked_object_010(rt, ctx, pointer);
    const u32 first = call_virtual(rt, ctx, first_object, 0xDCu, {first_object, 0u});
    const u32 second_object = checked_object_010(rt, ctx, pointer);
    const u32 second = call_virtual(rt, ctx, second_object, 0xD8u, {second_object});
    const u32 result = call(rt, ctx, combine, {context, first, second});
    call(rt, ctx, guest::new_bool_object, {frame.at(0u), result});
    move_holder_010(rt, ctx, destination, frame.at(0u));
}

} // namespace

// When count (a2) > 0, calls 0x088DA9E0 with the context's converted value and the virtual +0x3C of the object at a3;
// a result that is not negative is stored in the destination (a0) as an integer object.
void func_0883046C(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 pointer = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (count <= 0) return;
    const u32 context = script_context_010(rt, ctx, frame.at(4u), source);
    const u32 converted = call(rt, ctx, 0x0885EDECu, {context});
    const u32 object = checked_object_010(rt, ctx, pointer);
    const u32 value = call_virtual(rt, ctx, object, 0x3Cu, {object});
    const u32 result = call(rt, ctx, 0x088DA9E0u, {converted, value});
    if (signed_of(result) < 0) return;
    call(rt, ctx, guest::new_integer_object, {frame.at(0u), result});
    move_holder_010(rt, ctx, destination, frame.at(0u));
}

// When count (a2) > 0, takes a 64-bit value from the object at a3 (parsed by 0x08931014 when it is a string, else its
// virtual +0x50), passes it to 0x0885FD54 and stores the boolean answer in the destination (a0).
void func_08830D6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 pointer = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (count <= 0) return;
    const u32 context = script_context_010(rt, ctx, frame.at(8u), source);
    const u32 probe = checked_object_010(rt, ctx, pointer);
    const u32 string_class = call(rt, ctx, 0x08A6BF34u);
    const bool is_string = call(rt, ctx, guest::isInstanceOf, {probe, string_class}) != 0u;
    const u32 object = checked_object_010(rt, ctx, pointer);
    u32 low = 0u, high = 0u;
    if (is_string) {
        call_virtual(rt, ctx, object, 0xCu, {frame.at(0xCu), object});
        const u64 parsed = call_wide(rt, ctx, 0x08931014u, {word(rt, frame.at(0xCu))});
        const u32 characters = word(rt, frame.at(0xCu));
        low = static_cast<u32>(parsed);
        high = static_cast<u32>(parsed >> 32);
        release_string_010(rt, ctx, characters, frame.at(0u));
    } else {
        low = call_virtual(rt, ctx, object, 0x50u, {object});
        high = given_high(ctx);
    }
    const u32 result = call(rt, ctx, 0x0885FD54u, {context, 0u, low, high});
    call(rt, ctx, guest::new_bool_object, {frame.at(4u), result});
    move_holder_010(rt, ctx, destination, frame.at(4u));
}

// When count (a2) > 0, gets a string from the object at a3 (virtual +0xC), passes it with the context to 0x088DAF90 and
// stores the integer answer in the destination (a0).
void func_088312C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 pointer = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (count <= 0) return;
    const u32 object = checked_object_010(rt, ctx, pointer);
    call_virtual(rt, ctx, object, 0xCu, {frame.at(0xCu), object});
    const u32 context = script_context_010(rt, ctx, frame.at(8u), source);
    const u32 target = call(rt, ctx, 0x0885EDF8u, {context});
    const u32 result = call(rt, ctx, 0x088DAF90u, {target, word(rt, frame.at(0xCu))});
    call(rt, ctx, guest::new_integer_object, {frame.at(4u), result});
    move_holder_010(rt, ctx, destination, frame.at(4u));
    release_string_010(rt, ctx, word(rt, frame.at(0xCu)), frame.at(0u));
}

// Calls 0x088DF324 with the context's converted value and the virtual +0x3C of the object at a3 (-1 when count (a2) is
// not positive) and stores the integer answer in the destination (a0).
void func_088314BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 pointer = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 context = script_context_010(rt, ctx, frame.at(4u), source);
    const u32 converted = call(rt, ctx, 0x0885EDECu, {context});
    u32 value = 0xFFFFFFFFu;
    if (count > 0) {
        const u32 object = checked_object_010(rt, ctx, pointer);
        value = call_virtual(rt, ctx, object, 0x3Cu, {object});
    }
    const u32 result = call(rt, ctx, 0x088DF324u, {converted, value, 0u});
    call(rt, ctx, guest::new_integer_object, {frame.at(0u), result});
    move_holder_010(rt, ctx, destination, frame.at(0u));
}

// Builds an array of integer objects from the signed halfwords at table+0x560 (their number at table+6), the table
// coming from the context, and assigns the array to the destination (a0).
void func_088330DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 context = script_context_010(rt, ctx, frame.at(4u), source);
    const u32 member = call(rt, ctx, 0x0885EE58u, {context});
    const u32 table = call(rt, ctx, 0x08893768u, {member});
    const s32 count = s16_at(rt, table + 6u);
    call(rt, ctx, 0x08A98C1Cu, {frame.at(8u), static_cast<u32>(count)});
    for (s32 index = 0; index < count; ++index) {
        const u32 array = word(rt, frame.at(8u));
        const u32 value = static_cast<u32>(s16_at(rt, table + static_cast<u32>(index) * 2u + 0x560u));
        const u32 element = word(rt, array + 0x14u) + static_cast<u32>(index) * 4u;
        call(rt, ctx, guest::new_integer_object, {frame.at(0u), value});
        move_holder_010(rt, ctx, element, frame.at(0u));
    }
    move_holder_010(rt, ctx, destination, frame.at(8u));
}

// Makes a temporary at sp+4, fills it from the chain 0x08B0979C / 0x08B0980C / 0x08B08AC0, converts it to an object with
// 0x08848DB8 and assigns that to the destination (a0).
void func_08833454(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x088D65DCu, {frame.at(4u)});
    const u32 root = call(rt, ctx, 0x08B0979Cu);
    const u32 node = call(rt, ctx, 0x08B0980Cu, {root});
    const u32 data = call(rt, ctx, 0x08B08AC0u, {node});
    call(rt, ctx, 0x088D5108u, {frame.at(4u), data});
    call(rt, ctx, 0x08848DB8u, {frame.at(0u), frame.at(4u)});
    move_holder_010(rt, ctx, destination, frame.at(0u));
    call(rt, ctx, 0x088D5CF0u, {frame.at(4u)});
}

// When count (a2) > 0, passes the context and the virtual +0xDC and +0xD8 of the object at a3 to 0x08864AC8 and stores
// the boolean answer in the destination (a0).
void func_08833850(Runtime &rt, AllegrexContext &ctx) {
    combine_getters_010(rt, ctx, 0x08864AC8u);
}

// When count (a2) > 0, passes the context and the virtual +0xDC and +0xD8 of the object at a3 to 0x0885EEC0 and stores
// the boolean answer in the destination (a0).
void func_088339F8(Runtime &rt, AllegrexContext &ctx) {
    combine_getters_010(rt, ctx, 0x0885EEC0u);
}

// Stores in the destination (a0) an integer object with what 0x088D698C reads from the context.
void func_08833FCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 context = script_context_010(rt, ctx, frame.at(4u), source);
    const u32 object = call(rt, ctx, 0x0885EDF8u, {context});
    const u32 value = call(rt, ctx, 0x088D698Cu, {object});
    call(rt, ctx, guest::new_integer_object, {frame.at(0u), value});
    move_holder_010(rt, ctx, destination, frame.at(0u));
}

// With count (a2) > 0 it is a setter: the virtual +0x3C of the object at a3 picks 0x0885EF18 (non-zero) or 0x0885EF0C.
// Otherwise a getter: stores in the destination (a0) an integer object with what 0x0885EEEC reads.
void func_088341EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 pointer = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 context = script_context_010(rt, ctx, frame.at(4u), source);
    if (count <= 0) {
        const u32 value = call(rt, ctx, 0x0885EEECu, {context});
        call(rt, ctx, guest::new_integer_object, {frame.at(0u), value});
        move_holder_010(rt, ctx, destination, frame.at(0u));
        return;
    }
    const u32 object = checked_object_010(rt, ctx, pointer);
    if (call_virtual(rt, ctx, object, 0x3Cu, {object}) != 0u) {
        call(rt, ctx, 0x0885EF18u, {context});
    } else {
        call(rt, ctx, 0x0885EF0Cu, {context});
    }
}

// When count (a2) > 0, hands the string made from the first argument of the list (a3) to 0x088350E4 of the current
// record; when there is a second one of the class 0x088292D0 gives, it is assigned to the record's +0x7C.
void func_088355B4(Runtime &rt, AllegrexContext &ctx) {
    const s32 count = signed_of(argument(ctx, 2));
    const u32 list = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (count <= 0) return;
    call(rt, ctx, 0x088354ACu, {frame.at(0u)});
    call(rt, ctx, 0x08969244u, {frame.at(4u), list});
    const u32 record = word(rt, frame.at(0u));
    u32 name = word(rt, frame.at(4u));
    if (record == 0u) {
        call(rt, ctx, guest::null_object_check, {0x08C9B5DCu});
        name = word(rt, frame.at(4u));
    }
    call(rt, ctx, 0x088350E4u, {record, name});
    give(ctx, count < 2 ? 1u : 0u);
    if (count >= 2) {
        const u32 second = word(rt, list + 4u);
        if (second == 0u) call(rt, ctx, guest::null_object_check, {0x08C9B568u});
        const u32 wanted_class = call(rt, ctx, 0x088292D0u);
        if (call(rt, ctx, guest::isInstanceOf, {second, wanted_class}) != 0u) {
            call(rt, ctx, 0x088297A8u, {frame.at(8u), list + 4u});
            const u32 current = word(rt, frame.at(0u));
            if (current == 0u) call(rt, ctx, guest::null_object_check, {0x08C9B5DCu});
            move_holder_010(rt, ctx, current + 0x7Cu, frame.at(8u));
        }
    }
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Sets up the object (a0): passes a temporary string to its virtual +0x108, replaces the weak reference at +0x38 and
// registers its handlers and two attribute pairs of member-function descriptors.
void func_088357A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const u32 method = word(rt, word(rt, object) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {frame.at(4u), 0x08C9B5DCu, frame.at(1u)});
    call(rt, ctx, method, {object, frame.at(4u)});
    release_string_010(rt, ctx, word(rt, frame.at(4u)), frame.at(0u));

    const u32 found = call(rt, ctx, 0x08A0F03Cu);
    if (found != 0u) call(rt, ctx, guest::object_retain_weak, {found});
    const u32 previous = word(rt, object + 0x38u);
    give(ctx, previous);
    if (previous != 0u) call(rt, ctx, guest::object_release_weak, {previous});
    put(rt, object + 0x38u, found);

    call(rt, ctx, 0x08B8850Cu, {object, 0x08CF6F14u, 0x08835760u});
    call(rt, ctx, 0x08B8A004u, {object, 0x08CF6F24u, 0x088355B4u});

    const u32 first_low = word(rt, 0x08C880D4u), first_high = word(rt, 0x08C880D8u);
    const u32 second_low = word(rt, 0x08C880CCu), second_high = word(rt, 0x08C880D0u);
    put(rt, frame.at(0x20u), first_low);
    put(rt, frame.at(0x24u), first_high);
    put(rt, frame.at(0x18u), second_low);
    put(rt, frame.at(0x1Cu), second_high);
    give(ctx, first_low);
    call(rt, ctx, 0x08B8C958u, {object, 0x08C9B5ECu, frame.at(0x20u), frame.at(0x18u)});

    const u32 third_low = word(rt, 0x08C880C4u), third_high = word(rt, 0x08C880C8u);
    const u32 fourth_low = word(rt, 0x08C880BCu), fourth_high = word(rt, 0x08C880C0u);
    put(rt, frame.at(0x10u), third_low);
    put(rt, frame.at(0x14u), third_high);
    put(rt, frame.at(8u), fourth_low);
    put(rt, frame.at(0xCu), fourth_high);
    give(ctx, third_low);
    call(rt, ctx, 0x08B8C7DCu, {object, 0x08C9B5F4u, frame.at(0x10u), frame.at(8u)});
}

} // namespace st_0883046C
} // namespace gt::game

GT_DECOMP(0x0883046Cu, gt::game::st_0883046C::func_0883046C, gt::ReturnKind::Word);
GT_DECOMP(0x08830D6Cu, gt::game::st_0883046C::func_08830D6C, gt::ReturnKind::Word);
GT_DECOMP(0x088312C0u, gt::game::st_0883046C::func_088312C0, gt::ReturnKind::Word);
GT_DECOMP(0x088314BCu, gt::game::st_0883046C::func_088314BC, gt::ReturnKind::Word);
GT_DECOMP(0x088330DCu, gt::game::st_0883046C::func_088330DC, gt::ReturnKind::Word);
GT_DECOMP(0x08833454u, gt::game::st_0883046C::func_08833454, gt::ReturnKind::Word);
GT_DECOMP(0x08833850u, gt::game::st_0883046C::func_08833850, gt::ReturnKind::Word);
GT_DECOMP(0x088339F8u, gt::game::st_0883046C::func_088339F8, gt::ReturnKind::Word);
GT_DECOMP(0x08833FCCu, gt::game::st_0883046C::func_08833FCC, gt::ReturnKind::Word);
GT_DECOMP(0x088341ECu, gt::game::st_0883046C::func_088341EC, gt::ReturnKind::Word);
GT_DECOMP(0x088355B4u, gt::game::st_0883046C::func_088355B4, gt::ReturnKind::Word);
GT_DECOMP(0x088357A0u, gt::game::st_0883046C::func_088357A0, gt::ReturnKind::Word);
