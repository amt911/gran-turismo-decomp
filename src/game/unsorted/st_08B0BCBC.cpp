// Structured rewrites of functions from 08B0BCBC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B0BCBC {

using namespace gt::game::structured;

namespace {

// `wsbw`: the two bytes of each halfword change places.
static u32 swap_half_bytes_627(u32 value) {
    return ((value & 0x00FF00FFu) << 8) | ((value >> 8) & 0x00FF00FFu);
}

// An empty string object {data, capacity 0x80, 0} over `buffer`.
static void open_string_627(Runtime &rt, u32 string, u32 buffer) {
    put(rt, string, buffer);
    put(rt, string + 4u, 0x80u);
    put(rt, string + 8u, 0u);
    put8(rt, buffer, 0u);
}

// Copies the 0x3C-byte record that 0x08B0EC60 fills in.
static void copy_record_627(Runtime &rt, u32 to, u32 from) {
    for (u32 offset = 0u; offset < 0x3Cu; offset += 4u) put(rt, to + offset, word(rt, from + offset));
}

} // namespace

// Looks up the object for a0 (0x08B0C43C) and hands (object, a0, a1) to its method at vtable +0x98; 0 when there is none.
void func_08B0C454(Runtime &rt, AllegrexContext &ctx) {
    const u32 handle = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    u32 object;
    u32 method;
    {
        GuestFrame frame(ctx, 0x10u);
        object = call(rt, ctx, 0x08B0C43Cu, {handle});
        if (object == 0u) {
            give(ctx, 0u);
            return;
        }
        method = word(rt, word(rt, object) + 0x98u);
    }
    give(ctx, method);
    tail_call(ctx, method, {object, handle, value});
}

// Looks up the object for a0 and hands (object, a0) to its method at vtable +0x94; -1 when there is none.
void func_08B0C4B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 handle = argument(ctx, 0);
    u32 object;
    u32 method;
    {
        GuestFrame frame(ctx, 0x10u);
        object = call(rt, ctx, 0x08B0C43Cu, {handle});
        if (object == 0u) {
            give(ctx, 0xFFFFFFFFu);
            return;
        }
        method = word(rt, word(rt, object) + 0x94u);
    }
    give(ctx, method);
    tail_call(ctx, method, {object, handle});
}

// Looks up the object for a0 and hands (object, a0, a1) to its method at vtable +0x90; -1 when there is none.
void func_08B0C508(Runtime &rt, AllegrexContext &ctx) {
    const u32 handle = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    u32 object;
    u32 method;
    {
        GuestFrame frame(ctx, 0x10u);
        object = call(rt, ctx, 0x08B0C43Cu, {handle});
        if (object == 0u) {
            give(ctx, 0xFFFFFFFFu);
            return;
        }
        method = word(rt, word(rt, object) + 0x90u);
    }
    give(ctx, method);
    tail_call(ctx, method, {object, handle, value});
}

// Looks up the object for a0 and hands (object, a0) to its method at vtable +0x8C (64-bit result); -1 when there is none.
void func_08B0C56C(Runtime &rt, AllegrexContext &ctx) {
    const u32 handle = argument(ctx, 0);
    u32 object;
    u32 table;
    u32 method;
    {
        GuestFrame frame(ctx, 0x10u);
        object = call(rt, ctx, 0x08B0C43Cu, {handle});
        if (object == 0u) {
            give_pair(ctx, 0xFFFFFFFFu, 0xFFFFFFFFu);
            return;
        }
        table = word(rt, object);
        method = word(rt, table + 0x8Cu);
    }
    give_pair(ctx, method, table);
    tail_call(ctx, method, {object, handle});
}

// Looks up the object for a0 and hands (object, a0, a1, 1) to its method at vtable +0x84; -1 when there is none.
void func_08B0C650(Runtime &rt, AllegrexContext &ctx) {
    const u32 handle = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    u32 object;
    u32 method;
    {
        GuestFrame frame(ctx, 0x10u);
        object = call(rt, ctx, 0x08B0C43Cu, {handle});
        if (object == 0u) {
            give(ctx, 0xFFFFFFFFu);
            return;
        }
        method = word(rt, word(rt, object) + 0x84u);
    }
    give(ctx, method);
    tail_call(ctx, method, {object, handle, value, 1u});
}

// Looks up the object for a0 and hands (object, a0, a1) to its method at vtable +0x80; -1 when there is none.
void func_08B0C6B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 handle = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    u32 object;
    u32 method;
    {
        GuestFrame frame(ctx, 0x10u);
        object = call(rt, ctx, 0x08B0C43Cu, {handle});
        if (object == 0u) {
            give(ctx, 0xFFFFFFFFu);
            return;
        }
        method = word(rt, word(rt, object) + 0x80u);
    }
    give(ctx, method);
    tail_call(ctx, method, {object, handle, value});
}

