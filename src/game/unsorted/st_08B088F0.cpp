// Structured rewrites of functions from 08B088F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B088F0 {

using namespace gt::game::structured;

namespace {

// Copies `size` bytes from source to destination, 16 bytes per step: word by word when both are 4-aligned, byte by byte otherwise.
static void copy_chunks_626(Runtime &rt, u32 destination, u32 source, u32 size) {
    const u32 end = source + size;
    const bool aligned = ((source | destination) & 3u) == 0u;
    do {
        if (aligned) {
            const u32 w0 = word(rt, source);
            const u32 w1 = word(rt, source + 4u);
            const u32 w2 = word(rt, source + 8u);
            const u32 w3 = word(rt, source + 0xCu);
            put(rt, destination, w0);
            put(rt, destination + 4u, w1);
            put(rt, destination + 8u, w2);
            put(rt, destination + 0xCu, w3);
        } else {
            const u32 w0 = unaligned_word(rt, source);
            const u32 w1 = unaligned_word(rt, source + 4u);
            const u32 w2 = unaligned_word(rt, source + 8u);
            const u32 w3 = unaligned_word(rt, source + 0xCu);
            put_unaligned(rt, destination, w0);
            put_unaligned(rt, destination + 4u, w1);
            put_unaligned(rt, destination + 8u, w2);
            put_unaligned(rt, destination + 0xCu, w3);
        }
        source += 0x10u;
        destination += 0x10u;
    } while (source != end);
}

} // namespace

// Copies 0xC0 bytes from source (a1) to destination (a0) + 0xE4, 16 bytes per step, word by word when both are 4-aligned and
// byte by byte otherwise; leaves the end addresses in a2/a3, the end in t0 and the last words in v0/v1/a0/a1.
void func_08B088F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 1);
    u32 destination = argument(ctx, 0) + 0xE4u;
    const u32 end = source + 0xC0u;
    const bool aligned = ((source | destination) & 3u) == 0u;
    u32 from = source;
    u32 last0 = 0u, last1 = 0u, last2 = 0u, last3 = 0u;
    do {
        if (aligned) {
            last0 = word(rt, from);
            last1 = word(rt, from + 4u);
            last2 = word(rt, from + 8u);
            last3 = word(rt, from + 0xCu);
            put(rt, destination, last0);
            put(rt, destination + 4u, last1);
            put(rt, destination + 8u, last2);
            put(rt, destination + 0xCu, last3);
        } else {
            last0 = unaligned_word(rt, from);
            last1 = unaligned_word(rt, from + 4u);
            last2 = unaligned_word(rt, from + 8u);
            last3 = unaligned_word(rt, from + 0xCu);
            put_unaligned(rt, destination, last0);
            put_unaligned(rt, destination + 4u, last1);
            put_unaligned(rt, destination + 8u, last2);
            put_unaligned(rt, destination + 0xCu, last3);
        }
        from += 0x10u;
        destination += 0x10u;
    } while (from != end);
    give(ctx, last0);
}

// Copies structure a1 into a0: scalar fields, the part at +0x10 via 0x08B09298, the word +0x40, 0xA0 bytes from +0x44,
// 0xC0 bytes from +0xE4 and the word +0x1A8; returns that last word.
void func_08B08B60(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 destination = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    put8(rt, destination + 8u, u8_at(rt, source + 8u));
    put(rt, destination, word(rt, source));
    put(rt, destination + 4u, word(rt, source + 4u));
    put8(rt, destination + 9u, u8_at(rt, source + 9u));
    put8(rt, destination + 0xAu, u8_at(rt, source + 0xAu));
    put(rt, destination + 0xCu, word(rt, source + 0xCu));
    put8(rt, destination + 0x38u, static_cast<u32>(s8_at(rt, source + 0x38u)));
    put8(rt, destination + 0x39u, static_cast<u32>(s8_at(rt, source + 0x39u)));
    put8(rt, destination + 0x3Au, static_cast<u32>(s8_at(rt, source + 0x3Au)));
    put16(rt, destination + 0x1A4u, u16_at(rt, source + 0x1A4u));
    put16(rt, destination + 0x3Cu, static_cast<u32>(s16_at(rt, source + 0x3Cu)));
    call(rt, ctx, 0x08B09298u, {destination + 0x10u, source + 0x10u});
    put(rt, destination + 0x40u, word(rt, source + 0x40u));
    copy_chunks_626(rt, destination + 0x44u, source + 0x44u, 0xA0u);
    copy_chunks_626(rt, destination + 0xE4u, source + 0xE4u, 0xC0u);
    const u32 last = word(rt, source + 0x1A8u);
    put(rt, destination + 0x1A8u, last);
    give(ctx, last);
}

