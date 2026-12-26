// Structured rewrites of functions from 08AEC8C0 on, in address order (each was a register-style body before; same address, same behaviour).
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
    constexpr u32 kBlock = 0x08D41AD0u;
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
GT_FUNCTION(0x08AEF484u, func_08AEF484, Void, (Game &game, u32 object, u32 which, u32 first, u32 second)) {
    Frame frame(game, 0x10u);
    if (which >= 8u) {
        return;
    }
    const u32 index = word(game, object + 0x1Cu);
    const u32 offset = index * 0x6Cu;
    auto entry = [&]() { return word(game, 0x08D41AD0u + 0x4B0u) + offset; };
    switch (which) {
    case 0: {
        if (word(game, first + 0x18u) == 2u) {
            const u32 member = word(game, first + 0x24u);
            u32 at = entry();
            const u32 flags = word(game, at + 4u);
            put(game, at + 0x14u, member);
            put(game, at + 4u, flags | 0x10u);
            at = entry();
            put(game, at + 8u, 1u);
            put(game, at + 4u, word(game, at + 4u) | 2u);
        } else {
            const u32 holder = word(game, first + 0x48u);
            const u32 member_offset = word(game, first + 0x2Cu);
            const u32 sum = word(game, holder + 8u) + member_offset;
            u32 at = entry();
            put(game, at + 4u, word(game, at + 4u) | 4u);
            put(game, at + 0xCu, sum);
            at = entry();
            put(game, at + 0x10u, word(game, first + 0x44u));
            put(game, at + 4u, word(game, at + 4u) | 8u);
            at = entry();
            put(game, at + 0x30u, 0u);
            put(game, at + 4u, word(game, at + 4u) | 0x800u);
            at = entry();
            put(game, at + 0x34u, 0u);
            put(game, at + 4u, word(game, at + 4u) | 0x1000u);
            at = entry();
            put(game, at + 8u, 0u);
            put(game, at + 4u, word(game, at + 4u) | 2u);
        }
        const u32 state = with_bit_field(u8_at(game, object + 4u) | 2u, 0u, 4u, 1u);
        put8(game, object + 5u, 1u);
        put8(game, object + 4u, state);
        return;
    }
    case 2: {
        const u32 at = entry();
        put(game, at + 8u, 2u);
        put(game, at + 4u, word(game, at + 4u) | 2u);
        return;
    }
    case 3: {
        const u32 at = entry();
        put(game, at + 8u, 3u);
        put(game, at + 4u, word(game, at + 4u) | 2u);
        const u32 state = with_bit_field(u8_at(game, object + 4u), 0u, 1u, 1u);
        put8(game, object + 5u, 1u);
        put8(game, object + 4u, state);
        return;
    }
    case 4:
        func_08AEF1D0(game, object, first);
        return;
    case 5: {
        const u32 at = entry();
        put16(game, 0x08D41AD0u + index * 2u + 0x3E4u, first);
        const u32 flags = word(game, at + 4u);
        put(game, at + 0x2Cu, first);
        put(game, at + 4u, flags | 0x400u);
        return;
    }
    case 6: {
        const u32 at = entry();
        const u32 flags = word(game, at + 4u);
        put(game, at + 0x18u, first);
        put(game, at + 4u, flags | 0x20u);
        put8(game, object + 5u, 1u);
        return;
    }
    case 7: {
        u32 at = entry();
        u32 flags = word(game, at + 4u);
        put(game, at + 0x30u, first);
        put(game, at + 4u, flags | 0x800u);
        at = entry();
        flags = word(game, at + 4u);
        put(game, at + 0x34u, second);
        put(game, at + 4u, flags | 0x1000u);
        return;
    }
    default:  // case 1 does nothing: v0 is still the address of its jump table slot
        return;
    }
}

} // namespace gt::game

