// Structured rewrites of functions from 08825C00 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08825C00 {

using namespace gt::game::structured;

namespace {

// Releases a text whose header is text - 0xC; the empty string's header is left alone.
static void release_text_r146(Runtime &rt, AllegrexContext &ctx, u32 text, u32 tag) {
    const u32 header = text - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, tag});
}

// Moves the holder object at `temporary` into `out`, then destroys the temporary.
static void move_holder_r146(Runtime &rt, AllegrexContext &ctx, u32 out, u32 temporary) {
    if (out != temporary) call(rt, ctx, guest::holder_reset, {out, word(rt, temporary)});
    call(rt, ctx, guest::holder_destroy, {temporary});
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
        release_text_r146(rt, ctx, word(rt, text), frame.at(3u));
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
                release_text_r146(rt, ctx, word(rt, second_text), frame.at(2u));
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
    if (count - signed_of(strings) >= 3) {
        const u32 value_holder = frame.at(0x10u);
        call(rt, ctx, 0x088547C4u, {value_holder, arguments + strings * 4u});
        const u32 value_object = word(rt, value_holder);
        if (value_object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9A184u});
        value = call(rt, ctx, 0x08854678u, {value_object});
        call(rt, ctx, guest::holder_destroy, {value_holder});
        put(rt, frame.at(0x34u), value);

        const u32 object = word(rt, arguments + (strings + 1u) * 4u);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C99B24u});
        const u32 answered = call_virtual(rt, ctx, object, 0x30u, {object});
        put(rt, frame.at(0x30u), answered);

        s32 index = signed_of(strings + 2u);
        u32 element = arguments + (strings + 2u) * 4u;
        for (u32 i = 0u; i < 2u; ++i) {
            const bool in_range = index < count;
            ++index;
            if (in_range && word(rt, element) != 0u) {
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
    const u32 made_object = word(rt, made);
    if (result != made) {
        give(ctx, result);
        call(rt, ctx, guest::holder_reset, {result, made_object});
    }
    call(rt, ctx, guest::holder_destroy, {made});

    const u32 second_characters = word(rt, second_string);
    give(ctx, 0x08D70000u);  // the upper half of the empty string's address
    release_text_r146(rt, ctx, second_characters, frame.at(1u));
    release_text_r146(rt, ctx, word(rt, first_string), frame.at(0u));
}

// Calls 0x08A0F560(target, source); when source is not null, copies its float +0x84 and bytes +0x80, +0x81 into the target
// and clears the target's word +0x78.
void func_08835168(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A0F560u, {target, source});
    if (source == 0u) return;
    const float value = float_at(rt, source + 0x84u);
    const u32 byte_80 = u8_at(rt, source + 0x80u);
    const u32 byte_81 = u8_at(rt, source + 0x81u);
    put_float(rt, target + 0x84u, value);
    put8(rt, target + 0x80u, byte_80);
    put8(rt, target + 0x81u, byte_81);
    put(rt, target + 0x78u, 0u);
    give(ctx, byte_80);
}

// One-time initialisation: if the flag byte at 0x08CE2C20 is zero, calls 0x08930864 and 0x08930844 and sets it to 1.
// v0 holds the flag byte when it was already set, else the result of the last call.
void func_0883A45C(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kFlag = 0x08CE2C20u;
    GuestFrame frame(ctx, 0x10u);
    const u32 state = u8_at(rt, kFlag);
    give(ctx, state);
    if (state != 0u) return;
    call(rt, ctx, 0x08930864u, {});
    call(rt, ctx, 0x08930844u, {});
    put8(rt, kFlag, 1u);
}

// For count > 0: asks the object in `slot` (virtual +0x4C) for a text built over a default in a 0x100-byte buffer, and gives
// `out` a 64-bit integer object made from what 0x08930170 reads in it. Arguments: out holder, count, object slot.
void func_0883BFE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 slot = argument(ctx, 2);
    GuestFrame frame(ctx, 0x120u);
    if (count <= 0) {
        give(ctx, 0x08C90000u);
        return;
    }
    const u32 holder = frame.at(0u);
    const u32 buffer = frame.at(4u);
    const u32 first = word(rt, 0x08C8821Cu);
    const u32 second = word(rt, 0x08C8821Cu + 4u);
    const u32 third = word(rt, 0x08C8821Cu + 8u);
    put(rt, buffer, first);
    put(rt, buffer + 4u, second);
    put(rt, buffer + 8u, third);
    call(rt, ctx, guest::memset, {frame.at(0x10u), 0u, 0xF4u, third});
    const u32 object = word(rt, slot);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9BD48u});
    const u32 source = call_virtual(rt, ctx, object, 0x4Cu, {object});
    call(rt, ctx, 0x0893119Cu, {source, buffer, 0x100u});
    const u64 number = call_wide(rt, ctx, 0x08930170u, {buffer});
    call(rt, ctx, guest::new_long_object, {holder, 0u, static_cast<u32>(number), static_cast<u32>(number >> 32)});
    move_holder_r146(rt, ctx, out, holder);
}

