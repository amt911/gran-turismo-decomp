// Structured rewrites of functions from 08AEC8C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D41.hpp"
#include "gt/types/08AE.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AEC8C0_r352 {

using namespace gt::game::structured;

namespace {

// Undoes a failed 08AEC8C0: ends the threads and semaphores of the records marked as running, frees the record table,
// deletes the block's semaphore and leaves v0 = 0.
static void close_voices_r352(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kBlock = &g_08D41AD0;
    if (word(rt, kBlock + 0x478u) != 0u) {
        for (s32 index = 0; index < s32_at(rt, kBlock + 0x47Cu); ++index) {
            const u32 record = word(rt, kBlock + 0x478u) + static_cast<u32>(index) * 0x60B0u;
            if (word(rt, record) != 0u) {
                if (s32_at(rt, record + 0x14u) >= 0) call(rt, ctx, 0x08C7AAA0u, {word(rt, record + 0x14u)});
                if (s32_at(rt, record + 0x1Cu) >= 0) call(rt, ctx, 0x08C7A9E0u, {word(rt, record + 0x1Cu)});
                if (s32_at(rt, record + 0x18u) >= 0) call(rt, ctx, 0x08C7A9E0u, {word(rt, record + 0x18u)});
            }
        }
        call(rt, ctx, 0x08AD85C8u, {word(rt, kBlock + 0x478u)});
    }
    if (s32_at(rt, kBlock + 0x474u) >= 0) call(rt, ctx, 0x08C7A9E0u, {word(rt, kBlock + 0x474u)});
    give(ctx, 0u);
}

} // namespace

} // namespace st_08AEC8C0_r352
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AEC8C0_r352;

// a0 = object, a1 = case 0..7, a2/a3 = values: updates the 0x6C-byte entry selected by the word at object + 0x1C in the
// table whose pointer is at 0x08D41AD0 + 0x4B0, setting flag bits at entry + 4 (the jump table is at 0x08C92554).
GT_FUNCTION(0x08AEF484u, func_08AEF484, Void, (Game &game, Ptr<Object_08AEF1D0> object, u32 which, Ptr<Object_08AEDBF8_1> first, u32 second)) {
    GT_FRAME(0x10u);
    if (which >= 8u) {
        return;
    }
    const u32 index = object->f1C;
    const u32 offset = index * 0x6Cu;
    auto entry = [&]() { return static_cast<u32>(g_08D41F80->f0) + offset; };
    switch (which) {
    case 0: {
        if (first->f18 == 2u) {
            const u32 member = first->f24;
            Ptr<Object_08AEF484_at_> at = entry();
            const u32 flags = at->f4;
            at->f14 = member;
            at->f4 = flags | 0x10u;
            at = entry();
            at->f8 = 1u;
            at->f4 |= 2u;
        } else {
            const Ptr<Object_08AEF484_holder> holder = first->f48;
            const u32 member_offset = first->f2C;
            const u32 sum = holder->f8 + member_offset;
            Ptr<Object_08AEF484_at__v2> at = entry();
            at->f4 |= 4u;
            at->fC = sum;
            at = entry();
            at->f10 = first->f44;
            at->f4 |= 8u;
            at = entry();
            at->f30 = 0u;
            at->f4 |= 0x800u;
            at = entry();
            at->f34 = 0u;
            at->f4 |= 0x1000u;
            at = entry();
            at->f8 = 0u;
            at->f4 |= 2u;
        }
        const u32 state = with_bit_field(object->f4 | 2u, 0u, 4u, 1u);
        object->f5 = 1u;
        object->f4 = state;
        return;
    }
    case 2: {
        const Ptr<Object_08AEF484_at__v3> at = entry();
        at->f8 = 2u;
        at->f4 |= 2u;
        return;
    }
    case 3: {
        const Ptr<Object_08AEF484_at__v4> at = entry();
        at->f8 = 3u;
        at->f4 |= 2u;
        const u32 state = with_bit_field(object->f4, 0u, 1u, 1u);
        object->f5 = 1u;
        object->f4 = state;
        return;
    }
    case 4:
        func_08AEF1D0(game, object, first);
        return;
    case 5: {
        const Ptr<Object_08AEF484_at__v5> at = entry();
        put16(game, &g_08D41AD0 + index * 2u + 0x3E4u, first);
        const u32 flags = at->f4;
        at->f2C = first;
        at->f4 = flags | 0x400u;
        return;
    }
    case 6: {
        const Ptr<Object_08AEF484_at__v6> at = entry();
        const u32 flags = at->f4;
        at->f18 = first;
        at->f4 = flags | 0x20u;
        object->f5 = 1u;
        return;
    }
    case 7: {
        Ptr<Object_08AEF484_at__v7> at = entry();
        u32 flags = at->f4;
        at->f30 = first;
        at->f4 = flags | 0x800u;
        at = entry();
        flags = at->f4;
        at->f34 = second;
        at->f4 = flags | 0x1000u;
        return;
    }
    default:  // case 1 does nothing: v0 is still the address of its jump table slot
        return;
    }
}

} // namespace gt::game

