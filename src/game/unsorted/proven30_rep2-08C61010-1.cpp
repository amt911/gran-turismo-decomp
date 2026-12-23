// New batch 206 (main session): functions of 136-139 instructions the gate could not run with useful inputs before.
// Structured C written by hand from `tools.disasm` (Ghidra pseudocode read as an aid only); role words describe
// access shapes, none is a game name. Each body declares its GuestFrame on the signature line so that
// `tools.frame_audit` sees it (it reads the frame from the first line of a body).
// Input shapes for the synthetic generator were written for these addresses in the session's batch report (the format
// and examples are in config/synth_shapes.txt and host/synth_case.cpp).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_206_p30 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// The callee's v0 / v1 / f0 become the caller's, as after a `jal` (the next instruction reads them).
inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
// A `jal` whose arguments are a0-a3, t0-t3 in order: what the callee does not take stays as the caller had it.
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments).v0;
}
// The same with float arguments in f12-f15 as well.
inline GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, float_arguments);
}
// A virtual call `object->slot(...)`: `lw v1, 0(object); lw v0, slot(v1); jalr v0`.
inline u32 call_virtual_at(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_set(rt, ctx, ctx.gpr[2], arguments);
}
inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline s32 signed_of(u32 value) { return static_cast<s32>(value); }
inline u32 bswap32(u32 value) { return __builtin_bswap32(value); }
// The `sra n; mult magic` count of 12-byte elements from a byte distance.
inline u32 elements12(u32 distance) { return static_cast<u32>(signed_of(distance) >> 2) * 0xAAAAAAABu; }

// The value-object pair of the 0x08A5xxxx library: func_08A5BAD8(dst, src->+0) assigns, func_08A5B9EC(object) destroys.
constexpr u32 kAssign = 0x08A5BAD8u;
constexpr u32 kDestroy = 0x08A5B9ECu;
// Its refcounted-string empty holder and the release helper next to it.
constexpr u32 kEmptyHolder = 0x08D74FD0u;
constexpr u32 kFreeString = 0x08B8542Cu;
// The library's failed-assert helper; 0x08CB30B8 is its "HObject" text, 0x08CB39CC its "MDeclValue" one.
constexpr u32 kAssert = 0x08A5BB7Cu;
constexpr u32 kObjectText = 0x08CB30B8u;
constexpr u32 kValueText = 0x08CB39CCu;

// --- func_08C2B54C ---
// 0x08C2B54C (a0 = a vector, a1 = another vector): the libstdc++ vector<12-byte element>::operator=(const vector&) —
// returns a0. An element is {refcounted word +0, word +4, refcounted word +8}; the copy assignment of an element is
// func_08A6A23C for the first member and func_08A5BAD8 for the second (skipped when it is the same member). With room
// the first min(n, size) elements are assigned and the surplus destroyed (func_08C2B500), or the size elements are
// assigned and the rest copy-constructed from the source's tail (func_08C2AED8); without room a block of the source's
// size is made (func_08A5BC20(bytes, 4)), the source copy-constructed into it, the old range destroyed
// (func_08C2AE8C) and freed (func_08A5BC54), and begin / capacity become the block and its end. self->+4 = self->+0 +
// n * 12.

// --- func_08C32AFC ---
// 0x08C32AFC (a0 = a list owner, a1 = a descriptor, a2 = a handle): the descriptor's count (func_08C319D8 into a
// frame value) drives one of three shapes. With a null handle the frame value is replaced by func_08A98C1C's answer and
// the whole list is stored from it, then for each index a frame temporary (func_08A76AA0) goes through
// func_08C32AD4 and into the handle's virtual slot 0x88 (asserting "HObject" when the handle is null). With a handle,
// its virtual slot 0x78 decides: non-zero walks the indices through slot 0x8C (an element into the temporary), assigns
// it (func_08C32AD4), and when the temporary's first word is clear also inserts it through slot 0x88; zero only assigns
// each index (func_08C32AD4) without touching the handle. Every temporary is destroyed (func_08A5B9EC).

