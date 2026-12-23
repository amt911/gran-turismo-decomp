// Structured rewrites of functions from 0881F5CC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0881F5CC {

using namespace gt::game::structured;

namespace {

// Drops one reference to the reference-counted string whose characters start at `text`; the shared empty one is left alone.
static void release_string_006(Runtime &rt, AllegrexContext &ctx, u32 text, u32 allocator_slot) {
    const u32 header = text - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, allocator_slot});
    }
}

} // namespace

// Counts the cells of the table's rows (second argument: result array or 0) that pass the two name filters (third and
// fourth arguments); with a result, an entry is made for each such cell and the array of them is assigned to it.
void func_0881F5CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 0);
    const u32 result = argument(ctx, 1);
    const bool want_named = (argument(ctx, 2) & 0xFFu) != 0u;
    const bool exclude_named = (argument(ctx, 3) & 0xFFu) != 0u;
    GuestFrame frame(ctx, 0x60u);
    const u32 filler = frame.at(0u), array = frame.at(4u), entry = frame.at(8u);
    const s32 capacity = s32_at(rt, table + 8u);
    call(rt, ctx, 0x08A98C1Cu, {array, static_cast<u32>(capacity)});
    const s32 rows = s32_at(rt, table);
    s32 count = 0;
    for (s32 row = 0; row < rows; ++row) {
        const u32 row_offset = static_cast<u32>(row) * 0x22u;
        for (u32 column = 0u; column != 0x20u; ++column) {
            const u32 row_at = word(rt, table + 0x30u) + row_offset;
            const u32 kind = u8_at(rt, row_at + column + 2u) & 0xFu;
            if (kind == 0u) continue;
            const u32 id = u16_at(rt, row_at);
            bool pass = true;
            if (want_named) {
                const u32 name = call(rt, ctx, 0x0892C7C8u, {id, 0u});
                const u32 first_match = call(rt, ctx, 0x08937A60u, {0x08C98F20u, name});
                const u32 second_match = call(rt, ctx, 0x08937A60u, {0x08C99284u, name});
                pass = first_match != 0u && second_match == 0u;
            }
            if (exclude_named) {
                const u32 name = call(rt, ctx, 0x0892C7C8u, {id, 0u});
                if (call(rt, ctx, 0x08937A60u, {0x08C98F20u, name}) != 0u) continue;
            } else if (!pass) {
                continue;
            }
            if (result != 0u) {
                call(rt, ctx, 0x0884CD28u, {entry, 0u, id, 0u, column, kind});
                const u32 holder = word(rt, array);
                if (count < capacity) {
                    const u32 slot = word(rt, word(rt, array) + 0x14u) + static_cast<u32>(count) * 4u;
                    if (slot != entry) call(rt, ctx, guest::holder_reset, {slot, word(rt, entry)});
                } else {
                    if (holder == 0u) call(rt, ctx, guest::null_object_check, {0x08C99264u});
                    const u32 entries = holder + 0x14u;
                    const u32 finish = word(rt, entries + 4u);
                    if (finish == word(rt, entries + 8u)) {
                        call(rt, ctx, 0x08B8A03Cu, {entries, finish, entry});
                    } else if (finish != 0u) {
                        call(rt, ctx, 0x08A76ABCu, {finish, entry});
                        put(rt, entries + 4u, word(rt, entries + 4u) + 4u);
                    } else {
                        put(rt, entries + 4u, finish + 4u);
                    }
                }
                call(rt, ctx, guest::holder_destroy, {entry});
            }
            ++count;
        }
    }
    if (result != 0u) {
        const u32 holder = word(rt, array);
        if (holder == 0u) call(rt, ctx, guest::null_object_check, {0x08C99264u});
        const u32 entries = holder + 0x14u;
        call(rt, ctx, 0x08A76AA0u, {filler});
        const u32 begin = word(rt, holder + 0x14u);
        const u32 finish = word(rt, entries + 4u);
        const u32 size = static_cast<u32>(signed_of(finish - begin) >> 2);
        const u32 wanted = static_cast<u32>(count);
        if (wanted < size) {
            call(rt, ctx, 0x08B85798u, {entries, begin + wanted * 4u, finish});
        } else {
            call(rt, ctx, 0x08B85F30u, {entries, finish, wanted - size, filler});
        }
        call(rt, ctx, guest::holder_destroy, {filler});
        if (result != array) call(rt, ctx, guest::holder_reset, {result, word(rt, array)});
    }
    call(rt, ctx, guest::holder_destroy, {array});
    give(ctx, static_cast<u32>(count));
}

