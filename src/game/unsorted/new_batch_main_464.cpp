// New batch, main session 464: three large functions drafted from `tools.disasm` as structured C. Two are re-drafts of
// earlier, gate-mismatching drafts (0x089DA994, 0x0886ECD4); the third (0x08A4E198) was skipped twice as too hard and is
// written here for the first time. Hand-written: no recompiler output was copied. No names: none has evidence yet.
//
// The three fixes the earlier gate runs pointed at:
//   0x089DA994  the selector that is neither 0 nor 1 returns v0 = 0xFFFF (the `ori v0, zero, 0xFFFF` in the bnez's delay
//               slot at 0x089DAD3C), not the entry's 1; the eleven-word table at 0x08CDEAB8 reads 0x08C8CC28 downwards in
//               steps of 4 (the old draft had steps of 8), stored in steps of 8.
//   0x0886ECD4  the third command tag is 0x414E494D ("ANIM"), not "DCIM": its handler is the tail at 0x0886EE88, and the
//               fall-through exit leaves that same constant in v0.
//   0x08A4E198  new; the count is accumulated at the exact points the asm adds to s3 (the loop-top parse, a second parse
//               inside the '%'-command and the '[' handlers, and the +1/+2 offsets those handlers add).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_464 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// A guest call; afterwards v0 holds its result, as after the original's `jal`.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The same, keeping the callee's v1 too: 0x08A4E198 stores that word's low half into the pair it hands on, and the
// original's `sh v1` after the `jal` reads the callee's v1, never a value it loaded before the call.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// A guest call with float arguments in $f12..; returns v0 and leaves v0/v1/f0 as the callee left them.
u32 call_floats(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// ------------------------------------------------------------------------------------------------------------------
// 0x089DA994 (selector = a0, id = a1): an engine table setup chosen by the two arguments.
//   selector 1, id 0xFFFF: constructs the two statics at 0x08CF5428 / 0x08CF5400, hands the 0x1C0-byte descriptor at
//   0x08CF531C to 0x08A92114, fills 0x08CDEAB8 from eleven words of 0x08C8CC00..0x08C8CC28, passes the 0x0B-entry table
//   to 0x08B2095C, registers a callback pair with 0x0897D534 and then twelve (name, value) pairs through 0x08C0645C;
//   v0 is the last registration's result.
//   selector 0, id 0xFFFF: destroys 0x08CF5400 and tail-calls the destructor of 0x08CF5428.
//   Anything else: v0 = 0xFFFF (selectors 0 and 1 with another id, and every other selector).
// The arguments are only compared, never dereferenced.

// ------------------------------------------------------------------------------------------------------------------
// 0x08A4E198 (self = a0, input = a1): a text-command walker. word(self + 0x20) is the parser state (0x08A4DF6C reads
// one token and stores the consumed length at its a1), byte(self + 0x24) a flag; word(state + 0x70) keeps the latest
// token. Each step parses the lookahead, accumulates the consumed lengths, and dispatches on the token just read: '%'
// (0x25) and '#' (0x23) begin a command whose lookahead (0x25, 0x42 'B', 0x43 'C', 0x5B '[') picks a handler, and the
// '[' handler looks at the input byte. A handler that answers non-zero stops the walk with -1; a parse returning 0 ends
// it with the accumulated count, v0.
void func_08A4E198(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x70u);
    const u32 self = ctx.gpr[4];
    put(rt, frame.at(0x20u), ctx.gpr[5]);  // the input cursor lives at sp + 0x20
    u32 token = call_set(rt, ctx, 0x08A4DF6Cu, {frame.at(0x20u), frame.at(0u)});
    u32 total = word(rt, frame.at(0u));
    if (token == 0u) {
        put(rt, word(rt, self + 0x20u) + 0x70u, 0u);
        ctx.gpr[2] = total;
        return;
    }
    // 0x08A4E4F4..0x08A4E540: the fall-through handler, reached both below 0x43 and above 0x5B. The pair carries
    // 0x08A4F5C0's v0 and the low half of its v1 (the `sh v1` after the `jal` reads the callee's v1).
    const auto fall_through = [&](u32 current) -> bool {
        const u32 state = word(rt, self + 0x20u);
        const GuestResult result = call_keep(rt, ctx, 0x08A4F5C0u, {current});
        put_half(rt, frame.at(0x34u), result.v1);
        put(rt, frame.at(0x08u), result.v0);
        put_half(rt, frame.at(0x0Cu), result.v1);
        put(rt, frame.at(0x30u), result.v0);
        return call_set(rt, ctx, 0x08A4F3CCu, {state, frame.at(0x08u), byte_at(rt, self + 0x24u)}) != 0u;
    };
    for (;;) {
        u32 next = call_set(rt, ctx, 0x08A4DF6Cu, {frame.at(0x20u), frame.at(4u)});
        u32 length = word(rt, frame.at(4u));
        put(rt, word(rt, self + 0x20u) + 0x70u, next);
        total += length;
        bool failed = false;
        if (token != 0x25u && token != 0x23u) {
            // 0x08A4E21C..0x08A4E270: an ordinary token; the pair carries 0x08A4F5C0's v0 and the low half of its v1.
            const u32 state = word(rt, self + 0x20u);
            const GuestResult result = call_keep(rt, ctx, 0x08A4F5C0u, {token});
            put_half(rt, frame.at(0x34u), result.v1);
            put(rt, frame.at(0x14u), result.v0);
            put_half(rt, frame.at(0x18u), result.v1);
            put(rt, frame.at(0x30u), result.v0);
            failed = call_set(rt, ctx, 0x08A4F3CCu, {state, frame.at(0x14u), byte_at(rt, self + 0x24u)}) != 0u;
        } else if (next == 0x42u) {
            // 0x08A4E308..0x08A4E37C ('B'): the pair comes from 0x08A4E01C's v0 and v1; a second parse.
            const GuestResult result = call_keep(rt, ctx, 0x08A4E01Cu, {self, frame.at(0x20u)});
            put_half(rt, frame.at(0x34u), result.v1);
            put(rt, frame.at(0x30u), result.v0);
            put(rt, frame.at(0x1Au), result.v0);
            put_half(rt, frame.at(0x1Eu), result.v1);
            next = call_set(rt, ctx, 0x08A4DF6Cu, {frame.at(0x20u), frame.at(4u)});
            length = word(rt, frame.at(4u));
            put(rt, word(rt, self + 0x20u) + 0x70u, next);
            total += length;
            failed = call_set(rt, ctx, 0x08A4F3CCu,
                          {word(rt, self + 0x20u), frame.at(0x1Au), byte_at(rt, self + 0x24u)}) != 0u;
        } else if (next < 0x43u) {
            if (next == 0x25u) {
                // 0x08A4E380..0x08A4E3F0 ('%'): a second parse; the pair carries that parse's length.
                next = call_set(rt, ctx, 0x08A4DF6Cu, {frame.at(0x20u), frame.at(4u)});
                length = word(rt, frame.at(4u));
                put(rt, word(rt, self + 0x20u) + 0x70u, next);
                total += length;
                const u32 state = word(rt, self + 0x20u);
                const GuestResult result = call_keep(rt, ctx, 0x08A4F5C0u, {token});
                put_half(rt, frame.at(0x34u), result.v1);
                put(rt, frame.at(0x30u), result.v0);
                put(rt, frame.at(0x0Eu), result.v0);
                put_half(rt, frame.at(0x12u), result.v1);
                failed = call_set(rt, ctx, 0x08A4F3CCu, {state, frame.at(0x0Eu), byte_at(rt, self + 0x24u)}) != 0u;
            } else {
                failed = fall_through(token);
            }
        } else if (next == 0x43u) {
            // 0x08A4E2B4..0x08A4E304 ('C'): the token is flushed through 0x08A4E6F4, the word 0x08A4DFB4 answers goes to
            // state+0x3C when the flag is set; a second parse and nothing afterwards.
            call_set(rt, ctx, 0x08A4E6F4u, {word(rt, self + 0x20u), 0u, byte_at(rt, self + 0x24u)});
            const u32 result = call_set(rt, ctx, 0x08A4DFB4u, {self, frame.at(0x20u)});
            if (byte_at(rt, self + 0x24u) != 0u) put(rt, word(rt, self + 0x20u) + 0x3Cu, result);
            next = call_set(rt, ctx, 0x08A4DF6Cu, {frame.at(0x20u), frame.at(4u)});
            length = word(rt, frame.at(4u));
            put(rt, word(rt, self + 0x20u) + 0x70u, next);
            total += length;
        } else if (next == 0x5Bu) {
            // 0x08A4E3F4..0x08A4E4F0 ('['): the input byte at the cursor decides between two handlers.
            const u32 cursor = word(rt, frame.at(0x20u));
            if (byte_at(rt, cursor) == 0x43u) {
                put(rt, frame.at(0x20u), cursor + 1u);  // written in the 0x08A4E6F4 call's delay slot
                call_set(rt, ctx, 0x08A4E6F4u, {cursor, 0u, byte_at(rt, self + 0x24u)});
                const u32 result = call_set(rt, ctx, 0x08A4DFB4u, {self, frame.at(0x20u)});
                if (byte_at(rt, self + 0x24u) != 0u) put(rt, word(rt, self + 0x20u) + 0x3Cu, result);
                put(rt, frame.at(0x20u), word(rt, frame.at(0x20u)) + 1u);
                next = call_set(rt, ctx, 0x08A4DF6Cu, {frame.at(0x20u), frame.at(4u)});
                length = word(rt, frame.at(4u));
                put(rt, word(rt, self + 0x20u) + 0x70u, next);
                total = total + 2u + length;
            } else {
                const GuestResult result = call_keep(rt, ctx, 0x08A4E01Cu, {self, frame.at(0x20u)});
                put_half(rt, frame.at(0x34u), result.v1);
                put(rt, frame.at(0x30u), result.v0);
                put(rt, frame.at(0x1Au), result.v0);
                put_half(rt, frame.at(0x1Eu), result.v1);
                const u32 base = total + 1u;
                put(rt, frame.at(0x20u), word(rt, frame.at(0x20u)) + 1u);
                next = call_set(rt, ctx, 0x08A4DF6Cu, {frame.at(0x20u), frame.at(4u)});
                length = word(rt, frame.at(4u));
                put(rt, word(rt, self + 0x20u) + 0x70u, next);
                total = base + length;
                failed = call_set(rt, ctx, 0x08A4F3CCu,
                              {word(rt, self + 0x20u), frame.at(0x1Au), byte_at(rt, self + 0x24u)}) != 0u;
            }
        } else {
            failed = fall_through(token);
        }
        if (failed) {
            ctx.gpr[2] = 0xFFFFFFFFu;  // s3 = -1 in the jump's delay slot, v0 = s3 at the exit
            return;
        }
        token = next;
        put(rt, frame.at(0u), word(rt, frame.at(4u)));  // the loop branch's delay slot
        if (next == 0u) {
            put(rt, word(rt, self + 0x20u) + 0x70u, 0u);
            ctx.gpr[2] = total;
            return;
        }
    }
}

