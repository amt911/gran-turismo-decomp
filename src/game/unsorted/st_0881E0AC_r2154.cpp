// Structured rewrites of functions from 0881E0AC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0881E0AC_r2154 {

using namespace gt::game::structured;

namespace {

// Drops one reference on the reference-counted text at `text`; the shared empty string is never counted.
// v0 is left to the caller: the original's copies of this differ in what they put there.
static void release_text_r2154(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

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
    put(rt, frame.at(0x28u), out);
    call(rt, ctx, 0x0881BD98u, {frame.at(8u), reference});
    const u32 engine = word(rt, frame.at(8u));
    if (engine == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C98F48u});
    const u32 engine_object = call(rt, ctx, 0x0881B068u, {engine});
    put(rt, frame.at(0x24u), engine_object);
    call(rt, ctx, guest::holder_destroy, {frame.at(8u)});
    call(rt, ctx, 0x08A98674u, {names_holder, arguments});
    call(rt, ctx, 0x08A98A70u, {list_holder});
    put(rt, frame.at(0x20u), 0u);
    for (;;) {
        u32 names = word(rt, names_holder);
        if (names == 0u) call(rt, ctx, guest::null_object_check, {0x08C99264u});
        const u32 begin = word(rt, names + 0x14u);
        const s32 size = signed_of(word(rt, names + 0x18u) - begin) >> 2;
        // The index is the frame counter itself, and the array is read again from the holder.
        const u32 index = word(rt, frame.at(0x20u));
        if (!(index < static_cast<u32>(size))) break;
        names = word(rt, names_holder);
        const u32 name_object = word(rt, word(rt, names + 0x14u) + index * 4u);
        if (name_object == 0u) call(rt, ctx, guest::null_object_check, {0x08C98EFCu});
        const u32 code_low = call_virtual(rt, ctx, name_object, 0x50u, {name_object});
        const u32 code_high = given_high(ctx);
        const s32 count = signed_of(call(rt, ctx, 0x08930458u, {code_low, code_high}));
        const u32 entries = call(rt, ctx, 0x0881A840u, {word(rt, frame.at(0x24u)), 0u, code_low, code_high});
        bool added = false;
        for (s32 position = 0; position < count; ++position) {
            const u32 flags = u8_at(rt, entries + static_cast<u32>(position) + 2u) & 0xFu;
            if (flags == 0u) continue;
            const u32 list = word(rt, list_holder);
            if (list == 0u) call(rt, ctx, guest::null_object_check, {0x08C99264u});
            call(rt, ctx, 0x0884CD28u, {item, 0u, code_low, code_high, static_cast<u32>(position), flags});
            const u32 list_entries = list + 0x14u;
            const u32 finish = word(rt, list_entries + 4u);
            if (finish == word(rt, list_entries + 8u)) {
                call(rt, ctx, 0x08B8A03Cu, {list_entries, finish, item});
            } else if (finish != 0u) {
                call(rt, ctx, 0x08A76ABCu, {finish, item});
                put(rt, list_entries + 4u, word(rt, list_entries + 4u) + 4u);
            } else {
                put(rt, list_entries + 4u, finish + 4u);
            }
            call(rt, ctx, guest::holder_destroy, {item});
            added = true;
        }
        if (added) {
            put(rt, frame.at(0x20u), word(rt, frame.at(0x20u)) + 1u);
            continue;
        }
        const u32 list = word(rt, list_holder);
        if (list == 0u) call(rt, ctx, guest::null_object_check, {0x08C99264u});
        call(rt, ctx, 0x0884CD28u, {empty_item, 0u, code_low, code_high, 0u, 0u});
        const u32 list_entries = list + 0x14u;
        const u32 finish = word(rt, list_entries + 4u);
        if (finish == word(rt, list_entries + 8u)) {
            call(rt, ctx, 0x08B8A03Cu, {list_entries, finish, empty_item});
        } else if (finish != 0u) {
            call(rt, ctx, 0x08A76ABCu, {finish, empty_item});
            put(rt, list_entries + 4u, word(rt, list_entries + 4u) + 4u);
        } else {
            put(rt, list_entries + 4u, finish + 4u);
        }
        call(rt, ctx, guest::holder_destroy, {empty_item});
        put(rt, frame.at(0x20u), word(rt, frame.at(0x20u)) + 1u);
    }
    const u32 target = word(rt, frame.at(0x28u));
    if (target != list_holder) call(rt, ctx, guest::holder_reset, {target, word(rt, list_holder)});
    call(rt, ctx, guest::holder_destroy, {list_holder});
    call(rt, ctx, guest::holder_destroy, {names_holder});
}

