// Structured rewrites of functions from 08A6DD60 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A6DD60 {

using namespace gt::game::structured;

// Fetches a string from the member *a3 (virtual +0xC, a2 passed on) and stores in the holder a1 a new bool object:
// true when the string at this+0x14 does not sort after the fetched one. The fetched string is then released.
void func_08A6DD60(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 result = argument(ctx, 1);
    const u32 member_pointer = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    const Saved callers(rt, ctx, frame, {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {19u, 0x2Cu}, {31u, 0x30u}});
    const u32 member = word(rt, member_pointer);
    if (member == 0u) call(rt, ctx, guest::null_object_check, {0x08CB06B8u});
    call_virtual(rt, ctx, member, 0xCu, {frame.at(4u), member, argument(ctx, 2), argument(ctx, 3)});

    const u32 own_text = word(rt, self + 0x14u);
    const u32 other_text = word(rt, frame.at(4u));
    const u32 own_length = word(rt, own_text - 0xCu);
    put(rt, frame.at(0xCu), own_length);
    const u32 other_length = word(rt, other_text - 0xCu);
    const u32 shorter = other_length < own_length ? frame.at(0x10u) : frame.at(0xCu);
    put(rt, frame.at(0x10u), other_length);
    s32 order = signed_of(own_length - other_length);
    const s32 compared = signed_of(call(rt, ctx, guest::memcmp, {own_text, other_text, word(rt, shorter), shorter}));
    if (compared != 0) order = compared;

    const u32 holder = frame.at(8u);
    call(rt, ctx, guest::new_bool_object, {holder, order < 1 ? 1u : 0u});
    if (result != holder) call(rt, ctx, guest::holder_reset, {result, word(rt, holder)});
    call(rt, ctx, guest::holder_destroy, {holder});

    const u32 text = word(rt, frame.at(4u));
    const u32 header = text - 0xCu;
    give(ctx, 0x08D74FD0u);  // the shared empty string, which is never released
    if (header != 0x08D74FD0u) {
        if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0)
            call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
}

} // namespace st_08A6DD60
} // namespace gt::game

GT_DECOMP(0x08A6DD60u, gt::game::st_08A6DD60::func_08A6DD60, gt::ReturnKind::Word);
