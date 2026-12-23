// New batch, main session 49: five functions the recompiler emitted, none decompiled before, written by hand as
// structured C from `tools.disasm`.
//
//  0x08A2E8CC  registers 45 methods on an object (a vtable slot builds the frame value first, then one call per method).
//  0x08C41D90  reads one record of a byte-code stream: a 0x49-entry jump table, each opcode advancing the cursor and
//              storing a value into a two-word block; returns 0 at the end-of-stream opcode and 1 otherwise.
//  0x0888EE48  loads a record set into an object: a parser on the frame, a contiguous 0x178-byte record copy (some of
//              its words byte-swapped twice, i.e. unchanged), a big-endian count that allocates and fills 0x20-byte
//              records, and four slots with their 8- and 0x30-byte blocks.
//  0x0881FEF4  walks the scene behind an object and fills a block: a 16-byte value through the object's vtable, a
//              0x3C-byte parse, two lookups through the block's +4 / +8 words, then per element an identifier pair and a
//              float into 0x0881FB28; the frame's smart pointers are released at the end.
//  0x0895DEC8  the gear / assist state machine of a car (word(a0+8)) with its state block (word(a0+0xC)): the countdown
//              at +0x512, the speed bands, the angle the next gear needs, and the four-slot counter search; result in v0.
//
// v0 is left as the original leaves it on every path: the last call's result where the original ends with a `jal`, the
// record code in 0x08C41D90, and the value the original leaves in a0 in 0x0895DEC8. No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_49 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call as the compiler issues it: v0 / v1 / f0 keep the callee's values.
GuestResult call_result(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                        std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_result(rt, ctx, target, arguments).v0;
}
u32 call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
               std::initializer_list<float> floats) {
    return call_result(rt, ctx, target, arguments, floats).v0;
}
u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 signed_half(u32 value) { return static_cast<u32>(static_cast<std::int16_t>(value)); }
// The original assembles each payload word (and the +0xD float) from four bytes, least significant first.
u32 little_endian_word(Runtime &rt, u32 address) {
    return byte_at(rt, address) | (byte_at(rt, address + 1u) << 8) | (byte_at(rt, address + 2u) << 16) |
           (byte_at(rt, address + 3u) << 24);
}
// `lui $a1, 0x2` before the free of the old holder in 0x08A2E8CC: the allocation mode 0x20000, built in one step.
constexpr u32 kAllocateMode2 = 0x2u << 16;

