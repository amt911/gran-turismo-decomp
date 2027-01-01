// Structured rewrites of functions from 08A4AE9C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CAE.hpp"
#include "gt/globals/08CAF.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A4.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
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
    if (object == 0u) call(rt, ctx, guest::null_object_check, {text_08CAED38});
    return object;
}

} // namespace

} // namespace st_08A4AE9C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A4AE9C;

// When a1 > 0: takes the string of the object held by a2 (virtual +0xC), parses it into a 60-byte record (0x08B0EC60)
// and assigns to the holder a0 an integer object telling whether the record's first word is zero.
GT_FUNCTION(0x08A4AE9Cu, pdistd_Exist, Void, (Game &game, u32 output, s32 enabled, u32 holder)) {
    GT_FRAME(0xA0u);
    if (enabled <= 0) return;
    const Ptr<Object_08A4AE9C_source> source = checked_object_587(game.rt, game.ctx, holder);
    call_pointer(game, source->method_table->fC, {frame.at(8u), source});
    get_file_status(game, frame.at(0x50u), word(game, frame.at(8u)));
    for (u32 i = 0u; i < 15u; ++i) put(game, frame.at(0x10u) + i * 4u, word(game, frame.at(0x50u) + i * 4u));
    GT_LOCAL(u32, result, 4u);
    adhoc_new_integer_object(game, address_of(result), word(game, frame.at(0x10u)) == 0u ? 1u : 0u);
    if (output != address_of(result)) gt_core_holder_reset(game, output, result);
    gt_core_holder_destroy(game, &result);

    // Drop the temporary string: the shared empty one is never released.
    const u32 text = word(game, frame.at(8u));
    const u32 string = text - 0xCu;
    if (string == &g_empty_string_sentinel) return;
    if (signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0) String_free_block(game, string);
}

// When the count a1 > 0: hashes (crc32) the value of the object held by a2, according to its class, and assigns the
// result as an integer object to the holder a0.
GT_FUNCTION(0x08A4C580u, pdistd_CRC32, Void, (Game &game, u32 out, s32 count, u32 holder)) {
    GT_FRAME(0x40u);
    if (count <= 0) return;
    u32 object = checked_object_587(game.rt, game.ctx, holder);
    const u32 first_class = hInt_the_class(game);
    if (gt_game_isInstanceOf(game, object, first_class) != 0u) {
        // A 4-byte value from virtual +0x3C.
        object = checked_object_587(game.rt, game.ctx, holder);
        const u32 value = call_virtual(game, object, 0x3Cu, {object}).v0;
        put(game, frame.at(0xCu), value);
        const u32 hash = gt_game_crc32(game, 0u, frame.at(0xCu), 4u);
        GT_LOCAL(u32, result, 8u);
        adhoc_new_integer_object(game, address_of(result), hash);
        if (out != address_of(result)) gt_core_holder_reset(game, out, result);
        gt_core_holder_destroy(game, &result);
        return;
    }
    object = checked_object_587(game.rt, game.ctx, holder);
    const u32 second_class = hLong_the_class(game);
    if (gt_game_isInstanceOf(game, object, second_class) != 0u) {
        // An 8-byte value from virtual +0x40.
        object = checked_object_587(game.rt, game.ctx, holder);
        const GuestResult both = call_virtual(game, object, 0x40u, {object});
        const u32 low = both.v0;
        const u32 high = both.v1;
        put(game, frame.at(0x10u), low);
        put(game, frame.at(0x14u), high);
        const u32 hash = gt_game_crc32(game, 0u, frame.at(0x10u), 8u);
        GT_LOCAL(u32, result, 4u);
        adhoc_new_integer_object(game, address_of(result), hash);
        if (out != address_of(result)) gt_core_holder_reset(game, out, result);
        gt_core_holder_destroy(game, &result);
        return;
    }
    // Anything else: a buffer (virtual +0xDC) and its length (virtual +0xD8).
    object = checked_object_587(game.rt, game.ctx, holder);
    const Ptr<u8> data = call_virtual(game, object, 0xDCu, {object, 0u}).v0;
    object = checked_object_587(game.rt, game.ctx, holder);
    const u32 length = call_virtual(game, object, 0xD8u, {object}).v0;
    const u32 hash = gt_game_crc32(game, 0u, data, length);
    GT_LOCAL(u32, result, 0u);
    adhoc_new_integer_object(game, address_of(result), hash);
    if (out != address_of(result)) gt_core_holder_reset(game, out, result);
    gt_core_holder_destroy(game, &result);
}

