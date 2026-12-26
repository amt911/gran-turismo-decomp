// Structured rewrites of functions from 08892990 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_08892990
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08892990;

// Creates the 0xB0-byte object of the handle at argument 0: clears its fields, stores it at +0 and the shared static
// 0x08D75EA0 at +4, and points the object's +0x14 back at the handle. Returns the object.
GT_FUNCTION(0x08892990u, func_08892990, Word, (Game &game, u32 handle)) {
    const u32 holder = 0x08D75EA0u;
    Frame frame(game, 0x20u);
    const u32 object = static_cast<u32>(func_08B62344(game, 0xB0u));
    put(game, object, 0u);
    put(game, object + 4u, 0u);
    func_0888F3CC(game, object + 8u);
    put8(game, object + 0x10u, 0u);
    put8(game, object + 0x11u, 0u);
    func_08891194(game, object + 0x14u);
    for (u32 offset = 0x8Cu; offset <= 0x9Cu; offset += 4u) put(game, object + offset, 0u);
    put8(game, object + 0xA0u, 0u);
    put(game, object + 0xA4u, 0u);
    put(game, object + 0xA8u, 0u);
    put8(game, object + 0xACu, 0u);
    put8(game, object + 0xADu, 0u);
    put(game, handle, object);
    init_static_317(game.rt, game.ctx, 0x08D75E98u, holder, 0x08CC1D48u);
    const u32 stored = word(game, handle);
    put(game, handle + 4u, holder);
    put(game, stored + 0x14u, handle);
    return stored;
}

// Creates the 0xB0-byte object of the handle at argument 0: clears its fields, stores it at +0 and the shared static
// 0x08D75EA0 at +4, and points the object's +0x14 back at the handle. Returns the object.
GT_FUNCTION(0x08892A7Cu, func_08892A7C, Void, (Game &game, u32 handle)) {
    const u32 holder = 0x08D75EA0u;
    Frame frame(game, 0x20u);
    const u32 object = static_cast<u32>(func_08B62344(game, 0xB0u));
    put(game, object, 0u);
    put(game, object + 4u, 0u);
    func_0888F3CC(game, object + 8u);
    put8(game, object + 0x10u, 0u);
    put8(game, object + 0x11u, 0u);
    func_08891194(game, object + 0x14u);
    for (u32 offset = 0x8Cu; offset <= 0x9Cu; offset += 4u) put(game, object + offset, 0u);
    put8(game, object + 0xA0u, 0u);
    put(game, object + 0xA4u, 0u);
    put(game, object + 0xA8u, 0u);
    put8(game, object + 0xACu, 0u);
    put8(game, object + 0xADu, 0u);
    put(game, handle, object);
    init_static_317(game.rt, game.ctx, 0x08D75E98u, holder, 0x08CC1D48u);
    const u32 stored = word(game, handle);
    put(game, handle + 4u, holder);
    put(game, stored + 0x14u, handle);
}

// Sets up the tables of the object at argument 0: header bytes, 4 groups of 3 records of 0x14C bytes, 3 blocks 0x26D0
// apart from +0xFD8, and the cleared fields from +0x8448.
GT_FUNCTION(0x08893054u, func_08893054, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    put8(game, object + 2u, 2u);
    put8(game, object + 3u, 1u);
    put8(game, object, 0u);
    put8(game, object + 1u, 1u);
    func_08B28DCC(game, object + 4u);
    put(game, object + 0x30u, 0u);
    put(game, object + 0x34u, 0u);
    u32 group = object + 0x38u;
    for (u32 i = 0u; i < 4u; ++i, group += 0x3E8u) {
        for (u32 j = 0u; j < 3u; ++j) func_08893AC8(game, group + j * 0x14Cu);
        for (u32 j = 0u; j < 3u; ++j) gt_libc_memset(game, group + j * 0x14Cu, 0u, 0x14Cu);
    }
    for (u32 i = 0u; i < 3u; ++i) func_08892BA4(game, object + 0xFD8u + i * 0x26D0u);
    put(game, object + 0x8460u, 0u);
    put8(game, object + 0x8448u, 0u);
    for (u32 offset = 0x844Cu; offset <= 0x845Cu; offset += 4u) put(game, object + offset, 0u);
}

// Sets up the tables of the object at argument 0: header bytes, 4 groups of 3 records of 0x14C bytes, 3 blocks 0x26D0
// apart from +0xFD8, and the cleared fields from +0x8448.
GT_FUNCTION(0x08893884u, func_08893884, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    put8(game, object + 2u, 2u);
    put8(game, object + 3u, 1u);
    put8(game, object, 0u);
    put8(game, object + 1u, 1u);
    func_08B28DCC(game, object + 4u);
    put(game, object + 0x30u, 0u);
    put(game, object + 0x34u, 0u);
    u32 group = object + 0x38u;
    for (u32 i = 0u; i < 4u; ++i, group += 0x3E8u) {
        for (u32 j = 0u; j < 3u; ++j) func_08893AC8(game, group + j * 0x14Cu);
        for (u32 j = 0u; j < 3u; ++j) gt_libc_memset(game, group + j * 0x14Cu, 0u, 0x14Cu);
    }
    for (u32 i = 0u; i < 3u; ++i) func_08892BA4(game, object + 0xFD8u + i * 0x26D0u);
    put(game, object + 0x8460u, 0u);
    put8(game, object + 0x8448u, 0u);
    for (u32 offset = 0x844Cu; offset <= 0x845Cu; offset += 4u) put(game, object + offset, 0u);
    return object + 0x10000u;
}

