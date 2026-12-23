// Structured rewrites of functions from 0883BFE8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0883BFE8 {

using namespace gt::game::structured;

namespace {

// Drops one reference to a library string: its header is 0xC bytes below the text and the count is at text - 4. The shared
// empty string is never freed. `scratch` is the stack address the free routine gets.
static void release_string_012(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

// Gives the object of the temporary holder to `out` (unless they are the same holder) and destroys the temporary.
static void move_holder_012(Runtime &rt, AllegrexContext &ctx, u32 out, u32 temporary) {
    if (out != temporary) call(rt, ctx, guest::holder_reset, {out, word(rt, temporary)});
    call(rt, ctx, guest::holder_destroy, {temporary});
}

// Builds the 0x1A0-byte formatting context and loads into it the value that 0x0883B848 reads from `source`.
static void open_context_012(Runtime &rt, AllegrexContext &ctx, u32 context, u32 source) {
    call(rt, ctx, 0x0893600Cu, {context});
    const u64 value = call_wide(rt, ctx, 0x0883B848u, {source});
    call(rt, ctx, 0x08935B10u, {context, 0u, static_cast<u32>(value), static_cast<u32>(value >> 32)});
}

// Makes a string object of the text in `buffer`, gives it to `out`, drops the temporaries and destroys the context.
static void give_text_012(Runtime &rt, AllegrexContext &ctx, GuestFrame &frame, u32 out, u32 context, u32 buffer) {
    const u32 string = frame.at(4u);
    const u32 holder = frame.at(8u);
    call(rt, ctx, 0x08B85EB8u, {string, buffer, frame.at(1u)});
    call(rt, ctx, 0x08A6D2D4u, {holder, string});
    move_holder_012(rt, ctx, out, holder);
    const u32 text = word(rt, string);
    give(ctx, 0x08D74FD0u);
    release_string_012(rt, ctx, text, frame.at(0u));
    call(rt, ctx, 0x08932448u, {context});
}

} // namespace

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
    move_holder_012(rt, ctx, out, holder);
}

// For mode >= 2: sets up a context from `source`, draws it with the object at source+4 (virtual +0x3C) in its own colour made
// opaque, over a record of four 1.0f and -1, and gives the result to `out`. Arguments: out holder, mode, source.
void func_0883C4B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const s32 mode = signed_of(argument(ctx, 1));
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x1D0u);
    if (mode < 2) return;
    const u32 holder = frame.at(0u);
    const u32 record = frame.at(0x10u);
    const u32 context = frame.at(0x30u);
    open_context_012(rt, ctx, context, source);
    const u32 object = word(rt, source + 4u);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9BD48u});
    const u32 answer = call_virtual(rt, ctx, object, 0x3Cu, {object});
    call(rt, ctx, 0x08932748u, {context, answer});
    const u32 colour = call(rt, ctx, 0x08935F64u, {context}) | 0xFF000000u;
    put_float(rt, record, 1.0f);
    put(rt, record + 0x10u, 0xFFFFFFFFu);
    put_float(rt, record + 0xCu, 1.0f);
    put_float(rt, record + 8u, 1.0f);
    put_float(rt, record + 4u, 1.0f);
    give(ctx, 0xFFFFFFFFu);
    call(rt, ctx, 0x089641DCu, {record, colour});
    call(rt, ctx, 0x08A042F4u, {holder, record});
    move_holder_012(rt, ctx, out, holder);
    call(rt, ctx, 0x08932448u, {context});
}

// For argc > 0: writes a text for the value in args[0] and gives it to `out`: with the unit of power when argc is 1 or the
// virtual +0x3C of args[1] answers non-zero, without it otherwise. Arguments: out holder, argc, args.
void func_0883C7EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const s32 argc = signed_of(argument(ctx, 1));
    const u32 args = argument(ctx, 2);
    GuestFrame frame(ctx, 0x230u);
    if (argc <= 0) return;
    const u32 context = frame.at(0x90u);
    const u32 buffer = frame.at(0xCu);
    open_context_012(rt, ctx, context, args);
    const u32 value = call(rt, ctx, 0x08932988u, {context});
    if (value == 0u) {
        const u32 second = u8_at(rt, 0x08C9C460u + 1u);
        const u32 first = u8_at(rt, 0x08C9C460u);
        put8(rt, buffer + 1u, second);
        put8(rt, buffer, first);
        give(ctx, 0x08C9C460u);
    } else {
        bool with_unit = true;
        if (argc != 1) {
            const u32 object = word(rt, args + 4u);
            if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9BD48u});
            with_unit = call_virtual(rt, ctx, object, 0x3Cu, {object}) != 0u;
        }
        if (with_unit) {
            const u32 unit = call(rt, ctx, guest::get_unit_of_power, {0x08D6950Cu});
            call(rt, ctx, guest::snprintf, {buffer, 0x80u, 0x08C9C464u, value, unit});
        } else {
            call(rt, ctx, guest::snprintf, {buffer, 0x80u, 0x08C9C46Cu, value});
        }
    }
    give_text_012(rt, ctx, frame, out, context, buffer);
}

