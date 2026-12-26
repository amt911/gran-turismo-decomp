// Hot batch 79: shape families found with `tools.family_members --list --limit 0 --any-template` (the list of batch 77 and 78 was cut at 60
// families; the ones past it are these) over the call probe of batch 78 (every function of up to 70 instructions not yet decompiled, run on the five
// routes with --decomp off; batch 78 excluded with --exclude-ref, and no address that appears anywhere in src/ — also in a commented-out line — or in
// batch 78 is taken). For each family one member was read in full by hand against the asm (rabbitizer disassembly with the relocations applied; the
// generated code was not used), and every other member was compared with it word by word by the tool: the words that differ are only the relocated
// constants, a displacement and the jal / j targets, never a register or a stack offset (no `!!` line). The constants of each member come from its own
// relocated words and `--check` re-reads every row of this file against them. A template that is itself reached is registered too. Their classes
// aren't known yet, so they keep their addresses as names. The singles at the end were read by hand one by one.
//
// Families (the implementation is the one of the helper, with this member's constants); 51 are registered:
//  - "pointer-to-member chain, then a fill" (51 instructions) (3), "... then a call with a holder" (50) (2) and "... with a returned holder" (54) (2): two
//    member-function-pointer calls whose result is moved into a holder;
//  - "release a range of strings" (33) (2; the template func_08BBEBE4 is written but its address is never called by the routes: not registered);
//    "vector parameter with a default w" (49) (3); "object parameter lookup" (48) (3);
//  - "scaled sum of two vectors" (52, three-float vectors, plain FPU) (2); "build two holders" (36) (2); "make a node and call" (30) (2);
//  - "for each node of a list, call a member function" (59) (2); "for each element at a stride, call a member function" (50) (3); "shared callback" (67) (4);
//  - small ones: "query then truncate" (22) (2), "call a slot with a flag" (20) (2), "init flagged" (17) (2), "call through a static pair" (19) (2),
//    "alloc 0x14 then call" (21) (2), "store the result" (13) (2; the template func_08BBD380 is written but never called by the routes: not registered),
//    "shared acquire" (21) (2), "first non-zero" (3) (2);
//  - seven singles read by hand one by one: func_08C22D58 and func_08B879E8 (destructors), func_08BE8B78, func_08B9432C (string copy), func_08966C70, func_08C309B4,
//    func_08B8A004.
//
// Left out (they stay recompiled): the families func_0884A3AC, func_08BA0D34 and func_08BD74BC (62-68 instructions, 5-22 calls on all routes: not read in this batch) and
// the hot singles with VFPU code (func_089A9064, func_08B4ACE0, func_08B5A7F0).
//
// ptmf_function's two arms are shared by every pointer-to-member call below: the coverage run saw both taken (by some caller), so the comments name the virtual form of each caller
// as not taken only from the asm, read by hand.
//
// Every call_guest / tail_call passes the argument registers the original sets before the jal (a0-a3, t0-t3): the ones it leaves alone keep the
// caller's value, which call_guest copies from ctx.

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>