// Entry argument 1 of the word table at 0x08CDD054, or 0 when the index is outside 0..10.
GT_FUNCTION(0x08893B80u, func_08893B80, Word, (Game &game, u32, s32 index)) {
    u32 value = 0u;
    if (index >= 0 && index < 11) value = word(game, 0x08CDD054u + static_cast<u32>(index) * 4u);
    return value;
}

// Gives the handle at argument 0 a cleared 0xC-byte block and the shared static 0x08D75EC0, then tail-calls
// 0x08893BAC(handle, 0x40).
GT_FUNCTION(0x08893F7Cu, func_08893F7C, Void, (Game &game, u32 handle)) {
    const u32 holder = 0x08D75EC0u;
    {
        Frame frame(game, 0x10u);
        const u32 block = static_cast<u32>(func_08B62344(game, 0xCu));
        put(game, block, 0u);
        put(game, block + 4u, 0u);
        put(game, block + 8u, 0u);
        put(game, handle, block);
        init_static_317(game.rt, game.ctx, 0x08D75EB8u, holder, 0x08CC1DA8u);
        put(game, handle + 4u, holder);
    }
    func_08893BAC(game, handle, 0x40u);
}

// Gives the handle at argument 0 a 0x24-byte block (+0x1C cleared) and the shared static 0x08D75ED0, then tail-calls
// 0x0889406C(handle).
GT_FUNCTION(0x08894444u, func_08894444, Void, (Game &game, u32 handle)) {
    const u32 holder = 0x08D75ED0u;
    {
        Frame frame(game, 0x10u);
        const u32 block = static_cast<u32>(func_08B62344(game, 0x24u));
        put(game, block + 0x1Cu, 0u);
        put(game, handle, block);
        init_static_317(game.rt, game.ctx, 0x08D75EC8u, holder, 0x08CC1DD8u);
        put(game, handle + 4u, holder);
    }
    func_0889406C(game, handle);
}

// Copy-constructs the handle at argument 0 from the one at argument 1: a new 0x24-byte block, the shared static
// 0x08D75ED0, then the nine words of the source block. Returns the last word copied.
GT_FUNCTION(0x08894574u, func_08894574, Void, (Game &game, u32 handle, u32 other)) {
    const u32 holder = 0x08D75ED0u;
    Frame frame(game, 0x20u);
    const u32 block = static_cast<u32>(func_08B62344(game, 0x24u));
    put(game, block + 0x1Cu, 0u);
    put(game, handle, block);
    init_static_317(game.rt, game.ctx, 0x08D75EC8u, holder, 0x08CC1DD8u);
    const u32 source = word(game, other);
    const u32 target = word(game, handle);
    put(game, handle + 4u, holder);
    for (u32 chunk = 0u; chunk < 0x20u; chunk += 0x10u) {
        u32 words[4];
        for (u32 i = 0u; i < 4u; ++i) words[i] = word(game, source + chunk + i * 4u);
        for (u32 i = 0u; i < 4u; ++i) put(game, target + chunk + i * 4u, words[i]);
    }
    const u32 last = word(game, source + 0x20u);
    put(game, target + 0x20u, last);
}

// Stores the unaligned word at argument 2 into +0x54 of the object (argument 0), calls 0x08898230 and returns the
// pointer argument plus its result.
GT_FUNCTION(0x088947C4u, func_088947C4, Word, (Game &game, u32 object, u32, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 value = unaligned_word(game, source);
    put(game, object + 0x54u, value);
    const u32 length = func_08898230(game);
    return source + length;
}

// Counts the non-zero answers of 0x08B1C958(stream, 1) on the stream at +0x28, then returns
// (1 << count) + 0x08B1C958(stream, count).
GT_FUNCTION(0x08894C6Cu, func_08894C6C, Word, (Game &game, u32 a0)) {
    const u32 stream = a0 + 0x28u;
    Frame frame(game, 0x10u);
    u32 count = 0u;
    while (func_08B1C958(game, stream, 1u) != 0u) ++count;
    const u32 low = static_cast<u32>(func_08B1C958(game, stream, count));
    return (1u << (count & 31u)) + low;
}

// Once per object (flag byte +0x18): if +0 is set, refreshes the size at +0xC when needed and writes the words +8, +0xC
// and +0x10, byte-reversed, into the header 0x08894B60 gives. Returns the flag (1 after the set-up).
GT_FUNCTION(0x08894EC4u, func_08894EC4, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    const u32 done = u8_at(game, object + 0x18u);
    if (done != 0u) {
        return;
    }
    u32 data = word(game, object);
    if (data != 0u) {
        if (word(game, object + 0x14u) == 0u) {
            const s32 count = s32_at(game, object + 0x24u);
            if (count > 0) {
                func_08894B70(game, object, static_cast<u32>(count));
                const u32 end = word(game, object + 0x2Cu);
                const u32 begin = word(game, object + 0x28u);
                data = word(game, object);
                put(game, object + 0xCu, end - begin + 0x21u);
            }
        }
        const u32 header = func_08894B60(game, data);
        put(game, header + 0xCu, __builtin_bswap32(word(game, object + 8u)));
        put(game, header + 8u, __builtin_bswap32(word(game, object + 0xCu)));
        put(game, header + 0x10u, __builtin_bswap32(word(game, object + 0x10u)));
    }
    put8(game, object + 0x18u, 1u);
}

} // namespace gt::game
