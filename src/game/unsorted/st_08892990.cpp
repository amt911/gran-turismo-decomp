// Structured rewrites of functions from 08892990 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08892990 {

using namespace gt::game::structured;

namespace {

// Runs the one-time set-up of a guarded static: the first caller to take `guard` stores `value` in `holder`.
// v0 ends as the guard byte (already set), 0 (not taken) or whatever the release leaves.
static void init_static_317(Runtime &rt, AllegrexContext &ctx, u32 guard, u32 holder, u32 value) {
    const s32 state = s8_at(rt, guard);
    give(ctx, static_cast<u32>(state));
    if (state != 0 || call(rt, ctx, 0x08B6441Cu, {guard}) == 0u) return;
    put(rt, holder, value);
    give(ctx, value);
    call(rt, ctx, 0x08B64494u, {guard});
}

} // namespace

// Creates the 0xB0-byte object of the handle at argument 0: clears its fields, stores it at +0 and the shared static
// 0x08D75EA0 at +4, and points the object's +0x14 back at the handle. Returns the object.
void func_08892990(Runtime &rt, AllegrexContext &ctx) {
    const u32 handle = argument(ctx, 0);
    const u32 holder = 0x08D75EA0u;
    GuestFrame frame(ctx, 0x20u);
    const u32 object = call(rt, ctx, 0x08B62344u, {0xB0u});
    put(rt, object, 0u);
    put(rt, object + 4u, 0u);
    call(rt, ctx, 0x0888F3CCu, {object + 8u});
    put8(rt, object + 0x10u, 0u);
    put8(rt, object + 0x11u, 0u);
    call(rt, ctx, 0x08891194u, {object + 0x14u});
    for (u32 offset = 0x8Cu; offset <= 0x9Cu; offset += 4u) put(rt, object + offset, 0u);
    put8(rt, object + 0xA0u, 0u);
    put(rt, object + 0xA4u, 0u);
    put(rt, object + 0xA8u, 0u);
    put8(rt, object + 0xACu, 0u);
    put8(rt, object + 0xADu, 0u);
    put(rt, handle, object);
    init_static_317(rt, ctx, 0x08D75E98u, holder, 0x08CC1D48u);
    const u32 stored = word(rt, handle);
    put(rt, handle + 4u, holder);
    put(rt, stored + 0x14u, handle);
    give(ctx, stored);
}

// Creates the 0xB0-byte object of the handle at argument 0: clears its fields, stores it at +0 and the shared static
// 0x08D75EA0 at +4, and points the object's +0x14 back at the handle. Returns the object.
void func_08892A7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 handle = argument(ctx, 0);
    const u32 holder = 0x08D75EA0u;
    GuestFrame frame(ctx, 0x20u);
    const u32 object = call(rt, ctx, 0x08B62344u, {0xB0u});
    put(rt, object, 0u);
    put(rt, object + 4u, 0u);
    call(rt, ctx, 0x0888F3CCu, {object + 8u});
    put8(rt, object + 0x10u, 0u);
    put8(rt, object + 0x11u, 0u);
    call(rt, ctx, 0x08891194u, {object + 0x14u});
    for (u32 offset = 0x8Cu; offset <= 0x9Cu; offset += 4u) put(rt, object + offset, 0u);
    put8(rt, object + 0xA0u, 0u);
    put(rt, object + 0xA4u, 0u);
    put(rt, object + 0xA8u, 0u);
    put8(rt, object + 0xACu, 0u);
    put8(rt, object + 0xADu, 0u);
    put(rt, handle, object);
    init_static_317(rt, ctx, 0x08D75E98u, holder, 0x08CC1D48u);
    const u32 stored = word(rt, handle);
    put(rt, handle + 4u, holder);
    put(rt, stored + 0x14u, handle);
    give(ctx, stored);
}

// Sets up the tables of the object at argument 0: header bytes, 4 groups of 3 records of 0x14C bytes, 3 blocks 0x26D0
// apart from +0xFD8, and the cleared fields from +0x8448.
void func_08893054(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put8(rt, object + 2u, 2u);
    put8(rt, object + 3u, 1u);
    put8(rt, object, 0u);
    put8(rt, object + 1u, 1u);
    call(rt, ctx, 0x08B28DCCu, {object + 4u});
    put(rt, object + 0x30u, 0u);
    put(rt, object + 0x34u, 0u);
    u32 group = object + 0x38u;
    for (u32 i = 0u; i < 4u; ++i, group += 0x3E8u) {
        for (u32 j = 0u; j < 3u; ++j) call(rt, ctx, 0x08893AC8u, {group + j * 0x14Cu});
        for (u32 j = 0u; j < 3u; ++j) call(rt, ctx, guest::memset, {group + j * 0x14Cu, 0u, 0x14Cu});
    }
    for (u32 i = 0u; i < 3u; ++i) call(rt, ctx, 0x08892BA4u, {object + 0xFD8u + i * 0x26D0u});
    put(rt, object + 0x8460u, 0u);
    put8(rt, object + 0x8448u, 0u);
    for (u32 offset = 0x844Cu; offset <= 0x845Cu; offset += 4u) put(rt, object + offset, 0u);
    give(ctx, object + 0x10000u);
}

