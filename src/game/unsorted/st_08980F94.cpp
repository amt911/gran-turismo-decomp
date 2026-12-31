// Structured rewrites of functions from 08980F94 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA3.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08980F94 {

using namespace gt::game::structured;

namespace {

// Drops one reference of the string whose characters start at `text` and frees it when none is left. The shared empty string is left alone.
static void release_string_058(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    constexpr u32 empty_string = &g_empty_string_sentinel;
    const u32 representation = text - 0xCu;
    if (representation == empty_string) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {representation, scratch});
    }
}

} // namespace

} // namespace st_08980F94
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08980F94;

// Script accessor of the float at `offset` of a record. Mode 0 wraps the field in a new float object for `result`; mode 1 writes it from
// the number object held at `source_holder`.
static u32 float_attribute_058(Game &game, u32 result, u32 object_holder, u32 mode, u32 source_holder, u32 offset) {
    GT_FRAME(0x20u);
    if (mode == 0u) {
        GT_LOCAL(u32, record_holder, 4u);
        mToolTipFace_holder_from(game, address_of(record_holder), object_holder);
        const u32 record = record_holder;
        if (record == 0u) gt_core_null_object_check(game);
        const float value = float_at(game, record + offset);
        GT_LOCAL(u32, boxed, 8u);
        adhoc_new_float_object(game, address_of(boxed), value);
        if (result != address_of(boxed)) gt_core_holder_reset(game, result, boxed);
        gt_core_holder_destroy(game, &boxed);
        return gt_core_holder_destroy(game, &record_holder);
    }
    if (mode != 1u) return 1u;
    GT_LOCAL(u32, record_holder, 0u);
    mToolTipFace_holder_from(game, address_of(record_holder), object_holder);
    const u32 record = record_holder;
    if (record == 0u) gt_core_null_object_check(game);
    const u32 source = word(game, source_holder);
    if (source == 0u) gt_core_null_object_check(game);
    const u32 method = word(game, word(game, source) + 0x54u);
    low_word_before(game, method);
    const float value = call_address(game, method, {source}).f0;
    put_float(game, record + offset, value);
    return gt_core_holder_destroy(game, &record_holder);
}

// Has `stream` deserialize one word through its virtual +8 and stores it at `offset` of `object`.
static u32 read_word_field_058(Game &game, u32 object, u32 stream, u32 offset) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, value, 4u);
    const u32 descriptor = frame.at(8u);
    const u32 table = word(game, stream);
    put(game, frame.at(0xCu), &g_empty_string_table);
    put(game, frame.at(0x10u), 0xFFFFFFFFu);
    put(game, frame.at(0x14u), address_of(value));
    put(game, descriptor, methods_08CCD978);
    call_pointer(game, word(game, table + 8u), {stream, descriptor, table});
    const u32 text = word(game, frame.at(0xCu));
    put(game, descriptor, methods_08CCD990);
    release_string_058(game.rt, game.ctx, text, frame.at(0u));
    const u32 loaded = value;
    put(game, object + offset, loaded);
    return loaded;
}

// Script accessor of a record's optional integer (flag byte +0x128, value +0x12C). Mode (a2) 0 returns it to the holder a0 (-1 when unset);
// mode 1 sets it from the object held at a3, a negative number clearing it.
GT_FUNCTION(0x08980F94u, mToolTipFace_align, Word, (Game &game, u32 result, u32 object_holder, u32 mode, Ptr<Object_08980F94_3> source_holder)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, record_holder, 8u);
    if (mode == 0u) {
        mToolTipFace_holder_from(game, address_of(record_holder), object_holder);
        Ptr<Object_08980F94_record> record = record_holder;
        if (record == 0u) gt_core_null_object_check(game);
        const u32 flag = record->f128;
        record = record_holder;
        u32 boxed;
        u32 number;
        if (flag != 0u) {
            if (record == 0u) gt_core_null_object_check(game);
            number = record->f12C;
            boxed = frame.at(4u);
        } else {
            number = 0xFFFFFFFFu;
            boxed = frame.at(0u);
        }
        adhoc_new_integer_object(game, boxed, number);
        if (result != boxed) gt_core_holder_reset(game, result, word(game, boxed));
        gt_core_holder_destroy(game, boxed);
        return gt_core_holder_destroy(game, &record_holder);
    }
    if (mode != 1u) {
        return 1u;
    }
    mToolTipFace_holder_from(game, address_of(record_holder), object_holder);
    const u32 source = source_holder->source;
    if (source == 0u) gt_core_null_object_check(game);
    const u32 number = call_virtual(game, source, 0x3Cu, {source}).v0;
    if (signed_of(number) < 0) {
        const Ptr<Object_08980F94_record_v2> record = record_holder;
        if (record == 0u) gt_core_null_object_check(game);
        record->f128 = 0u;
    } else {
        Ptr<Object_08980F94_record_v3> record = record_holder;
        if (record == 0u) gt_core_null_object_check(game);
        record->f128 = mode;
        record = record_holder;
        if (record == 0u) gt_core_null_object_check(game);
        record->f12C = number;
    }
    return gt_core_holder_destroy(game, &record_holder);
}

