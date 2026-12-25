// Structured rewrites of functions from 08927D14 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08927D14 {

using namespace gt::game::structured;

// (a0 = this, a1 = cursor): 0x089273D8(this) answers a holder whose virtual +0x0C is tested with 1 and, when that is
// zero, with 0x40; a non-negative word at this + 0x1FB0 then lets the cursor counter at +8 move by one (down for a
// nonzero answer, up for zero), clamped to [0, cursor + 4 - 1]. 0x08927BE4(this, cursor, 0, answer) runs and, when it
// answers nonzero, 0x089274C8(this, cursor); three flags are cleared, cursor + 0xC receives cursor + 8 and v0 is that word.
void func_08927D14(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 cursor = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
    const auto query = [&](u32 flag) {
        const u32 holder = call(rt, ctx, 0x089273D8u, {self});
        return call_virtual(rt, ctx, holder, 0xCu, {holder, flag});
    };
    if (query(1u) == 0u && query(0x40u) == 0u) return;
    const u32 state = word(rt, self + 0x1FB0u);
    give(ctx, state);
    if (signed_of(state) < 0) return;
    const u32 answer = query(0x40u);
    const u32 counter = word(rt, cursor + 8u);
    u32 moved = answer != 0u ? counter - 1u : counter + 1u;
    put(rt, cursor + 8u, moved);
    const u32 limit = word(rt, cursor + 4u);
    if (signed_of(moved) >= signed_of(limit)) {
        put(rt, cursor + 8u, 0u);
    } else if (signed_of(moved) < 0) {
        put(rt, cursor + 8u, limit - 1u);
    }
    const u32 passed = query(0x40u);
    const u32 advanced = call(rt, ctx, 0x08927BE4u, {self, cursor, 0u, passed});
    if (advanced != 0u) call(rt, ctx, 0x089274C8u, {self, cursor});
    put8(rt, self + 0x1FCDu, 0u);
    put(rt, self + 0x1FC8u, 0u);
    put8(rt, self + 0x1FCCu, 0u);
    const u32 value = word(rt, cursor + 8u);
    put(rt, cursor + 0xCu, value);
    give(ctx, value);
}

// (a0 = this, a1 = argument): 0x0892A604(this + 4), then tail-calls 0x0892A58C(this, argument).
void func_0892A614(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
        call(rt, ctx, 0x0892A604u, {self + 4u});
    }
    tail_call(ctx, 0x0892A58Cu, {self, value});
}

// Same as 0x0892A614: 0x0892A604(this + 4), then tail-calls 0x0892A58C(this, argument).
void func_0892A650(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
        call(rt, ctx, 0x0892A604u, {self + 4u});
    }
    tail_call(ctx, 0x0892A58Cu, {self, value});
}