// For argc > 0: writes a text for the value in args[0] and gives it to `out`, appending the unit of torque when argc is not 1
// and the virtual +0x3C of args[1] answers 1. Arguments: out holder, argc, args.
void func_0883CB34(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const s32 argc = signed_of(argument(ctx, 1));
    const u32 args = argument(ctx, 2);
    GuestFrame frame(ctx, 0x230u);
    if (argc <= 0) return;
    const u32 context = frame.at(0x90u);
    const u32 buffer = frame.at(0xCu);
    open_context_012(rt, ctx, context, args);
    const u32 value = call(rt, ctx, 0x089329E0u, {context});
    if (value == 0u) {
        put_unaligned(rt, buffer, unaligned_word(rt, 0x08C9C45Cu));
        give(ctx, 0x08CA0000u);
    } else {
        call(rt, ctx, 0x08ABE514u, {value, 0u, 2u, buffer, 0x80u});
        if (argc != 1) {
            const u32 object = word(rt, args + 4u);
            if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9BD48u});
            if (call_virtual(rt, ctx, object, 0x3Cu, {object}) == 1u) {
                const u32 unit = call(rt, ctx, guest::get_unit_of_torque, {0x08D6950Cu});
                call(rt, ctx, guest::snprintf, {buffer, 0x80u, 0x08C9C470u, buffer, unit});
            }
        }
    }
    give_text_012(rt, ctx, frame, out, context, buffer);
}

// For argc > 0: gives `out` the text of the value in args[0]; when the virtual +0x3C of args[1] answers zero, the text is cut
// before the separator at 0x08C9C48C. Arguments: out holder, argc, args.
void func_0883D494(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const s32 argc = signed_of(argument(ctx, 1));
    const u32 args = argument(ctx, 2);
    GuestFrame frame(ctx, 0x230u);
    if (argc <= 0) return;
    const u32 context = frame.at(0x90u);
    const u32 buffer = frame.at(0xCu);
    open_context_012(rt, ctx, context, args);
    const u32 text = call(rt, ctx, 0x08936324u, {context});
    if (call(rt, ctx, guest::strcmp, {text, 0x08C9C460u}) == 0u) {
        put_unaligned(rt, buffer, unaligned_word(rt, 0x08C9C45Cu));
        give(ctx, 0x08CA0000u);
    } else {
        give(ctx, 1u);
        bool cut = false;
        if (argc != 1) {
            const u32 object = word(rt, args + 4u);
            if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9BD48u});
            if (call_virtual(rt, ctx, object, 0x3Cu, {object}) == 0u) {
                const u32 separator = call(rt, ctx, 0x08B7CA4Cu, {text, 0x08C9C48Cu});
                if (separator != 0u) {
                    const u32 length = separator - text;
                    call(rt, ctx, 0x08B7C830u, {buffer, text, length});
                    put8(rt, buffer + length, 0u);
                    cut = true;
                }
            }
        }
        if (!cut) call(rt, ctx, guest::snprintf, {buffer, 0x80u, 0x08C9C478u, text});
    }
    give_text_012(rt, ctx, frame, out, context, buffer);
}

// For count > 0: gives `out` a string object with the text for the country of the car read from `source`.
// Arguments: out holder, count, source.
void func_0883D800(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    if (count <= 0) return;
    const u32 string = frame.at(4u);
    const u32 holder = frame.at(8u);
    const u64 car = call_wide(rt, ctx, 0x0883B848u, {source});
    const u32 country = call(rt, ctx, guest::get_car_country, {static_cast<u32>(car), static_cast<u32>(car >> 32)});
    const u32 name = call(rt, ctx, 0x0892C964u, {country});
    call(rt, ctx, 0x08B85EB8u, {string, name, frame.at(1u)});
    call(rt, ctx, 0x08A6D2D4u, {holder, string});
    move_holder_012(rt, ctx, out, holder);
    const u32 text = word(rt, string);
    give(ctx, 0x08D74FD0u);
    release_string_012(rt, ctx, text, frame.at(0u));
}

// For count > 0: asks the object in `slot` (virtual +0x50) for a 64-bit value, formats it in a 0x100-byte buffer and gives
// `out` an integer object made from what 0x089301B8 reads in it. Arguments: out holder, count, object slot.
void func_0883DB94(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 slot = argument(ctx, 2);
    GuestFrame frame(ctx, 0x120u);
    if (count <= 0) return;
    const u32 holder = frame.at(0u);
    const u32 buffer = frame.at(4u);
    put8(rt, buffer, u8_at(rt, 0x08C88340u));
    call(rt, ctx, guest::memset, {frame.at(5u), 0u, 0xFFu});
    const u32 object = word(rt, slot);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9BD48u});
    const u32 low = call_virtual(rt, ctx, object, 0x50u, {object});
    const u32 high = given_high(ctx);
    call(rt, ctx, 0x0892FFE0u, {low, high, buffer, 0x100u});
    const u32 number = call(rt, ctx, 0x089301B8u, {buffer});
    call(rt, ctx, guest::new_integer_object, {holder, number});
    move_holder_012(rt, ctx, out, holder);
}

