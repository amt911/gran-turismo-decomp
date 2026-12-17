// New batch main 250 (draft, unverified): four of the six functions listed for this batch, hand-written as structured C
// from `tools.disasm`. They were never verified because the gate could not give them useful inputs; the input shapes
// derived for the synthetic generator are in /tmp/claude-1000/shapes_main250.txt (one `reg:` line per address, the
// format host/synth_case.cpp parses). The structures in the asm:
//  - 0x08B2D824: a worker entry (started by 0x08C7AA18 from 0x08B2DACC); a1's first word is the only input it reads
//    before it writes the global 0x08D68CF8 and the buffers 0x08D68D50 / 0x08D68D54.
//  - 0x08C5BD6C: two scan positions {stream object, char} (a1, a2) and a locale facet table (a3 + 0x6C); returns the
//    {stream, char} pair in v0 / v1.
//  - 0x089B7574: object a0 (members up to +0x174) and a text token a1 (old draft, corrected: the 0x41A0 constant is
//    20.0, not 2.0, and the frame +0x18 word is read in the jal's delay slot, before the call).
//  - 0x088D390C: point holder a0, three-float outputs a1 / a2 (old draft, corrected: 0x40A0 is 5.0, not 30.0).
// Not drafted, and why: 0x08C677D4 (an 880-byte 64-bit integer formatter with a dynamically grown stack and a local
// locale-cache creation path) and 0x088F82D0 (a VFPU-heavy float pass: vsub/vdot/vexp2/vscl on columns C000-C030,
// whose exact register side effects the differential harness compares) are both too easy to get subtly wrong by hand;
// they need their own reading pass, not a draft.
// Note: every jal delay slot runs before its call, so a value moved there is the *previous* call's result, and v0 is
// left at every exit with what the asm leaves there.
// Audits (before the gate ran): tools.frame_audit 0 wrong, tools.literal_check 0 missing, tools.arg_reads 0. tools.sp_loads
// lists five frame words read into callee-saved registers that the prologue never saved (089B7574 sp+8 = the token,
// 08B2D824 sp+0 = the stream buffer pointer); both are modelled as word(rt, frame.at(off)).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_250_f21 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kEnd = 0xFFFFFFFFu;

// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order):
// what the callee does not take stays as the caller had it; v0 / v1 / f0 afterwards are the callee's.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// A `jalr $v0` through a vtable slot: the callee starts with v0 = its own address, as after the original's
// `lw v0, slot(vtable)`.
u32 call_at(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = target;
    return call(rt, ctx, target, arguments);
}

// The same with float arguments in $f12-$f15; v0 afterwards is the callee's, f0 its float result.
u32 callf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
          std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// Where the prologue of a function stores a callee-saved register: `reg` 0-31 is a general register, 32-63 a floating
// one (32 + its number).
struct SavedSlot {
    unsigned reg;
    u32 offset;
};

// The callee-saved registers (s0-s7, fp, f20-f31) a function keeps values in, and the stores of its prologue: the
// rewrite stores them where the asm does (a callee can read the stack below its caller's frame), sets the registers
// as the asm does because callees can read them too, and gives the caller's values back when it returns.
class SavedRegisters {
public:
    SavedRegisters(Runtime &rt, AllegrexContext &ctx, GuestFrame &frame, std::initializer_list<SavedSlot> slots) : ctx_(ctx) {
        for (unsigned i = 0; i < 8; ++i) gpr_[i] = ctx.gpr[16 + i];
        fp_ = ctx.gpr[30];
        for (unsigned i = 0; i < 12; ++i) fpr_[i] = ctx.fpr[20 + i];
        for (const SavedSlot &slot : slots) {
            if (slot.reg < 32u) put(rt, frame.at(slot.offset), ctx.gpr[slot.reg]);
            else put_float(rt, frame.at(slot.offset), ctx.fpr[slot.reg - 32u]);
        }
    }
    ~SavedRegisters() {
        for (unsigned i = 0; i < 8; ++i) ctx_.gpr[16 + i] = gpr_[i];
        ctx_.gpr[30] = fp_;
        for (unsigned i = 0; i < 12; ++i) ctx_.fpr[20 + i] = fpr_[i];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 gpr_[8];
    u32 fp_;
    float fpr_[12];
};

u32 sext8(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(value))); }
s32 smin(s32 a, s32 b) { return a < b ? a : b; }

// A little-endian word at an address of any alignment (lwl + lwr).
u32 unaligned_word(Runtime &rt, u32 address) {
    return rt.memory().load8(address) | rt.memory().load8(address + 1u) << 8u |
           rt.memory().load8(address + 2u) << 16u | static_cast<u32>(rt.memory().load8(address + 3u)) << 24u;
}
// The same for a store (swl + swr at +3 / +0, the little-endian pair).
void put_unaligned_word(Runtime &rt, u32 address, u32 value) {
    for (unsigned i = 0; i < 4u; ++i) rt.memory().store8(address + i, static_cast<std::uint8_t>(value >> (8u * i)));
}

