// Functions from 0887C000 on, in address order.
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x0887C018u, func_0887C018, Word, (Game &game, u32 a0)) {
    return func_0887BFCC(game, a0);
}

GT_FUNCTION(0x0887C020u, func_0887C020, Void, (Game &game, u32 a0)) {
    func_0887BFCC(game, a0);
}

GT_FUNCTION(0x0887C028u, func_0887C028, Void, (Game &)) {
}

GT_FUNCTION(0x0887C030u, func_0887C030, Void, (Game &)) {
}

// func_088A8FD0 with other constants:
GT_FUNCTION(0x0887C038u, func_0887C038, Float, (Game &game, u32 a0, u32 a1)) {
    const u32 element = a0 + (a1 << 2u);
    return float_at(game, element + 0x0u);
}

// func_0892B428 with other constants:
GT_FUNCTION(0x0887C048u, func_0887C048, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 mask = 1u << (a1 & 31u);
    return (word(game, a0 + 24u) & mask) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x0887C060u, func_0887C060, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 mask = 1u << (a1 & 31u);
    return (word(game, a0 + 28u) & mask) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x0887C078u, func_0887C078, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 mask = 1u << (a1 & 31u);
    return (word(game, a0 + 32u) & mask) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x0887C090u, func_0887C090, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 mask = 1u << (a1 & 31u);
    return (word(game, a0 + 36u) & mask) != 0u ? 1u : 0u;
}

// Advances the ring of 12-byte slots while fewer than 24 are used.
GT_FUNCTION(0x0887C2BCu, func_0887C2BC, Word, (Game &game, u32 self, u32 value)) {
    const s32 used = s16_at(game, self + 0x364u);
    u32 result = 0u;
    if (used < 0x18) {
        const u32 slot = self + static_cast<u32>(used) * 12u;
        put(game, slot + 0xCu, word(game, value));
        result = u16_at(game, self + 0x364u) + 1u;
        put16(game, self + 0x364u, static_cast<u16>(result));
    }
    return result;
}

GT_FUNCTION(0x0887C4B4u, func_0887C4B4, Void, (Game &)) {
}

GT_FUNCTION(0x0887C4BCu, func_0887C4BC, Void, (Game &)) {
}

GT_FUNCTION(0x0887C5A4u, func_0887C5A4, Word, (Game &game, u32 self)) {
    return func_0887C3AC(game, word(game, self + 4u));
}

// Virtual slot +0xC of the object held by the member at +4.
GT_FUNCTION(0x0887C5ACu, func_0887C5AC, Word, (Game &game, u32 a0)) {
    const u32 holder = word(game, a0 + 0x4u);
    const u32 object = word(game, holder);
    const u32 vtable = word(game, object);
    const u32 target = word(game, vtable + 0xCu);
    low_word_before(game, target);
    return call_pointer(game, target, {object}).v0;
}

GT_FUNCTION(0x0887C5D4u, func_0887C5D4, Word, (Game &game, u32 self, u32 a1)) {
    return func_0887C2BC(game, word(game, self + 0x00000004u), a1);
}

GT_FUNCTION(0x0887C894u, func_0887C894, Word, (Game &game, u32 a0, u32 a1)) {
    return func_0890E75C(game, a0, a1);
}

GT_FUNCTION(0x0887C89Cu, func_0887C89C, Word, (Game &game, u32 size)) {
    Frame frame(game, 0x10u);
    const u32 block = func_08B2B4D8(game, 0x10u, size);
    gt_libc_memset(game, block, 0u, size);
    return block;
}

GT_FUNCTION(0x0887C8E8u, func_0887C8E8, Void, (Game &game, u32 self)) {
    gt_libc_free(game, word(game, self));
}

GT_FUNCTION(0x0887C900u, func_0887C900, Word, (Game &game, u32 self)) {
    return word(game, self + 4u) + 1004u;
}

GT_FUNCTION(0x0887C90Cu, func_0887C90C, Void, (Game &)) {
}

GT_FUNCTION(0x0887C914u, func_0887C914, Void, (Game &)) {
}

GT_FUNCTION(0x0887C91Cu, func_0887C91C, Void, (Game &)) {
}

GT_FUNCTION(0x0887C924u, func_0887C924, Word, (Game &game, u32 self)) {
    return word(game, self + 4u) + static_cast<std::uint32_t>(60);
}

GT_FUNCTION(0x0887C930u, func_0887C930, Void, (Game &)) {
}

GT_FUNCTION(0x0887C938u, func_0887C938, Void, (Game &)) {
}

GT_FUNCTION(0x0887C940u, func_0887C940, Void, (Game &)) {
}

GT_FUNCTION(0x0887C948u, func_0887C948, Void, (Game &)) {
}

GT_FUNCTION(0x0887C950u, func_0887C950, Void, (Game &)) {
}

GT_FUNCTION(0x0887C958u, func_0887C958, Void, (Game &)) {
}

GT_FUNCTION(0x0887C960u, func_0887C960, Void, (Game &)) {
}

GT_FUNCTION(0x0887C968u, func_0887C968, Void, (Game &)) {
}

GT_FUNCTION(0x0887C970u, func_0887C970, Void, (Game &)) {
}

GT_FUNCTION(0x0887C978u, func_0887C978, Void, (Game &)) {
}

GT_FUNCTION(0x0887C980u, func_0887C980, Void, (Game &)) {
}