// (a0 = flag word, a1 = table of two words, a2 = parameter block, a3 = command, t0 = amount, t1 = flag byte): the
// jump-table dispatcher of the parameter block's commands; each command returns at once or ends in a tail call. The
// block is written at +2 / +7 / +0x14 (bytes), +0x2C (float) and +0x34 (word). Commands 9, 10, 14 and 15 share the
// gate `flag != 0 ? amount != 0 : amount >= 0x4000`; v0 is left as the last scratch value (void).
void func_0892AE14(Runtime &rt, AllegrexContext &ctx) {
    const u32 flags_word = argument(ctx, 0);
    const u32 table = argument(ctx, 1);
    const u32 parameters = argument(ctx, 2);
    const u32 command = argument(ctx, 3);
    const u32 amount = argument(ctx, 4);
    const u32 flags = argument(ctx, 5) & 0xFFu;
    GuestFrame frame(ctx, 0x10u);  // the frame itself is never addressed (the tail callees get the caller's stack)
    (void)frame;
    const auto passes = [&] { return flags == 0u ? signed_of(amount) >= 0x4000 : amount != 0u; };
    if (command >= 0x14u) return;
    switch (command) {
    case 0u:
        break;
    case 1u:
    case 2u:
        tail_call(ctx, 0x0892A980u, {parameters, amount, word(rt, table)});
        return;
    case 3u:
        tail_call(ctx, 0x0892A980u, {parameters, 0u - amount, word(rt, table)});
        return;
    case 4u:
        tail_call(ctx, 0x0892A9E4u, {parameters, amount, word(rt, table + 4u)});
        return;
    case 5u:
        tail_call(ctx, 0x0892AA38u, {parameters, amount});
        return;
    case 6u:
        tail_call(ctx, 0x0892AA78u, {parameters, amount, (flags_word >> 1) & 1u});
        return;
    case 7u:
        tail_call(ctx, 0x0892AACCu, {parameters, amount});
        return;
    case 8u:
        tail_call(ctx, 0x0892AB0Cu, {parameters, amount});
        return;
    case 9u:
        if (!passes()) return;
        put8(rt, parameters + 2u, u8_at(rt, parameters + 2u) + 1u);
        give(ctx, parameters + 2u);
        return;
    case 10u:
        if (!passes()) return;
        put8(rt, parameters + 2u, u8_at(rt, parameters + 2u) - 1u);
        give(ctx, parameters + 2u);
        return;
    case 11u:
        if ((flags_word & 4u) == 0u) return;
        call(rt, ctx, 0x0892AB4Cu, {parameters, amount});
        if ((flags_word & 8u) != 0u) return;
        put8(rt, parameters + 0x14u, u8_at(rt, parameters + 0x14u) | 4u);
        give(ctx, parameters + 0x14u);
        return;
    case 12u:
        if ((flags_word & 4u) == 0u) return;
        tail_call(ctx, 0x0892AB60u, {parameters, amount});
        return;
    case 13u:
        if ((flags_word & 4u) == 0u) return;
        tail_call(ctx, 0x0892AB6Cu, {parameters, amount});
        return;
    case 14u:
        if (!passes()) return;
        put8(rt, parameters + 7u, u8_at(rt, parameters + 7u) | 2u);
        give(ctx, parameters + 7u);
        return;
    case 15u:
        if (!passes()) return;
        put8(rt, parameters + 7u, u8_at(rt, parameters + 7u) | 4u);
        give(ctx, parameters + 7u);
        return;
    case 16u: {
        const float step = static_cast<float>(signed_of(amount - 0x4000u)) * float_of(0x38800000u);
        if (std::fabs(float_at(rt, parameters + 0x2Cu)) < std::fabs(step)) put_float(rt, parameters + 0x2Cu, step);
        give(ctx, parameters + 0x2Cu);
        return;
    }
    case 17u: {
        const float step = static_cast<float>(signed_of(0u - amount)) / float_of(0x46FFFE00u);
        if (std::fabs(float_at(rt, parameters + 0x2Cu)) < std::fabs(step)) put_float(rt, parameters + 0x2Cu, step);
        give(ctx, parameters + 0x2Cu);
        return;
    }
    case 18u: {
        const float step = static_cast<float>(signed_of(amount)) / float_of(0x46FFFE00u);
        if (std::fabs(float_at(rt, parameters + 0x2Cu)) < std::fabs(step)) put_float(rt, parameters + 0x2Cu, step);
        give(ctx, parameters + 0x2Cu);
        return;
    }
    case 19u:
        put(rt, parameters + 0x34u, amount);
        give(ctx, amount);
        return;
    default:
        break;
    }
}

// (a0 = this): stores the vtable 0x08CC6740, releases the object held at this + 0x264 through the first virtual of its
// vtable with the word at this + 0x260 (clearing both), runs 0x08B22550(this) and tail-calls 0x08B64654(this).
void func_0892B974(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 member = self + 0x260u;
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
        put(rt, self, 0x08CC6740u);
        const u32 held = word(rt, member + 4u);
        if (held != 0u) {
            call_virtual(rt, ctx, held, 0u, {held, word(rt, member)});
            put(rt, member + 4u, 0u);
            put(rt, member, 0u);
        }
        call(rt, ctx, 0x08B22550u, {self});
    }
    tail_call(ctx, 0x08B64654u, {self});
}

// (a0 = this): stores the vtable 0x08CC6740, releases the object held at this + 0x264 through the first virtual of its
// vtable with the word at this + 0x260 (clearing both) and tail-calls 0x08B22550(this).
void func_0892BC00(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 member = self + 0x260u;
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
        put(rt, self, 0x08CC6740u);
        const u32 held = word(rt, member + 4u);
        if (held != 0u) {
            call_virtual(rt, ctx, held, 0u, {held, word(rt, member)});
            put(rt, member + 4u, 0u);
            put(rt, member, 0u);
        }
    }
    tail_call(ctx, 0x08B22550u, {self});
}

