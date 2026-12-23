// Structured rewrites of functions from 08A6B418 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A6B418 {

using namespace gt::game::structured;

namespace {

// Drops one reference on the reference-counted text whose header is 0xC bytes before `data`; the shared empty string
// (0x08D74FD0) is never counted. v0 is the empty string's header address when nothing was called.
static void release_text_373(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    constexpr u32 kEmptyString = 0x08D74FD0u;
    const u32 header = data - 0xCu;
    give(ctx, kEmptyString);
    if (header == kEmptyString) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, scratch});
    }
}

} // namespace

// Destructor of an object: installs vtable 0x08CD2338, runs 0x08A6AFBC, unlinks the node at self+0x1C (through
// 0x08B60804 / 0x08B8542C unless it is the list head 0x08D74FD0), then 0x08A72308(self) and frees self (0x24 bytes).
void func_08A6B418(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, 0x08CD2338u);
    call(rt, ctx, 0x08A6AFBCu, {self});
    const u32 link = word(rt, self + 0x1Cu);
    const u32 node = link - 0xCu;
    if (node != 0x08D74FD0u) {
        if (signed_of(call(rt, ctx, 0x08B60804u, {link - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B8542Cu, {node, frame.at(0u)});
        }
    }
    call(rt, ctx, 0x08A72308u, {self});
    call(rt, ctx, 0x08A5BC54u, {self, 0x24u, 4u});
}

// Looks up `name` (a1) in the table at *this (a0): builds a temporary string and holder, asks 0x08A8220C for the
// result, destroys the holder and releases the string; v0 = the result.
void func_08A6BBE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 text = frame.at(4u);
    const u32 holder = frame.at(8u);
    const u32 object = word(rt, self);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB05D8u});
    call(rt, ctx, 0x08B85EB8u, {text, name, frame.at(1u)});
    call(rt, ctx, 0x08A6D2D4u, {holder, text});
    const u32 result = call(rt, ctx, 0x08A8220Cu, {object, holder});
    call(rt, ctx, 0x08A5B9ECu, {holder});
    release_text_373(rt, ctx, word(rt, text), frame.at(0u));
    give(ctx, result);
}

// Builds a temporary string and holder from `name` (a1) and calls the virtual +0x98 method of *this (a0) with the
// holder; destroys the holder and releases the string; v0 = the method's result.
void func_08A6BE64(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 text = frame.at(4u);
    const u32 holder = frame.at(8u);
    const u32 object = word(rt, self);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB05D8u});
    const u32 function = word(rt, word(rt, object) + 0x98u);
    call(rt, ctx, 0x08B85EB8u, {text, name, frame.at(1u)});
    call(rt, ctx, 0x08A6D2D4u, {holder, text});
    const u32 result = call(rt, ctx, function, {object, holder});
    call(rt, ctx, 0x08A5B9ECu, {holder});
    release_text_373(rt, ctx, word(rt, text), frame.at(0u));
    give(ctx, result);
}

// When a2 is zero: builds a handle (0x08A6C410), an integer object from 0x08A6BFCC(handle) and moves it into self
// (a0) unless it is the temporary; releases both. Nothing when a2 is not zero.
void func_08A6C620(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flag = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 handle_holder = frame.at(0u);
    const u32 object_holder = frame.at(4u);
    if (flag != 0u) return;
    call(rt, ctx, 0x08A6C410u, {handle_holder});
    const u32 handle = word(rt, handle_holder);
    if (handle == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB0754u});
    const u32 value = call(rt, ctx, 0x08A6BFCCu, {handle});
    call(rt, ctx, 0x08A85B1Cu, {object_holder, value});
    if (self != object_holder) call(rt, ctx, 0x08A5BAD8u, {self, word(rt, object_holder)});
    call(rt, ctx, 0x08A5B9ECu, {object_holder});
    call(rt, ctx, 0x08A5B9ECu, {handle_holder});
}

