// Structured rewrites of functions from 08963814 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08963814_r488 {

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

// Writes the layout's screen box (the box at +0x70..+0x7C, interpreted by the mode from 0x08965BD4) into the non-null
// outputs (x, y, w, h): mode 3 copies it; 2 adds the parent's (0x08965BE0) position; 1 scales by the parent's size and adds
// its position; any other mode copies it. v0: 1 for mode 3 and others, else what the parent calls leave.
void func_08969B98(Runtime &rt, AllegrexContext &ctx) {
    const u32 layout = argument(ctx, 0);
    const u32 x = argument(ctx, 1);
    const u32 y = argument(ctx, 2);
    const u32 w = argument(ctx, 3);
    const u32 h = argument(ctx, 4);
    GuestFrame frame(ctx, 0x30u);
    const Saved saved(rt, ctx, frame, {{20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}, {31u, 0x24u}});
    const u32 mode = call(rt, ctx, 0x08965BD4u, {layout});
    if (mode == 2u) {
        put(rt, frame.at(8u), 0u);
        put(rt, frame.at(12u), 0u);
        const u32 parent = call(rt, ctx, 0x08965BE0u, {layout});
        if (parent != 0u) call(rt, ctx, 0x08969B98u, {parent, frame.at(8u), frame.at(12u), 0u, 0u});
        if (x != 0u) put_float(rt, x, float_at(rt, layout + 0x70u) + float_at(rt, frame.at(8u)));
        if (y != 0u) put_float(rt, y, float_at(rt, layout + 0x74u) + float_at(rt, frame.at(12u)));
    } else if (mode == 3u) {
        if (x != 0u) put_float(rt, x, float_at(rt, layout + 0x70u));
        if (y != 0u) put_float(rt, y, float_at(rt, layout + 0x74u));
        give(ctx, 1u);
    } else if (mode == 1u) {
        const u32 parent = call(rt, ctx, 0x08965BE0u, {layout});
        if (parent == 0u) return;
        call(rt, ctx, 0x08969B98u, {parent, frame.at(0u), frame.at(4u), frame.at(12u), frame.at(8u)});
        const float px = float_at(rt, frame.at(0u));
        const float py = float_at(rt, frame.at(4u));
        const float pw = float_at(rt, frame.at(12u));
        const float ph = float_at(rt, frame.at(8u));
        if (x != 0u) put_float(rt, x, psp_mul(float_at(rt, layout + 0x70u), pw) + px);
        if (y != 0u) put_float(rt, y, psp_mul(float_at(rt, layout + 0x74u), ph) + py);
        if (w != 0u) put_float(rt, w, psp_mul(float_at(rt, layout + 0x78u), pw));
        if (h != 0u) put_float(rt, h, psp_mul(float_at(rt, layout + 0x7Cu), ph));
        return;
    } else {
        if (x != 0u) put_float(rt, x, float_at(rt, layout + 0x70u));
        if (y != 0u) put_float(rt, y, float_at(rt, layout + 0x74u));
        give(ctx, 1u);
    }
    if (w != 0u) put_float(rt, w, float_at(rt, layout + 0x78u));
    if (h != 0u) put_float(rt, h, float_at(rt, layout + 0x7Cu));
}

// (a0 = self, a1 = stream): reads a text (string) from the stream through its virtual +8 (vtable = *stream), drops the
// temporary text, and stores at self + 0x70 the float 1.0f when the text word at frame+4 is zero, else 0.0f.
void func_0898564C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 stream = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 text = frame.at(4u);
    const u32 text_object = frame.at(8u);
    const u32 data = frame.at(0xCu);
    const u32 vtable = word(rt, stream);
    const u32 reader = word(rt, vtable + 8u);
    put(rt, data, 0x08D74FD0u + 0xCu);
    put(rt, frame.at(0x10u), 0xFFFFFFFFu);
    put(rt, frame.at(0x14u), text);
    put(rt, text_object, 0x08CCD978u);
    call_pointer(rt, ctx, reader, {stream, text_object});
    const u32 payload = word(rt, data);
    put(rt, text_object, 0x08CCD990u);
    const u32 owner = payload - 0xCu;
    if (owner != 0x08D74FD0u) {
        if (signed_of(call(rt, ctx, 0x08B60804u, {payload - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B8542Cu, {owner, frame.at(0u)});
        }
    }
    const u32 flag = word(rt, text);
    const float value = flag == 0u ? 1.0f : 0.0f;
    put_float(rt, self + 0x70u, value);
    give(ctx, flag);
    give_float(ctx, value);
}

} // namespace st_08963814_r488
} // namespace gt::game

GT_DECOMP(0x08963814u, gt::game::st_08963814_r488::func_08963814, gt::ReturnKind::Word);
GT_DECOMP(0x08969B98u, gt::game::st_08963814_r488::func_08969B98, gt::ReturnKind::Word);
GT_DECOMP(0x0898564Cu, gt::game::st_08963814_r488::func_0898564C, gt::ReturnKind::Word);
