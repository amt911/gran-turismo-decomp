// New batch (main session, 985): functions drafted from tools.disasm as structured C, hand-written, unverified until the
// gate runs. Every exit path leaves v0 as the asm does; delay slots are read as "before the branch / call".
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_985 {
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
u32 call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
               std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.v0;
}
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }
void put_half(Runtime &rt, u32 a, u32 value) { rt.memory().store16(a, static_cast<std::uint16_t>(value)); }
void put_byte(Runtime &rt, u32 a, u32 value) { rt.memory().store8(a, static_cast<std::uint8_t>(value)); }
// `srav`: the arithmetic shift the Allegrex does.
u32 arithmetic_shift(u32 value, u32 amount) {
    return static_cast<u32>(static_cast<s32>(value) >> (amount & 31u));
}
// `mult` / `mflo`: the low word of the signed 32 x 32 product.
u32 mult_low(u32 a, u32 b) {
    return static_cast<u32>(static_cast<std::int64_t>(static_cast<s32>(a)) *
                            static_cast<std::int64_t>(static_cast<s32>(b)));
}

// `wsbw` / the platform's byte swap of a word.
u32 bswap32(u32 value) { return __builtin_bswap32(value); }

// 0x08AE8FAC (a0 = an object, f12 = a scale): for the object at +0x1C (when its word +8 is not negative), walks the
// chain through the vtable word at +4 while 0x08AE8EAC's answer has bit 0x10 clear, and for an answer with bit 0 set
// merges the flag bits into the word at +0xC of the outer object, then runs six calls with the sub-object at +0x5C and
// the halfword pair at +0xA8, choosing between the "update" and the "clear" half by the bits of +0x98 and +0x9C at the
// signed byte +0xB. v0 = the word at +0x9C of the outer object when the chain is empty, else the last branch's value.

