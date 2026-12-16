// Main-session batch 238: functions the earlier batches left out. Written by hand from `tools/disasm`; the routes the
// gate runs never reach them with useful inputs, so each function's comment ends with the input shape a synthetic case
// needs (`ADDRESS reg:aN=struct:SIZE [field:+OFF=ptr|int:LO..HI]`, config/synth_shapes.txt syntax; this batch's lines
// travel with the PR rather than in that file).
// No names: none has evidence (the addresses are the names).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_238_f19 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// v0 / v1 / f0 of a callee stay in the context, as after the original's `jal`.
inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A call with no argument register set by hand (the callee only takes what the caller already has).
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
// A call with the argument registers set as the original sets them before the `jal` (a0-a3, t0-t3 in order): what the
// callee does not take keeps the caller's value.
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments).v0;
}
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
// The compiler's multiply for an element count divided by 12 (the code takes the low half: `mult` then `mflo`):
// `lui 0xAAAA; ori 0xAAAB`.
constexpr u32 kElementEstimate = 0xAAAAAAABu;
// MIPS `ins rt, rs, pos, size` with rs = $zero: clears `size` bits at `pos`.
constexpr u32 insert_zero(u32 value, unsigned position, unsigned size) {
    return value & ~(((1u << size) - 1u) << position);
}
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// 0x0891EB20(self = a0, ramp = a1, flag = a2): advances the four-phase ramp held on `ramp` (float value at +0x218,
// phase at +0x21C, "started" flag at +0x220, row at +0x224, table selector at +0x228), clamps the progress to 1.0 and
// calls 0x0891E2A8(self, ramp, &copy, progress) with one 0x48-byte row of the table the selector picks
// (1: 0x08CF2604, 2: 0x08CF252C, 3: 0x08CF2454, else 0x08CF26DC), row `ramp->+0x224`, copied onto the frame. Phase 0
// with a negative row first draws a seed (0x08B1ED60(0x08CF28A8) -> 0x08B1EFF8 -> x4, trunc.w.s) into +0x228, or 3 when
// the flag byte is set; phase 3 clears the ramp's +0x1E0 side (0x089281E4) and moves to phase 4. v0 = self.
// The compared cases need a1 = a ramp object whose +0x218..+0x228 and +0x1E0 live in guest memory (shapes: a1 struct 576).

// 0x08AE3158(self = a0, user = a1, column = a2, mode = a3, count = t0): takes the first node of the static list at
// 0x08D4095C whose +8 is not negative, unlinks it, allocates a slot (mode 0: func_08AE69F4(0, self->+0x10) with the
// scale at 0x08CDE620 / count; mode 1: the same with 500000.0 / count; other modes only relink the node at the end of
// the list), fills the record up to +0x6C from self and the 0x08CDFC70.. tables, and links it in front of self +0x14
// (bit 1 of self->+0xC set). A missing node or a failed allocation returns 0 (the debug log at word(0x08CDFB3C)
// gates the assert calls). v0 = the node, or 0.
// Compared cases need a0 = a struct of at least 0x18 bytes whose +0x10 is a live pointer (shapes: a0 struct 32,
// +0x10 ptr); a2 is a table index (a small number), a3 selects the path (0 or 1 allocates) and t0 divides.

