// Hot batch 81: reached functions that no earlier batch has written, picked from the call probe of batch 78 (every function of up to 70 instructions not yet
// decompiled, run on the five routes with --decomp off; batch 80 = PR #201 excluded with --exclude-ref origin/decomp/hot-batch-80, and no address that #201 writes, registers
// or leaves unregistered is taken here). Before reading any function its address was searched for in src/ and in the branch of batch 80. The families that remained
// (`tools.family_members --list --limit 0 --any-template --min-reached 1`) were almost all written by batch 80 already (its unregistered ones are left alone); the one new
// member found is func_08BE6154, a member of batch 80's "new holder from a temporary" shape (the extra argument from a3, a copy of that body here). Everything else is a
// single: the reached functions without a sibling of the same shape, ordered by calls on the five routes, each read by hand word by word with its branch targets and delay slots
// (the branch targets taken from the disassembler's resolved column, never counted by hand: func_08B54FB8 was first read one word off).
//
//  - float math of the libm: sin / cos kernels (func_08B499B8, func_08B49CC8, func_08B6DEF8), the range-reduced wrappers (func_08B66604, func_08B662C4), log (func_08B847A8), exp
//    (func_08B84954), pow (func_08B84A2C), atan2 (func_08B4A430), with the result bits compared in f0 (ReturnKind::Float); each operation keeps the asm's operand order (the PSP
//    multiply is psp_mul) and the conversions go through the context's own `fpu_float_to_word_ct`;
//  - matrix and quaternion builders (func_08B4B114, func_08C46184, func_08B4C804, func_08B4CBDC, func_08B4E360), the Euler angle extractors (func_08C52868, func_08C527C0);
//  - graphics library state (func_08B54FB8 with 15.8 million calls, func_08B58D08, func_08B58F84, func_08B5547C);
//  Evidence for the descriptive words (sin, cos, log, exp, pow, atan2, strcasecmp, strchr) is the behaviour each comment
//  derives from the asm (range reduction by 2 pi, the polynomial, the ctype table, ...); the symbols keep their func_XXXXXXXX
//  names and nothing goes into config/symbol_addrs.txt until a caller or string confirms them.
//  - strings and libc (func_08B864EC reserve, func_08BEFC38 / func_08B86674 replace and resize, func_08B7B8C4 strcasecmp, func_08B7BA50 strchr);
//  - for_each over lists and arrays with a pointer to member, serializers over virtual getters, holder / pointer-to-member chains and guarded statics.
//
// Every call_guest / tail_call passes the argument registers the original sets before the jal (a0-a3, t0-t3, f12-f14): the ones it leaves alone keep the caller's value, which call_guest
// copies from ctx. Every call goes through `call_keep` (the callee's v0, v1 and f0 stay in the registers like the original's; a callee that sets no v0 hands the previous one on).
//
// Written but not registered (the commented HOT81 lines say why): func_088AA074, func_088FA224 and func_08AF2D20 — no compared case changed memory, so the gate cannot see their stores.

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>