GT_FUNCTION(0x0887C988u, func_0887C988, Void, (Game &)) {
}

GT_FUNCTION(0x0887C990u, func_0887C990, Void, (Game &)) {
}

GT_FUNCTION(0x0887C998u, func_0887C998, Void, (Game &)) {
}

GT_FUNCTION(0x0887C9A0u, func_0887C9A0, Void, (Game &)) {
}

GT_FUNCTION(0x0887C9A8u, func_0887C9A8, Void, (Game &)) {
}

GT_FUNCTION(0x0887C9B0u, func_0887C9B0, Void, (Game &)) {
}

GT_FUNCTION(0x0887C9B8u, func_0887C9B8, Void, (Game &)) {
}

GT_FUNCTION(0x0887C9C0u, func_0887C9C0, Void, (Game &)) {
}

GT_FUNCTION(0x0887C9C8u, func_0887C9C8, Void, (Game &)) {
}

// func_0887C9D0 / func_0887C9E0() -> 1.0f.
GT_FUNCTION(0x0887C9D0u, func_0887C9D0, Float, (Game &)) {
    return 1.0f;
}

GT_FUNCTION(0x0887C9E0u, func_0887C9E0, Float, (Game &)) {
    return 1.0f;
}

GT_FUNCTION(0x0887C9F0u, func_0887C9F0, Void, (Game &)) {
}

GT_FUNCTION(0x0887C9F8u, func_0887C9F8, Void, (Game &)) {
}

// func_0887CA00(this, a1): s = func_08AF293C(a1) & 0x180; func_08AF2924(a1); then the tail call func_0887C8F0(this + 4, a1, s != 0, 0). v0 / v1 / f0 are
// func_08AF2924's.
// Branches: none, the function is straight-line.
GT_FUNCTION(0x0887CA00u, func_0887CA00, Word, (Game &game, u32 self, u32 other)) {
    u32 flags;
    {
        Frame frame(game, 0x10u);
        flags = func_08AF293C(game, other) & 0x180u;
        func_08AF2924(game, other);
    }
    return func_0887C8F0(game, self + 4u, other, flags != 0u ? 1u : 0u, 0u);
}

GT_FUNCTION(0x0887CA5Cu, func_0887CA5C, Void, (Game &)) {
}

GT_FUNCTION(0x0887CA64u, func_0887CA64, Void, (Game &)) {
}

GT_FUNCTION(0x0887CA6Cu, func_0887CA6C, Word, (Game &game, u32 self)) {
    const u32 inner = word(game, self + 4u);
    return u8_at(game, inner + 1016u);
}

// func_XXXXXXXX (wrap_a): see wrap_a.
GT_FUNCTION(0x0887CA78u, func_0887CA78, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), a1);
    func_08B9B6E0(game, word(game, self + 4u) + 60u, frame.at(0u));
}

GT_FUNCTION(0x0887CAA0u, func_0887CAA0, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), a1);
    func_08B9B708(game, word(game, self + 4u) + 92u, frame.at(0u));
}

GT_FUNCTION(0x0887CAC8u, func_0887CAC8, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), a1);
    func_08B9B73C(game, word(game, self + 4u) + 108u, frame.at(0u));
}

GT_FUNCTION(0x0887CAF0u, func_0887CAF0, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), a1);
    func_08B9B770(game, word(game, self + 4u) + 76u, frame.at(0u));
}

// Copy the three floats at source into the block at self+4 (offsets 0x3EC, 0x3F0, 0x3F4; f0 gets the third).
GT_FUNCTION(0x0887CB18u, func_0887CB18, Void, (Game &game, u32 a0, u32 source)) {
    const u32 block = word(game, a0 + 4u);
    const float x = float_at(game, source);
    const float y = float_at(game, source + 4u);
    const float z = float_at(game, source + 8u);
    const u32 base = block + 0x3ECu;
    put(game, base, bits_of(x));
    put(game, base + 8u, bits_of(z));
    put(game, base + 4u, bits_of(y));
}

GT_FUNCTION(0x0887CB3Cu, func_0887CB3C, Void, (Game &game, u32 a0, u32 a1)) {
    u32 answer = 0u;
    answer = word(game, a0 + 4u);
    put8(game, answer + 1016u, static_cast<u8>(a1));
}

GT_FUNCTION(0x0887CB48u, func_0887CB48, Void, (Game &game, u32 self)) {
    gt_libc_free(game, word(game, self + 0x00000000u));
}

// Static constructor: gives six singletons their vtables and fresh locks.
GT_FUNCTION(0x0887CB50u, func_0887CB50, Word, (Game &game, u32 construct, u32 priority)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    if (construct != 1u) {
        return 1u;
    }
    if (priority != 0xFFFFu) return 0xFFFFu;
    u32 object = func_08B9BFC0(game);
    u32 lock = func_08B9BF48(game);
    put(game, object + 0x8u, lock);
    put(game, object + 0x4u, 0x08CA00C0u);
    object = func_08B9ADA8(game);
    lock = func_08B9BFC0(game);
    put(game, object + 0x8u, lock);
    put(game, object + 0x4u, 0x08CA00CCu);
    object = func_08B9BFC0(game);
    lock = func_08B9BF48(game);
    put(game, object + 0x8u, lock);
    put(game, object + 0x4u, 0x08CA00C0u);
    object = func_08B9BED0(game);
    lock = func_08B9BFC0(game);
    put(game, object + 0x8u, lock);
    put(game, object + 0x4u, 0x08CA00E0u);
    object = func_08B9BE58(game);
    lock = func_08B9BF48(game);
    put(game, object + 0x8u, lock);
    put(game, object + 0x4u, 0x08CA00FCu);
    object = func_08B9BDE0(game);
    lock = (result = func_08B9BE58(game));
    put(game, object + 0x8u, lock);
    put(game, object + 0x4u, 0x08CA00CCu);
    return result;
}

