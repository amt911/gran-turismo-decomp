// New batch (main session 695): functions the extra seeds made emittable, written as structured C from `tools.disasm`.
// Draft only: the differential gate decides which of them land. Every body keeps the original's exits (`v0` on each
// path), the call order, and the memory it writes; arguments go in a0-a3 / t0-t3, float arguments in f12-f15.
#include "gt/fpu.hpp"
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_695 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u8 = std::uint8_t;

// A guest call; afterwards `v0`, `v1`, `f0` and `a1` hold what the callee left, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    ctx.gpr[5] = result.a1;
    return result.v0;
}
// The same with float arguments ($f12, $f13, ...).
u32 call_f(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
           std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    ctx.gpr[5] = result.a1;
    return result.v0;
}
// `lw v0, slot(v); jalr v0`: the callee starts with v0 = its own address.
u32 call_target(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    ctx.gpr[5] = result.a1;
    return result.v0;
}
// `lw v0, 0(a0); lw v1, slot(v0); jalr v1`: v0 still holds the vtable word when the callee starts.
u32 call_keeping_v0(Runtime &rt, AllegrexContext &ctx, u32 v0, u32 target,
                    std::initializer_list<u32> arguments) {
    ctx.gpr[2] = v0;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    ctx.gpr[5] = result.a1;
    return result.v0;
}

// Callee-saved registers a body keeps its arguments in and puts back.
struct SavedS0 {
    AllegrexContext &ctx;
    u32 value;
    explicit SavedS0(AllegrexContext &c) : ctx(c), value(c.gpr[16]) {}
    ~SavedS0() { ctx.gpr[16] = value; }
};
struct SavedS1 {
    AllegrexContext &ctx;
    u32 value;
    explicit SavedS1(AllegrexContext &c) : ctx(c), value(c.gpr[17]) {}
    ~SavedS1() { ctx.gpr[17] = value; }
};
struct SavedS2 {
    AllegrexContext &ctx;
    u32 value;
    explicit SavedS2(AllegrexContext &c) : ctx(c), value(c.gpr[18]) {}
    ~SavedS2() { ctx.gpr[18] = value; }
};
struct SavedS3 {
    AllegrexContext &ctx;
    u32 value;
    explicit SavedS3(AllegrexContext &c) : ctx(c), value(c.gpr[19]) {}
    ~SavedS3() { ctx.gpr[19] = value; }
};
struct SavedS4 {
    AllegrexContext &ctx;
    u32 value;
    explicit SavedS4(AllegrexContext &c) : ctx(c), value(c.gpr[20]) {}
    ~SavedS4() { ctx.gpr[20] = value; }
};
struct SavedS5 {
    AllegrexContext &ctx;
    u32 value;
    explicit SavedS5(AllegrexContext &c) : ctx(c), value(c.gpr[21]) {}
    ~SavedS5() { ctx.gpr[21] = value; }
};
struct SavedS6 {
    AllegrexContext &ctx;
    u32 value;
    explicit SavedS6(AllegrexContext &c) : ctx(c), value(c.gpr[22]) {}
    ~SavedS6() { ctx.gpr[22] = value; }
};
struct SavedS7 {
    AllegrexContext &ctx;
    u32 value;
    explicit SavedS7(AllegrexContext &c) : ctx(c), value(c.gpr[23]) {}
    ~SavedS7() { ctx.gpr[23] = value; }
};
struct SavedFp {
    AllegrexContext &ctx;
    u32 value;
    explicit SavedFp(AllegrexContext &c) : ctx(c), value(c.gpr[30]) {}
    ~SavedFp() { ctx.gpr[30] = value; }
};
struct SavedF20 {
    AllegrexContext &ctx;
    u32 bits;
    explicit SavedF20(AllegrexContext &c) : ctx(c), bits(c.fpr_bits(20)) {}
    ~SavedF20() { ctx.set_fpr_bits(20, bits); }
};

s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }

// `trunc.w.s` toward zero. The routine only reaches it with values it means (a ratio times 255); an out-of-range
// or NaN operand, which the hardware leaves undefined, answers 0 here.
u32 trunc_to_word(float value) {
    if (!(value >= -2147483648.0f && value < 2147483648.0f)) return 0u;
    return static_cast<u32>(gt::trunc_word(value));
}
// The `div`/`mfhi` remainder of the vertex loop; a zero divisor would have trapped on the PSP.
s32 signed_remainder(s32 value, s32 divisor) {
    if (divisor == 0) return value;
    return value % divisor;
}