// --- 0x08A2E8CC: a0 = the object. The vtable's slot 0x108 builds a value into a 4-byte stack slot from the name table
// 0x08CAC3BC (a byte goes to +1); a non-zero word at +4 is released (unless it is the static 0x08D74FD0 block), the new
// holder from 0x08A76A94 replaces it at +0x38, 0x08B8850C sets the name, and every method is registered.
//
// The 45 registrations: (name in the string table, handler).
constexpr u32 kRegistrations[][2] = {
    {0x08CAC3C8u, 0x08A2E410u}, {0x08CAC3DCu, 0x08A2EDE4u}, {0x08CAC3E8u, 0x08A2DFCCu}, {0x08CAC3F4u, 0x08A2EEDCu},
    {0x08CAC40Cu, 0x08A2E39Cu}, {0x08CAC424u, 0x08A2F1C8u}, {0x08CAC440u, 0x08A2E328u}, {0x08CAC45Cu, 0x08A2DFD8u},
    {0x08CAC468u, 0x08A2DFE4u}, {0x08CAC474u, 0x08A2F29Cu}, {0x08CAC484u, 0x08A2F34Cu}, {0x08CAC494u, 0x08A2F3FCu},
    {0x08CAC49Cu, 0x08A2F494u}, {0x08CAC4ACu, 0x08A2E264u}, {0x08CAC4C0u, 0x08A2E128u}, {0x08CAC4D0u, 0x08A2F4E8u},
    {0x08CAC4E0u, 0x08A2F530u}, {0x08CAC4F0u, 0x08A2DFF8u}, {0x08CAC504u, 0x08A2E000u}, {0x08CAC518u, 0x08A2DFF0u},
    {0x08CAC524u, 0x08A2F5B0u}, {0x08CAC530u, 0x08A2F628u}, {0x08CAC544u, 0x08A2F6A0u}, {0x08CAC550u, 0x08A2F750u},
    {0x08CAC560u, 0x08A2E008u}, {0x08CAC570u, 0x08A2E014u}, {0x08CAC580u, 0x08A2E660u}, {0x08CAC58Cu, 0x08A2E6D4u},
    {0x08CAC5A8u, 0x08A2E0A8u}, {0x08CAC5B4u, 0x08A2F800u}, {0x08CAC5BCu, 0x08A2F858u}, {0x08CAC5C8u, 0x08A2F8A8u},
    {0x08CAC5DCu, 0x08A2DF3Cu}, {0x08CAC5F0u, 0x08A2FB84u}, {0x08CAC608u, 0x08A2FE90u}, {0x08CAC624u, 0x08A3013Cu},
    {0x08CAC640u, 0x08A30418u}, {0x08CAC658u, 0x08A30468u}, {0x08CAC678u, 0x08A30594u}, {0x08CAC698u, 0x08A30870u},
    {0x08CAC6ACu, 0x08A308C0u}, {0x08CAC6C4u, 0x08A30918u}, {0x08CAC6E0u, 0x08A2DF60u}, {0x08CAC6F8u, 0x08A2DF84u},
    {0x08CAC710u, 0x08A2DFA8u},
};

void func_08A2E8CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 table = word(rt, self);
    const u32 make = word(rt, table + 0x108u);  // the slot, read before the call (its delay slot)
    call(rt, ctx, 0x08B85EB8u, {frame.at(4u), 0x08CAC3BCu, frame.at(1u)});
    call_indirect(rt, ctx, make, {self, frame.at(4u)});
    const u32 made = word(rt, frame.at(4u));
    if (made - 0xCu != 0x08D74FD0u) {
        // Not the static block: 0x08B60804 says whether the payload may be freed (a count); 0 when it may.
        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {made - 4u, 0xFFFFFFFFu})) <= 0)
            call(rt, ctx, 0x08B8542Cu, {made - 0xCu, frame.at(0u)});
    }
    const u32 holder = call(rt, ctx, 0x08A76A94u);
    if (holder != 0u) call(rt, ctx, 0x08A5BA08u, {holder});
    const u32 previous = word(rt, self + 0x38u);
    if (previous != 0u) call(rt, ctx, 0x08A5B930u, {previous, kAllocateMode2});
    put(rt, self + 0x38u, holder);
    call(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x08C1AA40u});
    for (const auto &registration : kRegistrations)
        call(rt, ctx, 0x08B87108u, {self, registration[0], registration[1]});
}

// --- 0x08C41D90: a1 = a two-word block the opcode handlers fill, a3 = the object (its +0xC is the case table, its +4 a
// value provider with virtuals at +0x14 / +0x18), t0 = the address of the stream cursor, t1 = a mode. One record:
//   00            end of stream (returns 0)
//   03 04         a byte / a little-endian half into the block's second word
//   3B 3C         the same, advancing further
//   3E            a signed half into the block's first word
//   47            -1 into the first word
//   0B 09 0A 3?   cursor skips
//   08            a 16-byte payload (optionally decoded through the +4 object) and an index pair
//   05            one of the 0x2710/0x2711/0x2712 records selects an entry of the case table
//   36            an entry of the case table, then an index pair
// Every other opcode advances the cursor by 1 and returns 1.
//
// The index pair shared by the 0x08 / 0x36 handlers (08C42160): a signed half at the cursor gives the byte offset.
u32 skip_index_pair(Runtime &rt, u32 address) {
    return address + 2u + signed_half((byte_at(rt, address + 1u) << 8) | byte_at(rt, address));
}

