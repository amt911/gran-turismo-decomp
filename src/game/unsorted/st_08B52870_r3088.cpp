// Structured rewrites of functions from 08B52870 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B52870_r3088 {

using namespace gt::game::structured;

namespace {

// The fresh value the original's callee leaves in caller-saved argument register n after the first call; only the
// equivalence harness exposes it (the call is a throw in the real game, so the code after it is unreachable there).
#ifdef EQUIV_MAX_CALLS
static u32 fresh_argument_r3088(const AllegrexContext &, unsigned n) {
    extern u32 o_fresh[64][8] asm("_ZN12_GLOBAL__N_17o_freshE");
    return o_fresh[0][n];
}
#else
static u32 fresh_argument_r3088(const AllegrexContext &ctx, unsigned n) {
    return argument(ctx, n);
}
#endif

} // namespace

// Allocates (0x08B59AC8) unit * (width rounded up to 64) * height bytes, unit 4 for kind 3 else 2, and describes it in the
// object (a0 = object, a1 = width, a2 = height, a3 = kind). Returns 1 when the block was allocated, else 0.
void func_08B52870(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 width = argument(ctx, 1);
    const u32 height = argument(ctx, 2);
    const u32 kind = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const SavedAndReloaded callers(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    VisibleRegisters registers(ctx);
    registers.set(0u, object);
    registers.set(1u, height);
    registers.set(2u, width);
    registers.set(3u, kind);
    const u32 unit = kind == 3u ? 4u : 2u;
    const u32 stride = (width + 0x3Fu) & ~0x3Fu;
    const u32 size = unit * stride * height;
    const u32 block = call(rt, ctx, 0x08B59AC8u, {size, stride, height, kind ^ 3u});
    put(rt, object, block);
    u32 allocated = 0u;
    if (block != 0u) {
        put(rt, object + 0x1Cu, height);
        allocated = 1u;
        put(rt, object + 4u, kind);
        put(rt, object + 0x18u, width);
        put(rt, object + 8u, width);
        put(rt, object + 0xCu, height);
        put(rt, object + 0x10u, 0u);
        put(rt, object + 0x14u, 0u);
    }
    give(ctx, allocated);
}

// Appends `count` characters at `chars` to the string (argument 0; length at text-0xC, capacity -8, shares -4), making room
// first when it is too small or shared. `chars` may point into the string itself. Returns the string.
void func_08B952A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    u32 chars = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const Saved callers(rt, ctx, frame, {{19u, 0xCu}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0x10u}, {18u, 0x8u}});
    if (count != 0u) {
        u32 text = word(rt, string);
        u32 length = word(rt, text - 0xCu);
        u32 capacity;
        u32 total;
        if (0x3FFFFFFCu - length < count) {
            // The call throws. Should it return, the original goes on with the v0, v1, a1 and a2 it leaves.
            const GuestResult report = call_full(rt, ctx, 0x08B5ADDCu, {0x08C9F710u, length, count});
            length = report.a1;
            capacity = report.v0;
            text = report.v1;
            total = fresh_argument_r3088(ctx, 2u) + length;
        } else {
            capacity = word(rt, text - 8u);
            total = count + length;
        }
        if (capacity < total || s32_at(rt, text - 4u) > 0) {
            if (chars < text || text + length < chars) {
                call(rt, ctx, 0x08B951FCu, {string, total, count});
                text = word(rt, string);
            } else {
                const u32 offset = chars - text;
                call(rt, ctx, 0x08B951FCu, {string, total, count});
                text = word(rt, string);
                chars = text + offset;
            }
        }
        const u32 end = text + word(rt, text - 0xCu);
        if (count == 1u) {
            put8(rt, end, u8_at(rt, chars));
        } else {
            call(rt, ctx, guest::memcpy, {end, chars, count});
        }
        text = word(rt, string);
        put(rt, text - 4u, 0u);
        put(rt, text - 0xCu, total);
        put8(rt, text + total, u8_at(rt, 0x08CBF760u));
    }
    give(ctx, string);
}