// Script accessor of the float at +0x1AC of a record: a2 = 0 reads it into the holder a0, a2 = 1 sets it from the object held at a3.
GT_FUNCTION(0x08981438u, mToolTipFace_current_scale_x, Word, (Game &game, u32 result, u32 receiver, u32 mode, Ptr<Object_08981438_3> source_holder)) {
    return float_attribute_058(game, result, receiver, mode, source_holder, 0x1ACu);
}

// Script accessor of the float at +0x1B0 of a record: a2 = 0 reads it into the holder a0, a2 = 1 sets it from the object held at a3.
GT_FUNCTION(0x0898152Cu, mToolTipFace_current_scale_y, Word, (Game &game, u32 result, u32 receiver, u32 mode, Ptr<Object_08981438_3> source_holder)) {
    return float_attribute_058(game, result, receiver, mode, source_holder, 0x1B0u);
}

// Script accessor of the float at +0x138 of a record: a2 = 0 reads it into the holder a0, a2 = 1 sets it from the object held at a3.
GT_FUNCTION(0x08981810u, mToolTipFace_shadow_value, Word, (Game &game, u32 result, u32 receiver, u32 mode, Ptr<Object_08981438_3> source_holder)) {
    return float_attribute_058(game, result, receiver, mode, source_holder, 0x138u);
}

// Script accessor of the float at +0x160 of a record: a2 = 0 reads it into the holder a0, a2 = 1 sets it from the object held at a3.
GT_FUNCTION(0x08981B28u, mToolTipFace_outline_value, Word, (Game &game, u32 result, u32 receiver, u32 mode, Ptr<Object_08981438_3> source_holder)) {
    return float_attribute_058(game, result, receiver, mode, source_holder, 0x160u);
}

// Script accessor computed from a record's +0xF0: a2 = 0 returns 0x089833AC of it as a float object in the holder a0; a2 = 1 only calls
// virtual +0x54 of the object held at a3.
GT_FUNCTION(0x08981E40u, mToolTipFace_line_height, Word, (Game &game, u32 result, u32 receiver, u32 mode, Ptr<Object_08981E40_3> source_holder)) {
    GT_FRAME(0x20u);
    if (mode == 0u) {
        GT_LOCAL(u32, record_holder, 4u);
        mToolTipFace_holder_from(game, address_of(record_holder), receiver);
        const Ptr<Object_08981E40_record> record = record_holder;
        if (record == 0u) gt_core_null_object_check(game);
        const float value = get_line_height(game, address_of(record->fF0));
        GT_LOCAL(u32, boxed, 8u);
        adhoc_new_float_object(game, address_of(boxed), value);
        if (result != address_of(boxed)) gt_core_holder_reset(game, result, boxed);
        gt_core_holder_destroy(game, &boxed);
        return gt_core_holder_destroy(game, &record_holder);
    }
    if (mode != 1u) return 1u;
    GT_LOCAL(u32, record_holder, 0u);
    mToolTipFace_holder_from(game, address_of(record_holder), receiver);
    const u32 record = record_holder;
    if (record == 0u) gt_core_null_object_check(game);
    const u32 source = source_holder->source;
    if (source == 0u) gt_core_null_object_check(game);
    call_virtual(game, source, 0x54u, {source});
    return gt_core_holder_destroy(game, &record_holder);
}

// Has the stream a1 deserialize one byte through its virtual +8, stores it at a0 + 0x34 and + 0x35 and sets the byte at +0xC4.
GT_FUNCTION(0x08984AFCu, MTextSetting_load_proportional, Word, (Game &game, Ptr<Object_08984AFC> object, Ptr<Object_08984AFC_1> stream)) {
    GT_FRAME(0x30u);
    const u32 value = frame.at(1u);
    const u32 descriptor = frame.at(4u);
    const Ptr<Object_08984AFC_table> table = stream->method_table;
    put(game, frame.at(8u), &g_empty_string_table);
    put(game, frame.at(0xCu), 0xFFFFFFFFu);
    put(game, frame.at(0x10u), value);
    put(game, descriptor, methods_08CCD9C0);
    call_pointer(game, table->load_method, {stream, descriptor, table});
    const u32 text = word(game, frame.at(8u));
    put(game, descriptor, methods_08CCD990);
    release_string_058(game.rt, game.ctx, text, frame.at(0u));
    const u32 loaded = u8_at(game, value);
    object->fC4 = 1u;
    object->f35 = loaded;
    object->f34 = loaded;
    return 1u;
}

