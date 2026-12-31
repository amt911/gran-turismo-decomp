// Structured rewrites of functions from 08A8FA4C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A8FA4C {

using namespace gt::game::structured;

namespace {

// Releases the string reference whose characters are at `data` (its header is 12 bytes below, the shared empty one
// 0x08D74FD0 is never released): 0x08B60804(data - 4, -1) says whether it was the last reference, then 0x08B8542C frees it.
static void release_string_r128(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    if (data - 0xCu == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {data - 0xCu, scratch});
}

} // namespace

} // namespace st_08A8FA4C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A8FA4C;

// out = a0 (holder), arg = a1: builds a filter object from arg, and when 0x08A69530 accepts the frame's string and the
// object matches class 0x08A98330, resets `out` to a copy and returns 1; otherwise 0.
GT_FUNCTION(0x08A9FE54u, get_array_global_by_name, Word, (Game &game, u32 out, u32 arg)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, result_holder, 0xCu);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&result_holder), arg, frame.at(1u));
    const u32 accepted = forward_to_global_object(game, &result_holder);
    release_string_r128(game.rt, game.ctx, result_holder, frame.at(0u));
    if (accepted == 0u) {
        return 0u;
    }
    GT_LOCAL(u32, filter, 0x10u);
    GT_LOCAL(Object_0881E0AC_3, match, 0x14u);
    acquire_initialized_instance(game, address_of(filter));
    Holder_make_empty(game, address_of(match));
    const u32 object = filter;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A9FE54_entry> entry = get_third_member_after_lock_2(game, object);
    const u32 item = entry->f0;
    if (item == 0u) gt_core_null_object_check(game);
    GT_LOCAL(Object_08A69B3C, temporary, 8u);
    Symbol_from_text(game, &temporary, arg);
    lookup_named_value_by_key(game, item, address_of(match), address_of(temporary));
    Symbol_release(game, &temporary.symbol);
    const u32 matched = match.f0;
    u32 result = 0u;
    if (matched != 0u) {
        const u32 type = hArray_the_class(game);
        if (gt_game_isInstanceOf(game, matched, type) != 0u) {
            GT_LOCAL(u32, copy, 4u);
            hArray_holder_from(game, &copy, &match);
            const u32 value = copy;
            if (out != address_of(copy)) gt_core_holder_reset(game, out, value);
            gt_core_holder_destroy(game, &copy);
            result = 1u;
        }
    }
    gt_core_holder_destroy(game, &match.f0);
    gt_core_holder_destroy(game, &filter);
    return result;
}

// self = a0, out = a1: below version 0xE forwards to 0x08C313B4(self->+4, out); from 0xE on builds a string of
// 0x08A71C1C(self->+4) bytes with 0x08AA95E8, passes it to 0x08B855E0(out, &string) and releases it.
GT_FUNCTION(0x08AA99DCu, func_08AA99DC, Void, (Game &game, Ptr<Object_08AA95E8_1> self, Ptr<u32> out)) {
    GT_FRAME(0x30u);
    const u32 version = self->version;
    const Ptr<Object_08A71B00> object = self->f4;
    if (version < 0xEu) {
        if (object == 0u) gt_core_null_object_check(game);
        func_08C313B4(game, object, pointer_cast<Object_08AA1F40_1>(out));
        return;
    }
    if (object == 0u) gt_core_null_object_check(game);
    const u32 length = read_variable_length_number(game, object);
    GT_LOCAL(u32, string, 4u);
    get_string_at_index(game, address_of(string), self, length);
    String_assign(game, out, &string);
    const u32 data = string;
    release_string_r128(game.rt, game.ctx, data, frame.at(0u));
}

} // namespace gt::game