// Asks up to two of the objects in the fourth argument's list (third argument: how many) for a value through virtual
// +0x30, then runs 0x0881F5CC on the table named by the second argument, with the first argument as result and both values.
void func_0881F9E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 objects = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    u32 first_value = 0u;
    if (count > 0) {
        const u32 object = word(rt, objects);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C98EFCu});
        first_value = call_virtual(rt, ctx, object, 0x30u, {object});
    }
    u32 second_value = 0u;
    if (count >= 2) {
        const u32 object = word(rt, objects + 4u);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C98EFCu});
        second_value = call_virtual(rt, ctx, object, 0x30u, {object});
    }
    call(rt, ctx, 0x0881BD98u, {frame.at(0u), source});
    const u32 holder = word(rt, frame.at(0u));
    if (holder == 0u) call(rt, ctx, guest::null_object_check, {0x08C98F48u});
    const u32 table = call(rt, ctx, 0x0881B068u, {holder});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    call(rt, ctx, 0x0881F5CCu, {table, result, first_value, second_value});
}

// With at least three arguments (second argument) reads the three objects of the list (third argument) through virtuals
// +0x3C, +0x50 (64-bit) and +0x54 (float), and hands the four words to 0x0881FB28 with the first answer as index.
void func_0881FCC0(Runtime &rt, AllegrexContext &ctx) {
    const s32 argument_count = signed_of(argument(ctx, 1));
    const u32 list = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    if (argument_count < 3) return;
    u32 object = word(rt, list);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C99294u});
    const u32 index = call_virtual(rt, ctx, object, 0x3Cu, {object, 0u});
    object = word(rt, list + 4u);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C99294u});
    const u32 low = call_virtual(rt, ctx, object, 0x50u, {object});
    const u32 high = given_high(ctx);
    object = word(rt, list + 8u);
    put(rt, frame.at(0u), low);
    put(rt, frame.at(4u), high);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C99294u});
    const float third = call_float(rt, ctx, word(rt, word(rt, object) + 0x54u), {object});
    put_float(rt, frame.at(8u), third);
    put(rt, frame.at(0xCu), index);
    call(rt, ctx, 0x0881FB28u, {index, frame.at(0u)});
}

// Registers a script class's natives: builds the class object for name 0x08C99304, adds every (name, function) pair of
// the table 0x08C87E34 to it, and hands it to the object that the argument (this) points at.
void func_0881FDEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 name = frame.at(0u), object_slot = frame.at(4u), holder = frame.at(8u);
    call(rt, ctx, 0x08A69B3Cu, {name, 0x08C99304u});
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x38u, 4u});
    call(rt, ctx, 0x08A7E914u, {object, name});
    put(rt, object_slot, object);
    call(rt, ctx, 0x08A76AB4u, {holder, object_slot});
    call(rt, ctx, 0x08A69D68u, {name});
    u32 entry = 0x08C87E34u;
    if (word(rt, entry) != 0u) {
        do {
            const u32 target = word(rt, holder);
            if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08C99314u});
            call(rt, ctx, 0x08B86FB0u, {target, word(rt, entry), word(rt, entry + 4u)});
            entry += 8u;
        } while (word(rt, entry) != 0u);
    }
    const u32 owner = word(rt, self);
    if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08C99314u});
    call(rt, ctx, 0x08A7CE50u, {owner, holder});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Script call (result, argument count, arguments: float key, start, count): finds the key's row and assigns to the result
