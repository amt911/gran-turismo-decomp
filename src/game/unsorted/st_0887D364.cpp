// Structured rewrites of functions from 0887D364 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0887D364 {

using namespace gt::game::structured;

// Tail-calls the virtual method at slot 0x24 of the child stored at this+0x50, with the child as its argument; returns when there is no child.
void func_0887D364(Runtime &rt, AllegrexContext &ctx) {
    const u32 child = word(rt, argument(ctx, 0) + 0x50u);
    if (child == 0u) return;
    const u32 method = word(rt, word(rt, child) + 0x24u);
    tail_call(ctx, method, {child});
}

// Sets the vtable 0x08CC1020 at object, releases the handle at object+0x74 through its first vtable method with (handle, object+0x70) and clears
// both, then tail-calls 0x0886A858(object).
void func_0887E430(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        put(rt, object, 0x08CC1020u);
        const u32 handle = word(rt, object + 0x74u);
        if (handle != 0u) {
            const u32 vtable = word(rt, handle);
            call_pointer(rt, ctx, word(rt, vtable), {handle, word(rt, object + 0x70u)});
            put(rt, object + 0x74u, 0u);
            put(rt, object + 0x70u, 0u);
        }
    }
    tail_call(ctx, 0x0886A858u, {object});
}

// Sets the vtable 0x08CC0FE8 at object, releases the handle at object+0x74 through its first vtable method with (handle, object+0x70) and clears
// both, then tail-calls 0x0886A858(object).
void func_0887E630(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        put(rt, object, 0x08CC0FE8u);
        const u32 handle = word(rt, object + 0x74u);
        if (handle != 0u) {
            const u32 vtable = word(rt, handle);
            call_pointer(rt, ctx, word(rt, vtable), {handle, word(rt, object + 0x70u)});
            put(rt, object + 0x74u, 0u);
            put(rt, object + 0x70u, 0u);
        }
    }
    tail_call(ctx, 0x0886A858u, {object});
}

// Sets the vtable 0x08CC1058 at object, releases the handle at object+0x74 through its first vtable method with (handle, object+0x70) and clears
// both, then tail-calls 0x0886A858(object).
void func_0887E690(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        put(rt, object, 0x08CC1058u);
        const u32 handle = word(rt, object + 0x74u);
        if (handle != 0u) {
            const u32 vtable = word(rt, handle);
            call_pointer(rt, ctx, word(rt, vtable), {handle, word(rt, object + 0x70u)});
            put(rt, object + 0x74u, 0u);
            put(rt, object + 0x70u, 0u);
        }
    }
    tail_call(ctx, 0x0886A858u, {object});
}

// Sets the vtable 0x08CC1090 at object, releases the handle at object+0x74 through its first vtable method with (handle, object+0x70) and clears
// both, then tail-calls 0x0886A858(object).
void func_0887E7C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        put(rt, object, 0x08CC1090u);
        const u32 handle = word(rt, object + 0x74u);
        if (handle != 0u) {
            const u32 vtable = word(rt, handle);
            call_pointer(rt, ctx, word(rt, vtable), {handle, word(rt, object + 0x70u)});
            put(rt, object + 0x74u, 0u);
            put(rt, object + 0x70u, 0u);
        }
    }
    tail_call(ctx, 0x0886A858u, {object});
}

// Sets the vtable 0x08CC10C8 at self, calls 0x0886AA0C(self, 2), releases the handle at self+0x74 with (handle, self+0x70) and clears both, calls
// 0x0886A858(self), then tail-calls 0x08B64654(self).
void func_0887E908(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        put(rt, self, 0x08CC10C8u);
        call(rt, ctx, 0x0886AA0Cu, {self, 2u});
        const u32 held = word(rt, self + 0x74u);
        if (held != 0u) {
            call_pointer(rt, ctx, word(rt, word(rt, held)), {held, word(rt, self + 0x70u)});
            put(rt, self + 0x74u, 0u);
            put(rt, self + 0x70u, 0u);
        }
        call(rt, ctx, 0x0886A858u, {self});
    }
    tail_call(ctx, 0x08B64654u, {self});
}

// Calls 0x0887C5A4(self+0x64), then tail-calls 0x0888119C(word(self+0x70)) with the float scale f12 as its float argument.
void func_0887E978(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x20u);
        Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        call(rt, ctx, 0x0887C5A4u, {self + 0x64u});
    }
    tail_call(ctx, 0x0888119Cu, {word(rt, self + 0x70u)});
}

// Sets the vtable 0x08CC10C8 at object, calls 0x0886AA0C(object, 2), releases the handle at object+0x74 with (handle, object+0x70) and clears both,
// then tail-calls 0x0886A858(object).
void func_0887E9B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        put(rt, object, 0x08CC10C8u);
        call(rt, ctx, 0x0886AA0Cu, {object, 2u});
        const u32 handle = word(rt, object + 0x74u);
        if (handle != 0u) {
            const u32 vtable = word(rt, handle);
            call_pointer(rt, ctx, word(rt, vtable), {handle, word(rt, object + 0x70u)});
            put(rt, object + 0x74u, 0u);
            put(rt, object + 0x70u, 0u);
        }
    }
    tail_call(ctx, 0x0886A858u, {object});
}

// Sets the vtable 0x08CC10C8 at self, calls 0x0886AA0C(self, 2), releases the handle at self+0x74 with (handle, self+0x70) and clears both, then
// tail-calls 0x0886A858(self).
void func_0887EA1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        put(rt, self, 0x08CC10C8u);
        call(rt, ctx, 0x0886AA0Cu, {self, 2u});
        const u32 owned = word(rt, self + 0x74u);
        if (owned != 0u) {
            call_pointer(rt, ctx, word(rt, word(rt, owned)), {owned, word(rt, self + 0x70u)});
            put(rt, self + 0x74u, 0u);
            put(rt, self + 0x70u, 0u);
        }
    }
    tail_call(ctx, 0x0886A858u, {self});
}