// Sets up the tables of the object at argument 0: header bytes, 4 groups of 3 records of 0x14C bytes, 3 blocks 0x26D0
// apart from +0xFD8, and the cleared fields from +0x8448.
void func_08893884(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put8(rt, object + 2u, 2u);
    put8(rt, object + 3u, 1u);
    put8(rt, object, 0u);
    put8(rt, object + 1u, 1u);
    call(rt, ctx, 0x08B28DCCu, {object + 4u});
    put(rt, object + 0x30u, 0u);
    put(rt, object + 0x34u, 0u);
    u32 group = object + 0x38u;
    for (u32 i = 0u; i < 4u; ++i, group += 0x3E8u) {
        for (u32 j = 0u; j < 3u; ++j) call(rt, ctx, 0x08893AC8u, {group + j * 0x14Cu});
        for (u32 j = 0u; j < 3u; ++j) call(rt, ctx, guest::memset, {group + j * 0x14Cu, 0u, 0x14Cu});
    }
    for (u32 i = 0u; i < 3u; ++i) call(rt, ctx, 0x08892BA4u, {object + 0xFD8u + i * 0x26D0u});
    put(rt, object + 0x8460u, 0u);
    put8(rt, object + 0x8448u, 0u);
    for (u32 offset = 0x844Cu; offset <= 0x845Cu; offset += 4u) put(rt, object + offset, 0u);
    give(ctx, object + 0x10000u);
}

// Entry argument 1 of the word table at 0x08CDD054, or 0 when the index is outside 0..10.
void func_08893B80(Runtime &rt, AllegrexContext &ctx) {
    const s32 index = signed_of(argument(ctx, 1));
    u32 value = 0u;
    if (index >= 0 && index < 11) value = word(rt, 0x08CDD054u + static_cast<u32>(index) * 4u);
    give(ctx, value);
}

// Gives the handle at argument 0 a cleared 0xC-byte block and the shared static 0x08D75EC0, then tail-calls
// 0x08893BAC(handle, 0x40).
void func_08893F7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 handle = argument(ctx, 0);
    const u32 holder = 0x08D75EC0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 block = call(rt, ctx, 0x08B62344u, {0xCu});
        put(rt, block, 0u);
        put(rt, block + 4u, 0u);
        put(rt, block + 8u, 0u);
        put(rt, handle, block);
        init_static_317(rt, ctx, 0x08D75EB8u, holder, 0x08CC1DA8u);
        put(rt, handle + 4u, holder);
    }
    tail_call(ctx, 0x08893BACu, {handle, 0x40u});
}

// Gives the handle at argument 0 a 0x24-byte block (+0x1C cleared) and the shared static 0x08D75ED0, then tail-calls
// 0x0889406C(handle).
void func_08894444(Runtime &rt, AllegrexContext &ctx) {
    const u32 handle = argument(ctx, 0);
    const u32 holder = 0x08D75ED0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 block = call(rt, ctx, 0x08B62344u, {0x24u});
        put(rt, block + 0x1Cu, 0u);
        put(rt, handle, block);
        init_static_317(rt, ctx, 0x08D75EC8u, holder, 0x08CC1DD8u);
        put(rt, handle + 4u, holder);
    }
    tail_call(ctx, 0x0889406Cu, {handle});
}

