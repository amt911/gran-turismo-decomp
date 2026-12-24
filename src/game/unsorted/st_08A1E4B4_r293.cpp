// Structured rewrites of functions from 08A1E4B4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A1E4B4_r293 {

using namespace gt::game::structured;

namespace {

// Releases a reference-counted string (`data` points at its characters, the header is 0xC bytes before them); the shared
// empty string is left alone, with its address left in v0.
static void release_string_r293(Runtime &rt, AllegrexContext &ctx, u32 data, u32 allocator) {
    const u32 header = data - 0xCu;
    if (header == 0x08D74FD0u) {
        give(ctx, 0x08D74FD0u);
        return;
    }
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, allocator});
    }
}

} // namespace

// Initialiser (object): formats its title text through 0x08B85EB8 and the virtual +0x108, releases the text, takes a new handle
// from 0x08A5261C, swaps it into +0x38, then registers two callbacks with 0x08BFD550 and 0x08B8A004.
void func_08A58CE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 text = frame.at(0x4u);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CAF8D8u, frame.at(0x1u)});
    call_virtual(rt, ctx, object, 0x108u, {object, text});
    const u32 data = word(rt, text);
    const u32 header = data - 0xCu;
    if (header != 0x08D74FD0u) {
        const u32 count = call(rt, ctx, 0x08B60804u, {data - 0x4u, 0xFFFFFFFFu});
        if (signed_of(count) <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    const u32 handle = call(rt, ctx, 0x08A5261Cu, {});
    if (handle != 0u) call(rt, ctx, 0x08A5BA08u, {handle});
    const u32 old = word(rt, object + 0x38u);
    if (old != 0u) call(rt, ctx, 0x08A5B930u, {old});
    put(rt, object + 0x38u, handle);
    call(rt, ctx, 0x08BFD550u, {object, 0x08CF6F14u, 0x08A59014u});
    call(rt, ctx, 0x08B8A004u, {object, 0x08CF6F24u, 0x08A58C2Cu});
}

// Object initialiser for self: formats 0x08CB01F0 into a text on the frame, passes it to self's virtual +0x108,
// releases the text's header, replaces the handle at self+0x38 with 0x08A76A94's result and registers the callbacks.
void func_08A61310(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 text = frame.at(4u);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CB01F0u, frame.at(1u)});
    call_virtual(rt, ctx, self, 0x108u, {self, text});
    const u32 data = word(rt, text);
    const u32 header = data - 0xCu;
    give(ctx, header);
    if (header != 0x08D74FD0u) {
        const u32 count = call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
        if (signed_of(count) <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    const u32 handle = call(rt, ctx, 0x08A76A94u);
    if (handle != 0u) call(rt, ctx, guest::object_retain_weak, {handle});
    const u32 old = word(rt, self + 0x38u);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});
    put(rt, self + 0x38u, handle);
    call(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x08A60F70u});
    call(rt, ctx, 0x08B87108u, {self, 0x08CB01FCu, 0x08A60FB0u});
    call(rt, ctx, 0x08B87108u, {self, 0x08CB0208u, 0x08A614A8u});
    call(rt, ctx, 0x08B87108u, {self, 0x08CB0210u, 0x08A611C0u});
}

} // namespace st_08A1E4B4_r293
} // namespace gt::game

GT_DECOMP(0x08A58CE8u, gt::game::st_08A1E4B4_r293::func_08A58CE8, gt::ReturnKind::Word);
GT_DECOMP(0x08A61310u, gt::game::st_08A1E4B4_r293::func_08A61310, gt::ReturnKind::Word);