// ------------------------------------------------------------------------------------------------------------------
// 0x0886ECD4 (self = a0, arg = a1, command = a2): a camera/scene command dispatcher. a0 is the scene object, a1 an
// object whose first word leads to a callback, a2 the command text. The command is reduced to a four-character tag
// (0x08AC2690) and dispatched: DCOP, DCOT, CMOF and ANIM read two token payloads off the stack and hand them on,
// POSX/POSY/POSZ read two positions, CAMS copies three scalars into the scene at +0x7C/+0x80/+0x84. v0 is the entry
// guard's non-zero result, otherwise the tag constant a failed comparison left in v0, or the last handler's result.

// DCOP / DCOT / CMOF: token 0 into one stack buffer, its payload into [sp] through 0x08AC2910, token 1 into a
// second buffer, its payload into [sp + 0x3C] through 0x08AC2A8C, then the scene, the payload byte and the
// second payload to `target`. v0 = target's result.
void dispatch_token_pair(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 self, u32 command,
                         u32 first_offset, u32 second_offset, u32 target) {
    const u32 first = frame.at(first_offset);
    call_set(rt, ctx, 0x08AC2730u, {first, command, 0u});
    call_set(rt, ctx, 0x08AC2910u, {first, frame.at(0u), 0u});
    call_set(rt, ctx, 0x08AC26DCu, {first});
    const u32 second = frame.at(second_offset);
    call_set(rt, ctx, 0x08AC2730u, {second, command, 1u});
    call_set(rt, ctx, 0x08AC2A8Cu, {second, frame.at(0x3Cu), 0u});
    call_set(rt, ctx, 0x08AC26DCu, {second});
    call_set(rt, ctx, target,
         {word(rt, self + 0x70u), rt.memory().load8(frame.at(0u)), word(rt, frame.at(0x3Cu))});
}

