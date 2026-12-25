// Structured rewrites of functions from 08B10474 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B10474 {

using namespace gt::game::structured;

// Object (a0) finishing: sets the flag byte at +0x9C, then runs 0x08B28C74 on +0x64, 0x08B2E224 on the pointer at +0x90 and 0x08B103EC on itself.
void func_08B10474(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put8(rt, object + 0x9Cu, 1u);
        give(ctx, 1u);
        call(rt, ctx, 0x08B28C74u, {object + 0x64u});
        call(rt, ctx, 0x08B2E224u, {word(rt, object + 0x90u)});
    }
    tail_call(ctx, 0x08B103ECu, {object});
}

// Forwards to the virtual function at slot 0x88 of the object (a0), keeping a1 and a3, with a2 = 1 and t0 = t1 = 0.
void func_08B104C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 method = word(rt, word(rt, object) + 0x88u);
    give(ctx, method);
    tail_call(ctx, method, {object, argument(ctx, 1), 1u, argument(ctx, 3), 0u, 0u});
}

// If 0x08B0DD88 accepts the inner object (first word of the holder at +0x5C of a0), hands it to the virtual +0x6C and three
// helpers, then ends with the inner object's virtual +0x24.
void func_08B10D34(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    u32 inner = 0u;
    u32 last_method = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 holder = word(rt, object + 0x5Cu);
        inner = word(rt, holder);
        give(ctx, holder);
        if (call(rt, ctx, 0x08B0DD88u, {inner}) == 0u) return;
        const u32 methods = word(rt, object);
        const u32 method = word(rt, methods + 0x6Cu);
        give(ctx, methods);
        call(rt, ctx, method, {object, inner});
        call(rt, ctx, 0x08B10CC4u, {object, inner});
        call(rt, ctx, 0x08B10A40u, {inner});
        call(rt, ctx, 0x08B0E31Cu, {inner});
        const u32 inner_methods = word(rt, inner);
        give(ctx, inner_methods);
        last_method = word(rt, inner_methods + 0x24u);
    }
    tail_call(ctx, last_method, {inner});
}

// When the byte at 0x08D47494 is set: finds in the list at 0x08D4745C the first node whose item has a key (+0x10) above that of
// the object (a0), passes it with object + 4 to 0x08B1FC10, and ends with 0x08B34B24 on the table at 0x08D47468.
void func_08B10E58(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    constexpr u32 table = 0x08D47468u;
    constexpr u32 list = 0x08D4745Cu;
    {
        GuestFrame frame(ctx, 0x10u);
        give(ctx, 0x08D40000u);
        if (u8_at(rt, 0x08D47494u) == 0u) return;
        call(rt, ctx, 0x08B34888u, {table});
        u32 node = word(rt, list + 4u);
        const s32 key = s32_at(rt, object + 0x10u);
        u32 compared = list;
        while (node != 0u) {
            compared = key < s32_at(rt, word(rt, node) + 0x10u) ? 1u : 0u;
            if (compared != 0u) break;
            node = word(rt, node + 8u);
        }
        give(ctx, compared);
        call(rt, ctx, 0x08B1FC10u, {list, node, object + 4u});
    }
    tail_call(ctx, 0x08B34B24u, {table});
}

// Constructor of the object at a0: vtable 0x08CD7CA8, the members at +4, +0x14, +0x40, +0x4C, +0x58 and +0x64 initialised,
// the words at +0x10 and +0x90..+0x98 and the byte at +0x9C cleared.
void func_08B118A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put(rt, object, 0x08CD7CA8u);
    give(ctx, 0x08CD7CA8u);
    call(rt, ctx, 0x08C4C88Cu, {object + 4u, object});
    put(rt, object + 0x10u, 0u);
    call(rt, ctx, 0x08B28D34u, {object + 0x14u});
    call(rt, ctx, 0x08C4C82Cu, {object + 0x40u});
    call(rt, ctx, 0x08C4C82Cu, {object + 0x4Cu});
    call(rt, ctx, 0x08C4C82Cu, {object + 0x58u});
    call(rt, ctx, 0x08B28D34u, {object + 0x64u});
    put8(rt, object + 0x9Cu, 0u);
    put(rt, object + 0x90u, 0u);
    put(rt, object + 0x94u, 0u);
    put(rt, object + 0x98u, 0u);
}

