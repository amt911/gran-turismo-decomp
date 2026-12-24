// Structured rewrites of functions from 089DA838 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089DA838 {

using namespace gt::game::structured;

// Sum of the three floats at +0xC of the item self->vtable[0x1D0](self, index); with the byte at self+0x8C set the index
// counts from the end (count is vtable[0x1C8](self)).
void func_089DA838(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 index = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 table = word(rt, self);
    const u32 reversed = u8_at(rt, self + 0x8Cu);
    const u32 item_at = word(rt, table + 0x1D0u);
    if (reversed != 0u) {
        const u32 count = call(rt, ctx, word(rt, table + 0x1C8u), {self});
        index = count - index - 1u;
    }
    const u32 item = call(rt, ctx, item_at, {self, index});
    const float x = float_at(rt, item + 0xCu);
    const float y = float_at(rt, item + 0x10u);
    const float z = float_at(rt, item + 0x14u);
    give_float(ctx, (x + y) + z);
}

// Sets the object (a1) up from the settings (a0), the source (a2, width/height at +0x18/+0x1C) and an extra argument (a3):
// computes the rectangle in the frame, calls the virtual +0x110, copies flags, positions and the source pointer, then
// runs 0x089A932C, 0x089A8C24 and the virtual +0x114. Returns the last callee's v0.
void func_089E02C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 settings = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    const u32 extra = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    const float width = float_at(rt, source + 0x18u);
    const float height = float_at(rt, source + 0x1Cu);
    call(rt, ctx, 0x089A8B68u, {object});
    const float first = call_float(rt, ctx, 0x089A8B80u, {object});
    const float left = psp_mul(width, float_at(rt, settings + 0x1E8u));
    const float bottom = psp_mul(height, float_at(rt, settings + 0x1FCu));
    const float right = psp_mul(width, float_at(rt, settings + 0x1F8u));
    const float top = psp_mul(height, float_at(rt, settings + 0x1ECu));
    const u32 table = word(rt, object);
    put_float(rt, frame.at(0x10u), left);
    put_float(rt, frame.at(0x1Cu), bottom);
    put_float(rt, frame.at(0xCu), first);
    put_float(rt, frame.at(8u), first);
    put_float(rt, frame.at(0x14u), top);
    put_float(rt, frame.at(0x18u), right);
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    call_pointer(rt, ctx, word(rt, table + 0x110u), {object, extra, table});
    put8(rt, object + 0x118u, 1u);
    const u32 flags = word(rt, settings + 0x1B0u);
    put8(rt, object + 0x150u, bit_field(flags, 7u, 1u));
    put8(rt, object + 0x151u, bit_field(flags, 8u, 1u));
    put8(rt, object + 0x152u, bit_field(flags, 9u, 1u));
    call(rt, ctx, 0x089641C4u, {object + 0x160u, settings + 0x1C0u});
    put(rt, object + 0x170u, word(rt, settings + 0x1E0u));
    put(rt, object + 0x11Cu, source);
    put(rt, object + 0x174u, word(rt, settings + 0x1E4u));
    call(rt, ctx, 0x089A932Cu, {object, frame.at(0u), frame.at(0x10u)});
    call(rt, ctx, 0x089A8C24u, {object});
    call_virtual(rt, ctx, object, 0x114u, {object});
}