// Allocates a 0x1AC-byte block with 0x08B62344, initialises block+0x10 with 0x08B09F98, stores it at *this and tail-calls 0x08B08AE0(this).
void func_08B09220(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 block = call(rt, ctx, 0x08B62344u, {0x1ACu});
        call(rt, ctx, 0x08B09F98u, {block + 0x10u});
        put(rt, self, block);
    }
    tail_call(ctx, 0x08B08AE0u, {self});
}

// Copies 0x20 bytes from a1 to a0, then the two words that follow the source (at +0x20 / +0x24) to the destination (+0x20 / +0x24).
void func_08B09298(Runtime &rt, AllegrexContext &ctx) {
    u32 from = argument(ctx, 1);
    u32 to = argument(ctx, 0);
    const u32 end = from + 0x20u;
    do {
        const u32 w0 = word(rt, from);
        const u32 w1 = word(rt, from + 4u);
        const u32 w2 = word(rt, from + 8u);
        const u32 w3 = word(rt, from + 0xCu);
        put(rt, to, w0);
        put(rt, to + 4u, w1);
        put(rt, to + 8u, w2);
        put(rt, to + 0xCu, w3);
        from += 0x10u;
        to += 0x10u;
    } while (from != end);
    const u32 next_hi = word(rt, from + 4u);
    const u32 next_lo = word(rt, from);
    put(rt, to + 4u, next_hi);
    put(rt, to, next_lo);
    give(ctx, next_hi);
}

// Locks 0x08D47420 with 0x08B344E0, calls the virtual method at +8 of every object in the list at 0x08D47418 (next at node+8),
// then tail-calls 0x08B3457C(0x08D47420).
void func_08B093D4(Runtime &rt, AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B344E0u, {0x08D47420u});
        for (u32 node = word(rt, 0x08D47418u); node != 0u; node = word(rt, node + 8u)) {
            const u32 object = word(rt, node);
            call_virtual(rt, ctx, object, 8u, {object});
        }
    }
    tail_call(ctx, 0x08B3457Cu, {0x08D47420u});
}

// Calls 0x08B09264(a0), then tail-calls 0x08B0957C(a0, a1).
void func_08B09618(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B09264u, {self});
    }
    tail_call(ctx, 0x08B0957Cu, {self, value});
}

// While the word at 0x08D4744C is non-zero: calls 0x08B2EFDC(-1, -1), re-reads the word and, if still non-zero, calls 0x08B09824(a0).
// Returns that word (v0).
void func_08B098A8(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kFlag = 0x08D4744Cu;
    const u32 handle = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    u32 flag = word(rt, kFlag);
    while (flag != 0u) {
        call(rt, ctx, 0x08B2EFDCu, {0xFFFFFFFFu, 0xFFFFFFFFu});
        flag = word(rt, kFlag);
        if (flag == 0u) break;
        call(rt, ctx, 0x08B09824u, {handle});
        flag = word(rt, kFlag);
    }
    give(ctx, flag);
}

