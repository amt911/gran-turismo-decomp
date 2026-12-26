// Structured rewrites of functions from 08A95DB4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A95DB4 {

using namespace gt::game::structured;

// Allocates an 8-byte-aligned pair from the arena at self+0x24, advances the arena pointer, and calls 0x08B71EC8 with
// the pair's two words.
void func_08A9E1B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 pair = (word(rt, self + 0x24u) + 7u) & ~7u;
    give(ctx, pair);
    put(rt, self + 0x24u, pair + 8u);
    call(rt, ctx, 0x08B71EC8u, {word(rt, pair), word(rt, pair + 4u)});
}

} // namespace st_08A95DB4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A95DB4;

// Registration entry for one script binding: calls 0x08A95D64 with `initialize` (a0) = 1 and `priority` (a1) = 0xFFFF.
GT_FUNCTION(0x08A95DB4u, func_08A95DB4, Word, (Game &game)) {
    return func_08A95D64(game, 1u, 0xFFFFu);
}

// Fetches the object stored at 0x08CFF680 and tail-calls 0x08A96EC0 with it; leaves 0x08D00000 in v0.
GT_FUNCTION(0x08A97060u, func_08A97060, Word, (Game &game)) {
    return func_08A96EC0(game, word(game, 0x08CFF680u));
}

// Registration entry for one script binding: calls 0x08A97684 with `initialize` (a0) = 1 and `priority` (a1) = 0xFFFF.
GT_FUNCTION(0x08A976D4u, func_08A976D4, Word, (Game &game)) {
    return func_08A97684(game, 1u, 0xFFFFu);
}

// Fetches the object stored at 0x08CFF6A4 and tail-calls 0x08A97FF8 with it; leaves 0x08D00000 in v0.
GT_FUNCTION(0x08A98188u, func_08A98188, Word, (Game &game)) {
    return func_08A97FF8(game, word(game, 0x08CFF6A4u));
}

// Registration entry for one script binding: calls 0x08A98374 with `initialize` (a0) = 1 and `priority` (a1) = 0xFFFF.
GT_FUNCTION(0x08A983C4u, func_08A983C4, Word, (Game &game)) {
    return func_08A98374(game, 1u, 0xFFFFu);
}

// Mode-1 guard (mode = a2): fetches a holder into the frame with 0x08A98674, then with its object (value) and `second` (a3)
// runs 0x08A9ABA0, checks a null object, and destroys the holder; other modes do nothing and return 1 in v0.
GT_FUNCTION(0x08A9AC60u, Array_each, Word, (Game &game, u32, u32 a1, u32 mode, u32 second)) {
    Frame frame(game, 0x20u);
    if (mode == 1u) {
        func_08A98674(game, frame.at(0u), a1);
        const u32 value = word(game, frame.at(0u));
        if (value == 0u) gt_core_null_object_check(game);
        func_08A9ABA0(game, value, second);
        return gt_core_holder_destroy(game, frame.at(0u));
    }
    return 1u;
}

// Sets element `i` of the vector at this+0x14 to *value (growing it with 0x08A9AF28 when out of range); a different slot
// is reset through guest::holder_reset.
GT_FUNCTION(0x08A9AFD4u, func_08A9AFD4, Word, (Game &game, u32 self, u32 index, u32 value)) {
    Frame frame(game, 0x10u);
    u32 base = word(game, self + 0x14u);
    const s32 count = signed_of(word(game, self + 0x18u) - base) >> 2;
    if (!(index < static_cast<u32>(count))) {
        func_08A9AF28(game, self, index);
        base = word(game, self + 0x14u);
    }
    const u32 slot = base + index * 4u;
    if (slot != value) { frame.close(); return gt_core_holder_reset(game, slot, word(game, value)); }
    return slot;
}

// Fetches the object stored at 0x08CFF6C4 and tail-calls 0x08A9B404 with it; leaves 0x08D00000 in v0.
GT_FUNCTION(0x08A9B73Cu, func_08A9B73C, Word, (Game &game)) {
    return func_08A9B404(game, word(game, 0x08CFF6C4u));
}

// Registration entry for one script binding: calls 0x08A9B7AC with `initialize` (a0) = 1 and `priority` (a1) = 0xFFFF.
GT_FUNCTION(0x08A9B7FCu, func_08A9B7FC, Word, (Game &game)) {
    return func_08A9B7AC(game, 1u, 0xFFFFu);
}

// Fetches the object stored at 0x08CFF6E0 and tail-calls 0x08A9B808 with it; leaves 0x08D00000 in v0.
GT_FUNCTION(0x08A9B8D0u, func_08A9B8D0, Word, (Game &game)) {
    return func_08A9B808(game, word(game, 0x08CFF6E0u));
}

// Constructor of the object at `self` (a0): base init 0x08A5B828, vtable 0x08CD48C0, self-linked list heads at +0x10 and
// +0x24, 0x08A76AB4 on the four +0x34..+0x40 nodes, table 0x08D74FDC+0xC at +0x44/+0x48, 0x08B28DCC on +0x4C, 0x08A98A70 on
// +0x74/+0x78, byte 0 at +0x7C.
GT_FUNCTION(0x08A9DBE0u, func_08A9DBE0, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08A5B828(game, self);
    put(game, self, 0x08CD48C0u);
    const u32 head = self + 0xCu;
    const u32 link = self + 0x10u;
    const u32 pair = self + 0x24u;
    const u32 tail = self + 0x2Cu;
    put(game, head + 0x10u, link);
    put(game, head + 0x14u, 0u);
    put(game, head + 0x4u, 0u);
    put(game, head + 0x8u, 0u);
    put(game, head + 0xCu, link);
    put(game, pair + 4u, pair);
    put(game, self + 0x24u, pair);
    put(game, tail, tail);
    put(game, tail + 4u, tail);
    func_08A76AB4(game, self + 0x34u, 0x08CF6ED8u);
    func_08A76AB4(game, self + 0x38u, 0x08CF6ED8u);
    func_08A76AB4(game, self + 0x3Cu, 0x08CF6ED8u);
    func_08A76AB4(game, self + 0x40u, 0x08CF6ED8u);
    const u32 table_ref = 0x08D74FD0u + 0xCu;
    put(game, self + 0x48u, table_ref);
    put(game, self + 0x44u, table_ref);
    func_08B28DCC(game, self + 0x4Cu);
    func_08A98A70(game, self + 0x74u);
    func_08A98A70(game, self + 0x78u);
    put8(game, self + 0x7Cu, 0u);
}

} // namespace gt::game

GT_DECOMP(0x08A9E1B0u, gt::game::st_08A95DB4::func_08A9E1B0, gt::ReturnKind::Word);