// --- func_08C35A60 ---
// 0x08C35A60 (a0 = a container, a1 = the end of its element range): the libstdc++ insert that walks the 12-byte
// elements from a0 + 0xC to a1 and puts each one in place. Per element the key word (frame +0xC), a copy of the
// element's second member (func_08AAE214) and its byte gate (frame +0x14) are made; against the container's object at
// a0 + 4 (through the rank at +0x14 of both, and then func_08B35FD8(key, a0->+0)) one of two things happens: the
// elements before the position move up by one (word, member through func_08A5BAD8 unless it is the same member, byte)
// and the copy becomes the container's first element, or a second copy (frame +0) is built and handed to
// func_08C35920(element, copy, container). Each turn destroys the temporary. v0 is the last callee's.
// Its caller 0x08C35C80 divides (a1 - a0) by 12 before calling it, which is where the 12-byte stride and the
// [a0 + 0xC, a1) range come from.

// --- func_089E0B3C ---
// 0x089E0B3C (a0 = an object, a1 = a value object, a2 = a mode): with a zero mode nothing happens. The object's state
// (func_08A06EC8) picks the shape. State 1: the value's slot 0x108 is called with func_08A06E94(a0, 0)'s answer, then
// with flag 0x20 set, flag 0x40 clear, or |a0->+0x11C| at least 1.1920929e-07 the detail call func_089E0768 runs with
// no matrix (a3 = 0) and mode = (a0->+0x1A0 >> 6) & 3; otherwise func_089A8B20(a1, a1) gives a vector whose |+4| and
// |+0xC| are compared the same way, the last case being func_089E02C4(a0, a1, a2, mode). State 4: a frame 4x4 identity
// (func_089641C4 from func_08A06E94(a0, 0..3)) is passed to func_089E0768 as a3, with mode as t0. (On the one path
// where the asm jumps into the detail call past `a0 = a0`, a0 is the virtual callee's leftover — modelled as ctx.gpr[4].)

// --- func_08A3E02C ---
// 0x08A3E02C (a0 = the out value): GT names this adhoc native MGpb::getKeyList (config/symbol_addrs.txt, registrar
// 0x383108). A value object from func_08A3D8B0 is unwrapped (its word +0x14, asserting when
// null), destroyed, and its record read: the count is the word at +0xC of the first record word, or, when that word is
// clear, of the block at +4 with the bytes reversed. The out value becomes a container of that many slots
// (func_08A98C1C) and for each slot a two-slot container (func_08A98C1C(_, 2)) is filled: slot 0 a string from the
// record's key (word +0x10, or the reversed word +0x20 of the block), slot 1 the int64 from the record's value (word
// +0x18, or the reversed word +0x28), both through func_08B85EB8 / func_08A6D2D4 / func_08A83160 with the value-object
// assign and destroy of each temporary and the string release (empty holder 0x08D74FD0, free func_08B8542C); then the
// container is assigned into the out value's slot and destroyed. Finally the out value gets the container and it is
// destroyed.