// 0x08B6E52C (a0/a1 = the low/high words of a value): the exponent field in a1's bits 20..30 picks the path: below
// 0x3FF it clears a1's bit 31 and folds the words through 0x08B71328 / 0x08B712B0 with a per-sign 64-bit constant
// from 0x08C966A0; in range it masks a1 and the result pair leaves as is (or with the 0x40000000 bit set, for the
// top exponent 0x13); above it masks a0 with (0xFFFFFFFF >> (field - 0x413)) and the same pair, and for a field of
// exactly 0x400 it only calls 0x08B71328. v0/v1 = the 64-bit result pair.
void func_08B6E52C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    u32 a0 = ctx.gpr[4];
    u32 a1 = ctx.gpr[5];
    u32 a2 = a0;
    u32 a3 = a1;
    u32 t3 = a1;
    u32 t4 = a0;
    const u32 sign = a1 >> 31;
    u32 v0;
    u32 v1;
    const u32 field = (a1 >> 20) & 0x7FFu;
    const s32 exponent = static_cast<s32>(field) - 0x3FF;
    // The shared tail: the constant pair from the table, 0x08B71328 over (constant, t4, a0), then 0x08B712B0.
    auto pair_tail = [&]() {
        const u32 table = 0x08C966A0u + (sign << 3);
        const u32 s0 = word(rt, table);
        const u32 s1 = word(rt, table + 4u);
        a2 = t4;
        a3 = a0;
        const GuestResult first = call_guest(rt, ctx, 0x08B71328u, {s0, s1, a2, a3}, {});
        ctx.gpr[2] = first.v0;
        ctx.gpr[3] = first.v1;
        put(rt, frame.at(0u), first.v0);
        put(rt, frame.at(4u), first.v1);
        a2 = s0;
        a3 = s1;
        const GuestResult second = call_guest(rt, ctx, 0x08B712B0u,
                                              {word(rt, frame.at(0u)), word(rt, frame.at(4u)), s0, s1}, {});
        ctx.gpr[2] = second.v0;
        ctx.gpr[3] = second.v1;
        a2 = second.v0;
        a3 = second.v1;
    };
    if (exponent >= 0x14) {
        if (exponent < 0x34) {
            const u32 shift = field - 0x413u;
            v0 = 0xFFFFFFFFu >> (shift & 31u);
            v1 = a0 & v0;
            if (v1 == 0u) {
                ctx.gpr[2] = a2;
                ctx.gpr[3] = a3;
                return;
            }
            v1 = v0 >> 1;
            v0 = a0 & v1;
            if (v0 == 0u) {
                a0 = a3;
            } else {
                v1 = ~v1;
                v1 = a2 & v1;
                v0 = 0x40000000u >> (shift & 31u);
                t4 = v1 | v0;
                a0 = a3;
            }
            pair_tail();
            ctx.gpr[2] = a2;
            ctx.gpr[3] = a3;
            return;
        }
        if (exponent != 0x400) {
            ctx.gpr[2] = a2;
            ctx.gpr[3] = a3;
            return;
        }
        const GuestResult only = call_guest(rt, ctx, 0x08B71328u, {a0, a1, a2, a3}, {});
        ctx.gpr[2] = only.v0;
        ctx.gpr[3] = only.v1;
        return;
    }
    if (exponent < 0) {
        v0 = a1 & 0x7FFFFFFFu;
        v0 = a0 | v0;
        if (v0 == 0u) {
            ctx.gpr[2] = a2;
            ctx.gpr[3] = a3;
            return;
        }
        a0 = a1 & 0x000FFFFFu;
        a0 = a2 | a0;
        const u32 negated = 0u - a0;
        a0 = a0 | negated;
        const u32 table = 0x08C966A0u + (sign << 3);
        const u32 s0 = word(rt, table);
        const u32 s1 = word(rt, table + 4u);
        a0 = (a0 >> 12) & 0x80000u;
        t3 = t3 & 0xFFFE0000u;
        v1 = a0 | t3;
        a3 = v1;
        const GuestResult first = call_guest(rt, ctx, 0x08B71328u, {s0, s1, a2, a3}, {});
        ctx.gpr[2] = first.v0;
        ctx.gpr[3] = first.v1;
        put(rt, frame.at(0u), first.v0);
        put(rt, frame.at(4u), first.v1);
        a2 = s0;
        a3 = s1;
        const GuestResult second = call_guest(rt, ctx, 0x08B712B0u,
                                              {word(rt, frame.at(0u)), word(rt, frame.at(4u)), s0, s1}, {});
        ctx.gpr[2] = second.v0;
        ctx.gpr[3] = second.v1;
        a2 = second.v0;
        a3 = (second.v1 & 0x7FFFFFFFu) | (sign << 31);
        ctx.gpr[2] = a2;
        ctx.gpr[3] = a3;
        return;
    }
    v1 = 0xFFFFFu >> (static_cast<u32>(exponent) & 31u);
    v0 = a2 | (v1 & a1);
    if (v0 == 0u) {
        ctx.gpr[2] = a2;
        ctx.gpr[3] = a3;
        return;
    }
    a0 = a1;
    v1 = v1 >> 1;
    v0 = a2 | (a1 & v1);
    if (v0 != 0u) {
        v1 = ~v1;
        if (exponent == 0x13) {
            a0 = a1;
            t4 = 0x40000000u;
        } else {
            const u32 added = 0x20000u >> (static_cast<u32>(exponent) & 31u);
            a0 = (a1 & v1) | added;
        }
    }
    pair_tail();
    ctx.gpr[2] = a2;
    ctx.gpr[3] = a3;
}