// 0x08AEE144(owner = a0, index = a1): creates the indexed sub-manager of the global audio state at 0x08D41AD0.
// 0x08AD8960(owner, 0x08C92378, 0x08D41FB0, 0x10) and 0x08AD8960(owner, 0x08C9238C, 0x08D41FB4, 0x4000) register it,
// the fields +0x4E8..+0x530 are reset, then handle = 0x08AD84B4(index << 5, 1) goes to +0x500. With a handle, five
// sub-objects are created in order (+0x4F0, +0x4F4, +0x4F8, +0x4FC, +0x4EC, then 0x08C7A9D0 on +0x4EC); the first four
// failures log line 0xB37, the fifth 0xB3F, the last 0xB45 (only when word(0x08CDFB3C) bit 0 is set) and fall to the
// cleanup, which releases every non-negative handle (+0x4EC, +0x4FC, +0x4F8, +0x4F4, +0x4F0 with -1) and destroys
// +0x500. Success sets word(0x08D41AD0 + 0x4DC) = 1 and returns 1, every other path returns 0.
// The compared cases need a0 = a live string/struct 0x08AD8960 can read (shapes: a0 struct 64); a1 is an index.
void func_08AEE144(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    (void)call_set(rt, ctx, 0x08AD8960u, {owner, 0x08C92378u, 0x08D41FB0u, 0x10u});
    (void)call_set(rt, ctx, 0x08AD8960u, {owner, 0x08C9238Cu, 0x08D41FB0u + 4u, 0x4000u});
    constexpr u32 kState = 0x08D41AD0u;  // the state block; the code reaches it as 0x08D41FB0 - 0x4E0
    const u32 block = kState + 0x514u;   // the code's 0x08D41FE4
    put(rt, block + 0x1Cu, 0u);
    put(rt, kState + 0x518u, 0xFFFFFFFFu);
    put(rt, kState + 0x4E8u, 1u);
    put(rt, kState + 0x4ECu, 0xFFFFFFFFu);
    put(rt, kState + 0x4F0u, 0xFFFFFFFFu);
    put(rt, kState + 0x4F4u, 0xFFFFFFFFu);
    put(rt, kState + 0x4F8u, 0xFFFFFFFFu);
    put(rt, kState + 0x4FCu, 0xFFFFFFFFu);
    put(rt, kState + 0x500u, 0u);
    put(rt, kState + 0x504u, index);
    put(rt, kState + 0x508u, 0u);
    put(rt, kState + 0x50Cu, 0u);
    put(rt, kState + 0x510u, 0u);
    put(rt, kState + 0x514u, 0xFFFFFFFFu);
    put(rt, block + 0x8u, 0u);
    put(rt, block + 0xCu, 0u);
    put(rt, block + 0x10u, 0u);
    put(rt, block + 0x14u, 0u);
    put(rt, block + 0x18u, 0u);
    const u32 handle = call_set(rt, ctx, 0x08AD84B4u, {index << 5, 1u});
    put(rt, kState + 0x500u, handle);
    if (handle == 0u && (word(rt, 0x08CDFB3Cu) & 1u) != 0u)
        (void)call_set(rt, ctx, 0x08AD83B8u,
                       {word(rt, 0x08CDFB40u), 0x08C91F50u, 0xB2Cu, 0x08C923A0u, word(rt, kState + 0x504u)});
    bool success = handle != 0u;
    if (success) {
        // One step of the creation chain: the call's handle goes to `field`; a negative answer logs `line`/`message`
        // (when the debug flag is set) and stops the chain.
        const auto create = [&](u32 target, std::initializer_list<u32> arguments, u32 field, u32 line, u32 message) {
            const u32 value = call_set(rt, ctx, target, arguments);
            if (field != 0u) put(rt, kState + field, value);  // the `sw` sits in the delay slot: stored on both answers
            if (static_cast<s32>(value) >= 0) return true;
            if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u)
                (void)call_set(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C91F50u, line, message, 0u});
            return false;
        };
        success = create(0x08C7A998u, {0x08C923CCu, 0u, 0u, word(rt, kState + 0x504u) + 1u, 0u}, 0x4F0u, 0xB37u,
                         0x08C92490u) &&
                  create(0x08C7A998u,
                         {0x08C923E4u, 0u, word(rt, kState + 0x504u), word(rt, kState + 0x504u), 0u}, 0x4F4u, 0xB37u,
                         0x08C92490u) &&
                  create(0x08C7A998u, {0x08C923FCu, 0u, 1u, 1u, 0u}, 0x4F8u, 0xB37u, 0x08C92490u) &&
                  create(0x08C7AA30u, {0x08C92414u, 0x200u, 0u, 0u, 0u}, 0x4FCu, 0xB37u, 0x08C92490u) &&
                  create(0x08C7AA18u,
                         {0x08C9242Cu, 0x08AEEB08u, word(rt, kState + 0x4E0u), word(rt, kState + 0x4E4u), 0u, 0u}, 0x4ECu,
                         0xB3Fu, 0x08C92468u) &&
                  create(0x08C7A9D0u, {word(rt, kState + 0x4ECu), 0u, 0u}, 0u, 0xB45u, 0x08C92440u);
    }
    if (success) {
        put(rt, kState + 0x4DCu, 1u);
        ctx.gpr[2] = 1u;
        return;
    }
    if (static_cast<s32>(word(rt, kState + 0x4ECu)) >= 0) {
        (void)call_set(rt, ctx, 0x08C7AAA0u, {word(rt, kState + 0x4ECu)});
        put(rt, kState + 0x4ECu, 0xFFFFFFFFu);
    }
    if (static_cast<s32>(word(rt, kState + 0x4FCu)) >= 0) {
        (void)call_set(rt, ctx, 0x08C7A9C8u, {word(rt, kState + 0x4FCu)});
        put(rt, kState + 0x4FCu, 0xFFFFFFFFu);
    }
    if (static_cast<s32>(word(rt, kState + 0x4F8u)) >= 0) {
        (void)call_set(rt, ctx, 0x08C7A9E0u, {word(rt, kState + 0x4F8u)});
        put(rt, kState + 0x4F8u, 0xFFFFFFFFu);
    }
    if (static_cast<s32>(word(rt, kState + 0x4F4u)) >= 0) {
        (void)call_set(rt, ctx, 0x08C7A9E0u, {word(rt, kState + 0x4F4u)});
        put(rt, kState + 0x4F4u, 0xFFFFFFFFu);
    }
    if (static_cast<s32>(word(rt, kState + 0x4F0u)) >= 0) {
        (void)call_set(rt, ctx, 0x08C7A9E0u, {word(rt, kState + 0x4F0u)});
        put(rt, kState + 0x4F0u, 0xFFFFFFFFu);
    }
    const u32 open_handle = word(rt, kState + 0x500u);
    if (open_handle != 0u) {
        (void)call_set(rt, ctx, 0x08AD85C8u, {open_handle});
        put(rt, kState + 0x500u, 0u);
    }
    ctx.gpr[2] = 0u;
}

