// Main-session batch 449: functions that earlier drafts mismatched (the gate's fix note) or that were skipped twice as
// too hard, written by hand as structured C from `tools.disasm`. Draft only: Claude runs the gate.
//
// Conventions as in new_batch_3 / hot_batch_102: `G[n]` appears only at the call boundary (`ctx.gpr[n]` for the
// decompiled frame, `call`/`call_indirect` for guest calls); every argument register a callee reads is passed; a
// `jal`'s delay slot runs BEFORE the callee (read here as "before the call"); v0 is left as the asm leaves it on every
// exit; the frames the callees read are reproduced (`GuestFrame`, size = the original's `addiu sp, sp, -N`).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_449 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
void put8(Runtime &rt, u32 a, u32 v) { rt.memory().store8(a, static_cast<std::uint8_t>(v)); }

// The callee-saved registers the originals save in their prologue and restore before returning.
struct Saved {
    AllegrexContext &ctx;
    u32 saved[7];
    explicit Saved(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0; i < 7u; ++i) saved[i] = c.gpr[16u + i];
    }
    ~Saved() {
        for (unsigned i = 0; i < 7u; ++i) ctx.gpr[16u + i] = saved[i];
    }
};

// Byte-reversed word (`wsbw`): these linker tables hold big-endian values.
u32 swapped(u32 value) { return __builtin_bswap32(value); }

// The `addiu v1, s2, -1; srl v0, v1, 31; addu v0, v0, v1; sra v0, v0, 1` sequence: (value - 1) / 2, truncating toward
// zero, in 32-bit wrapping arithmetic.
s32 halve_parent(s32 hole) {
    const u32 shifted = static_cast<u32>(hole) - 1u;
    const u32 sum = shifted + (shifted >> 31);
    return static_cast<s32>(sum) >> 1;
}

// One byte at +7 of an object with `bit` set, the value left in v0 (the selector table's byte group).
void set_flag_byte(Runtime &rt, AllegrexContext &ctx, u32 object, u32 bit) {
    const u32 byte = rt.memory().load8(object + 7u) | bit;
    put8(rt, object + 7u, byte);
    ctx.gpr[2] = byte;
}
// One word of an object with `bit` set, the value left in v0 (the selector table's +0x20 / +0x24 / +0x28 groups).
void set_flag_word(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, u32 bit) {
    const u32 value = word(rt, object + offset) | bit;
    put(rt, object + offset, value);
    ctx.gpr[2] = value;
}

// --- 0x0892AB78 ---
// a0 = an object, a1 = a selector 0..0x2C, a2 = a gate word. With a2 == 0 nothing happens (v0 keeps the caller's
// value); a selector of 0x2D or more returns 0. Otherwise the jump table at 0x08C8A8E0 dispatches to one setter of
// the object's flags (the selector values below are its indices): the byte groups at +0..+7, the halfwords at
// +4..+0xE, the words at +0x20, +0x24, +0x28 and the bit set at +0x38 selected by the selector itself (0x25..0x2C).
// Every setter leaves the value it wrote in v0 (the byte setters store it too); the entries whose table target is the
// bare `jr ra` leave v0 = 1 (the `sltiu a1, 0x2D` above).

// --- 0x08890068 ---
// a0 = the address of the word that holds the module header address: takes the load delta (the header's address minus its byte-swapped
// link address at +4) and adds it to every byte-swapped pointer the header and its three record tables hold, then
// records the header's own address at +4. Returns 1 when there was work (a non-zero delta) and 0 when the module sits
// where it was linked. The three tables: 0x20-byte records at +0xDC (count +0xD8; four pointers at +4/+8/+0xC and a
// pointer at +0x14 whose 0x10-byte entries +0/+4 are relocated, count +0x10), 0x20-byte records at +0xEC (count
// +0xE8, pointer at +8) and 0x10-byte records at +0xF4 (count +0xF0, pointer at +8).

