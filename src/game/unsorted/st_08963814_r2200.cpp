// Structured rewrites of functions from 08963814 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08963814_r2200 {

using namespace gt::game::structured;

namespace {

// Loads the callee-saved registers and ra back from their slots in the frame at `base`, as the epilogue does.
static void restore_saved_r2200(Runtime &rt, AllegrexContext &ctx, u32 base, const std::pair<unsigned, u32> (&slots)[10]) {
    for (const auto &[reg, offset] : slots) ctx.gpr[reg] = word(rt, base + offset);
}

} // namespace

// key = a0, out = a1, extra a2/a3/t0: under 0x08AEB808 / 0x08AEB82C, 0x08ADB39C fills a stack table of record pointers
// (one per word at 0x08D40630, size rounded up to 16). 0x08ADC4E0(record[+8], key, a2, a3, t0) runs on each in order;
// the first nonzero answer stores record[+8] through out (when not null) and returns 1; else 0.
void func_08ADC764(Runtime &rt, AllegrexContext &ctx) {
    const u32 key = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 extra_a = argument(ctx, 2);
    const u32 extra_b = argument(ctx, 3);
    const u32 extra_c = argument(ctx, 4);
    GuestFrame frame(ctx, 0x50u);
    // The callee-saved registers and ra are visible in the live frame at every call.
    // They are loaded back from there at the end: 0x08ADB39C can write past the table into them.
    const std::pair<unsigned, u32> slots[] = {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {19u, 0x2Cu},
                                                                  {20u, 0x30u}, {21u, 0x34u}, {22u, 0x38u}, {23u, 0x3Cu},
                                                                  {30u, 0x40u}, {31u, 0x44u}};
    const Saved saved(rt, ctx, frame,
                      {slots[0], slots[1], slots[2], slots[3], slots[4], slots[5], slots[6], slots[7], slots[8], slots[9]});
    const u32 out_slot = frame.at(0u);
    put(rt, out_slot, out);
    call(rt, ctx, 0x08AEB808u);
    // Frame addresses are taken now: frame.at() follows the live sp, which the table below lowers.
    const u32 base = frame.at(0u);
    u32 found = 0u;
    {
        // One pointer per entry of 0x08D40630, in a stack block below the frame.
        const u32 size = (word(rt, 0x08D40630u) * 4u + 0xFu) & ~0xFu;
        GuestFrame block(ctx, size);
        const u32 table = block.at(0u);
        const s32 count = static_cast<s32>(call(rt, ctx, 0x08ADB39Cu, {table}));
        call(rt, ctx, 0x08AEB82Cu);
        for (s32 index = 0; index < count && found == 0u; ++index) {
            const u32 record = word(rt, table + static_cast<u32>(index) * 4u);
            if (call(rt, ctx, 0x08ADC4E0u, {word(rt, record + 8u), key, extra_a, extra_b, extra_c}) == 0u)
                continue;
            if (word(rt, out_slot) != 0u) put(rt, word(rt, out_slot), word(rt, record + 8u));
            found = 1u;
        }
    }
    give(ctx, found);
    restore_saved_r2200(rt, ctx, base, slots);
}

} // namespace st_08963814_r2200
} // namespace gt::game

GT_DECOMP(0x08ADC764u, gt::game::st_08963814_r2200::func_08ADC764, gt::ReturnKind::Word);