// 0x08C0E874(container = a0, position = a1, count = a2, elements = a3): inserts `count` copies of the 12-byte element
// range at a3 into the container's block at `position`. The container is {block at +0, position field at +4, end at +8}
// of 12-byte elements. The count estimate is `((end - pos) >> 2) * 0xAAAAAAAB` (the compiler's multiply, the low half
// as the code takes it). Not below `count` grows the block: bytes = (est + max(est, count)) * 12 through
// 0x08A5BC20, then 0x08C0E0F8(block, position, new_block, &flag), 0x08C0E1AC(new_block, count, a3, &flag),
// 0x08C0E0F8(position, pos, count * 12 + temp, &flag), 0x08C0DC90(block, pos, &flag), the old block freed with
// 0x08A5BC54, and the three fields replaced. Otherwise a temporary 12-byte guard object is set on the frame (its block
// from 0x08B35840(0x10, size), size = ((a3+4 - *a3) & ~0x1F), filled by 0x08C0D7F8), the tail moved when the distance
// to `position` is below `count` (0x08C0E054 then a backward 0x08C0E654 loop) or the head filled (0x08C0E30C,
// 0x08C0E258), 0x08C0E814 closes it, 0x08BE5888 destroys the guard and 0x08B35254 frees it. v0 is the entry v0 with
// count == 0, else the last call's.
// The compared cases need a0 = a container whose +0 is a live block (shapes: a0 struct 16, +0 ptr) and a3 = a live
// 12-byte range (shapes: a3 struct 16).

// 0x08990A1C(reader = a0): splits the text the reader's stream (a0->+0x12C) delivers into lines. 0x08A39BE0(stream,
// buffer, 0x101) reads up to 0x101 bytes onto the frame (NUL-terminated at the returned length); the line counter is
// reader->+0x224, reader->+0x220 the pending one, the lines live in the smart-pointer array at +0x228 (4 bytes each) and
// the byte marks at +0x428. When the two counters differ, 0x0898D9E8(reader, &+0x224, 0x80, -1) resets the pending
// line; otherwise the current line's holder is re-acquired (0x08B855E0) and released (0x08B60804 / 0x08B8542C), the mark
// byte set and 0x0898D9E8(reader, &+0x224, 0x80, 1) advances the counter (then &+0x220 when both became equal). Each
// line: the text up to the '\n' is built by 0x08B85EB8 and assigned into the line's slot (0x08B89054), its holder
// released; a line with a '\n' also advances the counters as above. The slot index the no-'\n' tail uses is `s1`, which
// the code never sets on that path (it reads it): 0x08D74FD0 << 2 after a '\n' line, the caller's s1 on the first.
// Returns the number of lines that advanced the counter (the caller's s6 when neither branch ran).
// The compared cases need a0 = a reader whose +0x12C stream and +0x220../+0x228 counters are live (shapes: a0 struct 1024, +0x12C ptr, the two counters small ints).

