// Structured rewrites of functions from 0883BFE8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C88.hpp"
#include "gt/globals/08C9C.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/types/0883.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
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
    if (header == &g_empty_string_sentinel) return;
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
    give(ctx, &g_empty_string_sentinel);
    release_string_012(rt, ctx, text, frame.at(0u));
    call(rt, ctx, 0x08932448u, {context});
}

} // namespace

} // namespace st_0883BFE8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0883BFE8;

// For mode >= 2: sets up a context from `source`, draws it with the object at source+4 (virtual +0x3C) in its own colour made
// opaque, over a record of four 1.0f and -1, and gives the result to `out`. Arguments: out holder, mode, source.
GT_FUNCTION(0x0883C4B4u, MSpecDB_getCarColorRGB, Void, (Game &game, u32 out, s32 mode, Ptr<Object_0883C4B4_2> source)) {
    GT_FRAME(0x1D0u);
    if (mode < 2) return;
    GT_LOCAL(u32, holder, 0u);
    const u32 record = frame.at(0x10u);
    GT_LOCAL(Object_0892C9F0, context, 0x30u);
    open_context_012(game.rt, game.ctx, address_of(context), source);
    const u32 object = source->f4;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 answer = call_virtual(game, object, 0x3Cu, {object}).v0;
    set_color_index(game, &context, answer);
    const u32 colour = get_selected_color_rgb(game, pointer_cast<Object_08935F44>(&context)) | 0xFF000000u;
    put_float(game, record, 1.0f);
    put(game, record + 0x10u, 0xFFFFFFFFu);
    put_float(game, record + 0xCu, 1.0f);
    put_float(game, record + 8u, 1.0f);
    put_float(game, record + 4u, 1.0f);
    func_089641DC(game, record, colour);
    mColorObject_new_object_for_2(game, &holder, record);
    move_holder_012(game.rt, game.ctx, out, address_of(holder));
    func_08932448(game);
}

// For argc > 0: writes a text for the value in args[0] and gives it to `out`: with the unit of power when argc is 1 or the
// virtual +0x3C of args[1] answers non-zero, without it otherwise. Arguments: out holder, argc, args.
GT_FUNCTION(0x0883C7ECu, MSpecDB_getCarCatalogPs, Void, (Game &game, u32 out, s32 argc, Ptr<Object_0883C7EC_2> args)) {
    Frame frame(game, 0x230u);
    if (argc <= 0) return;
    const u32 context = frame.at(0x90u);
    const u32 buffer = frame.at(0xCu);
    open_context_012(game.rt, game.ctx, context, args);
    const u32 value = get_catalog_power(game, context);
    if (value == 0u) {
        const u32 second = g_08C9C461;
        const u32 first = g_car_catalog_ps_text;
        put8(game, buffer + 1u, second);
        put8(game, buffer, first);
    } else {
        bool with_unit = true;
        if (argc != 1) {
            const u32 object = args->f4;
            if (object == 0u) gt_core_null_object_check(game);
            with_unit = call_virtual(game, object, 0x3Cu, {object}).v0 != 0u;
        }
        if (with_unit) {
            const u32 unit = UnitSystem_get_unit_of_power(game, pointer_cast<Object_08B48C30>(&g_unit_system));
            gt_libc_snprintf(game, buffer, 0x80u, text_08C9C464, value, unit);
        } else {
            gt_libc_snprintf(game, buffer, 0x80u, text_08C9C46C, value);
        }
    }
    give_text_012(game.rt, game.ctx, frame, out, context, buffer);
}