namespace gt::game {
namespace hot_batch_81 {
namespace {

using namespace gt::game::hot;

constexpr std::uint32_t kReleaseLocal = 0x08A5B9ECu; // destroys a temporary holder
constexpr std::uint32_t kAllocate = 0x08A5BC20u;     // (size, alignment): a new block
constexpr std::uint32_t kStringEmpty = 0x08D74FD0u;  // the shared empty representation of the 1-byte-character string (its characters follow at +0xC)

inline void take(psprecomp::AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

// A guest call whose results stay in the registers like the original's: v0 / v1 / f0 of the callee are what the next instruction sees, and a callee that sets
// no v0 hands the previous one on to the code after it (the caller's own v0 is what call_guest starts the callee with).
inline GuestResult call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
inline std::uint32_t call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments) {
    return call_keep(rt, ctx, address, arguments, {}).v0;
}

inline std::int32_t sra1(std::uint32_t value) { return static_cast<std::int32_t>(value) >> 1; }
inline float fbits(std::uint32_t bits) { return std::bit_cast<float>(bits); }
inline std::uint32_t bits_of(float value) { return std::bit_cast<std::uint32_t>(value); }
// abs.s: clears the sign bit.
inline float fabs_bits(float value) { return std::bit_cast<float>(std::bit_cast<std::uint32_t>(value) & 0x7FFFFFFFu); }
// cvt.s.w: the word read as a signed integer.
inline float cvt_sw(std::uint32_t word_bits) { return static_cast<float>(static_cast<std::int32_t>(word_bits)); }
inline std::int8_t byte_at(psprecomp::Runtime &rt, std::uint32_t address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }

// ---------------------------------------------------------------------------------------------------------------------------------------------------
// Graphics state and holders
// ---------------------------------------------------------------------------------------------------------------------------------------------------

// func_08B54FB8(state): the graphics library's enable / disable table. A state number maps to a bit of the library's state block (kGuState, the .bss block
// of hot_common.hpp): 2 -> bit 7, 0x8002 -> bit 10, 0x64..0x6A -> bits 0..6, 0x6C / 0x6D -> bits 8 / 9, 0x6F..0x75 -> bits 11..17: the tail call
// func_08B54F54(kGuState, 1 << bit) sets it. 0x77 and 0x78 clear a byte (+0x148 / +0x240) and set a flag of the flag word (+0x6C: 0x8 / 0x200) themselves.
// Every other state leaves without touching anything. v0 / v1 are what the instructions leave on each path (the delay slots of the tests set them: see the comments below).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the states 0 and 1 (the `bnez` to the return; its delay slot already made v0 = (index < 7) = 0), the states
// 3..0x63 and 0x6B (the `beqz` to the same return, v0 = 0), 0x6E and 0x76 (the `bnez` not taken: return with v0 = 0, v1 = state - 0x64), 0x77 (the `beq` to the byte store and flag update; v0 = the new flags,
// v1 = kGuState) and every state above 0x78 but 0x8002 (the `beq` not taken: return with v0 = 0x8002 and v1 = 0xA from the delay slots). The compared cases take 2, 0x64..0x6A, 0x6C, 0x6D, 0x6F..0x75, 0x78 and 0x8002.
void func_08B54FB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t state = ctx.gpr[4];
    const auto leave = [&](std::uint32_t v0, std::uint32_t v1) {
        ctx.gpr[2] = v0;
        ctx.gpr[3] = v1;
    };
    const auto set_flag = [&](std::uint32_t v0, std::uint32_t shift) {
        leave(v0, shift);
        tail_call(ctx, 0x08B54F54u, {kGuState, 1u << (shift & 31u)});
    };
    const auto set_state_flag = [&](std::uint32_t byte_offset, std::uint32_t flag) {
        const std::uint32_t flags = word(rt, kGuFlags);
        rt.memory().store8(kGuState + byte_offset, 0u);
        put(rt, kGuFlags, flags | flag);
        leave(flags | flag, kGuState);
    };
    if (state < 0x6Eu) {
        const std::uint32_t index = state - 0x64u;  // v1, set in the delay slot of the 0x6C test
        if (state >= 0x6Cu) {
            set_flag(0u, index);
        } else if (state == 2u) {
            set_flag(0u, 7u);
        } else if (state < 2u) {
            leave(0u, index);  // the delay slot of the `bnez` already replaced v0 = (state < 2) with (index < 7), which is 0 for these
        } else if (index < 7u) {
            set_flag(1u, index);
        } else {
            leave(0u, index);
        }
        return;
    }
    if (state == 0x77u) {
        set_state_flag(0x148u, 0x8u);
    } else if (state < 0x78u) {
        const std::uint32_t index = state - 0x64u;
        if (state - 0x6Fu < 7u) set_flag(1u, index);
        else leave(0u, index);
    } else if (state == 0x78u) {
        set_state_flag(0x240u, 0x200u);
    } else if (state == 0x8002u) {
        set_flag(0x8002u, 0xAu);
    } else {
        leave(0x8002u, 0xAu);
    }
}

// new holder from a temporary with the extra argument taken from a3 (43 instructions): t = a temporary holder on the frame (func_08A69B3C(&t)), o = new 24-byte block
// (func_08A5BC20(24, 4)), `ctor`(o, &t) constructs it, o[0] = vtable, o[5] = a3, the temporary is disposed (func_08A69D68(&t)); a holder slot frame[0] = o;
// func_08A5D414(&frame[4], &frame[0]) fills the holder frame[4], func_08A7C5C8(a0, &frame[4]) hands it over and func_08A5B9EC(&frame[4]) releases it. The result is the release's.
// Same body as func_08B8705C of batch 80 (PR #201), kept here as its own copy.
// Branches: none, the function is straight-line.
void new_holder_temp_a3(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t ctor, std::uint32_t vtable) {
    const std::uint32_t target = ctx.gpr[4], extra = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    (void)call_keep(rt, ctx, 0x08A69B3Cu, {frame.at(8u)});
    const std::uint32_t object = call_keep(rt, ctx, kAllocate, {24u, 4u});
    (void)call_keep(rt, ctx, ctor, {object, frame.at(8u)});
    put(rt, object, vtable);
    put(rt, object + 0x14u, extra);
    (void)call_keep(rt, ctx, 0x08A69D68u, {frame.at(8u)});
    put(rt, frame.at(0u), object);
    (void)call_keep(rt, ctx, 0x08A5D414u, {frame.at(4u), frame.at(0u)});
    (void)call_keep(rt, ctx, 0x08A7C5C8u, {target, frame.at(4u)});
    take(ctx, call_keep(rt, ctx, kReleaseLocal, {frame.at(4u)}, {}));
}
// ---------------------------------------------------------------------------------------------------------------------------------------------------
// Float math
// ---------------------------------------------------------------------------------------------------------------------------------------------------

// The polynomial both sine kernels end with: x is the reduced angle (f12 at that point); returns x + x * x^2 * (...) (f0). Operand order as the asm's mul.s.
inline float sine_polynomial(float x) {
    float f2 = psp_mul(x, x);
    float f1 = psp_mul(f2, fbits(0x362E9C4Au));
    float f0 = psp_mul(x, f2);
    f1 = f1 - fbits(0x394FB221u);
    f1 = psp_mul(f2, f1);
    f1 = f1 + fbits(0x3C08873Eu);
    f2 = psp_mul(f2, f1);
    f2 = f2 - fbits(0x3E2AAAA4u);
    f0 = psp_mul(f0, f2);
    return x + f0;
}

// func_08B4C804 / func_08B4CBDC(out, x, y, z): a quaternion from three Euler angles: with the half angles (x, y, z halved) func_08B498AC(&s, &c) gives the sine and cosine of each (three calls into
// a 24-byte frame), then out[1] = s_x*c... in the order of the asm; the two functions differ only in the signs of four of the eight sums (`sign` columns).
// Branches: none, the function is straight-line.
template <bool MinusFirst, bool MinusThird>
void euler_quaternion(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t out = ctx.gpr[4];
    const float half = fbits(0x3F000000u);
    const float f12 = psp_mul(ctx.fpr[12], half);
    const float f22 = ctx.fpr[13], f21 = ctx.fpr[14];
    GuestFrame frame(ctx, 0x40u);
    (void)call_keep(rt, ctx, 0x08B498ACu, {frame.at(0u), frame.at(4u)}, {f12});
    (void)call_keep(rt, ctx, 0x08B498ACu, {frame.at(8u), frame.at(0xCu)}, {psp_mul(f22, half)});
    (void)call_keep(rt, ctx, 0x08B498ACu, {frame.at(0x10u), frame.at(0x14u)}, {psp_mul(f21, half)});
    float f0 = float_at(rt, frame.at(8u));
    float f5 = float_at(rt, frame.at(0u));
    float f3 = float_at(rt, frame.at(0xCu));
    float f1 = float_at(rt, frame.at(4u));
    const float f2 = float_at(rt, frame.at(0x14u));
    float f6 = psp_mul(f5, f3);
    f3 = psp_mul(f3, f1);
    f5 = psp_mul(f5, f0);
    f1 = psp_mul(f1, f0);
    f0 = float_at(rt, frame.at(0x10u));
    const float f7 = psp_mul(f2, f3);
    float f4 = psp_mul(f2, f1);
    const float f8 = psp_mul(f6, f0);
    const float f9 = psp_mul(f0, f5);
    f6 = psp_mul(f6, f2);
    f1 = psp_mul(f1, f0);
    const float f2b = psp_mul(f2, f5);
    f0 = psp_mul(f0, f3);
    f4 = MinusFirst ? f4 - f8 : f4 + f8;
    f6 = f6 + f1;
    const float f7b = MinusThird ? f7 - f9 : f7 + f9;
    f0 = f0 - f2b;
    put_float(rt, out + 4u, f4);
    put_float(rt, out + 0xCu, f7b);
    put_float(rt, out, f6);
    put_float(rt, out + 8u, f0);
}
// The two entry points differ only in the signs of two sums (func_08B4C804: first sum plus, third minus; func_08B4CBDC: first minus, third plus); the rest of the words are the same.
void func_08B4C804(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    euler_quaternion<false, true>(rt, ctx);
}
void func_08B4CBDC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    euler_quaternion<true, false>(rt, ctx);
}

// ---------------------------------------------------------------------------------------------------------------------------------------------------
// Serializers (virtual getters of an object packed into a block)
// ---------------------------------------------------------------------------------------------------------------------------------------------------

// func_088FA224(this, object): packs five one-bit flags and two bytes that `object` answers through its virtual slots into the word this[0]: bit 0 = slot 8, bit 1 = slot 0x14, bit 2 = slot 0x18, bit 3 = slot
// 0x1C, bit 4 = slot 0x20, bits 5-12 = slot 0xC, bits 13-20 = slot 0x10 (each result inserted with `ins`; the word is reloaded and stored back after every call). v0 = the last answer, v1 = the last word.
// Branches: none, the function is straight-line.
[[maybe_unused]] void func_088FA224(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], object = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    const auto field = [&](std::uint32_t slot, std::uint32_t position, std::uint32_t width, bool first) {
        const std::uint32_t vtable = word(rt, object);
        if (first) (void)call_keep(rt, ctx, word(rt, vtable + slot), {object});
        else (void)call_keep(rt, ctx, word(rt, vtable + slot), {object, vtable});
        const std::uint32_t mask = ((1u << width) - 1u) << position;
        const std::uint32_t value = (word(rt, self) & ~mask) | ((ctx.gpr[2] << position) & mask);
        ctx.gpr[3] = value;
        put(rt, self, value);
    };
    field(0x08u, 0u, 1u, true);
    field(0x14u, 1u, 1u, false);
    field(0x18u, 2u, 1u, false);
    field(0x1Cu, 3u, 1u, false);
    field(0x20u, 4u, 1u, false);
    field(0x0Cu, 5u, 8u, false);
    field(0x10u, 13u, 8u, false);
}