// 0x0887CC50 (a0 = a holder whose +4 is an object): two temporaries; the first is compared/merged with the second and
// the first word of the second is returned.
GT_FUNCTION(0x0887CC50u, func_0887CC50, Word, (Game &game, u32 holder, u32, u32, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x30u);
    const u32 first = frame.at(0u);
    const u32 second = frame.at(0xCu);
    func_08B9CC58(game, first, word(game, holder + 4u));
    func_08B18A58(game, second, first);
    func_08B18A98(game, first);
    const u32 result = word(game, second);
    func_08B18A98(game, second);
    return result;
}

// 0x0887CFC0 (a0 = holder): 0x0887CDA4 fills a 0x3FC-byte stack record and it is copied to the pointer at holder+8, sixteen
// bytes per pass plus the final three words. v0 = the third of those (the record's word at +0x3F8).
GT_FUNCTION(0x0887CFC0u, func_0887CFC0, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x410u);
    u32 out = word(game, a0 + 8u);
    func_0887CDA4(game, frame.at(0u));
    u32 in = frame.at(0u);
    const u32 end = frame.at(0x3F0u);
    do {
        const u32 w0 = word(game, in);
        const u32 w1 = word(game, in + 4u);
        const u32 w2 = word(game, in + 8u);
        const u32 w3 = word(game, in + 0xCu);
        in += 0x10u;
        put(game, out, w0);
        put(game, out + 4u, w1);
        put(game, out + 8u, w2);
        put(game, out + 0xCu, w3);
        out += 0x10u;
    } while (in != end);
    const u32 tail2 = word(game, in + 8u);
    const u32 tail0 = word(game, in);
    const u32 tail1 = word(game, in + 4u);
    put(game, out + 8u, tail2);
    put(game, out, tail0);
    put(game, out + 4u, tail1);
    return tail2;
}

GT_FUNCTION(0x0887D034u, func_0887D034, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    const u32 block = func_0887C89C(game, 0x3FCu); result = block;
    put(game, self, block);
    if (block != 0u) result = func_0887CDA4(game, block);
    put(game, self + 4u, block);
    return result;
}

GT_FUNCTION(0x0887D080u, func_0887D080, Void, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBFF08u);
    func_0887D034(game, a0 + 4u);
}

// func_0887D080 with other constants:
GT_FUNCTION(0x0887D094u, func_0887D094, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBFF08u);
    return func_0887D034(game, a0 + 4u);
}

// func_0887D034 with other constants:
GT_FUNCTION(0x0887D0A8u, func_0887D0A8, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    const u32 block = func_0887C89C(game, 0x3FCu); result = block;
    put(game, self, block);
    if (block != 0u) result = func_0887CDA4(game, block);
    put(game, self + 4u, block);
    return result;
}

// 0x0887D0F4: constructor — a long chain of one-argument initialisers for each member, the floats written between them;
// v0 is 1.
GT_FUNCTION(0x0887D0F4u, func_0887D0F4, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    const u32 at_3c = self + 0x3Cu;
    const u32 at_3dc = self + 0x3DCu;
    func_08BA0210(game);
    func_08BA0140(game);
    func_08BA1C34(game);
    func_08BA2360(game);
    put_float(game, self + 0x4u, 1.0f);
    func_08BA22D4(game);
    put_float(game, self + 0x8u, 0.9f);
    func_08BA21E4(game);
    put_float(game, self + 0xCu, 1000.0f);
    func_08BA20F4(game);
    put_float(game, self + 0x10u, 1.0f);
    func_08BA2004(game);
    put(game, self + 0x14u, 0u);
    func_08BA1F14(game);
    put_float(game, self + 0x18u, 200.0f);
    func_08BA1E24(game);
    put(game, self + 0x1Cu, 0u);
    func_08BA1BA8(game);
    func_08BA1704(game);
    func_08BA1678(game);
    put_float(game, self + 0x30u, 100.0f);
    func_08BA1588(game);
    put_float(game, self + 0x34u, 1000.0f);
    func_08BA1498(game);
    put(game, self + 0x38u, 0u);
    func_08BA1AB8(game);
    func_08BA3718(game, at_3c);
    func_08B9FE44(game);
    func_08BA1964(game);
    func_08B9FC30(game);
    put(game, self + 0x3ECu + 0x8u, 0u);
    put(game, self + 0x3ECu + 0x4u, 0u);
    put(game, self + 0x3ECu, 0u);
    func_08B9FB40(game);
    func_08B9F960(game);
    put(game, self + 0x3ECu, 0u);
    put(game, self + 0x3ECu + 0x4u, 0u);
    put(game, self + 0x3ECu + 0x8u, 0u);
    put8(game, self + 0x3ECu + 0xCu, 1u);
    func_08B9FA50(game);
    const u32 block = self + 0x5Cu;
    const u32 other = self + 0x4Cu;
    const u32 quad = self + 0x6Cu;
    put(game, self, 1u);
    put_float(game, at_3c + 0x4u, 1.0f);
    put_float(game, self + 0x5Cu, 0.7f);
    put_float(game, block + 0x8u, 0.7f);
    put_float(game, block + 0x4u, 0.7f);
    put_float(game, block + 0xCu, 1.0f);
    put_float(game, self + 0x6Cu, 1.0f);
    put_float(game, quad + 0xCu, 1.0f);
    put_float(game, quad + 0x4u, 1.0f);
    put_float(game, quad + 0x8u, 1.0f);
    put(game, self + 0x4Cu, 0u);
    put_float(game, other + 0xCu, 1.0f);
    put(game, other + 0x4u, 0u);
    put(game, other + 0x8u, 0u);
    put_float(game, self + 0x3DCu, 0.3f);
    put_float(game, at_3dc + 0x8u, 0.3f);
    put_float(game, at_3dc + 0xCu, 1.0f);
    put_float(game, at_3dc + 0x4u, 0.3f);
    put_float(game, self + 0x4u, 1.0f);
    put_float(game, self + 0xCu, 400.0f);
    put_float(game, self + 0x3ECu, 0.2f);
    put_float(game, self + 0x3ECu + 0x8u, 0.2f);
    put_float(game, self + 0x3ECu + 0x4u, 0.2f);
    return 1u;
}