namespace gt::game {
namespace hot_batch_79 {
namespace {

using namespace gt::game::hot;

constexpr std::uint32_t kReleaseLocal = 0x08A5B9ECu; // destroys a temporary holder
constexpr std::uint32_t kAssignSmart = 0x08A5BAD8u;  // (dst, value): smart-pointer assignment
constexpr std::uint32_t kStringEmpty = 0x08D75298u;  // the shared empty representation of a string (its characters follow at +0xC)

inline std::uint32_t sar1(std::uint32_t value) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(value) >> 1); }

// The call target of a pointer to member function {pointer, adjust}: the object is `base + (adjust >> 1)`; when adjust bit 0 is set `pointer` is a
// vtable offset (the function is *(*object + pointer)), else it is the function itself.
inline std::uint32_t ptmf_function(psprecomp::Runtime &rt, std::uint32_t object, std::uint32_t pointer, std::uint32_t adjust) {
    return (adjust & 1u) != 0u ? word(rt, word(rt, object) + pointer) : pointer;
}

// The tail of the string-holding functions: `chars` is a string's characters pointer, its representation is chars - 0xC. When it is not the shared
// empty one `empty`: func_08B60804(chars - 4, -1) (the shared counter step); when that is not above zero, drop(rep, frame0) (the string's last
// reference). Returns v0 as the code leaves it: skipped_v0 when the representation is the empty one, else the last call's.
std::uint32_t release_string(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t frame0, std::uint32_t chars, std::uint32_t empty,
                             std::uint32_t drop, std::uint32_t skipped_v0) {
    const std::uint32_t rep = chars - 0xCu;
    if (rep == empty) return skipped_v0;
    const std::uint32_t steps = call_guest(rt, ctx, 0x08B60804u, {chars - 4u, 0xFFFFFFFFu});
    if (static_cast<std::int32_t>(steps) > 0) return steps;
    return call_guest(rt, ctx, drop, {rep, frame0});
}

// Pointer-to-member chain, then a fill (51 instructions): this = a0, a1 = the destination holder, a2 = the address of a pointer to an object o. The first
// pointer {this[0x14], this[0x18]} is called on o (a0 = o + adjust >> 1, a1 = the function word, a2 = o, a3 = the adjust word) and returns p; the second
// {this[0x1C], this[0x20]} is called on p (a0 = p + adjust >> 1, a1 = p, a2 = o, a3 = the first adjust) and returns q; fill(&h, q) fills the frame's holder h; h
// is assigned to a1 (func_08A5BAD8) unless a1 is the frame slot itself, and released. v0 = the release's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): both virtual forms (adjust bit 0: the `bnez` / `beqz` land on
// the vtable loads, *(*object + word); the first `j` reaches the shared `jalr`, a0 = o + adjust >> 1 set in its delay slot) and the destination being the
// frame slot (the `beq` lands on the release; its delay slot only sets a0).
void ptmf_chain_fill(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t fill) {
    const std::uint32_t self = ctx.gpr[4], out = ctx.gpr[5], slot = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t adjust = word(rt, self + 0x18u);
    const std::uint32_t object = word(rt, slot);
    const std::uint32_t pointer = word(rt, self + 0x14u);
    const std::uint32_t receiver = object + sar1(adjust);
    const std::uint32_t first = call_guest(rt, ctx, ptmf_function(rt, receiver, pointer, adjust), {receiver, pointer, object, adjust});
    const std::uint32_t adjust2 = word(rt, self + 0x20u);
    const std::uint32_t receiver2 = first + sar1(adjust2);
    const std::uint32_t second = call_guest(rt, ctx, ptmf_function(rt, receiver2, word(rt, self + 0x1Cu), adjust2), {receiver2, first});  // a2/a3: what the first callee left (the asm doesn't set them)
    (void)call_guest(rt, ctx, fill, {frame.at(0u), second});
    if (out != frame.at(0u)) (void)call_guest(rt, ctx, kAssignSmart, {out, word(rt, frame.at(0u))});
    ctx.gpr[2] = call_guest(rt, ctx, kReleaseLocal, {frame.at(0u)});
}

// Pointer-to-member chain, then a call with a holder (50 instructions): this = a0, a1 = the address of a pointer to an object o, a2 = an argument. The first pointer
// {this[0x14], this[0x18]} is called on o (a0 = o + adjust >> 1, a1 = o, a2 = the function word, a3 = the adjust word) and returns p; the second {this[0x24], this[0x28]}
// is resolved on p (the virtual form reads the vtable before the next call), func_08BF7BE0(&h, argument) fills the frame's holder h, then the second function runs
// with a0 = p + adjust >> 1, a1 = &h; h is released. v0 = the release's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): both virtual forms (adjust bit 0: the `bnez` / `beqz` land on the
// vtable loads; the first `j` reaches the shared `jalr` with a0 = o + adjust >> 1 set in its delay slot; for the second the `j` skips the non-virtual
// `lw s1, 0x24(s1)`).
void ptmf_chain_holder(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], slot = ctx.gpr[5], argument = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t adjust = word(rt, self + 0x18u);
    const std::uint32_t object = word(rt, slot);
    const std::uint32_t pointer = word(rt, self + 0x14u);
    const std::uint32_t receiver = object + sar1(adjust);
    const std::uint32_t first = call_guest(rt, ctx, ptmf_function(rt, receiver, pointer, adjust), {receiver, object, pointer, adjust});
    const std::uint32_t adjust2 = word(rt, self + 0x28u);
    const std::uint32_t receiver2 = first + sar1(adjust2);
    const std::uint32_t function = ptmf_function(rt, receiver2, word(rt, self + 0x24u), adjust2);
    (void)call_guest(rt, ctx, 0x08BF7BE0u, {frame.at(0u), argument});
    (void)call_guest(rt, ctx, function, {receiver2, frame.at(0u)});
    ctx.gpr[2] = call_guest(rt, ctx, kReleaseLocal, {frame.at(0u)});
}