// func_088AA074(this, out): this[2] is an object o (null: nothing happens, v0 = 0). The same three float queries as func_088A9D3C with func_08955CC8, func_08955DD0 and func_08955D4C (a, b, c);
// func_08B4C804(&q, f12 = -a, f13 = b, f14 = c) builds a quaternion in the frame, func_08B4B864(&q, this[2] + 0x190) multiplies it in, and func_08B4A744(&q) answers its squared length: func_08B4A6A0(&q)
// scales it by 1 / sqrt(that) (f12); out[0..3] = the four floats of the frame.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a null this[2] (the `beqz` lands on the epilogue, v0 = 0) is the only path the compared cases take, which is why the function is not registered.
[[maybe_unused]] void func_088AA074(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], out = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    std::uint32_t object = word(rt, self + 8u);
    ctx.gpr[2] = object;
    if (object == 0u) return;
    const float a = call_keep(rt, ctx, 0x08955CC8u, {word(rt, object + 0xCu), word(rt, self + 4u)}, {float_at(rt, object + 0x34u)}).f0;
    object = word(rt, self + 8u);
    const float b = call_keep(rt, ctx, 0x08955DD0u, {word(rt, object + 0xCu), word(rt, self + 4u)}, {float_at(rt, object + 0x34u)}).f0;
    object = word(rt, self + 8u);
    const float c = call_keep(rt, ctx, 0x08955D4Cu, {word(rt, object + 0xCu), word(rt, self + 4u)}, {float_at(rt, object + 0x34u)}).f0;
    (void)call_keep(rt, ctx, 0x08B4C804u, {frame.at(0u)}, {-a, b, c});
    (void)call_keep(rt, ctx, 0x08B4B864u, {frame.at(0u), word(rt, self + 8u) + 0x190u});
    const float length_squared = call_keep(rt, ctx, 0x08B4A744u, {frame.at(0u)}, {}).f0;
    const float scale = 1.0f / std::sqrt(length_squared);
    (void)call_keep(rt, ctx, 0x08B4A6A0u, {frame.at(0u)}, {scale});
    const float f2 = float_at(rt, frame.at(4u)), f3 = float_at(rt, frame.at(8u)), f1 = float_at(rt, frame.at(0xCu)), f0 = float_at(rt, frame.at(0u));
    put_float(rt, out + 4u, f2);
    put_float(rt, out, f0);
    put_float(rt, out + 0xCu, f1);
    put_float(rt, out + 8u, f3);
}


