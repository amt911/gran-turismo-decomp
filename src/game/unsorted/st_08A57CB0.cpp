// Structured rewrites of functions from 08A57CB0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A57CB0 {

using namespace gt::game::structured;

// Variant dispatch (self, -, kind, source): when kind == 1, fetches a target handle into frame+0, asks the object [source] for its
// virtual +0x3C value, builds the pair (target, value) in frame+4, stores it into `self` through 0x08A5BAD8 and destroys both slots.
void func_08A57CB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 kind = argument(ctx, 2);
    const u32 source = argument(ctx, 3);
    give(ctx, 1u);
    {
        GuestFrame frame(ctx, 0x30u);
        if (kind == 1u) {
            const u32 slot = frame.at(4u);
            call(rt, ctx, 0x08A57854u, {frame.at(0u)});
            const u32 target = word(rt, frame.at(0u));
            if (target == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF7ECu});
            const u32 object = word(rt, source);
            if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF778u});
            const u32 value = call_virtual(rt, ctx, object, 0x3Cu, {object});
            call(rt, ctx, 0x08A56784u, {slot, target, value});
            if (self != slot) call(rt, ctx, 0x08A5BAD8u, {self, word(rt, slot)});
            call(rt, ctx, 0x08A5B9ECu, {slot});
            call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
        }
    }
}

// Constructor (self, owner): sets the vtable 0x08CB7730, initialises the member at +0x14 with `owner`, stores the result of the
// owner's virtual +0x120 in a 0x18-byte block built by 0x08A56018 and holds it through 0x08A5BAB8 at self+0x18.
void func_08A582D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 owner = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08A76ACCu, {self});
    call(rt, ctx, 0x08A52A98u, {self + 0x14u, owner});
    put(rt, self, 0x08CB7730u);
    const u32 object = word(rt, owner);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF798u});
    const u32 answer = call_virtual(rt, ctx, object, 0x120u, {object});
    const u32 block = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    call(rt, ctx, 0x08A56018u, {block, 0u, answer, 0u, 0u});
    put(rt, frame.at(0u), block);
    call(rt, ctx, 0x08A5BAB8u, {self + 0x18u, frame.at(0u)});
    put(rt, self + 0x1Cu, 0u);
}

// Constructor variant (self, owner), identical to 08A582D0: vtable 0x08CB7730, member +0x14, and the owner's virtual +0x120
// answer wrapped in a 0x18-byte block held at self+0x18 with self+0x1C cleared.
void func_08A58394(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 owner = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08A76ACCu, {self});
    call(rt, ctx, 0x08A52A98u, {self + 0x14u, owner});
    put(rt, self, 0x08CB7730u);
    const u32 object = word(rt, owner);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF798u});
    const u32 answer = call_virtual(rt, ctx, object, 0x120u, {object});
    const u32 block = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    call(rt, ctx, 0x08A56018u, {block, 0u, answer, 0u, 0u});
    put(rt, frame.at(0u), block);
    call(rt, ctx, 0x08A5BAB8u, {self + 0x18u, frame.at(0u)});
    put(rt, self + 0x1Cu, 0u);
}

// Initialiser (object): formats its title text through 0x08B85EB8 and the virtual +0x108, releases the text, takes a new handle
// from 0x08A5261C, swaps it into +0x38, then registers two callbacks and two 8-byte pairs with 0x08C1EAC0.
void func_08A58CE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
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

// Stores the object [replacement] into the holder `source`: the slot is at source+0x1C or, when empty, at [word(source+0x18)+0xC];
// the incoming object is retained, the previous one released and the slot overwritten. v0 is the incoming object.
void func_08A58E68(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 1);
    const u32 replacement = argument(ctx, 2);
    u32 object = word(rt, source + 0x1Cu);
    {
        GuestFrame frame(ctx, 0x10u);
        if (object == 0u) {
            const u32 holder = word(rt, source + 0x18u);
            if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF864u});
            object = word(rt, holder + 0xCu);
        }
        const u32 incoming = word(rt, replacement);
        const u32 previous = word(rt, object);
        give(ctx, incoming);
        if (incoming != 0u) call(rt, ctx, 0x08A5BA28u, {incoming});
        if (previous != 0u) call(rt, ctx, 0x08A5B970u, {previous});
        put(rt, object, incoming);
    }
}