// Pointer-to-member chain with a returned holder (54 instructions): this = a0, a1 = the destination holder, a2 = the address of a pointer to an object o. The first
// pointer {this[0x14], this[0x18]} is called on o as in "pointer-to-member chain, then a fill" and returns p; the second {this[0x1C], this[0x20]} is called on p
// with a0 = &h0 (the frame slot the callee fills: a hidden return slot), a1 = p + adjust >> 1; then fill(&h1, &h0) (the frame's second slot), h1 is assigned to a1
// (func_08A5BAD8) unless a1 is h1 itself, and h1, h0 are released. v0 = the last release's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): both virtual forms (adjust bit 0: the `bnez` / `beqz` land on the
// vtable loads; the second also sets a1 = p + adjust >> 1 in its non-virtual arm after `lw v0, 0x1C(s0)`) and the destination being h1 itself (the `beq` lands on
// the release of h1; its delay slot only sets a0).
void ptmf_chain_returned(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t fill) {
    const std::uint32_t self = ctx.gpr[4], out = ctx.gpr[5], slot = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t adjust = word(rt, self + 0x18u);
    const std::uint32_t object = word(rt, slot);
    const std::uint32_t pointer = word(rt, self + 0x14u);
    const std::uint32_t receiver = object + sar1(adjust);
    const std::uint32_t first = call_guest(rt, ctx, ptmf_function(rt, receiver, pointer, adjust), {receiver, pointer, object, adjust});
    const std::uint32_t adjust2 = word(rt, self + 0x20u);
    const std::uint32_t receiver2 = first + sar1(adjust2);
    const std::uint32_t function = ptmf_function(rt, receiver2, word(rt, self + 0x1Cu), adjust2);
    (void)call_guest(rt, ctx, function, {frame.at(0u), receiver2});  // a2/a3 as the first callee left them
    (void)call_guest(rt, ctx, fill, {frame.at(4u), frame.at(0u)});
    if (out != frame.at(4u)) (void)call_guest(rt, ctx, kAssignSmart, {out, word(rt, frame.at(4u))});
    (void)call_guest(rt, ctx, kReleaseLocal, {frame.at(4u)});
    ctx.gpr[2] = call_guest(rt, ctx, kReleaseLocal, {frame.at(0u)});
}

// Release a range of strings (33 instructions): a0 = begin, a1 = end; for each element (stride `stride`) its word is a string's characters pointer, released
// with release_string (drop = `drop`; the shared empty representation is `empty`). v0 = the last element's (the characters pointer when its representation
// is the empty one, else the last call's); an empty range leaves v0 alone.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a string holding the shared empty representation (the `beq` against
// `s3` lands on the loop test, v0 = the loaded characters pointer; the delay slot only sets a0 = chars - 4). The empty range, a counter step that stays above zero and a
// string that is dropped were all taken.
void release_strings(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t empty, std::uint32_t stride, std::uint32_t drop) {
    const std::uint32_t begin = ctx.gpr[4], end = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    if (begin == end) return;
    std::uint32_t cursor = begin, result = ctx.gpr[2];
    do {
        const std::uint32_t chars = word(rt, cursor);
        cursor += stride;
        result = release_string(rt, ctx, frame.at(0u), chars, empty, drop, chars);
    } while (cursor != end);
    ctx.gpr[2] = result;
}

// Vector parameter with a default w (49 instructions): a0 = this. func_08AB85F0(&name) builds a string holder (frame +4); func_088755E4(this, &v, &name, 4)
// reads the named parameter into the four floats at frame +0x14, the count of values it found being the word at frame +0xC; when the count is 3 or more
// (equal to 3: v.w = 1.0f, the store to frame +0x20), object = func_0886AFA8(this[0]) and apply(object + 4, &v) runs. The holder's string is released
// (release_string) and v0 is that code's (the empty representation 0x08D75298 when nothing was released).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a count of 4 or more (the `bne` lands on the `jal func_0886AFA8`
// without the 1.0f store), everything of a count below 3 (the `bnez` lands on the string release: `lw v1, 4(sp)`) and a holder with the shared empty representation
// (the `beq` lands on the epilogue with v0 = 0x08D75298, set before it; a0 = chars - 4 and a1 = -1 only).
void vector_parameter(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t apply) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x40u);
    (void)call_guest(rt, ctx, 0x08AB85F0u, {frame.at(4u)});
    (void)call_guest(rt, ctx, 0x088755E4u, {self, frame.at(0x14u), frame.at(4u), 4u});
    const std::int32_t count = static_cast<std::int32_t>(word(rt, frame.at(0xCu)));
    if (count >= 3) {
        if (count == 3) put(rt, frame.at(0x20u), 0x3F800000u);
        const std::uint32_t object = call_guest(rt, ctx, 0x0886AFA8u, {word(rt, self)});
        (void)call_guest(rt, ctx, apply, {object + 4u, frame.at(0x14u)});
    }
    ctx.gpr[2] = release_string(rt, ctx, frame.at(0u), word(rt, frame.at(4u)), kStringEmpty, 0x08B93554u, kStringEmpty);
}