// For count > 0: gives `out` the string of the object in `slot` (virtual +0xC) without the leading literal at 0x08C9C4A8, if it
// starts with it. Arguments: out holder, count, object slot.
void func_0883E058(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 slot = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    if (count <= 0) return;
    const u32 prefix = frame.at(0x10u);
    const u32 string = frame.at(0x14u);
    call(rt, ctx, 0x08B85EB8u, {prefix, 0x08C9C4A8u, frame.at(3u)});
    const u32 object = word(rt, slot);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9BD48u});
    call_virtual(rt, ctx, object, 0xCu, {string, object});
    const u32 chars = word(rt, prefix);
    const u32 length = call(rt, ctx, guest::strlen, {chars});
    if (call(rt, ctx, 0x08B8D750u, {string, chars, 0u, length}) != 0u) {
        const u32 holder = frame.at(4u);
        call(rt, ctx, 0x08A6D2D4u, {holder, string});
        move_holder_012(rt, ctx, out, holder);
        give(ctx, 0x08D70000u);
    } else {
        const u32 rest = frame.at(8u);
        const u32 holder = frame.at(0xCu);
        const u32 prefix_text = word(rt, prefix);
        const u32 string_text = word(rt, string);
        const u32 prefix_length = word(rt, prefix_text - 0xCu);
        if (word(rt, string_text - 0xCu) < prefix_length) call(rt, ctx, 0x08B5AEDCu, {0x08C9C4B0u, 0u, prefix_length});
        call(rt, ctx, 0x08B8D96Cu, {rest, string, prefix_length, 0xFFFFFFFFu});
        call(rt, ctx, 0x08A6D2D4u, {holder, rest});
        move_holder_012(rt, ctx, out, holder);
        const u32 rest_text = word(rt, rest);
        give(ctx, 0x08D70000u);
        release_string_012(rt, ctx, rest_text, frame.at(2u));
    }
    release_string_012(rt, ctx, word(rt, string), frame.at(1u));
    release_string_012(rt, ctx, word(rt, prefix), frame.at(0u));
}

// For count > 0: gives `out` the string of args[0] (virtual +0xC) with the literal at 0x08C9C4A8 put in front, unless it already
// starts with it. Arguments: out holder, count, args.
void func_0883E228(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 args = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    if (count <= 0) return;
    const u32 prefix = frame.at(0x10u);
    const u32 string = frame.at(0x14u);
    call(rt, ctx, 0x08B85EB8u, {prefix, 0x08C9C4A8u, frame.at(3u)});
    const u32 object = word(rt, args);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9BD48u});
    call_virtual(rt, ctx, object, 0xCu, {string, object});
    const u32 chars = word(rt, prefix);
    const u32 length = call(rt, ctx, guest::strlen, {chars});
    if (call(rt, ctx, 0x08B8D750u, {string, chars, 0u, length}) == 0u) {
        const u32 holder = frame.at(4u);
        call(rt, ctx, 0x08A6D2D4u, {holder, string});
        move_holder_012(rt, ctx, out, holder);
        give(ctx, 0x08D70000u);
    } else {
        const u32 joined = frame.at(8u);
        const u32 holder = frame.at(0xCu);
        call(rt, ctx, 0x08B89124u, {joined, prefix, string});
        call(rt, ctx, 0x08A6D2D4u, {holder, joined});
        move_holder_012(rt, ctx, out, holder);
        const u32 joined_text = word(rt, joined);
        give(ctx, 0x08D70000u);
        release_string_012(rt, ctx, joined_text, frame.at(2u));
    }
    release_string_012(rt, ctx, word(rt, string), frame.at(1u));
    release_string_012(rt, ctx, word(rt, prefix), frame.at(0u));
}

} // namespace st_0883BFE8
} // namespace gt::game

GT_DECOMP(0x0883BFE8u, gt::game::st_0883BFE8::func_0883BFE8, gt::ReturnKind::Word);
GT_DECOMP(0x0883C4B4u, gt::game::st_0883BFE8::func_0883C4B4, gt::ReturnKind::Word);
GT_DECOMP(0x0883C7ECu, gt::game::st_0883BFE8::func_0883C7EC, gt::ReturnKind::Word);
GT_DECOMP(0x0883CB34u, gt::game::st_0883BFE8::func_0883CB34, gt::ReturnKind::Word);
GT_DECOMP(0x0883D494u, gt::game::st_0883BFE8::func_0883D494, gt::ReturnKind::Word);
GT_DECOMP(0x0883D800u, gt::game::st_0883BFE8::func_0883D800, gt::ReturnKind::Word);
GT_DECOMP(0x0883DB94u, gt::game::st_0883BFE8::func_0883DB94, gt::ReturnKind::Word);
GT_DECOMP(0x0883E058u, gt::game::st_0883BFE8::func_0883E058, gt::ReturnKind::Word);
GT_DECOMP(0x0883E228u, gt::game::st_0883BFE8::func_0883E228, gt::ReturnKind::Word);