// an array of `count` objects made from consecutive entries of the global table, starting at the row's base plus start.
void func_08820404(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const s32 argument_count = signed_of(argument(ctx, 1));
    const u32 arguments = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    if (argument_count < 3) return;
    u32 object = word(rt, arguments);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C99294u});
    const float key = call_float(rt, ctx, word(rt, word(rt, object) + 0x54u), {object, 0u});
    const u32 row = call(rt, ctx, 0x0881FC44u, {}, {key});
    if (row == 0u) return;
    object = word(rt, arguments + 4u);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C99294u});
    const u32 start = call_virtual(rt, ctx, object, 0x3Cu, {object});
    object = word(rt, arguments + 8u);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C99294u});
    const u32 wanted = call_virtual(rt, ctx, object, 0x3Cu, {object});
    const u32 element = frame.at(0u), array = frame.at(4u);
    call(rt, ctx, 0x08A98C1Cu, {array, wanted});
    const u32 base = word(rt, row + 0xCu);
    const s32 rows = s32_at(rt, 0x08CE2AD0u);
    s32 first = signed_of(start + base);
    if (first < 0) first = 0;
    if (first >= rows) first = signed_of(static_cast<u32>(rows) - 1u);
    give(ctx, 0u);
    for (s32 i = 0; i < signed_of(wanted); ++i) {
        const u32 total = word(rt, 0x08CE2AD0u);
        u32 index = static_cast<u32>(i) + static_cast<u32>(first);
        if (signed_of(index) >= signed_of(total)) index = total - 1u;
        const u32 table = word(rt, 0x08CE2ACCu);
        const u32 entry = table + index * 16u;
        const u32 slot = word(rt, word(rt, array) + 0x14u) + static_cast<u32>(i) * 4u;
        call(rt, ctx, guest::new_long_object, {element, table, word(rt, entry), word(rt, entry + 4u)});
        if (slot != element) call(rt, ctx, guest::holder_reset, {slot, word(rt, element)});
        call(rt, ctx, guest::holder_destroy, {element});
    }
    if (result != array) call(rt, ctx, guest::holder_reset, {result, word(rt, array)});
    call(rt, ctx, guest::holder_destroy, {array});
}

// Like 0x08820404 (result, argument count, arguments: float key, start, count), but each element is made by 0x0884CC18
// from a table entry and a number computed from that entry's two words.
void func_088205BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const s32 argument_count = signed_of(argument(ctx, 1));
    const u32 arguments = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    if (argument_count < 3) return;
    u32 object = word(rt, arguments);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C99294u});
    const float key = call_float(rt, ctx, word(rt, word(rt, object) + 0x54u), {object, 0u});
    const u32 row = call(rt, ctx, 0x0881FC44u, {}, {key});
    if (row == 0u) return;
    object = word(rt, arguments + 4u);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C99294u});
    const u32 start = call_virtual(rt, ctx, object, 0x3Cu, {object});
    object = word(rt, arguments + 8u);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C99294u});
    const u32 wanted = call_virtual(rt, ctx, object, 0x3Cu, {object});
    const u32 element = frame.at(0u), array = frame.at(4u);
    call(rt, ctx, 0x08A98C1Cu, {array, wanted});
    const u32 base = word(rt, row + 0xCu);
    const s32 rows = s32_at(rt, 0x08CE2AD0u);
    s32 first = signed_of(start + base);
    if (first < 0) first = 0;
    if (first >= rows) first = signed_of(static_cast<u32>(rows) - 1u);
    give(ctx, 0u);
    for (s32 i = 0; i < signed_of(wanted); ++i) {
        const u32 total = word(rt, 0x08CE2AD0u);
        u32 index = static_cast<u32>(i) + static_cast<u32>(first);
        if (signed_of(index) >= signed_of(total)) index = total - 1u;
        const u32 entry = word(rt, 0x08CE2ACCu) + index * 16u;
        const u32 raw = call(rt, ctx, 0x08930290u, {word(rt, entry), word(rt, entry + 4u)});
        const float scaled = call_float(rt, ctx, 0x08B1ECFCu, {}, {static_cast<float>(signed_of(raw))});
        const u32 number = static_cast<u32>(gt::trunc_word(scaled));
        const u32 slot = word(rt, word(rt, array) + 0x14u) + static_cast<u32>(i) * 4u;
        call(rt, ctx, 0x0884CC18u, {element, 0u, word(rt, entry), word(rt, entry + 4u), number});
        if (slot != element) call(rt, ctx, guest::holder_reset, {slot, word(rt, element)});
        call(rt, ctx, guest::holder_destroy, {element});
    }
    if (result != array) call(rt, ctx, guest::holder_reset, {result, word(rt, array)});
    call(rt, ctx, guest::holder_destroy, {array});
}