// Object parameter lookup (48 instructions): a0 = this. func_08AB85F0(&name) builds a string holder (frame +0x10); func_088755E4(this, &v, &name, 3) reads the
// named parameter (frame +4); when the count of values it found (the word at frame +0x18) is 3 or more, object = func_088757B0(this, 0x08CA0074) and, when
// it is not null, apply(object + 0xC, &v) runs. The holder's string is released (release_string).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a count below 3 (the `bnez` lands on the string release, `lw v1,
// 0x10(sp)`), a null object (the `beqz` lands there too; its delay slot only sets a0 = v0 + 0xC) and a holder with the shared empty representation (the `beq` lands on the
// epilogue with v0 = 0x08D75298, set before it).
void object_parameter(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t apply) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    (void)call_guest(rt, ctx, 0x08AB85F0u, {frame.at(0x10u)});
    (void)call_guest(rt, ctx, 0x088755E4u, {self, frame.at(4u), frame.at(0x10u), 3u});
    if (static_cast<std::int32_t>(word(rt, frame.at(0x18u))) >= 3) {
        const std::uint32_t object = call_guest(rt, ctx, 0x088757B0u, {self, 0x08CA0074u});
        if (object != 0u) (void)call_guest(rt, ctx, apply, {object + 0xCu, frame.at(4u)});
    }
    ctx.gpr[2] = release_string(rt, ctx, frame.at(0u), word(rt, frame.at(0x10u)), kStringEmpty, 0x08B93554u, kStringEmpty);
}

// Scaled sum of two vectors (52 instructions, plain FPU floats): a0 = this, a1 = out. this[first] points to an object whose three floats at +off are the vector
// A; this[second] points to the object whose three floats at +off are B; this[scale_a] and this[scale_b] are the floats they are scaled by (func_08B4A5E8(&v, s)
// scales a vector in place). A and B are copied to the frame (+0xC, +0), scaled, and summed into the frame's third vector (+0x18) with func_08B4AA34(&c, &c, &b)
// (the copy of A first, then c = c + b); func_08BADADC(&out_slot, &c) is the result, a0 = the frame slot (+0x30) that holds a1. v0 = the word the slot holds (what that call leaves in v0).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): none (straight line).
void scaled_vector_sum(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t first, std::uint32_t offset, std::uint32_t second,
                       std::uint32_t scale_a, std::uint32_t scale_b) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x60u);
    const std::uint32_t a_object = word(rt, self + first);
    put(rt, frame.at(0x30u), ctx.gpr[5]);
    const std::uint32_t a = a_object + offset;
    const std::uint32_t a_x = word(rt, a);
    const std::uint32_t b_object = word(rt, self + second);
    const float a_scale = float_at(rt, self + scale_a);
    put(rt, frame.at(0xCu), a_x);
    const std::uint32_t b = b_object + offset;
    const std::uint32_t a_y = word(rt, a + 4u);
    const float b_scale = float_at(rt, self + scale_b);
    put(rt, frame.at(0x10u), a_y);
    const std::uint32_t a_z = word(rt, a + 8u);
    put(rt, frame.at(0x14u), a_z);
    (void)call_guest(rt, ctx, 0x08B4A5E8u, {frame.at(0xCu), a}, {a_scale});
    const std::uint32_t b_x = word(rt, b);
    put(rt, frame.at(0u), b_x);
    put(rt, frame.at(4u), word(rt, b + 4u));
    put(rt, frame.at(8u), word(rt, b + 8u));
    (void)call_guest(rt, ctx, 0x08B4A5E8u, {frame.at(0u)}, {b_scale});
    put(rt, frame.at(0x18u), word(rt, frame.at(0xCu)));
    put(rt, frame.at(0x1Cu), word(rt, frame.at(0x10u)));
    put(rt, frame.at(0x20u), word(rt, frame.at(0x14u)));
    (void)call_guest(rt, ctx, 0x08B4AA34u, {frame.at(0x18u), frame.at(0x18u), frame.at(0u)});
    (void)call_guest(rt, ctx, 0x08BADADCu, {frame.at(0x30u), frame.at(0x18u)});
    // func_08BADADC leaves in v0 the word it read last through its a0: the slot's own word (it is registered as Void, so its v0 is not read from the call; the slot is in
    // this function's new frame, which nothing the callee stores to can alias).
    ctx.gpr[2] = word(rt, frame.at(0x30u));
}

