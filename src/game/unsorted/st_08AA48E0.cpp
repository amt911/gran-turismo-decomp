// Structured rewrites of functions from 08AA48E0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AA48E0 {

using namespace gt::game::structured;

// a0 = the object, a1 = a mode word, a2 = a holder whose word +0 is a source; only mode 1 runs the body, which
// copies the source's text into the object; v0 = 1 or the last call's.
void func_08AA48E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 mode = argument(ctx, 1);
    const u32 holder = argument(ctx, 2);
    give(ctx, 1u);
    GuestFrame frame(ctx, 0x30u);
    if (mode != 1u) return;
    const u32 source = word(rt, holder);
    if (source == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB2CD4u});
    call_virtual(rt, ctx, source, 0xCu, {frame.at(0x4u), source});
    const u32 value = call(rt, ctx, 0x08AA43CCu, {frame.at(0x4u)});
    call(rt, ctx, 0x08A97A6Cu, {frame.at(0x8u), value});
    if (self != frame.at(0x8u)) call(rt, ctx, 0x08A5BAD8u, {self, word(rt, frame.at(0x8u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x8u)});
    const u32 text = word(rt, frame.at(0x4u));
    const u32 representation = text - 0xCu;
    give(ctx, 0x08D74FD0u);
    if (representation == 0x08D74FD0u) return;
    const s32 remaining = static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}));
    if (remaining <= 0) call(rt, ctx, 0x08B8542Cu, {representation, frame.at(0u)});
}

// a0 = the object: 0x08AA45F8 fills a stack text slot, 0x08A6D2D4 makes a second slot, the object takes it when
// different, the second slot is destroyed and the first slot's text released.
void func_08AA49B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 text_slot = frame.at(0x4u);
    const u32 second_slot = frame.at(0x8u);
    call(rt, ctx, 0x08AA45F8u, {text_slot});
    call(rt, ctx, 0x08A6D2D4u, {second_slot, text_slot});
    if (self != second_slot) call(rt, ctx, 0x08A5BAD8u, {self, word(rt, second_slot)});
    call(rt, ctx, 0x08A5B9ECu, {second_slot});
    const u32 text = word(rt, text_slot);
    const u32 representation = text - 0xCu;
    give(ctx, 0x08D74FD0u);
    if (representation == 0x08D74FD0u) return;
    const s32 remaining = static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}));
    if (remaining <= 0) call(rt, ctx, 0x08B8542Cu, {representation, frame.at(0u)});
}

// a0 = a destination, a1 = a word: stores its four bytes little-endian on the stack and calls 0x08AA5D2C(dest, stack, 4).
void func_08AA5DE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    for (u32 index = 0u; index != 4u; ++index) put8(rt, frame.at(0u) + index, value >> (index * 8u));
    call(rt, ctx, 0x08AA5D2Cu, {destination, frame.at(0u), 4u});
}

// a0 = a value to return, a1 = an object, a2 = an index: calls 0x08B88F44(a0, object->field_38[index], index*4) and
// returns a0.
void func_08AA95E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    const u32 index = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B88F44u, {result, word(rt, object + 0x38u) + index * 4u, index * 4u});
    give(ctx, result);
}

// a0 = the object: destructor; installs the vtable at 0x08CD5358, frees the array at +0x38, destroys the two
// containers at +0x20 and +8 and the holder at +4.
void func_08AA96B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    give(ctx, 0x08CD5358u);
    put(rt, self, 0x08CD5358u);
    call(rt, ctx, 0x08C2FBF8u, {word(rt, self + 0x38u), word(rt, self + 0x3Cu), frame.at(0u)});
    const u32 block = word(rt, self + 0x38u);
    const u32 size = static_cast<u32>(static_cast<s32>(word(rt, self + 0x40u) - block) >> 2) * 4u;
    if (block != 0u) call(rt, ctx, 0x08A5BC54u, {block, size, 4u});
    call(rt, ctx, 0x08C32A04u, {self + 0x20u, word(rt, self + 0x28u)});
    call(rt, ctx, 0x08C3295Cu, {self + 0x8u, word(rt, self + 0x10u)});
    call(rt, ctx, 0x08A5B9ECu, {self + 0x4u});
}

