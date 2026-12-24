// Structured rewrites of functions from 08A91AEC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A91AEC {

using namespace gt::game::structured;

// Takes the object at self+0x1C (when null, checks the default 0x08CB208C via 0x08A5BB7C),
// then tail-jumps to its slot 0xD8 with a0 = the object.
void func_08A939B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = word(rt, self + 0x1Cu);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB208Cu});
    const u32 target = word(rt, word(rt, object) + 0xD8u);
    give(ctx, target);
    tail_call(ctx, target, {object});
}

// Looks `key` (a1) up in the map at self+8 (0x08C31D6C), inserts a new node when absent or ordered before the node found,
// then hands the word at +4 of the node's value and the holder self+4 to 0x08A71B00; returns the value and releases the key.
void func_08AAAB6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 holder = word(rt, self + 4u);
    if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB30B0u});
    const u32 name = frame.at(4u);
    const u32 map = self + 8u;
    call(rt, ctx, 0x08B85EB8u, {name, key, frame.at(2u)});
    const u32 found = call(rt, ctx, 0x08C31D6Cu, {map, name});

    u32 node = found;
    bool insert = map + 4u == found;
    if (!insert) {
        const u32 name_data = word(rt, name);
        const u32 name_length = word(rt, name_data - 0xCu);
        const u32 node_data = word(rt, found + 0x10u);
        const u32 node_length = word(rt, node_data - 0xCu);
        put(rt, frame.at(8u), name_length);
        put(rt, frame.at(0xCu), node_length);
        const u32 shorter = node_length < name_length ? node_length : name_length;
        u32 difference = name_length - node_length;
        const u32 order = call(rt, ctx, 0x08B36170u, {name_data, node_data, shorter});
        if (order != 0u) difference = order;
        insert = signed_of(difference) < 0;
    }
    if (insert) {
        const u32 entry = frame.at(0x10u);
        call(rt, ctx, 0x08B88F44u, {entry, name});
        node = call(rt, ctx, 0x08C335FCu, {map, found, entry});
        const u32 entry_string = word(rt, entry);
        const u32 entry_rep = entry_string - 0xCu;
        if (entry_rep != 0x08D74FD0u &&
            signed_of(call(rt, ctx, 0x08B60804u, {entry_string - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B8542Cu, {entry_rep, frame.at(1u)});
        }
    }

    const u32 value = word(rt, node + 0x14u);
    call(rt, ctx, 0x08A71B00u, {holder, word(rt, value + 4u)});
    const u32 name_string = word(rt, name);
    const u32 name_rep = name_string - 0xCu;
    if (name_rep != 0x08D74FD0u &&
        signed_of(call(rt, ctx, 0x08B60804u, {name_string - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {name_rep, frame.at(0u)});
    }
}

// Stores `value` (a1) into the word table at 0x08D40674 + 4*`index` (a0) when index < 0x20, otherwise asserts when the
// flag word at 0x08CDFB3C is odd. Returns the table slot address in v0.
void func_08ADEA5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 slot = 0x08D40674u + index * 4u;
    if (index >= 0x20u) {
        if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u) {
            call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C90FE4u, 0x2C9u, 0x08C9101Cu, index});
            return;
        }
        give(ctx, 0x08CE0000u);
        return;
    }
    put(rt, slot + 0x234u, value);
    give(ctx, slot);
}

} // namespace st_08A91AEC
} // namespace gt::game

GT_DECOMP(0x08A939B0u, gt::game::st_08A91AEC::func_08A939B0, gt::ReturnKind::Word);
GT_DECOMP(0x08AAAB6Cu, gt::game::st_08A91AEC::func_08AAAB6C, gt::ReturnKind::Word);
GT_DECOMP(0x08ADEA5Cu, gt::game::st_08A91AEC::func_08ADEA5C, gt::ReturnKind::Word);