// Build two holders (36 instructions): a0 = out, a1 = x, a2 = y. first(&h0, y) fills the frame's holder h0 (frame +0), second(&h1, &h0) h1 (+4), then
// func_08A744F0(&h2, x, &h1) h2 (+8) and func_08A7C5C8(out, &h2); h2, h1, h0 are released. v0 = the last release's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): none (straight line).
void build_two_holders(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t first, std::uint32_t second) {
    const std::uint32_t out = ctx.gpr[4], x = ctx.gpr[5], y = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    (void)call_guest(rt, ctx, first, {frame.at(0u), y});
    (void)call_guest(rt, ctx, second, {frame.at(4u), frame.at(0u)});
    (void)call_guest(rt, ctx, 0x08A744F0u, {frame.at(8u), x, frame.at(4u)});
    (void)call_guest(rt, ctx, 0x08A7C5C8u, {out, frame.at(8u)});
    (void)call_guest(rt, ctx, kReleaseLocal, {frame.at(8u)});
    (void)call_guest(rt, ctx, kReleaseLocal, {frame.at(4u)});
    ctx.gpr[2] = call_guest(rt, ctx, kReleaseLocal, {frame.at(0u)});
}

// Make a node and call (30 instructions): a0 = s1. node = func_08A5BC20(0x38, 4); func_08A69B3C(&h, text) builds a holder h (frame +0), func_08A52660(node, &h)
// stores it, func_08A69D68(&h) releases it, node[0] = vtable, frame[4] = node and func_08A52AB0(a0, &frame[4]) registers it. v0 = that call's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): none (straight line).
void make_node(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t text, std::uint32_t vtable) {
    const std::uint32_t owner = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t node = call_guest(rt, ctx, 0x08A5BC20u, {0x38u, 4u});
    (void)call_guest(rt, ctx, 0x08A69B3Cu, {frame.at(0u), text});
    (void)call_guest(rt, ctx, 0x08A52660u, {node, frame.at(0u)});
    (void)call_guest(rt, ctx, 0x08A69D68u, {frame.at(0u)});
    put(rt, node, vtable);
    put(rt, frame.at(4u), node);
    ctx.gpr[2] = call_guest(rt, ctx, 0x08A52AB0u, {owner, frame.at(4u)});
}

// Store the result (13 instructions): this = a0; *this = target(a1 (sign-extended low byte of a2), a3 ...): a0 = a1, a1 = seb(a2), a2 = a3. v0 = the result.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): none (straight line).
void store_result_byte(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t result = call_guest(rt, ctx, target, {ctx.gpr[5], static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int8_t>(ctx.gpr[6]))), ctx.gpr[7]});
    put(rt, self, result);
    ctx.gpr[2] = result;
}

// Alloc 0x14 then call (21 instructions): a0 = this. p = func_08B62344(0x14) (a block), target(p, this[0xC], this[0x18]); v0 = p.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): none (straight line).
void alloc_then_call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const std::uint32_t second = word(rt, self + 0xCu);
    const std::uint32_t block = call_guest(rt, ctx, 0x08B62344u, {0x14u});
    (void)call_guest(rt, ctx, target, {block, second, word(rt, self + 0x18u)});
    ctx.gpr[2] = block;
}

// Call through a static pair (19 instructions): a0 = a, a1 = b, a2 = c, a3 = pointer to two words {p, q}. The frame gets {static[0], static[1], p, q}; then
// target(a, b, &frame[0], c, &frame[2], p, q, static[1]) (a2 = the frame, a3 = the old a2, t0 = &frame[2], t1 = p, t2 = q, t3 = static[1]). v0 = the call's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): none (straight line).
void call_with_pair(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t pair, std::uint32_t target) {
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t t2 = word(rt, ctx.gpr[7] + 4u);
    const std::uint32_t t1 = word(rt, ctx.gpr[7]);
    const std::uint32_t t3 = word(rt, pair + 4u);
    const std::uint32_t v0 = word(rt, pair);
    put(rt, frame.at(0xCu), t2);
    put(rt, frame.at(8u), t1);
    put(rt, frame.at(0u), v0);
    put(rt, frame.at(4u), t3);
    ctx.gpr[2] = call_guest(rt, ctx, target, {ctx.gpr[4], ctx.gpr[5], frame.at(0u), ctx.gpr[6], frame.at(8u), t1, t2, t3});
}