// a0 = the object, a1 = an output holder: looks up the handler for the key from 0x08AA8F38(a0); with one, calls
// handler->vtable[3](handler, a0, out); without, moves an empty string (0x08A76AA0) into out.
void func_08AA9B68(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 key = call(rt, ctx, 0x08AA8F38u);
    const u32 handler = call(rt, ctx, 0x08AA9AC8u, {self, key});
    if (handler != 0u) {
        call_virtual(rt, ctx, handler, 0xCu, {handler, self, out});
        return;
    }
    call(rt, ctx, 0x08A76AA0u, {frame.at(0u)});
    if (out != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// a0 = the object: formats 0x08CB3198 into a stack buffer, passes the buffer and its strlen to 0x08BEED1C and
// returns a0.
void func_08AAB940(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08B37640u, {frame.at(0u), 0x08CB3198u});
    const u32 length = call(rt, ctx, 0x08B35F60u, {frame.at(0u)});
    call(rt, ctx, 0x08BEED1Cu, {self, frame.at(0u), length});
    give(ctx, self);
}

// a0 = a value to return, a1 = an object with a type index at +0x14: calls 0x08B85EB8(a0, table[type], scratch)
// with the table at 0x08CDFA60 and returns a0.
void func_08AAE2D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 name = word(rt, 0x08CDFA60u + word(rt, object + 0x14u) * 4u);
    call(rt, ctx, 0x08B85EB8u, {result, name, frame.at(0u)});
    give(ctx, result);
}

// a0 = the object, a1 = a value: object->vtable[8](out, object, list) fills a circular list at frame+4; each
// node's entry (+8, non-null) gets entry->vtable[6](entry, value), then out's object too; then out and the list
// are released.
void func_08AAE3E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 list = frame.at(0x4u);
    const u32 out = frame.at(0u);
    put(rt, frame.at(0x4u), list);
    put(rt, frame.at(0x8u), list);
    call_virtual(rt, ctx, object, 0x20u, {out, object, list});
    for (u32 node = word(rt, list); node != list; node = word(rt, node)) {
        const u32 entry = word(rt, node + 0x8u);
        if (entry == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB3974u});
        call_virtual(rt, ctx, entry, 0x18u, {entry, value});
    }
    const u32 extra = word(rt, out);
    if (extra != 0u) call_virtual(rt, ctx, extra, 0x18u, {extra, value});
    call(rt, ctx, 0x08A5B9ECu, {out});
    call(rt, ctx, 0x08C35220u, {list});
}

} // namespace st_08AA48E0
} // namespace gt::game

GT_DECOMP(0x08AA48E0u, gt::game::st_08AA48E0::func_08AA48E0, gt::ReturnKind::Word);
GT_DECOMP(0x08AA49B8u, gt::game::st_08AA48E0::func_08AA49B8, gt::ReturnKind::Word);
GT_DECOMP(0x08AA5DE4u, gt::game::st_08AA48E0::func_08AA5DE4, gt::ReturnKind::Word);
GT_DECOMP(0x08AA95E8u, gt::game::st_08AA48E0::func_08AA95E8, gt::ReturnKind::Word);
GT_DECOMP(0x08AA96B4u, gt::game::st_08AA48E0::func_08AA96B4, gt::ReturnKind::Word);
GT_DECOMP(0x08AA9B68u, gt::game::st_08AA48E0::func_08AA9B68, gt::ReturnKind::Word);
GT_DECOMP(0x08AAB940u, gt::game::st_08AA48E0::func_08AAB940, gt::ReturnKind::Word);
GT_DECOMP(0x08AAE2D4u, gt::game::st_08AA48E0::func_08AAE2D4, gt::ReturnKind::Word);
GT_DECOMP(0x08AAE3E0u, gt::game::st_08AA48E0::func_08AAE3E0, gt::ReturnKind::Word);
