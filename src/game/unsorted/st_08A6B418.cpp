// Structured rewrites of functions from 08A6B418 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08A6.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_08A6B418
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A6B418;

// Destructor of an object: installs vtable 0x08CD2338, runs 0x08A6AFBC, unlinks the node at self+0x1C (through
// 0x08B60804 / 0x08B8542C unless it is the list head 0x08D74FD0), then 0x08A72308(self) and frees self (0x24 bytes).
GT_FUNCTION(0x08A6B418u, func_08A6B418, Void, (Game &game, Ptr<Object_08A6ACEC> self)) {
    Frame frame(game, 0x20u);
    self->f0 = 0x08CD2338u;
    func_08A6AFBC(game, self);
    const Ptr<u8> link = self->f1C.f0[0u];
    const u32 node = link - 0xCu;
    if (node != 0x08D74FD0u) {
        if (signed_of(func_08B60804(game, link - 4u, 0xFFFFFFFFu)) <= 0) {
            func_08B8542C(game, node);
        }
    }
    func_08A72308(game, pointer_cast<Object_08A71A2C>(self));
    func_08A5BC54(game, self);
}

// Builds a temporary string and holder from `name` (a1) and calls the virtual +0x98 method of *this (a0) with the
// holder; destroys the holder and releases the string; v0 = the method's result.
GT_FUNCTION(0x08A6BE64u, func_08A6BE64, Word, (Game &game, Ptr<Object_08A6BE64> self, Ptr<u8> name)) {
    Frame frame(game, 0x30u);
    const u32 text = frame.at(4u);
    const u32 holder = frame.at(8u);
    const Ptr<Object_08A6BE64_object> object = self->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 function = object->f0->f98;
    func_08B85EB8(game, text, name, frame.at(1u));
    func_08A6D2D4(game, holder, text);
    const u32 result = call_address(game, function, {object, holder}).v0;
    gt_core_holder_destroy(game, holder);
    release_text_373(game.rt, game.ctx, word(game, text), frame.at(0u));
    return result;
}

// When a2 is zero: builds a handle (0x08A6C410), an integer object from 0x08A6BFCC(handle) and moves it into self
// (a0) unless it is the temporary; releases both. Nothing when a2 is not zero.
GT_FUNCTION(0x08A6C620u, func_08A6C620, Void, (Game &game, u32 self, Ptr<Object_08808608> a1, u32 flag)) {
    Frame frame(game, 0x20u);
    const u32 handle_holder = frame.at(0u);
    const u32 object_holder = frame.at(4u);
    if (flag != 0u) return;
    func_08A6C410(game, handle_holder, a1);
    const Ptr<Object_08A6BFCC> handle = word(game, handle_holder);
    if (handle == 0u) gt_core_null_object_check(game);
    const u32 value = func_08A6BFCC(game, handle);
    adhoc_new_integer_object(game, object_holder, value);
    if (self != object_holder) gt_core_holder_reset(game, self, word(game, object_holder));
    gt_core_holder_destroy(game, object_holder);
    gt_core_holder_destroy(game, handle_holder);
}