// Reserves room for `count` 4-byte elements (a1) in the vector {begin, end, capacity end} at a0; more than 0x3FFFFFFF raises an
// error. When it has to grow, it moves the elements to a new block, frees the old one and returns the new end; else 0.
void func_08C219C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    u32 count = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    u32 pointer = vector;
    if (0x3FFFFFFFu < count) {
        // The capacity test reads a0 and a1 as the error call leaves them.
        const GuestResult report = call_full(rt, ctx, 0x08B5ADDCu, {0x08CB02C0u, count});
        count = report.a1;
        pointer = fresh_argument_r3088(ctx, 0u);
    }
    const u32 begin = word(rt, pointer);
    const u32 capacity = static_cast<u32>(signed_of(word(rt, pointer + 8u) - begin) >> 2);
    if (capacity >= count) {
        give(ctx, 0u);
        return;
    }
    const u32 end = word(rt, pointer + 4u);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 2);
    const u32 bytes = count * 4u;
    const u32 fresh = call(rt, ctx, 0x08A5BC20u, {bytes, 4u});
    call(rt, ctx, 0x08B856F4u, {begin, end, fresh, frame.at(0x0u)});
    call(rt, ctx, 0x08B856B0u, {word(rt, vector), word(rt, vector + 4u), frame.at(0x1u)});
    const u32 old = word(rt, vector);
    const s32 old_capacity = signed_of(word(rt, vector + 8u) - old) >> 2;
    if (old != 0u) call(rt, ctx, 0x08A5BC54u, {old, static_cast<u32>(old_capacity) * 4u, 4u});
    const u32 new_end = fresh + size * 4u;
    put(rt, vector + 8u, fresh + bytes);
    put(rt, vector + 4u, new_end);
    put(rt, vector, fresh);
    give(ctx, new_end);
}

// Reserves room for `wanted` 16-byte elements (argument 1) in the vector {begin, end, capacity end} (argument 0).
// More than 0x0FFFFFFF raises the length error; a grown vector returns its new end, one that is big enough returns 0.
void func_08C4F32C(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    u32 wanted = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    u32 pointer = vector;
    if (0x0FFFFFFFu < wanted) {
        const GuestResult report = call_full(rt, ctx, 0x08B5ADDCu, {0x08CB538Cu, wanted});
        wanted = report.a1;
        pointer = fresh_argument_r3088(ctx, 0u);
    }
    const u32 capacity_end = word(rt, pointer + 8u);
    const u32 begin = word(rt, pointer);
    if (static_cast<u32>(signed_of(capacity_end - begin) >> 4) >= wanted) {
        give(ctx, 0u);
        return;
    }
    const u32 end = word(rt, pointer + 4u);
    const s32 size = signed_of(end - begin) >> 4;
    u32 storage = 0u;
    u32 bytes = 0u;
    if (wanted != 0u) {
        bytes = wanted * 16u;
        storage = call(rt, ctx, 0x08B35DA0u, {bytes});
    }
    call(rt, ctx, 0x08C4F268u, {begin, end, storage, frame.at(0u)});
    call(rt, ctx, 0x08C4F218u, {word(rt, vector), word(rt, vector + 4u), frame.at(1u)});
    const u32 old_storage = word(rt, vector);
    const u32 used = static_cast<u32>(size) * 16u;
    if (old_storage != 0u) call(rt, ctx, guest::free, {old_storage});
    put(rt, vector + 8u, storage + bytes);
    put(rt, vector + 4u, storage + used);
    put(rt, vector, storage);
    give(ctx, storage + used);
}

} // namespace st_08B52870_r3088
} // namespace gt::game

GT_DECOMP(0x08B52870u, gt::game::st_08B52870_r3088::func_08B52870, gt::ReturnKind::Word);
GT_DECOMP(0x08B952A8u, gt::game::st_08B52870_r3088::func_08B952A8, gt::ReturnKind::Word);
GT_DECOMP(0x08C219C4u, gt::game::st_08B52870_r3088::func_08C219C4, gt::ReturnKind::Word);
GT_DECOMP(0x08C4F32Cu, gt::game::st_08B52870_r3088::func_08C4F32C, gt::ReturnKind::Word);