// Has the stream a1 deserialize one word and stores it at a0 + 0xC8.
GT_FUNCTION(0x089857C4u, MTextSetting_load_TSTmode, Word, (Game &game, u32 object, u32 stream)) {
    return read_word_field_058(game, object, stream, 0xC8u);
}

// Has the stream a1 deserialize one word and stores it at a0 + 0xE0.
GT_FUNCTION(0x08985C60u, MTextSetting_load_REFmode, Word, (Game &game, u32 object, u32 stream)) {
    return read_word_field_058(game, object, stream, 0xE0u);
}

// Compares the string held at a1 with the object's string (built from a0 + 0x30); when equal calls the object's virtual +8 with a2 and
// returns 1, else 0.
GT_FUNCTION(0x089860D4u, Class_08CCE1A8_invoke_if_name_matches, Word, (Game &game, Ptr<Object_08970758_1> object, Ptr<Object_089860D4_1> wanted_holder, u32 extra)) {
    GT_FRAME(0x30u);
    String_copy(game, frame.at(4u), address_of(object->name));
    const Ptr<Object_08838DA8_1> wanted = wanted_holder->wanted_object;
    const Ptr<Object_08838DA8_1> current = word(game, frame.at(4u));
    const u32 wanted_length = word(game, wanted - 0xCu);
    put(game, frame.at(8u), wanted_length);
    const u32 current_length = word(game, current - 0xCu);
    const Ptr<Object_089860D4_shorter_at_> shorter_at = current_length < wanted_length ? frame.at(0xCu) : frame.at(8u);
    put(game, frame.at(0xCu), current_length);
    s32 difference = signed_of(wanted_length - current_length);
    const s32 order = signed_of(gt_libc_memcmp(game, wanted, current, shorter_at->f0));
    if (order != 0) difference = order;
    release_string_058(game.rt, game.ctx, current, frame.at(0u));
    if (difference != 0) {
        return 0u;
    }
    call_virtual(game, object, 8u, {object, extra});
    return 1u;
}

// When the string at a0 + 4 equals the one at 0x08CA3960, reads from the parser a1: two tokens, and for kind 0x101 the number's float goes
// to the address held at a0 + 0xC.
GT_FUNCTION(0x08988BB8u, Class_08CCD9F0_parse_float_if_named, Void, (Game &game, Ptr<Object_08988BB8> object, Ptr<Object_08970758_1> parser)) {
    GT_FRAME(0x40u);
    String_copy(game, frame.at(8u), address_of(object->text));
    String_from_text(game, frame.at(4u), text_08CA3960, frame.at(3u));
    Ptr<Object_08838DA8_1> name = word(game, frame.at(8u));
    const Ptr<Object_08838DA8_1> keyword = word(game, frame.at(4u));
    const u32 name_length = word(game, name - 0xCu);
    put(game, frame.at(0xCu), name_length);
    const u32 keyword_length = word(game, keyword - 0xCu);
    put(game, frame.at(0x10u), keyword_length);
    const Ptr<Object_08988BB8_shorter_at_> shorter_at = keyword_length < name_length ? frame.at(0x10u) : frame.at(0xCu);
    s32 difference = signed_of(name_length - keyword_length);
    const s32 order = signed_of(gt_libc_memcmp(game, name, keyword, shorter_at->length));
    if (order != 0) difference = order;
    release_string_058(game.rt, game.ctx, keyword, frame.at(2u));
    name = word(game, frame.at(8u));
    release_string_058(game.rt, game.ctx, name, frame.at(1u));
    if (difference != 0) return;
    const u32 token = frame.at(0x14u);
    put(game, token, &g_empty_string_table);
    read_and_store_token(game, parser, token);
    const u32 kind = read_and_store_token(game, parser, token);
    if (kind == 0x101u) {
        const Ptr<u8> text = word(game, token);
        const Ptr<float> destination = object->float_destination;
        const u64 parsed = func_08B77BF4(game, text);
        const float number = double_to_float(game, static_cast<u32>(parsed), static_cast<u32>(parsed >> 32));
        *destination = number;
    }
    skip_brace_block(game, parser, 1u);
    release_string_058(game.rt, game.ctx, word(game, token), frame.at(0u));
}

} // namespace gt::game