// Only for mode (a2) 1: takes a handle (0x08A6C410), calls the virtual +0xC of the source in *a3 into a text slot,
// hands it to 0x08A6C5C8, releases the text and the handle. Returns 1 for any other mode, otherwise the last call's v0.
GT_FUNCTION(0x08A6DE64u, func_08A6DE64, Word, (Game &game, u32, Ptr<Object_08808608> a1, u32 mode, Ptr<Object_08A6DE64_3> holder)) {
    Frame frame(game, 0x30u);
    const u32 text = frame.at(4u);
    const u32 handle_holder = frame.at(8u);
    if (mode != 1u) return 1u;
    func_08A6C410(game, handle_holder, a1);
    const Ptr<Object_08A6C5C8> handle = word(game, handle_holder);
    if (handle == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A6DE64_source> source = holder->f0;
    if (source == 0u) gt_core_null_object_check(game);
    call_pointer(game, source->f0->fC, {text, source});
    func_08A6C5C8(game, handle, text);
    release_text_373(game.rt, game.ctx, word(game, text), frame.at(0u));
    return gt_core_holder_destroy(game, handle_holder);
}

// Two-mode assignment into a holder's +0x14 slot: mode 0 releases the target (a0) and resets it from the holder found by
// 0x08A70338(a1); mode 1 copies `value` (a3) into the holder and assigns it; other modes return 1.
GT_FUNCTION(0x08A7051Cu, func_08A7051C, Word, (Game &game, u32 target, u32 name, u32 mode, u32 value)) {
    Frame frame(game, 0x20u);
    const u32 temporary = frame.at(4u);
    if (mode == 0u) {
        const u32 target_holder = frame.at(8u);
        func_08A70338(game, target_holder, name);
        const Ptr<Object_08A7051C_holder> holder = word(game, target_holder);
        if (holder == 0u) gt_core_null_object_check(game);
        if (target != holder + 0x14u) gt_core_holder_reset(game, target, holder->f14);
        return gt_core_holder_destroy(game, target_holder);
    }
    if (mode != 1u) {
        return 1u;
    }
    func_08A70338(game, temporary, name);
    const u32 holder = word(game, temporary);
    if (holder == 0u) gt_core_null_object_check(game);
    func_08A71E70(game, frame.at(0u), value);
    if (holder + 0x14u != frame.at(0u)) gt_core_holder_reset(game, holder + 0x14u, word(game, frame.at(0u)));
    gt_core_holder_destroy(game, frame.at(0u));
    return gt_core_holder_destroy(game, temporary);
}

// Destructor of an object: sets vtable 0x08CCD860, unlinks the node at self+0x18 (0x08B60804 / 0x08B8542C unless the
// list head), destroys self+0x14, runs 0x08A780B0(self) and frees self (0x1C bytes).
GT_FUNCTION(0x08A70940u, func_08A70940, Void, (Game &game, Ptr<Object_08A70940> self)) {
    Frame frame(game, 0x20u);
    self->f0 = 0x08CCD860u;
    const u32 link = self->f14.f0[1u];
    const u32 node = link - 0xCu;
    if (node != 0x08D74FD0u) {
        if (signed_of(func_08B60804(game, link - 4u, 0xFFFFFFFFu)) <= 0) {
            func_08B8542C(game, node);
        }
    }
    gt_core_holder_destroy(game, address_of(self->f14));
    func_08A780B0(game, pointer_cast<Object_0881C378>(self));
    func_08A5BC54(game, self);
}

// Sets vtable 0x08CCD860, unlinks the node at self+0x18 (unless the list head 0x08D74FD0), destroys self+0x14 and runs
// 0x08A780B0(self).
GT_FUNCTION(0x08A709CCu, func_08A709CC, Word, (Game &game, Ptr<Object_08A70940> self)) {
    Frame frame(game, 0x20u);
    const u32 link = self->f14.f0[1u];
    const u32 node = link - 0xCu;
    self->f0 = 0x08CCD860u;
    if (node != 0x08D74FD0u) {
        if (signed_of(func_08B60804(game, link - 4u, 0xFFFFFFFFu)) <= 0) {
            func_08B8542C(game, node);
        }
    }
    gt_core_holder_destroy(game, address_of(self->f14));
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

// Calls virtual +0x11C on the object at self+0x14 when set, resets that slot to 0x08A71E18(sp, 0x08CF6ED8) and drops the
// temporary, then calls 0x08C24A70(self+0x18, word, word+4).
GT_FUNCTION(0x08A71214u, func_08A71214, Word, (Game &game, Ptr<Object_08A71214> self)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08A71214_slot> slot = address_of(self->f14);
    const u32 object = slot->f0;
    if (object != 0u) call_virtual(game, object, 0x11Cu, {object});
    func_08A71E18(game, frame.at(0u), 0x08CF6ED8u);
    if (slot != frame.at(0u)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(slot), word(game, frame.at(0u)));
    gt_core_holder_destroy(game, frame.at(0u));
    return func_08C24A70(game, address_of(self->f18), self->f18.f0, self->f18.f4);
}

// Two-mode assignment like 08A7051C but with holder lookup 0x08A70F28 and assert name 0x08CB0A14: mode 0 releases the
// target (a0) and resets it, mode 1 copies `value` (a3) into the holder and assigns it; other modes return 1.
GT_FUNCTION(0x08A71294u, func_08A71294, Word, (Game &game, u32 target, u32 name, u32 mode, u32 value)) {
    Frame frame(game, 0x20u);
    const u32 temporary = frame.at(4u);
    if (mode == 0u) {
        const u32 target_holder = frame.at(8u);
        func_08A70F28(game, target_holder, name);
        const Ptr<Object_08A71294_holder> holder = word(game, target_holder);
        if (holder == 0u) gt_core_null_object_check(game);
        if (target != holder + 0x14u) gt_core_holder_reset(game, target, holder->f14);
        return gt_core_holder_destroy(game, target_holder);
    }
    if (mode != 1u) {
        return 1u;
    }
    func_08A70F28(game, temporary, name);
    const u32 holder = word(game, temporary);
    if (holder == 0u) gt_core_null_object_check(game);
    func_08A71E70(game, frame.at(0u), value);
    if (holder + 0x14u != frame.at(0u)) gt_core_holder_reset(game, holder + 0x14u, word(game, frame.at(0u)));
    gt_core_holder_destroy(game, frame.at(0u));
    return gt_core_holder_destroy(game, temporary);
}

// Destructor of an object: sets vtable 0x08CCD748, calls 0x08C249F8(word at self+0x18, word at self+0x1C, sp), frees
// the array at self+0x18 when set, destroys self+0x14, runs 0x08A780B0(self) and frees self (0x24 bytes).
GT_FUNCTION(0x08A7161Cu, func_08A7161C, Void, (Game &game, Ptr<Object_08A7161C> self)) {
    Frame frame(game, 0x20u);
    self->f0 = 0x08CCD748u;
    func_08C249F8(game, self->f14.f0[1u], self->f14.f8);
    const u32 first = self->f14.f0[1u];
    if (first != 0u) func_08A5BC54(game, first);
    gt_core_holder_destroy(game, address_of(self->f14));
    func_08A780B0(game, pointer_cast<Object_0881C378>(self));
    func_08A5BC54(game, self);
}

} // namespace gt::game
