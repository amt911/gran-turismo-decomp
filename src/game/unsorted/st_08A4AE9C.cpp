// Structured rewrites of functions from 08A4AE9C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A4AE9C {

using namespace gt::game::structured;

namespace {

// Four byte channels packed into one colour word, the first in the low byte (a1, a2, a3, t0).
static u32 packed_colour_587(const AllegrexContext &ctx) {
    return (argument(ctx, 1) & 0xFFu) | ((argument(ctx, 2) & 0xFFu) << 8) | ((argument(ctx, 3) & 0xFFu) << 16) | (argument(ctx, 4) << 24);
}

// The object a smart pointer holds; the empty release-build check runs when it is null.
static u32 checked_object_587(Runtime &rt, AllegrexContext &ctx, u32 holder) {
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAED38u});
    return object;
}

} // namespace

// When a1 > 0: takes the string of the object held by a2 (virtual +0xC), parses it into a 60-byte record (0x08B0EC60)
// and assigns to the holder a0 an integer object telling whether the record's first word is zero.
void func_08A4AE9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    const s32 enabled = signed_of(argument(ctx, 1));
    const u32 holder = argument(ctx, 2);
    GuestFrame frame(ctx, 0xA0u);
    if (enabled <= 0) return;
    const u32 source = checked_object_587(rt, ctx, holder);
    call_pointer(rt, ctx, word(rt, word(rt, source) + 0xCu), {frame.at(8u), source});
    call(rt, ctx, 0x08B0EC60u, {frame.at(0x50u), word(rt, frame.at(8u))});
    for (u32 i = 0u; i < 15u; ++i) put(rt, frame.at(0x10u) + i * 4u, word(rt, frame.at(0x50u) + i * 4u));
    const u32 result = frame.at(4u);
    call(rt, ctx, guest::new_integer_object, {result, word(rt, frame.at(0x10u)) == 0u ? 1u : 0u});
    if (output != result) call(rt, ctx, guest::holder_reset, {output, word(rt, result)});
    call(rt, ctx, guest::holder_destroy, {result});

    // Drop the temporary string: the shared empty one is never released.
    const u32 text = word(rt, frame.at(8u));
    const u32 string = text - 0xCu;
    give(ctx, 0x08D74FD0u);
    if (string == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {string, frame.at(0u)});
}

// When the count a1 > 0: hashes (crc32) the value of the object held by a2, according to its class, and assigns the
// result as an integer object to the holder a0.
void func_08A4C580(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 holder = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    if (count <= 0) return;
    u32 object = checked_object_587(rt, ctx, holder);
    const u32 first_class = call(rt, ctx, 0x08A85448u);
    if (call(rt, ctx, guest::isInstanceOf, {object, first_class}) != 0u) {
        // A 4-byte value from virtual +0x3C.
        object = checked_object_587(rt, ctx, holder);
        const u32 value = call_virtual(rt, ctx, object, 0x3Cu, {object});
        put(rt, frame.at(0xCu), value);
        const u32 hash = call(rt, ctx, guest::crc32, {0u, frame.at(0xCu), 4u});
        const u32 result = frame.at(8u);
        call(rt, ctx, guest::new_integer_object, {result, hash});
        if (out != result) call(rt, ctx, guest::holder_reset, {out, word(rt, result)});
        call(rt, ctx, guest::holder_destroy, {result});
        return;
    }
    object = checked_object_587(rt, ctx, holder);
    const u32 second_class = call(rt, ctx, 0x08A82A5Cu);
    if (call(rt, ctx, guest::isInstanceOf, {object, second_class}) != 0u) {
        // An 8-byte value from virtual +0x40.
        object = checked_object_587(rt, ctx, holder);
        const u32 low = call_virtual(rt, ctx, object, 0x40u, {object});
        const u32 high = given_high(ctx);
        put(rt, frame.at(0x10u), low);
        put(rt, frame.at(0x14u), high);
        const u32 hash = call(rt, ctx, guest::crc32, {0u, frame.at(0x10u), 8u});
        const u32 result = frame.at(4u);
        call(rt, ctx, guest::new_integer_object, {result, hash});
        if (out != result) call(rt, ctx, guest::holder_reset, {out, word(rt, result)});
        call(rt, ctx, guest::holder_destroy, {result});
        return;
    }
    // Anything else: a buffer (virtual +0xDC) and its length (virtual +0xD8).
    object = checked_object_587(rt, ctx, holder);
    const u32 data = call_virtual(rt, ctx, object, 0xDCu, {object, 0u});
    object = checked_object_587(rt, ctx, holder);
    const u32 length = call_virtual(rt, ctx, object, 0xD8u, {object});
    const u32 hash = call(rt, ctx, guest::crc32, {0u, data, length});
    const u32 result = frame.at(0u);
    call(rt, ctx, guest::new_integer_object, {result, hash});
    if (out != result) call(rt, ctx, guest::holder_reset, {out, word(rt, result)});
    call(rt, ctx, guest::holder_destroy, {result});
}

