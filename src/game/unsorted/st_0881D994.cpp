// Structured rewrites of functions from 0881D994 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0881D994 {

using namespace gt::game::structured;

namespace {

static u32 engine_of_005(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 reference) {
    call(rt, ctx, 0x0881BD98u, {holder, reference});
    const u32 collection = word(rt, holder);
    if (collection == 0u) call(rt, ctx, guest::null_object_check, {0x08C98F48u});
    const u32 engine = call(rt, ctx, 0x0881B068u, {collection});
    call(rt, ctx, guest::holder_destroy, {holder});
    return engine;
}

static void move_holder_005(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 holder) {
    if (destination != holder) call(rt, ctx, guest::holder_reset, {destination, word(rt, holder)});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Appends the holder at `item` to the vector (end at +4, capacity end at +8); leaves the capacity end in v0 when nothing is called.
static void push_holder_005(Runtime &rt, AllegrexContext &ctx, u32 vector, u32 item) {
    u32 end = word(rt, vector + 4u);
    const u32 capacity_end = word(rt, vector + 8u);
    give(ctx, capacity_end);
    if (end == capacity_end) {
        call(rt, ctx, 0x08B8A03Cu, {vector, end, item});
        return;
    }
    if (end != 0u) {
        call(rt, ctx, 0x08A76ABCu, {end, item});
        end = word(rt, vector + 4u);
    }
    put(rt, vector + 4u, end + 4u);
}

} // namespace

// Fills the list object (a0) with one item for each of the 100 slots of `base` (a1) from 0x0881ACA0 that holds a car id.
// Returns the object.
void func_0881D994(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 base = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 item = frame.at(0u);
    call(rt, ctx, 0x08A98A70u, {object});
    for (u32 slot = 0u; slot < 100u; ++slot) {
        const u32 entry = call(rt, ctx, 0x0881ACA0u, {base, slot});
        const u32 id = u16_at(rt, entry);
        if (id == 0u) continue;
        const u64 code = call_wide(rt, ctx, guest::car_code_32_to_64, {id});
        const u32 code_low = static_cast<u32>(code);
        const u32 code_high = static_cast<u32>(code >> 32);
        const u32 record = call(rt, ctx, 0x0881A8C0u, {base, 0u, code_low, code_high, u8_at(rt, entry + 2u)});
        const u32 target = word(rt, object);
        if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08C99264u});
        call(rt, ctx, 0x0884CD28u, {item, 0u, code_low, code_high, u8_at(rt, entry + 2u), record});
        push_holder_005(rt, ctx, target + 0x14u, item);
        call(rt, ctx, guest::holder_destroy, {item});
    }
    give(ctx, object);
}

// Fills the list object (a0) with one item for each of the 100 slots of `base` (a1) from 0x0881ACB0 that holds a car id.
// Returns the object.
void func_0881DB64(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 base = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 item = frame.at(0u);
    call(rt, ctx, 0x08A98A70u, {object});
    for (u32 slot = 0u; slot < 100u; ++slot) {
        const u32 entry = call(rt, ctx, 0x0881ACB0u, {base, slot});
        const u32 id = u16_at(rt, entry);
        if (id == 0u) continue;
        const u64 code = call_wide(rt, ctx, guest::car_code_32_to_64, {id});
        const u32 code_low = static_cast<u32>(code);
        const u32 code_high = static_cast<u32>(code >> 32);
        const u32 record = call(rt, ctx, 0x0881A8C0u, {base, 0u, code_low, code_high, u8_at(rt, entry + 2u)});
        const u32 target = word(rt, object);
        if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08C99264u});
        call(rt, ctx, 0x0884CD28u, {item, 0u, code_low, code_high, u8_at(rt, entry + 2u), record});
        push_holder_005(rt, ctx, target + 0x14u, item);
        call(rt, ctx, guest::holder_destroy, {item});
    }
    give(ctx, object);
}

// When the count (a2) is positive, gives `out` (a0) a new list with the index of every entry, of the car named by *a3, whose
// byte at +2 has a non-zero low nibble. a1 refers to the car collection.
void func_0881DF14(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 reference = argument(ctx, 1);
    const s32 requested = signed_of(argument(ctx, 2));
    const u32 name_pointer = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (requested <= 0) return;
    const u32 item = frame.at(0u);
    const u32 list_holder = frame.at(8u);
    const u32 engine = engine_of_005(rt, ctx, frame.at(4u), reference);
    const u32 name_object = word(rt, name_pointer);
    if (name_object == 0u) call(rt, ctx, guest::null_object_check, {0x08C98EFCu});
    const u32 code_low = call_virtual(rt, ctx, name_object, 0x50u, {name_object});
    const u32 code_high = given_high(ctx);
    call(rt, ctx, 0x08A98A70u, {list_holder});
    const s32 count = signed_of(call(rt, ctx, 0x08930458u, {code_low, code_high}));
    const u32 entries = call(rt, ctx, 0x0881A840u, {engine, 0u, code_low, code_high});
    for (s32 index = 0; index < count; ++index) {
        if ((u8_at(rt, entries + static_cast<u32>(index) + 2u) & 0xFu) == 0u) {
            give(ctx, word(rt, list_holder));
            continue;
        }
        const u32 list = word(rt, list_holder);
        if (list == 0u) call(rt, ctx, guest::null_object_check, {0x08C99264u});
        call(rt, ctx, guest::new_integer_object, {item, static_cast<u32>(index)});
        push_holder_005(rt, ctx, list + 0x14u, item);
        call(rt, ctx, guest::holder_destroy, {item});
    }
    move_holder_005(rt, ctx, out, list_holder);
}