GT_FUNCTION(0x0887D38Cu, func_0887D38C, Word, (Game &game, u32 a0)) {
    return word(game, a0 + 0x50u) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x0887D398u, func_0887D398, Word, (Game &game, u32 a0)) {
    u32 answer = 0u;
    u32 kept_r25 = 0u;
    const u32 object = word(game, a0 + 0x50u);
    if (object == 0u) return object;
    low_word_before(game, word(game, object)); answer = word(game, object);
    kept_r25 = word(game, answer + 0x34u);
    low_word_before(game, answer);
    return call_address(game, kept_r25, {object}).v0;
}

GT_FUNCTION(0x0887D4E4u, func_0887D4E4, Void, (Game &game, u32 a0)) {
    func_0887D3BC(game, a0);
}

// 0x0887D6FC (a0 = object): first counts a1 = 0..func_0886B2E0(a0[0x60]) - 1 and runs func_0886A9E0(
// func_0886BC5C(a0[0x60], i), a0[0x50]) for each (the index is the second argument of the first call; the
// count is re-read on every pass). Then it walks the container a0[0x50] by index (its virtual slot 0xC is
// the count): an element whose virtual slot 0x18 answers 0 is skipped, otherwise the element is matched by
// func_08B7B8C4 against the seven words copied from D_08C8984C (+0x18 down to +0) using the element's
// virtual slots 0x10 and 0x14. The index of the match decides what is built from func_08B62344(0x7C or
// 0x78) and the element's a0[0x60], and the result is released with func_0886ADEC(cell, 1); a match on 1 or
// 3 also runs func_0886A9A0(cell, 3), func_08BA415C, func_08884720 and writes 0x90 at +0xC of the answer.
// No match falls through. v0 is the last call's result (the container's slot-0xC count on exit).
GT_FUNCTION(0x0887D6FCu, func_0887D6FC, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x50u);
    for (u32 i = 0u; signed_of(i) < signed_of(func_0886B2E0(game, word(game, self + 0x60u))); ++i) {
        const u32 node = func_0886BC5C(game, word(game, self + 0x60u), i);
        func_0886A9E0(game, node, word(game, self + 0x50u));
    }
    // The seven words of D_08C8984C (each +0 is a match key tested from +0x18 down to +0).
    for (u32 i = 0u; i < 7u; ++i) put(game, frame.at(4u * i), word(game, 0x08C8984Cu + 4u * i));
    for (u32 index = 0u;;) {
        const u32 container = word(game, self + 0x50u);
        if (signed_of(index) >= signed_of(call_pointer(game, word(game, word(game, container) + 0xCu), {container}).v0)) {
              // the loop test's `slt v0, s5, v0` left false
            break;
        }
        const u32 tested = word(game, self + 0x50u);  // the delay slot of the loop branch loads it again after the count call
        if (call_pointer(game, word(game, word(game, tested) + 0x18u), {tested, index}).v0 == 0u) {
            ++index;
            continue;
        }
        const u32 element = word(game, self + 0x50u);
        const u32 first = call_pointer(game, word(game, word(game, element) + 0x10u), {element, index}).v0;
        const u32 second_owner = word(game, self + 0x50u);
        const u32 second = call_pointer(game, word(game, word(game, second_owner) + 0x14u), {second_owner, index}).v0;
        s32 matched = 6;
        u32 offset = 0x18u;
        bool found = false;
        for (;;) {
            const u32 key = word(game, frame.at(offset));
            offset -= 4u;
            if (static_cast<u32>(func_08B7B8C4(game, key, first)) == 0u) {
                found = true;
                break;
            }
            --matched;
            if (matched == -1) break;
        }
        if (!found) {
            ++index;
            continue;
        }
        if (matched == 5 || matched == 6) {
            const u32 size = word(game, self + 0x60u);  // read before the cell is made, as the original does
            const u32 cell = static_cast<u32>(func_08B62344(game, 0x78u));
            if (matched == 5) {
                func_0887E750(game, cell, second, size);
            } else {
                func_0887E4F0(game, cell, second, size);
            }
            func_0886ADEC(game, cell, 1u);
            ++index;
            continue;
        }
        if (matched == 1 || matched == 3) {
            const u32 size = word(game, self + 0x60u);
            const u32 cell = static_cast<u32>(func_08B62344(game, 0x7Cu));
            if (matched == 1) {
                func_0887FFBC(game, cell, second, size);
            } else {
                func_0887F4FC(game, cell, second, size);
            }
            const u32 queue = func_0886A9A0(game, cell, 3u);
            const u32 entry = func_08BA415C(game, queue);
            if (entry != 0u) {
                func_08884720(game, entry);
                put(game, entry + 0xCu, 0x90u);
            }
            func_0886ADEC(game, cell, 1u);
            ++index;
            continue;
        }
        ++index;
    }
}

