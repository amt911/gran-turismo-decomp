// Structured rewrites of functions from 08B65728 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B65728 {

using namespace gt::game::structured;

namespace {

// The ios part of a stream (its virtual base): the offset is stored at table - 0xC.
static u32 ios_of_r3091(Runtime &rt, u32 stream) { return stream + word(rt, word(rt, stream) - 0xCu); }

} // namespace

// Table of 8-byte entries: inline storage at self+0x24, capacity at self+0x64, pointer at self+0x68.
// Returns the address of entry `index`; 0x7FFFFFFF picks the spare entry at self+0x1C or +0x20 by the low byte of flag.
void func_08B65728(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 flag = argument(ctx, 2) & 0xFFu;
    const u32 inline_table = self + 0x24u;
    GuestFrame frame(ctx, 0x20u);
    const Saved callers(rt, ctx, frame, {{16u, 0u}, {17u, 4u}, {18u, 8u}, {19u, 0xCu}, {20u, 0x10u}, {21u, 0x14u}, {31u, 0x18u}});
    u32 capacity = 8u;
    u32 table = inline_table;
    if (signed_of(index) >= 8) {
        if (index == 0x7FFFFFFFu) {
            const u32 state = word(rt, self + 0x14u) | 1u;
            const u32 thrown = state & word(rt, self + 0x10u);
            put(rt, self + 0x14u, state);
            if (thrown != 0u) {
                call(rt, ctx, 0x08B5AA30u, {0x08CB5BA8u});
                call(rt, ctx, 0x08B62198u);
                const u32 state2 = word(rt, self + 0x14u) | 1u;
                const u32 thrown2 = state2 & word(rt, self + 0x10u);
                put(rt, self + 0x14u, state2);
                if (thrown2 != 0u) {
                    call(rt, ctx, 0x08B5AA30u, {0x08CB5B7Cu});
                    const u32 arg = argument(ctx, 0);
                    call(rt, ctx, 0x08B62260u, {arg});
                    call(rt, ctx, 0x08B75710u, {arg});
                    call(rt, ctx, 0x08B658FCu);
                    return;
                }
                if (flag != 0u) put(rt, self + 0x20u, 0u);
                else put(rt, self + 0x1Cu, 0u);
                call(rt, ctx, 0x08B62260u);
                give(ctx, self + 0x1Cu);
                return;
            }
            if (flag != 0u) put(rt, self + 0x20u, 0u);
            else put(rt, self + 0x1Cu, 0u);
            give(ctx, self + 0x1Cu);
            return;
        }
        capacity = index + 1u;
        table = call(rt, ctx, 0x08B6461Cu, {capacity << 3});
        if (index != 0xFFFFFFFFu) {
            for (u32 i = 0u; i != capacity; ++i) {
                put(rt, table + 8u * i, 0u);
                put(rt, table + 8u * i + 4u, 0u);
            }
        }
        const s32 previous_capacity = s32_at(rt, self + 0x64u);
        const u32 previous = word(rt, self + 0x68u);
        if (previous_capacity > 0) {
            for (s32 i = 0; i < previous_capacity; ++i) {
                const u32 offset = 8u * static_cast<u32>(i);
                put(rt, table + offset, word(rt, previous + offset));
                put(rt, table + offset + 4u, word(rt, previous + offset + 4u));
            }
        }
        if (previous != 0u && previous != inline_table) {
            call(rt, ctx, 0x08B61FC0u, {previous});
            put(rt, self + 0x68u, 0u);
        }
    }
    put(rt, self + 0x64u, capacity);
    put(rt, self + 0x68u, table);
    give(ctx, table + (index << 3));
}

} // namespace st_08B65728
} // namespace gt::game

GT_DECOMP(0x08B65728u, gt::game::st_08B65728::func_08B65728, gt::ReturnKind::Word);