// The PSP's `ll`/`sc` refcount decrement: one word, minus one, always stored here (a real `sc` retries until it
// stores). The old count comes back.
u32 refcount_decrement(Runtime &rt, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    return old;
}
// `lw v0, slot(vtable); jalr v0` on a refcounted object (v0/v1/f0 are the callee's afterwards).
void virtual_call(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    call_target(rt, ctx, word(rt, word(rt, object) + slot), arguments);
}
// Release of one intrusive reference: -1 at +4; on the last one the virtual destructor at +8 runs, then -1 at +8;
// on that last one the deallocator at +0xC runs. The vtable word is re-read before each virtual call, as the
// original's `lw v1, 0(s0)` does (the destructor may replace it).
void release_object(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) return;
    if (refcount_decrement(rt, object + 4u) != 1u) return;
    virtual_call(rt, ctx, object, 8u, {object});
    if (refcount_decrement(rt, object + 8u) != 1u) return;
    virtual_call(rt, ctx, object, 0xCu, {object});
}
// The same release for an object whose +4 count is not touched: only +8, and the deallocator at +0xC.
void release_object_second_count(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) return;
    if (refcount_decrement(rt, object + 8u) != 1u) return;
    virtual_call(rt, ctx, object, 0xCu, {object});
}

// ---- 0x0888504C ----
// ---- 0x088C7D50 ----
// a0 = the mesh state, a1 = an object handed to 0x08AF26F0 untouched, f12 = a ratio. f12 * 255 becomes the alpha
// byte of two colour words at sp + 0x10 / sp + 0x14 (0xFFFF5E20 / 0xFFFFFFFF once the byte no longer fits); then
// each of the state's +0xACC vertices, 0xC bytes each from the list at +0x254, is turned into the scratch block at
// sp by 0x088C7920, 0x08B5A7F0 writes three floats into it, and a 0x10-byte record (a colour word, then those
// floats) goes to the buffer 0x08B56A00 returned. The colour flips for the first vertex of every fourth level: the
// counter at +0xAC4 gives the level width (0x00FFFFFF for its last column every other time). v0 = the last
// graphics-library call's result.
void func_088C7D50(Runtime &rt, AllegrexContext &ctx) {
    const u32 state = ctx.gpr[4];
    const u32 passed = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    const u32 fourth = ctx.gpr[7];
    const float ratio = ctx.fpr[12];
    SavedS0 saved0(ctx);
    SavedS1 saved1(ctx);
    SavedS2 saved2(ctx);
    SavedS3 saved3(ctx);
    SavedS4 saved4(ctx);
    SavedS5 saved5(ctx);
    SavedS6 saved6(ctx);
    SavedS7 saved7(ctx);
    SavedFp saved_fp(ctx);
    SavedF20 saved_f20(ctx);
    GuestFrame frame(ctx, 0x60u);
    const u32 sp = frame.at(0u);
    ctx.gpr[23] = state;  // s7
    call(rt, ctx, 0x08AF26F0u, {passed, passed, third, fourth});
    const float two_to_31 = std::bit_cast<float>(0x4F000000u);
    const float scaled = psp_mul(ratio, 255.0f);
    u32 alpha = trunc_to_word(scaled);
    if (two_to_31 <= scaled) alpha = trunc_to_word(scaled - two_to_31) | 0x80000000u;
    if (alpha < 0x100u) {
        put(rt, sp + 0x14u, (alpha << 24) | 0x00FFFFFFu);
        put(rt, sp + 0x10u, (alpha << 24) | 0x00FF5E20u);
    } else {
        put(rt, sp + 0x10u, 0xFFFF5E20u);
        put(rt, sp + 0x14u, 0xFFFFFFFFu);
    }
    const u32 count = word(rt, state + 0xACCu);
    put(rt, sp + 0x18u, call(rt, ctx, 0x08B550E0u, {count << 4}));
    call(rt, ctx, 0x08B56A00u, {0u});
    u32 cursor = word(rt, sp + 0x18u);
    if (static_cast<s32>(count) > 0) {
        u32 column = 0u;
        u32 alternate = 0u;
        u32 entry = state + 0x254u;
        for (u32 vertex = 0; vertex != count; ++vertex) {
            const u32 stride = word(rt, state + 0xAC4u);
            u32 colour = word(rt, sp + 0x10u);
            if ((alternate & 1u) == 0u) colour = word(rt, sp + 0x14u);
            const s32 remainder = signed_remainder(static_cast<s32>(column), static_cast<s32>(stride + 2u));
            const bool highlight = remainder == static_cast<s32>(stride + 1u);
            if (highlight) colour = 0x00FFFFFFu;
            const u32 record = entry;
            entry += 0xCu;
            call(rt, ctx, 0x088C7920u, {record, sp});
            call(rt, ctx, 0x08B5A7F0u, {sp, sp});
            put(rt, cursor, colour);
            put(rt, cursor + 4u, word(rt, sp));
            put(rt, cursor + 8u, word(rt, sp + 4u));
            put(rt, cursor + 0xCu, word(rt, sp + 8u));
            cursor += 0x10u;
            if (vertex % 4u == 3u) {
                if (!highlight) alternate += 1u;
                column += 1u;
            }
        }
    }
    call(rt, ctx, 0x08B569A0u, {});
    call(rt, ctx, 0x08B56510u, {});
    call(rt, ctx, 0x08B555F8u, {word(rt, sp + 0x18u)});
    call(rt, ctx, 0x08B556A0u, {0u, 0u, 0x103u, 0u, 3u, 0u});
    call(rt, ctx, 0x08B55588u, {4u, count});
    call(rt, ctx, 0x08B56940u, {});
}

