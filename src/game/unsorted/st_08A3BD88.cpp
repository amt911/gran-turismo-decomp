// Structured rewrites of functions from 08A3BD88 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CAD.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/08A3.hpp"
#include "gt/types/08A4.hpp"
#include "gt/types/08B2.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A3BD88 {

using namespace gt::game::structured;

namespace {

// Drops the reference that the string cell at `slot` holds: the text's count sits 4 bytes before the characters and its
// block 0xC before them. The shared empty string is left alone.
static void release_text_090(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 flag) {
    const u32 text = word(rt, slot);
    const u32 block = text - 0xCu;
    if (block == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {block, flag});
    }
}

} // namespace

} // namespace st_08A3BD88
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A3BD88;

// Runs 0x08A3A73C on the object that 0x08A3A9D0 finds for `context` (a1), with the string of the first of `argc` (a2)
// script arguments at `args` (a3), or with a default string when there are none.
GT_FUNCTION(0x08A3BD88u, MMusic_load, Word, (Game &game, u32, u32 context, s32 argc, Ptr<Object_08A3BD88_3> args)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, holder, 4u);
    mMusic_holder_from(game, &holder, context);
    Ptr<mMusic> object = holder;
    if (argc <= 0) {
        if (object == 0u) gt_core_null_object_check(game);
        replace_source(game, object, text_08CAD66C, 0u);
    } else {
        const u32 value = args->f0;
        if (value == 0u) gt_core_null_object_check(game);
        const u32 text = frame.at(8u);
        call_virtual(game, value, 0xCu, {text, value});
        object = holder;
        if (object == 0u) gt_core_null_object_check(game);
        replace_source(game, object, word(game, text), 0u);
        release_text_090(game.rt, game.ctx, text, frame.at(0u));
    }
    return gt_core_holder_destroy(game, &holder);
}

// Passes a named value on to the current object: `tag` (a2, 1..4) says how many of the script objects in `payload`
// (a3: name, kind, byte, float) override the object's own kind, byte and float; a1 goes to 0x08A3A9D0.
GT_FUNCTION(0x08A3C6B8u, MMusic_playex, Void, (Game &game, u32, u32 context, u32 tag, Ptr<Object_08A3C6B8_3> payload)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, holder, 0xCu);
    GT_LOCAL(u32, name, 8u);
    name = &g_empty_string_table;  // the empty string
    mMusic_holder_from(game, &holder, context);

    Ptr<Object_08A3A310> object = holder;
    const Ptr<Object_08A3A310> first = object;
    if (object == 0u) {
        gt_core_null_object_check(game);
        object = holder;
    }
    u32 kind = func_08A3A310(game, first);
    const Ptr<Object_08A3A310> second = object;
    if (object == 0u) {
        gt_core_null_object_check(game);
        object = holder;
    }
    u32 byte_value = func_08A3A318(game, second);
    if (object == 0u) {
        gt_core_null_object_check(game);
        object = holder;
    }
    float value = func_08A3A320(game, object);

    if (tag == 1u || tag == 2u || tag == 3u || tag == 4u) {
        if (tag == 4u) {
            const Ptr<Object_08A3C6B8_source> source = payload->fC;
            if (source == 0u) gt_core_null_object_check(game);
            const Ptr<Object_08A3C6B8_table> table = source->table;
            const u32 method = table->method;
            low_word_before(game, method);
            value = call_pointer(game, method, {source}).f0;
        }
        if (tag == 3u || tag == 4u) {
            const u32 source = payload->f8;
            if (source == 0u) gt_core_null_object_check(game);
            byte_value = call_virtual(game, source, 0x30u, {source}).v0 & 0xFFu;
        }
        if (tag != 1u) {
            const u32 source = payload->f4;
            if (source == 0u) gt_core_null_object_check(game);
            kind = call_virtual(game, source, 0x3Cu, {source}).v0;
        }
        const u32 member = payload->f0;
        if (member == 0u) gt_core_null_object_check(game);
        GT_LOCAL(u32, text, 4u);
        call_virtual(game, member, 0xCu, {address_of(text), member});
        String_assign(game, &name, &text);
        release_text_090(game.rt, game.ctx, address_of(text), frame.at(1u));
        const Ptr<mMusic> target = holder;
        if (target == 0u) gt_core_null_object_check(game);
        start_playback_with_params(game, target, name, kind, byte_value, value);
    }
    gt_core_holder_destroy(game, &holder);
    release_text_090(game.rt, game.ctx, address_of(name), frame.at(0u));
}