// Gives `out` (a0) a new list with, for each car name in the argument list (a3), an item for every entry of that car whose
// byte at +2 has a non-zero low nibble, or one empty item when it has none. a1 refers to the car collection.
void func_0881E0AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 reference = argument(ctx, 1);
    const u32 arguments = argument(ctx, 3);
    GuestFrame frame(ctx, 0x60u);
    const u32 empty_item = frame.at(0u);
    const u32 item = frame.at(4u);
    const u32 names_holder = frame.at(0xCu);
    const u32 list_holder = frame.at(0x10u);
    const u32 engine = engine_of_005(rt, ctx, frame.at(8u), reference);
    call(rt, ctx, 0x08A98674u, {names_holder, arguments});
    call(rt, ctx, 0x08A98A70u, {list_holder});
    for (u32 index = 0u;; ++index) {
        const u32 names = word(rt, names_holder);
        if (names == 0u) call(rt, ctx, guest::null_object_check, {0x08C99264u});
        const u32 begin = word(rt, names + 0x14u);
        const s32 size = signed_of(word(rt, names + 0x18u) - begin) >> 2;
        if (!(index < static_cast<u32>(size))) break;
        const u32 name_object = word(rt, begin + index * 4u);
        if (name_object == 0u) call(rt, ctx, guest::null_object_check, {0x08C98EFCu});
        const u32 code_low = call_virtual(rt, ctx, name_object, 0x50u, {name_object});
        const u32 code_high = given_high(ctx);
        const s32 count = signed_of(call(rt, ctx, 0x08930458u, {code_low, code_high}));
        const u32 entries = call(rt, ctx, 0x0881A840u, {engine, 0u, code_low, code_high});
        bool added = false;
        for (s32 position = 0; position < count; ++position) {
            const u32 flags = u8_at(rt, entries + static_cast<u32>(position) + 2u) & 0xFu;
            if (flags == 0u) continue;
            const u32 list = word(rt, list_holder);
            if (list == 0u) call(rt, ctx, guest::null_object_check, {0x08C99264u});
            call(rt, ctx, 0x0884CD28u, {item, 0u, code_low, code_high, static_cast<u32>(position), flags});
            push_holder_005(rt, ctx, list + 0x14u, item);
            call(rt, ctx, guest::holder_destroy, {item});
            added = true;
        }
        if (added) continue;
        const u32 list = word(rt, list_holder);
        if (list == 0u) call(rt, ctx, guest::null_object_check, {0x08C99264u});
        call(rt, ctx, 0x0884CD28u, {empty_item, 0u, code_low, code_high, 0u, 0u});
        push_holder_005(rt, ctx, list + 0x14u, empty_item);
        call(rt, ctx, guest::holder_destroy, {empty_item});
    }
    give(ctx, out);
    if (out != list_holder) call(rt, ctx, guest::holder_reset, {out, word(rt, list_holder)});
    call(rt, ctx, guest::holder_destroy, {list_holder});
    call(rt, ctx, guest::holder_destroy, {names_holder});
}

// When the count (a2) is positive, asks 0x0881B950 about the collections referred to by a1 and a3 and gives `out` (a0) a new
// object whose two members are the two integers it answered.
void func_0881E458(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 first_reference = argument(ctx, 1);
    const s32 requested = signed_of(argument(ctx, 2));
    const u32 second_reference = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    if (requested <= 0) return;
    const u32 member_value = frame.at(0u);
    const u32 first_value = frame.at(4u);
    const u32 first_count = frame.at(0x10u);
    const u32 second_count = frame.at(0x14u);
    const u32 result = frame.at(0x18u);
    const u32 first = engine_of_005(rt, ctx, frame.at(0xCu), first_reference);
    const u32 second = engine_of_005(rt, ctx, frame.at(8u), second_reference);
    call(rt, ctx, 0x0881B950u, {first, second, first_count, second_count});
    call(rt, ctx, 0x08A98C1Cu, {result, 2u});
    const u32 first_member = word(rt, word(rt, result) + 0x14u);
    call(rt, ctx, guest::new_integer_object, {first_value, word(rt, first_count)});
    move_holder_005(rt, ctx, first_member, first_value);
    const u32 members = word(rt, word(rt, result) + 0x14u);
    call(rt, ctx, guest::new_integer_object, {member_value, word(rt, second_count)});
    move_holder_005(rt, ctx, members + 4u, member_value);
    move_holder_005(rt, ctx, out, result);
}

