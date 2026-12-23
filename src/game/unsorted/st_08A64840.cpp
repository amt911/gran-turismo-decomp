// Structured rewrites of functions from 08A64840 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A64840 {

using namespace gt::game::structured;

// Constructor-like initialiser: sets vtable 0x08CD2B38 at self, runs 0x08A64554(self), then tail-calls 0x08A5BB84(self, 0xC).
void func_08A64840(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CD2B38u);
        call(rt, ctx, 0x08A64554u, {self});
    }
    tail_call(ctx, 0x08A5BB84u, {self, 0xCu});
}

// Constructor-like initialiser: 0x08A644FC(self, 0x11, arg1), then vtable 0x08CD2B38 at self.
void func_08A64898(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A644FCu, {self, 0x11u, second});
    give(ctx, 0x08CD2B38u);
    put(rt, self, 0x08CD2B38u);
}

// Constructor-like initialiser: 0x08A644FC(self, 2, arg1), then vtable 0x08CD28E0 at self.
void func_08A64B44(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A644FCu, {self, 2u, second});
    give(ctx, 0x08CD28E0u);
    put(rt, self, 0x08CD28E0u);
}

// Sets vtable 0x08CD29A8 at self, destroys the members at self+0x18 and self+0xC, builds self+8, then sets vtable 0x08CD3638.
void func_08A65494(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put(rt, self, 0x08CD29A8u);
    call(rt, ctx, guest::holder_destroy, {self + 0x18u});
    call(rt, ctx, 0x08A75A88u, {self + 0xCu});
    call(rt, ctx, 0x08A69D68u, {self + 8u});
    give(ctx, 0x08CD3638u);
    put(rt, self, 0x08CD3638u);
}

// Sets vtable 0x08CD2A48 at self, builds self+0x18 and self+0x14, destroys self+8, then sets vtable 0x08CD3638.
void func_08A65894(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put(rt, self, 0x08CD2A48u);
    call(rt, ctx, 0x08A69D68u, {self + 0x18u});
    call(rt, ctx, 0x08A69D68u, {self + 0x14u});
    call(rt, ctx, 0x08A75A88u, {self + 8u});
    give(ctx, 0x08CD3638u);
    put(rt, self, 0x08CD3638u);
}

// Sets vtable 0x08CD2E08 at self, builds self+8, sets vtable 0x08CD3638, then tail-calls 0x08A5BB84(self, 0x14).
void func_08A66D24(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CD2E08u);
        call(rt, ctx, 0x08A75A88u, {self + 8u});
        put(rt, self, 0x08CD3638u);
    }
    tail_call(ctx, 0x08A5BB84u, {self, 0x14u});
}

// Constructor: stores byte 0x26 at self+4, sets vtable 0x08CD2E80, builds self+8 and clears self+0x14.
void func_08A670C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put8(rt, self + 4u, 0x26u);
    give(ctx, 0x08CD2E80u);
    const u32 byte = word(rt, self + 4u);
    put(rt, self, 0x08CD2E80u);
    const u32 masked = with_bit_field(byte, 0u, 8u, 24u);
    call(rt, ctx, 0x08A75D04u, {self + 8u});
    put(rt, self + 4u, masked);
    put(rt, self + 0x14u, 0u);
}

// Object initialiser: calls 0x08B85EB8(sp+4, 0x08CB0428), virtual slot 0x108 of self's vtable, 0x08A701B8, stores the result
// at self+0x38 (releasing the old weak reference) and registers four pairs of handlers.
void func_08A69208(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = argument(ctx, 0);
    const u32 buffer = frame.at(4u);
    const u32 table = word(rt, self);
    const u32 method = word(rt, table + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {buffer, 0x08CB0428u, frame.at(0x1u)});
    give(ctx, method);
    call(rt, ctx, method, {self, buffer});
    const u32 slot_value = word(rt, frame.at(4u));
    const u32 body = slot_value - 0xCu;
    if (body != 0x08D74FD0u) {
        const u32 remaining = call(rt, ctx, 0x08B60804u, {slot_value - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(remaining) <= 0) call(rt, ctx, 0x08B8542Cu, {body, frame.at(0u)});
    }
    const u32 object = call(rt, ctx, 0x08A701B8u);
    if (object != 0u) call(rt, ctx, guest::object_retain_weak, {object});
    const u32 old = word(rt, self + 0x38u);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});
    put(rt, self + 0x38u, object);
    call(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x08A69144u});
    call(rt, ctx, 0x08B8A004u, {self, 0x08CF6F24u, 0x08A68FF4u});
    call(rt, ctx, 0x08B87108u, {self, 0x08CB0434u, 0x08A69420u});
    call(rt, ctx, 0x08B87108u, {self, 0x08CB0440u, 0x08A6933Cu});
}

// Handler (a0, a1, mode=a2, holder=a3): returns 1 unless mode == 1; then fills sp+8 via 0x08A68F54, checks it and the holder's
// object, calls virtual slot 0xC into sp+4, passes it to 0x08A68E00, releases the sp+4 object and destroys sp+8.
void func_08A6933C(Runtime &rt, AllegrexContext &ctx) {
    const u32 arg1 = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    give(ctx, 1u);
    if (mode != 1u) return;
    const u32 target = frame.at(8u);
    const u32 value = frame.at(4u);
    call(rt, ctx, 0x08A68F54u, {target, arg1});
    const u32 handle = word(rt, target);
    if (handle == 0u) call(rt, ctx, guest::null_object_check, {0x08CB041Cu});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB03B8u});
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + 0xCu);
    give(ctx, method);
    call(rt, ctx, method, {value, object});
    call(rt, ctx, 0x08A68E00u, {handle, value});
    const u32 data = word(rt, value);
    const u32 header = data - 0xCu;
    if (header != 0x08D74FD0u) {
        call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(given(ctx)) <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    call(rt, ctx, guest::holder_destroy, {target});
}