// Stores in the holder `out` (a0) an object made from a string that 0x08B496C0 looks up; with `argc` (a1) of 2 or more
// the key is what virtual +0x3C of the script argument at `args` (a2) returns, otherwise 0.
GT_FUNCTION(0x08A3D494u, MLocale_getOrdinalSuffix, Void, (Game &game, u32 out, s32 argc, Ptr<Object_08A3D494_2> args)) {
    GT_FRAME(0x30u);
    u32 key = 0u;
    if (argc >= 2) {
        const u32 value = args->ordinal;
        if (value == 0u) gt_core_null_object_check(game);
        key = call_virtual(game, value, 0x3Cu, {value, 0u}).v0;
    }
    const u32 found = get_ordinal_suffix(game, g_language_setting->language_index, key);
    GT_LOCAL(Object_08B85EB8, text, 4u);
    GT_LOCAL(u32, result, 8u);
    String_from_text(game, &text, found, frame.at(1u));
    StringObject_make(game, &result, pointer_cast<u32>(&text));
    if (out != address_of(result)) gt_core_holder_reset(game, out, result);
    gt_core_holder_destroy(game, &result);
    release_text_090(game.rt, game.ctx, address_of(text), frame.at(0u));
}

// With `argc` (a2) above 0: turns the string of the script argument at `args` (a3) into an object through 0x08A3D8B0
// (with a1) and 0x08A3D720, and stores it in the holder `out` (a0).
GT_FUNCTION(0x08A3E250u, MGpb_get, Void, (Game &game, u32 out, u32 context, s32 argc, Ptr<Object_08A3E250_3> args)) {
    GT_FRAME(0x30u);
    if (argc <= 0) return;
    const u32 value = args->f0;
    if (value == 0u) gt_core_null_object_check(game);
    const u32 text = frame.at(0xCu);
    call_virtual(game, value, 0xCu, {text, value});
    GT_LOCAL(u32, holder, 4u);
    mGpb_holder_from(game, &holder, context);
    const Ptr<Object_08A3E250_object> object = holder;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 field_14 = object->f14;
    GT_LOCAL(u32, result, 8u);
    load_blob_by_key(game, address_of(result), field_14, word(game, text));
    if (out != address_of(result)) gt_core_holder_reset(game, out, result);
    gt_core_holder_destroy(game, &result);
    gt_core_holder_destroy(game, &holder);
    release_text_090(game.rt, game.ctx, text, frame.at(0u));
}

// Looks up the resource of the record that `record_slot` (a1) points to, keeps it at object+0x14 (a0) and sets the
// string at object+0x108 to the record's name, or to a fixed one when nothing was found.
GT_FUNCTION(0x08A4094Cu, set_resource_from_record, Void, (Game &game, Ptr<Object_08A3EC10> object, Ptr<Object_08A4094C_1> record_slot)) {
    GT_FRAME(0x30u);
    Ptr<Object_08A6BFFC> record = record_slot->record;
    if (record == 0u) gt_core_null_object_check(game);
    const u32 key = func_08A6BFFC(game, record);
    const u32 found = find_value_in_chain(game, key);
    object->resource_id = found;
    if (found != 0u) {
        record = record_slot->record;
        if (record == 0u) gt_core_null_object_check(game);
        GT_LOCAL(u32, text, 4u);
        call_virtual(game, record, 0xCu, {address_of(text), record});
        String_assign(game, address_of(object->string), &text);
        release_text_090(game.rt, game.ctx, address_of(text), frame.at(0u));
    } else {
        String_assign(game, address_of(object->string), &g_gameport_string);
    }
    refresh_input_state(game, object);
}

// With `argc` (a2) above 0: stores in the holder `out` (a0) an integer object made from what 0x08A40F7C answers for the
// string of the script argument at `args` (a3).
GT_FUNCTION(0x08A41BA8u, MDomNode_hasAttribute, Void, (Game &game, u32 out, u32 source, s32 argc, Ptr<Object_08A41BA8_3> args)) {
    GT_FRAME(0x30u);
    if (argc <= 0) return;
    GT_LOCAL(u32, current, 8u);
    mDomNode_holder_from(game, &current, source);
    const Ptr<Object_08A40F7C> object = current;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = args->f0;
    if (value == 0u) gt_core_null_object_check(game);
    GT_LOCAL(Object_08A40F7C_1, text, 4u);
    call_virtual(game, value, 0xCu, {address_of(text), value});
    GT_LOCAL(u32, result, 0xCu);
    const u32 number = has_attribute(game, object, &text);
    adhoc_new_integer_object(game, address_of(result), number);
    if (out != address_of(result)) gt_core_holder_reset(game, out, result);
    gt_core_holder_destroy(game, &result);
    release_text_090(game.rt, game.ctx, address_of(text), frame.at(0u));
    gt_core_holder_destroy(game, &current);
}