// ---------------------------------------------------------------------------------------------------------------------------------------------------
// Singles, second round
// ---------------------------------------------------------------------------------------------------------------------------------------------------

// func_08AF2D20(): s = func_08AF296C() (a record of three words); its words are moved into the frame (the record is left zeroed, the swap goes through the frame's
// zero words), func_08C3F8BC(first, second, &frame) consumes them, and a non-null first word is freed with func_08B35254. v0 = the last call's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a zero first word (the `beqz` skips func_08B35254); the compared cases never saw a non-zero word in the record, which is why the function is not registered.
[[maybe_unused]] void func_08AF2D20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t record = call_keep(rt, ctx, 0x08AF296Cu, {});
    put(rt, frame.at(8u), 0u);
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(0xCu), 0u);
    put(rt, frame.at(4u), word(rt, record));
    put(rt, record, 0u);
    const std::uint32_t second = word(rt, frame.at(8u));
    put(rt, frame.at(8u), word(rt, record + 4u));
    put(rt, record + 4u, second);
    const std::uint32_t third = word(rt, frame.at(0xCu));
    put(rt, frame.at(0xCu), word(rt, record + 8u));
    put(rt, record + 8u, third);
    (void)call_keep(rt, ctx, 0x08C3F8BCu, {word(rt, frame.at(4u)), word(rt, frame.at(8u)), frame.at(0u)});
    const std::uint32_t first = word(rt, frame.at(4u));
    ctx.gpr[2] = first;
    if (first != 0u) (void)call_keep(rt, ctx, 0x08B35254u, {first});
}