// 0x0887DD3C (a0 = this, a1 stored at +0x60): +0x50 / +0x54 cleared, 0x08B62344(0x28) builds an object with vtable
// 0x08CC0F88, the static 0x08D752A4 at +0xC / +0x10, zero words at +0x14..+0x20 and the bytes +0x24/+0x25 cleared (the
// word at +0x24 then has bit 16 cleared by `ins`). A second 0x08B62344(0x10) object (vtable 0x08CC0FC8, 1 at +4 and +8,
// the first object at +0xC) goes into +0x5C and 0x08B8E380(this + 0x5C, first, first) links it; +0x58 = the first.
GT_FUNCTION(0x0887DD3Cu, func_0887DD3C, Void, (Game &game, u32 self, u32 argument_value)) {
    Frame frame(game, 0x20u);
    put(game, self + 0x50u, 0u);
    put(game, self + 0x54u, 0u);
    const u32 first = static_cast<u32>(func_08B62344(game, 0x28u));
    put(game, first, 0x08CC0F88u);
    put(game, first + 4u, 0u);
    put(game, first + 8u, 0u);
    for (u32 index = 0u; index < 2u; ++index) put(game, first + 0xCu + index * 4u, 0x08D752A4u);
    for (u32 index = 0u; index < 2u; ++index) {
        put(game, first + 0x14u + index * 8u, 0u);
        put(game, first + 0x18u + index * 8u, 0u);
    }
    put8(game, first + 0x24u, 0u);
    put8(game, first + 0x25u, 0u);
    put(game, first + 0x24u, word(game, first + 0x24u) & ~0x10000u);
    put(game, self + 0x58u, first);
    const u32 second = static_cast<u32>(func_08B62344(game, 0x10u));
    put(game, second, 0x08CC0FC8u);
    put(game, second + 4u, 1u);
    put(game, second + 8u, 1u);
    put(game, second + 0xCu, first);
    put(game, self + 0x5Cu, second);
    func_08B8E380(game, self + 0x5Cu, first, first);
    put(game, self + 0x60u, argument_value);
}

// func_0887E1E0 with other constants:
GT_FUNCTION(0x0887E1B0u, func_0887E1B0, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBF908u);
    put(game, a0 + 8u, 0u);
    put(game, a0 + 4u, 0u);
    return 0x08CBF908u;
}

// func_0887E1C8(this, p): this[1] = p; this[2] = p[7] when p is set.
GT_FUNCTION(0x0887E1C8u, func_0887E1C8, Void, (Game &game, u32 a0, u32 a1)) {
    u32 answer = 0u;
    put(game, a0 + 4u, a1);
    if (a1 != 0u) {
        answer = word(game, a1 + 28u);
        put(game, a0 + 8u, answer);
    }
}

GT_FUNCTION(0x0887E1E0u, func_0887E1E0, Void, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBF908u);
    put(game, a0 + 8u, 0u);
    put(game, a0 + 4u, 0u);
}

GT_FUNCTION(0x0887E1F8u, func_0887E1F8, Void, (Game &)) {
}

GT_FUNCTION(0x0887E200u, func_0887E200, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0887E208u, func_0887E208, Void, (Game &)) {
}

GT_FUNCTION(0x0887E210u, func_0887E210, Void, (Game &)) {
}

GT_FUNCTION(0x0887E218u, func_0887E218, Void, (Game &)) {
}

GT_FUNCTION(0x0887E220u, func_0887E220, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0887E228u, func_0887E228, Void, (Game &)) {
}

GT_FUNCTION(0x0887E230u, func_0887E230, Void, (Game &)) {
}

GT_FUNCTION(0x0887E238u, func_0887E238, Void, (Game &)) {
}

GT_FUNCTION(0x0887E240u, func_0887E240, Void, (Game &)) {
}

GT_FUNCTION(0x0887E248u, func_0887E248, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0887E250u, func_0887E250, Void, (Game &)) {
}

GT_FUNCTION(0x0887E258u, func_0887E258, Void, (Game &)) {
}

GT_FUNCTION(0x0887E260u, func_0887E260, Void, (Game &)) {
}

GT_FUNCTION(0x0887E268u, func_0887E268, Void, (Game &)) {
}

GT_FUNCTION(0x0887E270u, func_0887E270, Void, (Game &)) {
}

GT_FUNCTION(0x0887E278u, func_0887E278, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0887E280u, func_0887E280, Void, (Game &)) {
}

GT_FUNCTION(0x0887E288u, func_0887E288, Void, (Game &)) {
}