// For argc > 0: writes a text for the value in args[0] and gives it to `out`, appending the unit of torque when argc is not 1
// and the virtual +0x3C of args[1] answers 1. Arguments: out holder, argc, args.
GT_FUNCTION(0x0883CB34u, MSpecDB_getCarCatalogTq, Void, (Game &game, u32 out, s32 argc, Ptr<Object_0883CB34_2> args)) {
    Frame frame(game, 0x230u);
    if (argc <= 0) return;
    const u32 context = frame.at(0x90u);
    const u32 buffer = frame.at(0xCu);
    open_context_012(game.rt, game.ctx, context, args);
    const u32 value = get_catalog_torque(game, context);
    if (value == 0u) {
        put_unaligned(game, buffer, unaligned_word(game, table_car_spec_defaults));
    } else {
        format_decimal_number_32(game, value, 0u, 2u, buffer, 0x80u);
        if (argc != 1) {
            const u32 object = args->f4;
            if (object == 0u) gt_core_null_object_check(game);
            if (call_virtual(game, object, 0x3Cu, {object}).v0 == 1u) {
                const u32 unit = UnitSystem_get_unit_of_torque(game, pointer_cast<Object_08B48CB8>(&g_unit_system));
                gt_libc_snprintf(game, buffer, 0x80u, text_08C9C470, buffer, unit);
            }
        }
    }
    give_text_012(game.rt, game.ctx, frame, out, context, buffer);
}

// For argc > 0: gives `out` the text of the value in args[0]; when the virtual +0x3C of args[1] answers zero, the text is cut
// before the separator at 0x08C9C48C. Arguments: out holder, argc, args.
GT_FUNCTION(0x0883D494u, MSpecDB_getCarCatalogDisplacement, Void, (Game &game, u32 out, s32 argc, Ptr<Object_0883D494_2> args)) {
    Frame frame(game, 0x230u);
    if (argc <= 0) return;
    const u32 context = frame.at(0x90u);
    const u32 buffer = frame.at(0xCu);
    open_context_012(game.rt, game.ctx, context, args);
    const Ptr<u8> text = get_displacement_text(game, context);
    if (gt_libc_strcmp(game, text, &g_car_catalog_ps_text) == 0u) {
        put_unaligned(game, buffer, unaligned_word(game, table_car_spec_defaults));
    } else {
        bool cut = false;
        if (argc != 1) {
            const u32 object = args->f4;
            if (object == 0u) gt_core_null_object_check(game);
            if (call_virtual(game, object, 0x3Cu, {object}).v0 == 0u) {
                const u32 separator = find_substring(game, pointer_cast<s8>(text), pointer_cast<s8>(text_08C9C48C));
                if (separator != 0u) {
                    const u32 length = separator - text;
                    libc_strncpy(game, buffer, text, length);
                    put8(game, buffer + length, 0u);
                    cut = true;
                }
            }
        }
        if (!cut) gt_libc_snprintf(game, buffer, 0x80u, text_08C9C478, text);
    }
    give_text_012(game.rt, game.ctx, frame, out, context, buffer);
}

// For count > 0: gives `out` a string object with the text for the country of the car read from `source`.
// Arguments: out holder, count, source.
GT_FUNCTION(0x0883D800u, MSpecDB_getCarCountry, Void, (Game &game, u32 out, s32 count, u32 source)) {
    GT_FRAME(0x20u);
    if (count <= 0) return;
    GT_LOCAL(u32, string, 4u);
    GT_LOCAL(u32, holder, 8u);
    const u64 car = get_code_from_value(game, source);
    const u32 country = SpecDB_get_car_country(game, static_cast<u32>(car), static_cast<u32>(car >> 32));
    const u32 name = func_0892C964(game, country);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&string), name, frame.at(1u));
    StringObject_make(game, &holder, &string);
    move_holder_012(game.rt, game.ctx, out, address_of(holder));
    const u32 text = string;
    release_string_012(game.rt, game.ctx, text, frame.at(0u));
}

// For count > 0: asks the object in `slot` (virtual +0x50) for a 64-bit value, formats it in a 0x100-byte buffer and gives
// `out` an integer object made from what 0x089301B8 reads in it. Arguments: out holder, count, object slot.
GT_FUNCTION(0x0883DB94u, MSpecDB_getIndexByCarCode, Void, (Game &game, u32 out, s32 count, Ptr<Object_0883DB94_2> slot)) {
    GT_FRAME(0x120u);
    GT_LOCAL(u8, local_5, 5u);
    if (count <= 0) return;
    const u32 holder = frame.at(0u);
    GT_LOCAL(u8, buffer, 4u);
    buffer = g_car_code_buffer;
    gt_libc_memset(game, &local_5, 0u, 0xFFu);
    const u32 object = slot->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const GuestResult both = call_virtual(game, object, 0x50u, {object});
    const u32 low = both.v0;
    const u32 high = both.v1;
    copy_string_by_ids(game, low, high, &buffer, 0x100u);
    const u32 number = func_089301B8(game, pointer_cast<Object_08838DA8_1>(&buffer));
    adhoc_new_integer_object(game, holder, number);
    move_holder_012(game.rt, game.ctx, out, holder);
}

