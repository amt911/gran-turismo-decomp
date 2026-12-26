// Structured rewrites of functions from 08A64840 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Constructor-like initialiser: sets vtable 0x08CD2B38 at self, runs 0x08A64554(self), then tail-calls 0x08A5BB84(self, 0xC).
GT_FUNCTION(0x08A64840u, func_08A64840, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CD2B38u);
        func_08A64554(game, self);
    }
    func_08A5BB84(game, self);
}

// Constructor-like initialiser: 0x08A644FC(self, 0x11, arg1), then vtable 0x08CD2B38 at self.
GT_FUNCTION(0x08A64898u, func_08A64898, Void, (Game &game, u32 self, u32 second)) {
    Frame frame(game, 0x10u);
    func_08A644FC(game, self, 0x11u, second);
    put(game, self, 0x08CD2B38u);
}

// Constructor-like initialiser: 0x08A644FC(self, 2, arg1), then vtable 0x08CD28E0 at self.
GT_FUNCTION(0x08A64B44u, func_08A64B44, Void, (Game &game, u32 self, u32 second)) {
    Frame frame(game, 0x10u);
    func_08A644FC(game, self, 2u, second);
    put(game, self, 0x08CD28E0u);
}

// Sets vtable 0x08CD29A8 at self, destroys the members at self+0x18 and self+0xC, builds self+8, then sets vtable 0x08CD3638.
GT_FUNCTION(0x08A65494u, func_08A65494, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CD29A8u);
    gt_core_holder_destroy(game, self + 0x18u);
    func_08A75A88(game, self + 0xCu);
    func_08A69D68(game, self + 8u);
    put(game, self, 0x08CD3638u);
    return 0x08CD3638u;
}

// Sets vtable 0x08CD2A48 at self, builds self+0x18 and self+0x14, destroys self+8, then sets vtable 0x08CD3638.
GT_FUNCTION(0x08A65894u, func_08A65894, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CD2A48u);
    func_08A69D68(game, self + 0x18u);
    func_08A69D68(game, self + 0x14u);
    func_08A75A88(game, self + 8u);
    put(game, self, 0x08CD3638u);
    return 0x08CD3638u;
}

// Sets vtable 0x08CD2E08 at self, builds self+8, sets vtable 0x08CD3638, then tail-calls 0x08A5BB84(self, 0x14).
GT_FUNCTION(0x08A66D24u, func_08A66D24, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CD2E08u);
        func_08A75A88(game, self + 8u);
        put(game, self, 0x08CD3638u);
    }
    func_08A5BB84(game, self);
}

// Object initialiser: calls 0x08B85EB8(sp+4, 0x08CB0428), virtual slot 0x108 of self's vtable, 0x08A701B8, stores the result
// at self+0x38 (releasing the old weak reference) and registers four pairs of handlers.
GT_FUNCTION(0x08A69208u, func_08A69208, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 buffer = frame.at(4u);
    const u32 table = word(game, self);
    const u32 method = word(game, table + 0x108u);
    func_08B85EB8(game, buffer, 0x08CB0428u, frame.at(0x1u));
    call_pointer(game, method, {self, buffer});
    const u32 slot_value = word(game, frame.at(4u));
    const u32 body = slot_value - 0xCu;
    if (body != 0x08D74FD0u) {
        const u32 remaining = func_08B60804(game, slot_value - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(remaining) <= 0) func_08B8542C(game, body);
    }
    const u32 object = func_08A701B8(game);
    if (object != 0u) gt_core_object_retain_weak(game, object);
    const u32 old = word(game, self + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, self + 0x38u, object);
    func_08B8850C(game, self, 0x08CF6F14u, 0x08A69144u);
    func_08B8A004(game, self, 0x08CF6F24u, 0x08A68FF4u);
    func_08B87108(game, self, 0x08CB0434u, 0x08A69420u);
    return func_08B87108(game, self, 0x08CB0440u, 0x08A6933Cu);
}