// String "less than" of two objects: each is converted to a string (0x08A6C410, then virtual +0xC) and compared by
// bytes, then by length. Returns 1 when the first sorts before the second.
void func_08821ADC(Runtime &rt, AllegrexContext &ctx) {
    const u32 first_object = argument(ctx, 0);
    const u32 second_object = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 first_holder = frame.at(0xCu), second_holder = frame.at(4u);
    const u32 first_string = frame.at(0x10u), second_string = frame.at(8u);
    call(rt, ctx, 0x08A6C410u, {first_holder, first_object});
    u32 value = word(rt, first_holder);
    if (value == 0u) call(rt, ctx, guest::null_object_check, {0x08C99698u});
    call_virtual(rt, ctx, value, 0xCu, {first_string, value});
    call(rt, ctx, 0x08A6C410u, {second_holder, second_object});
    value = word(rt, second_holder);
    if (value == 0u) call(rt, ctx, guest::null_object_check, {0x08C99698u});
    call_virtual(rt, ctx, value, 0xCu, {second_string, value});

    const u32 first_text = word(rt, first_string);
    const u32 second_text = word(rt, second_string);
    const u32 first_length = word(rt, first_text - 0xCu);
    put(rt, frame.at(0x14u), first_length);
    const u32 second_length = word(rt, second_text - 0xCu);
    const u32 shorter = second_length < first_length ? frame.at(0x18u) : frame.at(0x14u);
    put(rt, frame.at(0x18u), second_length);
    u32 order = call(rt, ctx, guest::memcmp, {first_text, second_text, word(rt, shorter), shorter});
    if (order == 0u) order = first_length - second_length;

    release_string_006(rt, ctx, second_text, frame.at(1u));
    call(rt, ctx, guest::holder_destroy, {second_holder});
    release_string_006(rt, ctx, word(rt, first_string), frame.at(0u));
    call(rt, ctx, guest::holder_destroy, {first_holder});
    give(ctx, order >> 31);
}

// Builds two script objects (names 0x08C99708 and 0x08C99730), attaches the second to the first, gives the first to the
// object that the argument (this) points at, and keeps it in the global 0x08CE2B1C.
void func_0882222C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const u32 name = frame.at(0u), child_slot = frame.at(4u), list_name = frame.at(8u), list_slot = frame.at(0xCu);
    const u32 child_holder = frame.at(0x10u), child_name = frame.at(0x14u), list_holder = frame.at(0x18u);
    call(rt, ctx, 0x08A69B3Cu, {list_name, 0x08C99708u});
    const u32 list_object = call(rt, ctx, 0x08A5BC20u, {0x5Cu, 4u});
    call(rt, ctx, 0x08A54F3Cu, {list_object, list_name, 0x10u});
    put(rt, list_slot, list_object);
    call(rt, ctx, 0x08A52AB0u, {list_holder, list_slot});
    call(rt, ctx, 0x08A69D68u, {list_name});
    const u32 list = word(rt, list_holder);
    if (list == 0u) call(rt, ctx, guest::null_object_check, {0x08C9971Cu});
    call(rt, ctx, 0x08A69B3Cu, {child_name, 0x08C99728u});
    const u32 child = call(rt, ctx, 0x08A5BC20u, {0x38u, 4u});
    call(rt, ctx, 0x08A69B3Cu, {name, 0x08C99730u});
    call(rt, ctx, 0x08A52660u, {child, name});
    call(rt, ctx, 0x08A69D68u, {name});
    put(rt, child, 0x08CB8110u);
    put(rt, child_slot, child);
    call(rt, ctx, 0x08A52AB0u, {child_holder, child_slot});
    call(rt, ctx, 0x08A535A4u, {list, child_name, child_holder, 4u, 0u});
    call(rt, ctx, guest::holder_destroy, {child_holder});
    call(rt, ctx, 0x08A69D68u, {child_name});
    const u32 owner = word(rt, self);
    if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08C99738u});
    call(rt, ctx, 0x08A7CE50u, {owner, list_holder});
    put(rt, 0x08CE2B1Cu, word(rt, list_holder));
    give(ctx, 0x08CE0000u);
    call(rt, ctx, guest::holder_destroy, {list_holder});
}

} // namespace st_0881F5CC
} // namespace gt::game

GT_DECOMP(0x0881F5CCu, gt::game::st_0881F5CC::func_0881F5CC, gt::ReturnKind::Word);
GT_DECOMP(0x0881F9E4u, gt::game::st_0881F5CC::func_0881F9E4, gt::ReturnKind::Word);
GT_DECOMP(0x0881FCC0u, gt::game::st_0881F5CC::func_0881FCC0, gt::ReturnKind::Word);
GT_DECOMP(0x0881FDECu, gt::game::st_0881F5CC::func_0881FDEC, gt::ReturnKind::Word);
GT_DECOMP(0x08820404u, gt::game::st_0881F5CC::func_08820404, gt::ReturnKind::Word);
GT_DECOMP(0x088205BCu, gt::game::st_0881F5CC::func_088205BC, gt::ReturnKind::Word);
GT_DECOMP(0x08821ADCu, gt::game::st_0881F5CC::func_08821ADC, gt::ReturnKind::Word);
GT_DECOMP(0x0882222Cu, gt::game::st_0881F5CC::func_0882222C, gt::ReturnKind::Word);