// (result, key, count, arguments): takes up to two leading string arguments, then a value, an object and up to two more
// values, has 0x0885CBCC build from them and the owner found by key, and stores the answer as an object in *result.
void func_08825C00(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 arguments = argument(ctx, 3);
    GuestFrame frame(ctx, 0x70u);
    put(rt, frame.at(0x38u), result);
    if (count <= 0) return;

    const u32 first_string = frame.at(0x20u);
    const u32 second_string = frame.at(0x24u);
    call(rt, ctx, 0x08B85EB8u, {first_string, 0x08C87FC0u, frame.at(5u)});
    call(rt, ctx, 0x08B85EB8u, {second_string, 0x08C9A180u, frame.at(4u)});

    u32 strings = 0u;
    const u32 first = word(rt, arguments);
    if (first == 0u) call(rt, ctx, guest::null_object_check, {0x08C99B24u});
    const u32 string_class = call(rt, ctx, 0x08A6BF34u);
    if (call(rt, ctx, guest::isInstanceOf, {first, string_class}) != 0u) {
        const u32 source = word(rt, arguments);
        if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08C99B24u});
        const u32 text = frame.at(0x1Cu);
        call_virtual(rt, ctx, source, 0xCu, {text, source});
        call(rt, ctx, 0x08B855E0u, {first_string, text});
        const u32 characters = word(rt, text);
        const u32 only_one = count < 2 ? 1u : 0u;
        give(ctx, only_one);
        release_text_r2154(rt, ctx, characters, frame.at(3u));
        give(ctx, only_one);
        strings = 1u;
        if (count >= 2) {
            const u32 second = word(rt, arguments + 4u);
            if (second == 0u) call(rt, ctx, guest::null_object_check, {0x08C99B24u});
            const u32 second_class = call(rt, ctx, 0x08A6BF34u);
            if (call(rt, ctx, guest::isInstanceOf, {second, second_class}) != 0u) {
                const u32 second_source = word(rt, arguments + 4u);
                if (second_source == 0u) call(rt, ctx, guest::null_object_check, {0x08C99B24u});
                const u32 second_text = frame.at(0x18u);
                call_virtual(rt, ctx, second_source, 0xCu, {second_text, second_source});
                call(rt, ctx, 0x08B855E0u, {second_string, second_text});
                release_text_r2154(rt, ctx, word(rt, second_text), frame.at(2u));
                strings = 2u;
            }
        }
    }

    const u32 record_holder = frame.at(0x14u);
    call(rt, ctx, 0x088248E4u, {record_holder, key});
    const u32 record = word(rt, record_holder);
    if (record == 0u) call(rt, ctx, guest::null_object_check, {0x08C99B4Cu});
    const u32 owner = word(rt, record + 0x14u);
    call(rt, ctx, guest::holder_destroy, {record_holder});

    const u32 extras = frame.at(0x28u);
    for (u32 i = 0u; i < 2u; ++i) put(rt, extras + i * 4u, 0u);
    put(rt, frame.at(0x34u), 0u);
    const bool too_few = count - signed_of(strings) < 3;
    give(ctx, too_few ? 1u : 0u);
    if (!too_few) {
        const u32 value_holder = frame.at(0x10u);
        call(rt, ctx, 0x088547C4u, {value_holder, arguments + strings * 4u});
        const u32 value_object = word(rt, value_holder);
        if (value_object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9A184u});
        const u32 value = call(rt, ctx, 0x08854678u, {value_object});
        put(rt, frame.at(0x34u), value);
        call(rt, ctx, guest::holder_destroy, {value_holder});

        const u32 object = word(rt, arguments + (strings + 1u) * 4u);
        give(ctx, arguments + (strings + 1u) * 4u);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C99B24u});
        const u32 answered = call_virtual(rt, ctx, object, 0x30u, {object});
        put(rt, frame.at(0x30u), answered);

        s32 index = signed_of(strings + 2u);
        u32 element = arguments + (strings + 2u) * 4u;
        for (u32 i = 0u; i < 2u; ++i) {
            const bool in_range = index < count;
            ++index;
            give(ctx, in_range ? 1u : 0u);
            const u32 item = in_range ? word(rt, element) : 0u;
            if (in_range) give(ctx, item);
            if (item != 0u) {
                const u32 extra_holder = frame.at(0xCu);
                call(rt, ctx, 0x0884D660u, {extra_holder, element});
                const u32 extra = word(rt, extra_holder);
                if (extra == 0u) call(rt, ctx, guest::null_object_check, {0x08C9A194u});
                put(rt, extras + i * 4u, call(rt, ctx, 0x0884D3D8u, {extra}));
                call(rt, ctx, guest::holder_destroy, {extra_holder});
            }
            element += 4u;
        }
    }

    // The object is 0 when the count is too small; otherwise it is read back from the frame, like the strings and the value.
    const u32 object_argument = too_few ? 0u : word(rt, frame.at(0x30u));
    const u32 built = call(rt, ctx, 0x0885CBCCu,
                           {owner, word(rt, first_string), word(rt, second_string), object_argument, word(rt, frame.at(0x34u)), extras});
    const u32 made = frame.at(8u);
    call(rt, ctx, guest::new_integer_object, {made, built});
    const u32 target = word(rt, frame.at(0x38u));
    const u32 made_object = word(rt, made);
    give(ctx, target);
    if (target != made) call(rt, ctx, guest::holder_reset, {target, made_object});
    call(rt, ctx, guest::holder_destroy, {made});

    const u32 second_characters = word(rt, second_string);
    give(ctx, 0x08D70000u);  // the upper half of the empty string's address
    release_text_r2154(rt, ctx, second_characters, frame.at(1u));
    release_text_r2154(rt, ctx, word(rt, first_string), frame.at(0u));
}