// Only for mode (a2) 1: takes a handle (0x08A6C410), calls the virtual +0xC of the source in *a3 into a text slot,
// hands it to 0x08A6C5C8, releases the text and the handle. Returns 1 for any other mode, otherwise the last call's v0.
void func_08A6DE64(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 2);
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 text = frame.at(4u);
    const u32 handle_holder = frame.at(8u);
    give(ctx, 1u);
    if (mode != 1u) return;
    call(rt, ctx, 0x08A6C410u, {handle_holder});
    const u32 handle = word(rt, handle_holder);
    if (handle == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB0754u});
    const u32 source = word(rt, holder);
    if (source == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB06B8u});
    call(rt, ctx, word(rt, word(rt, source) + 0xCu), {text, source});
    call(rt, ctx, 0x08A6C5C8u, {handle, text});
    release_text_373(rt, ctx, word(rt, text), frame.at(0u));
    call(rt, ctx, 0x08A5B9ECu, {handle_holder});
}

// Two-mode assignment into a holder's +0x14 slot: mode 0 releases the target (a0) and resets it from the holder found by
// 0x08A70338(a1); mode 1 copies `value` (a3) into the holder and assigns it; other modes return 1.
void func_08A7051C(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 value = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 temporary = frame.at(4u);
    if (mode == 0u) {
        const u32 target_holder = frame.at(8u);
        call(rt, ctx, 0x08A70338u, {target_holder, name});
        const u32 holder = word(rt, target_holder);
        if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB0928u});
        if (target != holder + 0x14u) call(rt, ctx, 0x08A5BAD8u, {target, word(rt, holder + 0x14u)});
        call(rt, ctx, 0x08A5B9ECu, {target_holder});
        return;
    }
    if (mode != 1u) {
        give(ctx, 1u);
        return;
    }
    call(rt, ctx, 0x08A70338u, {temporary, name});
    const u32 holder = word(rt, temporary);
    if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB0928u});
    call(rt, ctx, 0x08A71E70u, {frame.at(0u), value});
    if (holder + 0x14u != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {holder + 0x14u, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    call(rt, ctx, 0x08A5B9ECu, {temporary});
}

// Destructor of an object: sets vtable 0x08CCD860, unlinks the node at self+0x18 (0x08B60804 / 0x08B8542C unless the
// list head), destroys self+0x14, runs 0x08A780B0(self) and frees self (0x1C bytes).
void func_08A70940(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, 0x08CCD860u);
    const u32 link = word(rt, self + 0x18u);
    const u32 node = link - 0xCu;
    if (node != 0x08D74FD0u) {
        if (signed_of(call(rt, ctx, 0x08B60804u, {link - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B8542Cu, {node, frame.at(0u)});
        }
    }
    call(rt, ctx, 0x08A5B9ECu, {self + 0x14u});
    call(rt, ctx, 0x08A780B0u, {self});
    call(rt, ctx, 0x08A5BC54u, {self, 0x1Cu, 4u});
}

// Sets vtable 0x08CCD860, unlinks the node at self+0x18 (unless the list head 0x08D74FD0), destroys self+0x14 and runs
// 0x08A780B0(self).
void func_08A709CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 link = word(rt, self + 0x18u);
    const u32 node = link - 0xCu;
    put(rt, self, 0x08CCD860u);
    if (node != 0x08D74FD0u) {
        if (signed_of(call(rt, ctx, 0x08B60804u, {link - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B8542Cu, {node, frame.at(0u)});
        }
    }
    call(rt, ctx, 0x08A5B9ECu, {self + 0x14u});
    call(rt, ctx, 0x08A780B0u, {self});
}

// Calls virtual +0x11C on the object at self+0x14 when set, resets that slot to 0x08A71E18(sp, 0x08CF6ED8) and drops the
// temporary, then calls 0x08C24A70(self+0x18, word, word+4).
void func_08A71214(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 slot = self + 0x14u;
    const u32 object = word(rt, slot);
    if (object != 0u) call_virtual(rt, ctx, object, 0x11Cu, {object});
    call(rt, ctx, 0x08A71E18u, {frame.at(0u), 0x08CF6ED8u});
    if (slot != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {slot, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    call(rt, ctx, 0x08C24A70u, {self + 0x18u, word(rt, self + 0x18u), word(rt, self + 0x1Cu)});
}

// Two-mode assignment like 08A7051C but with holder lookup 0x08A70F28 and assert name 0x08CB0A14: mode 0 releases the
// target (a0) and resets it, mode 1 copies `value` (a3) into the holder and assigns it; other modes return 1.
void func_08A71294(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 value = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 temporary = frame.at(4u);
    if (mode == 0u) {
        const u32 target_holder = frame.at(8u);
        call(rt, ctx, 0x08A70F28u, {target_holder, name});
        const u32 holder = word(rt, target_holder);
        if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB0A14u});
        if (target != holder + 0x14u) call(rt, ctx, 0x08A5BAD8u, {target, word(rt, holder + 0x14u)});
        call(rt, ctx, 0x08A5B9ECu, {target_holder});
        return;
    }
    if (mode != 1u) {
        give(ctx, 1u);
        return;
    }
    call(rt, ctx, 0x08A70F28u, {temporary, name});
    const u32 holder = word(rt, temporary);
    if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB0A14u});
    call(rt, ctx, 0x08A71E70u, {frame.at(0u), value});
    if (holder + 0x14u != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {holder + 0x14u, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    call(rt, ctx, 0x08A5B9ECu, {temporary});
}

// Destructor of an object: sets vtable 0x08CCD748, calls 0x08C249F8(word at self+0x18, word at self+0x1C, sp), frees
// the array at self+0x18 when set, destroys self+0x14, runs 0x08A780B0(self) and frees self (0x24 bytes).
void func_08A7161C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, 0x08CCD748u);
    call(rt, ctx, 0x08C249F8u, {word(rt, self + 0x18u), word(rt, self + 0x1Cu), frame.at(0u)});
    const u32 first = word(rt, self + 0x18u);
    give(ctx, first);
    if (first != 0u) call(rt, ctx, 0x08A5BC54u, {first, word(rt, self + 0x20u) - first, 4u});
    call(rt, ctx, 0x08A5B9ECu, {self + 0x14u});
    call(rt, ctx, 0x08A780B0u, {self});
    call(rt, ctx, 0x08A5BC54u, {self, 0x24u, 4u});
}

} // namespace st_08A6B418
} // namespace gt::game