// Sets up the object a0: after 0x08B2EEB8, a new 0x2C-byte member is built and kept at +0x78, then a 0x1000-byte block at +0x98.
GT_FUNCTION(0x08A4CD1Cu, initialize_font_resources, Void, (Game &game, Ptr<Object_08A4CD1C> object)) {
    GT_FRAME(0x10u);
    step_module_load(game, &g_font_module);
    const Ptr<Object_08A50400> member = static_cast<u32>(operator_new(game, 0x2Cu));
    construct_self_referential_node(game, member);
    object->font_resources = member;
    initialize_fonts(game, member);
    const u32 buffer = static_cast<u32>(operator_new_array(game, 0x1000u));
    object->buffer = buffer;
}

// Prints `text` with `value` (0x08A4E634) when the low byte of `style` is not zero, without it (0x08A4E58C) when it is;
// the low byte of `measure_only` is passed on.
GT_FUNCTION(0x08A4CFCCu, print_text_with_optional_value, Void, (Game &game, Ptr<Object_08A4CDD8> printer, u32 text, u32 value, u32 style, u32 measure_only)) {
    const u32 with_value = style & 0xFFu;
    const u32 measure_flag = measure_only & 0xFFu;
    if (with_value != 0u) {
        print_formatted_text(game, printer, text, value, measure_flag);
    } else {
        print_text(game, printer, text, measure_flag);
    }
}

// Tears down the object a0: releases what +0x98 and +0x78 hold, clears +0x78 and finishes in 0x08A50AB0.
GT_FUNCTION(0x08A4D308u, release_resources_and_unload_module, Void, (Game &game, Ptr<Object_08A4CD1C> object)) {
    {
        GT_FRAME(0x10u);
        const u32 buffer = object->buffer;
        if (buffer != 0u) operator_delete_array(game, buffer);
        release_font_resources(game, object->font_resources);
        const Ptr<Object_08A50400> member = object->font_resources;
        if (member != 0u) {
            free_subtree(game, address_of(member->resource_tree), pointer_cast<Object_08C1CC2C_1>(member->resource_tree.tree_header.parent.root));
            operator_delete(game, member);
        }
        object->font_resources = 0u;
        unload_module_2(game, &g_font_module);
    }
    func_08A50AB0(game);
}

// Destroys the singleton at 0x08CF68E8 if there is one: stops it, clears the pointer, tears it down and frees it.
GT_FUNCTION(0x08A4D37Cu, destroy_singleton, Void, (Game &game)) {
    constexpr Ptr<Object_08A4D37C_singleton> singleton = pointer_cast<Object_08A4D37C_singleton>(&g_game_global);
    u32 instance;
    {
        GT_FRAME(0x10u);
        instance = singleton->instance;
        if (instance == 0u) return;
        free_record_table(game, instance);
        instance = singleton->instance;
        singleton->instance = 0u;
        release_resources_and_unload_module(game, instance);
    }
    operator_delete(game, instance);
}

// Creates the singleton at 0x08CF68E8 unless it exists: a 0xA8-byte object, constructed, set up, then handed to 0x08A4DDB8.
GT_FUNCTION(0x08A4D508u, create_font_singleton, Void, (Game &game)) {
    constexpr Ptr<Object_08A4D508_singleton> singleton = pointer_cast<Object_08A4D508_singleton>(&g_game_global);
    u32 instance;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08A4CD1C> existing = singleton->f0;
        if (existing != 0u) return;
        const Ptr<Object_08A4CD1C> object = static_cast<u32>(operator_new(game, 0xA8u));
        reset_font_singleton_defaults(game, object);
        singleton->f0 = object;
        initialize_font_resources(game, object);
        instance = singleton->f0;
    }
    reload_texture_file(game, instance, text_08CAF14C);
}

} // namespace gt::game