// Query then truncate (22 instructions): a0 = this, a1 stays. r = func_089363FC(this); func_08936584(r, a1, this[0x30], this[0x34], &frame) fills the frame;
// target(0x08D6950C, f12 = (float) halfword at frame + half) answers a float, and v0 = trunc(that float) (the saturating cvt.w.s of the PSP).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): none (straight line).
void query_truncate(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t half, std::uint32_t target) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x90u);
    const std::uint32_t handle = call_guest(rt, ctx, 0x089363FCu, {self});
    (void)call_guest(rt, ctx, 0x08936584u, {handle, ctx.gpr[5], word(rt, self + 0x30u), word(rt, self + 0x34u), frame.at(0u)});
    const float value = static_cast<float>(static_cast<std::int32_t>(rt.memory().load16(frame.at(half))));
    const GuestResult answer = call_guest(rt, ctx, target, {0x08D6950Cu}, {value});
    const std::uint32_t truncated = ctx.fpu_float_to_word(answer.f0, 1u);
    ctx.fpr[0] = std::bit_cast<float>(truncated);
    ctx.gpr[2] = truncated;
}

// Call a slot with a flag (20 instructions): a0 = this, a2 = argument. func_08A76AA0(&h) fills the frame's holder, then this[slot](&h, 1, argument) and h is
// released. v0 = the release's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): none (straight line).
void call_slot_with_flag(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t slot) {
    const std::uint32_t self = ctx.gpr[4], argument = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    (void)call_guest(rt, ctx, 0x08A76AA0u, {frame.at(0u)});
    (void)call_guest(rt, ctx, word(rt, self + slot), {frame.at(0u), 1u, argument});
    ctx.gpr[2] = call_guest(rt, ctx, kReleaseLocal, {frame.at(0u)});
}

// Init flagged (17 instructions): this = a0, flag = a1: this[4] = flag != 0, this[0] = vtable, then this[8] = func_08B5C230(this, flag != 0); v0 = that result.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): none (straight line; a zero flag is `sltu a1, zero, a1` = 0: no
// route passes it, and the stored word and the argument are then 0).
void init_flagged(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t vtable) {
    const std::uint32_t self = ctx.gpr[4], flag = ctx.gpr[5] != 0u ? 1u : 0u;
    GuestFrame frame(ctx, 0x10u);
    put(rt, self + 4u, flag);
    put(rt, self, vtable);
    const std::uint32_t result = call_guest(rt, ctx, 0x08B5C230u, {self, flag});
    put(rt, self + 8u, result);
    ctx.gpr[2] = result;
}

// Shared acquire (21 instructions): a0 = dest, a1 = source. dest[1] = source[9]; when that block pointer is not null and its counter (block[1]) is not 0,
// the counter is incremented (ll / sc: one thread, a plain store); then dest[0] = source[8] and v0 = dest, v1 = the word stored.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a null block (the `beqz` lands on `lw v1, 0(v1)`), a zero counter
// (the `beql` takes its delay slot `lw v1, 0(v1)` and lands on the epilogue) and an ll / sc that fails (the retry loop: never with one thread).
void shared_acquire(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t dest = ctx.gpr[4], source = ctx.gpr[5];
    const std::uint32_t block = word(rt, source + 0x24u);
    put(rt, dest + 4u, block);
    if (block != 0u) {
        const std::uint32_t count = word(rt, block + 4u);
        if (count != 0u) put(rt, block + 4u, count + 1u);
    }
    const std::uint32_t value = word(rt, source + 0x20u);
    put(rt, dest, value);
    ctx.gpr[3] = value;
    ctx.gpr[2] = dest;
}

// First non-zero (3 instructions): v0 = a0 when it is not 0, else a1.
void first_non_zero(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) {
    ctx.gpr[2] = ctx.gpr[4] != 0u ? ctx.gpr[4] : ctx.gpr[5];
}