// Handler (a0, a1, mode=a2, holder=a3): returns 1 unless mode == 1; then fills sp+8 via 0x08A68F54, checks it and the holder's
// object, calls virtual slot 0xC into sp+4, normalises the object if the word at -4 is non-negative, passes the byte at sp+4
// to 0x08A68D78, releases the sp+4 object and destroys sp+8.
void func_08A69420(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 2);
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    give(ctx, 1u);
    if (mode != 1u) return;
    const u32 target = frame.at(8u);
    const u32 value = frame.at(4u);
    call(rt, ctx, 0x08A68F54u, {target});
    const u32 handle = word(rt, target);
    if (handle == 0u) call(rt, ctx, guest::null_object_check, {0x08CB041Cu});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB03B8u});
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + 0xCu);
    give(ctx, method);
    call(rt, ctx, method, {value, object});
    u32 data = word(rt, value);
    if (static_cast<s32>(word(rt, data - 4u)) >= 0) {
        call(rt, ctx, 0x08B88FF8u, {value});
        data = word(rt, value);
    }
    call(rt, ctx, 0x08A68D78u, {handle, static_cast<u32>(s8_at(rt, data))});
    const u32 slot_value = word(rt, value);
    const u32 body = slot_value - 0xCu;
    if (body != 0x08D74FD0u) {
        const u32 remaining = call(rt, ctx, 0x08B60804u, {slot_value - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(remaining) <= 0) call(rt, ctx, 0x08B8542Cu, {body, frame.at(0u)});
    }
    call(rt, ctx, guest::holder_destroy, {target});
}

// Message handler: logs object with 0x08CFF060, releases the object's body (word at object+4 minus 0xC, not 0x08D74FD0)
// and then calls 0x08A69528(object, 0xC) when object is not null; v0 is 0x08D70000 for a null object.
void func_08A69CBC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 object = argument(ctx, 0);
    call(rt, ctx, 0x08AACD84u, {0x08CFF060u, object});
    give(ctx, 0x08D70000u);
    if (object != 0u) {
        const u32 buffer = word(rt, object + 4u);
        const u32 body = buffer - 0xCu;
        if (body != 0x08D74FD0u) {
            const u32 remaining = call(rt, ctx, 0x08B60804u, {buffer - 4u, 0xFFFFFFFFu});
            if (static_cast<s32>(remaining) <= 0) call(rt, ctx, 0x08B8542Cu, {body, frame.at(0u)});
        }
        call(rt, ctx, 0x08A69528u, {object, 0xCu});
    }
}

// Moves the object's record at self+0x1C into a local slot (initially the shared empty body + 0xC) via 0x08BEEF60, releases
// the slot's body (not 0x08D74FD0), then clears self+0x20.
void func_08A6AFBC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = argument(ctx, 0);
    const u32 slot = frame.at(4u);
    put(rt, slot, 0x08D74FD0u + 0xCu);
    call(rt, ctx, 0x08BEEF60u, {slot, self + 0x1Cu});
    const u32 slot_value = word(rt, slot);
    const u32 body = slot_value - 0xCu;
    if (body != 0x08D74FD0u) {
        const u32 remaining = call(rt, ctx, 0x08B60804u, {slot_value - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(remaining) <= 0) call(rt, ctx, 0x08B8542Cu, {body, frame.at(0u)});
    }
    put(rt, self + 0x20u, 0u);
}

} // namespace st_08A64840
} // namespace gt::game

GT_DECOMP(0x08A64840u, gt::game::st_08A64840::func_08A64840, gt::ReturnKind::Word);
GT_DECOMP(0x08A64898u, gt::game::st_08A64840::func_08A64898, gt::ReturnKind::Word);
GT_DECOMP(0x08A64B44u, gt::game::st_08A64840::func_08A64B44, gt::ReturnKind::Word);
GT_DECOMP(0x08A65494u, gt::game::st_08A64840::func_08A65494, gt::ReturnKind::Word);
GT_DECOMP(0x08A65894u, gt::game::st_08A64840::func_08A65894, gt::ReturnKind::Word);
GT_DECOMP(0x08A66D24u, gt::game::st_08A64840::func_08A66D24, gt::ReturnKind::Word);
GT_DECOMP(0x08A670C0u, gt::game::st_08A64840::func_08A670C0, gt::ReturnKind::Word);
GT_DECOMP(0x08A69208u, gt::game::st_08A64840::func_08A69208, gt::ReturnKind::Word);
GT_DECOMP(0x08A6933Cu, gt::game::st_08A64840::func_08A6933C, gt::ReturnKind::Word);
GT_DECOMP(0x08A69420u, gt::game::st_08A64840::func_08A69420, gt::ReturnKind::Word);
GT_DECOMP(0x08A69CBCu, gt::game::st_08A64840::func_08A69CBC, gt::ReturnKind::Word);
GT_DECOMP(0x08A6AFBCu, gt::game::st_08A64840::func_08A6AFBC, gt::ReturnKind::Word);