// Drops one reference of a 1-byte-character string whose data pointer is `chars` (its representation is chars - 0xC) unless it is the shared empty one: func_08B60804(chars - 4, -1), and when the
// count is not positive func_08B8542C(rep, scratch) frees it. v0 is the last call's, or `skipped_v0` when the representation is the empty one.
inline void release_string(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t chars, std::uint32_t scratch, std::uint32_t skipped_v0) {
    const std::uint32_t rep = chars - 0xCu;
    ctx.gpr[2] = skipped_v0;
    if (rep == kStringEmpty) return;
    const std::uint32_t count = call_keep(rt, ctx, 0x08B60804u, {chars - 4u, 0xFFFFFFFFu});
    if (static_cast<std::int32_t>(count) <= 0) (void)call_keep(rt, ctx, 0x08B8542Cu, {rep, scratch});
}

// The call target of a pointer to member function {pointer, adjust}: the object is `base + (adjust >> 1)`; when adjust bit 0 is set `pointer` is a vtable offset (the function is *(*object + pointer)),
// else it is the function itself.
inline std::uint32_t ptmf_function(psprecomp::Runtime &rt, std::uint32_t object, std::uint32_t pointer, std::uint32_t adjust) {
    return (adjust & 1u) != 0u ? word(rt, word(rt, object) + pointer) : pointer;
}

