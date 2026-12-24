// New batch (main session 3873): functions no game route reaches, drafted for the formal proof (tools.equiv).
// Every path is kept, error and early-exit paths included, so the proof can compare it with the original for every input.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3873_s3 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// The asm's `subu` + `sra 2`: the element count of a range of 4-byte words, rounded towards minus infinity.
s32 words_between(u32 high, u32 low) { return static_cast<s32>(high - low) >> 2; }

// s0-s7 are callee-saved: the body keeps the values the original holds in them (a callee spills them into its frame, and the
// harness sees that frame when it is not the dead stack) and gives the caller's back.
class SavedRegs {
public:
    explicit SavedRegs(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
    }
    ~SavedRegs() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
    }
    SavedRegs(const SavedRegs &) = delete;
    SavedRegs &operator=(const SavedRegs &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8];
};

// func_0899CB44(this): a virtual guard first, slot 0x10C of *this (s5 = this in the delay slot of the call); a zero answer is a
// success, like a null pointer at this+0x24 — both exits return v0 = 1. Otherwise it rebuilds the container at this+0x28 (its object
// has {begin, end} at +0x14 / +0x18; a null object is reported through func_08A5BB7C(D_08CA483C) and then still read) into the
// scratch vector {sp+0x14, sp+0x18, sp+0x1C} of (end - begin) / 4 + 1 words from func_08A5BC20((n + 1) * 4, 4): the range is closed,
// filled by func_08B85AF4(block, n + 1, sp+0x4, sp+0x1), word 0 is this+0x1C installed through func_08A76AAC(sp+0xC, sp+0x8) and
// words 1..n are copied from the object's elements (func_08A5BAD8(to, *from)) unless destination and source coincide. The scratch
// vector goes to the virtual slot 0xCC of the object at this+0x24 (null: func_08A5BB7C(D_08CA47D4) first, then the slot is read off
// the null word too), is released, and the block goes through func_08B856B0(begin, end, sp) before func_08A5BC54 frees it.
void func_0899CB44(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x50u);
    SavedRegs saved(ctx);
    auto s = [&](unsigned n) -> u32 & { return ctx.gpr[16u + n]; };
    // $a1 is caller-saved but later calls read it as the callee left it: every call here keeps it in ctx.
    auto call = [&](u32 target, std::initializer_list<u32> arguments) {
        const GuestResult result = call_guest(rt, ctx, target, arguments, {});
        ctx.gpr[2] = result.v0;
        ctx.gpr[3] = result.v1;
        ctx.gpr[5] = result.a1;
        ctx.fpr[0] = result.f0;   // the next callee reads $f0 as this one left it
        return result.v0;
    };

    // lw v1, 0(a0); lw v0, 0x10C(v1); jalr v0, with s5 = a0 in the delay slot.
    s(5) = self;
    if (call(word(rt, word(rt, self) + 0x10Cu), {self}) == 0u) {
        ctx.gpr[2] = 1u;
        return;
    }
    if (word(rt, self + 0x24u) == 0u) {
        ctx.gpr[2] = 1u;
        return;
    }
    const u32 source = self + 0x28u;  // s7
    u32 object = word(rt, source);    // s0
    s(7) = source;
    s(0) = object;
    if (object == 0u) (void)call(0x08A5BB7Cu, {0x08CA483Cu});
    const s32 elements = words_between(word(rt, object + 0x18u), word(rt, object + 0x14u));
    const u32 count = static_cast<u32>(elements) + 1u;  // s3
    const u32 bytes = count << 2;                      // s2

    s(1) = frame.at(4u);
    s(4) = static_cast<u32>(elements);
    s(3) = count;
    s(2) = bytes;
    s(6) = frame.at(0xCu);
    put(rt, frame.at(0x14u), 0u);
    put(rt, frame.at(0x18u), 0u);
    put(rt, frame.at(0x1Cu), 0u);
    ctx.gpr[5] = 4u;  // addiu a1, zero, 4 (before the call's own a1 argument)
    const u32 block = call(0x08A5BC20u, {bytes, 4u});
    s(0) = block;
    put(rt, frame.at(0x1Cu), block + bytes);
    put(rt, frame.at(0x14u), block);
    put(rt, frame.at(0x18u), block);
    (void)call(0x08A76AA0u, {frame.at(4u)});
    (void)call(0x08B85AF4u, {block, count, frame.at(4u), frame.at(1u)});
    (void)call(0x08A5B9ECu, {frame.at(4u)});

    const u32 begin = word(rt, frame.at(0x14u));
    s(0) = begin;
    s(2) = bytes + begin;
    put(rt, frame.at(0x18u), begin + bytes);
    put(rt, frame.at(8u), word(rt, self + 0x1Cu));  // the delay slot of the next call
    ctx.gpr[5] = frame.at(8u);
    (void)call(0x08A76AACu, {frame.at(0xCu), frame.at(8u)});
    ctx.gpr[5] = word(rt, frame.at(0xCu));  // lw a1, 0xC(sp) in the delay slot of the beq
    if (begin != frame.at(0xCu)) (void)call(0x08A5BAD8u, {begin, word(rt, frame.at(0xCu))});
    (void)call(0x08A5B9ECu, {frame.at(0xCu)});

    if (elements != 0) {
        u32 index = 0u;
        u32 cursor = 4u;
        do {
            const u32 vector = word(rt, source);  // lw v1, 0(s7), reloaded every iteration
            const u32 to = word(rt, frame.at(0x14u)) + cursor;
            const u32 from = cursor - 4u + word(rt, vector + 0x14u);
            ++index;
            cursor += 4u;
            s(1) = index;
            s(0) = cursor;
            ctx.gpr[5] = from;
            if (to != from) (void)call(0x08A5BAD8u, {to, word(rt, from)});
        } while (index < static_cast<u32>(elements));
    }

    const u32 holder = frame.at(0x10u);
    s(1) = holder;
    (void)call(0x08A76AA0u, {holder});
    object = word(rt, self + 0x24u);
    s(0) = object;
    if (object == 0u) (void)call(0x08A5BB7Cu, {0x08CA47D4u});
    const u32 begin_now = word(rt, frame.at(0x14u));
    const u32 end_now = word(rt, frame.at(0x18u));
    (void)call(word(rt, word(rt, object) + 0xCCu),
               {object, holder, static_cast<u32>(words_between(end_now, begin_now)), begin_now});
    (void)call(0x08A5B9ECu, {holder});
    (void)call(0x08B856B0u, {word(rt, frame.at(0x14u)), word(rt, frame.at(0x18u)), frame.at(0u)});

    const u32 free_begin = word(rt, frame.at(0x14u));
    const u32 free_bytes = static_cast<u32>(words_between(word(rt, frame.at(0x1Cu)), free_begin)) << 2;
    if (free_begin != 0u) {
        ctx.gpr[5] = free_bytes;
        (void)call(0x08A5BC54u, {free_begin, free_bytes, 4u});
    }
    ctx.gpr[2] = 1u;
}

} // namespace
} // namespace new_batch_main_3873_s3
} // namespace gt::game

#define NEW3873(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3873_s3::name, gt::ReturnKind::kind)
NEW3873(0x0899CB44u, func_0899CB44, Word);
