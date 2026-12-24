// Structured rewrites of functions from 08825C00 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08825C00_r2052 {

using namespace gt::game::structured;

namespace {

// Drops one reference on the reference-counted text at `text`; the shared empty string is never counted.
// v0 is left to the caller: the original's copies of this differ in what they put there.
static void release_text_r2052(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

// (result, key, count, arguments): takes up to two leading string arguments, then a value, an object and up to two more
// values, has 0x0885CBCC build from them and the owner found by key, and stores the answer as an object in *result.
void func_08825C00(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 arguments = argument(ctx, 3);
    GuestFrame frame(ctx, 0x70u);
    if (count <= 0) return;
    put(rt, frame.at(0x38u), result);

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
        release_text_r2052(rt, ctx, characters, frame.at(3u));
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
                release_text_r2052(rt, ctx, word(rt, second_text), frame.at(2u));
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
    u32 value = 0u;
    u32 object_value = 0u;
    const bool too_few = count - signed_of(strings) < 3;
    give(ctx, too_few ? 1u : 0u);
    if (!too_few) {
        const u32 value_holder = frame.at(0x10u);
        call(rt, ctx, 0x088547C4u, {value_holder, arguments + strings * 4u});
        const u32 value_object = word(rt, value_holder);
        if (value_object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9A184u});
        value = call(rt, ctx, 0x08854678u, {value_object});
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
        object_value = answered;
    }

    const u32 built = call(rt, ctx, 0x0885CBCCu,
                           {owner, word(rt, first_string), word(rt, second_string), object_value, value, extras});
    const u32 made = frame.at(8u);
    call(rt, ctx, guest::new_integer_object, {made, built});
    const u32 target = word(rt, frame.at(0x38u));
    const u32 made_object = word(rt, made);
    give(ctx, target);
    if (target != made) call(rt, ctx, guest::holder_reset, {target, made_object});
    call(rt, ctx, guest::holder_destroy, {made});

    const u32 second_characters = word(rt, second_string);
    give(ctx, 0x08D70000u);  // the upper half of the empty string's address
    release_text_r2052(rt, ctx, second_characters, frame.at(1u));
    release_text_r2052(rt, ctx, word(rt, first_string), frame.at(0u));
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

// Rotates the object at self+0xC by three angles in degrees (f13, then f14, then f12) and puts back its four floats at +0x30.
void func_0887051C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float angle_12 = float_argument(ctx, 0);
    const float angle_13 = float_argument(ctx, 1);
    const float angle_14 = float_argument(ctx, 2);
    const float radians_per_degree = float_of(0x3C8EFA35u);
    GuestFrame frame(ctx, 0x30u);
    const u32 object = word(rt, self + 0xCu);
    const u32 x = word(rt, object + 0x30u);
    const u32 y = word(rt, object + 0x34u);
    const u32 z = word(rt, object + 0x38u);
    const u32 w = word(rt, object + 0x3Cu);
    put(rt, frame.at(0u), x);
    put(rt, frame.at(4u), y);
    put(rt, frame.at(8u), z);
    put(rt, frame.at(0xCu), w);
    call(rt, ctx, 0x08B4F174u, {object}, {angle_13 * radians_per_degree});
    call(rt, ctx, 0x08B4F47Cu, {word(rt, self + 0xCu)}, {angle_14 * radians_per_degree});
    call(rt, ctx, 0x08B4F2E4u, {word(rt, self + 0xCu)}, {angle_12 * radians_per_degree});
    const u32 target = word(rt, self + 0xCu);
    put(rt, target + 0x30u, word(rt, frame.at(0u)));
    put(rt, target + 0x34u, word(rt, frame.at(4u)));
    put(rt, target + 0x38u, word(rt, frame.at(8u)));
    put(rt, target + 0x3Cu, word(rt, frame.at(0xCu)));
    give(ctx, target);
}

// Feeds the holder's (a1) stream to self (a0) while 0x0886BAEC says 0: runs 0x08875AD8 on the cursor and skips that
// string; at the end releases the owner's current slot item and drops self's counter at +0x82C (v0 = counter - 1).
void func_08875DB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
    call(rt, ctx, 0x0886B30Cu, {word(rt, self), word(rt, word(rt, holder) + 0x30u)});
    for (;;) {
        if (call(rt, ctx, 0x0886BAECu, {word(rt, self)}) != 0u) return;
        const u32 owner = word(rt, holder);
        if (word(rt, owner + 0x28u) != word(rt, owner + 0x2Cu)) {
            call(rt, ctx, 0x08875AD8u, {self, word(rt, owner + 0x28u)});
            // Skips the rest of the current string and the zero bytes after it, never past the end.
            u32 stream = word(rt, holder);
            u32 cursor = word(rt, stream + 0x28u);
            bool in_string = true;
            for (;;) {
                put(rt, stream + 0x28u, cursor + 1u);
                stream = word(rt, holder);
                const bool at_zero = s8_at(rt, word(rt, stream + 0x28u)) == 0;
                if (in_string) {
                    in_string = !at_zero;
                } else if (!at_zero) {
                    break;
                }
                cursor = word(rt, stream + 0x28u);
                if (cursor == word(rt, stream + 0x2Cu)) break;
            }
            continue;
        }
        const u32 slot = owner + u8_at(rt, owner + 0x25u) * 8u + 0x10u;
        const u32 item = word(rt, slot + 8u);
        put(rt, slot + 4u, 0u);
        put(rt, slot + 8u, 0u);
        release_block(rt, ctx, item);
        call(rt, ctx, 0x0886BB1Cu, {word(rt, self)});
        const s32 pending = signed_of(word(rt, self + 0x82Cu));
        give(ctx, static_cast<u32>(pending - 1));
        if (pending > 0) put(rt, self + 0x82Cu, static_cast<u32>(pending - 1));
        return;
    }
}

