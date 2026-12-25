// Structured rewrites of functions from 08BA5240 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BA5240 {

using namespace gt::game::structured;

namespace {

// Copy-constructs the 8-byte shared pointers {object, control block} of [source, end) into out (a null out slot is skipped); returns the output end.
static u32 copy_shared_pointers_877(Runtime &rt, AllegrexContext &ctx, u32 source, u32 end, u32 out) {
    for (; source != end; source += 8u, out += 8u) {
        if (out == 0u) continue;
        put(rt, out, word(rt, source));
        const u32 block = word(rt, source + 4u);
        put(rt, out + 4u, block);
        retain_block(rt, ctx, block);
    }
    return out;
}

// Writes the vtable 0x08CC1AA8 at +0xA4 of every 0xAC-byte record in [first, end).
static void set_record_vtables_877(Runtime &rt, AllegrexContext &ctx, u32 first, u32 end) {
    if (first == end) {
        give(ctx, 0x08CC0000u);  // the high half of the address, loaded before the test
        return;
    }
    for (u32 record = first; record != end; record += 0xACu) put(rt, record + 0xA4u, 0x08CC1AA8u);
    give(ctx, 0x08CC1AA8u);
}

} // namespace

// Fills the words (floats) of [first, end) with the one at `value`.
void func_08BA5240(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 end = argument(ctx, 1);
    const u32 value = word(rt, argument(ctx, 2));
    if (first == end) return;
    for (u32 cursor = first; cursor != end; cursor += 4u) put(rt, cursor, value);
    give(ctx, end);
}

// Copies the words of [source, end) to out (a null out slot is skipped); returns the output end.
void func_08BA5264(Runtime &rt, AllegrexContext &ctx) {
    const u32 end = argument(ctx, 1);
    u32 out = argument(ctx, 2);
    for (u32 source = argument(ctx, 0); source != end; source += 4u, out += 4u) {
        if (out != 0u) put(rt, out, word(rt, source));
    }
    give(ctx, out);
}

// Copies the words of [source, end) to out (a null out slot is skipped); returns the output end.
void func_08BA52B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 end = argument(ctx, 1);
    u32 out = argument(ctx, 2);
    for (u32 source = argument(ctx, 0); source != end; source += 4u, out += 4u) {
        if (out != 0u) put(rt, out, word(rt, source));
    }
    give(ctx, out);
}

// Destroys and frees the object in the second argument, if any: 0x088829A0 and then 0x08B64654.
void func_08BA542C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x088829A0u, {object});
    }
    tail_call(ctx, 0x08B64654u, {object});
}

// Sets the object's two vtable pointers (thunk for the base at -4).
void func_08BA57B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    put(rt, object, 0x08CBF428u);
    put(rt, object + 4u, 0x08CC16A0u);
    give(ctx, 0x08CBF428u);
}

// Sets the object's two vtable pointers.
void func_08BA58F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    put(rt, object, 0x08CBF428u);
    put(rt, object + 4u, 0x08CC16A0u);
    give(ctx, 0x08CBF428u);
}

// Uninitialized copy of the shared pointers [source, end) to out; returns the output end.
void func_08BA7FD4(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, copy_shared_pointers_877(rt, ctx, argument(ctx, 0), argument(ctx, 1), argument(ctx, 2)));
}

// Uninitialized copy of the shared pointers [source, end) to out; returns the output end.
void func_08BA90B8(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, copy_shared_pointers_877(rt, ctx, argument(ctx, 0), argument(ctx, 1), argument(ctx, 2)));
}

// Sets the vtable of the member at +0xA4 in each 0xAC-byte record of [first, end).
void func_08BAA4E0(Runtime &rt, AllegrexContext &ctx) {
    set_record_vtables_877(rt, ctx, argument(ctx, 0), argument(ctx, 1));
}

// Sets the vtable of the member at +0xA4 in each 0xAC-byte record of [first, end).
void func_08BAAD78(Runtime &rt, AllegrexContext &ctx) {
    set_record_vtables_877(rt, ctx, argument(ctx, 0), argument(ctx, 1));
}

// Tail call to 0x08894CC8 with the difference of two byte values (third minus second argument).
void func_08BABC90(Runtime &rt, AllegrexContext &ctx) {
    const u32 from = argument(ctx, 1) & 0xFFu;
    const u32 to = argument(ctx, 2) & 0xFFu;
    tail_call(ctx, 0x08894CC8u, {argument(ctx, 0), to - from, to});
}

} // namespace st_08BA5240
} // namespace gt::game

GT_DECOMP(0x08BA5240u, gt::game::st_08BA5240::func_08BA5240, gt::ReturnKind::Word);
GT_DECOMP(0x08BA5264u, gt::game::st_08BA5240::func_08BA5264, gt::ReturnKind::Word);
GT_DECOMP(0x08BA52B8u, gt::game::st_08BA5240::func_08BA52B8, gt::ReturnKind::Word);
GT_DECOMP(0x08BA542Cu, gt::game::st_08BA5240::func_08BA542C, gt::ReturnKind::Word);
GT_DECOMP(0x08BA57B4u, gt::game::st_08BA5240::func_08BA57B4, gt::ReturnKind::Word);
GT_DECOMP(0x08BA58F4u, gt::game::st_08BA5240::func_08BA58F4, gt::ReturnKind::Word);
GT_DECOMP(0x08BA7FD4u, gt::game::st_08BA5240::func_08BA7FD4, gt::ReturnKind::Word);
GT_DECOMP(0x08BA90B8u, gt::game::st_08BA5240::func_08BA90B8, gt::ReturnKind::Word);
GT_DECOMP(0x08BAA4E0u, gt::game::st_08BA5240::func_08BAA4E0, gt::ReturnKind::Word);
GT_DECOMP(0x08BAAD78u, gt::game::st_08BA5240::func_08BAAD78, gt::ReturnKind::Word);
GT_DECOMP(0x08BABC90u, gt::game::st_08BA5240::func_08BABC90, gt::ReturnKind::Word);
