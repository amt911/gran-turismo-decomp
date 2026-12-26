// Structured rewrites of functions from 08AED688 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AED688 {

using namespace gt::game::structured;

// Looks up the record word(0x08D41AD0 + 0x478) + 0x60B0 * index when 0 <= index < count (0x08D41AD0 + 0x47C)
// and its byte +0x3A is zero, and answers it; otherwise logs when complain is set and bit 0 of 0x08CDFB3C is set, and answers 0.
void func_08AEDA20(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kBlock = 0x08D41AD0u;
    const s32 index = signed_of(argument(ctx, 0));
    const u32 complain = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    if (index >= 0 && index <= signed_of(word(rt, kBlock + 0x47Cu) - 1u)) {
        const u32 record = word(rt, kBlock + 0x478u) + static_cast<u32>(index) * 0x60B0u;
        if (record != 0u && u8_at(rt, record + 0x3Au) == 0u) {
            give(ctx, record);
            return;
        }
    }
    if (complain != 0u && (word(rt, 0x08CDFB3Cu) & 1u) != 0u) {
        call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C91F50u, 0x9D4u, 0x08C92334u, complain,
                                    static_cast<u32>(index), argument(ctx, 6), argument(ctx, 7)});
    }
    give(ctx, 0u);
}

} // namespace st_08AED688
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AED688;

// Reads `length` bytes at `offset` of the file in *handle_slot into `buffer`, retrying (and reopening the file `path` when the drive
// allows it) until all of it arrives or *stop turns non-zero.
GT_FUNCTION(0x08AEE934u, func_08AEE934, Void, (Game &game, u32 path, u32 handle_slot, u32 offset, u32 buffer, u32 length, u32 stop)) {
    Frame frame(game, 0x40u);
    const bool has_data = signed_of(length) > 0;
    if (word(game, stop) != 0u) return;
    put(game, frame.at(4u), has_data ? 1u : 0u);
    for (;;) {
        if (func_08AEE5A0(game, path) != 0u) {
            const u32 answer = func_08AEE608(game);
            if (answer == 0u) return;
        }
        const u32 handle = word(game, handle_slot);
        const GuestResult both = call_address(game, 0x08C7A880u, {handle, 0u, offset, static_cast<u32>(signed_of(offset) >> 31), 0u});
        u32 moved = both.v0;
        if (signed_of(both.v1) >= 0) {
            if (word(game, frame.at(4u)) == 0u) {  // reloaded: the slot sits next to the out word of 0x08AEE744
                moved = 0u;
            } else {
                u32 done = 0u;
                for (;;) {
                    const u32 got = call_address(game, 0x08C7A830u, {handle, buffer + done, length - done}).v0;
                    done += got;
                    if (signed_of(got) < 0) {
                        moved = got;
                        break;
                    }
                    if (signed_of(done) >= signed_of(length)) {
                        moved = done;
                        break;
                    }
                }
            }
        }
        if (moved == length) return;
        if ((word(game, 0x08CDFB3Cu) & 1u) != 0u) {
            func_08AD83B8(game, word(game, 0x08CDFB40u), 0x08C91F50u, 0xC28u, 0x08C92524u, path, moved);
        }
        bool reopened = false;
        if (signed_of(moved) < 0) {
            if (func_08AEE5C8(game, path) != 0u) {
                func_08AEE8C0(game, path, word(game, handle_slot));
                call_address(game, 0x08C7A988u, {10000u});
                const u32 old_handle = word(game, handle_slot);
                put(game, handle_slot, 0xFFFFFFFFu);
                func_08AEE744(game, path, handle_slot, frame.at(0u), stop);
                if ((word(game, 0x08CDFB3Cu) & 4u) != 0u) {
                    func_08AD8464(game, 0x08C92510u, old_handle, word(game, handle_slot));
                }
                reopened = true;
            }
        }
        if (!reopened) func_08AEE6E0(game, stop);
        const u32 stop_now = word(game, stop);
        if (stop_now != 0u) return;
    }
}

// Sets up the subsystem: 0x08AD8960(arg0, 0x08C925D4, &0x08D42014, 2) reads the count, 0x08AD84B4(count * 64, 1)
// allocates the block kept at 0x08D42010, the two list heads at 0x08D42018/0x08D42028 are initialised and filled by
// 0x08AD8C18, and the handles from 0x08C7A998 / 0x08C7AA30 go to 0x08D42008/0x08D4200C. Returns 1, or on any failure
// calls 0x08AEFF5C (after logging through 0x08AD83B8 when bit 0 of 0x08CDFB3C is set) and returns 0.
GT_FUNCTION(0x08AEFE28u, func_08AEFE28, Word, (Game &game, u32 a0)) {
    constexpr u32 kCount = 0x08D42014u;
    constexpr u32 kBlock = 0x08D42010u;
    constexpr u32 kFirstHandle = 0x08D42008u;
    constexpr u32 kSecondHandle = 0x08D4200Cu;
    constexpr u32 kFirstHead = 0x08D42018u;
    constexpr u32 kSecondHead = 0x08D42028u;
    Frame frame(game, 0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    func_08AD8960(game, a0, 0x08C925D4u, kCount, 2u);
    const u32 block = func_08AD84B4(game, word(game, kCount) * 0x40u, 1u);
    put(game, kBlock, block);
    if (block == 0u) {
        func_08AEFF5C(game);
        return 0u;
    }
    const u32 count = word(game, kCount);
    put(game, kSecondHead, kSecondHead);
    put(game, kSecondHead + 8u, 0xFFFFFFFFu);
    put(game, kSecondHead + 0xCu, 0u);
    put(game, kFirstHead + 4u, kFirstHead);
    put(game, kFirstHead + 8u, 0xFFFFFFFFu);
    put(game, kFirstHead + 0xCu, 0u);
    put(game, kSecondHead + 4u, kSecondHead);
    put(game, kFirstHead, kFirstHead);
    func_08AD8C18(game, kSecondHead, block, count, 0x40u);
    const u32 first = call_address(game, 0x08C7A998u, {0x08C925E4u, 0u, 1u, 1u, 0u}).v0;
    put(game, kFirstHandle, first);
    if (signed_of(first) < 0) {
        if ((word(game, 0x08CDFB3Cu) & 1u) != 0u) func_08AD83B8(game, word(game, 0x08CDFB40u), 0x08C91F50u, 0xF3Bu, 0x08C925FCu);
        func_08AEFF5C(game);
        return 0u;
    }
    const u32 second = call_address(game, 0x08C7AA30u, {0x08C925F0u, 0x200u, 0u, 0u}).v0;
    put(game, kSecondHandle, second);
    if (signed_of(second) < 0) {
        if ((word(game, 0x08CDFB3Cu) & 1u) != 0u) func_08AD83B8(game, word(game, 0x08CDFB40u), 0x08C91F50u, 0xF3Bu, 0x08C925FCu);
        func_08AEFF5C(game);
        return 0u;
    }
    return 1u;
}

} // namespace gt::game

GT_DECOMP(0x08AEDA20u, gt::game::st_08AED688::func_08AEDA20, gt::ReturnKind::Word);
