// Structured rewrites of functions from 08970B80 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A2.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08970B80 {

using namespace gt::game::structured;

namespace {

// Builds the stream reader descriptor: its type, the static empty name (0x08D74FD0 + 0xC), no limit, and where the value goes.
static void make_reader_r264(Runtime &rt, u32 reader, u32 type, u32 destination) {
    put(rt, reader + 4u, &g_empty_string_table);
    put(rt, reader + 8u, 0xFFFFFFFFu);
    put(rt, reader + 0xCu, destination);
    put(rt, reader, type);
}

// Destroys a reader descriptor: drops its reference to the name unless it is the static empty string, and gives 0x08CCD990 as v0.
static void destroy_reader_r264(Runtime &rt, AllegrexContext &ctx, u32 reader, u32 scratch) {
    const u32 name = word(rt, reader + 4u);
    const u32 header = name - 0xCu;
    put(rt, reader, methods_08CCD990);
    give(ctx, methods_08CCD990);
    if (header == &g_empty_string_sentinel) return;
    const s32 uses = signed_of(call(rt, ctx, 0x08B60804u, {name - 4u, 0xFFFFFFFFu}));
    if (uses <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

} // namespace st_08970B80
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08970B80;

// (out, a1, count, holder, source, offset): opens a block from 0x08ABC2B8(source) filled by 0x08ABC608; with count > 0
// stores virtual +0x54 of *holder's object into block+offset (and notifies 0x08ABBE30 when it changed), else makes a float
// object from that slot and assigns it to `out`.
GT_FUNCTION(0x08A22CF0u, get_or_set_effect_value, Void, (Game &game, u32 out, u32, s32 count, Ptr<Object_08A22CF0_3> holder, u32 source, u32 offset)) {
    GT_FRAME(0x40u);
    put(game, frame.at(4u), 0u);
    put(game, frame.at(8u), 0u);
    put(game, frame.at(0xCu), 0u);
    put(game, frame.at(0x10u), 0u);
    put(game, frame.at(0x14u), 0u);
    const u32 handle = find_first_handler_answer(game, source);
    if (handle == 0u) return;
    const u32 block = frame.at(4u);
    if (forward_query_to_object_2(game, handle, block) == 0u) return;
    const Ptr<float> slot = block + offset;
    if (count > 0) {
        const Ptr<Object_08A22CF0_object> object = holder->f0;
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08A22CF0_table> table = object->method_table;
        const u32 method = table->method;
        low_word_before(game, table);
        const float answer = call_address(game, method, {object}).f0;
        if (answer == *slot) return;
        *slot = answer;
        forward_block_to_held_object(game, handle, block);
        return;
    }
    GT_LOCAL(u32, result, 0u);
    adhoc_new_float_object(game, address_of(result), *slot);
    if (out != address_of(result)) gt_core_holder_reset(game, out, result);
    gt_core_holder_destroy(game, &result);
}

} // namespace gt::game