// 0x089D291C(self = a0, value = a1): rebuilds the self's two object lists under the heap lock at 0x08CF5134.
// Lock; take first = self->+0x198 and last = self->+0x19C (storing `first` back to +0x19C when they differ, else
// last = -1); unlock; 0x089CE09C(self, first) zero returns 0. A map at sp+0x20 (0x08A983D8(..., 0x08CF6ED8)) is
// filled: when 0x089CFC00(self, first) is zero, 0x089CEE5C(self, first, 1), 0x089CE9B8(self, first, 0), 0x089CF978 and
// 0x089CF8C8 (both non-zero to go on), then holder slots sp+0x1C / sp+0x18: 0x08A98C1C(&slot, 1) -> reset the map's
// value, reset slot +0x14 of the map's word to the new holder; every path continues where the map's word at +0 and the
// holder at sp+0x20 are non-zero: two holders at sp+0x28 / sp+0x2C (0x08A76AA0), a holder from `value` at sp+0x14 with
// 0x08A76AAC, the map reset, a holder at sp+0x24 and the virtual at vtable +0xCC of self->+0x180 with (self->+0x180,
// &sp+0x24, 2, &sp+0x28); then, when self->+0x184 is set and last != first, the same with three holders (sp+0x28,
// sp+0x2C, sp+0x30), two integer holders from `first` / `last` (0x08A85B1C), slot 0xCC with (..., &sp+0x24, 3,
// &sp+0x28). Every holder is destroyed (0x08A5B9EC) and the map's holder too; v0 is 0x089CE09C's zero or the last
// destroy's.
// The compared cases need a0 = a live self with +0x180/+0x184 object pointers (shapes: a0 struct 416, those + ptr).

// 0x08A543C8(container = a0, parameter = a1, holder = a2): walks the tree of `holder`'s object and applies it to
// `container`. object = *holder; slot 0x90(object) zero takes the other shape: slot 0xD4(object) zero returns,
// otherwise the virtual at word(word(parameter) + 0xE0) with (parameter, 0, slot 0xDC(object, 0), slot 0xD8(object)).
// The walking shape builds an iterator at sp+8 (slot 0xA8(&iterator, object)) and loops: slot 8 of the iterator's
// +0x14 object zero ends it (0x08A5B9EC(&iterator)); otherwise slot 0xC advances it and the body builds a holder from
// +0x10 of the entry's +0x14 via 0x08A76ABC, fills sp+4 with slot 0x84(&sp+4, object, 0), sp+0x10 with slot 0x5C(...,
// object, 0), destroys sp+4, fills sp+0x14 with slot 0x84(&sp+0x14, object, 1), looks the entry up (0x08C1D1AC of
// container + 0x38 and sp+0x10) and, unless it is container + 0x3C, calls 0x08A57B54(&sp, &entry->+0x14 object + 0xC,
// parameter + 0x18, entry->+0x14 object->+0x10 + (parameter->+0x1C or parameter->+0x18->+0xC)) and slot 0xF4 of the
// result with (&sp, sp+0x14); then destroys sp, sp+0x14, 0x08A69D68(sp+0x10) and sp+0xC. Every call is a null-checked
// virtual (`lw v1, 0(object); lw v0, slot(v1); jalr v0`), 0x08A5BB7C only being called with the class name of a null one.
// The compared cases need a0 = the container and a2 = a live holder (shapes: a2 struct 16, +0 ptr).

} // namespace
} // namespace new_batch_main_238_f19
} // namespace gt::game

#define MAIN238(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_238_f19::name, gt::ReturnKind::kind)
MAIN238(0x08AEE144u, func_08AEE144, Word);