// POSX / POSY / POSZ: the same two-token read into two stack slots; the second token's payload pointer (v0 of
// 0x08AC2900) goes to 0x0886CBE8 with the scene part.
void dispatch_position(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 self, u32 command,
                       u32 first_offset, u32 second_offset) {
    const u32 first = frame.at(first_offset);
    call_set(rt, ctx, 0x08AC2730u, {first, command, 0u});
    call_set(rt, ctx, 0x08AC28E8u, {first});  // a float the original drops
    const u32 second = frame.at(second_offset);
    call_set(rt, ctx, 0x08AC26DCu, {first});
    call_set(rt, ctx, 0x08AC2730u, {second, command, 1u});
    const u32 payload = call_set(rt, ctx, 0x08AC2900u, {second});
    call_set(rt, ctx, 0x08AC26DCu, {second});
    call_set(rt, ctx, 0x0886CBE8u, {word(rt, self + 0x1Cu), frame.at(0x40u), payload});
}

// ANIM: with the object part present, the callback at word(word(a1) + 0xC) runs with the command's token length,
// then the scene's byte +0x7C is cleared, a bitfield in the stack word at +0x40 is set to 2 and the pair goes on
// to 0x0886F854 / 0x0886F894. v0 is the tag when the second object part is null, else 0x0886F894's result.
void dispatch_image(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 self, u32 arg, u32 command,
                    u32 part2, u32 part5) {
    if (part5 == 0u) {
        ctx.gpr[2] = 0x414E494Du;  // "ANIM"
        return;
    }
    if (part2 != 0u) {
        const u32 callback = word(rt, word(rt, arg) + 0xCu);  // read in the 0x08AC26BC call's delay slot
        const u32 length = call_set(rt, ctx, 0x08AC26BCu, {command});
        (void)call_floats(rt, ctx, callback, {arg, length}, {});
        const u32 scene = word(rt, self + 0x70u);
        ctx.fpr[12] = float_at(rt, scene + 0x80u);
        ctx.fpr[13] = ctx.fpr[0];
        ctx.fpr[14] = float_at(rt, scene + 0x84u);
        call_floats(rt, ctx, 0x088725E4u, {part2, rt.memory().load8(scene + 0x7Cu)},
                    {ctx.fpr[12], ctx.fpr[13], ctx.fpr[14]});
    }
    const u32 scene = word(rt, self + 0x70u);
    rt.memory().store8(scene + 0x7Cu, 0u);
    const u32 flags = word(rt, frame.at(0x40u));
    put(rt, frame.at(0x40u), (flags & ~0xE0u) | (2u << 5));
    call_set(rt, ctx, 0x0886F854u, {frame.at(0x40u), arg, command});
    call_set(rt, ctx, 0x0886F894u, {part5, frame.at(0x40u)});
}


} // namespace
} // namespace new_batch_main_464
} // namespace gt::game

#define NEWMAIN464(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_464::name, gt::ReturnKind::kind)
NEWMAIN464(0x08A4E198u, func_08A4E198, Word);