// (out, count, value): with count > 0 loads the spec of the car `value` names and puts into `out` a text: the default one, or the
// entry of a five-name table chosen by 0x08932890.
void func_0883C5BC(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 table = 0x08C8832Cu;
    constexpr u32 empty_text = 0x08D74FD0u;
    const u32 out = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 value = argument(ctx, 2);
    const u32 name0 = word(rt, table), name1 = word(rt, table + 4u), name2 = word(rt, table + 8u);
    const u32 name3 = word(rt, table + 0xCu), name4 = word(rt, table + 0x10u);
    GuestFrame frame(ctx, 0x1D0u);
    put(rt, frame.at(0x14u), name0);
    put(rt, frame.at(0x18u), name1);
    put(rt, frame.at(0x1Cu), name2);
    put(rt, frame.at(0x20u), name3);
    put(rt, frame.at(0x24u), name4);
    give(ctx, table);
    if (count <= 0) return;
    const u32 spec = frame.at(0x28u);
    call(rt, ctx, 0x0893600Cu, {spec});
    const u64 code = call_wide(rt, ctx, 0x0883B848u, {value});
    call(rt, ctx, 0x08935B10u, {spec, argument(ctx, 1), static_cast<u32>(code), static_cast<u32>(code >> 32)});
    u32 source, text, name, allocator, scratch;
    if (call(rt, ctx, 0x08932944u, {spec}) == 0u) {
        source = frame.at(0xCu);
        text = frame.at(0x10u);
        name = 0x08C9C45Cu;
        allocator = frame.at(3u);
        scratch = frame.at(1u);
    } else {
        const u32 kind = call(rt, ctx, 0x08932890u, {spec});
        source = frame.at(4u);
        text = frame.at(8u);
        name = word(rt, frame.at(0x14u) + kind * 4u);
        allocator = frame.at(2u);
        scratch = frame.at(0u);
    }
    call(rt, ctx, 0x08B85EB8u, {source, name, allocator});
    call(rt, ctx, 0x08A6D2D4u, {text, source});
    if (out != text) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, text)});
    call(rt, ctx, 0x08A5B9ECu, {text});
    const u32 data = word(rt, source);
    const u32 rep = data - 0xCu;
    give(ctx, empty_text);
    if (rep != empty_text) {
        if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {rep, scratch});
    }
    call(rt, ctx, 0x08932448u, {spec});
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
            call(rt, ctx, 0x08B8A03Cu, {vector, word(rt, entries + 0x18u), item});
        } else {
            if (end != 0u) {
                call(rt, ctx, 0x08A76ABCu, {end, item});
                end = word(rt, vector + 4u);
            }
            put(rt, vector + 4u, end + 4u);
        }
        call(rt, ctx, guest::holder_destroy, {item});
        release_text_r146(rt, ctx, word(rt, name), scratch);
    }
    give(ctx, target);
    if (target != list) call(rt, ctx, guest::holder_reset, {target, word(rt, list)});
    call(rt, ctx, 0x08932448u, {record});
    call(rt, ctx, guest::holder_destroy, {list});
}

} // namespace st_08825C00
} // namespace gt::game

GT_DECOMP(0x08825C00u, gt::game::st_08825C00::func_08825C00, gt::ReturnKind::Word);
GT_DECOMP(0x08835168u, gt::game::st_08825C00::func_08835168, gt::ReturnKind::Word);
GT_DECOMP(0x0883A45Cu, gt::game::st_08825C00::func_0883A45C, gt::ReturnKind::Word);
GT_DECOMP(0x0883BFE8u, gt::game::st_08825C00::func_0883BFE8, gt::ReturnKind::Word);
GT_DECOMP(0x0883C5BCu, gt::game::st_08825C00::func_0883C5BC, gt::ReturnKind::Word);
GT_DECOMP(0x0883FD7Cu, gt::game::st_08825C00::func_0883FD7C, gt::ReturnKind::Word);