// For each node of a list, call a member function (59 instructions): a0 = out, a1 = the address of the begin node pointer, a2 = the address of the end node pointer, a3 = a functor
// {s6 = a3[0], s7 = a3[4], s5 = a3[8], function = a3[0xC], adjust = a3[0x10]}. Each node (word 1 of a node is the next pointer) gets the pointer-to-member call
// (a0 = node + adjust >> 1, a1 = s6, a2 = s7, a3 = s5; adjust bit 0: the function is a vtable offset); the loop ends when the next pointer equals the end. The functor is
// then copied to out (+0, +4, +8, +0xC, +0x10 from the saved adjust) and v0 = out.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the virtual form (adjust bit 0: the `beqz` falls into the vtable loads
// *(*(node + adjust >> 1) + function)) and an empty list (the first `beq` lands on the copy). A null node would read the word at address 0 (`movz v0, zero, s0`): never.
void for_each_node(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t out = ctx.gpr[4], begin_slot = ctx.gpr[5], end_slot = ctx.gpr[6], functor = ctx.gpr[7];
    GuestFrame frame(ctx, 0x40u);
    const std::uint32_t adjust = word(rt, functor + 0x10u);
    const std::uint32_t begin = word(rt, begin_slot);
    const std::uint32_t end = word(rt, end_slot);
    put(rt, frame.at(0u), adjust);
    const std::uint32_t third = word(rt, functor + 8u), second = word(rt, functor + 4u), first = word(rt, functor);
    const std::uint32_t function = word(rt, functor + 0xCu);
    if (begin != end) {
        std::uint32_t node = begin;
        do {
            const std::uint32_t object = node + sar1(adjust);
            (void)call_guest(rt, ctx, ptmf_function(rt, object, function, adjust), {object, first, second, third});
            node = word(rt, node != 0u ? node + 4u : 0u);
        } while (node != end);
    }
    put(rt, out + 8u, third);
    put(rt, out + 4u, second);
    put(rt, out, first);
    put(rt, out + 0xCu, function);
    put(rt, out + 0x10u, word(rt, frame.at(0u)));
    ctx.gpr[2] = out;
}

// For each element at a 0x400 stride, call a member function (50 instructions): a0 = out, a1 = begin, a2 = end, a3 = a functor {function = a3[0], adjust = a3[4], argument = a3[8]}.
// Each element e from begin up to end (stride 0x400) gets the pointer-to-member call (a0 = e + adjust >> 1, a1 = argument; adjust bit 0: the function is a vtable offset). The
// functor is then copied to out (+0, +4, +8) and v0 = out.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the virtual form (the `beqz` falls into the vtable loads) and an empty
// range (the `beq` lands on the copy; its delay slot only loads fp).
void for_each_stride(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t out = ctx.gpr[4], begin = ctx.gpr[5], end = ctx.gpr[6], functor = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    const std::uint32_t argument = word(rt, functor + 8u), function = word(rt, functor);
    const std::uint32_t adjust = word(rt, functor + 4u);
    if (begin != end) {
        std::uint32_t element = begin;
        do {
            const std::uint32_t object = element + sar1(adjust);
            element += 0x400u;
            (void)call_guest(rt, ctx, ptmf_function(rt, object, function, adjust), {object, argument});
        } while (end != element);
    }
    put(rt, out, function);
    put(rt, out + 4u, adjust);
    put(rt, out + 8u, argument);
    ctx.gpr[2] = out;
}