// ---- 0x08924690 ----
// ---- 0x08A6A6F0 ----
// Appends one character to the copy-on-write string `out` (the library's push_back): the buffer is cloned first
// when it is too small (`capacity` at -8 of the data) or shared (`refcount` at -4 being positive), the byte goes at
// the current length (at -0xC), the length becomes length + 1, the refcount drops to 0 and the terminator follows.
void append_character(Runtime &rt, AllegrexContext &ctx, u32 out, u32 character) {
    u32 data = word(rt, out);
    u32 length = word(rt, data - 0xCu);
    const u32 needed = length + 1u;
    if (word(rt, data - 8u) < needed || static_cast<s32>(word(rt, data - 4u)) > 0) {
        call(rt, ctx, 0x08B864ECu, {out, needed});
        data = word(rt, out);
        length = word(rt, data - 0xCu);
    }
    rt.memory().store8(data + length, static_cast<u8>(character));
    const u32 base = word(rt, out);
    put(rt, base - 4u, 0u);
    put(rt, base - 0xCu, needed);
    rt.memory().store8(base + needed, 0u);
}

// ---- 0x08A6A6F0 (continued) ----
// a0 = the string being built, a1 = an object whose slot 0xC hands out the source text. Every byte of the source is
// appended: the control bytes 7..0xD as their two-character escapes (0x08CB04D0 + 4 * (byte - 7)), the printable
// ASCII range as itself, and anything else formatted by 0x08B3767C into the frame then appended. A closing
// 0x08CB04CC (two bytes, count 1) ends the work, the object at sp + 4 is released, and v0 = the string.
void func_08A6A6F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    SavedS0 saved0(ctx);
    SavedS1 saved1(ctx);
    SavedS2 saved2(ctx);
    SavedS3 saved3(ctx);
    SavedS4 saved4(ctx);
    GuestFrame frame(ctx, 0x40u);
    ctx.gpr[17] = out;  // s1
    ctx.gpr[20] = 0x08CB04CCu;  // s4, the closing two-character string
    call_target(rt, ctx, word(rt, word(rt, source) + 0xCu), {frame.at(4u)});
    const u32 text = word(rt, frame.at(4u));  // s2
    call(rt, ctx, 0x08B85EB8u, {out, 0x08CB04CCu, frame.at(1u)});
    u32 cursor = text;
    u32 byte = rt.memory().load8(cursor);
    while (byte != 0u) {
        const s32 character = static_cast<std::int8_t>(byte);
        const u32 escaped = static_cast<u32>(character - 7);
        if (escaped < 7u) {
            call(rt, ctx, 0x08BEED1Cu, {out, 0x08CB04D0u + 4u * escaped, 2u});
        } else if (static_cast<u32>(character - 0x20) < 0x5Fu) {
            append_character(rt, ctx, out, static_cast<u32>(character));
        } else {
            call(rt, ctx, 0x08B3767Cu, {frame.at(8u), 0xAu, 0x08CB04ECu});
            const u32 length = call(rt, ctx, 0x08B35F60u, {frame.at(8u)});
            call(rt, ctx, 0x08BEED1Cu, {out, frame.at(8u), length});
        }
        ++cursor;
        byte = rt.memory().load8(cursor);
    }
    call(rt, ctx, 0x08BEED1Cu, {out, 0x08CB04CCu, 1u});
    // The source object's release: its shared block is below the 0x08D74FD0 sentinel here, so the reference count
    // at -4 decides whether 0x08B8542C deallocates it.
    const u32 object = word(rt, frame.at(4u));
    const u32 block = object - 0xCu;
    if (block != 0x08D74FD0u) {
        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {object - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B8542Cu, {block, frame.at(0u)});
        }
    }
    ctx.gpr[2] = out;
}