GT_FUNCTION(0x0887E4F0u, func_0887E4F0, Void, (Game &game, u32 self, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    {
        func_0886AD04(game, self, a1, a2);
        put(game, self, 0x08CC1020u);
    }
    put(game, self + 0x74u, 0u);
    put(game, self + 0x70u, 0u);
}

GT_FUNCTION(0x0887E750u, func_0887E750, Void, (Game &game, u32 self, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    {
        func_0886AD04(game, self, a1, a2);
        put(game, self, 0x08CC1058u);
    }
    put(game, self + 0x74u, 0u);
    put(game, self + 0x70u, 0u);
}

GT_FUNCTION(0x0887E880u, func_0887E880, Void, (Game &game, u32 self, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    {
        func_0886AD04(game, self, a1, a2);
        put(game, self, 0x08CC1090u);
    }
    put(game, self + 0x74u, 0u);
    put(game, self + 0x70u, 0u);
}

GT_FUNCTION(0x0887E8F8u, func_0887E8F8, Void, (Game &)) {
}

GT_FUNCTION(0x0887E900u, func_0887E900, Void, (Game &)) {
}

GT_FUNCTION(0x0887ED14u, func_0887ED14, Word, (Game &)) {
    return 0u;
}

// func_0887EDF4(o, x): func_0887C5A4(o + 100), func_088824B8(inner) with x, then func_0886F86C(inner + 20) with x (tail call), inner = the word +116.
GT_FUNCTION(0x0887EDF4u, func_0887EDF4, Void, (Game &game, u32 o, float x)) {
    {
        Frame frame(game, 0x20u);
        (void)func_0887C5A4(game, o + 100u);
        func_088824B8(game, word(game, o + 116u), x);  // v0 holds this call's result at the tail call
    }
    func_0886F86C(game);
}

// func_0887EE68(self, first, second) -> the same as func_0886EB48 with the object at +0x74 and offset 0x14.
GT_FUNCTION(0x0887EE68u, func_0887EE68, Void, (Game &game, u32 self, u32 first, u32 second)) {
    Frame frame(game, 0x10u);
    if (func_0886A9A0(game, self, 5u) == 0u) {
        func_0886AAA4(game, self, word(game, self + 0x74u) + 0x14u);
    }
    if (func_0886F874(game) == 0u) {
        func_0886AA0C(game, self, 5u);
    }
}

// 0x0887EEF0 (a0 = object, a1 = key, a2 = text): the key goes to the two handlers behind the object's +0x74 first;
// when neither takes it, the four-character tag of the text picks the parse and store helper. v0 is the last call's
// answer, or the tag the chain compared last when nothing handled it.
GT_FUNCTION(0x0887EEF0u, func_0887EEF0, Void, (Game &game, u32 self, u32 key, u32 text)) {
    Frame frame(game, 0x90u);
    const u32 parsed = func_0886A9A0(game, self, 5u);
    if (func_08870A38(game, word(game, self + 0x74u) + 0x28u, key, text) != 0u) return;
    if (func_08884788(game, word(game, self + 0x74u) + 0x3Cu, key, text) != 0u) return;
    const u32 tag = func_08AC2690(game, text);
    if (tag == 0x43525354u) { // "CRST"
        const u32 temporary = frame.at(0x10);
        func_08AC2730(game, temporary, text, 0u);
        const float value = func_08AC28E8(game, temporary);
        func_08AC26DC(game);
        func_08881D04(game, word(game, self + 0x74u), value);
        return;
    }
    if (tag > 0x43525354u) {
        if (tag == 0x4357484Cu) { // "CWHL"
            const u32 temporary = frame.at(0xCu);
            func_08AC2730(game, temporary, text, 0u);
            func_08AC2A8C(game, temporary, frame.at(0x18), 0u);
            const u32 second = frame.at(8);
            func_08AC26DC(game);
            func_08AC2730(game, second, text, 1u);
            func_08AC2910(game, second, frame.at(0), 0u);
            func_08AC26DC(game);
            const u32 list = word(game, frame.at(0x18));
            if (list == 0u) return;
            const u32 flag = u8_at(game, frame.at(0));
            func_08881D84(game, word(game, self + 0x74u), list, flag);
            return;
        }
        if (tag == 0x494E544Du) { // "INMT"
            const u32 temporary = frame.at(0x14);
            func_08AC2730(game, temporary, text, 0u);
            const u32 value = func_08AC2894(game, temporary);
            func_08AC26DC(game);
            func_08881D28(game, word(game, self + 0x74u), value);
            return;
        }
        return;
    }
    if (tag == 0x414E494Du) { // "ANIM"
        const u32 temporary = frame.at(0x1Cu);
        if (parsed == 0u) {
            return;
        }
        const u32 flags = word(game, temporary);
        put(game, temporary, (flags & ~0xE0u) | 0x20u);
          // the callees write no v0 on this path
        func_0886F854(game);
        func_0886F894(game);
        return;
    }
    if (tag != 0x434F5341u) { // not "COSA"
        return;
    }
    const u32 temporary = frame.at(4);
    func_08AC2730(game, temporary, text, 0u);
    const float value = func_08AC28E8(game, temporary);
    func_08AC26DC(game);
    func_08881A5C(game, word(game, self + 0x74u), value);
}

// func_0887F144(this) -> whether the byte +0x20 is set and func_08881FF0(the word +0x74) answers nonzero.
// Branches the routes do not take (checked against the asm by hand): byte +0x20 clear (0), the call answering 0 (0).
GT_FUNCTION(0x0887F144u, func_0887F144, Word, (Game &game, u32 a0)) {
    u32 answer = 0u;
    if (u8_at(game, a0 + 32u) != 0u) {
        Frame frame(game, 0x10u);
        answer = func_08881FF0(game, word(game, a0 + 116u)) != 0u ? 1u : 0u;
    }
    return answer;
}

GT_FUNCTION(0x0887F17Cu, func_0887F17C, Void, (Game &)) {
}

// a0 = object, a1 = a string: parses a four-character signature (0x"RESF" through 0x08AC2690). With the first tag it
// reads one word (0x08AC2730 at sp+0x10), destroys the temporary, asks 0x08B7B8C4 for the next tag and either
// 0x0887EC04's path with the object's +0x74 or 0x0887EE40 with a 3-token read; with the second it reads a word into
// sp+0xC and 0x0887EE68 through 0x0886C798. The temporary at sp+0x14 is destroyed on the way out.
GT_FUNCTION(0x0887F184u, func_0887F184, Void, (Game &game, u32 self, u32 text)) {
    Frame frame(game, 0x40u);
    func_08AC26D4(game, frame.at(0x14u), 0u);
    if (func_08AC2690(game, text) == 0x52455346u) {
        func_08AC2730(game, frame.at(0x10u), text, 0u);
        const u32 signature = func_08AC2900(game, frame.at(0x10u));
        func_08AC26DC(game);
        func_08AC2730(game, frame.at(0x0Cu), text, 2u);
        put(game, frame.at(0x14u), word(game, frame.at(0x0Cu)));
        func_08AC26DC(game);
        if (static_cast<u32>(func_08B7B8C4(game, signature, 0x08CA03A8u)) == 0u) {
            const u32 holder = word(game, self + 0x74u);
            func_08AC2730(game, frame.at(0x08u), text, 3u);
            const u32 value = func_08AC2900(game, frame.at(0x08u));
            func_0887EC04(game, holder, value);
            func_08AC26DC(game);
            const u32 value2 = func_08AC2900(game, frame.at(0x14u));
            const u32 next_holder = word(game, self + 0x74u);
            const u32 high_byte = u8_at(game, next_holder + 0x51u);
            const u32 low_byte = u8_at(game, next_holder + 0x50u);
            func_0887EE40(game, self, value2, low_byte, high_byte);
        } else if (static_cast<u32>(func_08B7B8C4(game, signature, 0x08CA03ACu)) == 0u) {
            const u32 field = word(game, self + 0x1Cu);
            const u32 tag = func_08AC2900(game, frame.at(0x14u));
            func_0886C798(game, frame.at(0x18u), field, tag);
            const u32 holder2 = word(game, frame.at(0x18u));
            func_08AC2730(game, frame.at(0x04u), text, 1u);
            const u32 key = func_08AC28B8(game, frame.at(0x04u));
            func_0887EE68(game, self, holder2, key);
            func_08AC26DC(game);
            const u32 value = word(game, frame.at(0x18u));
            const u32 object = value - 0xCu;
            if (object != 0x08D75298u &&
                static_cast<s32>(func_08B60804(game, value - 0x4u, 0xFFFFFFFFu)) <= 0) {
                func_08B93554(game, object);
            }
        } else {
            func_08B7B8C4(game, signature, 0x08CA03B0u);
        }
    }
    func_08AC26DC(game);
}

// ---------------------------------------------------------------------------------------------------------------
// 0x0887F3B4 (a0 = the object): destructor-shaped. Store 0x08CC1130 at +0 and 0x08CC116C at +0x70, run
// 0x0886AA0C(a0, 5), (a0, 2), (a0, 4) and (a0, 3), then when +0x78 is not null call its first virtual with
// a1 = word(a0 + 0x74) and clear +0x78 / +0x74; store 0x08CC1180 at +0x70 and tail-jump to 0x0886A858(a0).
// v0 = the tail call's. Branches: the null +0x78 (the virtual call and both clears are skipped).
GT_FUNCTION(0x0887F3B4u, func_0887F3B4, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CC1130u);
    put(game, self + 0x70u, 0x08CC116Cu);
    func_0886AA0C(game, self, 5u);
    func_0886AA0C(game, self, 2u);
    func_0886AA0C(game, self, 4u);
    func_0886AA0C(game, self, 3u);
    const u32 inner = word(game, self + 0x78u);
    if (inner != 0u) {
        const u32 callee = word(game, word(game, inner));
        const u32 argument_value = word(game, self + 0x74u);
        call_pointer(game, callee, {inner, argument_value});
        put(game, self + 0x78u, 0u);
        put(game, self + 0x74u, 0u);
    }
    put(game, self + 0x70u, 0x08CC1180u);
    frame.close();
    return func_0886A858(game, self);
}

// 0x0887F458 (a0 = object): store the two vtables, run 0x0886AA0C with modes 5, 2, 4 and 3, release the member at
// +0x74 through its first virtual, store the final vtable and tail-call 0x0886A858.
GT_FUNCTION(0x0887F458u, func_0887F458, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CC1130u);
    put(game, self + 0x70u, 0x08CC116Cu);
    func_0886AA0C(game, self, 5u);
    func_0886AA0C(game, self, 2u);
    func_0886AA0C(game, self, 4u);
    func_0886AA0C(game, self, 3u);
    const u32 member = self + 0x74u;
    const u32 inner = word(game, member + 4u);
    if (inner != 0u) {
        call_pointer(game, word(game, word(game, inner)), {inner, word(game, self + 0x74u)});
        put(game, member + 4u, 0u);
        put(game, self + 0x74u, 0u);
    }
    put(game, self + 0x70u, 0x08CC1180u);
    frame.close();
    return func_0886A858(game, self);
}

// --- the 184-byte group ------------------------------------------------------------------------------------
// 0x0887F704 (a0 = an object): a destructor. Vtable 0x08CC11C8 at +0 and 0x08CC1204 at +0x70 (in the delay slot of
// the first call); func_0886AA0C releases the members 5, 2, 4, 6 and 3 in that order; the member pointer at +0x78
// goes through its virtual 0 with the word at +0x74 and both words are cleared; vtable 0x08CC1180 at +0x70,
// func_0886A858(a0), and the work ends in a tail call of func_08B64654(a0).
GT_FUNCTION(0x0887F704u, func_0887F704, Void, (Game &game, u32 self)) {
    const u32 member_cell = self + 0x74u;  // the original keeps this in $s1 and reads the member at +4 of it
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CC11C8u);
        put(game, self + 0x70u, 0x08CC1204u);
        func_0886AA0C(game, self, 5u);
        func_0886AA0C(game, self, 2u);
        func_0886AA0C(game, self, 4u);
        func_0886AA0C(game, self, 6u);
        func_0886AA0C(game, self, 3u);
        const u32 member = word(game, member_cell + 4u);
        if (member != 0u) {
            call_pointer(game, word(game, word(game, member)), {member, word(game, member_cell)});
            put(game, member_cell + 4u, 0u);
            put(game, member_cell, 0u);
        }
        put(game, self + 0x70u, 0x08CC1180u);
        func_0886A858(game, self);
    }
    func_08B64654(game, self);
}

