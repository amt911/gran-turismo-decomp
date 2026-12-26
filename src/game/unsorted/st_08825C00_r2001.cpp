// Structured rewrites of functions from 08825C00 on, in address order (each was a register-style body before; same address, same behaviour).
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
    if (header == 0x08D74FD0u) return;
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
GT_FUNCTION(0x088362ACu, func_088362AC, Word, (Game &game, u32 result, u32, s32 count, u32 source, u32 values)) {
    Frame frame(game, 0x40u);
    const u32 holder = frame.at(0x10u);
    if (count > 0) {
        func_08A98674(game, holder, source);
        const auto read_child = [&](u32 offset) {
            const u32 array = word(game, holder);
            const u32 child = word(game, word(game, array + 0x14u) + offset);
            if (child == 0u) gt_core_null_object_check(game);
            const u32 method = word(game, word(game, child) + 0x54u);
            low_word_before(game, method);
            return call_pointer(game, method, {child}).f0;
        };
        put_float(game, values + 0xCu, read_child(0u));
        put_float(game, values + 0x10u, read_child(4u));
        put_float(game, values + 0x14u, read_child(8u));
        const u32 array = word(game, holder);
        if (array == 0u) gt_core_null_object_check(game);
        const u32 first = word(game, array + 0x14u);
        const u32 last = word(game, array + 0x18u);
        float fourth = 0.0f;
        const bool too_short = static_cast<u32>(signed_of(last - first) >> 2) < 4u;
        if (!too_short) fourth = read_child(0xCu);
        put_float(game, values + 0x18u, fourth);
        return gt_core_holder_destroy(game, holder);
    }
    func_08A98C1C(game, holder, 4u);
    const auto assign = [&](u32 target, u32 temporary) {
        if (target != temporary) gt_core_holder_reset(game, target, word(game, temporary));
        gt_core_holder_destroy(game, temporary);
    };
    const auto make = [&](u32 temporary, float value) {
        adhoc_new_float_object(game, temporary, value);
    };
    {
        const u32 array = word(game, holder);
        const float value = float_at(game, values + 0xCu);
        const u32 target = word(game, array + 0x14u);
        make(frame.at(0xCu), value);
        assign(target, frame.at(0xCu));
    }
    {
        const u32 array = word(game, holder);
        const float value = float_at(game, values + 0x10u);
        const u32 target = word(game, array + 0x14u) + 4u;
        make(frame.at(0x8u), value);
        assign(target, frame.at(0x8u));
    }
    {
        const u32 array = word(game, holder);
        const float value = float_at(game, values + 0x14u);
        const u32 target = word(game, array + 0x14u) + 8u;
        make(frame.at(0x4u), value);
        assign(target, frame.at(0x4u));
    }
    {
        const u32 array = word(game, holder);
        const float value = float_at(game, values + 0x18u);
        const u32 target = word(game, array + 0x14u) + 0xCu;
        make(frame.at(0x0u), value);
        assign(target, frame.at(0x0u));
    }
    if (result != holder) gt_core_holder_reset(game, result, word(game, holder));
    return gt_core_holder_destroy(game, holder);
}

// With a positive count, puts in `target` a new list of the car labels whose maker matches the one given by the object in `*slot`.
GT_FUNCTION(0x0883FD7Cu, MSpecDB_findCarCodeByEngineSoundID, Void, (Game &game, u32 target, s32 argument_count, u32 slot)) {
    Frame frame(game, 0x250u);
    if (argument_count <= 0) return;
    put(game, frame.at(0x210u), target);
    const u32 scratch = frame.at(0u);
    const u32 allocator = frame.at(1u);
    const u32 name = frame.at(4u);
    const u32 item = frame.at(8u);
    const u32 list = frame.at(0xCu);
    const u32 label = frame.at(0x10u);
    const u32 record = frame.at(0x90u);
    func_08A98A70(game, list);
    func_0893600C(game, record);
    const u32 maker_object = word(game, slot);
    if (maker_object == 0u) gt_core_null_object_check(game);
    const u32 maker = call_virtual(game, maker_object, 0x3Cu, {maker_object}).v0;
    const s32 count = signed_of(SpecDB_get_car_label_count(game));
    for (s32 index = 0; index < count; ++index) {
        func_0893119C(game, static_cast<u32>(index), label, 0x80u);
        func_08935B88(game, record, label);
        if (func_08935C2C(game, record) != maker) continue;
        const u32 entries = word(game, list);
        if (entries == 0u) gt_core_null_object_check(game);
        func_08B85EB8(game, name, label, allocator);
        const u32 vector = entries + 0x14u;
        func_08A6D2D4(game, item, name);
        u32 end = word(game, vector + 4u);
        if (end == word(game, vector + 8u)) {
            func_08B8A03C(game, vector, word(game, entries + 0x18u), item);
        } else {
            if (end != 0u) {
                func_08A76ABC(game, end, item);
                end = word(game, vector + 4u);
            }
            put(game, vector + 4u, end + 4u);
        }
        gt_core_holder_destroy(game, item);
        const u32 characters = word(game, name);
          // the shared empty string's header
        release_text_r2001(game.rt, game.ctx, characters, scratch);
    }
    const u32 destination = word(game, frame.at(0x210u));
    if (destination != list) gt_core_holder_reset(game, destination, word(game, list));
    func_08932448(game);
    gt_core_holder_destroy(game, list);
}

} // namespace gt::game