// Destructor of the object at a0: installs its vtable, closes it, destroys the member at +0x20 and the base parts.
void func_08B0C7C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, object, 0x08CD7B80u);
        give(ctx, 0x08CD7B80u);
        call(rt, ctx, 0x08B0C778u, {object});
        call(rt, ctx, 0x08B0DDF0u, {object + 0x20u});
        call(rt, ctx, 0x08B0C1D8u, {object});
    }
    tail_call(ctx, 0x08B64654u, {object});
}

// Opens the object at a0 on a block taken from its pool at +0x20 (a1), with settings a2, a3 and t0.
// v0 = the status of 0x08B0C880, or -1 when no block was given.
void func_08B0C8D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 field_7c = argument(ctx, 3);
    const u32 field_94 = argument(ctx, 4);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08B0C778u, {object, name, mode, field_7c, field_94});
    const u32 block = call(rt, ctx, 0x08B0EA48u, {object + 0x20u, name});
    put(rt, object + 8u, block);
    if (block == 0u) {
        put(rt, object + 4u, 2u);
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    put(rt, block + 0x54u, object);
    call(rt, ctx, 0x08B0DE84u, {word(rt, object + 8u), mode});
    put(rt, word(rt, object + 8u) + 0x7Cu, field_7c);
    put(rt, word(rt, object + 8u) + 0x94u, field_94);
    call(rt, ctx, 0x08B0DF0Cu, {word(rt, object + 8u)});
    const u32 status = call(rt, ctx, 0x08B0C880u, {object});
    if (signed_of(status) < 0) call(rt, ctx, 0x08B0C358u, {object});
    give(ctx, status);
}

// 0x08B0C8D8 with mode 0: (a0, a1, 0, a2, a3).
void func_08B0C99C(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    tail_call(ctx, 0x08B0C8D8u, {argument(ctx, 0), argument(ctx, 1), 0u, argument(ctx, 2), argument(ctx, 3)});
}

// Constructor of the object at a0: the base one (0x08B0CBCC), then its vtable, the function at +0x18 and empty fields.
void func_08B0CD6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B0CBCCu, {object});
    put(rt, object + 0x18u, 0x08B0C9B8u);
    put(rt, object + 0x20u, 0u);
    put(rt, object + 0x24u, 0u);
    put(rt, object, 0x08CD7B68u);
    put(rt, object + 0x28u, 0u);
    put(rt, object + 0x2Cu, 0u);
    put8(rt, object + 0x30u, 0u);
    put(rt, object + 0x1Cu, 0u);
    give(ctx, 0x08CD7B68u);
}

// Calls the method at vtable +0x3C of the object at a0; a zero answer falls through to the method at +0x60.
void func_08B0D01C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    u32 table;
    u32 method;
    {
        GuestFrame frame(ctx, 0x10u);
        if (call_virtual(rt, ctx, object, 0x3Cu, {object}) != 0u) return;
        table = word(rt, object);
        method = word(rt, table + 0x60u);
    }
    give(ctx, table);
    tail_call(ctx, method, {object});
}

} // namespace st_08B0BCBC
} // namespace gt::game

GT_DECOMP(0x08B0C454u, gt::game::st_08B0BCBC::func_08B0C454, gt::ReturnKind::Word);
GT_DECOMP(0x08B0C4B8u, gt::game::st_08B0BCBC::func_08B0C4B8, gt::ReturnKind::Word);
GT_DECOMP(0x08B0C508u, gt::game::st_08B0BCBC::func_08B0C508, gt::ReturnKind::Word);
GT_DECOMP(0x08B0C56Cu, gt::game::st_08B0BCBC::func_08B0C56C, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08B0C650u, gt::game::st_08B0BCBC::func_08B0C650, gt::ReturnKind::Word);
GT_DECOMP(0x08B0C6B8u, gt::game::st_08B0BCBC::func_08B0C6B8, gt::ReturnKind::Word);
GT_DECOMP(0x08B0C7C4u, gt::game::st_08B0BCBC::func_08B0C7C4, gt::ReturnKind::Word);
GT_DECOMP(0x08B0C8D8u, gt::game::st_08B0BCBC::func_08B0C8D8, gt::ReturnKind::Word);
GT_DECOMP(0x08B0C99Cu, gt::game::st_08B0BCBC::func_08B0C99C, gt::ReturnKind::Word);
GT_DECOMP(0x08B0CD6Cu, gt::game::st_08B0BCBC::func_08B0CD6C, gt::ReturnKind::Word);
GT_DECOMP(0x08B0D01Cu, gt::game::st_08B0BCBC::func_08B0D01C, gt::ReturnKind::Word);
