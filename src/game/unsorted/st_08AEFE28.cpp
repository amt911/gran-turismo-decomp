// Structured rewrites of functions from 08AEFE28 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AEFE28 {

using namespace gt::game::structured;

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

} // namespace st_08AEFE28
} // namespace gt::game

GT_DECOMP(0x08AEFE28u, gt::game::st_08AEFE28::func_08AEFE28, gt::ReturnKind::Word);
