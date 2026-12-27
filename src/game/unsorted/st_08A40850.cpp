// Structured rewrites of functions from 08A40850 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08A4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A40850 {

using namespace gt::game::structured;

namespace {

// Drops one reference to the string whose characters start at `data` (header 0xC bytes before) and frees it on the last one; the shared empty string is left alone.
static void release_string_802(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 header = data - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

} // namespace st_08A40850
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A40850;

// Forwards the object held in the global at 0x08CF6828 to 0x08A4076C.
GT_FUNCTION(0x08A40850u, func_08A40850, Word, (Game &game)) {
    return func_08A4076C(game, word(game, 0x08CF6828u));
}

// Forwards the object held in the global at 0x08CF6840 to 0x08A4085C.
GT_FUNCTION(0x08A40940u, func_08A40940, Word, (Game &game)) {
    return func_08A4085C(game, word(game, 0x08CF6840u));
}

// Calls 0x08A40B58 with the fixed arguments (1, 0xFFFF).
GT_FUNCTION(0x08A40BECu, func_08A40BEC, Word, (Game &game)) {
    return func_08A40B58(game, 1u, 0xFFFFu);
}

// Forwards the object held in the global at 0x08CF6878 to 0x08A42028.
GT_FUNCTION(0x08A42210u, func_08A42210, Word, (Game &game)) {
    return func_08A42028(game, word(game, 0x08CF6878u));
}

// Forwards the object held in the global at 0x08CF6860 to 0x08A4221C.
GT_FUNCTION(0x08A42364u, func_08A42364, Word, (Game &game)) {
    return func_08A4221C(game, word(game, 0x08CF6860u));
}

// For a positive count (argument 2): builds a text from the object in *object_slot (argument 3) through its virtual +0xC,
// and stores the holder that 0x08A6D2D4 makes from it in the owner (argument 0). The temporaries are released.
GT_FUNCTION(0x08A424A0u, func_08A424A0, Void, (Game &game, u32 owner, u32 a1, s32 count, Ptr<Object_08A424A0_3> object_slot)) {
    Frame frame(game, 0x40u);
    if (count <= 0) return;
    const u32 holder = frame.at(0x8u);
    func_08A40CF8(game, holder, a1);
    const Ptr<Object_08A40BF8> entry = word(game, holder);
    if (entry == 0u) gt_core_null_object_check(game);
    const u32 object = object_slot->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 text = frame.at(0x4u);
    call_virtual(game, object, 0xCu, {text, object});
    const u32 built = frame.at(0xCu);
    func_08A42370(game, built, entry, text, 0u);
    const u32 target = frame.at(0x10u);
    func_08A6D2D4(game, target, built);
    const u32 value = word(game, target);
    if (owner != target) gt_core_holder_reset(game, owner, value);
    gt_core_holder_destroy(game, target);
      // the upper half of the empty string's address
    release_string_802(game.rt, game.ctx, word(game, built), frame.at(0x1u));
    release_string_802(game.rt, game.ctx, word(game, text), frame.at(0x0u));
    gt_core_holder_destroy(game, holder);
}

// Calls 0x08A43D34 with the fixed arguments (1, 0xFFFF).
GT_FUNCTION(0x08A43D84u, func_08A43D84, Word, (Game &game)) {
    return func_08A43D34(game, 1u, 0xFFFFu);
}

// Forwards the object held in the global at 0x08CF6894 to 0x08A442DC.
GT_FUNCTION(0x08A443D4u, func_08A443D4, Word, (Game &game)) {
    return func_08A442DC(game, word(game, 0x08CF6894u));
}

// Writes `length` bytes from `source` at `offset` of the growable buffer (data +0x14, capacity +0x18). When they do not
// fit, a block of the needed size takes the old bytes and 0x08A44598 adopts it.
GT_FUNCTION(0x08A44614u, func_08A44614, Word, (Game &game, Ptr<Object_08A44424> buffer, u32 offset, Ptr<u8> source, u32 length)) {
    {
        Frame frame(game, 0x20u);
        const u32 needed = offset + length;
        const bool grow = buffer->f18 < needed;
        if (grow) {
            const Ptr<Object_0880D054_2> new_data = func_08B2B5E0(game, needed);
            gt_libc_memcpy(game, new_data, address_of(buffer->f14->f0[0u]), buffer->f18);
            func_08A44598(game, buffer, new_data, length, 1u);
        }
    }
    return gt_libc_memcpy(game, buffer->f14 + offset, source, length);
}

// Calls 0x08A446B4 with the fixed arguments (1, 0xFFFF).
GT_FUNCTION(0x08A44704u, func_08A44704, Word, (Game &game)) {
    return func_08A446B4(game, 1u, 0xFFFFu);
}

// For a buffer (argument 0) with data at +0x14, hands the data, argument 1 and the size at +0x18 less one to 0x08B7C830.
// Without data it returns 0.
GT_FUNCTION(0x08A44710u, func_08A44710, Void, (Game &game, Ptr<Object_08A44710> buffer, Ptr<u8> a1)) {
    const Ptr<u8> data = buffer->f14;
    if (data == 0u) return;
    func_08B7C830(game, data, a1, buffer->f18 - 1u);
}

} // namespace gt::game