// Allocates a 0x14-byte object with 0x08B62344, installs vtable 0x08CD22B8, constructs the members at +4 and +8 (the second with
// the argument passed in a frame slot) and clears +0xC and +0x10. Returns the new object.
void func_08A5A764(Runtime &rt, AllegrexContext &ctx) {
    const u32 size_arg = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 object = call(rt, ctx, 0x08B62344u, {0x14u});
    put(rt, object, 0x08CD1F30u);
    call(rt, ctx, 0x08A76AA0u, {object + 4u});
    put(rt, object, 0x08CD22B8u);
    put(rt, frame.at(0u), size_arg);
    call(rt, ctx, 0x08A76AACu, {object + 8u, frame.at(0u)});
    put8(rt, object + 0xCu, 0u);
    put(rt, object + 0x10u, 0u);
    give(ctx, object);
}

// Initialiser (object): formats the title text and passes it to virtual +0x108, releases the text, takes a new handle from
// 0x08A5261C and swaps it into +0x38, registers two callbacks and registers the two 8-byte pairs copied from 0x08C8EA64 and 0x08C8EA5C.
void func_08A5AA18(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 text = frame.at(0x4u);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CAFB60u, frame.at(0x1u)});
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
    call(rt, ctx, 0x08B8850Cu, {object, 0x08CF6F14u, 0x08A5B788u});
    call(rt, ctx, 0x08B8A004u, {object, 0x08CF6F24u, 0x08A5A828u});
    put(rt, frame.at(0x10u), word(rt, 0x08C8EA64u));
    put(rt, frame.at(0x14u), word(rt, 0x08C8EA64u + 4u));
    put(rt, frame.at(0x8u), word(rt, 0x08C8EA5Cu));
    put(rt, frame.at(0xCu), word(rt, 0x08C8EA5Cu + 4u));
    call(rt, ctx, 0x08C1EAC0u, {object, 0x08CAFB88u, frame.at(0x10u), frame.at(0x8u)});
}

// Varargs register-save prologue: spills a1-a3 and t0-t3 into the caller's frame slots sp+4..sp+0x1C.
void func_08A5BD0C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x04u), argument(ctx, 1));
    put(rt, frame.at(0x08u), argument(ctx, 2));
    put(rt, frame.at(0x0Cu), argument(ctx, 3));
    put(rt, frame.at(0x10u), argument(ctx, 4));
    put(rt, frame.at(0x14u), argument(ctx, 5));
    put(rt, frame.at(0x18u), argument(ctx, 6));
    put(rt, frame.at(0x1Cu), argument(ctx, 7));
}

// Varargs register-save prologue: spills a2-a3 and t0-t3 into the caller's frame slots sp+8..sp+0x1C.
void func_08A5BD34(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x08u), argument(ctx, 2));
    put(rt, frame.at(0x0Cu), argument(ctx, 3));
    put(rt, frame.at(0x10u), argument(ctx, 4));
    put(rt, frame.at(0x14u), argument(ctx, 5));
    put(rt, frame.at(0x18u), argument(ctx, 6));
    put(rt, frame.at(0x1Cu), argument(ctx, 7));
}

// Constructor (self, value, ...): stores the variadic words a2-t3 in the frame, runs the base constructor 0x08A5CB28, sets the
// vtable 0x08D74FDC and builds the frame block with 0x08A9E138, 0x08A9E20C and 0x08A9E848. Returns self.
void func_08A5CCA8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x60u);
    const u32 sp = frame.at(0u);
    const u32 args = frame.at(0x48u);
    const u32 block = frame.at(4u);
    put(rt, frame.at(0x48u), argument(ctx, 2));
    put(rt, frame.at(0x4Cu), argument(ctx, 3));
    put(rt, frame.at(0x50u), argument(ctx, 4));
    put(rt, frame.at(0x54u), argument(ctx, 5));
    put(rt, frame.at(0x58u), argument(ctx, 6));
    put(rt, frame.at(0x5Cu), argument(ctx, 7));
    call(rt, ctx, 0x08A5CB28u, {self});
    put(rt, self, 0x08D74FDCu);
    call(rt, ctx, 0x08A9E138u, {block, self});
    put(rt, sp, args);
    call(rt, ctx, 0x08A9E20Cu, {block, value, args});
    put(rt, block, 0x08CD48E0u);
    call(rt, ctx, 0x08A9E848u, {block});
    give(ctx, self);
}