// --- func_08C60DE8 / func_08C61010 ---
// 0x08C60DE8 and 0x08C61010 (a0-a3, t0, t1): the libstdc++ locale pair step — byte-identical bodies except the
// `lw t2` offset (0x8 / 0x10 that tell which of the facet's two lookups answers). The facet found by func_08B5C2B0 in
// the table at a3 + 0x6C (func_08B5A9FC when out of range or empty) gives t2; func_08C5FBAC(a0, {a1 pair}, {a2 pair},
// a3, t0, t1, t2) answers a pair (v0, v1). When v0 is set and v1 is -1 the left side is asked for a character: the
// byte at its current position (+8 below +0xC) or the object's virtual slot 0x24; -1 turns it into the end state
// (v0 = 0, v1 = -1). Then, with the right side's first word clear or its state -1, the same read for the right side
// (slot 0x24 through +0). Finally, when both sides are at their end or both are not, the flag word t0 points to gets
// bit 2, and (v0, v1) is returned.
void read_pair(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, const GuestFrame &frame, u32 facet_offset) {
    const u32 a = ctx.gpr[4];
    const u32 c = ctx.gpr[7];
    const u32 d = ctx.gpr[8];
    const u32 e = ctx.gpr[9];
    put(rt, frame.at(0x30u), d);
    const u32 left_first = word(rt, ctx.gpr[5]);
    const u32 left_second = word(rt, ctx.gpr[5] + 4u);
    const u32 right_first = word(rt, ctx.gpr[6]);
    const u32 right_second = word(rt, ctx.gpr[6] + 4u);
    const u32 index = call_set(rt, ctx, 0x08B5C2B0u, {0x08D77478u});
    const u32 table = word(rt, c + 0x6Cu);
    u32 extra = 0u;
    if (!(index < word(rt, table + 8u))) {
        call_set(rt, ctx, 0x08B5A9FCu, {});
    } else {
        const u32 entry = word(rt, word(rt, table + 4u) + index * 4u);
        if (entry == 0u) {
            call_set(rt, ctx, 0x08B5A9FCu, {});
        } else {
            extra = word(rt, word(rt, entry + 8u) + facet_offset);
        }
    }
    put(rt, frame.at(0x14u), left_second);
    put(rt, frame.at(0x10u), left_first);
    put(rt, frame.at(0xCu), right_second);
    put(rt, frame.at(8u), right_first);
    const GuestResult result = call_keep(rt, ctx, 0x08C5FBACu, {a, frame.at(0x10u), frame.at(8u), c, d, e, extra});
    u32 ret_first = result.v0;
    u32 ret_second = result.v1;
    put(rt, frame.at(0x20u), result.v0);
    put(rt, frame.at(0x24u), result.v1);
    put(rt, frame.at(0x10u), result.v0);
    put(rt, frame.at(0x14u), result.v1);
    const auto read = [&](u32 state) -> u32 {
        // `sgetc` of the streambuf at `state`: the current byte, else its slot 0x24.
        if (word(rt, state + 8u) < word(rt, state + 0xCu)) return byte_u(rt, word(rt, state + 8u));
        return call_indirect(rt, ctx, word(rt, word(rt, state) + 0x24u), {state});
    };
    u32 left_char = 0xFFFFFFFFu;
    if (result.v0 != 0u) {
        left_char = result.v1;
        if (result.v1 == 0xFFFFFFFFu) {
            left_char = read(result.v0);
            ret_second = left_char;
            if (left_char == 0xFFFFFFFFu) {
                ret_first = 0u;
                ret_second = 0xFFFFFFFFu;
            }
        }
    }
    u32 right_state = right_second;
    if (right_first == 0u) {
        right_state = 0xFFFFFFFFu;
    } else if (right_state == 0xFFFFFFFFu) {
        right_state = read(right_first);
    }
    const bool right_at_end = right_state == 0xFFFFFFFFu;
    const bool left_at_end = left_char == 0xFFFFFFFFu;
    if (left_at_end == right_at_end) put(rt, word(rt, frame.at(0x30u)), word(rt, word(rt, frame.at(0x30u))) | 2u);
    ctx.gpr[2] = ret_first;
    ctx.gpr[3] = ret_second;
}
// func_08C61010 is written out on its own. When the facet is missing and func_08B5A9FC returns, the original falls into
// the right side's read with the callee's v1 as the current position, a1/a0 of this call as the returned pair's
// registers (s0 = a3, s1 = a0) and t1 as the left character.
void func_08C61010(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x70u);
    const u32 a = ctx.gpr[4];
    const u32 c = ctx.gpr[7];
    const u32 d = ctx.gpr[8];
    const u32 e = ctx.gpr[9];
    put(rt, frame.at(0x44u), ctx.gpr[17]);
    put(rt, frame.at(0x54u), ctx.gpr[21]);
    put(rt, frame.at(0x40u), ctx.gpr[16]);
    put(rt, frame.at(0x64u), ctx.gpr[31]);
    put(rt, frame.at(0x60u), ctx.gpr[30]);
    put(rt, frame.at(0x5Cu), ctx.gpr[23]);
    put(rt, frame.at(0x58u), ctx.gpr[22]);
    put(rt, frame.at(0x50u), ctx.gpr[20]);
    put(rt, frame.at(0x4Cu), ctx.gpr[19]);
    put(rt, frame.at(0x48u), ctx.gpr[18]);
    put(rt, frame.at(0x30u), d);
    const u32 left_first = word(rt, ctx.gpr[5]);
    const u32 right_first = word(rt, ctx.gpr[6]);
    const u32 left_second = word(rt, ctx.gpr[5] + 4u);
    const u32 right_second = word(rt, ctx.gpr[6] + 4u);
    ctx.gpr[16] = c;
    ctx.gpr[17] = a;
    ctx.gpr[20] = right_second;
    ctx.gpr[21] = e;
    ctx.gpr[22] = right_first;
    ctx.gpr[23] = left_second;
    ctx.gpr[30] = left_first;
    const u32 index = call_set(rt, ctx, 0x08B5C2B0u, {0x08D77478u});
    const u32 table = word(rt, c + 0x6Cu);
    const u32 count = word(rt, table + 8u);
    const u32 entries = word(rt, table + 4u);
    u32 entry = 0u;
    if (index < count) {
        entry = word(rt, entries + (index << 2));
        ctx.gpr[8] = word(rt, frame.at(0x30u));
    }

    // The current character of a streambuf whose position is `position`: that byte, else the virtual slot 0x24.
    const auto peek = [&](u32 stream, u32 position) -> u32 {
        if (position < word(rt, stream + 0xCu)) return byte_u(rt, position);
        return call_virtual_at(rt, ctx, stream, 0x24u, {stream});
    };

    u32 first = c;
    u32 second = a;
    u32 left_char = e;
    u32 right_char = right_second;
    if (entry == 0u) {
        ctx.gpr[2] = 0u;
        ctx.gpr[3] = entries;
        call_set(rt, ctx, 0x08B5A9FCu, {index});
        right_char = peek(right_first, ctx.gpr[3]);
    } else {
        const u32 facet = word(rt, entry + 8u);
        const u32 extra = word(rt, facet + 0x10u);
        ctx.gpr[2] = facet;
        ctx.gpr[3] = entries;
        put(rt, frame.at(0x14u), left_second);
        put(rt, frame.at(0x10u), left_first);
        put(rt, frame.at(0xCu), right_second);
        put(rt, frame.at(8u), right_first);
        ctx.gpr[21] = 0xFFFFFFFFu;
        call_set(rt, ctx, 0x08C5FBACu,
                 {a, frame.at(0x10u), frame.at(8u), c, word(rt, frame.at(0x30u)), e, extra});
        first = ctx.gpr[2];
        second = ctx.gpr[3];
        ctx.gpr[4] = first;
        put(rt, frame.at(0x20u), first);
        put(rt, frame.at(0x24u), second);
        put(rt, frame.at(0x10u), first);
        put(rt, frame.at(0x14u), second);
        ctx.gpr[16] = first;
        ctx.gpr[17] = second;
        left_char = 0xFFFFFFFFu;
        if (first != 0u) {
            ctx.gpr[2] = 0xFFFFFFFFu;
            left_char = second;
            if (second == 0xFFFFFFFFu) {
                ctx.gpr[21] = second;
                left_char = peek(first, word(rt, first + 8u));
                second = left_char;
                if (left_char == 0xFFFFFFFFu) first = 0u;
            }
        }
        ctx.gpr[16] = first;
        ctx.gpr[17] = second;
        ctx.gpr[21] = left_char;
        if (right_first == 0u) {
            right_char = 0xFFFFFFFFu;
        } else if (right_second == 0xFFFFFFFFu) {
            ctx.gpr[2] = 0xFFFFFFFFu;
            right_char = peek(right_first, word(rt, right_first + 8u));
        }
    }

    if ((left_char == 0xFFFFFFFFu) == (right_char == 0xFFFFFFFFu)) {
        const u32 flags = word(rt, frame.at(0x30u));
        put(rt, flags, word(rt, flags) | 2u);
    }
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
    ctx.gpr[31] = word(rt, frame.at(0x64u));
    ctx.gpr[30] = word(rt, frame.at(0x60u));
    ctx.gpr[23] = word(rt, frame.at(0x5Cu));
    ctx.gpr[22] = word(rt, frame.at(0x58u));
    ctx.gpr[21] = word(rt, frame.at(0x54u));
    ctx.gpr[20] = word(rt, frame.at(0x50u));
    ctx.gpr[19] = word(rt, frame.at(0x4Cu));
    ctx.gpr[18] = word(rt, frame.at(0x48u));
    ctx.gpr[17] = word(rt, frame.at(0x44u));
    ctx.gpr[16] = word(rt, frame.at(0x40u));
}