// (a0 = self): walks the 0x72 eight-byte entries of the table at 0x08C8AB10 (the word at +0 passed as a0, self as a1),
// calls guest::strcmp on each and returns the index of the first that returns 0, or -1 when every call returns nonzero.
void func_0892C8DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    u32 entry = 0x08C8AB10u;
    for (u32 index = 0u; index != 0x72u; ++index, entry += 8u) {
        if (call(rt, ctx, guest::strcmp, {word(rt, entry), self}) == 0u) {
            give(ctx, index);
            return;
        }
    }
    give(ctx, 0xFFFFFFFFu);
}

// (a0 = self): 0x08936DBC(self), then 0x089378D4(0x089363FC(), word(0x08D69524), self); clears the two register arrays
// at 0x08CF296C and 0x08CF297C and returns the end address 0x08CF2984.
void func_0892EE54(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    call(rt, ctx, 0x08936DBCu, {self});
    const u32 answer = call(rt, ctx, 0x089363FCu);
    call(rt, ctx, 0x089378D4u, {answer, word(rt, 0x08D69524u), self});
    u32 first = 0x08CF297Cu;
    u32 second = 0x08CF296Cu;
    do {
        put(rt, first, 0u);
        first += 4u;
        put(rt, second, 0u);
        second += 4u;
    } while (first != 0x08CF2984u);
    give(ctx, 0x08CF2984u);
}

// (a0 = owner, a1 = pairs, a2 = values, a3 = count, t0 = flag): n = 0x0893205C(); for n > 0 and count > 0, for each
// i < count the pair (first, second) = 0x08932100(owner, i % n) is stored at pairs + 8i, k = 0x08930458(first, second)
// is its divisor, and values + 4i is (0x08B1ED60 or 0x08B1ECC8, by flag)(sp, second) % k for k > 0 (else 0). Returns 0
// when n <= 0 and 1 otherwise.
void func_089304D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 pairs = argument(ctx, 1);
    const u32 values = argument(ctx, 2);
    const s32 count = signed_of(argument(ctx, 3));
    const u32 flag = argument(ctx, 4);
    GuestFrame frame(ctx, 0x40u);
    const Saved saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u},
                                       {21u, 0x24u}, {22u, 0x28u}, {23u, 0x2Cu}, {31u, 0x30u}});
    const s32 n = signed_of(call(rt, ctx, 0x0893205Cu));
    if (n <= 0) {
        give(ctx, 0u);
        return;
    }
    const u32 scratch = frame.at(0u);
    put(rt, scratch, flag);
    if (count <= 0) {
        give(ctx, 1u);
        return;
    }
    for (s32 i = 0; i < count; ++i) {
        const u32 pair = pairs + 8u * static_cast<u32>(i);
        const u32 slot = values + 4u * static_cast<u32>(i);
        const GuestResult made = call_full(rt, ctx, 0x08932100u, {owner, static_cast<u32>(i % n)});
        const u32 first = made.v0;
        const u32 second = made.v1;
        put(rt, pair, first);
        put(rt, pair + 4u, second);
        const u32 divisor = call(rt, ctx, 0x08930458u, {first, second});
        u32 result = 0u;
        if (signed_of(divisor) > 0) {
            const u32 value = flag != 0u ? call(rt, ctx, 0x08B1ED60u, {scratch, second})
                                         : call(rt, ctx, 0x08B1ECC8u, {scratch, second});
            result = value % divisor;
        }
        put(rt, slot, result);
    }
    give(ctx, 1u);
}

// (a0 = self, a2 = out): 0x089363FC(a0), then 0x08936544(its result, self, 0x27, frame); when that answers nonzero the
// three words of the frame are stored at out (+0 = first, +4 = second, +8 = third) and 1 is returned, else 0.
void func_08930A28(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {31u, 0x1Cu}});
    const u32 handle = call(rt, ctx, 0x089363FCu);
    if (call(rt, ctx, 0x08936544u, {handle, self, 0x27u, frame.at(0u)}) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 first = word(rt, frame.at(0u));
    const u32 second = word(rt, frame.at(4u));
    const u32 third = word(rt, frame.at(8u));
    put(rt, out + 8u, third);
    put(rt, out, first);
    put(rt, out + 4u, second);
    give(ctx, 1u);
}

