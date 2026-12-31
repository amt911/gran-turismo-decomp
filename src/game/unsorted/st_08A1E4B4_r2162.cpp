// Structured rewrites of functions from 08A1E4B4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D74.hpp"
#include "gt/types/08A1.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A1E4B4_r2162 {

using namespace gt::game::structured;

namespace {

// Drops one reference on the reference-counted text at `text`; the shared empty string is never counted.
// v0 is left as the original leaves it: the sentinel, or what the last callee returned.
static void release_string_r2162(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    give(ctx, &g_empty_string_sentinel);  // the sentinel compared against
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, scratch});
    }
}

} // namespace

} // namespace st_08A1E4B4_r2162
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A1E4B4_r2162;

// Script builtin (first, result holder, key, argument count, argument objects): below 4 arguments the result is the integer 0xD;
// otherwise 0x08A1CECC gets the catalog of `key` and the converted arguments (the sixth is a list of names), and result is a pair.
GT_FUNCTION(0x08A1E4B4u, run_load_request, Word, (Game &game, u32 first, u32 out, u32 key, s32 count, Ptr<Object_08A1E4B4_4> objects)) {
    GT_FRAME(0x90u);
    put(game, frame.at(0x5Cu), first);
    const u32 holder = frame.at(0x18u);
    ArrayObject_make(game, holder, 2u);
    if (count < 4) {
        GT_LOCAL(u32, status, 4u);
          // the `count < 4` test
        adhoc_new_integer_object(game, address_of(status), 0xDu);
        if (out != address_of(status)) gt_core_holder_reset(game, out, status);
        gt_core_holder_destroy(game, &status);
        return gt_core_holder_destroy(game, holder);
    }

    GT_LOCAL(u32, source_holder, 0x14u);
    mSaveDataUtilPSP_holder_from(game, &source_holder, key);
    const Ptr<Object_08A1CB14> source = source_holder;
    if (source == 0u) gt_core_null_object_check(game);
    const u32 catalog = func_08A1CB14(game, source);
    put(game, frame.at(0x54u), catalog);
    gt_core_holder_destroy(game, &source_holder);

    // The first three arguments as strings, at sp+0x1C, +0x20 and +0x24.
    for (u32 i = 0u; i < 3u; ++i) {
        const u32 object = objects->f0[i];
        if (object == 0u) gt_core_null_object_check(game);
        call_virtual(game, object, 0xCu, {frame.at(0x1Cu + i * 4u), object});
    }
    const u32 switch_object = objects->switch_object;
    if (switch_object == 0u) gt_core_null_object_check(game);
    const u32 flag = call_virtual(game, switch_object, 0x3Cu, {switch_object}).v0 != 0u ? 1u : 0u;

    // The record at sp+0x30: the three strings and two values of the fifth argument.
    const u32 record = frame.at(0x30u);
    const u32 name0 = word(game, frame.at(0x1Cu));
    u32 fifth = objects->f10;
    put(game, record, name0);
    const u32 name2 = word(game, frame.at(0x24u));
    const u32 name1 = word(game, frame.at(0x20u));
    put(game, record + 8u, name2);
    put(game, record + 4u, name1);
    put(game, frame.at(0x50u), flag);
    if (fifth == 0u) gt_core_null_object_check(game);
    const u32 value_dc = call_virtual(game, fifth, 0xDCu, {fifth, 0u}).v0;
    put(game, frame.at(0x3Cu), value_dc);
    fifth = objects->f10;
    if (fifth == 0u) gt_core_null_object_check(game);
    put(game, frame.at(0x40u), call_virtual(game, fifth, 0xD8u, {fifth}).v0);

    Ptr<Object_08A1CECC_3> names = 0u;
      // the `count == 6` test
    if (count == 6) {
        const u32 array = objects->array;
        put(game, frame.at(0x58u), objects + 0x14u);
        if (array != 0u) {
            // Copy every element's string into a block of 20-byte entries, ended by an empty one.
            const s32 length = signed_of(call_virtual(game, array, 0x7Cu, {array}).v0);
            names = static_cast<u32>(operator_new_array(game, (static_cast<u32>(length) + 1u) * 20u));
            GT_LOCAL(u32, element_holder, 0x10u);
            GT_LOCAL(u32, text_slot, 0x2Cu);
            for (s32 i = 0; i < length; ++i) {
                const u32 list = word(game, word(game, frame.at(0x58u)));
                if (list == 0u) gt_core_null_object_check(game);
                call_virtual(game, list, 0x84u, {address_of(element_holder), list, static_cast<u32>(i)});
                const u32 element = element_holder;
                if (element == 0u) gt_core_null_object_check(game);
                call_virtual(game, element, 0xCu, {address_of(text_slot), element});
                gt_core_holder_destroy(game, &element_holder);
                libc_strncpy(game, address_of(names[i].f0), text_slot, 0x14u);
                release_string_r2162(game.rt, game.ctx, text_slot, frame.at(3u));
            }
            names[length].f0 = 0u;
              // the end entry's address, as the asm leaves it in v0
        }
    }

    GT_LOCAL(u32, second_out, 0x28u);
    second_out = 0u;
    const u32 main_value = run_session_request(game, word(game, frame.at(0x54u)), word(game, frame.at(0x5Cu)), record, names, address_of(second_out), word(game, frame.at(0x50u)));
    operator_delete(game, names);

    // The result holder has a pair: the returned value and the one left at sp+0x28.
    u32 table = word(game, holder);
    u32 target = Ptr<Object_08A1E4B4_table>(table)->f14;
    GT_LOCAL(u32, first_box, 0xCu);
    adhoc_new_integer_object(game, address_of(first_box), main_value);
    if (target != address_of(first_box)) gt_core_holder_reset(game, target, first_box);
    gt_core_holder_destroy(game, &first_box);

    const u32 second = second_out;
    table = word(game, holder);
    target = Ptr<Object_08A1E4B4_table_v2>(table)->f14 + 4u;
    GT_LOCAL(u32, second_box, 8u);
    adhoc_new_integer_object(game, address_of(second_box), second);
    if (target != address_of(second_box)) gt_core_holder_reset(game, target, second_box);
    gt_core_holder_destroy(game, &second_box);

    if (out != holder) gt_core_holder_reset(game, out, word(game, holder));
    release_string_r2162(game.rt, game.ctx, word(game, frame.at(0x24u)), frame.at(2u));
    release_string_r2162(game.rt, game.ctx, word(game, frame.at(0x20u)), frame.at(1u));
    release_string_r2162(game.rt, game.ctx, word(game, frame.at(0x1Cu)), frame.at(0u));
    return gt_core_holder_destroy(game, holder);
}

} // namespace gt::game
