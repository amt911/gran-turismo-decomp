// Structured rewrites of functions from 08AC2910 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Stores the byte value at *out, calls 0x08AC287C(owner, out); when that returns 0, calls 0x08AC2894(owner) and stores its
// byte at *out. Returns 1 when the second call ran, else 0.
GT_FUNCTION(0x08AC2910u, func_08AC2910, Void, (Game &game, u32 owner, u32 out, u32 value)) {
    Frame frame(game, 0x10u);
    put8(game, out, value);
    if (func_08AC287C(game, owner) == 0u) {
        const u32 answer = func_08AC2894(game, owner);
        put8(game, out, answer);
    }
}

// Stores the halfword value at *out, calls 0x08AC287C(owner, out); when that returns 1, calls 0x08AC28B8(owner, 0) and
// stores the halfword at *out. Returns 1 when the second call ran, else 0.
GT_FUNCTION(0x08AC29DCu, func_08AC29DC, Word, (Game &game, u32 owner, u32 out, u32 value)) {
    Frame frame(game, 0x10u);
    put16(game, out, value);
    if (func_08AC287C(game, owner) == 1u) {
        const u32 answer = func_08AC28B8(game, owner);
        put16(game, out, answer);
        return 1u;
    } else {
        return 0u;
    }
}

// Stores the float f12 at *out, calls 0x08AC287C(owner, out); when that returns 3, calls 0x08AC28E8(owner, 0) and stores
// its float result at *out. Returns 1 when the second call ran, else 0.
GT_FUNCTION(0x08AC2A34u, func_08AC2A34, Word, (Game &game, u32 owner, u32 out, float value)) {
    Frame frame(game, 0x10u);
    put_float(game, out, value);
    if (func_08AC287C(game, owner) == 3u) {
        put_float(game, out, func_08AC28E8(game, owner));
        return 1u;
    } else {
        return 0u;
    }
}

// Calls slot 0x5C of the singleton object's vtable with (singleton, argument). Returns 0 when the singleton word is null.
GT_FUNCTION(0x08AC2BACu, func_08AC2BAC, Void, (Game &game, u32 value)) {
    const u32 instance = word(game, 0x08CFFCA0u);
    if (instance == 0u) return;
    const u32 table = word(game, instance);
    call_address(game, word(game, table + 0x5Cu), {instance, value});
}

// Initialises the 12-byte header at object (words -1, -1, 0) and tail-calls guest::memset(object + 12, 0, 0x180).
GT_FUNCTION(0x08AC2C94u, func_08AC2C94, Word, (Game &game, u32 object)) {
    put(game, object, 0xFFFFFFFFu);
    put(game, object + 4u, 0xFFFFFFFFu);
    put(game, object + 8u, 0u);
    return gt_libc_memset(game, object + 0xCu, 0u, 0x180u);
}

// Initialises the 12-byte header at object (words -1, -1, 0) and tail-calls guest::memset(object + 12, 0, 0x180).
GT_FUNCTION(0x08AC2CB8u, func_08AC2CB8, Void, (Game &game, u32 object)) {
    put(game, object, 0xFFFFFFFFu);
    put(game, object + 4u, 0xFFFFFFFFu);
    put(game, object + 8u, 0u);
    gt_libc_memset(game, object + 0xCu, 0u, 0x180u);
}

// Takes the s32 handle at *holder: a negative one is returned unchanged; otherwise it is cleared to -1 and
// 0x08C7A860(handle) is tail-called.
GT_FUNCTION(0x08AC2CDCu, func_08AC2CDC, Word, (Game &game, u32 holder)) {
    const u32 handle = word(game, holder);
    if (s32_at(game, holder) < 0) return handle;
    put(game, holder, 0xFFFFFFFFu);
    return call_address(game, 0x08C7A860u, {handle}).v0;
}

// When holder+4 is null returns it; otherwise tail-calls slot 0x34 of holder[0]'s vtable with (holder[0], holder[4]).
GT_FUNCTION(0x08AC2F90u, func_08AC2F90, Void, (Game &game, u32 holder, float f0)) {
    const u32 child = word(game, holder + 4u);
    if (child == 0u) return;
    const u32 object = word(game, holder);
    const u32 table = word(game, object);
    call_address(game, word(game, table + 0x34u), {object, child}, {f0});
}

// Copies the 0x120-byte block at base + 0xC94 to destination when length >= 0x118, word-wise when both are aligned, else
// byte-wise. Returns 1 when copied, else 0.
GT_FUNCTION(0x08AC3490u, func_08AC3490, Word, (Game &game, u32 base, u32 destination, u32 a2)) {
    if (signed_of(a2) < 0x118) {
        return 0u;
    }
    const u32 end = base + 0xDA4u;
    u32 in = base + 0xC94u;
    u32 out = destination;
    if (((in | out) & 3u) == 0u) {
        do {
            const u32 w0 = word(game, in);
            const u32 w1 = word(game, in + 4u);
            const u32 w2 = word(game, in + 8u);
            const u32 w3 = word(game, in + 0xCu);
            put(game, out, w0);
            put(game, out + 4u, w1);
            put(game, out + 8u, w2);
            put(game, out + 0xCu, w3);
            in += 0x10u;
            out += 0x10u;
        } while (in != end);
        put(game, out, word(game, end));
        put(game, out + 4u, word(game, end + 4u));
    } else {
        do {
            const u32 w0 = word(game, in);
            const u32 w1 = word(game, in + 4u);
            const u32 w2 = word(game, in + 8u);
            const u32 w3 = word(game, in + 0xCu);
            put_unaligned(game, out, w0);
            put_unaligned(game, out + 4u, w1);
            put_unaligned(game, out + 8u, w2);
            put_unaligned(game, out + 0xCu, w3);
            in += 0x10u;
            out += 0x10u;
        } while (in != end);
        put_unaligned(game, out, word(game, end));
        put_unaligned(game, out + 4u, word(game, end + 4u));
    }
    return 1u;
}

// Tail-calls 0x08AC46B8(1, 0xFFFF).
GT_FUNCTION(0x08AC476Cu, func_08AC476C, Word, (Game &game)) {
    return func_08AC46B8(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08AC46B8(0, 0xFFFF).
GT_FUNCTION(0x08AC4778u, func_08AC4778, Word, (Game &game)) {
    return func_08AC46B8(game, 0u, 0xFFFFu);
}

} // namespace gt::game