// Script command (a0 = the object, its word +0 the target; a1 = the script arguments; a2, a3 = two bytes): reads five values
// from the arguments and, when there are any, makes a 0x7C-byte object from them and attaches it to the target.
void func_08876188(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 flag = argument(ctx, 2) & 0xFFu;
    const u32 mode = argument(ctx, 3) & 0xFFu;
    GuestFrame frame(ctx, 0x60u);
    put(rt, frame.at(0x20u), mode);
    const u32 values = frame.at(4u);
    call(rt, ctx, 0x08AB85F0u, {values, argument(ctx, 1)});
    const u32 first = call(rt, ctx, 0x08AB856Cu, {values});
    const u32 second = call(rt, ctx, 0x08AB856Cu, {values});
    const u32 third = call(rt, ctx, 0x08AB856Cu, {values});
    const u32 third_item = call(rt, ctx, 0x088755B4u, {object, third});
    const u32 fourth = call(rt, ctx, 0x08AB856Cu, {values});
    const u32 fourth_item = call(rt, ctx, 0x08875584u, {object, fourth});
    const u32 fifth = call(rt, ctx, 0x08AB856Cu, {values});
    if (s32_at(rt, frame.at(0xCu)) > 0) {
        const u32 target = word(rt, object);
        const u32 made = call(rt, ctx, 0x08B62344u, {0x7Cu});
        call(rt, ctx, 0x0887F4FCu, {made, second, target});
        call(rt, ctx, 0x08875418u, {object, made, third_item, fourth_item, fifth});
        call(rt, ctx, 0x0887EE40u, {made, first, flag, word(rt, frame.at(0x20u))});
        call(rt, ctx, 0x0886ADECu, {made, 1u});
        call(rt, ctx, 0x0886B2E8u, {word(rt, object), made});
    }
    const u32 holder = word(rt, values);
    give(ctx, 0x08D75298u);  // the shared empty text
    if (holder - 0xCu != 0x08D75298u) {
        if (signed_of(call(rt, ctx, 0x08B60804u, {holder - 0x4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B93554u, {holder - 0xCu, frame.at(0x0u)});
        }
    }
}

} // namespace st_08825C00_r2052
} // namespace gt::game

GT_DECOMP(0x08825C00u, gt::game::st_08825C00_r2052::func_08825C00, gt::ReturnKind::Word);
GT_DECOMP(0x0885F938u, gt::game::st_08825C00_r2052::func_0885F938, gt::ReturnKind::Word);
GT_DECOMP(0x0887051Cu, gt::game::st_08825C00_r2052::func_0887051C, gt::ReturnKind::Word);
GT_DECOMP(0x08875DB0u, gt::game::st_08825C00_r2052::func_08875DB0, gt::ReturnKind::Word);
GT_DECOMP(0x08876188u, gt::game::st_08825C00_r2052::func_08876188, gt::ReturnKind::Word);
