// Structured rewrites of functions from 08AED688 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AED688 {

using namespace gt::game::structured;

// Takes the first free 0x60B0-byte entry (byte +0x38 clear) from the 0x08D41AD0 table, initialises it from the arguments
// (owner, param_1, mode, param_3, t0-t3, stack_arg) and the mode's flag pair, and answers its +4 word; an unknown mode or
// a full table reports through 0x08AD83B8 and answers -1.
void func_08AED688(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 param_1 = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 param_3 = argument(ctx, 3);
    const u32 value_t0 = argument(ctx, 4);
    const u32 value_t1 = argument(ctx, 5);
    const u32 value_t2 = argument(ctx, 6);
    const u32 value_t3 = argument(ctx, 7);
    GuestFrame frame(ctx, 0x40u);
    const u32 stack_arg = word(rt, frame.at(0x40u));
    const auto fail = [&](u32 line, u32 message) {
        if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u) {
            call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C91F50u, line, message, mode, value_t1, value_t2, value_t3});
        }
        give(ctx, 0xFFFFFFFFu);
    };
    u32 flags;
    u32 extra;
    if (mode == 0x34u || mode == 0x42u || mode == 0x69u || mode == 0x84u) {
        flags = 0x1001u;
        extra = 0x2000u;
    } else if (mode == 0x20u || mode == 0x30u || mode == 0x40u || mode == 0x60u || mode == 0x80u || mode == 0xA0u ||
               mode == 0xC0u || mode == 0x100u || mode == 0x140u || mode == 0x160u) {
        flags = 0x1000u;
        extra = 0x4000u;
    } else {
        fail(0x968u, 0x08C92304u);
        return;
    }
    put(rt, frame.at(0u), flags);
    put(rt, frame.at(4u), extra);
    const u32 count = word(rt, 0x08D41AD0u + 0x47Cu);
    if (signed_of(count) <= 0) {
        fail(0x975u, 0x08C92320u);
        return;
    }
    u32 entry = word(rt, 0x08D41AD0u + 0x478u);
    u32 found = 0u;
    for (u32 index = 0u; index < count; ++index) {
        const u32 occupied = u8_at(rt, entry + 0x38u);
        found = entry;
        entry += 0x60B0u;
        if (occupied == 0u) break;
        if (index + 1u == count) {
            fail(0x975u, 0x08C92320u);
            return;
        }
    }
    put(rt, found + 8u, owner);
    call(rt, ctx, 0x08AE0BACu, {owner, 0u, 0u, 0u, 0u, found + 0xCu});
    put(rt, found + 0x20u, value_t0);
    put(rt, found + 0x24u, value_t1);
    put(rt, found + 0x28u, value_t2);
    put8(rt, found + 0x38u, 0u);
    put16(rt, found + 0x30u, word(rt, frame.at(0u)));
    put16(rt, found + 0x32u, mode);
    put8(rt, found + 0x35u, param_3);
    put8(rt, found + 0x36u, param_1);
    put8(rt, found + 0x3Eu, value_t3);
    put16(rt, found + 0x42u, 0x1000u);
    put(rt, found + 0x2Cu, 0xFFFFFFFFu);
    put8(rt, found + 0x34u, 0xFFu);
    put8(rt, found + 0x37u, 0u);
    put8(rt, found + 0x39u, 0u);
    put8(rt, found + 0x3Au, 0u);
    put8(rt, found + 0x3Bu, 0u);
    put8(rt, found + 0x3Cu, 0u);
    put8(rt, found + 0x3Du, 0u);
    put16(rt, found + 0x40u, 0x1000u);
    if (signed_of(stack_arg) < 0) {
        put(rt, found + 0x2084u, (found + 0x83u) & ~0x3Fu);
        put(rt, found + 0x2088u, 0x2000u);
        put(rt, found + 0x208Cu, 0xFFFFFFFFu);
    } else {
        call(rt, ctx, 0x08ADA4D8u, {stack_arg});
        put(rt, found + 0x208Cu, stack_arg);
        call(rt, ctx, 0x08ADA644u, {stack_arg, 0x40u, 0x40u});
        const u32 first = call(rt, ctx, 0x08ADA6E8u, {stack_arg});
        put(rt, found + 0x2084u, first);
        const u32 second = call(rt, ctx, 0x08ADA718u, {stack_arg});
        put(rt, found + 0x2088u, second);
    }
    put(rt, found + 0x209Cu, 0u);
    put(rt, found + 0x2098u, word(rt, frame.at(4u)));
    put(rt, found + 0x60A8u, 0u);
    put(rt, found + 0x60ACu, 0u);
    put16(rt, found + 0x60A4u, 0x1000u);
    put8(rt, found + 0x38u, 1u);
    put(rt, found + 0x2090u, 0u);
    put(rt, found + 0x2094u, 0u);
    put16(rt, found + 0x60A6u, 0u);
    call(rt, ctx, 0x08C7AA08u, {word(rt, found + 0x18u), 1u});
    give(ctx, word(rt, found + 4u));
}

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

GT_DECOMP(0x08AED688u, gt::game::st_08AED688::func_08AED688, gt::ReturnKind::Word);
GT_DECOMP(0x08AEDA20u, gt::game::st_08AED688::func_08AEDA20, gt::ReturnKind::Word);
GT_DECOMP(0x08AEE934u, gt::game::st_08AED688::func_08AEE934, gt::ReturnKind::Word);
GT_DECOMP(0x08AEFE28u, gt::game::st_08AED688::func_08AEFE28, gt::ReturnKind::Word);
