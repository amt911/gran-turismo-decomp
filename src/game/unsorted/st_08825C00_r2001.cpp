// Structured rewrites of functions from 08825C00 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D74.hpp"
#include "gt/types/0883.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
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
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

} // namespace st_08825C00_r2001
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08825C00_r2001;

// result (a0), count (a2), source (a3), values (t0). With a positive count reads the four float children of the
// source's array into values+0xC..+0x18 (0 for a missing fourth); otherwise creates four float holders and assigns
// them to the array's children and to result.
GT_FUNCTION(0x088362ACu, access_filter_gains, Word, (Game &game, u32 result, u32, s32 count, Ptr<Object_0881E0AC_3> source, Ptr<Object_088362AC_4> values)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, holder, 0x10u);
    if (count > 0) {
        hArray_holder_from(game, &holder, source);
        const auto read_child = [&](u32 offset) {
            const Ptr<Object_088362AC_array> array = holder;
            const Ptr<Object_088362AC_child> child = word(game, array->f14 + offset);
            if (child == 0u) gt_core_null_object_check(game);
            const u32 method = child->method_table->f54;
            low_word_before(game, method);
            return call_pointer(game, method, {child}).f0;
        };
        values->first_gain = read_child(0u);
        values->second_gain = read_child(4u);
        values->third_gain = read_child(8u);
        const Ptr<Object_088362AC_array_v2> array = holder;
        if (array == 0u) gt_core_null_object_check(game);
        const u32 first = array->f14;
        const u32 last = array->f18;
        float fourth = 0.0f;
        const bool too_short = static_cast<u32>(signed_of(last - first) >> 2) < 4u;
        if (!too_short) {
            float_before(game, 0.0f);
            fourth = read_child(0xCu);
        }
        values->fourth_gain = fourth;
        return gt_core_holder_destroy(game, &holder);
    }
    ArrayObject_make(game, &holder, 4u);
    const auto assign = [&](u32 target, Ptr<u32> temporary) {
        if (target != temporary) gt_core_holder_reset(game, target, *temporary);
        gt_core_holder_destroy(game, temporary);
    };
    const auto make = [&](u32 temporary, float value) {
        adhoc_new_float_object(game, temporary, value);
    };
    {
        const Ptr<Object_088362AC_array_v3> array = holder;
        const float value = values->first_gain;
        const u32 target = array->f14;
        make(address_of(local_C), value);
        assign(target, &local_C);
    }
    {
        const Ptr<Object_088362AC_array_v4> array = holder;
        const float value = values->second_gain;
        const u32 target = array->f14 + 4u;
        make(address_of(local_8), value);
        assign(target, &local_8);
    }
    {
        const Ptr<Object_088362AC_array_v5> array = holder;
        const float value = values->third_gain;
        const u32 target = array->f14 + 8u;
        make(address_of(local_4), value);
        assign(target, &local_4);
    }
    {
        const Ptr<Object_088362AC_array_v6> array = holder;
        const float value = values->fourth_gain;
        const u32 target = array->f14 + 0xCu;
        make(address_of(local_0), value);
        assign(target, &local_0);
    }
    if (result != address_of(holder)) gt_core_holder_reset(game, result, holder);
    return gt_core_holder_destroy(game, &holder);
}

// With a positive count, puts in `target` a new list of the car labels whose maker matches the one given by the object in `*slot`.
GT_FUNCTION(0x0883FD7Cu, MSpecDB_findCarCodeByEngineSoundID, Void, (Game &game, u32 target, s32 argument_count, Ptr<Object_0883FD7C_2> slot)) {
    GT_FRAME(0x250u);
    if (argument_count <= 0) return;
    put(game, frame.at(0x210u), target);
    const u32 scratch = frame.at(0u);
    const u32 allocator = frame.at(1u);
    GT_LOCAL(u32, name, 4u);
    GT_LOCAL(u32, item, 8u);
    GT_LOCAL(u32, list, 0xCu);
    GT_LOCAL(Object_08838DA8_1, label, 0x10u);
    const u32 record = frame.at(0x90u);
    hArray_new_object(game, &list);
    func_0893600C(game, record);
    const u32 maker_object = slot->maker;
    if (maker_object == 0u) gt_core_null_object_check(game);
    const u32 maker = call_virtual(game, maker_object, 0x3Cu, {maker_object}).v0;
    const s32 count = signed_of(SpecDB_get_car_label_count(game));
    for (s32 index = 0; index < count; ++index) {
        func_0893119C(game, static_cast<u32>(index), address_of(label), 0x80u);
        find_key_and_dispatch(game, record, &label);
        if (get_engine_sound_id(game, record) != maker) continue;
        const Ptr<Object_0883FD7C_entries> entries = list;
        if (entries == 0u) gt_core_null_object_check(game);
        String_from_text(game, pointer_cast<Object_08B85EB8>(&name), pointer_cast<u8>(&label), allocator);
        const Ptr<Object_08B8A03C> vector = address_of(entries->f14);
        StringObject_make(game, &item, &name);
        Ptr<Object_08B859C4_1> end = vector->end;
        if (end == vector->capacity) {
            insert_into_holder_vector(game, vector, entries->f14.end, &item);
        } else {
            if (end != 0u) {
                Holder_copy_3(game, end, &item);
                end = vector->end;
            }
            vector->end = end + 4u;
        }
        gt_core_holder_destroy(game, &item);
        const u32 characters = name;
          // the shared empty string's header
        release_text_r2001(game.rt, game.ctx, characters, scratch);
    }
    const u32 destination = word(game, frame.at(0x210u));
    if (destination != address_of(list)) gt_core_holder_reset(game, destination, list);
    func_08932448(game);
    gt_core_holder_destroy(game, &list);
}

} // namespace gt::game