// --- 0x08C16480 ---
// A heap's sift-up over 44-byte records (two words, eight floats, one word): a0 = the array, a1 = the hole index,
// a2 = the top index, a3 = the record to place, t0 = the context 0x08A15D54 compares with. While the hole is below
// the top and the comparator accepts the hole's parent, the parent is copied into the hole and the hole moves up;
// the record is then copied into the final hole. Signed comparisons, and the parent is (hole - 1) / 2 truncating
// toward zero, as the asm's sign-corrected shift is. v0 = the word at +0x28 of the placed record (the last word the
// copy leaves loaded).
void func_08C16480(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const s32 top = static_cast<s32>(ctx.gpr[6]);
    const u32 value = ctx.gpr[7];
    const u32 comparator = ctx.gpr[8];
    s32 hole = static_cast<s32>(ctx.gpr[5]);
    Saved saved(ctx);
    constexpr u32 kRecordBytes = 44u;  // 0x2C: two words, eight floats, one word (see the copy pattern)
    const auto record_at = [first](s32 index) { return first + static_cast<u32>(index) * kRecordBytes; };
    const auto record_copy = [&rt](u32 destination, u32 source) {
        for (u32 offset = 0u; offset != kRecordBytes; offset += 4u)
            put(rt, destination + offset, word(rt, source + offset));
    };
    s32 parent = halve_parent(hole);
    if (top < hole) {
        for (;;) {
            if (call(rt, ctx, 0x08A15D54u, {comparator, record_at(parent), value}) == 0u) break;
            record_copy(record_at(hole), record_at(parent));
            hole = parent;
            if (!(top < hole)) break;
            parent = halve_parent(hole);
        }
    }
    record_copy(record_at(hole), value);
    ctx.gpr[2] = word(rt, value + 0x28u);
}