// Sets up the object a0: after 0x08B2EEB8, a new 0x2C-byte member is built and kept at +0x78, then a 0x1000-byte block at +0x98.
void func_08A4CD1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B2EEB8u, {0x08CF68F0u});
    const u32 member = call(rt, ctx, 0x08B62344u, {0x2Cu});
    call(rt, ctx, 0x08A50A7Cu, {member});
    put(rt, object + 0x78u, member);
    call(rt, ctx, 0x08A50400u, {member});
    const u32 buffer = call(rt, ctx, 0x08B6461Cu, {0x1000u});
    put(rt, object + 0x98u, buffer);
}

// Stores the four channels (a1, a2, a3, t0) as the colour word at +0x44 of a0.
void func_08A4CE88(Runtime &rt, AllegrexContext &ctx) {
    put(rt, argument(ctx, 0) + 0x44u, packed_colour_587(ctx));
}

// Dispatches on the low byte of a3: non-zero goes to 0x08A4E634, zero to 0x08A4E58C; t0's low byte is passed on.
void func_08A4CFCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 wide = argument(ctx, 3) & 0xFFu;
    const u32 flag = argument(ctx, 4) & 0xFFu;
    give(ctx, wide);
    if (wide != 0u) {
        tail_call(ctx, 0x08A4E634u, {argument(ctx, 0), argument(ctx, 1), argument(ctx, 2), flag, flag});
    } else {
        tail_call(ctx, 0x08A4E58Cu, {argument(ctx, 0), argument(ctx, 1), flag, flag, flag});
    }
}

// Tears down the object a0: releases what +0x98 and +0x78 hold, clears +0x78 and finishes in 0x08A50AB0.
void func_08A4D308(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 buffer = word(rt, object + 0x98u);
        give(ctx, buffer);
        if (buffer != 0u) call(rt, ctx, 0x08B61FC0u, {buffer});
        call(rt, ctx, 0x08A5058Cu, {word(rt, object + 0x78u)});
        const u32 member = word(rt, object + 0x78u);
        if (member != 0u) {
            call(rt, ctx, 0x08C1CC2Cu, {member + 0x14u, word(rt, member + 0x1Cu)});
            call(rt, ctx, 0x08B64654u, {member});
        }
        put(rt, object + 0x78u, 0u);
        call(rt, ctx, 0x08B2EE2Cu, {0x08CF68F0u});
    }
    tail_call(ctx, 0x08A50AB0u, {object});
}

// Destroys the singleton at 0x08CF68E8 if there is one: stops it, clears the pointer, tears it down and frees it.
void func_08A4D37C(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 singleton = 0x08CF68E8u;
    u32 instance;
    {
        GuestFrame frame(ctx, 0x10u);
        instance = word(rt, singleton);
        give(ctx, instance);
        if (instance == 0u) return;
        call(rt, ctx, 0x08A4DD4Cu, {instance});
        instance = word(rt, singleton);
        put(rt, singleton, 0u);
        call(rt, ctx, 0x08A4D308u, {instance});
    }
    tail_call(ctx, 0x08B64654u, {instance});
}

// Creates the singleton at 0x08CF68E8 unless it exists: a 0xA8-byte object, constructed, set up, then handed to 0x08A4DDB8.
void func_08A4D508(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 singleton = 0x08CF68E8u;
    u32 instance;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 existing = word(rt, singleton);
        give(ctx, existing);
        if (existing != 0u) return;
        const u32 object = call(rt, ctx, 0x08B62344u, {0xA8u});
        call(rt, ctx, 0x08A4D420u, {object});
        put(rt, singleton, object);
        call(rt, ctx, 0x08A4CD1Cu, {object});
        instance = word(rt, singleton);
    }
    tail_call(ctx, 0x08A4DDB8u, {instance, 0x08CAF14Cu});
}

// Stores the four channels (a1, a2, a3, t0) as the colour word at +0x3C of a0.
void func_08A4D6C8(Runtime &rt, AllegrexContext &ctx) {
    put(rt, argument(ctx, 0) + 0x3Cu, packed_colour_587(ctx));
}

// Stores the four channels (a1, a2, a3, t0) as the colour word at +0x40 of a0.
void func_08A4D6F4(Runtime &rt, AllegrexContext &ctx) {
    put(rt, argument(ctx, 0) + 0x40u, packed_colour_587(ctx));
}