// Clears the flags at self+0x50/+0x51, then scans the text for tokens (space, comma or NUL separated): each token of up to 31 bytes is copied to a
// stack buffer, compared with 0x08CA0398 (equal clears +0x50) and 0x08CA039C (equal sets +0x51). Returns 1 when the text is empty, 0 otherwise.
void func_0887EC04(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 text = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    Saved saved(rt, ctx, frame, {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {19u, 0x2Cu}, {20u, 0x30u},
                                 {21u, 0x34u}, {22u, 0x38u}, {23u, 0x3Cu}, {30u, 0x40u}, {31u, 0x44u}});
    put8(rt, self + 0x50u, 1u);
    put8(rt, self + 0x51u, 0u);
    if (text == 0u) {
        give(ctx, 1u);
        return;
    }
    u32 cursor = text;
    for (;;) {
        u32 scan = 0u;
        for (;;) {
            const s32 c = s8_at(rt, cursor + scan);
            if (c == 0x20 || c == 0x2C || c == 0) break;
            ++scan;
        }
        const u32 terminator = cursor + scan;
        if (signed_of(scan) > 0) {
            const u32 length = scan < 0x1Fu ? scan : 0x1Fu;
            call(rt, ctx, 0x08B7C830u, {frame.at(0x0u), cursor, length});
            put8(rt, frame.at(0x0u) + length, 0u);
            call(rt, ctx, 0x08B7B8C4u, {frame.at(0x0u), 0x08CA0398u});
            if (given(ctx) == 0u) put8(rt, self + 0x50u, 0u);
            call(rt, ctx, 0x08B7B8C4u, {frame.at(0x0u), 0x08CA039Cu});
            if (given(ctx) == 0u) put8(rt, self + 0x51u, 1u);
        }
        const s32 end = s8_at(rt, terminator);
        if (end == 0) {
            give(ctx, static_cast<u32>(end));
            return;
        }
        cursor = terminator + 1u;
    }
}

// Sets the vtable 0x08CC1130 at self and 0x08CC116C at self+0x70, builds the members with 0x0886AA0C(self, 5/2/4/3), releases the handle at self+0x78
// with (handle, self+0x74) and clears both, sets self+0x70 to 0x08CC1180, calls 0x0886A858(self), then tail-calls 0x08B64654(self).
void func_0887ED48(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        put(rt, self, 0x08CC1130u);
        put(rt, self + 0x70u, 0x08CC116Cu);
        call(rt, ctx, 0x0886AA0Cu, {self, 5u});
        call(rt, ctx, 0x0886AA0Cu, {self, 2u});
        call(rt, ctx, 0x0886AA0Cu, {self, 4u});
        call(rt, ctx, 0x0886AA0Cu, {self, 3u});
        const u32 object = word(rt, self + 0x78u);
        if (object != 0u) {
            call_pointer(rt, ctx, word(rt, word(rt, object)), {object, word(rt, self + 0x74u)});
            put(rt, self + 0x78u, 0u);
            put(rt, self + 0x74u, 0u);
        }
        put(rt, self + 0x70u, 0x08CC1180u);
        call(rt, ctx, 0x0886A858u, {self});
    }
    tail_call(ctx, 0x08B64654u, {self});
}

// Clears the owner at holder+0x34 and the word at holder+0x30; when the owner was set, releases it with release_block; clears bit 0 of
// word(holder+0x38) and returns it.
void func_08880874(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
    const u32 holder = argument(ctx, 0);
    const u32 owner = word(rt, holder + 0x34u);
    put(rt, holder + 0x30u, 0u);
    put(rt, holder + 0x34u, 0u);
    if (owner != 0u) release_block(rt, ctx, owner);
    const u32 flags = word(rt, holder + 0x38u) & ~1u;
    put(rt, holder + 0x38u, flags);
    give(ctx, flags);
}

} // namespace st_0887D364
} // namespace gt::game

GT_DECOMP(0x0887D364u, gt::game::st_0887D364::func_0887D364, gt::ReturnKind::Word);
GT_DECOMP(0x0887E430u, gt::game::st_0887D364::func_0887E430, gt::ReturnKind::Word);
GT_DECOMP(0x0887E630u, gt::game::st_0887D364::func_0887E630, gt::ReturnKind::Word);
GT_DECOMP(0x0887E690u, gt::game::st_0887D364::func_0887E690, gt::ReturnKind::Word);
GT_DECOMP(0x0887E7C0u, gt::game::st_0887D364::func_0887E7C0, gt::ReturnKind::Word);
GT_DECOMP(0x0887E908u, gt::game::st_0887D364::func_0887E908, gt::ReturnKind::Word);
GT_DECOMP(0x0887E978u, gt::game::st_0887D364::func_0887E978, gt::ReturnKind::Word);
GT_DECOMP(0x0887E9B4u, gt::game::st_0887D364::func_0887E9B4, gt::ReturnKind::Word);
GT_DECOMP(0x0887EA1Cu, gt::game::st_0887D364::func_0887EA1C, gt::ReturnKind::Word);
GT_DECOMP(0x0887EC04u, gt::game::st_0887D364::func_0887EC04, gt::ReturnKind::Word);
GT_DECOMP(0x0887ED48u, gt::game::st_0887D364::func_0887ED48, gt::ReturnKind::Word);
GT_DECOMP(0x08880874u, gt::game::st_0887D364::func_08880874, gt::ReturnKind::Word);
