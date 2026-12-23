// Structured rewrites of functions from 08B05444 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B05444 {

using namespace gt::game::structured;

// Sets the four float arguments (f12-f15) from the flag bit 4 at self+0xE2 (identity or swap), calls 0x08B5A838, 0x08B569A0,
// builds a 64-bit value from 0x08C45F08(self, self+0x20) into the frame records for 0x08C46184, runs 0x08B566BC on the record
// and finishes with 0x08B053E8(self->0xD8) and 0x08B56940.
void func_08B05444(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x70u);
    const bool flagged = (u16_at(rt, self + 0xE2u) & 4u) != 0u;
    call_full(rt, ctx, 0x08B5A838u, {}, {flagged ? 0.0f : 1.0f, flagged ? 1.0f : 0.0f, 0.0f, 1.0f});
    call(rt, ctx, 0x08B569A0u);
    const u64 value = call_wide(rt, ctx, 0x08C45F08u, {self, self + 0x20u});
    const u32 low = static_cast<u32>(value), high = static_cast<u32>(value >> 32);
    put(rt, frame.at(0x50u), low);
    put(rt, frame.at(0x54u), high);
    put(rt, frame.at(0u), low);
    put(rt, frame.at(4u), high);
    call(rt, ctx, 0x08C46184u, {frame.at(8u), low, high});
    call(rt, ctx, 0x08B566BCu, {frame.at(8u)});
    call(rt, ctx, 0x08B053E8u, {word(rt, self + 0xD8u)});
    call(rt, ctx, 0x08B56940u);
}

// Converts the input record at `input` (float argument f12 is the scale) into two 64-bit values, through 0x08C45EA8 and
// the scratch record built by 0x08BBBECC, and writes them with 0x08C46508 to `out` and `out+0xC`; v0 is that last call's result.
void func_08B057F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 input = argument(ctx, 1);
    const float scale = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x50u);
    const u32 record = frame.at(0x10u);
    const u64 first = call_wide(rt, ctx, 0x08C45EA8u, {input});
    const u32 first_low = static_cast<u32>(first), first_high = static_cast<u32>(first >> 32);
    put(rt, frame.at(0xCu), first_high);
    put(rt, frame.at(0x20u), first_low);
    put(rt, frame.at(0x24u), first_high);
    put(rt, frame.at(8u), first_low);
    call(rt, ctx, 0x08BBBECCu, {record, first_low, frame.at(0xCu)});
    call(rt, ctx, 0x08C46508u, {out, record});
    const GuestResult second = call_full(rt, ctx, 0x08C45EA8u, {input + 0xCu}, {scale});
    const u32 second_low = second.v0, second_high = second.v1;
    put(rt, frame.at(4u), second_high);
    put(rt, frame.at(0x20u), second_low);
    put(rt, frame.at(0x24u), second_high);
    put(rt, frame.at(0u), second_low);
    call(rt, ctx, 0x08BBBECCu, {record, second_low, frame.at(4u)});
    call(rt, ctx, 0x08C46508u, {out + 0xCu, record});
}

// When the word at object+0x34 is set, calls 0x08B05B1C on the object `count` times (count = word at object+0x40, f12 = scale)
// and tail-calls 0x08B058A0(object, argument, f12); otherwise returns 0.
void func_08B05D24(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 other = argument(ctx, 1);
    const float scale = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    bool tail = false;
    give(ctx, word(rt, object + 0x34u));
    if (word(rt, object + 0x34u) != 0u) {
        const s32 count = signed_of(word(rt, object + 0x40u));
        if (count > 0) {
            s32 done = 0;
            do {
                call(rt, ctx, 0x08B05B1Cu, {object}, {scale});
                done += 1;
            } while (done < signed_of(word(rt, object + 0x40u)));
        }
        tail = true;
    }
    if (tail) tail_call(ctx, 0x08B058A0u, {object, other});
}

} // namespace st_08B05444
} // namespace gt::game

GT_DECOMP(0x08B05444u, gt::game::st_08B05444::func_08B05444, gt::ReturnKind::Word);
GT_DECOMP(0x08B057F0u, gt::game::st_08B05444::func_08B057F0, gt::ReturnKind::Word);
GT_DECOMP(0x08B05D24u, gt::game::st_08B05444::func_08B05D24, gt::ReturnKind::Word);
