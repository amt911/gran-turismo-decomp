// Structured rewrites of functions from 089E02C4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D74.hpp"
#include "gt/types/08A1.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089E02C4 {

using namespace gt::game::structured;

namespace {

// Drops one reference of the string whose characters are at `text` (header 12 bytes before); the shared empty string stays.
static void release_text_r2133(gt::game::structured::Runtime &rt, gt::game::structured::AllegrexContext &ctx,
                               gt::game::structured::u32 text, gt::game::structured::u32 scratch) {
    using namespace gt::game::structured;
    const u32 header = text - 12u;
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

} // namespace st_089E02C4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089E02C4;

// Composes a value from the field objects of `source` (a0 context, a1 output holder, a2 lookup key, a3 field count,
// t0 array of objects) and stores it in the holder; with fewer than nine fields it stores the integer 13.
GT_FUNCTION(0x08A1D910u, run_save_request, Void, (Game &game, u32 context, u32 out, u32 key, u32 fields, Ptr<Object_08A1D910_4> source)) {
    GT_FRAME(0xC0u);
    GT_LOCAL(u32, local_34, 0x34u);
    GT_LOCAL(Object_08A1D910_destination_read_field, local_38, 0x38u);
    GT_LOCAL(Object_08A1D910_destination_read_field, local_40, 0x40u);
    GT_LOCAL(Object_08A1D910_destination_read_field, local_48, 0x48u);
    GT_LOCAL(Object_08A1D910_destination_read_field, local_50, 0x50u);
    put(game, frame.at(0x8Cu), out);
    put(game, frame.at(0x88u), context);
    if (signed_of(fields) < 9) {
        GT_LOCAL(u32, fallback, 8u);
        adhoc_new_integer_object(game, address_of(fallback), 13u);
        const u32 holder = word(game, frame.at(0x8Cu));
        if (holder != address_of(fallback)) gt_core_holder_reset(game, holder, fallback);
        gt_core_holder_destroy(game, &fallback);
        return;
    }

    const u32 lookup = frame.at(0x14u);
    mSaveDataUtilPSP_holder_from(game, lookup, key);
    const Ptr<Object_08A1CB14> entry = word(game, lookup);
    if (entry == 0u) gt_core_null_object_check(game);
    const u32 catalog = func_08A1CB14(game, entry);
    put(game, frame.at(0x84u), catalog);
    gt_core_holder_destroy(game, lookup);

    // One string from each of the first six objects.
    for (u32 i = 0u; i < 6u; ++i) {
        const u32 object = source->f0[i];
        if (object == 0u) gt_core_null_object_check(game);
        call_virtual(game, object, 0xCu, {frame.at(0x18u + i * 4u), object});
    }
    GT_LOCAL(u32, title_holder, 0x30u);
    convert_to_integer_2(game, &title_holder, source + 0x18u);

    const Ptr<Object_0881B068> title = title_holder;
    for (u32 i = 0u; i < 6u; ++i) put(game, frame.at(0x58u + i * 4u), word(game, frame.at(0x18u + i * 4u)));
    if (title == 0u) gt_core_null_object_check(game);
    put(game, frame.at(0x70u), func_08A855E8(game, title));

    // The value (virtual +0xDC) and the unit (virtual +0xD8) of the field object at `offset`, stored as a pair.
    const auto read_field = [&](u32 offset, Ptr<Object_08A1D910_destination_read_field> destination) {
        u32 object = word(game, source + offset);
        if (object == 0u) gt_core_null_object_check(game);
        const u32 value = call_virtual(game, object, 0xDCu, {object, 0u}).v0;
        destination->f0 = value;
        object = word(game, source + offset);
        if (object == 0u) gt_core_null_object_check(game);
        const u32 unit = call_virtual(game, object, 0xD8u, {object}).v0;
        destination->f4 = unit;
    };
    read_field(0x1Cu, frame.at(0x74u));

    if (source->f20 != 0u) {
        const u32 holder = source->f20;
        const s32 count = signed_of(call_virtual(game, holder, 0x7Cu, {holder}).v0);
        const u32 buffer = static_cast<u32>(operator_new_array(game, (static_cast<u32>(count) + 1u) * 20u));
        put(game, frame.at(0x80u), buffer);
        if (count > 0) {
            Ptr<Object_08A1D910_cursor> cursor = word(game, frame.at(0x80u));
            GT_LOCAL(u32, scratch, 0x10u);
            for (s32 index = 0; index != count; ++index) {
                const u32 field = source->f20;
                if (field == 0u) gt_core_null_object_check(game);
                call_virtual(game, field, 0x84u, {address_of(scratch), field, static_cast<u32>(index)});
                const u32 entry = scratch;
                if (entry == 0u) gt_core_null_object_check(game);
                call_virtual(game, entry, 0xCu, {address_of(local_34), entry});
                gt_core_holder_destroy(game, &scratch);
                libc_strncpy(game, address_of(cursor->buffer), local_34, 0x14u);
                const u32 text = local_34;
                ++cursor;
                release_text_r2133(game.rt, game.ctx, text, frame.at(6u));
            }
        }
        put8(game, word(game, frame.at(0x80u)) + static_cast<u32>(count) * 20u, 0u);
    } else {
        put(game, frame.at(0x80u), 0u);
    }

    for (u32 offset = 0x38u; offset < 0x58u; offset += 4u) put(game, frame.at(offset), 0u);
    // Extra fields are filled from the highest one present down to field ten.
    const s32 total = signed_of(fields);
    if (total >= 13) read_field(0x30u, &local_50);
    if (total >= 12) read_field(0x2Cu, &local_48);
    if (total >= 11) read_field(0x28u, &local_40);
    if (total >= 10) read_field(0x24u, &local_38);

    const u32 composed = run_request_and_wait(game, word(game, frame.at(0x84u)), word(game, frame.at(0x88u)), frame.at(0x58u), pointer_cast<Object_08A1D07C_3>(&local_38), word(game, frame.at(0x80u)));
    operator_delete(game, word(game, frame.at(0x80u)));
    GT_LOCAL(u32, result, 0xCu);
    adhoc_new_integer_object(game, address_of(result), composed);
    if (word(game, frame.at(0x8Cu)) != address_of(result)) gt_core_holder_reset(game, word(game, frame.at(0x8Cu)), result);
    gt_core_holder_destroy(game, &result);
    gt_core_holder_destroy(game, &title_holder);

    // Drop the six name strings, last first.
    release_text_r2133(game.rt, game.ctx, word(game, frame.at(0x2Cu)), frame.at(5u));
    release_text_r2133(game.rt, game.ctx, word(game, frame.at(0x28u)), frame.at(4u));
    release_text_r2133(game.rt, game.ctx, word(game, frame.at(0x24u)), frame.at(3u));
    release_text_r2133(game.rt, game.ctx, word(game, frame.at(0x20u)), frame.at(2u));
    release_text_r2133(game.rt, game.ctx, word(game, frame.at(0x1Cu)), frame.at(1u));
    release_text_r2133(game.rt, game.ctx, word(game, frame.at(0x18u)), frame.at(0u));
}

} // namespace gt::game
