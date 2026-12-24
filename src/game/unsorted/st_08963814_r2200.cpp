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

// Fills out[0..3] (two shared pointers, owner, request) from the request {size, name}: allocates size bytes under
// owner into out[0..1] (0x08BE476C), and when name != 0 creates the named text record into out[2..3] (0x08BE449C).
void func_08963814(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kPoolOwner = 0x089624ECu;
    constexpr u32 kAllocate = 0x08BE476Cu;
    constexpr u32 kHolderAt8 = 0x089624F4u;
    constexpr u32 kAllocateText = 0x089625E0u;
    constexpr u32 kOperatorNew = 0x08B62344u;
    constexpr u32 kControlVtable = 0x08CC2FA8u;
    constexpr u32 kFreeText = 0x0896264Cu;
    constexpr u32 kLink = 0x08B8E380u;
    constexpr u32 kCreate = 0x08BE449Cu;
    const u32 out = argument(ctx, 0);
    const u32 owner = argument(ctx, 1);
    const u32 request = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    const u32 size = word(rt, request);
    const u32 name = word(rt, request + 4u);
    put(rt, out, 0u);
    put(rt, out + 4u, 0u);
    put(rt, out + 8u, 0u);
    put(rt, out + 12u, 0u);
    if (size != 0u) {
        call(rt, ctx, kPoolOwner, {owner});
        const u32 pool = given(ctx);
        call(rt, ctx, kAllocate, {frame.at(0x10u), pool, size, 0x80u});
        const u32 pointer = word(rt, frame.at(0x10u));
        const u32 holder = word(rt, frame.at(0x14u));
        put(rt, out, pointer);
        give(ctx, pointer);
        if (holder != word(rt, out + 4u)) {
            retain_block(rt, ctx, holder);
            release_block(rt, ctx, word(rt, out + 4u));
            put(rt, out + 4u, holder);
        }
        release_block(rt, ctx, word(rt, frame.at(0x14u)));
    }
    if (name == 0u) return;
    call(rt, ctx, kHolderAt8, {owner});
    const u32 holder = given(ctx);
    const u32 base = word(rt, holder);
    if (base == 0u) {
        put(rt, frame.at(0x00u), 0u);
        put(rt, frame.at(0x04u), 0u);
    } else {
        call(rt, ctx, kAllocateText, {base, name, 0x80u});
        const u32 text = given(ctx);
        const u32 weak = word(rt, holder + 4u);
        retain_block(rt, ctx, weak);
        put(rt, frame.at(0x00u), text);
        retain_block(rt, ctx, weak);
        retain_block(rt, ctx, weak);
        call(rt, ctx, kOperatorNew, {0x18u});
        const u32 block = given(ctx);
        put(rt, block + 4u, 1u);
        put(rt, block, kControlVtable);
        put(rt, block + 8u, 1u);
        put(rt, block + 12u, text);
        put(rt, block + 16u, base);
        put(rt, block + 20u, weak);
        retain_block(rt, ctx, weak);
        put(rt, frame.at(0x04u), block);
        release_block(rt, ctx, weak);
        give(ctx, word(rt, frame.at(0x04u)));
        if (given(ctx) == 0u) call(rt, ctx, kFreeText, {base, text});
        release_block(rt, ctx, weak);
        call(rt, ctx, kLink, {frame.at(0x04u), text, text});
        release_block(rt, ctx, weak);
    }
    const u32 record_base = word(rt, holder);
    give(ctx, record_base);
    call(rt, ctx, kCreate, {frame.at(0x08u), frame.at(0x00u), name, record_base == 0u ? 0u : record_base + 8u});
    release_block(rt, ctx, word(rt, frame.at(0x04u)));
    give(ctx, word(rt, frame.at(0x08u)));
    const u32 created_holder = word(rt, frame.at(0x0Cu));
    put(rt, out + 8u, word(rt, frame.at(0x08u)));
    if (created_holder != word(rt, out + 12u)) {
        retain_block(rt, ctx, created_holder);
        release_block(rt, ctx, word(rt, out + 12u));
        put(rt, out + 12u, created_holder);
    }
    release_block(rt, ctx, word(rt, frame.at(0x0Cu)));
}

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

GT_DECOMP(0x08963814u, gt::game::st_08963814_r2200::func_08963814, gt::ReturnKind::Word);
GT_DECOMP(0x08ADC764u, gt::game::st_08963814_r2200::func_08ADC764, gt::ReturnKind::Word);