// Copy-constructs the handle at argument 0 from the one at argument 1: a new 0x24-byte block, the shared static
// 0x08D75ED0, then the nine words of the source block. Returns the last word copied.
void func_08894574(Runtime &rt, AllegrexContext &ctx) {
    const u32 handle = argument(ctx, 0);
    const u32 other = argument(ctx, 1);
    const u32 holder = 0x08D75ED0u;
    GuestFrame frame(ctx, 0x20u);
    const u32 block = call(rt, ctx, 0x08B62344u, {0x24u});
    put(rt, block + 0x1Cu, 0u);
    put(rt, handle, block);
    init_static_317(rt, ctx, 0x08D75EC8u, holder, 0x08CC1DD8u);
    const u32 source = word(rt, other);
    const u32 target = word(rt, handle);
    put(rt, handle + 4u, holder);
    for (u32 chunk = 0u; chunk < 0x20u; chunk += 0x10u) {
        u32 words[4];
        for (u32 i = 0u; i < 4u; ++i) words[i] = word(rt, source + chunk + i * 4u);
        for (u32 i = 0u; i < 4u; ++i) put(rt, target + chunk + i * 4u, words[i]);
    }
    const u32 last = word(rt, source + 0x20u);
    put(rt, target + 0x20u, last);
    give(ctx, last);
}

// Stores the unaligned word at argument 2 into +0x54 of the object (argument 0), calls 0x08898230 and returns the
// pointer argument plus its result.
void func_088947C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 value = unaligned_word(rt, source);
    put(rt, object + 0x54u, value);
    give(ctx, value);
    const u32 length = call(rt, ctx, 0x08898230u, {object, argument(ctx, 1), source});
    give(ctx, source + length);
}

// Counts the non-zero answers of 0x08B1C958(stream, 1) on the stream at +0x28, then returns
// (1 << count) + 0x08B1C958(stream, count).
void func_08894C6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 stream = argument(ctx, 0) + 0x28u;
    GuestFrame frame(ctx, 0x10u);
    u32 count = 0u;
    while (call_wide(rt, ctx, 0x08B1C958u, {stream, 1u}) != 0u) ++count;
    const u32 low = call(rt, ctx, 0x08B1C958u, {stream, count});
    give(ctx, (1u << (count & 31u)) + low);
}

// Once per object (flag byte +0x18): if +0 is set, refreshes the size at +0xC when needed and writes the words +8, +0xC
// and +0x10, byte-reversed, into the header 0x08894B60 gives. Returns the flag (1 after the set-up).
void func_08894EC4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 done = u8_at(rt, object + 0x18u);
    if (done != 0u) {
        give(ctx, done);
        return;
    }
    u32 data = word(rt, object);
    if (data != 0u) {
        if (word(rt, object + 0x14u) == 0u) {
            const s32 count = s32_at(rt, object + 0x24u);
            if (count > 0) {
                give(ctx, static_cast<u32>(count));
                call(rt, ctx, 0x08894B70u, {object, static_cast<u32>(count)});
                const u32 end = word(rt, object + 0x2Cu);
                const u32 begin = word(rt, object + 0x28u);
                data = word(rt, object);
                put(rt, object + 0xCu, end - begin + 0x21u);
            }
        }
        const u32 header = call(rt, ctx, 0x08894B60u, {data});
        put(rt, header + 0xCu, __builtin_bswap32(word(rt, object + 8u)));
        put(rt, header + 8u, __builtin_bswap32(word(rt, object + 0xCu)));
        put(rt, header + 0x10u, __builtin_bswap32(word(rt, object + 0x10u)));
    }
    put8(rt, object + 0x18u, 1u);
    give(ctx, 1u);
}

} // namespace st_08892990
} // namespace gt::game

GT_DECOMP(0x08892990u, gt::game::st_08892990::func_08892990, gt::ReturnKind::Word);
GT_DECOMP(0x08892A7Cu, gt::game::st_08892990::func_08892A7C, gt::ReturnKind::Word);
GT_DECOMP(0x08893054u, gt::game::st_08892990::func_08893054, gt::ReturnKind::Word);
GT_DECOMP(0x08893884u, gt::game::st_08892990::func_08893884, gt::ReturnKind::Word);
GT_DECOMP(0x08893B80u, gt::game::st_08892990::func_08893B80, gt::ReturnKind::Word);
GT_DECOMP(0x08893F7Cu, gt::game::st_08892990::func_08893F7C, gt::ReturnKind::Word);
GT_DECOMP(0x08894444u, gt::game::st_08892990::func_08894444, gt::ReturnKind::Word);
GT_DECOMP(0x08894574u, gt::game::st_08892990::func_08894574, gt::ReturnKind::Word);
GT_DECOMP(0x088947C4u, gt::game::st_08892990::func_088947C4, gt::ReturnKind::Word);
GT_DECOMP(0x08894C6Cu, gt::game::st_08892990::func_08894C6C, gt::ReturnKind::Word);
GT_DECOMP(0x08894EC4u, gt::game::st_08892990::func_08894EC4, gt::ReturnKind::Word);