// Handler (a0, a1, mode=a2, holder=a3): returns 1 unless mode == 1; then fills sp+8 via 0x08A68F54, checks it and the holder's
// object, calls virtual slot 0xC into sp+4, passes it to 0x08A68E00, releases the sp+4 object and destroys sp+8.
GT_FUNCTION(0x08A6933Cu, adhoc_init_265208_writeLine, Word, (Game &game, u32, u32 arg1, u32 mode, u32 holder)) {
    Frame frame(game, 0x30u);
    if (mode != 1u) return 1u;
    const u32 target = frame.at(8u);
    const u32 value = frame.at(4u);
    func_08A68F54(game, target, arg1);
    const u32 handle = word(game, target);
    if (handle == 0u) gt_core_null_object_check(game);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 table = word(game, object);
    const u32 method = word(game, table + 0xCu);
    call_pointer(game, method, {value, object});
    func_08A68E00(game, handle, value);
    const u32 data = word(game, value);
    const u32 header = data - 0xCu;
    if (header != 0x08D74FD0u) {
        const u32 answer = func_08B60804(game, data - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(answer) <= 0) func_08B8542C(game, header);
    }
    return gt_core_holder_destroy(game, target);
}

// Handler (a0, a1, mode=a2, holder=a3): returns 1 unless mode == 1; then fills sp+8 via 0x08A68F54, checks it and the holder's
// object, calls virtual slot 0xC into sp+4, normalises the object if the word at -4 is non-negative, passes the byte at sp+4
// to 0x08A68D78, releases the sp+4 object and destroys sp+8.
GT_FUNCTION(0x08A69420u, adhoc_init_265208_writeChar, Word, (Game &game, u32, u32 a1, u32 mode, u32 holder)) {
    Frame frame(game, 0x30u);
    if (mode != 1u) return 1u;
    const u32 target = frame.at(8u);
    const u32 value = frame.at(4u);
    func_08A68F54(game, target, a1);
    const u32 handle = word(game, target);
    if (handle == 0u) gt_core_null_object_check(game);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 table = word(game, object);
    const u32 method = word(game, table + 0xCu);
    call_pointer(game, method, {value, object});
    u32 data = word(game, value);
    if (static_cast<s32>(word(game, data - 4u)) >= 0) {
        func_08B88FF8(game, value);
        data = word(game, value);
    }
    func_08A68D78(game, handle, static_cast<u32>(s8_at(game, data)));
    const u32 slot_value = word(game, value);
    const u32 body = slot_value - 0xCu;
    if (body != 0x08D74FD0u) {
        const u32 remaining = func_08B60804(game, slot_value - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(remaining) <= 0) func_08B8542C(game, body);
    }
    return gt_core_holder_destroy(game, target);
}

// Message handler: logs object with 0x08CFF060, releases the object's body (word at object+4 minus 0xC, not 0x08D74FD0)
// and then calls 0x08A69528(object, 0xC) when object is not null; v0 is 0x08D70000 for a null object.
GT_FUNCTION(0x08A69CBCu, func_08A69CBC, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    func_08AACD84(game, 0x08CFF060u, object);
    if (object != 0u) {
        const u32 buffer = word(game, object + 4u);
        const u32 body = buffer - 0xCu;
        if (body != 0x08D74FD0u) {
            const u32 remaining = func_08B60804(game, buffer - 4u, 0xFFFFFFFFu);
            if (static_cast<s32>(remaining) <= 0) func_08B8542C(game, body);
        }
        func_08A69528(game, object);
    }
}

// Moves the object's record at self+0x1C into a local slot (initially the shared empty body + 0xC) via 0x08BEEF60, releases
// the slot's body (not 0x08D74FD0), then clears self+0x20.
GT_FUNCTION(0x08A6AFBCu, func_08A6AFBC, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(4u);
    put(game, slot, 0x08D74FD0u + 0xCu);
    func_08BEEF60(game, slot, self + 0x1Cu);
    const u32 slot_value = word(game, slot);
    const u32 body = slot_value - 0xCu;
    if (body != 0x08D74FD0u) {
        const u32 remaining = func_08B60804(game, slot_value - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(remaining) <= 0) func_08B8542C(game, body);
    }
    put(game, self + 0x20u, 0u);
}

} // namespace gt::game