// Stores in the holder `out` (a0) an object made from the string that 0x08B88F44 reads from the current object's +0x44.
GT_FUNCTION(0x08A41F4Cu, mDomNode_value, Word, (Game &game, u32 out, u32 source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, current, 4u);
    mDomNode_holder_from(game, &current, source);
    const Ptr<Object_08A41F4C_object> object = current;
    if (object == 0u) gt_core_null_object_check(game);
    GT_LOCAL(Object_08B88F44, text, 8u);
    GT_LOCAL(u32, result, 0xCu);
    String_copy(game, &text, address_of(object->f44));
    StringObject_make(game, &result, pointer_cast<u32>(&text));
    if (out != address_of(result)) gt_core_holder_reset(game, out, result);
    gt_core_holder_destroy(game, &result);
    release_text_090(game.rt, game.ctx, address_of(text), frame.at(0u));
    return gt_core_holder_destroy(game, &current);
}

// With `argc` (a2) above 0: stores in the holder `out` (a0) an object made from the string that 0x08A425E4 builds for
// the string of the script argument at `args` (a3).
GT_FUNCTION(0x08A42E10u, MDomNode_dump, Void, (Game &game, u32 out, u32 source, s32 argc, Ptr<Object_08A42E10_3> args)) {
    GT_FRAME(0x40u);
    if (argc <= 0) return;
    GT_LOCAL(u32, current, 8u);
    mDomNode_holder_from(game, &current, source);
    const Ptr<Object_08A40FB0_1> object = current;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = args->f0;
    if (value == 0u) gt_core_null_object_check(game);
    GT_LOCAL(u32, key, 4u);
    call_virtual(game, value, 0xCu, {address_of(key), value});
    GT_LOCAL(u32, text, 0xCu);
    GT_LOCAL(u32, result, 0x10u);
    serialize_to_xml(game, &text, object, &key, 0u);
    StringObject_make(game, &result, &text);
    if (out != address_of(result)) gt_core_holder_reset(game, out, result);
    gt_core_holder_destroy(game, &result);
      // the upper half of the empty string's address
    release_text_090(game.rt, game.ctx, address_of(text), frame.at(1u));
    release_text_090(game.rt, game.ctx, address_of(key), frame.at(0u));
    gt_core_holder_destroy(game, &current);
}

// With `argc` (a1) above 0: asks 0x08B2A594 about the first script argument of `args` (a2) with a number (the second
// argument, or 0x3039) and, when it succeeds, stores the object built by 0x08A44D9C in the holder `out` (a0).
GT_FUNCTION(0x08A4412Cu, MCipher_encrypt, Void, (Game &game, u32 out, s32 argc, Ptr<Object_08A4412C_2> args)) {
    GT_FRAME(0x40u);
    if (argc <= 0) return;
    u32 value = args->f0;
    if (value == 0u) gt_core_null_object_check(game);
    const Ptr<u8> field_DC = call_virtual(game, value, 0xDCu, {value, 0u}).v0;
    value = args->f0;
    if (value == 0u) gt_core_null_object_check(game);
    const u32 field_D8 = call_virtual(game, value, 0xD8u, {value}).v0;
    const u32 converted = func_08B2A3B8(game, field_D8);
    const Ptr<Object_08B2A438> block = allocate_with_retry(game, converted);
    u32 number = 0x3039u;
    if (argc >= 2) {
        const u32 second = args->f4;
        if (second == 0u) gt_core_null_object_check(game);
        number = call_virtual(game, second, 0x3Cu, {second}).v0;
    }
    if (copy_and_mix_data(game, block, converted, field_DC, field_D8, number) == 0u) return;
    GT_LOCAL(u32, result, 0u);
    create_blob_holder_2(game, &result, pointer_cast<Object_0880D054_2>(block), converted, 1u);
    if (out != address_of(result)) gt_core_holder_reset(game, out, result);
    gt_core_holder_destroy(game, &result);
}

} // namespace gt::game