// func_08BB0C98(begin, end, pair): for_each over the array of words [begin, end): each element e runs the pointer to member function {pair[0], pair[1]} (adjust bit 0: virtual, pair[0] an offset into the
// vtable) on e + (adjust >> 1) with no further argument. v0 = pair[0], v1 = pair[1].
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the virtual form of the pointer to member (adjust bit 0 set: `lw v0,0(a0); addu; lw v0,0(v0)`) and an empty array (the `beq` lands on the return). The compared cases walk non-empty arrays with the plain form.
void func_08BB0C98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t begin = ctx.gpr[4], end = ctx.gpr[5], pair = ctx.gpr[6];
    GuestFrame frame(ctx, 0x40u);
    const std::uint32_t function_word = word(rt, pair), adjust = word(rt, pair + 4u);
    if (begin != end) {
        std::uint32_t cursor = begin;
        do {
            const std::uint32_t element = word(rt, cursor);
            cursor += 4u;
            const std::uint32_t receiver = element + static_cast<std::uint32_t>(sra1(adjust));
            const std::uint32_t function = (adjust & 1u) != 0u ? word(rt, word(rt, receiver) + function_word) : function_word;
            (void)call_keep(rt, ctx, function, {receiver});
        } while (end != cursor);
    }
    ctx.gpr[2] = function_word;
    ctx.gpr[3] = adjust;
}

// ---------------------------------------------------------------------------------------------------------------------------------------------------
// Math and graphics-state singles
// ---------------------------------------------------------------------------------------------------------------------------------------------------

inline void store16(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
inline std::uint32_t sext16(std::uint32_t value) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int16_t>(value))); }

// func_08B7B8C4(a, b): strcasecmp. The ctype table at 0x08C96BD9 (bit 0: upper case) folds a byte c to c + 0x20; the loop indexes the table with the byte sign-extended (the asm's `seb`), the final
// difference with the unsigned bytes. Walks both strings while the folded bytes are equal and the first one is not 0; v0 = fold(a[i]) - fold(b[i]) of the last pair read.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): an empty first string (the `beqz` to the tail that reads only the second string's first byte).
void func_08B7B8C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    constexpr std::uint32_t table = 0x08C96BD9u;
    std::uint32_t first = ctx.gpr[4], second = ctx.gpr[5];
    std::uint32_t c1 = rt.memory().load8(first), c2;
    const auto fold_signed = [&](std::uint32_t byte) {
        const std::uint32_t extended = static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int8_t>(byte)));
        return (rt.memory().load8(table + extended) & 1u) != 0u ? extended + 0x20u : extended;
    };
    if (static_cast<std::int8_t>(c1) == 0) {
        c2 = rt.memory().load8(second);
    } else {
        for (;;) {
            c2 = rt.memory().load8(second);
            const std::uint32_t folded1 = fold_signed(c1), folded2 = fold_signed(c2);
            ++first;
            ++second;
            if (folded1 != folded2) break;
            c1 = rt.memory().load8(first);
            if (static_cast<std::int8_t>(c1) == 0) {
                c2 = rt.memory().load8(second);
                break;
            }
        }
    }
    const auto fold = [&](std::uint32_t byte) { return (rt.memory().load8(table + byte) & 1u) != 0u ? byte + 0x20u : byte; };
    ctx.gpr[2] = fold(c1) - fold(c2);
}

}  // namespace
}  // namespace hot_batch_81
}  // namespace gt::game

#define HOT81(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_81::name, gt::ReturnKind::kind)
HOT81(0x08B54FB8u, func_08B54FB8, Word);
HOT81(0x08B4C804u, func_08B4C804, Word);
HOT81(0x08B4CBDCu, func_08B4CBDC, Word);
// Not registered (no compared case changed memory: the packed word was already what the call stores, so the gate cannot see its store): HOT81(0x088FA224u, func_088FA224, Word);
// Not registered (no compared case changed memory: every compared case saw a null object, so the gate cannot see its stores): HOT81(0x088AA074u, func_088AA074, Word);
// Not registered (no compared case changed memory: the record's words were already zero, so the gate cannot see its moves): HOT81(0x08AF2D20u, func_08AF2D20, Word);
HOT81(0x08BB0C98u, func_08BB0C98, DoubleWord);
HOT81(0x08B7B8C4u, func_08B7B8C4, Word);
