// Structured rewrites of functions from 08B945C4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B945C4_r3089 {

using namespace gt::game::structured;

// Assigns the `count` bytes at `begin` to the string at `self`. A source outside its buffer, or a buffer whose word at -4 is
// positive, is handed to 0x08B94540; otherwise the bytes are copied in place and self is returned.
void func_08B945C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 begin = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    u32 data = word(rt, self);
    {
        GuestFrame frame(ctx, 0x10u);
        u32 length = word(rt, data - 0xCu);
        if (count > 0x3FFFFFFCu) {
            // The call throws. Should it return, the original goes on with the a0, a1 and v1 it leaves.
            const u32 left_a1 = call_full(rt, ctx, 0x08B5ADDCu, {0x08C9F6DCu}).a1;
            data = argument(ctx, 0);
            begin = left_a1;
            length = given_high(ctx);
        }
        const bool outside = begin < data || data + length < begin;
        if (!outside && s32_at(rt, data - 4u) <= 0) {
            const u32 offset = begin - data;
            u32 target = data;
            if (offset >= count) {
                if (count == 1u) {
                    put8(rt, data, u8_at(rt, begin));
                } else {
                    call(rt, ctx, guest::memcpy, {data, begin, count});
                }
                target = word(rt, self);
            } else if (offset != 0u) {
                if (count == 1u) {
                    put8(rt, data, u8_at(rt, begin));
                } else {
                    call(rt, ctx, guest::memmove, {data, begin, count});
                }
                target = word(rt, self);
            }
            put(rt, target - 4u, 0u);
            put(rt, target - 0xCu, count);
            put8(rt, target + count, u8_at(rt, 0x08CBF760u));
            give(ctx, self);
            return;
        }
        give(ctx, outside ? 1u : static_cast<u32>(s32_at(rt, data - 4u)));
    }
    tail_call(ctx, 0x08B94540u, {self, 0u, word(rt, data - 0xCu), begin, count});
}

} // namespace st_08B945C4_r3089
} // namespace gt::game

GT_DECOMP(0x08B945C4u, gt::game::st_08B945C4_r3089::func_08B945C4, gt::ReturnKind::Word);