GT_DECOMP(0x08A6B418u, gt::game::st_08A6B418::func_08A6B418, gt::ReturnKind::Word);
GT_DECOMP(0x08A6BBE8u, gt::game::st_08A6B418::func_08A6BBE8, gt::ReturnKind::Word);
GT_DECOMP(0x08A6BE64u, gt::game::st_08A6B418::func_08A6BE64, gt::ReturnKind::Word);
GT_DECOMP(0x08A6C620u, gt::game::st_08A6B418::func_08A6C620, gt::ReturnKind::Word);
GT_DECOMP(0x08A6DE64u, gt::game::st_08A6B418::func_08A6DE64, gt::ReturnKind::Word);
GT_DECOMP(0x08A7051Cu, gt::game::st_08A6B418::func_08A7051C, gt::ReturnKind::Word);
GT_DECOMP(0x08A70940u, gt::game::st_08A6B418::func_08A70940, gt::ReturnKind::Word);
GT_DECOMP(0x08A709CCu, gt::game::st_08A6B418::func_08A709CC, gt::ReturnKind::Word);
GT_DECOMP(0x08A71214u, gt::game::st_08A6B418::func_08A71214, gt::ReturnKind::Word);
GT_DECOMP(0x08A71294u, gt::game::st_08A6B418::func_08A71294, gt::ReturnKind::Word);
GT_DECOMP(0x08A7161Cu, gt::game::st_08A6B418::func_08A7161C, gt::ReturnKind::Word);
