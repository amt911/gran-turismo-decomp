// Functions that share the helpers of this file.
#include "gt/functions/0890.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void own_count_up(Runtime &rt, u32 control) {
    put(rt, control + 4u, word(rt, control + 4u) + 1u);
}

void release_control(Game &game, u32 control) {
    if (control == 0u) return;
    const u32 uses = word(game, control + 4u);
    put(game, control + 4u, uses - 1u);
    if (uses != 1u) return;
    call_virtual(game, control, 8u, {control});
    const u32 weak = word(game, control + 8u);
    put(game, control + 8u, weak - 1u);
    if (weak != 1u) return;
    call_virtual(game, control, 0xCu, {control});
}

void assign_control(Game &game, u32 slot, u32 control) {
    if (control == word(game, slot)) return;
    if (control != 0u) own_count_up(game, control);
    release_control(game, word(game, slot));
    put(game, slot, control);
}

} // namespace

// func_08BD7974(request): a request's receiving step (state +4: 0 starts it with func_08AC0764 and becomes 0x6A; 0x6A
// waits until the transfer (+8)->+0xA8 is done). Its size (+0xB8) goes to +0x6C; func_08AC03E0 reads the 0xC4-byte header
// to +0x78, the body size (+0xE4, or the whole size) to +0x70 and the rest to +0x74. A body buffer of +0x70 bytes from
// the pool (func_08B2CB18 on the store func_089624EC(+0x44) gives, under its lock +0x6C) becomes a shared object (a
// 0x18-byte control block, vtable 0x08CC2F90, holding the buffer and the store; func_08BBD3B4 frees the buffer when
// that fails, func_08B8E380 links it) kept at +0x13C / +0x140; the rest gets one from func_08BD75B4(.., store
// func_089624F4(+0x44), size, 0x80) at +0x144 / +0x148. The header is copied to the body, both parts are read
// (func_08AC03E0), func_08AC0618 runs, and the request is handed on: func_0890AE00(+0x68, ...) when set (refusal ends
// here), then func_08909FC8(+0x40, &body, &rest). The frame's own shared pair from func_08BD7468 is released last.
GT_FUNCTION(0x08BD7974u, func_08BD7974, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x50u);
    const auto sp = [&](u32 offset) { return frame.at(offset); };
    func_08BD7468(game, sp(0x10u), self);
    call_virtual(game, self, 0xCu, {self, 0u});
    const auto done = [&]() { release_control(game, word(game, sp(0x14u))); };
    const u32 state = word(game, self + 4u);
    if (state == 0u) {
        put(game, self + 4u, 0x6Au);
        func_08AC0764(game, self, 0u, word(game, self + 0x54u), 1u, word(game, self + 0x64u), sp(0x10u));
        { done(); return; }
    }
    if (state != 0x6Au) { done(); return; }
    const u32 transfer = word(game, self + 8u) + 0xA8u;
    if (word(game, transfer) != 0u) { done(); return; }
    put(game, self + 0x6Cu, word(game, transfer + 0x10u));
    const u32 header = self + 0x78u;
    if (func_08AC03E0(game, self, header, 0xC4u, 0u) == 0u) { done(); return; }
    const u32 body_size = word(game, self + 0xE4u);
    put(game, self + 0x70u, body_size);
    if (body_size == 0u) put(game, self + 0x70u, word(game, self + 0x6Cu));
    put(game, self + 0x74u, word(game, self + 0x6Cu) - word(game, self + 0x70u));
    const u32 stores = self + 0x44u;
    const u32 store = func_089624EC(game, stores);
    const u32 pool = word(game, store);
    const u32 body = self + 0x13Cu;
    if (pool == 0u) {
        put(game, sp(8u), 0u);
        put(game, sp(0xCu), 0u);
    } else {
        func_08B34888(game, pool + 0x6Cu);
        const u32 buffer = func_08B2CB18(game, pool + 8u, word(game, self + 0x70u), 0x80u);
        func_08B34B24(game, pool + 0x6Cu);
        const u32 owner_control = word(game, store + 4u);
        const u32 owner = word(game, store);
        if (owner_control != 0u) {  // a local copy and two for the control block's arguments
            own_count_up(game, owner_control);
            own_count_up(game, owner_control);
            own_count_up(game, owner_control);
        }
        put(game, sp(8u), buffer);
        const u32 control = static_cast<u32>(func_08B62344(game, 0x18u));
        put(game, control + 4u, 1u);
        put(game, control, 0x08CC2F90u);
        put(game, control + 8u, 1u);
        put(game, control + 0xCu, buffer);
        put(game, control + 0x10u, owner);
        put(game, control + 0x14u, owner_control);
        if (owner_control != 0u) own_count_up(game, owner_control);
        put(game, sp(0xCu), control);
        release_control(game, owner_control);
        if (word(game, sp(0xCu)) == 0u) (void)func_08BBD3B4(game, owner, buffer);
        release_control(game, owner_control);
        func_08B8E380(game, sp(0xCu), buffer, buffer);
        release_control(game, owner_control);
    }
    // body = the new pair (a counted copy, assigned, then the copy and the original released)
    const u32 made = word(game, sp(0xCu));
    if (made != 0u) own_count_up(game, made);
    put(game, body, word(game, sp(8u)));
    assign_control(game, body + 4u, made);
    release_control(game, made);
    release_control(game, word(game, sp(0xCu)));
    if (word(game, self + 0x74u) != 0u) {
        const u32 source = func_089624F4(game, stores);
        func_08BD75B4(game, sp(0u), source, word(game, self + 0x74u), 0x80u);
        put(game, self + 0x144u, word(game, sp(0u)));
        assign_control(game, self + 0x148u, word(game, sp(4u)));
        release_control(game, word(game, sp(4u)));
    }
    const u32 target = word(game, self + 0x13Cu);
    for (u32 at = 0u; at < 0xC4u; at += 4u) put(game, target + at, word(game, header + at));
    if (func_08AC03E0(game, self, word(game, self + 0x13Cu) + 0xC4u, word(game, self + 0x70u) - 0xC4u, 0u) == 0u) { done(); return; }
    if (word(game, self + 0x74u) != 0u &&
        func_08AC03E0(game, self, word(game, self + 0x144u), word(game, self + 0x74u), 1u) == 0u)
        { done(); return; }
    func_08AC0618(game, self);
    const u32 handler = word(game, self + 0x68u);
    if (handler != 0u && func_0890AE00(game, handler, word(game, self + 0x13Cu), word(game, self + 0x70u), word(game, self + 0x144u), word(game, self + 0x74u)) == 0u)
        { done(); return; }
    func_08909FC8(game, word(game, self + 0x40u), body, self + 0x144u);
    done();
}

} // namespace gt::game
