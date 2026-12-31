// Structured rewrites of functions from 08830998 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0883.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08830998 {

using namespace gt::game::structured;

namespace {

// Drops the reference a string holds (its header is 0xC bytes before the text); the shared empty string has none.
static void release_string_304(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    if (header == &g_empty_string_sentinel) {
        give(ctx, &g_empty_string_sentinel);
        return;
    }
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

} // namespace st_08830998
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08830998;

// With a positive count, stores in the holder `destination` an integer object made from the target of the context (through 0x0885EE58)
// and the value that the virtual +0x3C of the object in *source gives.
GT_FUNCTION(0x08830998u, MOrganizer_getRaceDisplayTarget, Void, (Game &game, u32 destination, u32 context, u32 count, Ptr<Object_08830998_3> source)) {
    GT_FRAME(0x30u);
    if (signed_of(count) <= 0) return;
    GT_LOCAL(u32, made_holder, 0u);
    GT_LOCAL(u32, handle_holder, 4u);
    mOrganizer_holder_from(game, &handle_holder, context);
    const Ptr<Object_0881B068> handle = handle_holder;
    if (handle == 0u) gt_core_null_object_check(game);
    const u32 inner = func_088294D0(game, handle);
    gt_core_holder_destroy(game, &handle_holder);
    const u32 target = func_0885EE58(game, inner);
    const u32 object = source->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 chosen = call_virtual(game, object, 0x3Cu, {object}).v0;
    const u32 value = func_08893684(game, target, chosen);
    adhoc_new_integer_object(game, address_of(made_holder), value);
    if (destination != address_of(made_holder)) gt_core_holder_reset(game, destination, made_holder);
    gt_core_holder_destroy(game, &made_holder);
}

// Copies the buffer that the chain of getters after source describes into a new object stored in the holder a0; with no
// buffer the holder gets the object 0x08A76AAC builds from 0x08CF6ED8.
GT_FUNCTION(0x08830A78u, MOrganizer_getCurrentGameWorld, Word, (Game &game, u32 destination, u32 source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, empty_holder, 0u);
    GT_LOCAL(u32, handle_holder, 4u);
    GT_LOCAL(u32, result_holder, 8u);
    mOrganizer_holder_from(game, &handle_holder, source);
    if (handle_holder == 0u) gt_core_null_object_check(game);
    gt_core_holder_destroy(game, &handle_holder);
    const Ptr<Object_08B0980C> root = func_08B0979C(game);
    const Ptr<Object_08830A78_record> record = func_08B0980C(game, root);
    const u32 size = func_08B089D4(game);
    const Ptr<Object_0880D054_2> buffer = allocate_with_retry(game, size);
    gt_libc_memset(game, address_of(buffer->buffer[0u]), 0u, size);
    const Ptr<u8> data = record->f0;
    if (data != 0u) {
        gt_libc_memcpy(game, buffer, data, size);
        create_blob_holder_2(game, &result_holder, buffer, size, 1u);
        if (destination != address_of(result_holder)) gt_core_holder_reset(game, destination, result_holder);
        return gt_core_holder_destroy(game, &result_holder);
    } else {
        gt_libc_free(game, buffer);
        Holder_copy_2(game, address_of(empty_holder), &g_empty_holder);
        if (destination != address_of(empty_holder)) gt_core_holder_reset(game, destination, empty_holder);
        return gt_core_holder_destroy(game, &empty_holder);
    }
}

// With a positive count, stores in the holder `destination` an integer object holding the word at +0x7C of what 0x088DF13C
// finds for the value of the context and the virtual +0x3C of the object in *source.
GT_FUNCTION(0x088313DCu, MOrganizer_getFastestLapTime, Void, (Game &game, u32 destination, u32 context, u32 count, Ptr<Object_088313DC_3> source)) {
    GT_FRAME(0x30u);
    if (signed_of(count) <= 0) return;
    GT_LOCAL(u32, made_holder, 0u);
    GT_LOCAL(u32, handle_holder, 4u);
    mOrganizer_holder_from(game, &handle_holder, context);
    const Ptr<Object_0881B068> handle = handle_holder;
    if (handle == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885EDEC> inner = func_088294D0(game, handle);
    gt_core_holder_destroy(game, &handle_holder);
    const Ptr<Object_08865F04_2> target = func_0885EDEC(game, inner);
    const u32 object = source->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 key = call_virtual(game, object, 0x3Cu, {object}).v0;
    const Ptr<Object_088313DC_entry> entry = get_entry_data(game, target, key);
    adhoc_new_integer_object(game, address_of(made_holder), entry->fastest_lap_time);
    if (destination != address_of(made_holder)) gt_core_holder_reset(game, destination, made_holder);
    gt_core_holder_destroy(game, &made_holder);
}

// Accessor of the flag byte at +0x624 of the target of `context`: with argc > 0 it is set from the virtual +0x3C of the object in
// *args, otherwise the holder `destination` gets it as an integer object (0 or 1).
GT_FUNCTION(0x08833EB8u, MOrganizer_driver_name_disp, Word, (Game &game, u32 destination, u32 context, u32 argc, Ptr<Object_08833EB8_3> args)) {
    GT_FRAME(0x30u);
    if (signed_of(argc) > 0) {
        GT_LOCAL(u32, handle_holder, 8u);
        mOrganizer_holder_from(game, &handle_holder, context);
        const Ptr<Object_0881B068> handle = handle_holder;
        if (handle == 0u) gt_core_null_object_check(game);
        const Ptr<Object_0881B068> inner = func_088294D0(game, handle);
        const Ptr<Object_08833EB8_target> target = func_0885EDF8(game, inner);
        gt_core_holder_destroy(game, &handle_holder);
        const u32 object = args->f0;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 flag = call_virtual(game, object, 0x3Cu, {object}).v0 != 0u ? 1u : 0u;
        target->f624 = flag;
        return flag;
    } else {
        GT_LOCAL(u32, made_holder, 0u);
        GT_LOCAL(u32, handle_holder, 4u);
        mOrganizer_holder_from(game, &handle_holder, context);
        const Ptr<Object_0881B068> handle = handle_holder;
        if (handle == 0u) gt_core_null_object_check(game);
        const Ptr<Object_0881B068> inner = func_088294D0(game, handle);
        const Ptr<Object_08833EB8_target_v2> target = func_0885EDF8(game, inner);
        gt_core_holder_destroy(game, &handle_holder);
        adhoc_new_integer_object(game, address_of(made_holder), target->f624 != 0u ? 1u : 0u);
        if (destination != address_of(made_holder)) gt_core_holder_reset(game, destination, made_holder);
        return gt_core_holder_destroy(game, &made_holder);
    }
}

// With a positive argc, stores in the holder `destination` a bool object made from the target of `context` (through 0x0885EDEC)
// and the value that the virtual +0x3C of the object in *args gives.
GT_FUNCTION(0x088344F4u, MOrganizer_isGettingPilotInVehicle, Void, (Game &game, u32 destination, u32 context, u32 argc, Ptr<Object_088344F4_3> args)) {
    GT_FRAME(0x30u);
    if (signed_of(argc) <= 0) return;
    GT_LOCAL(u32, made_holder, 0u);
    GT_LOCAL(u32, handle_holder, 4u);
    mOrganizer_holder_from(game, &handle_holder, context);
    const Ptr<Object_0881B068> handle = handle_holder;
    if (handle == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885EDEC> inner = func_088294D0(game, handle);
    gt_core_holder_destroy(game, &handle_holder);
    const Ptr<Object_088D6958> target = func_0885EDEC(game, inner);
    const u32 object = args->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 chosen = call_virtual(game, object, 0x3Cu, {object}).v0;
    const u32 value = get_getting_pilot_flag(game, target, chosen);
    adhoc_new_bool_object(game, address_of(made_holder), value);
    if (destination != address_of(made_holder)) gt_core_holder_reset(game, destination, made_holder);
    gt_core_holder_destroy(game, &made_holder);
}

// Runs 0x08A105B8 on the object a0, then clears its word at +0x78 if bit 0x200 of the flags at +0x60 is set.
GT_FUNCTION(0x08835300u, mRaceFadeActor_release_references_and_clear, Word, (Game &game, Ptr<mRaceFadeActor> object)) {
    GT_FRAME(0x10u);
    mActor_release_references(game, pointer_cast<Object_08A105B8>(object));
    const u32 flag = object->flags & 0x200u;
    if (flag != 0u) object->target = 0u;
    return flag;
}

// Stores in the holder a0 a new list object with one long object appended for every 64-bit id that 0x08930F8C reports
// for the target of source; ids with all bits set are skipped.
GT_FUNCTION(0x0883976Cu, MRaceSpec_getAllowedCarList, Word, (Game &game, u32 destination, u32 source)) {
    GT_FRAME(0x220u);
    GT_LOCAL(u32, item_holder, 0u);
    GT_LOCAL(u32, handle_holder, 4u);
    GT_LOCAL(u32, list_holder, 8u);
    const u32 ids = frame.at(0x10u);
    const u32 ids_end = frame.at(0x1F0u);
    mRaceSpec_holder_from(game, &handle_holder, source);
    const Ptr<Object_08838DC4> handle = handle_holder;
    if (handle == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08930F8C> key = func_08838DC4(game, handle);
    gt_core_holder_destroy(game, &handle_holder);
    hArray_new_object(game, &list_holder);
    if (can_load_entry_resource(game, key, ids) != 0u) {
        for (Ptr<Object_0883976C_id> id = ids; id != ids_end; ++id) {
            const u32 low = id->low;
            const u32 high = id->high;
            if (low == 0xFFFFFFFFu && high == 0xFFFFFFFFu) continue;
            const Ptr<Object_0883976C_list> list = list_holder;
            if (list == 0u) gt_core_null_object_check(game);
            const Ptr<Object_08B8A03C> elements = address_of(list->elements);
            adhoc_new_long_object(game, &item_holder, 0u, low, high);
            Ptr<Object_08B859C4_1> end = elements->end;
            if (end == elements->capacity) {
                insert_into_holder_vector(game, elements, end, &item_holder);
            } else {
                if (end != 0u) {
                    Holder_copy_3(game, end, &item_holder);
                    end = elements->end;
                }
                elements->end = end + 4u;
            }
            gt_core_holder_destroy(game, &item_holder);
        }
    }
    if (destination != address_of(list_holder)) gt_core_holder_reset(game, destination, list_holder);
    return gt_core_holder_destroy(game, &list_holder);
}

// Asks 0x0883B6D4 for a pair of words about count / slot and passes the first one to 0x0892C880.
GT_FUNCTION(0x0883B820u, get_maker_for_slot, Word, (Game &game, u32 count, u32 slot)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_0883B6D4_2, local_0, 0u);
    GT_LOCAL(Object_0883B6D4_3, local_4, 4u);
    get_byte_pair_by_value(game, count, slot, &local_0, &local_4);
    return func_0892C880(game, local_0.f0);
}

// With argc > 0, stores in the holder `destination` an integer object (0 or 1) telling whether the record looked up for the key of
// `args` answers 0x08932988 with a nonzero value.
GT_FUNCTION(0x0883C758u, MSpecDB_canShowCatalogPs, Void, (Game &game, u32 destination, u32 argc, u32 args)) {
    GT_FRAME(0x1A0u);
    if (signed_of(argc) <= 0) return;
    GT_LOCAL(u32, made_holder, 0u);
    GT_LOCAL(Object_0892C9F0, query, 8u);
    func_0893600C(game, &query);
    const u64 key = get_code_from_value(game, args);
    dispatch_by_lookup_key(game, address_of(query), 0u, static_cast<u32>(key), static_cast<u32>(key >> 32));
    const u32 found = get_catalog_power(game, pointer_cast<Object_08932988>(&query));
    adhoc_new_integer_object(game, address_of(made_holder), found != 0u ? 1u : 0u);
    if (destination != address_of(made_holder)) gt_core_holder_reset(game, destination, made_holder);
    gt_core_holder_destroy(game, &made_holder);
    func_08932448(game);
}

// With argc > 0, stores in the holder `destination` the object 0x08A6D2D4 builds from a text of the record looked up for the key
// of `args`.
GT_FUNCTION(0x0883D648u, MSpecDB_getCarModelCode, Void, (Game &game, u32 destination, u32 argc, u32 args)) {
    GT_FRAME(0x1B0u);
    if (signed_of(argc) <= 0) return;
    const u32 scratch = frame.at(0u);
    GT_LOCAL(u32, text, 4u);
    GT_LOCAL(u32, made_holder, 8u);
    GT_LOCAL(Object_0892C9F0, query, 0x10u);
    func_0893600C(game, &query);
    const u64 key = get_code_from_value(game, args);
    dispatch_by_lookup_key(game, address_of(query), 0u, static_cast<u32>(key), static_cast<u32>(key >> 32));
    const u32 characters = get_selected_model_code(game, &query);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&text), characters, frame.at(1u));
    StringObject_make(game, &made_holder, &text);
    if (destination != address_of(made_holder)) gt_core_holder_reset(game, destination, made_holder);
    gt_core_holder_destroy(game, &made_holder);
    release_string_304(game.rt, game.ctx, text, scratch);
    func_08932448(game);
}

// With argc >= 2, stores in the holder `destination` an integer object with what 0x08935EC4 answers, for the record of the key of
// `args`, about the value of the virtual +0x3C of the object at args+4.
GT_FUNCTION(0x0883D73Cu, MSpecDB_getCarVariationFlag, Void, (Game &game, u32 destination, u32 argc, Ptr<Object_0883D73C_2> args)) {
    GT_FRAME(0x1A0u);
    if (signed_of(argc) < 2) return;
    GT_LOCAL(u32, made_holder, 0u);
    GT_LOCAL(Object_0892C9F0, query, 8u);
    func_0893600C(game, &query);
    const u64 key = get_code_from_value(game, pointer_cast<Object_0883B848>(args));
    dispatch_by_lookup_key(game, address_of(query), 0u, static_cast<u32>(key), static_cast<u32>(key >> 32));
    const u32 object = args->f4;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 member = call_virtual(game, object, 0x3Cu, {object}).v0;
    const u32 value = find_entry_by_flag_mask(game, address_of(query), member);
    adhoc_new_integer_object(game, address_of(made_holder), value);
    if (destination != address_of(made_holder)) gt_core_holder_reset(game, destination, made_holder);
    gt_core_holder_destroy(game, &made_holder);
    func_08932448(game);
}

// With argc > 0, stores in the holder `destination` a long object read from the object in *args: from its virtual +0x50, or, when
// it is an instance of the class 0x08A6BF34 names, from the string its virtual +0xC writes (parsed by 0x08930308).
GT_FUNCTION(0x0883E9A8u, MSpecDB_getRaceCode, Void, (Game &game, u32 destination, u32 argc, Ptr<Object_0883E9A8_2> args)) {
    GT_FRAME(0x20u);
    if (signed_of(argc) <= 0) return;
    const u32 checked = args->checked;
    if (checked == 0u) gt_core_null_object_check(game);
    const u32 type = hString_the_class(game);
    const u32 matches = gt_game_isInstanceOf(game, checked, type);
    const u32 object = args->checked;
    if (object == 0u) gt_core_null_object_check(game);
    if (matches == 0u) {
        GT_LOCAL(u32, made_holder, 8u);
        const GuestResult both = call_virtual(game, object, 0x50u, {object});
        const u32 low = both.v0;
        const u32 high = both.v1;
        adhoc_new_long_object(game, &made_holder, 0u, low, high);
        if (destination != address_of(made_holder)) gt_core_holder_reset(game, destination, made_holder);
        gt_core_holder_destroy(game, &made_holder);
    } else {
        const u32 scratch = frame.at(0u);
        GT_LOCAL(u32, made_holder, 4u);
        const u32 text = frame.at(0xCu);
        call_virtual(game, object, 0xCu, {text, object});
        const u64 number = find_race_code(game, word(game, text));
        adhoc_new_long_object(game, &made_holder, 0u, static_cast<u32>(number), static_cast<u32>(number >> 32));
        if (destination != address_of(made_holder)) gt_core_holder_reset(game, destination, made_holder);
        gt_core_holder_destroy(game, &made_holder);
        release_string_304(game.rt, game.ctx, word(game, text), scratch);
    }
}

} // namespace gt::game
