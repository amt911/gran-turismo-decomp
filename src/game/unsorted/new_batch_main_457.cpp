// New batch, main session 457: four functions whose earlier drafts mismatched the gate (or that were written but never
// verified). Rewritten by hand as structured C from `tools.disasm`; 0x08A3013C (MPDINetwork::getAdHocMatchingMemberList,
// a 0xA00-byte frame with a dynamic alloca and a dozen std::string temporaries) is left out on purpose: its call graph
// was misdirected once already (the decompiled run reached an sceNetAdhocMatching import the original did not), and a
// wrong call order there is not worth a gate cycle. No names: none has evidence.
//
// 0x088CD2FC starts from commit 669432b (new_batch_main_25) and fixes the three element floats it read at +0x14/+0x18:
// the original's `lwc1 f6, 4(v1); lwc1 f5, 8(v1)` with `v1 = element + 8` are element + 0xC and element + 0x10 (the
// +0x14/+0x18 pair belongs to the *next* element, which is what the mismatch at the frame stores 0x48..0x50 showed).
// 0x08B38E74 and 0x08B5C4B0 start from commit c228d1b (new_batch_main_223):
//  - 0x08B38E74 wrote only the first word of the (previous, previous) pair into the frame at sp + 0; the `sw $s1, 4($sp)`
//    at 0x08B39034 is the pair's second word, so every pair the vector insert copied from sp + 0 had a zero second word.
//  - 0x08B5C4B0 appended `*(0x08C95ED8)` instead of `*(*(0x08C95ED8))` (the global holds the string pointer), and its loop
//    left out the `=` and the name array's own element (`0x08C75AF8(names + offset)`) of every iteration.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_457 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call as the compiler issues it: v0 / v1 / f0 keep the callee's values.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_keep(rt, ctx, target, arguments).v0;
}
// A call with the argument registers written the way the original writes them (a0-a3, t0-t3 in order).
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, target, arguments).v0;
}
// A call whose only arguments are three addresses in a0-a2.
u32 call3(Runtime &rt, AllegrexContext &ctx, u32 target, u32 a0, u32 a1, u32 a2) {
    return call_set(rt, ctx, target, {a0, a1, a2});
}
// `a0` = the vector, `f12` = the factor (0x08B4A5E8 scales a guest vector in place); the result is f0.
void call_scale(Runtime &rt, AllegrexContext &ctx, u32 target, u32 address, float factor) {
    ctx.gpr[4] = address;
    ctx.fpr[12] = factor;
    (void)call_keep(rt, ctx, target, {address}, {factor});
}
float call_vector_length(Runtime &rt, AllegrexContext &ctx, u32 target, u32 address) {
    ctx.gpr[4] = address;
    return call_keep(rt, ctx, target, {address}, {}).f0;
}

u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 half_u(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
s32 sext16(u32 value) { return static_cast<s32>(static_cast<std::int16_t>(value)); }
s32 signed_of(u32 value) { return static_cast<s32>(value); }

// s0-s7 and fp are callee-saved: the body sets them like the original where a callee may look at them, and the caller's
// values come back on the way out.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        saved_[8] = ctx.gpr[30];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = saved_[8];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[9];
};

// A virtual call as the original issues it: `lw v1, 0(a0); lw v0, slot(v1); jalr v0` — v1 holds the vtable and v0 the
// target while the callee runs.
void call_virtual_slot(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    (void)call_keep(rt, ctx, ctx.gpr[2], {object});
}

// 0x088CD2FC (object = a0, index = a1): builds the normal / binormal frame of element `index` from the element's own
// vector (at +0x30 + index * 40, floats +8, +0xC, +0x10) and the next element's (index + 1, or index - 0x23 when that
// reaches 0x24: its +8..+0x1C): 0x08B4AA68 crosses the two triples, each triple is normalised by 1/sqrt(0x08B4A720),
// 0x08B4A9D0 crosses the normalised next triple with the normal, and the results go to +0x640 (normal), +0x64C
// (binormal) and +0x658 (the element's +0x58 scaled by the frame's +0x604) of the 36-byte slot. Index 0x46 crosses the
// triples the other way round. v0 = the element's address.

// 0x08B38E74 (context = a0): the parser behind the bracket syntax. 0x08B38938(context) reads one character (-1 at the
// end; tokens above 0xFF are code points, escapes map to 0..0xD): a leading '^' (0x5E) clears the flag stored at the new
// object's +0x14, a ']' (0x5D) as the first token reports 0x08CB55CC, and -1 reports 0x08CB55B0. Otherwise a 0x18-byte
// object is allocated (0x08B62344(0x18)): vtable 0x08CD93D8, +4 count 0, the 12-byte vector at +8 empty, +0x14 the flag.
// Each pass reads a token: '-' reads a second one ('[' (0x5D) pushes (previous, previous) and ('-', '-'), then finishes;
// -1 is an error; anything else pushes (previous, second) and continues), 0x5D finishes, -1 is an error and anything else
// pushes (previous, previous). A pair goes through 0x08C4F48C (insert at the vector's end) when the vector is full,
// otherwise in place at its +4 end pointer (a zero pointer becomes 8 without a store). The object replaces the one at
// context + 0x10 through its count (releasing the old one through virtual slot 4), its own count is raised and the
// function answers 0 (the epilogue returns v1). Both errors destroy the new object through slot 4 and answer
// 0x08B388D4's result (0xE).

// 0x08B5C4B0 (destination = a0, source = a1): fills the std::string at `destination` (word +0 = the empty rep's data at
// 0x08D774A4) from the names of `source`'s word(+0) object's +0x10 array. A null first name runs
// 0x08C74FAC(destination, 0, *(0x08D77498), 1, 0x2A) (one '*') instead. Otherwise, when the word at +4 exists, the five
// consecutive pairs of the array are compared with 0x08B35FD8(word i, word i+4) and, when none differs, the first name
// alone is assigned with 0x08C74DD8(destination, name, 0x08B35F60(name)). One difference reserves 0x80 bytes
// (0x08C75840), assigns the string *(*(0x08C95ED8)), appends '=' and the first name, then for i = 4, 8, 0xC, 0x10, 0x14
// appends ';', *(*(0x08C95ED8) + i), '=' and the array's i-th name (0x08C75AF8 with 0x08B35F60's length). A character is
// appended in place: the data's header holds the length at -0xC, the capacity at -8 and a flag at -4; 0x08C75840 grows
// it when the new length does not fit or the flag is positive, then the character goes at data + length, the length is
// raised, the flag cleared and the fill byte of 0x08CDBE28 written after it. v0 = destination.

// 0x08B26EB8 (nodes = a0, count = a1, limit = a2): builds the 16-byte nodes' link structure, merges the two smallest
// weights into a new node until only the last one is left (when the tree is deeper than `limit`, the sums are halved and
// the list rebuilt first), then stamps a code at +0xC of every node of the count-ordered list and answers the largest
// value on it (-1 when there is none). A node: +0 u32 key (a weight sum), +4 s16 value, +6 s16 link / left child,
// +8 s16, +0xA s16, +0xC u16 code, +0xE u16 count. 0x08B26D94(nodes, count) links the first `count` nonzero-key nodes
// and answers the one 0x08B26D0C inserted last; 0x08B26C84(node, value) initialises a node; 0x08B26E14(nodes, index,
// depth) answers the deepest depth below `index`.

} // namespace
} // namespace new_batch_main_457
} // namespace gt::game

#define MAIN457(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_457::name, gt::ReturnKind::kind)