// (slot, name, record): resizes the slot's vector of 32-byte elements to one, copies the record into its first element
// and inserts (name, slot) into the registry's tree.
void func_089FAFD4(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    const u32 record = argument(ctx, 2);
    GuestFrame frame(ctx, 0x90u);
    const u32 offset = slot * 12u;
    const u32 elements = word(rt, call(rt, ctx, 0x089F9BFCu)) + offset;
    put(rt, frame.at(0x30u), 0xFFFFFFFFu);
    put_float(rt, frame.at(0x20u), 1.0f);
    put_float(rt, frame.at(0x2Cu), 1.0f);
    put_float(rt, frame.at(0x28u), 1.0f);
    put_float(rt, frame.at(0x24u), 1.0f);
    const u32 end = word(rt, elements + 4u), begin = word(rt, elements);
    const u32 count = static_cast<u32>(signed_of(end - begin) >> 5);
    if (count >= 2u) {
        call(rt, ctx, 0x08C0DBBCu, {elements, begin + 0x20u, end, frame.at(0x20u)});
    } else {
        call(rt, ctx, 0x08C0E3B8u, {elements, end, 1u - count, frame.at(0x20u)});
    }
    const u32 table = word(rt, call(rt, ctx, 0x089F9BFCu));
    const u32 element = word(rt, table + offset);
    call(rt, ctx, 0x0896418Cu, {frame.at(0x40u), record});
    put(rt, frame.at(0x50u), word(rt, record + 0x10u));
    if (element != frame.at(0x40u)) {
        call(rt, ctx, 0x089641C4u, {element, frame.at(0x40u)});
        put(rt, element + 0x10u, word(rt, frame.at(0x50u)));
    }
    const u32 tree = call(rt, ctx, 0x089F9E54u);
    call(rt, ctx, 0x08B88F44u, {frame.at(0xCu), name});
    put(rt, frame.at(0x10u), slot);
    const u32 node = call(rt, ctx, 0x08C0DEF8u, {tree, frame.at(0xCu)});
    put(rt, frame.at(0x64u), slot);
    put(rt, frame.at(4u), node);
    put(rt, frame.at(0x60u), node);
    const u32 text = word(rt, frame.at(0xCu));
    put8(rt, frame.at(8u), u8_at(rt, frame.at(0x64u)));
    give(ctx, 0x08D74FD0u);
    if (text - 0xCu != 0x08D74FD0u) {
        const s32 references = signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}));
        if (references <= 0) call(rt, ctx, 0x08B8542Cu, {text - 0xCu, frame.at(0u)});
    }
}

// (size): resizes the vector of 12-byte elements of 0x089F9BFC to `size`, destroys the temporary the resize filled and
// empties the registry's tree. Returns the tree's header node.
void func_089FB3A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 size = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 container = call(rt, ctx, 0x089F9BFCu);
    const u32 filler = frame.at(4u);
    put(rt, filler + 4u, 0u);
    put(rt, filler + 8u, 0u);
    put(rt, filler, 0u);
    const u32 end = word(rt, container + 4u), begin = word(rt, container);
    const u32 current = static_cast<u32>(signed_of(end - begin) / 12);
    if (size < current) {
        call(rt, ctx, 0x08C0EBC0u, {container, begin + size * 12u, end, filler});
    } else {
        call(rt, ctx, 0x08C0E874u, {container, end, size - current, filler});
    }
    call(rt, ctx, 0x08BE5888u, {word(rt, filler), word(rt, filler + 4u), frame.at(0u)});
    const u32 block = word(rt, filler);
    if (block != 0u) call(rt, ctx, guest::free, {block});
    const u32 tree = call(rt, ctx, 0x089F9E54u);
    call(rt, ctx, 0x08C0DD50u, {tree, word(rt, tree + 8u)});
    put(rt, tree + 0x10u, tree + 4u);
    put(rt, tree + 0x14u, 0u);
    put(rt, tree + 0xCu, tree + 4u);
    put(rt, tree + 8u, 0u);
    give(ctx, tree + 4u);
}

} // namespace st_089DA838
} // namespace gt::game

GT_DECOMP(0x089DA838u, gt::game::st_089DA838::func_089DA838, gt::ReturnKind::Float);
GT_DECOMP(0x089E02C4u, gt::game::st_089DA838::func_089E02C4, gt::ReturnKind::Word);
GT_DECOMP(0x089FAFD4u, gt::game::st_089DA838::func_089FAFD4, gt::ReturnKind::Word);
GT_DECOMP(0x089FB3A4u, gt::game::st_089DA838::func_089FB3A4, gt::ReturnKind::Word);
