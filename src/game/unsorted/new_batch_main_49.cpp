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
u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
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

// --- 0x08C41D90: a1 = a two-word block the opcode handlers fill, a3 = the object (its +0xC is the case table, its +4 a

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

// --- 0x0881FEF4: a1 = a mode (5 and above does nothing), a2 = the output block (a pointer at +0, four smart-pointer


// --- 0x0895DEC8: a0 = the object (word(a0+8) is the car, word(a0+0xC) the state block), a1 = a mode. A gear/assist
// state machine: a running countdown at car+0x512 wins first (result -1), then the state bytes +0x510 / +0x511 / +0x5F9,
// the speeds at car+0x6C4 / +0x530 / +0x538 / +0x53C and the counters at state+0x23C / +0x58E decide; the result is the
// value the original leaves in a0 (a gear to select, -1 for none, or a state block).

} // namespace
} // namespace new_batch_main_49
} // namespace gt::game

#define NEW49(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_49::name, gt::ReturnKind::kind)