// Destructor step of the object at a0: restores its two vtables (+0 and +0xA0), tears down the members at +0x280, +0x1E0,
// +0x1B8 and +0xA0 and ends with 0x08B11918 on the object.
void func_08B11D7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, object, 0x08CD7D60u);
        put(rt, object + 0xA0u, 0x08CD7E40u);
        give(ctx, 0x08CD7E40u);
        call(rt, ctx, 0x08B2B910u, {object + 0x280u});
        call(rt, ctx, 0x08B28DC4u, {object + 0x1E0u});
        call(rt, ctx, 0x08B28DC4u, {object + 0x1B8u});
        call(rt, ctx, 0x08B0CEB4u, {object + 0xA0u});
    }
    tail_call(ctx, 0x08B11918u, {object});
}

// Deleting destructor of the object at a0: the same teardown as 0x08B11D7C followed by 0x08B64654 on the object.
void func_08B11DD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, object, 0x08CD7D60u);
        put(rt, object + 0xA0u, 0x08CD7E40u);
        give(ctx, 0x08CD7E40u);
        call(rt, ctx, 0x08B2B910u, {object + 0x280u});
        call(rt, ctx, 0x08B28DC4u, {object + 0x1E0u});
        call(rt, ctx, 0x08B28DC4u, {object + 0x1B8u});
        call(rt, ctx, 0x08B0CEB4u, {object + 0xA0u});
        call(rt, ctx, 0x08B11918u, {object});
    }
    tail_call(ctx, 0x08B64654u, {object});
}

// Copies the string of the object's (a0) virtual +0x9C result to the destination (a2) if it is shorter than the limit (a3);
// returns 1 if copied, else 0.
void func_08B11EA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 destination = argument(ctx, 2);
    const u32 limit = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    u32 copied = 0u;
    const u32 holder = call_virtual(rt, ctx, object, 0x9Cu, {object});
    const u32 text = call(rt, ctx, 0x08B17A98u, {holder});
    if (call(rt, ctx, guest::strlen, {text}) < limit) {
        copied = 1u;
        call(rt, ctx, 0x08B7BB6Cu, {destination, text});
    }
    call(rt, ctx, 0x08B17AA8u, {holder});
    give(ctx, copied);
}

// Runs 0x08C7B200 on the object (a0), then ends with 0x08B2EE2C on its member at +0x4D8.
void func_08B120E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08C7B200u, {object});
    }
    tail_call(ctx, 0x08B2EE2Cu, {object + 0x4D8u});
}

// Translates count (a2) bytes from source (a1) to destination (a0) through the byte table at 0x08C92BC0.
void func_08B1222C(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    constexpr u32 table = 0x08C92BC0u;
    for (u32 i = 0u; i != count; ++i) {
        const u32 translated = u8_at(rt, table + u8_at(rt, source + i));
        put8(rt, destination + i, translated);
        give(ctx, translated);
    }
}

// Reloads the state record at +0x10 of the holder (a1) for the object (a0): releases its handle (+0), advances its offset (+4)
// by the object's +0x254 if +0x10 is positive, and stores the new handle from 0x08B11F8C, marking +0x10 as -1.
void func_08B1297C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 state = word(rt, argument(ctx, 1) + 0x10u);
    const s32 old_handle = s32_at(rt, state);
    give(ctx, static_cast<u32>(old_handle));
    if (old_handle >= 0) call(rt, ctx, 0x08B33A24u, {static_cast<u32>(old_handle)});
    const s32 advance = s32_at(rt, state + 0x10u);
    u32 offset = word(rt, state + 4u);
    give(ctx, static_cast<u32>(advance));
    if (advance > 0) {
        const u32 step = word(rt, object + 0x254u);
        offset += step;
        put(rt, state + 4u, offset);
        give(ctx, step);
    }
    const u32 handle = call(rt, ctx, 0x08B11F8Cu, {object, object + 0xACu, offset + word(rt, state + 8u)});
    put(rt, state + 0x10u, 0xFFFFFFFFu);
    put(rt, state, handle);
}

