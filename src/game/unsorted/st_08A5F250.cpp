// Structured rewrites of functions from 08A5F250 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A5F250 {

using namespace gt::game::structured;

// Formats the 64-bit field at source+0x18 through a text stream on the stack and assigns the text to *result.
void func_08A5F250(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 stream = frame.at(4u);
    call(rt, ctx, 0x08AAB5DCu, {stream});
    const u32 low = word(rt, source + 0x18u);  // read before the call's delay slot stores a3
    call(rt, ctx, 0x08AAB98Cu, {stream, 0u, low, word(rt, source + 0x1Cu)});
    const u32 text = call(rt, ctx, 0x08AAB540u, {stream});
    call(rt, ctx, 0x08B88F44u, {result, text});
    const u32 data = word(rt, frame.at(4u));
    const u32 header = data - 0xCu;
    if (header != 0x08D74FD0u) {
        const s32 count = static_cast<s32>(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu}));
        if (count <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    give(ctx, result);
}

// Tail call to 0x08A5F730 with build 1 and priority 0xFFFF.
void func_08A5F780(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A5F730u, {1u, 0xFFFFu});
}

// Stores into the holder target a new bool object from 0x08A97A6C telling whether self+0x14 equals virtual slot 0x4C
// of the object at *holder (a null object is reported through 0x08A5BB7C), then destroys the temporary holder.
void func_08A600E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    const u32 object = word(rt, argument(ctx, 3));
    GuestFrame frame(ctx, 0x20u);
    const u32 expected = word(rt, self + 0x14u);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB00F8u});
    const u32 actual = call_virtual(rt, ctx, object, 0x4Cu, {object});
    call(rt, ctx, guest::new_bool_object, {frame.at(0u), expected == actual ? 1u : 0u});
    if (target != frame.at(0u)) call(rt, ctx, guest::holder_reset, {target, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Stores into the holder out a new bool object from 0x08A97A6C telling whether self+0x14 differs from virtual slot 0x4C
// of the object at *holder (a null object is reported through 0x08A5BB7C), then destroys the temporary holder.
void func_08A60168(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 object = word(rt, argument(ctx, 3));
    GuestFrame frame(ctx, 0x20u);
    const u32 mine = word(rt, self + 0x14u);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB00F8u});
    const u32 theirs = call_virtual(rt, ctx, object, 0x4Cu, {object});
    call(rt, ctx, guest::new_bool_object, {frame.at(0u), mine != theirs ? 1u : 0u});
    if (out != frame.at(0u)) call(rt, ctx, guest::holder_reset, {out, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Tail call to 0x08A608E4 with the object at 0x08CFF1B8; v0 is preset to 0x08D00000.
void func_08A60A84(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08D00000u);
    tail_call(ctx, 0x08A608E4u, {word(rt, 0x08CFF1B8u)});
}

// Tail call to 0x08A60BFC with build 1 and priority 0xFFFF.
void func_08A60C4C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A60BFCu, {1u, 0xFFFFu});
}

// Constructor of self: base init 0x08A76ACC, vtable 0x08CD2468, member +0x14 constructed by 0x08A61BC0, and the two-word
// ring at +0x18 pointing at itself; returns self+0x18.
void func_08A60E10(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A76ACCu, {self});
    put(rt, self, 0x08CD2468u);
    call(rt, ctx, 0x08A61BC0u, {self + 0x14u, 0x08CF6ED8u});
    const u32 ring = self + 0x18u;
    put(rt, self + 0x18u, ring);
    put(rt, ring + 4u, ring);
    give(ctx, ring);
}

// Tail call to 0x08A61310 with the object at 0x08CFF1D4; v0 is preset to 0x08D00000.
void func_08A61438(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08D00000u);
    tail_call(ctx, 0x08A61310u, {word(rt, 0x08CFF1D4u)});
}

// Tail call to 0x08A619FC with build 1 and priority 0xFFFF.
void func_08A61A78(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A619FCu, {1u, 0xFFFFu});
}

// Index of the element at self+0x38 in the table at self+0x34: 0 when the table is null, else
// (self+0x38 - table.owner+0x1C) / 4 with owner at table+0x30 (null owner is reported through 0x08A5BB7C).
void func_08A61D78(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 table = word(rt, self + 0x34u);
    if (table == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 owner = word(rt, table + 0x30u);
    const u32 end = word(rt, self + 0x38u);
    if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08CB02A4u});
    const u32 base = word(rt, owner + 0x1Cu);
    give(ctx, static_cast<u32>(static_cast<s32>(end - base) >> 2));
}

// Tail call to 0x08A62010 with the object at 0x08CFF1F4; v0 is preset to 0x08D00000.
void func_08A62170(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08D00000u);
    tail_call(ctx, 0x08A62010u, {word(rt, 0x08CFF1F4u)});
}

} // namespace st_08A5F250
} // namespace gt::game

GT_DECOMP(0x08A5F250u, gt::game::st_08A5F250::func_08A5F250, gt::ReturnKind::Word);
GT_DECOMP(0x08A5F780u, gt::game::st_08A5F250::func_08A5F780, gt::ReturnKind::Word);
GT_DECOMP(0x08A600E4u, gt::game::st_08A5F250::func_08A600E4, gt::ReturnKind::Word);
GT_DECOMP(0x08A60168u, gt::game::st_08A5F250::func_08A60168, gt::ReturnKind::Word);
GT_DECOMP(0x08A60A84u, gt::game::st_08A5F250::func_08A60A84, gt::ReturnKind::Word);
GT_DECOMP(0x08A60C4Cu, gt::game::st_08A5F250::func_08A60C4C, gt::ReturnKind::Word);
GT_DECOMP(0x08A60E10u, gt::game::st_08A5F250::func_08A60E10, gt::ReturnKind::Word);
GT_DECOMP(0x08A61438u, gt::game::st_08A5F250::func_08A61438, gt::ReturnKind::Word);
GT_DECOMP(0x08A61A78u, gt::game::st_08A5F250::func_08A61A78, gt::ReturnKind::Word);
GT_DECOMP(0x08A61D78u, gt::game::st_08A5F250::func_08A61D78, gt::ReturnKind::Word);
GT_DECOMP(0x08A62170u, gt::game::st_08A5F250::func_08A62170, gt::ReturnKind::Word);
