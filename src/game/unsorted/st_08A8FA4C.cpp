// Structured rewrites of functions from 08A8FA4C on, in address order (each was a register-style body before; same address, same behaviour).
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

// out = a0 (holder), arg = a1: builds a filter object from arg, and when 0x08A69530 accepts the frame's string and the
// object matches class 0x08A98330, resets `out` to a copy and returns 1; otherwise 0.
void func_08A9FE54(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 arg = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 result_holder = frame.at(0xCu);
    call(rt, ctx, 0x08B85EB8u, {result_holder, arg, frame.at(1u)});
    const u32 accepted = call(rt, ctx, 0x08A69530u, {result_holder});
    release_string_r128(rt, ctx, word(rt, result_holder), frame.at(0u));
    if (accepted == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 filter = frame.at(0x10u);
    const u32 match = frame.at(0x14u);
    call(rt, ctx, 0x08A9DD14u, {filter});
    call(rt, ctx, 0x08A76AA0u, {match});
    const u32 object = word(rt, filter);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB277Cu});
    const u32 entry = call(rt, ctx, 0x08A9BD30u, {object});
    const u32 item = word(rt, entry);
    if (item == 0u) call(rt, ctx, guest::null_object_check, {0x08CB2784u});
    const u32 temporary = frame.at(8u);
    call(rt, ctx, 0x08A69B3Cu, {temporary, arg});
    call(rt, ctx, 0x08A7BFD0u, {item, match, temporary});
    call(rt, ctx, 0x08A69D68u, {temporary});
    const u32 matched = word(rt, match);
    u32 result = 0u;
    if (matched != 0u) {
        const u32 type = call(rt, ctx, 0x08A98330u);
        if (call(rt, ctx, guest::isInstanceOf, {matched, type}) != 0u) {
            const u32 copy = frame.at(4u);
            call(rt, ctx, 0x08A98674u, {copy, match});
            const u32 value = word(rt, copy);
            if (out != copy) call(rt, ctx, guest::holder_reset, {out, value});
            call(rt, ctx, guest::holder_destroy, {copy});
            result = 1u;
        }
    }
    call(rt, ctx, guest::holder_destroy, {match});
    call(rt, ctx, guest::holder_destroy, {filter});
    give(ctx, result);
}

// self = a0, out = a1: below version 0xE forwards to 0x08C313B4(self->+4, out); from 0xE on builds a string of
// 0x08A71C1C(self->+4) bytes with 0x08AA95E8, passes it to 0x08B855E0(out, &string) and releases it.
void func_08AA99DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 version = word(rt, self + 0x44u);
    const u32 object = word(rt, self + 4u);
    if (version < 0xEu) {
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB30B0u});
        call(rt, ctx, 0x08C313B4u, {object, out});
        return;
    }
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB30B0u});
    const u32 length = call(rt, ctx, 0x08A71C1Cu, {object});
    const u32 string = frame.at(4u);
    call(rt, ctx, 0x08AA95E8u, {string, self, length});
    call(rt, ctx, 0x08B855E0u, {out, string});
    const u32 data = word(rt, string);
    give_pair(ctx, 0x08D74FD0u, data);
    release_string_r128(rt, ctx, data, frame.at(0u));
}

} // namespace st_08A8FA4C
} // namespace gt::game

GT_DECOMP(0x08A9FE54u, gt::game::st_08A8FA4C::func_08A9FE54, gt::ReturnKind::Word);
GT_DECOMP(0x08AA99DCu, gt::game::st_08A8FA4C::func_08AA99DC, gt::ReturnKind::Word);