// Lays out the text a1 with the printer a0 (a2 passed on, a3 = style, t0 = measure only) and leaves the block's width at
// +0x34 and height at +0x38. Flag 0x100 of +0x58 selects aligned layout, 0x200 multiple lines.
void func_08A4D79C(Runtime &rt, AllegrexContext &ctx) {
    const u32 printer = argument(ctx, 0);
    const u32 text = argument(ctx, 1);
    const u32 third = argument(ctx, 2);
    const u32 style = argument(ctx, 3) & 0xFFu;
    const u32 measure_only = argument(ctx, 4) & 0xFFu;
    GuestFrame frame(ctx, 0x30u);
    const u32 saved_colour = word(rt, printer + 0x3Cu);
    put(rt, printer + 0x34u, 0u);
    put(rt, printer + 0x38u, 0u);
    if (measure_only == 0u) {
        call(rt, ctx, 0x08A4CF6Cu, {printer});
        call(rt, ctx, 0x08A50AB8u, {printer, word(rt, printer + 0x3Cu)});
    }
    const u32 flags = word(rt, printer + 0x58u);
    if ((flags & 0x100u) != 0u) {
        u32 lines = 1u;
        float line_count = 1.0f;
        if ((flags & 0x200u) != 0u) {
            lines = 0u;
            line_count = 0.0f;
            if (text != 0u) {
                lines = 1u;
                u32 cursor = text;
                for (s32 character = s8_at(rt, cursor++); character != 0; character = s8_at(rt, cursor++)) {
                    if (character == '\n') ++lines;
                }
                line_count = static_cast<float>(signed_of(lines));
            }
        }
        const float spacing = float_at(rt, printer + 0x68u) + 14.0f;
        const float size = float_at(rt, printer + 0x24u);
        const u32 layout = u8_at(rt, printer + 0x58u);
        const float baseline = size * 11.5f;
        const float line_height = psp_mul(spacing, size);
        const float height = psp_mul(line_height, line_count);
        put_float(rt, printer + 0x38u, height);
        if ((layout & 0xCu) != 0u) {
            const float room = float_at(rt, printer + 0x54u) - float_at(rt, printer + 0x4Cu);
            const u32 vertical = bit_field(layout, 2u, 2u);
            if (vertical == 1u) {
                put_float(rt, printer + 0x2Cu, baseline + (room - height) * 0.5f);
            } else if (vertical == 2u) {
                put_float(rt, printer + 0x2Cu, baseline + (room - height));
            }
        } else {
            put_float(rt, printer + 0x2Cu, baseline);
        }
        if ((layout & 3u) == 0u) {
            put(rt, printer + 0x28u, 0u);
            call(rt, ctx, 0x08A4CFCCu, {printer, text, third, style, measure_only}, {line_height});
            put(rt, printer + 0x34u, word(rt, printer + 0x28u));
        } else if ((flags & 0x200u) != 0u) {
            call(rt, ctx, 0x08A4D0E8u, {printer, text, third, lines, style, measure_only}, {line_height});
        } else {
            call(rt, ctx, 0x08A4CFECu, {printer, text, third, style, measure_only}, {line_height});
        }
    } else {
        const float old_y = float_at(rt, printer + 0x2Cu);
        call(rt, ctx, 0x08A4CFCCu, {printer, text, third, style, measure_only});
        if (0.0f < float_at(rt, printer + 0x28u)) call(rt, ctx, 0x08A4D764u, {printer});
        const float width = float_at(rt, printer + 0x50u) - float_at(rt, printer + 0x48u);
        const float advance = float_at(rt, printer + 0x2Cu) - old_y;
        put_float(rt, printer + 0x34u, width);
        put_float(rt, printer + 0x38u, advance);
    }
    if (measure_only == 0u) {
        call(rt, ctx, 0x08A4CF7Cu, {printer});
        put(rt, printer + 0x3Cu, saved_colour);
    }
}

} // namespace st_08A4AE9C
} // namespace gt::game

GT_DECOMP(0x08A4AE9Cu, gt::game::st_08A4AE9C::func_08A4AE9C, gt::ReturnKind::Word);
GT_DECOMP(0x08A4C580u, gt::game::st_08A4AE9C::func_08A4C580, gt::ReturnKind::Word);
GT_DECOMP(0x08A4CD1Cu, gt::game::st_08A4AE9C::func_08A4CD1C, gt::ReturnKind::Word);
GT_DECOMP(0x08A4CE88u, gt::game::st_08A4AE9C::func_08A4CE88, gt::ReturnKind::Void);
GT_DECOMP(0x08A4CFCCu, gt::game::st_08A4AE9C::func_08A4CFCC, gt::ReturnKind::Word);
GT_DECOMP(0x08A4D308u, gt::game::st_08A4AE9C::func_08A4D308, gt::ReturnKind::Word);
GT_DECOMP(0x08A4D37Cu, gt::game::st_08A4AE9C::func_08A4D37C, gt::ReturnKind::Word);
GT_DECOMP(0x08A4D508u, gt::game::st_08A4AE9C::func_08A4D508, gt::ReturnKind::Word);
GT_DECOMP(0x08A4D6C8u, gt::game::st_08A4AE9C::func_08A4D6C8, gt::ReturnKind::Void);
GT_DECOMP(0x08A4D6F4u, gt::game::st_08A4AE9C::func_08A4D6F4, gt::ReturnKind::Void);
GT_DECOMP(0x08A4D79Cu, gt::game::st_08A4AE9C::func_08A4D79C, gt::ReturnKind::Void);
