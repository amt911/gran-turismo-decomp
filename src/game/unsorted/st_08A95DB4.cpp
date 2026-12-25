// Structured rewrites of functions from 08A95DB4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A95DB4 {

using namespace gt::game::structured;

// Registration entry for one script binding: calls 0x08A95D64 with `initialize` (a0) = 1 and `priority` (a1) = 0xFFFF.
void func_08A95DB4(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08A95D64u, {1u, 0xFFFFu});
}

// Fetches the object stored at 0x08CFF680 and tail-calls 0x08A96EC0 with it; leaves 0x08D00000 in v0.
void func_08A97060(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08D00000u);
    tail_call(ctx, 0x08A96EC0u, {word(rt, 0x08CFF680u)});
}

// Registration entry for one script binding: calls 0x08A97684 with `initialize` (a0) = 1 and `priority` (a1) = 0xFFFF.
void func_08A976D4(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08A97684u, {1u, 0xFFFFu});
}

// Fetches the object stored at 0x08CFF6A4 and tail-calls 0x08A97FF8 with it; leaves 0x08D00000 in v0.
void func_08A98188(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08D00000u);
    tail_call(ctx, 0x08A97FF8u, {word(rt, 0x08CFF6A4u)});
}

// Registration entry for one script binding: calls 0x08A98374 with `initialize` (a0) = 1 and `priority` (a1) = 0xFFFF.
void func_08A983C4(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08A98374u, {1u, 0xFFFFu});
}

// Mode-1 guard (mode = a2): fetches a holder into the frame with 0x08A98674, then with its object (value) and `second` (a3)
// runs 0x08A9ABA0, checks a null object, and destroys the holder; other modes do nothing and return 1 in v0.
void func_08A9AC60(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 2);
    const u32 second = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    give(ctx, 1u);
    if (mode == 1u) {
        call(rt, ctx, 0x08A98674u, {frame.at(0u)});
        const u32 value = word(rt, frame.at(0u));
        if (value == 0u) call(rt, ctx, guest::null_object_check, {0x08CB23CCu});
        call(rt, ctx, 0x08A9ABA0u, {value, second});
        call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    }
}

// Sets element `i` of the vector at this+0x14 to *value (growing it with 0x08A9AF28 when out of range); a different slot
// is reset through guest::holder_reset.
void func_08A9AFD4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    u32 base = word(rt, self + 0x14u);
    const s32 count = signed_of(word(rt, self + 0x18u) - base) >> 2;
    if (!(index < static_cast<u32>(count))) {
        call(rt, ctx, 0x08A9AF28u, {self, index, value});
        base = word(rt, self + 0x14u);
    }
    const u32 slot = base + index * 4u;
    give(ctx, slot);
    if (slot != value) tail_call(ctx, guest::holder_reset, {slot, word(rt, value)});
}

// Fetches the object stored at 0x08CFF6C4 and tail-calls 0x08A9B404 with it; leaves 0x08D00000 in v0.
void func_08A9B73C(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08D00000u);
    tail_call(ctx, 0x08A9B404u, {word(rt, 0x08CFF6C4u)});
}

// Registration entry for one script binding: calls 0x08A9B7AC with `initialize` (a0) = 1 and `priority` (a1) = 0xFFFF.
void func_08A9B7FC(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08A9B7ACu, {1u, 0xFFFFu});
}

// Fetches the object stored at 0x08CFF6E0 and tail-calls 0x08A9B808 with it; leaves 0x08D00000 in v0.
void func_08A9B8D0(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08D00000u);
    tail_call(ctx, 0x08A9B808u, {word(rt, 0x08CFF6E0u)});
}

// Constructor of the object at `self` (a0): base init 0x08A5B828, vtable 0x08CD48C0, self-linked list heads at +0x10 and
// +0x24, 0x08A76AB4 on the four +0x34..+0x40 nodes, table 0x08D74FDC+0xC at +0x44/+0x48, 0x08B28DCC on +0x4C, 0x08A98A70 on
// +0x74/+0x78, byte 0 at +0x7C.
void func_08A9DBE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A5B828u, {self});
    put(rt, self, 0x08CD48C0u);
    const u32 head = self + 0xCu;
    const u32 link = self + 0x10u;
    const u32 pair = self + 0x24u;
    const u32 tail = self + 0x2Cu;
    put(rt, head + 0x10u, link);
    put(rt, head + 0x14u, 0u);
    put(rt, head + 0x4u, 0u);
    put(rt, head + 0x8u, 0u);
    put(rt, head + 0xCu, link);
    put(rt, pair + 4u, pair);
    put(rt, self + 0x24u, pair);
    put(rt, tail, tail);
    put(rt, tail + 4u, tail);
    call(rt, ctx, 0x08A76AB4u, {self + 0x34u, 0x08CF6ED8u});
    call(rt, ctx, 0x08A76AB4u, {self + 0x38u, 0x08CF6ED8u});
    call(rt, ctx, 0x08A76AB4u, {self + 0x3Cu, 0x08CF6ED8u});
    call(rt, ctx, 0x08A76AB4u, {self + 0x40u, 0x08CF6ED8u});
    const u32 table_ref = 0x08D74FD0u + 0xCu;
    put(rt, self + 0x48u, table_ref);
    put(rt, self + 0x44u, table_ref);
    call(rt, ctx, 0x08B28DCCu, {self + 0x4Cu});
    call(rt, ctx, 0x08A98A70u, {self + 0x74u});
    call(rt, ctx, 0x08A98A70u, {self + 0x78u});
    put8(rt, self + 0x7Cu, 0u);
}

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

GT_DECOMP(0x08A95DB4u, gt::game::st_08A95DB4::func_08A95DB4, gt::ReturnKind::Word);
GT_DECOMP(0x08A97060u, gt::game::st_08A95DB4::func_08A97060, gt::ReturnKind::Word);
GT_DECOMP(0x08A976D4u, gt::game::st_08A95DB4::func_08A976D4, gt::ReturnKind::Word);
GT_DECOMP(0x08A98188u, gt::game::st_08A95DB4::func_08A98188, gt::ReturnKind::Word);
GT_DECOMP(0x08A983C4u, gt::game::st_08A95DB4::func_08A983C4, gt::ReturnKind::Word);
GT_DECOMP(0x08A9AC60u, gt::game::st_08A95DB4::func_08A9AC60, gt::ReturnKind::Word);
GT_DECOMP(0x08A9AFD4u, gt::game::st_08A95DB4::func_08A9AFD4, gt::ReturnKind::Word);
GT_DECOMP(0x08A9B73Cu, gt::game::st_08A95DB4::func_08A9B73C, gt::ReturnKind::Word);
GT_DECOMP(0x08A9B7FCu, gt::game::st_08A95DB4::func_08A9B7FC, gt::ReturnKind::Word);
GT_DECOMP(0x08A9B8D0u, gt::game::st_08A95DB4::func_08A9B8D0, gt::ReturnKind::Word);
GT_DECOMP(0x08A9DBE0u, gt::game::st_08A95DB4::func_08A9DBE0, gt::ReturnKind::Word);
GT_DECOMP(0x08A9E1B0u, gt::game::st_08A95DB4::func_08A9E1B0, gt::ReturnKind::Word);