// 0x08B8B9E8 (a0 = first element, a1 = one past the last; 24 bytes each): the destructor of an array of elements. For
// every element but the last (the count is (byte length >> 3) / 3 through the 0xAAAAAAAB magic) it copies the pair at
// 0x08B8B9E8's own words 0/4 into the element's words 0/4, runs 0x08B8A654 over a fresh 0x08A5BC20 block, destroys the
// element with 0x08B8AD88, and finally 0x08B8A644 / 0x08A5BC54 release the two blocks. v0 = the loop test that ended it.
void func_08B8B9E8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x70u);
    const u32 begin = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    u32 s4 = end - begin;
    const u32 s7 = begin + 8u;
    const u32 s6 = begin;
    u32 s5 = s4 - 0x18u;
    u32 s3 = end - 0x18u;
    u32 s2 = end;
    u32 v0 = 0u;
    constexpr u32 kMagic = 0xAAAAAAABu;
    for (;;) {
        s2 -= 0x18u;
        const u32 element = s2 + 8u;
        const u32 quotient = mult_low(arithmetic_shift(s4, 3u), kMagic);
        v0 = (static_cast<s32>(quotient) < 2) ? 1u : 0u;
        if (v0 != 0u) break;
        s4 -= 0x18u;
        const u32 low = word(rt, s3);
        const u32 high = word(rt, s3 + 4u);
        put(rt, frame.at(0x30u), 0u);
        put(rt, frame.at(0x24u), high);
        put(rt, frame.at(0x20u), low);
        const u32 from = word(rt, s2 + 8u);
        const u32 to = word(rt, element + 4u);
        put(rt, frame.at(0x2Cu), 0u);
        const u32 size = (to - from) & ~1u;
        put(rt, frame.at(0x28u), 0u);
        ctx.gpr[2] = size;
        const u32 block = call(rt, ctx, 0x08A5BC20u, {size, 4u});
        put(rt, frame.at(0x28u), block);
        put(rt, frame.at(0x2Cu), block);
        put(rt, frame.at(0x30u), block + size);
        ctx.gpr[2] = block;
        const u32 copied = call(rt, ctx, 0x08B8A654u, {word(rt, s2 + 8u), word(rt, element + 4u), block, frame.at(3u)});
        const u32 own = word(rt, s6);
        const u32 own_high = word(rt, s6 + 4u);
        put(rt, s3, own);
        put(rt, s3 + 4u, own_high);
        s3 -= 0x18u;
        put(rt, frame.at(0x2Cu), copied);
        if (element != s7) call(rt, ctx, 0x08B8AD88u, {element, s7});
        const u32 count = mult_low(arithmetic_shift(s5, 3u), kMagic);
        const u32 base = word(rt, frame.at(0x28u));
        const u32 held = word(rt, frame.at(0x2Cu));
        const u32 third = word(rt, frame.at(0x24u));
        const u32 first = word(rt, frame.at(0x20u));
        const u32 inner = (held - base) & ~1u;
        put(rt, frame.at(0xCu), third);
        s5 -= 0x18u;
        put(rt, frame.at(8u), first);
        put(rt, frame.at(0x10u), 0u);
        put(rt, frame.at(0x14u), 0u);
        put(rt, frame.at(0x18u), 0u);
        ctx.gpr[2] = inner;
        const u32 block2 = call(rt, ctx, 0x08A5BC20u, {inner, 4u});
        put(rt, frame.at(0x18u), block2 + inner);
        put(rt, frame.at(0x10u), block2);
        put(rt, frame.at(0x14u), block2);
        ctx.gpr[2] = block2;
        const u32 copied2 = call(rt, ctx, 0x08B8A654u,
                                 {word(rt, frame.at(0x28u)), word(rt, frame.at(0x2Cu)), block2, frame.at(2u)});
        put(rt, frame.at(0x14u), copied2);
        const u32 limit2 = block2 + inner;
        // The end stays `copied2` (saved above): 0x08B8B7B4 answers nothing the original keeps.
        call(rt, ctx, 0x08B8B7B4u, {s6, 0u, count, frame.at(8u), limit2});
        call(rt, ctx, 0x08B8A644u, {word(rt, frame.at(0x10u)), word(rt, frame.at(0x14u)), frame.at(1u)});
        const u32 live2 = word(rt, frame.at(0x10u));
        const u32 limit3 = word(rt, frame.at(0x18u));
        const u32 size2 = arithmetic_shift(limit3 - live2, 1u) << 1;
        if (live2 != 0u) call(rt, ctx, 0x08A5BC54u, {live2, size2, 4u});
        const u32 held2 = word(rt, frame.at(0x28u));
        call(rt, ctx, 0x08B8A644u, {held2, word(rt, frame.at(0x2Cu)), frame.at(0u)});
        const u32 live = word(rt, frame.at(0x28u));
        const u32 limit = word(rt, frame.at(0x30u));
        const u32 size3 = arithmetic_shift(limit - live, 1u) << 1;
        if (live != 0u) call(rt, ctx, 0x08A5BC54u, {live, size3, 4u});
    }
    ctx.gpr[2] = v0;
}

// 0x08C32AFC (a1 = a container, a2 = a pointer to a holder word): 0x08C319D8 prepares the local at sp+4; when the
// holder is null the iterator pair at sp is built with 0x08A98C1C / 0x08A5BAD8 / 0x08A5B9EC and each element runs
// through the virtual slot 0x88 of the object the holder points at; when it is not, slot 0x78 decides between a loop
// that only rebuilds the iterator (0x08A76AA0 / 0x08C32AD4 / 0x08A5B9EC) and one that also dispatches slot 0x8C and then
// slot 0x88 (when the iterator's second word survives). v0 = the loop test that ended it (0).

