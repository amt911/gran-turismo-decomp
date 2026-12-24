// Structured rewrites of functions from 08963814 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08963814_r287 {

using namespace gt::game::structured;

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
        if (holder != word(rt, out + 4u)) {
            retain_block(rt, ctx, holder);
            release_block(rt, ctx, word(rt, out + 4u));
            put(rt, out + 4u, holder);
        }
        release_block(rt, ctx, holder);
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

// Scales object's rectangle by (f12, f13) and writes it back, then scales and rounds the four integers 0x08966B20 reports
// and hands them to 0x089668D8.
void func_0896ABF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const float scale_x = float_argument(ctx, 0);
    const float scale_y = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    call(rt, ctx, 0x0896A178u, {object, 0u});
    call(rt, ctx, 0x0896A35Cu, {object, frame.at(0u), frame.at(4u), frame.at(8u), frame.at(0xCu)});
    const float x = psp_mul(float_at(rt, frame.at(0u)), scale_x);
    const float y = psp_mul(float_at(rt, frame.at(4u)), scale_y);
    const float width = psp_mul(scale_x, float_at(rt, frame.at(8u)));
    const float height = psp_mul(scale_y, float_at(rt, frame.at(0xCu)));
    put_float(rt, frame.at(0x2Cu), x);
    put_float(rt, frame.at(0x28u), y);
    put_float(rt, frame.at(0x24u), width);
    put_float(rt, frame.at(0x20u), height);
    put_float(rt, frame.at(0u), x);
    put_float(rt, frame.at(4u), y);
    put_float(rt, frame.at(8u), width);
    put_float(rt, frame.at(0xCu), height);
    call(rt, ctx, 0x0896A9C4u, {object, frame.at(0x2Cu), frame.at(0x28u), frame.at(0x24u), frame.at(0x20u)});
    call(rt, ctx, 0x0896A4E0u, {object});
    call(rt, ctx, 0x08966B20u, {object, frame.at(0x10u), frame.at(0x14u), frame.at(0x18u), frame.at(0x1Cu)});
    const float first = static_cast<float>(s32_at(rt, frame.at(0x10u)));
    const float second = static_cast<float>(s32_at(rt, frame.at(0x14u)));
    const float third = static_cast<float>(s32_at(rt, frame.at(0x18u)));
    const float fourth = static_cast<float>(s32_at(rt, frame.at(0x1Cu)));
    const u32 first_scaled = static_cast<u32>(gt::trunc_word(psp_mul(scale_x, first) + 0.5f));
    const u32 second_scaled = static_cast<u32>(gt::trunc_word(psp_mul(scale_x, second) + 0.5f));
    const u32 third_scaled = static_cast<u32>(gt::trunc_word(psp_mul(scale_y, third) + 0.5f));
    const u32 fourth_scaled = static_cast<u32>(gt::trunc_word(psp_mul(scale_y, fourth) + 0.5f));
    put(rt, frame.at(0x14u), second_scaled);
    put(rt, frame.at(0x1Cu), fourth_scaled);
    put(rt, frame.at(0x10u), first_scaled);
    put(rt, frame.at(0x18u), third_scaled);
    call(rt, ctx, 0x089668D8u, {object, first_scaled, second_scaled, third_scaled, fourth_scaled});
}

} // namespace st_08963814_r287
} // namespace gt::game

GT_DECOMP(0x08963814u, gt::game::st_08963814_r287::func_08963814, gt::ReturnKind::Word);
GT_DECOMP(0x0896ABF4u, gt::game::st_08963814_r287::func_0896ABF4, gt::ReturnKind::Word);