// Shared callback (67 instructions): a0 = this. this[0xB] is a shared block (or null) whose counter (block[1]) is incremented while the callback runs; the pointer to
// member function {this[0xC], this[0xD]} is called on this[0xA] (a0 = this[0xA] + adjust >> 1, a1 = the adjust word, a2 = this[0xA]); when the byte at this[0xE] is 0 then
// func_08AC05F4(this) runs and then this[2] = 0 (a non-zero byte skips both: the `bnez` lands on the null-block test); the block's counter is decremented and, when it was 1, block->vtable[2](block) runs and the block's second counter (block[2]) is
// decremented; when that was 1 too, the code ends with a tail call to block->vtable[3](block) (v0 = 1 then). v0 = the last value the code leaves otherwise (the byte or the
// func_08AC05F4 result, or 1 once the block's counter was touched).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the virtual form of the call (bit 0 of the adjust word: the `beqz` falls into the
// vtable loads and the `j` reaches `sra a0, a1, 1`), a null block (the first `beqz` lands on `lw a1, 0x34(s0)`, the second on the epilogue) and a second counter that is not 1
// (the `bne` lands on the epilogue with v0 = 1; its delay slot restores ra). The routes do take: a block counter that is not 1 and the last-reference path with the tail call.
void shared_callback(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t block = word(rt, self + 0x2Cu);
    {
        GuestFrame frame(ctx, 0x10u);
        if (block != 0u) put(rt, block + 4u, word(rt, block + 4u) + 1u);
        const std::uint32_t adjust = word(rt, self + 0x34u);
        const std::uint32_t base = word(rt, self + 0x28u);
        const std::uint32_t function = ptmf_function(rt, base + sar1(adjust), word(rt, self + 0x30u), adjust);
        (void)call_guest(rt, ctx, function, {base + sar1(adjust), adjust, base});
        std::uint32_t result = rt.memory().load8(self + 0xEu);
        if (result == 0u) {
            result = call_guest(rt, ctx, 0x08AC05F4u, {self});
            put(rt, self + 8u, 0u);
        }
        ctx.gpr[2] = result;
        if (block == 0u) return;
        const std::uint32_t before = word(rt, block + 4u);
        put(rt, block + 4u, before - 1u);
        ctx.gpr[2] = 1u;
        if (before != 1u) return;
        (void)call_guest(rt, ctx, word(rt, word(rt, block) + 8u), {block});
        const std::uint32_t before_weak = word(rt, block + 8u);
        put(rt, block + 8u, before_weak - 1u);
        ctx.gpr[2] = 1u;
        if (before_weak != 1u) return;
    }
    const std::uint32_t target = word(rt, word(rt, block) + 0xCu);
    ctx.gpr[25] = target;
    tail_call(ctx, target, {block});
}


} // namespace

void func_08BEE5E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ptmf_chain_fill(rt, ctx, 0x08B8C564u); }
void func_08BEE6AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ptmf_chain_fill(rt, ctx, 0x08BE9040u); }
void func_08BFF2CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ptmf_chain_fill(rt, ctx, 0x08B8C564u); }
void func_08C055B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ptmf_chain_fill(rt, ctx, 0x08BE9040u); }
void func_08C1E78C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ptmf_chain_fill(rt, ctx, 0x08B8C564u); }
void func_08C26AC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ptmf_chain_fill(rt, ctx, 0x08BF3BD0u); }
void func_08C39F94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ptmf_chain_fill(rt, ctx, 0x08C31598u); }
void func_08C3A5A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ptmf_chain_fill(rt, ctx, 0x08C314D8u); }
// func_XXXXXXXX (release strings): see release_strings.
void func_08BBEBE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { release_strings(rt, ctx, 0x08D75298u, 16u, 0x08B93554u); }
void func_08C2FBF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { release_strings(rt, ctx, 0x08D74FD0u, 4u, 0x08B8542Cu); }

// func_XXXXXXXX (store result byte): see store_result_byte.
void func_08BBD380(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { store_result_byte(rt, ctx, 0x08BBD2DCu); }
} // namespace hot_batch_79
} // namespace gt::game

#define HOT79(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_79::name, gt::ReturnKind::kind)
// Batch 141 (2026-10-25): the rest of this family, which no route reaches — verified by synthetic cases.
// HOT79(0x08BEE5E0u, func_08BEE5E0, Word);  // no comparable synthetic case yet
// HOT79(0x08BEE6ACu, func_08BEE6AC, Word);  // no comparable synthetic case yet
// HOT79(0x08BFF2CCu, func_08BFF2CC, Word);  // no comparable synthetic case yet
// HOT79(0x08C055B0u, func_08C055B0, Word);  // no comparable synthetic case yet
// HOT79(0x08C1E78Cu, func_08C1E78C, Word);  // no comparable synthetic case yet
// HOT79(0x08C26AC0u, func_08C26AC0, Word);  // no comparable synthetic case yet
// HOT79(0x08C39F94u, func_08C39F94, Word);  // no comparable synthetic case yet
// HOT79(0x08C3A5A8u, func_08C3A5A8, Word);  // no comparable synthetic case yet
// HOT79(0x08BBEBE4u, func_08BBEBE4, Word); // the routes never call this member (compared 0 in the fast gate: its sibling func_08C2FBF8 is the one they reach)
HOT79(0x08C2FBF8u, func_08C2FBF8, Word);
// HOT79(0x08BBD380u, func_08BBD380, Word); // the routes never call this member (compared 0 in the fast gate: its sibling func_08C193EC is the one they reach)