// Converts the 64-bit integer at record+0x18/+0x1C to a float: when 0x08B6EE4C(low, high, 0, 0) is positive it converts directly
// with 0x08B6EF68, otherwise it halves the value keeping the low bit as a sticky bit, converts and doubles the float. Result in f0.
void func_08A5D950(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    const u32 low = word(rt, record + 0x18u);
    const u32 high = word(rt, record + 0x1Cu);
    GuestFrame frame(ctx, 0x10u);
    const s32 sign = signed_of(call(rt, ctx, 0x08B6EE4Cu, {low, high, 0u, 0u}));
    if (sign > 0) {
        call_float(rt, ctx, 0x08B6EF68u, {low, high});
    } else {
        const u32 shifted_low = (low >> 1u) | (high << 31u);
        const u32 shifted_high = high >> 1u;
        const float half = call_float(rt, ctx, 0x08B6EF68u, {(low & 1u) | shifted_low, shifted_high, shifted_low, shifted_high});
        give_float(ctx, half + half);
    }
}

// Variant dispatch (self, -, kind, cell): when kind == 1, fetches a handle into frame+0, calls the object [cell]'s virtual +0x50,
// passes the handle, result and vtable to 0x08A5D8D4 and releases the scratch slot. Otherwise v0 = 1.
void func_08A5DD38(Runtime &rt, AllegrexContext &ctx) {
    const u32 kind = argument(ctx, 2);
    const u32 cell = argument(ctx, 3);
    give(ctx, 1u);
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 scratch = frame.at(0u);
        if (kind == 1u) {
            call(rt, ctx, 0x08A5DCF8u, {scratch});
            const u32 handle = word(rt, scratch);
            if (handle == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB00B4u});
            const u32 inner = word(rt, cell);
            if (inner == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB0080u});
            const u32 vtable = word(rt, inner);
            const u32 result = call_virtual(rt, ctx, inner, 0x50u, {inner});
            call(rt, ctx, 0x08A5D8D4u, {handle, 0u, result, vtable});
            call(rt, ctx, 0x08A5B9ECu, {scratch});
        }
    }
}

} // namespace st_08A57CB0
} // namespace gt::game

GT_DECOMP(0x08A57CB0u, gt::game::st_08A57CB0::func_08A57CB0, gt::ReturnKind::Word);
GT_DECOMP(0x08A582D0u, gt::game::st_08A57CB0::func_08A582D0, gt::ReturnKind::Word);
GT_DECOMP(0x08A58394u, gt::game::st_08A57CB0::func_08A58394, gt::ReturnKind::Word);
GT_DECOMP(0x08A58CE8u, gt::game::st_08A57CB0::func_08A58CE8, gt::ReturnKind::Word);
GT_DECOMP(0x08A58E68u, gt::game::st_08A57CB0::func_08A58E68, gt::ReturnKind::Word);
GT_DECOMP(0x08A5A764u, gt::game::st_08A57CB0::func_08A5A764, gt::ReturnKind::Word);
GT_DECOMP(0x08A5AA18u, gt::game::st_08A57CB0::func_08A5AA18, gt::ReturnKind::Word);
GT_DECOMP(0x08A5BD0Cu, gt::game::st_08A57CB0::func_08A5BD0C, gt::ReturnKind::Word);
GT_DECOMP(0x08A5BD34u, gt::game::st_08A57CB0::func_08A5BD34, gt::ReturnKind::Word);
GT_DECOMP(0x08A5CCA8u, gt::game::st_08A57CB0::func_08A5CCA8, gt::ReturnKind::Word);
GT_DECOMP(0x08A5D950u, gt::game::st_08A57CB0::func_08A5D950, gt::ReturnKind::Float);
GT_DECOMP(0x08A5DD38u, gt::game::st_08A57CB0::func_08A5DD38, gt::ReturnKind::Word);