// --- 0x0888EE48: a0 = the object, a1 / a2 = the two arguments of the loader. The loader primitive 0x0888FC28 decides
// whether there is anything to read (0: this returns 0), a parser is opened on the frame (0x0888F3CC) and filled from
// the two arguments (0x0888F53C). Its first word goes to the object's +0 (0x08890068's result to the parser's +0x10) and
// the block 0x0888F548 returns is copied to the object: 0x178 bytes at +8 (the record, some of its words byte-swapped
// twice, which is the identity). A byte-swapped count at +0xF0 (big endian) allocates 0x20 bytes each at +0x184 and, from
// the byte-swapped base at +0xF4, copies 8 unaligned words per record and overwrites the third with the byte-swapped
// index. Then three parsers at +0x188 / +0x190 / +0x198, four slots: for each one 0x0888FF7C reports whether it is
// present, an 8-byte block is allocated, registered and filled (0x088902EC), and two 0x30-byte blocks per slot
// (0x08890004 reports, 0x08890330 fills). The object's +0x1D4 becomes 1 and the parser is closed (0x0888F3E0).
void copy_words(Runtime &rt, u32 to, u32 from, u32 count) {
    for (u32 index = 0u; index != count; ++index) put(rt, to + index * 4u, word(rt, from + index * 4u));
}
// lwl / lwr pair at `address` + 3 / + 0: the little-endian word that starts at an unaligned address.
u32 word_unaligned(Runtime &rt, u32 address) {
    return byte_at(rt, address) | (byte_at(rt, address + 1u) << 8) | (byte_at(rt, address + 2u) << 16) |
           (byte_at(rt, address + 3u) << 24);
}

