// Structured rewrites of functions from 08A2D840 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A2D840 {

using namespace gt::game::structured;

// Builds a record from the looked-up object, formats a string from it into the string holder `out`
// (argument 0) and releases the record and the temporaries.
void func_08A2D840(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 source = frame.at(4u);
    const u32 record = frame.at(8u);
    const u32 text = frame.at(0xCu);
    call(rt, ctx, 0x08A2D338u, {source});
    const u32 holder = word(rt, source);
    if (holder == 0u) call(rt, ctx, guest::null_object_check, {0x08CAC2A8u});
    const u32 value = call(rt, ctx, 0x08B09658u, {call(rt, ctx, 0x08A2D1B8u, {holder})});
    call(rt, ctx, 0x08B85EB8u, {record, value, frame.at(1u)});
    call(rt, ctx, 0x08A6D2D4u, {text, record});
    if (out != text) call(rt, ctx, guest::holder_reset, {out, word(rt, text)});
    call(rt, ctx, guest::holder_destroy, {text});
    const u32 characters = word(rt, record);
    const u32 header = characters - 0xCu;
    u32 flags = 0xFFFFFFFFu;
    if (header != 0x08D74FD0u) {
        const s32 users = signed_of(call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu}));
        flags = frame.at(0u);
        if (users <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    call(rt, ctx, guest::holder_destroy, {source, flags});
}

} // namespace st_08A2D840
} // namespace gt::game

GT_DECOMP(0x08A2D840u, gt::game::st_08A2D840::func_08A2D840, gt::ReturnKind::Word);