// --- 0x0895F194 ---
// a0 = an object whose word at +8 is a track state, a1 = a segment index, a2 = a three-float output, a3 = a
// one-float output (the blend weight). The state holds a frame count at +0x678, a byte at +0x679, the current frame
// at +0x67A and 12-byte records from +0x610. Four shapes, by the state's frame byte (0x14 = a full lap) and the index:
//  - frame == 0x14: the record at (count - index), wrapping by 5, gives the output's three floats and a3 = 1/3;
//    f0 = (4 - index) * 20 / 80.
//  - frame != 0x14 and index == 0: 0x0895F174(a0, a2) fills the output and a3 = (0x14 - frame) / 60; f0 = 1.
//  - frame != 0x14, 1 <= index <= 4: the record at (count - index + 1), wrapping by 6, and f0 = ((4 - index) * 20 +
//    frame) / 80. a3 = 1/3.
//  - frame != 0x14, index >= 5: the output is the blend of the records (count - index + 2, wrapping by 7) and at the
//    byte +0x679 with weight frame / 20, a3 = frame / 60 and f0 = 0.
// f0 is compared (ReturnKind::Float).
void func_0895F194(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const s32 index = static_cast<s32>(ctx.gpr[5]);
    const u32 out = ctx.gpr[6];
    const u32 weight_out = ctx.gpr[7];
    const u32 state = word(rt, object + 8u);
    const u32 frame = rt.memory().load8(state + 0x67Au);
    const u32 count = rt.memory().load8(state + 0x678u);
    const auto record_at = [state](s32 slot) { return state + 0x610u + static_cast<u32>(slot) * 12u; };
    const float kThird = std::bit_cast<float>(0x3EAAAAABu);  // `lui 0x3EAA` / `ori 0xAAAB`: one third
    const s32 difference = static_cast<s32>(count - static_cast<u32>(index));
    if (frame == 0x14u) {
        const s32 slot = difference < 0 ? difference + 5 : difference;
        const u32 record = record_at(slot);
        put_float(rt, out, float_at(rt, record + 8u));
        put_float(rt, out + 4u, float_at(rt, record + 0xCu));
        put_float(rt, out + 8u, float_at(rt, record + 0x10u));
        put_float(rt, weight_out, kThird);
        const u32 scaled = (4u - static_cast<u32>(index)) * 20u;
        ctx.fpr[0] = static_cast<float>(static_cast<s32>(scaled)) / 80.0f;
        return;
    }
    if (index == 0) {
        call(rt, ctx, 0x0895F174u, {object, out});
        ctx.fpr[0] = static_cast<float>(0x14 - static_cast<s32>(frame)) / 60.0f;
        put_float(rt, weight_out, ctx.fpr[0]);
        ctx.fpr[0] = 1.0f;  // the asm's f4 = 80.0 over 80.0
        return;
    }
    if (index < 5) {
        const s32 candidate = difference + 1;
        const s32 slot = candidate < 0 ? difference + 6 : candidate;
        const u32 record = record_at(slot);
        put_float(rt, out, float_at(rt, record + 8u));
        put_float(rt, out + 4u, float_at(rt, record + 0xCu));
        put_float(rt, out + 8u, float_at(rt, record + 0x10u));
        put_float(rt, weight_out, kThird);
        const u32 blend = (4u - static_cast<u32>(index)) * 20u + frame;
        ctx.fpr[0] = static_cast<float>(static_cast<s32>(blend)) / 80.0f;
        return;
    }
    // index >= 5: interpolate towards the record at the byte +0x679.
    const u32 weight = rt.memory().load8(state + 0x679u);
    const s32 candidate = difference + 2;
    const s32 slot = candidate < 0 ? difference + 7 : candidate;
    const u32 from = record_at(slot);
    const u32 to = record_at(static_cast<s32>(weight));
    const float t = static_cast<float>(frame) / 20.0f;
    const float first = float_at(rt, from + 8u) + psp_mul(t, float_at(rt, to + 8u) - float_at(rt, from + 8u));
    put_float(rt, out, first);
    const float second = float_at(rt, from + 0xCu) + psp_mul(t, float_at(rt, to + 0xCu) - float_at(rt, from + 0xCu));
    put_float(rt, out + 4u, second);
    const float third = float_at(rt, from + 0x10u) + psp_mul(t, float_at(rt, to + 0x10u) - float_at(rt, from + 0x10u));
    put_float(rt, out + 8u, third);
    put_float(rt, weight_out, static_cast<float>(static_cast<s32>(frame)) / 60.0f);
    ctx.fpr[0] = 0.0f;  // the asm's f4 = 0 over 80.0
}

// --- 0x08C7125C ---
// a0 = an object, a2 and a3 = two more arguments for a virtual call: 0x08C70314 fills a temporary at sp+0x20 (its
// byte says whether the object still needs work, its word +4 is the object back). Through the sub-object (a0 +
// word(vtable - 0xC)) the function asks the holder at sub+0x80 through vtable slot 0x14 (slot 0x18 when the
// sub-object's flag word masked with 0x4A is 0x40 or 0x08), handing it the temporary, the sub-object, its selector
// byte from +0x74 and a2/a3; a non-zero low byte of v1 sets bit 0 of the sub-object's word +0x14 through 0x08C54CFC.
// When the sub-object's +0x74 selector byte is not latched yet it is fetched with 0x08C5477C and +0x75 is set.
// The tail: the +0xC word masked with 0x2000 goes through 0x08B62318, and when that answers 0 the object at +0x78 is
// asked through its vtable slot 0x18; an answer of -1 sets the sub-object's +0x14 bit 0 too. v0 = a0.
// A null holder is the original's `throw` path (0x08B5A9FC never returns) and is a tail call.

} // namespace
} // namespace new_batch_main_449
} // namespace gt::game

#define MAIN449(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_449::name, gt::ReturnKind::kind)
MAIN449(0x0895F194u, func_0895F194, Float);
MAIN449(0x08C16480u, func_08C16480, Word);