// removeFavorite method: when the argument count (a2) is positive, removes the car named by the arguments (a3) from the
// favorites of the collection (a1) and gives `out` (a0) the answer as a bool; false when the arguments name no car.
void func_0881E5B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 reference = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 arguments = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    if (signed_of(count) <= 0) return;
    const u32 engine = engine_of_005(rt, ctx, frame.at(8u), reference);
    call(rt, ctx, 0x0881BF5Cu, {engine, count, arguments, frame.at(0x10u), frame.at(0xCu)});
    const u32 code_low = word(rt, frame.at(0x10u));
    const u32 code_high = word(rt, frame.at(0x14u));
    if (code_low == 0xFFFFFFFFu && code_high == 0xFFFFFFFFu) {
        const u32 holder = frame.at(4u);
        call(rt, ctx, guest::new_bool_object, {holder, 0u});
        move_holder_005(rt, ctx, out, holder);
        return;
    }
    const u32 index = word(rt, frame.at(0xCu));
    const u32 answer = call(rt, ctx, guest::remove_favorite, {engine, 0u, code_low, code_high, index});
    const u32 holder = frame.at(0u);
    call(rt, ctx, guest::new_bool_object, {holder, answer});
    move_holder_005(rt, ctx, out, holder);
}

// getIndexFavorite method: gives `out` (a0) the favorite index, in the collection (a1), of the car named by the a2 arguments
// at a3, as an integer; a false bool when they name no car.
void func_0881E9C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 reference = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 arguments = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    const u32 engine = engine_of_005(rt, ctx, frame.at(8u), reference);
    call(rt, ctx, 0x0881BF5Cu, {engine, count, arguments, frame.at(0x10u), frame.at(0xCu)});
    const u32 code_low = word(rt, frame.at(0x10u));
    const u32 code_high = word(rt, frame.at(0x14u));
    if (code_low == 0xFFFFFFFFu && code_high == 0xFFFFFFFFu) {
        const u32 holder = frame.at(4u);
        call(rt, ctx, guest::new_bool_object, {holder, 0u});
        move_holder_005(rt, ctx, out, holder);
        return;
    }
    const u32 index = word(rt, frame.at(0xCu));
    const u32 answer = call(rt, ctx, guest::get_index_favorite, {engine, 0u, code_low, code_high, index});
    const u32 holder = frame.at(0u);
    call(rt, ctx, guest::new_integer_object, {holder, answer});
    move_holder_005(rt, ctx, out, holder);
}

// pushFavorite method: when the argument count (a2) is positive, adds the car named by the arguments (a3) to the favorites
// of the collection (a1) and gives `out` (a0) the answer as a bool; false when the arguments name no car.
void func_0881EAD0(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 reference = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 arguments = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    if (signed_of(count) <= 0) return;
    const u32 engine = engine_of_005(rt, ctx, frame.at(8u), reference);
    call(rt, ctx, 0x0881BF5Cu, {engine, count, arguments, frame.at(0x10u), frame.at(0xCu)});
    const u32 code_low = word(rt, frame.at(0x10u));
    const u32 code_high = word(rt, frame.at(0x14u));
    if (code_low == 0xFFFFFFFFu && code_high == 0xFFFFFFFFu) {
        const u32 holder = frame.at(4u);
        call(rt, ctx, guest::new_bool_object, {holder, 0u});
        move_holder_005(rt, ctx, out, holder);
        return;
    }
    const u32 index = word(rt, frame.at(0xCu));
    const u32 answer = call(rt, ctx, guest::push_favorite, {engine, 0u, code_low, code_high, index});
    const u32 holder = frame.at(0u);
    call(rt, ctx, guest::new_bool_object, {holder, answer});
    move_holder_005(rt, ctx, out, holder);
}

} // namespace st_0881D994
} // namespace gt::game

GT_DECOMP(0x0881D994u, gt::game::st_0881D994::func_0881D994, gt::ReturnKind::Word);
GT_DECOMP(0x0881DB64u, gt::game::st_0881D994::func_0881DB64, gt::ReturnKind::Word);
GT_DECOMP(0x0881DF14u, gt::game::st_0881D994::func_0881DF14, gt::ReturnKind::Word);
GT_DECOMP(0x0881E0ACu, gt::game::st_0881D994::func_0881E0AC, gt::ReturnKind::Word);
GT_DECOMP(0x0881E458u, gt::game::st_0881D994::func_0881E458, gt::ReturnKind::Word);
GT_DECOMP(0x0881E5B0u, gt::game::st_0881D994::func_0881E5B0, gt::ReturnKind::Word);
GT_DECOMP(0x0881E9C4u, gt::game::st_0881D994::func_0881E9C4, gt::ReturnKind::Word);
GT_DECOMP(0x0881EAD0u, gt::game::st_0881D994::func_0881EAD0, gt::ReturnKind::Word);