// Builds a record from a1 into a frame buffer with 0x08B09F98(buffer, a1), tests 0x08B09438(a0, buffer), and if it is non-zero
// returns 0x08B096DC(a1, buffer); otherwise returns 0.
void func_08B0A034(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 other = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 buffer = frame.at(0u);
    call(rt, ctx, 0x08B09F98u, {buffer, other});
    const u32 found = call(rt, ctx, 0x08B09438u, {self, buffer});
    u32 result = 0u;
    if (found != 0u) result = call(rt, ctx, 0x08B096DCu, {other, buffer});
    give(ctx, result);
}

// Calls 0x08B09DE4(a0, a2). When the flag at 0x08D47348 is set, fills a record {5, a1, 0, -1, -1, 0, 0, 0} in the frame and
// calls 0x08B09538(record). v0 is the flag, or the record call's answer when it ran.
void func_08B0A340(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08B09DE4u, {self, argument(ctx, 2)});
    const u32 flag = word(rt, 0x08D47348u);
    give(ctx, flag);
    if (flag != 0u) {
        const u32 record = frame.at(0u);
        put(rt, record, 5u);
        put(rt, record + 4u, value);
        put(rt, record + 8u, 0u);
        put(rt, record + 0xCu, 0xFFFFFFFFu);
        put(rt, record + 0x10u, 0xFFFFFFFFu);
        put(rt, record + 0x14u, 0u);
        put(rt, record + 0x18u, 0u);
        put(rt, record + 0x1Cu, 0u);
        call(rt, ctx, 0x08B09538u, {record});
    }
}

// Under the lock at 0x08D473E8 (0x08B344E0 / 0x08B3457C), returns the object at *(*(a0)+0x110) when non-null with byte +0xAC non-zero,
// else 0.
void func_08B0A5F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B344E0u, {0x08D473E8u});
    const u32 object = word(rt, word(rt, self) + 0x110u);
    u32 result = 0u;
    if (object != 0u && u8_at(rt, object + 0xACu) != 0u) result = object;
    call(rt, ctx, 0x08B3457Cu, {0x08D473E8u});
    give(ctx, result);
}

// Allocates 0x10 bytes with 0x08B2B4D8(0x10, a2) into a0+0xC, calls 0x08B79A88(block, a1, a2), sets byte a0+8 to 1 and word a0+0x10 to a2;
// returns the 0x08B79A88 result.
void func_08B0B154(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 size = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 block = call(rt, ctx, 0x08B2B4D8u, {0x10u, size});
    put(rt, self + 0xCu, block);
    call(rt, ctx, 0x08B79A88u, {block, source, size});
    put8(rt, self + 8u, 1u);
    put(rt, self + 0x10u, size);
}

} // namespace st_08B088F0
} // namespace gt::game

GT_DECOMP(0x08B088F0u, gt::game::st_08B088F0::func_08B088F0, gt::ReturnKind::Word);
GT_DECOMP(0x08B08B60u, gt::game::st_08B088F0::func_08B08B60, gt::ReturnKind::Word);
GT_DECOMP(0x08B09220u, gt::game::st_08B088F0::func_08B09220, gt::ReturnKind::Word);
GT_DECOMP(0x08B09298u, gt::game::st_08B088F0::func_08B09298, gt::ReturnKind::Word);
GT_DECOMP(0x08B093D4u, gt::game::st_08B088F0::func_08B093D4, gt::ReturnKind::Word);
GT_DECOMP(0x08B09618u, gt::game::st_08B088F0::func_08B09618, gt::ReturnKind::Word);
GT_DECOMP(0x08B098A8u, gt::game::st_08B088F0::func_08B098A8, gt::ReturnKind::Word);
GT_DECOMP(0x08B0A034u, gt::game::st_08B088F0::func_08B0A034, gt::ReturnKind::Word);
GT_DECOMP(0x08B0A340u, gt::game::st_08B088F0::func_08B0A340, gt::ReturnKind::Word);
GT_DECOMP(0x08B0A5F0u, gt::game::st_08B088F0::func_08B0A5F0, gt::ReturnKind::Word);
GT_DECOMP(0x08B0B154u, gt::game::st_08B088F0::func_08B0B154, gt::ReturnKind::Word);