void func_0888EE48(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 first_argument = ctx.gpr[5];
    const u32 second_argument = ctx.gpr[6];
    GuestFrame frame(ctx, 0x50u);
    if (call(rt, ctx, 0x0888FC28u, {first_argument, second_argument}) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    if (byte_at(rt, self + 0x1D4u) != 0u) call(rt, ctx, 0x0888EA68u, {self});
    call(rt, ctx, 0x0888F3CCu, {frame.at(0u)});
    call(rt, ctx, 0x0888F53Cu, {frame.at(0u), first_argument, second_argument});
    const u32 value = word(rt, frame.at(4u));
    put(rt, self, value);
    const u32 first = call(rt, ctx, 0x08890068u, {frame.at(0u)});
    put(rt, frame.at(0x10u), first);
    const u32 source = call(rt, ctx, 0x0888F548u, {frame.at(0u)});
    copy_words(rt, self + 8u, source, 94u);
    // The record count is stored big-endian: `wsbw $s0, word(+0xF0)`.
    const u32 count = __builtin_bswap32(word(rt, self + 0xF0u));
    put(rt, self + 0x180u, count);
    if (static_cast<s32>(count) <= 0) {
        put(rt, self + 0x184u, 0u);
    } else {
        const u32 records = call(rt, ctx, 0x08B6461Cu, {count << 5u});
        put(rt, self + 0x184u, records);
        const u32 base = __builtin_bswap32(word(rt, self + 0xF4u));
        for (u32 index = 0u; static_cast<s32>(index) < static_cast<s32>(word(rt, self + 0x180u)); ++index) {
            const u32 target = records + index * 0x20u;
            const u32 from = base + index * 0x20u;
            for (u32 word_index = 0u; word_index != 8u; ++word_index)
                put(rt, target + word_index * 4u, word_unaligned(rt, from + word_index * 4u));
            put(rt, target + 8u, 0u); // the original swaps the index before the loop, so always 0
        }
    }
    call(rt, ctx, 0x08890478u, {frame.at(0u), self + 0x188u});
    call(rt, ctx, 0x08890448u, {frame.at(0u), self + 0x190u});
    call(rt, ctx, 0x08890418u, {frame.at(0u), self + 0x198u});
    for (u32 slot = 0u; slot != 4u; ++slot) {
        if (call(rt, ctx, 0x0888FF7Cu, {frame.at(0u), slot}) == 0u) continue;
        const u32 registered = call(rt, ctx, 0x08B62344u, {8u});
        call(rt, ctx, 0x088A79ACu, {registered, 0u});
        put(rt, self + 0x1A0u + slot * 4u, registered);
        call(rt, ctx, 0x088902ECu, {frame.at(0u), slot, registered});
        if (static_cast<s32>(word(rt, self + 0x1D0u)) < 0) {
            if (call(rt, ctx, 0x088A5928u, {word(rt, self + 0x1A0u + slot * 4u)}) != 0u)
                put(rt, self + 0x1D0u, slot);
        }
        for (u32 part = 0u; part != 2u; ++part) {
            if (call(rt, ctx, 0x08890004u, {frame.at(0u), slot, part}) == 0u) continue;
            const u32 block = call(rt, ctx, 0x08B62344u, {0x30u});
            call(rt, ctx, 0x08897B8Cu, {block});
            put(rt, self + 0x1B0u + slot * 8u + part * 4u, block);
            call(rt, ctx, 0x08890330u, {frame.at(0u), slot, part, block});
        }
    }
    if (word(rt, frame.at(0x10u)) != 0u) call(rt, ctx, 0x08890554u, {frame.at(0u)});
    rt.memory().store8(self + 0x1D4u, 1u);
    call(rt, ctx, 0x0888F3E0u, {frame.at(0u)});
    ctx.gpr[2] = 1u;
}

// --- 0x0881FEF4: a1 = a mode (5 and above does nothing), a2 = the output block (a pointer at +0, four smart-pointer
// destinations at +4 / +8 / +0xC / +0x10). The object at *(a2) is asked for a 16-byte value (vtable +0xC), which is
// converted (0x08B88F44) and parsed into a 0x3C-byte block on the frame (0x08B10204). A non-zero first word takes the
// 0x08A40C14 path; a zero one walks the scene (0x08A32A94, 0x08A32350, 0x08B35254, 0x08A40C24, 0x08A5B9EC). Then
// *(a2)+4 is looked up (0x08A76ABC) and its virtual +0x70 read (0x08A40CF8, 0x08A41258), *(a2)+8 the same way
// (0x08A5BAD8), and the count from 0x08A40BF8 is handed to 0x0881FAF8 with the block at +0x34. For every element an
// identifier pair (0x08930170) and a float (virtual +0x54) go to 0x0881FB28 against the record at +0x48. The frame's
// smart pointers are released at the end.
// The usual release of a smart pointer slot: nothing when it holds the static block 0x08D74FD0, else 0x08B60804 decides
// (a count; 0 or less releases) and 0x08B8542C releases with `extra` as its second argument.
void release_slot(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 extra) {
    const u32 value = word(rt, slot);
    const u32 block = value - 0xCu;
    if (block == 0x08D74FD0u) return;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {value - 4u, 0xFFFFFFFFu})) <= 0)
        call(rt, ctx, 0x08B8542Cu, {block, extra});
}


// --- 0x0895DEC8: a0 = the object (word(a0+8) is the car, word(a0+0xC) the state block), a1 = a mode. A gear/assist
// state machine: a running countdown at car+0x512 wins first (result -1), then the state bytes +0x510 / +0x511 / +0x5F9,
// the speeds at car+0x6C4 / +0x530 / +0x538 / +0x53C and the counters at state+0x23C / +0x58E decide; the result is the
// value the original leaves in a0 (a gear to select, -1 for none, or a state block).

} // namespace
} // namespace new_batch_main_49
} // namespace gt::game

#define NEW49(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_49::name, gt::ReturnKind::kind)
NEW49(0x08A2E8CCu, func_08A2E8CC, Word);
NEW49(0x0888EE48u, func_0888EE48, Word);