// For count > 0: gives `out` the string of the object in `slot` (virtual +0xC) without the leading literal at 0x08C9C4A8, if it
// starts with it. Arguments: out holder, count, object slot.
GT_FUNCTION(0x0883E058u, MSpecDB_TunerCodeToLabel, Void, (Game &game, u32 out, s32 count, Ptr<Object_0883E058_2> slot)) {
    GT_FRAME(0x30u);
    if (count <= 0) return;
    const u32 prefix = frame.at(0x10u);
    GT_LOCAL(Object_08B8D750, string, 0x14u);
    String_from_text(game, prefix, text_08C9C4A8, frame.at(3u));
    const u32 object = slot->f0;
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0xCu, {address_of(string), object});
    const u32 chars = word(game, prefix);
    const u32 length = gt_libc_strlen(game, chars);
    if (find_substring_2(game, &string, chars, 0u, length) != 0u) {
        GT_LOCAL(u32, holder, 4u);
        StringObject_make(game, &holder, &string.f0);
        move_holder_012(game.rt, game.ctx, out, address_of(holder));
    } else {
        GT_LOCAL(Object_08B8D96C, rest, 8u);
        GT_LOCAL(u32, holder, 0xCu);
        const u32 prefix_text = word(game, prefix);
        const u32 string_text = string.f0;
        const u32 prefix_length = word(game, prefix_text - 0xCu);
        if (word(game, string_text - 0xCu) < prefix_length) func_08B5AEDC(game, text_08C9C4B0);
        construct_substring(game, &rest, pointer_cast<Object_08B8D8B4_1>(&string), prefix_length, 0xFFFFFFFFu);
        StringObject_make(game, &holder, &rest.string_data);
        move_holder_012(game.rt, game.ctx, out, address_of(holder));
        const u32 rest_text = rest.string_data;
        release_string_012(game.rt, game.ctx, rest_text, frame.at(2u));
    }
    release_string_012(game.rt, game.ctx, string.f0, frame.at(1u));
    release_string_012(game.rt, game.ctx, word(game, prefix), frame.at(0u));
}

// For count > 0: gives `out` the string of args[0] (virtual +0xC) with the literal at 0x08C9C4A8 put in front, unless it already
// starts with it. Arguments: out holder, count, args.
GT_FUNCTION(0x0883E228u, MSpecDB_TunerLabelToCode, Void, (Game &game, u32 out, s32 count, Ptr<Object_0883E228_2> args)) {
    GT_FRAME(0x40u);
    if (count <= 0) return;
    GT_LOCAL(u32, prefix, 0x10u);
    GT_LOCAL(Object_08B8D750, string, 0x14u);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&prefix), text_08C9C4A8, frame.at(3u));
    const u32 object = args->f0;
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0xCu, {address_of(string), object});
    const u32 chars = prefix;
    const u32 length = gt_libc_strlen(game, chars);
    if (find_substring_2(game, &string, chars, 0u, length) == 0u) {
        GT_LOCAL(u32, holder, 4u);
        StringObject_make(game, &holder, &string.f0);
        move_holder_012(game.rt, game.ctx, out, address_of(holder));
    } else {
        GT_LOCAL(u32, joined, 8u);
        GT_LOCAL(u32, holder, 0xCu);
        concatenate_strings(game, address_of(joined), &prefix, &string.f0);
        StringObject_make(game, &holder, &joined);
        move_holder_012(game.rt, game.ctx, out, address_of(holder));
        const u32 joined_text = joined;
        release_string_012(game.rt, game.ctx, joined_text, frame.at(2u));
    }
    release_string_012(game.rt, game.ctx, string.f0, frame.at(1u));
    release_string_012(game.rt, game.ctx, prefix, frame.at(0u));
}

} // namespace gt::game
