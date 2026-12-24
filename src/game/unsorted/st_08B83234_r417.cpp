// Structured rewrites of functions from 08B83234 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B83234_r417 {

using namespace gt::game::structured;

// The sound mixer thread: while the gate at 0x08D72E50 is zero it mixes 8 channels into one of two 16-row buffers and
// queues it. a1 is the output object (its queue at +4). Returns 0.
void func_08B83234(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    put(rt, frame.at(0u), output);
    u32 pass = 0u;
    put(rt, frame.at(4u), pass);
    while (word(rt, 0x08D72E50u) == 0u) {
        const u32 buffer = 0x08D72ED4u + pass * 0x700u;
        put(rt, frame.at(0x18u), buffer);
        u32 any_playing = 0u;
        put(rt, frame.at(8u), any_playing);
        for (u32 row_index = 0u; row_index < 16u; ++row_index) {
            put(rt, frame.at(0xCu), row_index);
            const u32 row = buffer + row_index * 0x70u;
            put(rt, frame.at(0x14u), row_index * 8u);
            u32 playing = 0u;
            put(rt, frame.at(0x10u), playing);
            for (u32 i = 0u; i < 0x70u; ++i) put8(rt, row + i, 0u);
            u32 channel_address = 0x08D73CD4u;
            put(rt, frame.at(0x1Cu), channel_address);
            for (u32 slot = 0u; slot < 8u; ++slot) {
                const u32 channel = 0x08D73CD4u + slot * 0x40u;
                if (word(rt, channel + 0x1Cu) == 0u) continue;
                const u32 flags = word(rt, channel + 0x18u);
                ++playing;
                put(rt, frame.at(0x10u), playing);
                if ((flags & 0x400u) == 0u) {
                    const u32 source = word(rt, channel);
                    if ((flags & 0x100u) != 0u) {
                        if (source != 0u) {
                            call(rt, ctx, 0x08B83B00u, {channel, source, flags, (flags & 0x200u) != 0u ? 0x70u : 0x38u});
                        }
                    } else if (source != 0u) {
                        call(rt, ctx, 0x08B83B24u, {slot, source});
                    }
                }
                call(rt, ctx, 0x08B83B50u, {slot, row});
                channel_address += 0x40u;
                put(rt, frame.at(0x1Cu), channel_address);
            }
            any_playing |= playing;
            put(rt, frame.at(8u), any_playing);
        }
        if (any_playing == 0u) call(rt, ctx, 0x08C7AA10u, {word(rt, 0x08D740E8u), 1u, 0x20u, 0u, 0u});
        call(rt, ctx, 0x08C7ABA0u, {word(rt, output + 4u), 0x8000u, buffer});
        pass ^= 1u;
        put(rt, frame.at(4u), pass);
    }
    call(rt, ctx, 0x08C7ABA0u, {word(rt, output + 4u), 0u, 0u});
    call(rt, ctx, 0x08C7AAA8u, {0u});
    give(ctx, 0u);
}

// Forwards to 0x08C7B090(0x08D74100, a0..t2) when the module at 0x08D740F8 is up; otherwise (or after the call, if the
// callee is empty) v0 is 0x80420100.
void func_08B84164(Runtime &rt, AllegrexContext &ctx) {
    const u32 arg0 = argument(ctx, 0), arg1 = argument(ctx, 1), arg2 = argument(ctx, 2), arg3 = argument(ctx, 3);
    const u32 arg4 = argument(ctx, 4), arg5 = argument(ctx, 5), arg6 = argument(ctx, 6);
    GuestFrame frame(ctx, 0x10u);
    if (word(rt, 0x08D740F8u) == 0u) {
        give(ctx, 0x80420100u);
        return;
    }
    give(ctx, 0x80420100u);
    const u32 result = call(rt, ctx, 0x08C7B090u, {0x08D74100u, arg0, arg1, arg2, arg3, arg4, arg5, arg6});
    give(ctx, result);
}

// Releases the object at holder+0x14 (checking it is there with 0x08A5BB7C(0x08C97B80)) by tail-calling its vtable +0x18.
void func_08B853DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0x14u);
    u32 target;
    {
        GuestFrame frame(ctx, 0x10u);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C97B80u});
        target = word(rt, word(rt, object) + 0x18u);
    }
    give(ctx, target);
    tail_call(ctx, target, {object});
}

// Allocates a string block for `wanted` characters with `old` capacity: doubles old when wanted exceeds it, rounds page-size
// blocks to a page, calls 0x08A5BC20(size + 0xD, 4) and stores the capacity at +4; answers the block.
void func_08B8543C(Runtime &rt, AllegrexContext &ctx) {
    const u32 wanted = argument(ctx, 0);
    const u32 old = argument(ctx, 1);
    constexpr u32 kLimit = 0x3FFFFFFCu;
    GuestFrame frame(ctx, 0x10u);
    if (wanted > kLimit) call(rt, ctx, 0x08B5ADDCu, {0x08C97B8Cu, wanted, old});
    u32 capacity = wanted;
    u32 padded = capacity + 0x1Du;
    if (old < wanted) {
        const u32 doubled = old << 1;
        if (wanted < doubled) capacity = doubled;
        padded = capacity + 0x1Du;
    }
    u32 size = capacity + 0xDu;
    if (padded >= 0x1001u && old < capacity) {
        capacity += 0x1000u - (padded & 0xFFFu);
        size = capacity + 0xDu;
        if (capacity > kLimit) {
            capacity = kLimit;
            size = 0x40000009u;
        }
    }
    const u32 block = call(rt, ctx, 0x08A5BC20u, {size, 4u});
    put(rt, block + 4u, capacity);
    give(ctx, block);
}

// basic_string::resize(self, size, fill): tail-calls 0x08B86598(self, size - length, fill) when size exceeds the length,
// tail-calls 0x08B8634C(self, size, length - size, 0) when smaller, else returns v0 = length < size (0).
void func_08B86674(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 size = argument(ctx, 1);
    const u32 fill = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 2))));
    u32 length;
    {
        GuestFrame frame(ctx, 0x10u);
        length = word(rt, word(rt, self) - 0xCu);
        if (size > 0x3FFFFFFCu) call(rt, ctx, 0x08B5ADDCu, {0x08C97C18u, size, length});
    }
    if (length < size) {
        give(ctx, 1u);
        tail_call(ctx, 0x08B86598u, {self, size - length, fill});
        return;
    }
    if (size < length) {
        tail_call(ctx, 0x08B8634Cu, {self, size, length - size, 0u});
        return;
    }
    give(ctx, 0u);  // the failed `size < length` test
}

} // namespace st_08B83234_r417
} // namespace gt::game

GT_DECOMP(0x08B83234u, gt::game::st_08B83234_r417::func_08B83234, gt::ReturnKind::Word);
GT_DECOMP(0x08B84164u, gt::game::st_08B83234_r417::func_08B84164, gt::ReturnKind::Word);
GT_DECOMP(0x08B853DCu, gt::game::st_08B83234_r417::func_08B853DC, gt::ReturnKind::Word);
GT_DECOMP(0x08B8543Cu, gt::game::st_08B83234_r417::func_08B8543C, gt::ReturnKind::Word);
GT_DECOMP(0x08B86674u, gt::game::st_08B83234_r417::func_08B86674, gt::ReturnKind::Word);