// --- func_0890265C ---
// 0x0890265C (a0 = an animation record, a1 = a key, a2 = a cursor struct {index +0, +4}): the cursor's +4 index, when
// it is positive, selects the frame range: through the table at +0x90 and its pairs of signed halfwords at +8 / +0xA
// when a0 + 0x8C and a0 + 0x90 are set, else the packed word at a0 + index + 4 (start = >> 16, end = start + low half).
// A cursor at 0 asks func_08902554(a0, frame, a1) for it instead (returning 0.0f when that fails) and writes it back.
// Over the range, each pair of frames (40-byte records from a0 + 0x58, index halves from a0 + 0x60) is measured by
// func_08905594 twice (word 0..0xC and 0xC..0x18 of both): the answer's |frame + 8| is compared with the best so far
// (1.4e38 first), and the better one blends the frames' words +0x24 across the wrap at a0 + 0x14 by frame + 0
// (subtracting the wrap when it exceeds it). f0 = the best blend (0.0 when no pair qualifies).

// --- func_08A7F3D0 ---
// 0x08A7F3D0 (a0 = a map, a1, a2 = the caller's, a3 = a doubly-linked list head): func_08A76E94(a0..a3) runs first.
// When the list is empty (*a3 == a3) the work goes to func_08A7D1F8(a0, a2). Otherwise the head node's name (its word
// +8) is copied into the frame by func_08B88F44, a value object (func_08A5D438, frame +0xC) is filled from it
// (func_08A69654 copy, func_08A7D5FC(a0, object, copy), func_08A69D68 destroy of the copy) and, when the object is set,
// an empty temporary (func_08A76AA0, frame +0x10) goes through the object's virtual slot 0x1C(a1). If the temporary
// came back set, the head node is unlinked (func_08B5C094), its name released (empty holder 0x08D74FD0, func_08B60804 /
// 0x08B8542C) and the node freed (func_08A5BC54, 0xC, 4); the temporary's virtual slot 0x100(a1, a2, a3) is called, then
// a 12-byte node is made (func_08A5BC20(0xC, 4)) whose +8 is the copied name (func_08B88F44) and which is linked in
// front of the head's next (func_08B5C078). Both the temporary and the object are destroyed (func_08A5B9EC) and the
// copied name released. The assert texts are "HValue" 0x08CB1358 and "HObject" 0x08CB1350.

} // namespace
} // namespace new_batch_206_p30
} // namespace gt::game

#define NEW206(address, name, kind) GT_DECOMP(address, gt::game::new_batch_206_p30::name, gt::ReturnKind::kind)
NEW206(0x08C61010u, func_08C61010, DoubleWord);