// For two 0x30-byte records from a2: applies the count from 0x088D698C, and for a used record sets it up (bytes t1, sign of
// t0) and passes it to 0x0885DF24 with a3 and a flag (t2 or from the table). Tail-calls 0x088F8A84(a0->[0x5B4], a1, t0 >= 0).
void func_0885F938(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    u32 record = argument(ctx, 2);
    const u32 value = argument(ctx, 3);
    const s32 count_input = signed_of(argument(ctx, 4));
    const u32 first_flag = argument(ctx, 5) & 0xFFu;
    const u32 second_flag = argument(ctx, 6) & 0xFFu;
    const u32 negative = count_input < 0 ? 1u : 0u;
    const u32 count = negative != 0u ? 0u : static_cast<u32>(count_input);
    u32 final_count = 0u;
    {
        GuestFrame frame(ctx, 0x40u);
        put(rt, frame.at(4u), value);
        put(rt, frame.at(0u), count);
        u32 entry = self + index * 0x50u + 0x4120u;
        for (u32 i = 0u; i != 2u; ++i) {
            const u32 found = call(rt, ctx, 0x088D698Cu, {word(rt, self + 0x5ACu)});
            const bool positive = signed_of(found) > 0;
            if (positive) call(rt, ctx, 0x08897130u, {record, found});
            // a1 is still `found` (0x088977D4 ignores it) and a0 becomes `record` again
            const u32 state = call(rt, ctx, 0x088977D4u, {record, found});
            if (state != 0xFFFFFFFFu) {
                // a0 is reloaded with `record` in the delay slot; a1 takes first_flag
                call(rt, ctx, 0x0889715Cu, {record, first_flag});
                call(rt, ctx, 0x088975B4u, {record, negative});
                if (call(rt, ctx, 0x088D4D9Cu, {word(rt, self + 0x5ACu) + 4u}) == 1u) {
                    if (index == 2u) call(rt, ctx, 0x088975B4u, {record, 1u});
                }
                const s32 selection = s8_at(rt, entry + 4u);
                u32 flag = second_flag;
                if (selection != -1) flag = u8_at(rt, self + static_cast<u32>(selection) * 0x50u + 0x4138u);
                call(rt, ctx, 0x0885DF24u, {self, index, word(rt, frame.at(4u)), record, i, flag});
            }
            ++entry;
            record += 0x30u;
        }
        final_count = word(rt, frame.at(0u));
    }
    tail_call(ctx, 0x088F8A84u, {word(rt, self + 0x5B4u), index, final_count});
}

} // namespace st_0881E0AC_r2154
} // namespace gt::game

GT_DECOMP(0x0881E0ACu, gt::game::st_0881E0AC_r2154::func_0881E0AC, gt::ReturnKind::Word);
GT_DECOMP(0x08825C00u, gt::game::st_0881E0AC_r2154::func_08825C00, gt::ReturnKind::Word);
GT_DECOMP(0x0885F938u, gt::game::st_0881E0AC_r2154::func_0885F938, gt::ReturnKind::Word);