// ---- 0x0886DB78 ----
// ---- 0x08BC12AC ----
// Class destructor: five refcounted members (0xA0, 0x98, 0x8C, 0x84, then 0x2C) released in that order, the vtable
// moving to the base's between the fourth and the fifth, and a sixth member (0x24) released on its +8 count only.
// v0 ends as the final vtable.
void func_08BC12AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedS0 saved0(ctx);
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[16] = self;  // s0
    put(rt, self, 0x08CC5200u);
    release_object(rt, ctx, word(rt, self + 0xA0u));
    release_object(rt, ctx, word(rt, self + 0x98u));
    release_object(rt, ctx, word(rt, self + 0x8Cu));
    release_object(rt, ctx, word(rt, self + 0x84u));
    put(rt, self, 0x08CC5220u);
    release_object(rt, ctx, word(rt, self + 0x2Cu));
    release_object_second_count(rt, ctx, word(rt, self + 0x24u));
    put(rt, self, 0x08CC3000u);
    ctx.gpr[2] = 0x08CC3000u;
}

// ---- 0x089F1850 ----
// One-time registration (a0 == 1 and a1 == 0xFFFF): two registry calls, then ten 0x08C0B44C(descriptor, name,
// {word, word}, this) rows in order; v0 ends as the last row's result. The early exits keep the asm's v0: 1 for
// a0 != 1, 0xFFFF for a1 != 0xFFFF.
void func_089F1850(Runtime &rt, AllegrexContext &ctx) {
    if (ctx.gpr[4] != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    if (ctx.gpr[5] != 0xFFFFu) {
        ctx.gpr[2] = 0xFFFFu;
        return;
    }
    GuestFrame frame(ctx, 0x60u);
    call(rt, ctx, 0x08A92114u, {0x08CF58D8u, 0x08CA808Cu, 0x280u, 0x089F16F4u, 0x089F4500u, 0x089F1718u});
    call(rt, ctx, 0x0897D534u, {0x08CF58C8u, 0x08CA808Cu, 0x089F46C4u, 0x089F4680u});
    struct Row {
        u32 pair;
        u32 descriptor;
        u32 name;
        u32 stack_offset;
    };
    static constexpr Row rows[] = {
        {0x08C8D944u, 0x08CF5984u, 0x08CA809Cu, 0x48u}, {0x08C8D93Cu, 0x08CF5974u, 0x08CA80ACu, 0x40u},
        {0x08C8D934u, 0x08CF5964u, 0x08CA80BCu, 0x38u}, {0x08C8D92Cu, 0x08CF5954u, 0x08CA80CCu, 0x30u},
        {0x08C8D924u, 0x08CF5944u, 0x08CA80DCu, 0x28u}, {0x08C8D91Cu, 0x08CF5934u, 0x08CA80ECu, 0x20u},
        {0x08C8D914u, 0x08CF5924u, 0x08CA80FCu, 0x18u}, {0x08C8D90Cu, 0x08CF5914u, 0x08CA810Cu, 0x10u},
        {0x08C8D904u, 0x08CF5904u, 0x08CA811Cu, 0x8u},  {0x08C8D8FCu, 0x08CF58F4u, 0x08CA8128u, 0x0u},
    };
    for (const Row &row : rows) {
        const u32 first = word(rt, row.pair);
        const u32 second = word(rt, row.pair + 4u);
        put(rt, frame.at(row.stack_offset), first);
        put(rt, frame.at(row.stack_offset + 4u), second);
        call(rt, ctx, 0x08C0B44Cu, {row.descriptor, row.name, frame.at(row.stack_offset), 0x08CF58C8u});
    }
}

} // namespace
} // namespace new_batch_main_695
} // namespace gt::game

#define NEW695(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_695::name, gt::ReturnKind::kind)
NEW695(0x088C7D50u, func_088C7D50, Word);
NEW695(0x08A6A6F0u, func_08A6A6F0, Word);
NEW695(0x08BC12ACu, func_08BC12AC, Word);
NEW695(0x089F1850u, func_089F1850, Word);
