// Structured rewrites of functions from 08825C00 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08825C00_r2001 {

using namespace gt::game::structured;

namespace {

// Drops one reference on the reference-counted text at `text`; the shared empty string is never counted.
// v0 is left to the caller: the original's copies of this differ in what they put there.
static void release_text_r2001(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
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
        release_text_r2001(rt, ctx, characters, frame.at(3u));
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
                release_text_r2001(rt, ctx, word(rt, second_text), frame.at(2u));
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
        call(rt, ctx, guest::holder_destroy, {value_holder});
        put(rt, frame.at(0x34u), value);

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
    release_text_r2001(rt, ctx, second_characters, frame.at(1u));
    release_text_r2001(rt, ctx, word(rt, first_string), frame.at(0u));
}

// result (a0), count (a2), source (a3), values (t0). With a positive count reads the four float children of the
// source's array into values+0xC..+0x18 (0 for a missing fourth); otherwise creates four float holders and assigns
// them to the array's children and to result.
void func_088362AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 source = argument(ctx, 3);
    const u32 values = argument(ctx, 4);
    GuestFrame frame(ctx, 0x40u);
    const u32 holder = frame.at(0x10u);
    if (count > 0) {
        call(rt, ctx, 0x08A98674u, {holder, source});
        const auto read_child = [&](u32 offset) {
            const u32 array = word(rt, holder);
            const u32 child = word(rt, word(rt, array + 0x14u) + offset);
            if (child == 0u) call(rt, ctx, guest::null_object_check, {0x08C9B798u});
            const u32 method = word(rt, word(rt, child) + 0x54u);
            give(ctx, method);
            return call_float(rt, ctx, method, {child});
        };
        put_float(rt, values + 0xCu, read_child(0u));
        put_float(rt, values + 0x10u, read_child(4u));
        put_float(rt, values + 0x14u, read_child(8u));
        const u32 array = word(rt, holder);
        if (array == 0u) call(rt, ctx, guest::null_object_check, {0x08C9B7F0u});
        const u32 first = word(rt, array + 0x14u);
        const u32 last = word(rt, array + 0x18u);
        float fourth = 0.0f;
        const bool too_short = static_cast<u32>(signed_of(last - first) >> 2) < 4u;
        give(ctx, too_short ? 1u : 0u);
        if (!too_short) fourth = read_child(0xCu);
        put_float(rt, values + 0x18u, fourth);
        call(rt, ctx, guest::holder_destroy, {holder});
        return;
    }
    call(rt, ctx, 0x08A98C1Cu, {holder, 4u});
    const auto assign = [&](u32 target, u32 temporary) {
        if (target != temporary) call(rt, ctx, guest::holder_reset, {target, word(rt, temporary)});
        call(rt, ctx, guest::holder_destroy, {temporary});
    };
    const auto make = [&](u32 temporary, float value) {
        call(rt, ctx, guest::new_float_object, {temporary}, {value});
    };
    {
        const u32 array = word(rt, holder);
        const float value = float_at(rt, values + 0xCu);
        const u32 target = word(rt, array + 0x14u);
        give(ctx, array);
        make(frame.at(0xCu), value);
        assign(target, frame.at(0xCu));
    }
    {
        const u32 array = word(rt, holder);
        const float value = float_at(rt, values + 0x10u);
        const u32 target = word(rt, array + 0x14u) + 4u;
        give(ctx, array);
        make(frame.at(0x8u), value);
        assign(target, frame.at(0x8u));
    }
    {
        const u32 array = word(rt, holder);
        const float value = float_at(rt, values + 0x14u);
        const u32 target = word(rt, array + 0x14u) + 8u;
        give(ctx, array);
        make(frame.at(0x4u), value);
        assign(target, frame.at(0x4u));
    }
    {
        const u32 array = word(rt, holder);
        const float value = float_at(rt, values + 0x18u);
        const u32 target = word(rt, array + 0x14u) + 0xCu;
        give(ctx, array);
        make(frame.at(0x0u), value);
        assign(target, frame.at(0x0u));
    }
    if (result != holder) call(rt, ctx, guest::holder_reset, {result, word(rt, holder)});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// With a positive count, puts in `target` a new list of the car labels whose maker matches the one given by the object in `*slot`.
void func_0883FD7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    const s32 argument_count = signed_of(argument(ctx, 1));
    const u32 slot = argument(ctx, 2);
    GuestFrame frame(ctx, 0x250u);
    if (argument_count <= 0) return;
    put(rt, frame.at(0x210u), target);
    const u32 scratch = frame.at(0u);
    const u32 allocator = frame.at(1u);
    const u32 name = frame.at(4u);
    const u32 item = frame.at(8u);
    const u32 list = frame.at(0xCu);
    const u32 label = frame.at(0x10u);
    const u32 record = frame.at(0x90u);
    call(rt, ctx, 0x08A98A70u, {list});
    call(rt, ctx, 0x0893600Cu, {record});
    const u32 maker_object = word(rt, slot);
    if (maker_object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9BD48u});
    const u32 maker = call_virtual(rt, ctx, maker_object, 0x3Cu, {maker_object});
    const s32 count = signed_of(call(rt, ctx, guest::get_car_label_count));
    for (s32 index = 0; index < count; ++index) {
        call(rt, ctx, 0x0893119Cu, {static_cast<u32>(index), label, 0x80u});
        call(rt, ctx, 0x08935B88u, {record, label});
        if (call(rt, ctx, 0x08935C2Cu, {record}) != maker) continue;
        const u32 entries = word(rt, list);
        if (entries == 0u) call(rt, ctx, guest::null_object_check, {0x08C9C42Cu});
        call(rt, ctx, 0x08B85EB8u, {name, label, allocator});
        const u32 vector = entries + 0x14u;
        call(rt, ctx, 0x08A6D2D4u, {item, name});
        u32 end = word(rt, vector + 4u);
        if (end == word(rt, vector + 8u)) {
            give(ctx, end);
            call(rt, ctx, 0x08B8A03Cu, {vector, word(rt, entries + 0x18u), item});
        } else {
            give(ctx, end + 4u);
            if (end != 0u) {
                call(rt, ctx, 0x08A76ABCu, {end, item});
                end = word(rt, vector + 4u);
            }
            put(rt, vector + 4u, end + 4u);
        }
        call(rt, ctx, guest::holder_destroy, {item});
        const u32 characters = word(rt, name);
        give(ctx, 0x08D74FD0u);  // the shared empty string's header
        release_text_r2001(rt, ctx, characters, scratch);
    }
    const u32 destination = word(rt, frame.at(0x210u));
    give(ctx, destination);
    if (destination != list) call(rt, ctx, guest::holder_reset, {destination, word(rt, list)});
    call(rt, ctx, 0x08932448u, {record});
    call(rt, ctx, guest::holder_destroy, {list});
}

} // namespace st_08825C00_r2001
} // namespace gt::game

GT_DECOMP(0x08825C00u, gt::game::st_08825C00_r2001::func_08825C00, gt::ReturnKind::Word);
GT_DECOMP(0x088362ACu, gt::game::st_08825C00_r2001::func_088362AC, gt::ReturnKind::Void);
GT_DECOMP(0x0883FD7Cu, gt::game::st_08825C00_r2001::func_0883FD7C, gt::ReturnKind::Word);