// 0x08C35A60 (a0 = first record, a1 = one past the last; 12 bytes each): the ordering insert over the records. Each
// record is copied into the local at sp+0x10 (0x08AAE214) and compared through the word at +0x14 of what its first word
// points at against the same word of the base's +4 object; when it does not belong before the base, 0x08B35FD8 decides.
// A record that belongs elsewhere shifts its predecessors up one slot at a time and is rebuilt through 0x08C35920.
// v0 = the last test's value: the input v0 or a0+4 when there are fewer than two records, else the last call's result.

// 0x0885CCDC (a0 = owner, a1 = slot index, a2 = a handle, a3 = an output, t0 = a fourth argument): reserves a record of
// the owner's table at data + index*392 (allocating and initialising it through 0x0885D480 / 0x0885DB04 when the table
// still has room; the count at +4 caps at 4), waits for the record's +0x1C state up to 21 times through 0x0885E4C4 (10 ms
// sleeps), then hands the record to 0x0885DB58 with the two 0x0888EBE0 / 0x0888EBF4 values and waits again (1001 times)
// before 0x0885E68C takes it. v0 = 1 when the record was dispatched, 0 on every failure.

// A `lw v0, slot; jalr v0` call: the callee starts with v0 = its own address (its first instruction), and a1 keeps what
// it left, which the next indirect call reads when the original did not reset it.
u32 call_through(Runtime &rt, AllegrexContext &ctx, u32 target) {
    ctx.gpr[2] = target;
    const GuestResult result = call_guest(rt, ctx, target, {}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    return result.v0;
}

// 0x08885F78 (a0 = object, a1 = a context, a2 = a filter, a3 = an argument): over the object's element table
// (word(word(a0+0x40)+0x30), 48 bytes each, the count from the virtual +0x48 or the halfword +0x10 of the +0x40
// object), skips the elements whose +0x2E has bit 4 and reports the rest through 0x08BA6BA4 / 0x08AF1DC8; the index
// comes from the virtual +0x4C. The a2 filter is reported once through 0x08BA6614 first. Two copies of the loop, one per
// shape of the +0x48 holder, at sp+0xC/sp+8 and sp+4/sp+0. v0 = the loop counter that ended it.

// 0x08A3E02C (a0 = a destination object): builds the holder at sp+0x10 with 0x08A3D8B0 and takes the count from the
// word at +0xC of the object it points at (byte-swapped when the holder word at +0 is null and the array at +4 is
// used). For each of the count entries it makes a string copy of the entry's +0x10 (or the byte-swapped +0x20) through
// 0x08B85EB8 / 0x08A6D2D4 into the temporary at sp+0x18, hands the entry's +0x18 (or byte-swapped +0x28) to 0x08A83160
// as a 64-bit value, and moves the temporary into the destination array element through 0x08A5BAD8.
// v0 = the destination object when there is nothing to copy, else the last destructor's result.

// 0x08C728CC (a0 = object, a1 = a string): 0x08C70314 fills the flag byte at the frame's +0; when it is clear and the
// string is present, the object's length at self+8 decides between a stack buffer ((length+0x1E) & ~15, filled by
// 0x08C5F3E4 after 0x08C5477C picks the mode byte at +0x74) and the caller's string. The virtual slot 0x30 of the
// holder at self+0x78 takes the buffer and the length; a disagreeing length sets bit 0 of the word at +0x14 through
// 0x08C54CFC and clears the state word at +8. A +0x2000 flag in the object at frame+4 leads to 0x08B62318 and, when it
// answers clear, a virtual +0x18 of -1 with the same flag fix-up. v0 = the object.

// 0x08C61010 (a0 = a context, a1/a2 = two iterators by reference, a3 = a table owner, t0 = a flags word, t1 = a value,
// plus the index from 0x08B5C2B0 over the 0x08D77478 type): looks the index up in the owner's table at +0x6C (+4 the
// entries, +8 the count; a miss goes to 0x08B5A9FC) and 0x08C5FBAC compares the two iterators with the entry's +0x10. The
// returned pair is the answer unless its second word is -1, in which case the first iterator advances (byte at +8, or the
// virtual +0x24 when at +0xC) — a -1 there zeroes the pair. The second iterator is advanced the same way, and a pair that
// did not advance gets bit 1 set in the flags word. v0/v1 = the pair.

} // namespace
} // namespace new_batch_main_985
} // namespace gt::game

#define NEW985(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_985::name, gt::ReturnKind::kind)
NEW985(0x08B6E52Cu, func_08B6E52C, DoubleWord);
NEW985(0x08B8B9E8u, func_08B8B9E8, Word);
