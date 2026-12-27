// Structured rewrites of functions from 08AA48E0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08AA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// a0 = the object, a1 = a mode word, a2 = a holder whose word +0 is a source; only mode 1 runs the body, which
// copies the source's text into the object; v0 = 1 or the last call's.
GT_FUNCTION(0x08AA48E0u, adhoc_init_2A0468_IsAbsolute, Void, (Game &game, u32 self, u32 mode, Ptr<Object_08AA48E0_2> holder)) {
    Frame frame(game, 0x30u);
    if (mode != 1u) return;
    const u32 source = holder->f0;
    if (source == 0u) gt_core_null_object_check(game);
    call_virtual(game, source, 0xCu, {frame.at(0x4u), source});
    const u32 value = func_08AA43CC(game, frame.at(0x4u));
    adhoc_new_bool_object(game, frame.at(0x8u), value);
    if (self != frame.at(0x8u)) gt_core_holder_reset(game, self, word(game, frame.at(0x8u)));
    gt_core_holder_destroy(game, frame.at(0x8u));
    const u32 text = word(game, frame.at(0x4u));
    const u32 representation = text - 0xCu;
    if (representation == 0x08D74FD0u) return;
    const s32 remaining = static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu));
    if (remaining <= 0) func_08B8542C(game, representation);
}

// a0 = the object: 0x08AA45F8 fills a stack text slot, 0x08A6D2D4 makes a second slot, the object takes it when
// different, the second slot is destroyed and the first slot's text released.
GT_FUNCTION(0x08AA49B8u, adhoc_init_2A0468_GetCurrentDir, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 text_slot = frame.at(0x4u);
    const u32 second_slot = frame.at(0x8u);
    func_08AA45F8(game, text_slot);
    func_08A6D2D4(game, second_slot, text_slot);
    if (self != second_slot) gt_core_holder_reset(game, self, word(game, second_slot));
    gt_core_holder_destroy(game, second_slot);
    const u32 text = word(game, text_slot);
    const u32 representation = text - 0xCu;
    if (representation == 0x08D74FD0u) return;
    const s32 remaining = static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu));
    if (remaining <= 0) func_08B8542C(game, representation);
}

// a0 = a destination, a1 = a word: stores its four bytes little-endian on the stack and calls 0x08AA5D2C(dest, stack, 4).
GT_FUNCTION(0x08AA5DE4u, func_08AA5DE4, Void, (Game &game, Ptr<Object_08AA5D2C> destination, u32 value)) {
    Frame frame(game, 0x20u);
    for (u32 index = 0u; index != 4u; ++index) put8(game, frame.at(0u) + index, value >> (index * 8u));
    func_08AA5D2C(game, destination, frame.at(0u), 4u);
}

// a0 = a value to return, a1 = an object, a2 = an index: calls 0x08B88F44(a0, object->field_38[index], index*4) and
// returns a0.
GT_FUNCTION(0x08AA95E8u, func_08AA95E8, Void, (Game &game, u32 result, Ptr<Object_08AA95E8_1> object, u32 index)) {
    Frame frame(game, 0x10u);
    func_08B88F44(game, result, object->f38 + index * 4u);
}

// a0 = the object: destructor; installs the vtable at 0x08CD5358, frees the array at +0x38, destroys the two
// containers at +0x20 and +8 and the holder at +4.
GT_FUNCTION(0x08AA96B4u, func_08AA96B4, Word, (Game &game, Ptr<Object_08AA961C> self)) {
    Frame frame(game, 0x20u);
    self->f0 = 0x08CD5358u;
    func_08C2FBF8(game, self->f20.f4.f10.f4, self->f20.f4.f10.f8);
    const Ptr<u32> block = self->f20.f4.f10.f4;
    if (block != 0u) func_08A5BC54(game, block);
    func_08C32A04(game, address_of(self->f20), self->f20.f4.f4.f0);
    func_08C3295C(game, self + 0x8u, word(game, self + 0x10u));
    return gt_core_holder_destroy(game, address_of(self->f4));
}

// a0 = the object, a1 = an output holder: looks up the handler for the key from 0x08AA8F38(a0); with one, calls
// handler->vtable[3](handler, a0, out); without, moves an empty string (0x08A76AA0) into out.
GT_FUNCTION(0x08AA9B68u, func_08AA9B68, Void, (Game &game, Ptr<Object_08AA8F38> self, Ptr<Object_08AA9B68_1> out)) {
    Frame frame(game, 0x20u);
    const Ptr<u8> key = func_08AA8F38(game, self);
    const u32 handler = func_08AA9AC8(game, self, key);
    if (handler != 0u) {
        call_virtual(game, handler, 0xCu, {handler, self, out});
        return;
    }
    func_08A76AA0(game, frame.at(0u));
    if (out != frame.at(0u)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), word(game, frame.at(0u)));
    gt_core_holder_destroy(game, frame.at(0u));
}

// a0 = the object: formats 0x08CB3198 into a stack buffer, passes the buffer and its strlen to 0x08BEED1C and
// returns a0.
GT_FUNCTION(0x08AAB940u, func_08AAB940, Void, (Game &game, u32 self, u32, u32, u32)) {
    Frame frame(game, 0x30u);
    gt_libc_sprintf(game, frame.at(0u), 0x08CB3198u);
    const u32 length = gt_libc_strlen(game, frame.at(0u));
    func_08BEED1C(game, self, frame.at(0u), length);
}

// a0 = a value to return, a1 = an object with a type index at +0x14: calls 0x08B85EB8(a0, table[type], scratch)
// with the table at 0x08CDFA60 and returns a0.
GT_FUNCTION(0x08AAE2D4u, func_08AAE2D4, Void, (Game &game, u32 result, Ptr<Object_08AAE2D4_1> object)) {
    Frame frame(game, 0x20u);
    const Ptr<u8> name = word(game, 0x08CDFA60u + object->f14 * 4u);
    func_08B85EB8(game, result, name, frame.at(0u));
}

// a0 = the object, a1 = a value: object->vtable[8](out, object, list) fills a circular list at frame+4; each
// node's entry (+8, non-null) gets entry->vtable[6](entry, value), then out's object too; then out and the list
// are released.
GT_FUNCTION(0x08AAE3E0u, func_08AAE3E0, Void, (Game &game, Ptr<Object_08AAE288> object, u32 value)) {
    Frame frame(game, 0x30u);
    const u32 list = frame.at(0x4u);
    const u32 out = frame.at(0u);
    put(game, frame.at(0x4u), list);
    put(game, frame.at(0x8u), list);
    call_virtual(game, object, 0x20u, {out, object, list});
    for (Ptr<Object_08AAE3E0_node> node = word(game, list); node != list; node = node->f0) {
        const u32 entry = node->f8;
        if (entry == 0u) gt_core_null_object_check(game);
        call_virtual(game, entry, 0x18u, {entry, value});
    }
    const u32 extra = word(game, out);
    if (extra != 0u) call_virtual(game, extra, 0x18u, {extra, value});
    gt_core_holder_destroy(game, out);
    func_08C35220(game, list);
}

} // namespace gt::game