// Fills the 0x40-byte record (a0) from the status that 0x08C7A848 reads for the name (a1), keeps a2 and a3 in it and seals
// it with a byte-swapped table hash of its first 0x3C bytes. Returns 1, or 0 if the read failed.
void func_08B136A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    const u32 first_extra = argument(ctx, 2);
    const u32 second_extra = argument(ctx, 3);
    GuestFrame frame(ctx, 0x100u);
    const u32 status = frame.at(0u);
    const u32 request = frame.at(0x58u);
    const u32 buffer = frame.at(0x64u);
    put(rt, request, buffer);
    put(rt, request + 4u, 0x80u);
    put(rt, request + 8u, 0u);
    put8(rt, buffer, 0u);
    const u32 path = call(rt, ctx, 0x08B1262Cu, {request, name});
    call(rt, ctx, 0x08B23A70u, {path, 0x08CB4BD4u});
    if (signed_of(call(rt, ctx, 0x08C7A848u, {word(rt, request), status})) < 0) {
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, guest::memset, {record, 0u, 0x40u});
    put(rt, record + 0x20u, word(rt, status + 8u));
    put(rt, record, word(rt, status + 0x10u));
    put(rt, record + 4u, word(rt, status + 0x14u));
    put(rt, record + 0x24u, word(rt, status + 0xCu));
    put(rt, record + 8u, word(rt, status + 0x18u));
    put(rt, record + 0xCu, word(rt, status + 0x1Cu));
    put(rt, record + 0x10u, word(rt, status + 0x30u));
    put(rt, record + 0x14u, word(rt, status + 0x34u));
    put(rt, record + 0x18u, word(rt, status + 0x38u));
    put(rt, record + 0x1Cu, word(rt, status + 0x3Cu));
    put(rt, record + 0x28u, first_extra);
    put(rt, record + 0x2Cu, second_extra);
    constexpr u32 hash_table = 0x08CD7EC8u;
    u32 hash = 0u;
    for (u32 i = 0u; i < 0x3Cu; ++i) hash = word(rt, hash_table + (u8_at(rt, record + i) ^ (hash >> 24)) * 4u) ^ (hash << 8);
    put(rt, record + 0x3Cu, __builtin_bswap32(hash));
    give(ctx, 1u);
}

} // namespace st_08B10474
} // namespace gt::game

GT_DECOMP(0x08B10474u, gt::game::st_08B10474::func_08B10474, gt::ReturnKind::Word);
GT_DECOMP(0x08B104C4u, gt::game::st_08B10474::func_08B104C4, gt::ReturnKind::Word);
GT_DECOMP(0x08B10D34u, gt::game::st_08B10474::func_08B10D34, gt::ReturnKind::Word);
GT_DECOMP(0x08B10E58u, gt::game::st_08B10474::func_08B10E58, gt::ReturnKind::Word);
GT_DECOMP(0x08B118A4u, gt::game::st_08B10474::func_08B118A4, gt::ReturnKind::Word);
GT_DECOMP(0x08B11D7Cu, gt::game::st_08B10474::func_08B11D7C, gt::ReturnKind::Word);
GT_DECOMP(0x08B11DD8u, gt::game::st_08B10474::func_08B11DD8, gt::ReturnKind::Word);
GT_DECOMP(0x08B11EA0u, gt::game::st_08B10474::func_08B11EA0, gt::ReturnKind::Word);
GT_DECOMP(0x08B120E0u, gt::game::st_08B10474::func_08B120E0, gt::ReturnKind::Word);
GT_DECOMP(0x08B1222Cu, gt::game::st_08B10474::func_08B1222C, gt::ReturnKind::Word);
GT_DECOMP(0x08B1297Cu, gt::game::st_08B10474::func_08B1297C, gt::ReturnKind::Word);
GT_DECOMP(0x08B136A8u, gt::game::st_08B10474::func_08B136A8, gt::ReturnKind::Word);