// 0x08B2D824 (a0 unused, a1 = an argument block whose first word it reads): a worker entry. It opens 0x08CB5454 (the
// first result must not be negative), prepares a stream from it (0x08C7AA40 / 0x08C7A820 / 0x08C7A870) and writes a
// header: the word of 0x08D68D50 at the stream buffer, four bytes, then four bytes of zeros; the unaligned word the
// header covers is checked. It then copies the block at 0x08D68D54 (0x08D68D50 bytes, 0x10000 at a time, 08C7A818
// per piece, 08B2D2CC between the last piece and the block) and reads back in 0x10000-byte chunks, comparing each with
// 08B36170 against the block and counting the matches, until a chunk is shorter than 0x10000. Finally the count is
// written (twice), the stream is closed and the thread state 0x08D68CF8 goes 5 -> 1; v0 = 0x08C7AA68(0)'s result.
// Error paths close the handle, set the state (2, 3, 4, 6 or 7) and keep going (or answer 0 for the first two).
void func_08B2D824(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x70u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x40u}, {17u, 0x44u}, {18u, 0x48u}, {19u, 0x4Cu}, {20u, 0x50u},
                                           {21u, 0x54u}, {22u, 0x58u}, {23u, 0x5Cu}, {30u, 0x60u}, {31u, 0x64u}});
    constexpr u32 kState = 0x08D68CF8u;
    const u32 argument_word = word(rt, ctx.gpr[5]);
    // 0x08C7A980(0x08CB5454, 2, 0, 0x10000, 1, {8, 0x40}).
    put(rt, frame.at(0x10u), 8u);
    put(rt, frame.at(0x14u), 0x40u);
    const s32 handle = static_cast<s32>(
        call(rt, ctx, 0x08C7A980u, {0x08CB5454u, 2u, 0u, 0x10000u, 1u, frame.at(0x10u)}));
    if (handle < 0) {
        put(rt, kState, 2u);
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 file = static_cast<u32>(handle);
    if (static_cast<s32>(call(rt, ctx, 0x08C7AA40u, {file, frame.at(0u)})) < 0) {
        call(rt, ctx, 0x08C7A9B8u, {file});
        put(rt, kState, 2u);
        ctx.gpr[2] = 0u;
        return;
    }
    // 0x08C7A820(0x08CB542C, 0x03435005, {0xC, argument_word, 0}, 0xC, sp + 0x24, 0x10).
    put(rt, frame.at(0x18u), 0xCu);
    put(rt, frame.at(0x1Cu), argument_word);
    put(rt, frame.at(0x20u), 0u);
    if (static_cast<s32>(call(rt, ctx, 0x08C7A820u,
                              {0x08CB542Cu, 0x03435005u, frame.at(0x18u), 0xCu, frame.at(0x24u), 0x10u})) < 0) {
        call(rt, ctx, 0x08C7A9B8u, {file});  // the state store is the delay slot of the jump out, after the close
        put(rt, kState, 3u);
        ctx.gpr[2] = 0u;
        return;
    }
    const s32 stream = static_cast<s32>(call(rt, ctx, 0x08C7A870u, {frame.at(0x24u), 3u, 0u}));
    if (stream < 0) {
        call(rt, ctx, 0x08C7A9B8u, {file});
        put(rt, kState, 4u);
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 stream_handle = static_cast<u32>(stream);
    put(rt, kState, 5u);  // the delay slot of the next call
    if (static_cast<s32>(call(rt, ctx, 0x08B2D7D8u, {stream_handle})) < 0) call(rt, ctx, 0x08C7A9B8u, {file});
    // The header: 0x08D68D50's word at the stream buffer (an unaligned store), then four bytes.
    const u32 header_target = word(rt, frame.at(0u));
    put_unaligned_word(rt, header_target, word(rt, 0x08D68D50u));
    if (static_cast<s32>(call(rt, ctx, 0x08C7A818u, {stream_handle, word(rt, frame.at(0u)), 4u})) < 0) {
        put(rt, kState, 6u);  // the delay slot of the close
        call(rt, ctx, 0x08C7A9B8u, {file});
    }
    if (static_cast<s32>(call(rt, ctx, 0x08B2D78Cu, {stream_handle})) < 0)
        call(rt, ctx, 0x08C7A9B8u, {file, word(rt, frame.at(0u))});  // a1 = [sp] was loaded in the branch's delay slot
    if (static_cast<s32>(call(rt, ctx, 0x08C7A830u, {stream_handle, word(rt, frame.at(0u)), 4u})) < 0) {
        put(rt, kState, 7u);  // the delay slot of the close
        call(rt, ctx, 0x08C7A9B8u, {file});
    }
    u32 buffer = word(rt, frame.at(0u));  // s3
    // The unaligned word the header covers: it must be zero.
    const u32 header = unaligned_word(rt, buffer);
    put(rt, frame.at(4u), header);
    if (header != 0u) {
        put(rt, kState, 7u);  // the delay slot of the close
        call(rt, ctx, 0x08C7A9B8u, {file});
        buffer = word(rt, frame.at(0u));
    }
    // Copy the block at 0x08D68D54 (0x08D68D50 bytes) through the stream buffer, 0x10000 at a time. A failing
    // 0x08B2D7D8 skips the copy and goes straight to 0x08B2D2CC with the block's base as the cursor.
    u32 remaining = word(rt, 0x08D68D50u);
    u32 piece = static_cast<u32>(smin(static_cast<s32>(remaining), 0x10000));
    u32 source = word(rt, 0x08D68D54u);
    const bool seek_failed = static_cast<s32>(call(rt, ctx, 0x08B2D7D8u, {stream_handle})) < 0;
    u32 cursor;
    if (seek_failed) {
        cursor = word(rt, 0x08D68D54u);
    } else {
        if (remaining != 0u) {
            for (;;) {
                call(rt, ctx, 0x08B79A88u, {buffer, source, piece});  // memcpy(buffer, source, piece)
                remaining -= piece;
                source += piece;
                bool stop = false;
                if (remaining == 0u) stop = static_cast<s32>(call(rt, ctx, 0x08B2D2CCu, {stream_handle})) < 0;
                if (stop) break;
                const s32 written = static_cast<s32>(call(rt, ctx, 0x08C7A818u, {stream_handle, buffer, piece}));
                piece = static_cast<u32>(smin(static_cast<s32>(remaining), 0x10000));
                if (written < 0) {
                    put(rt, kState, 6u);
                    break;
                }
                if (remaining == 0u) break;
            }
        }
        // 0x08B2D78C(stream) ends the copy; a clean state appends four bytes.
        if (static_cast<s32>(call(rt, ctx, 0x08B2D78Cu, {stream_handle})) >= 0) {
            call(rt, ctx, 0x08C7A830u, {stream_handle, buffer, 4u});
        }
        cursor = word(rt, 0x08D68D54u);
    }
    buffer = word(rt, frame.at(0u));  // s3, loaded in the delay slot of the next call: before it
    const bool skip_tail = static_cast<s32>(call(rt, ctx, 0x08B2D2CCu, {stream_handle})) < 0;
    u32 total = 0xFFFFFFFFu;
    if (!skip_tail) {
        total = 0u;
        put(rt, frame.at(0xCu), 0u);
        u32 a1_at_exit = 0u;  // $a1 when the loop is left: the cursor (a1 = s1) or the last `sltu` result
        u32 a2_at_exit = 0u;  // $a2 then: the last count (the bgtz delay slot) or the `slt` result (0 on the normal exit)
        for (;;) {
            const s32 count = static_cast<s32>(call(rt, ctx, 0x08C7A830u, {stream_handle, buffer, 0x10000u}));
            if (count <= 0) {
                a1_at_exit = cursor;
                a2_at_exit = static_cast<u32>(count);
                if (count < 0) {
                    put(rt, kState, 7u);
                    total = 0xFFFFFFFFu;
                }
                break;
            }
            const u32 differs = call(rt, ctx, 0x08B36170u, {buffer, cursor, static_cast<u32>(count)}) != 0u ? 1u : 0u;
            const u32 offset = static_cast<u32>(count) + word(rt, frame.at(0xCu));
            const bool inside = offset < word(rt, 0x08D68D50u);
            a1_at_exit = inside ? 1u : 0u;
            a2_at_exit = 0u;  // slt a2, 0xFFFF, count: false whenever the loop leaves here
            if (inside) cursor += static_cast<u32>(count);
            total += differs;
            put(rt, frame.at(0xCu), offset);
            if (!(0xFFFF < count)) break;
        }
        // The offset goes back to the stream; a failing 0x08B2D7D8 or write leaves the count at -1.
        if (static_cast<s32>(call(rt, ctx, 0x08B2D7D8u, {stream_handle, a1_at_exit, a2_at_exit})) >= 0) {
            if (static_cast<s32>(call(rt, ctx, 0x08C7A818u, {stream_handle, frame.at(0xCu), 4u})) < 0) total = 0xFFFFFFFFu;
        } else {
            total = 0xFFFFFFFFu;
        }
    }
    put(rt, frame.at(8u), total);
    call(rt, ctx, 0x08C7A818u, {stream_handle, frame.at(8u), 4u});
    call(rt, ctx, 0x08C7A840u, {stream_handle});
    put(rt, kState, 1u);  // the delay slot of the close
    call(rt, ctx, 0x08C7A9B8u, {file});
    ctx.gpr[2] = call(rt, ctx, 0x08C7AA68u, {0u});
}

// 0x08C5BD6C (a0 unused, a1 / a2 = the two scan positions {stream object, current char}, a3 = a facet whose +0x6C
// gives the character-class table, t0 = a pointer to the iostate word, t1 = a record whose +0x14 takes the value);
// v0 / v1 = the answer pair {stream object, current char}. A scan position's object is null once its stream is
// exhausted; its +8 / +0xC words are a pointer into a buffer and its end (a byte is fetched there), otherwise the
// vtable's +0x24 answers the next char (the +0x28 slot advances). The digit count decides when the accumulated value is
// committed (2: as is, 4: minus 1900), otherwise the iostate gets bit 4; bit 2 records whether the two positions agree
// on still having a char.
enum class Phase { Loop, Dispatch, Main, After, Classify, Digit };


// 0x089B7574 (a0 = the object, a1 = a text token): 0x08A36C3C builds a temporary token at frame +8 (an assert of
// 0x08CA5910 when it is empty), 0x08A34DA8 stores it under 0x08CA5918 and the token is released. With bit 2 of the
// object's +0x60 and the holder at +0x12C: three 0x08A76AA0 / 0x08A76AAC copies at frame +0xC / +0x10 / +4, the +0x10
// one assigned from the +4 copy and both released, then the holder's vtable +0xCC virtual with (holder, frame +0xC, 1,
// frame +0x10) and both released. 0x0896A35C feeds frame +0x18, 0x089B7378 the object's +0x154, 0x0896A9C4 (+0x124,
// then +0x120) the frame pair at +0x14 / +0x18 with 0x0896A4E0 between them. 0x089B5E10's answer, when non-null, is
// turned by 0x089BD4DC / 0x08969B98 into the frame quad +0x24..+0x30: the object's +0x164 / +0x160 take (y + w) - w/20
// and w/20 + y (the 0x41A0 constant is 20.0), 0x0896A35C / 0x0896A9C4 (of the negated z) then 0x08969B98 (of +0x120).
// The advance (w - w/10) compared with +0x154 either latches the state at +0x168..+0x174 and byte +0x159 = 1 or clamps
// the frame +0x18 and runs 0x08969D2C. With +0x128 set, 0x0896A35C and 0x08B70F28 / 0x08B71328 (2.5) / 0x08B712B0
// (2.9375) / 0x08B71EC8 (integer float words) give a value that 0x0896A9C4 takes with frame +0x34..+0x40. Finally byte
// +0x158 = 1, +0x15C = +0x138, 0x08967538 (+0x120, 0), 0x089AB114, 0x089C4558(1) and 0x089B601C(object, a1).

// 0x088D390C (a0 = point holder p, a1 = self, a2 = out, a3 = mode, f12 = a, f13 = b): self's and out's three words
// are cleared; when 0x088DB5C4(p->+0) fails the function ends there. Two 0x088D2BC8(p) reads at (a + 2) + b and a - 2,
// and two 0x088D32E0(p, mode) vectors at frame +0x54 and +0x48: the first is the axis (kept at +0x90 / +0x88), the
// second is copied to +0x3C / +0x9C, and 0x08B4AA68 gives their cross product at +0x3C. Its length (0x08B4A720, sqrt,
// 0x08B4A5E8) normalises it at +0x84: 0x08B66E88 of -y and 0x08B66FBC of (x, z) give out +0 and out +4.
// 0x08B4A9D0(+0x60, +0x6C = (0, 1, 0), +0x84) normalised to +0x24 / +0x6C, 0x08B4AA68(+0x30 = +0x90, +0x24) with
// +5.0 on y (0x40A0) is +0xA8, 0x08B4A5E8(+0x0C) and 0x08B4AA34(+0x18 = +0x90, +0x0C) with the same +5.0 on y is +0xB4.
// 0x088FAB84(0x088DB5C4(p->+0), +0xC0, +0xA8) then (+0xB4) fill +0xC0, copied to +0x00 / +0xB4; 0x08B4AA68(+0x00,
// +0xA8) normalised to +0x6C and 0x08B4A9D0(+0x60, +0x84, +0x6C); 0x08B66FBC of (x, z) of +0x60 gives out +8, and self
// takes +0x90's three floats. The frame pair at +0xF0 / +0xF4 (0, -1) is written as the original does.
} // namespace
} // namespace new_batch_main_250_f21
} // namespace gt::game

#define NEWMAIN250(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_250_f21::name, gt::ReturnKind::kind)
NEWMAIN250(0x08B2D824u, func_08B2D824, Word);
