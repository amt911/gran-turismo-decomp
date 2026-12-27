// Structured rewrites of functions from 08A8FA4C on, in address order (each was a register-style body before; same address, same behaviour).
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
    if (data - 0xCu == 0x08D74FD0u) return;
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
GT_FUNCTION(0x08A9FE54u, func_08A9FE54, Word, (Game &game, u32 out, Ptr<u8> arg)) {
    Frame frame(game, 0x40u);
    const u32 result_holder = frame.at(0xCu);
    func_08B85EB8(game, result_holder, arg, frame.at(1u));
    const u32 accepted = func_08A69530(game, result_holder);
    release_string_r128(game.rt, game.ctx, word(game, result_holder), frame.at(0u));
    if (accepted == 0u) {
        return 0u;
    }
    const u32 filter = frame.at(0x10u);
    const u32 match = frame.at(0x14u);
    func_08A9DD14(game, filter);
    func_08A76AA0(game, match);
    const u32 object = word(game, filter);
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A9FE54_entry> entry = func_08A9BD30(game, object);
    const u32 item = entry->f0;
    if (item == 0u) gt_core_null_object_check(game);
    const u32 temporary = frame.at(8u);
    func_08A69B3C(game, temporary, arg);
    func_08A7BFD0(game, item, match, temporary);
    func_08A69D68(game, temporary);
    const u32 matched = word(game, match);
    u32 result = 0u;
    if (matched != 0u) {
        const u32 type = func_08A98330(game);
        if (gt_game_isInstanceOf(game, matched, type) != 0u) {
            const u32 copy = frame.at(4u);
            func_08A98674(game, copy, match);
            const u32 value = word(game, copy);
            if (out != copy) gt_core_holder_reset(game, out, value);
            gt_core_holder_destroy(game, copy);
            result = 1u;
        }
    }
    gt_core_holder_destroy(game, match);
    gt_core_holder_destroy(game, filter);
    return result;
}

// self = a0, out = a1: below version 0xE forwards to 0x08C313B4(self->+4, out); from 0xE on builds a string of
// 0x08A71C1C(self->+4) bytes with 0x08AA95E8, passes it to 0x08B855E0(out, &string) and releases it.
GT_FUNCTION(0x08AA99DCu, func_08AA99DC, Void, (Game &game, Ptr<Object_08AA95E8_1> self, Ptr<Object_08808608> out)) {
    Frame frame(game, 0x30u);
    const u32 version = self->f44;
    const Ptr<Object_08A71B00> object = self->f4;
    if (version < 0xEu) {
        if (object == 0u) gt_core_null_object_check(game);
        func_08C313B4(game, object, pointer_cast<Object_08AA1F40_1>(out));
        return;
    }
    if (object == 0u) gt_core_null_object_check(game);
    const u32 length = func_08A71C1C(game, object);
    const u32 string = frame.at(4u);
    func_08AA95E8(game, string, self, length);
    func_08B855E0(game, out, string);
    const u32 data = word(game, string);
    release_string_r128(game.rt, game.ctx, data, frame.at(0u));
}

} // namespace gt::game