// func_08869E60 with other constants:
GT_FUNCTION(0x0887F7BCu, func_0887F7BC, Word, (Game &game, u32 a0)) {
    return func_08886E7C(game, word(game, a0 + 116u) + 0x4u);
}

// 0x0887F7C8: 0x08886DE0(word(a0 + 0x74) + 4).
GT_FUNCTION(0x0887F7C8u, func_0887F7C8, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 member = word(game, a0 + 0x74u);
    Frame frame(game, 0x10u);
    func_08886DE0(game, member + 4u, a1);
}

GT_FUNCTION(0x0887F870u, func_0887F870, Void, (Game &game, u32)) {
    Frame frame(game, 0x10u);
    func_0886F834(game);
}

GT_FUNCTION(0x0887F890u, func_0887F890, Void, (Game &game, u32 a0)) {
    func_08885260(game, word(game, a0 + 116u) + 0x4u);
}

// Picks the two strings for the current selection and writes them to the given text object; returns 1.
GT_FUNCTION(0x0887F89Cu, func_0887F89C, Word, (Game &game, u32 self, u32 text, u32 language)) {
    Frame frame(game, 0x20u);
    const u32 holder = self + 0x74u;
    const u32 item = func_08885268(game, word(game, self + 0x74u) + 4u);
    u32 suffix = 0u;
    if (item != 0u && language != 0u) {
        const s32 found = static_cast<s32>(call_pointer(game, word(game, word(game, item) + 0x30u), {item, language}).v0);
        if (found >= 0) {
            func_08885310(game, word(game, self + 0x74u) + 4u);
            func_08885280(game);
            suffix = call_pointer(game, word(game, word(game, item) + 0x34u), {item, static_cast<u32>(found)}).v0;
        }
    }
    const u32 names = func_0886F8D4(game);
    if (suffix == 0u && names != 0u && language != 0u) {
        const s32 row = static_cast<s32>(call_pointer(game, word(game, word(game, names) + 0x54u), {names, language}).v0);
        if (row >= 0) suffix = call_pointer(game, word(game, word(game, names) + 0x94u), {names, static_cast<u32>(row)}).v0;
    }
    const u32 title = func_088703AC(game, word(game, holder) + 0x3Cu);
    func_08B4E9E0(game, text, title);
    if (suffix != 0u) func_08B4E9D4(game, text, suffix);
    return 1u;
}

// 0x0887FB30 (180 B): stores two vtables, five calls (a1 = 5, 2, 4, 6, 3), a virtual release of the member at +0x78, the final
// vtable, and a tail call with a0 = this.
GT_FUNCTION(0x0887FB30u, func_0887FB30, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CC11C8u);
        put(game, self + 0x70u, 0x08CC1204u);
        func_0886AA0C(game, self, 5u);
        func_0886AA0C(game, self, 2u);
        func_0886AA0C(game, self, 4u);
        func_0886AA0C(game, self, 6u);
        func_0886AA0C(game, self, 3u);
        const u32 obj = word(game, self + 0x74u + 4u);
        if (obj != 0u) {
            call_pointer(game, word(game, word(game, obj)), {obj, word(game, self + 0x70u + 4u)});
            put(game, self + 0x74u + 4u, 0u);
            put(game, self + 0x70u + 4u, 0u);
        }
        put(game, self + 0x70u, 0x08CC1180u);
    }
    return func_0886A858(game, self);
}

} // namespace gt::game
