// Structured rewrites of functions from 08B0BCBC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_08B0BCBC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B0BCBC;

// Looks up the object for a0 (0x08B0C43C) and hands (object, a0, a1) to its method at vtable +0x98; 0 when there is none.
GT_FUNCTION(0x08B0C454u, func_08B0C454, Word, (Game &game, u32 handle, u32 value)) {
    u32 object;
    u32 method;
    {
        Frame frame(game, 0x10u);
        object = func_08B0C43C(game, handle);
        if (object == 0u) {
            return 0u;
        }
        method = word(game, word(game, object) + 0x98u);
    }
    return call_pointer(game, method, {object, handle, value}).v0;
}

// Looks up the object for a0 and hands (object, a0) to its method at vtable +0x94; -1 when there is none.
GT_FUNCTION(0x08B0C4B8u, func_08B0C4B8, Word, (Game &game, u32 handle)) {
    u32 object;
    u32 method;
    {
        Frame frame(game, 0x10u);
        object = func_08B0C43C(game, handle);
        if (object == 0u) {
            return 0xFFFFFFFFu;
        }
        method = word(game, word(game, object) + 0x94u);
    }
    return call_pointer(game, method, {object, handle}).v0;
}

// Looks up the object for a0 and hands (object, a0, a1) to its method at vtable +0x90; -1 when there is none.
GT_FUNCTION(0x08B0C508u, func_08B0C508, Word, (Game &game, u32 handle, u32 value)) {
    u32 object;
    u32 method;
    {
        Frame frame(game, 0x10u);
        object = func_08B0C43C(game, handle);
        if (object == 0u) {
            return 0xFFFFFFFFu;
        }
        method = word(game, word(game, object) + 0x90u);
    }
    return call_pointer(game, method, {object, handle, value}).v0;
}

// Looks up the object for a0 and hands (object, a0, a1, 1) to its method at vtable +0x84; -1 when there is none.
GT_FUNCTION(0x08B0C650u, func_08B0C650, Word, (Game &game, u32 handle, u32 value)) {
    u32 object;
    u32 method;
    {
        Frame frame(game, 0x10u);
        object = func_08B0C43C(game, handle);
        if (object == 0u) {
            return 0xFFFFFFFFu;
        }
        method = word(game, word(game, object) + 0x84u);
    }
    return call_pointer(game, method, {object, handle, value, 1u}).v0;
}

// Looks up the object for a0 and hands (object, a0, a1) to its method at vtable +0x80; -1 when there is none.
GT_FUNCTION(0x08B0C6B8u, func_08B0C6B8, Word, (Game &game, u32 handle, u32 value)) {
    u32 object;
    u32 method;
    {
        Frame frame(game, 0x10u);
        object = func_08B0C43C(game, handle);
        if (object == 0u) {
            return 0xFFFFFFFFu;
        }
        method = word(game, word(game, object) + 0x80u);
    }
    return call_pointer(game, method, {object, handle, value}).v0;
}

// Destructor of the object at a0: installs its vtable, closes it, destroys the member at +0x20 and the base parts.
GT_FUNCTION(0x08B0C7C4u, func_08B0C7C4, Void, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        put(game, object, 0x08CD7B80u);
        func_08B0C778(game, object);
        func_08B0DDF0(game, object + 0x20u);
        func_08B0C1D8(game, object);
    }
    func_08B64654(game, object);
}

// Opens the object at a0 on a block taken from its pool at +0x20 (a1), with settings a2, a3 and t0.
// v0 = the status of 0x08B0C880, or -1 when no block was given.
GT_FUNCTION(0x08B0C8D8u, func_08B0C8D8, Word, (Game &game, u32 object, u32 name, u32 mode, u32 field_7c, u32 field_94)) {
    Frame frame(game, 0x20u);
    func_08B0C778(game, object);
    const u32 block = func_08B0EA48(game, object + 0x20u, name);
    put(game, object + 8u, block);
    if (block == 0u) {
        put(game, object + 4u, 2u);
        return 0xFFFFFFFFu;
    }
    put(game, block + 0x54u, object);
    func_08B0DE84(game, word(game, object + 8u), mode);
    put(game, word(game, object + 8u) + 0x7Cu, field_7c);
    put(game, word(game, object + 8u) + 0x94u, field_94);
    func_08B0DF0C(game, word(game, object + 8u));
    const u32 status = func_08B0C880(game, object);
    if (signed_of(status) < 0) func_08B0C358(game, object);
    return status;
}

// 0x08B0C8D8 with mode 0: (a0, a1, 0, a2, a3).
GT_FUNCTION(0x08B0C99Cu, func_08B0C99C, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    static_cast<void>(game.rt);
    return func_08B0C8D8(game, a0, a1, 0u, a2, a3);
}

// Constructor of the object at a0: the base one (0x08B0CBCC), then its vtable, the function at +0x18 and empty fields.
GT_FUNCTION(0x08B0CD6Cu, func_08B0CD6C, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    func_08B0CBCC(game, object);
    put(game, object + 0x18u, 0x08B0C9B8u);
    put(game, object + 0x20u, 0u);
    put(game, object + 0x24u, 0u);
    put(game, object, 0x08CD7B68u);
    put(game, object + 0x28u, 0u);
    put(game, object + 0x2Cu, 0u);
    put8(game, object + 0x30u, 0u);
    put(game, object + 0x1Cu, 0u);
}

// Calls the method at vtable +0x3C of the object at a0; a zero answer falls through to the method at +0x60.
GT_FUNCTION(0x08B0D01Cu, func_08B0D01C, Word, (Game &game, u32 object)) {
    u32 result = 0u;
    u32 table;
    u32 method;
    {
        Frame frame(game, 0x10u);
        if ((result = call_virtual(game, object, 0x3Cu, {object}).v0) != 0u) return result;
        table = word(game, object);
        method = word(game, table + 0x60u);
    }
    low_word_before(game, table);
    return call_address(game, method, {object}).v0;
}

} // namespace gt::game

GT_DECOMP(0x08B0C56Cu, gt::game::st_08B0BCBC::func_08B0C56C, gt::ReturnKind::DoubleWord);
