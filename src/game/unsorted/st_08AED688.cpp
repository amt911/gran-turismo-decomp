// Structured rewrites of functions from 08AED688 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Reads `length` bytes at `offset` of the file in *handle_slot into `buffer`, retrying (and reopening the file `path` when the drive
// allows it) until all of it arrives or *stop turns non-zero.
void func_08AEE934(Runtime &rt, AllegrexContext &ctx) {
    const u32 path = argument(ctx, 0);
    const u32 handle_slot = argument(ctx, 1);
    const u32 offset = argument(ctx, 2);
    const u32 buffer = argument(ctx, 3);
    const u32 length = argument(ctx, 4);
    const u32 stop = argument(ctx, 5);
    GuestFrame frame(ctx, 0x40u);
    const bool has_data = signed_of(length) > 0;
    give(ctx, has_data ? 1u : 0u);
    if (word(rt, stop) != 0u) return;
    put(rt, frame.at(4u), has_data ? 1u : 0u);
    for (;;) {
        if (call(rt, ctx, 0x08AEE5A0u, {path}) != 0u) {
            call(rt, ctx, 0x08AEE608u);
            if (given(ctx) == 0u) return;
        }
        const u32 handle = word(rt, handle_slot);
        u32 moved = call(rt, ctx, 0x08C7A880u, {handle, 0u, offset, static_cast<u32>(signed_of(offset) >> 31), 0u});
        if (signed_of(given_high(ctx)) >= 0) {
            if (word(rt, frame.at(4u)) == 0u) {  // reloaded: the slot sits next to the out word of 0x08AEE744
                moved = 0u;
                give(ctx, 0u);
            } else {
                u32 done = 0u;
                for (;;) {
                    const u32 got = call(rt, ctx, 0x08C7A830u, {handle, buffer + done, length - done});
                    done += got;
                    if (signed_of(got) < 0) {
                        moved = got;
                        break;
                    }
                    if (signed_of(done) >= signed_of(length)) {
                        moved = done;
                        give(ctx, length - done);
                        break;
                    }
                }
            }
        }
        if (moved == length) return;
        if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u) {
            call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C91F50u, 0xC28u, 0x08C92524u, path, moved});
        }
        bool reopened = false;
        if (signed_of(moved) < 0) {
            if (call(rt, ctx, 0x08AEE5C8u, {path}) != 0u) {
                call(rt, ctx, 0x08AEE8C0u, {path, word(rt, handle_slot), stop});
                call(rt, ctx, 0x08C7A988u, {10000u});
                const u32 old_handle = word(rt, handle_slot);
                put(rt, handle_slot, 0xFFFFFFFFu);
                call(rt, ctx, 0x08AEE744u, {path, handle_slot, frame.at(0u), stop});
                if ((word(rt, 0x08CDFB3Cu) & 4u) != 0u) {
                    call(rt, ctx, 0x08AD8464u, {0x08C92510u, old_handle, word(rt, handle_slot)});
                }
                reopened = true;
            }
        }
        if (!reopened) call(rt, ctx, 0x08AEE6E0u, {stop});
        const u32 stop_now = word(rt, stop);
        give(ctx, stop_now);
        if (stop_now != 0u) return;
    }
}

// Sets up the subsystem: 0x08AD8960(arg0, 0x08C925D4, &0x08D42014, 2) reads the count, 0x08AD84B4(count * 64, 1)
// allocates the block kept at 0x08D42010, the two list heads at 0x08D42018/0x08D42028 are initialised and filled by
// 0x08AD8C18, and the handles from 0x08C7A998 / 0x08C7AA30 go to 0x08D42008/0x08D4200C. Returns 1, or on any failure
// calls 0x08AEFF5C (after logging through 0x08AD83B8 when bit 0 of 0x08CDFB3C is set) and returns 0.
void func_08AEFE28(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kCount = 0x08D42014u;
    constexpr u32 kBlock = 0x08D42010u;
    constexpr u32 kFirstHandle = 0x08D42008u;
    constexpr u32 kSecondHandle = 0x08D4200Cu;
    constexpr u32 kFirstHead = 0x08D42018u;
    constexpr u32 kSecondHead = 0x08D42028u;
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    call(rt, ctx, 0x08AD8960u, {argument(ctx, 0), 0x08C925D4u, kCount, 2u});
    const u32 block = call(rt, ctx, 0x08AD84B4u, {word(rt, kCount) * 0x40u, 1u});
    put(rt, kBlock, block);
    if (block == 0u) {
        call(rt, ctx, 0x08AEFF5Cu);
        give(ctx, 0u);
        return;
    }
    const u32 count = word(rt, kCount);
    put(rt, kSecondHead, kSecondHead);
    put(rt, kSecondHead + 8u, 0xFFFFFFFFu);
    put(rt, kSecondHead + 0xCu, 0u);
    put(rt, kFirstHead + 4u, kFirstHead);
    put(rt, kFirstHead + 8u, 0xFFFFFFFFu);
    put(rt, kFirstHead + 0xCu, 0u);
    put(rt, kSecondHead + 4u, kSecondHead);
    put(rt, kFirstHead, kFirstHead);
    call(rt, ctx, 0x08AD8C18u, {kSecondHead, block, count, 0x40u, 0xFFFFFFFFu});
    const u32 first = call(rt, ctx, 0x08C7A998u, {0x08C925E4u, 0u, 1u, 1u, 0u});
    put(rt, kFirstHandle, first);
    if (signed_of(first) < 0) {
        if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u) call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C91F50u, 0xF3Bu, 0x08C925FCu});
        call(rt, ctx, 0x08AEFF5Cu);
        give(ctx, 0u);
        return;
    }
    const u32 second = call(rt, ctx, 0x08C7AA30u, {0x08C925F0u, 0x200u, 0u, 0u});
    put(rt, kSecondHandle, second);
    if (signed_of(second) < 0) {
        if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u) call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C91F50u, 0xF3Bu, 0x08C925FCu});
        call(rt, ctx, 0x08AEFF5Cu);
        give(ctx, 0u);
        return;
    }
    give(ctx, 1u);
}

} // namespace st_08AED688
} // namespace gt::game

GT_DECOMP(0x08AEDA20u, gt::game::st_08AED688::func_08AEDA20, gt::ReturnKind::Word);
GT_DECOMP(0x08AEE934u, gt::game::st_08AED688::func_08AEE934, gt::ReturnKind::Word);
GT_DECOMP(0x08AEFE28u, gt::game::st_08AED688::func_08AEFE28, gt::ReturnKind::Word);
