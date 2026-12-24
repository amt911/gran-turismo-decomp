// Structured rewrites of functions from 08A61310 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A61310 {

using namespace gt::game::structured;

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

// Object initialiser for self: formats 0x08CB033C into a text on the frame, passes it to self's virtual +0x108,
// releases the text's header, replaces the handle at self+0x38 and registers the callbacks on self.
void func_08A62010(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 text = frame.at(4u);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CB033Cu, frame.at(1u)});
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
    call(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x08A62B08u});
    call(rt, ctx, 0x08B8A004u, {self, 0x08CF6F24u, 0x08A64340u});
    call(rt, ctx, 0x08B8A004u, {self, 0x08CF6F34u, 0x08A64198u});
    call(rt, ctx, 0x08B8D51Cu, {self, 0x08CB0344u, 0x08A61E58u, 0u});
    call(rt, ctx, 0x08B87108u, {self, 0x08CB0350u, 0x08A64198u});
    call(rt, ctx, 0x08B87108u, {self, 0x08CB0358u, 0x08A642C8u});
}

// Constructor: stores byte 0x26 at self+4, sets vtable 0x08CD2E80, builds self+8 and clears self+0x14.
void func_08A670C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put8(rt, self + 4u, 0x26u);
    give(ctx, 0x08CD2E80u);
    const u32 byte = u8_at(rt, self + 4u);
    put(rt, self, 0x08CD2E80u);
    const u32 masked = with_bit_field(byte, 0u, 8u, 24u);
    call(rt, ctx, 0x08A75D04u, {self + 8u});
    put(rt, self + 4u, masked);
    put(rt, self + 0x14u, 0u);
}

// (object): initialises the object: formats a text (0x08CB0A24), passes it to virtual +0x108, releases the text,
// replaces the handle at +0x38 and registers five name/handler pairs and the two-argument pair 0x08CB0A58.
void func_08A71844(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 text = frame.at(4u);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CB0A24u, frame.at(1u)});
    call_virtual(rt, ctx, object, 0x108u, {object, text});
    const u32 data = word(rt, text);
    const u32 header = data - 0xCu;
    give(ctx, header);
    if (header != 0x08D74FD0u) {
        const u32 count = call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
        if (signed_of(count) <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    const u32 handle = call(rt, ctx, 0x08A76A94u);
    if (handle != 0u) call(rt, ctx, guest::object_retain_weak, {handle});
    const u32 old = word(rt, object + 0x38u);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});
    put(rt, object + 0x38u, handle);
    call(rt, ctx, 0x08B87108u, {object, 0x08CB0A34u, 0x08A71370u});
    call(rt, ctx, 0x08B87108u, {object, 0x08CB0A3Cu, 0x08A70F80u});
    call(rt, ctx, 0x08B87108u, {object, 0x08CB0A44u, 0x08A7150Cu});
    call(rt, ctx, 0x08B87108u, {object, 0x08CB0A48u, 0x08A70FD4u});
    call(rt, ctx, 0x08B87108u, {object, 0x08CB0A50u, 0x08A71594u});
    call(rt, ctx, 0x08B878E8u, {object, 0x08CB0A58u, 0x08A71294u, 0x08A71294u});
}

// (object): same initialisation as 0x08A71844 for another class: formats 0x08CB0AC8, replaces the handle at +0x38,
// registers four name/handler pairs and 0x08B8D51C(object, 0x08CB0AF0, 0x08A724B4, 0).
void func_08A72364(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 text = frame.at(4u);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CB0AC8u, frame.at(1u)});
    call_virtual(rt, ctx, object, 0x108u, {object, text});
    const u32 data = word(rt, text);
    const u32 header = data - 0xCu;
    give(ctx, header);
    if (header != 0x08D74FD0u) {
        const u32 count = call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
        if (signed_of(count) <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    const u32 handle = call(rt, ctx, 0x08A76A94u);
    if (handle != 0u) call(rt, ctx, guest::object_retain_weak, {handle});
    const u32 old = word(rt, object + 0x38u);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});
    put(rt, object + 0x38u, handle);
    call(rt, ctx, 0x08B87108u, {object, 0x08CB0AD0u, 0x08A71F70u});
    call(rt, ctx, 0x08B87108u, {object, 0x08CB0AD8u, 0x08A7210Cu});
    call(rt, ctx, 0x08B87108u, {object, 0x08CB0AE0u, 0x08A71EC8u});
    call(rt, ctx, 0x08B87108u, {object, 0x08CB0AE8u, 0x08A71F1Cu});
    call(rt, ctx, 0x08B8D51Cu, {object, 0x08CB0AF0u, 0x08A724B4u, 0u});
}

// (self, -, source): when word(source) is zero, resets the slot self+0x14 with 0 unless source is that slot. Otherwise,
// if the child at self+0x14 exists and its virtual +0x28 is non-zero, tail-calls the child's virtual +0x64(child, source);
// else resets the slot with word(source) unless source is that slot.
void func_08A74758(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 2);
    const u32 slot = self + 0x14u;
    const u32 value = word(rt, source);
    give(ctx, value);
    if (value != 0u) {
        const u32 child = word(rt, slot);
        if (child != 0u && call_virtual(rt, ctx, child, 0x28u, {child}) != 0u) {
            const u32 object = word(rt, slot);
            if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB0C20u});
            const u32 table = word(rt, object);
            give(ctx, table);
            const u32 target = word(rt, table + 0x64u);
            tail_call(ctx, target, {object, source});
            return;
        }
        if (source != slot) tail_call(ctx, guest::holder_reset, {slot, word(rt, source)});
        return;
    }
    if (source != slot) tail_call(ctx, guest::holder_reset, {slot, 0u});
}

} // namespace st_08A61310
} // namespace gt::game

GT_DECOMP(0x08A61310u, gt::game::st_08A61310::func_08A61310, gt::ReturnKind::Word);
GT_DECOMP(0x08A62010u, gt::game::st_08A61310::func_08A62010, gt::ReturnKind::Word);
GT_DECOMP(0x08A670C0u, gt::game::st_08A61310::func_08A670C0, gt::ReturnKind::Word);
GT_DECOMP(0x08A71844u, gt::game::st_08A61310::func_08A71844, gt::ReturnKind::Word);
GT_DECOMP(0x08A72364u, gt::game::st_08A61310::func_08A72364, gt::ReturnKind::Word);
GT_DECOMP(0x08A74758u, gt::game::st_08A61310::func_08A74758, gt::ReturnKind::Word);