// (a0 = table, a1 = modulus, a2 = first_out, a3 = second_out, t0 = rounds, t1 = mode): with modulus <= 0 returns 0;
// otherwise stores mode at sp and, for each of `rounds` (if any) entries, picks table[(random % modulus) * 8] where
// random is 0x08B1ECC8(sp) for mode 0 else 0x08B1ED60(sp), stores its pair at first_out + 8i, and second_out + 4i gets
// (random % 0x08930458(pair)) when that divisor is positive (else 0); returns 1.
void func_0893156C(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 0);
    const u32 modulus = argument(ctx, 1);
    const u32 rounds = argument(ctx, 4);
    const u32 mode = argument(ctx, 5);
    u32 first_out = argument(ctx, 2);
    u32 second_out = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    const Saved saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u},
                                       {21u, 0x24u}, {22u, 0x28u}, {23u, 0x2Cu}, {31u, 0x30u}});
    if (signed_of(modulus) <= 0) {
        give(ctx, 0u);
        return;
    }
    const u32 state = frame.at(0u);
    put(rt, state, mode);
    give(ctx, 1u);
    if (signed_of(rounds) <= 0) return;
    const auto next_random = [&]() {
        return call(rt, ctx, mode == 0u ? 0x08B1ECC8u : 0x08B1ED60u, {state});
    };
    for (u32 round = 0u; round != rounds; ++round, first_out += 8u, second_out += 4u) {
        const u32 entry = table + (next_random() % modulus) * 8u;
        const u32 low = word(rt, entry);
        const u32 high = word(rt, entry + 4u);
        put(rt, first_out, low);
        put(rt, first_out + 4u, high);
        const u32 bound = call(rt, ctx, 0x08930458u, {low, high});
        u32 value = 0u;
        if (signed_of(bound) > 0) value = next_random() % bound;
        put(rt, second_out, value);
    }
    give(ctx, 1u);
}

// (a0 = self): stores the vtable 0x08CC67A8 at self, stores the result of 0x08937AF4(0xA0) at self + 4, calls
// 0x0893168C(self) and tail-calls 0x08931B58(self).
void func_08931B74(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        put(rt, self, 0x08CC67A8u);
        put(rt, self + 4u, call(rt, ctx, 0x08937AF4u, {0xA0u}));
        call(rt, ctx, 0x0893168Cu, {self});
    }
    tail_call(ctx, 0x08931B58u, {self});
}

} // namespace st_08927D14
} // namespace gt::game

GT_DECOMP(0x08927D14u, gt::game::st_08927D14::func_08927D14, gt::ReturnKind::Word);
GT_DECOMP(0x0892A614u, gt::game::st_08927D14::func_0892A614, gt::ReturnKind::Word);
GT_DECOMP(0x0892A650u, gt::game::st_08927D14::func_0892A650, gt::ReturnKind::Word);
GT_DECOMP(0x0892AE14u, gt::game::st_08927D14::func_0892AE14, gt::ReturnKind::Void);
GT_DECOMP(0x0892B974u, gt::game::st_08927D14::func_0892B974, gt::ReturnKind::Word);
GT_DECOMP(0x0892BC00u, gt::game::st_08927D14::func_0892BC00, gt::ReturnKind::Word);
GT_DECOMP(0x0892C8DCu, gt::game::st_08927D14::func_0892C8DC, gt::ReturnKind::Word);
GT_DECOMP(0x0892EE54u, gt::game::st_08927D14::func_0892EE54, gt::ReturnKind::Word);
GT_DECOMP(0x089304D0u, gt::game::st_08927D14::func_089304D0, gt::ReturnKind::Word);
GT_DECOMP(0x08930A28u, gt::game::st_08927D14::func_08930A28, gt::ReturnKind::Word);
GT_DECOMP(0x0893156Cu, gt::game::st_08927D14::func_0893156C, gt::ReturnKind::Word);
GT_DECOMP(0x08931B74u, gt::game::st_08927D14::func_08931B74, gt::ReturnKind::Word);
