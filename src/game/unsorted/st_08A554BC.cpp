// Structured rewrites of functions from 08A554BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A554BC {

using namespace gt::game::structured;

// With a2 == 2, takes the value at *a3 (holder) and the object *a3's +4 (pointer_slot), asks the object's virtual +0x5C to fill
// the frame, then passes the value, the frame and the object's +4 record to 0x08A565C0 and releases both; v0 = 2 otherwise.
void func_08A57930(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 pointer_slot = holder;
    const u32 slot = frame.at(4u);
    const u32 scratch = frame.at(0u);
    give(ctx, 2u);
    if (argument(ctx, 2) != 2u) return;
    call(rt, ctx, 0x08A57854u, {slot});
    const u32 value = word(rt, slot);
    if (value == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF7ECu});
    const u32 object = word(rt, pointer_slot);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF778u});
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + 0x5Cu);
    give_pair(ctx, method, table);
    call(rt, ctx, method, {scratch, object});
    call(rt, ctx, 0x08A565C0u, {value, scratch, pointer_slot + 4u});
    call(rt, ctx, 0x08A69D68u, {scratch});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}

// a0 = out, a1, a2 = mode, a3 = extra. Mode 0: takes a holder at frame+4, a result holder at frame+8 made from its object, stores
// it in out (unless out is frame+8) and releases both. Mode 1: takes a holder at frame, calls 0x08A56824(object, extra), releases it.
void func_08A57D74(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 mode = argument(ctx, 2);
    const u32 extra = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (mode == 0u) {
        const u32 first = frame.at(4u), second = frame.at(8u);
        call(rt, ctx, 0x08A57854u, {first});
        const u32 object = word(rt, first);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF7ECu});
        call(rt, ctx, 0x08A56884u, {second, object});
        const u32 made = word(rt, second);
        if (out != second) call(rt, ctx, 0x08A5BAD8u, {out, made});
        call(rt, ctx, 0x08A5B9ECu, {second});
        call(rt, ctx, 0x08A5B9ECu, {first});
        return;
    }
    give(ctx, 1u);
    if (mode != 1u) return;
    call(rt, ctx, 0x08A57854u, {frame.at(0u)});
    const u32 object = word(rt, frame.at(0u));
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF7ECu});
    call(rt, ctx, 0x08A56824u, {object, extra});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// Allocates a 0x20-byte, 4-aligned block, builds it from a1 (0x08A58394) and registers it in a0 (0x08A76AB4) through a local holder.
void func_08A584B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 block = call(rt, ctx, 0x08A5BC20u, {0x20u, 4u});
    call(rt, ctx, 0x08A58394u, {block, value});
    put(rt, frame.at(0u), block);
    call(rt, ctx, 0x08A76AB4u, {self, frame.at(0u)});
}

// Copies the string object at self+0x14 (virtual +0x120) into the member holder self+0x18 and its data (destination from self+0x1C
// or the +0xC of self+0x18) into destination a1; returns destination + the size rounded up to 16.
void func_08A58634(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 member = self + 0x18u;
    const u32 text = frame.at(4u);
    u32 source = word(rt, self + 0x14u);
    if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF798u});
    const u32 length = call_virtual(rt, ctx, source, 0x120u, {source});
    const u32 block = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    call(rt, ctx, 0x08A56018u, {block, 0u, length, 0u, 0u});
    put(rt, frame.at(0u), block);
    call(rt, ctx, guest::holder_copy_2, {text, frame.at(0u)});
    const u32 made = word(rt, frame.at(4u));
    if (member != text) call(rt, ctx, 0x08A5BAD8u, {member, made});
    call(rt, ctx, 0x08A5B9ECu, {text});
    u32 target = word(rt, self + 0x1Cu);
    if (target == 0u) {
        const u32 node = word(rt, self + 0x18u);
        if (node == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF7A0u});
        target = word(rt, node + 0xCu);
    }
    source = word(rt, self + 0x14u);
    if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF798u});
    const u32 size = call_virtual(rt, ctx, source, 0x120u, {source});
    call(rt, ctx, guest::memcpy, {target, destination, size});
    source = word(rt, self + 0x14u);
    if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF798u});
    const u32 copied = call_virtual(rt, ctx, source, 0x120u, {source});
    give(ctx, destination + ((copied + 0xFu) & ~0xFu));
}

// a0 = self, a1 = record. For each of the count (self+0x3C) entries of self+0x38, multiplies the index by its virtual +0x120,
// adds the record's +0x1C (or the +0xC of its +0x18), resolves the result with 0x08A57B54(list, stamp, offset) into a frame
// holder, hands it to 0x08A56974 and releases it; returns 0 (also at once when the count is 0).
void func_08A5B2D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    if (word(rt, self + 0x3Cu) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 list = self + 0x38u;
    const u32 stamp = record + 0x18u;
    u32 index = 0u;
    do {
        const u32 entry = word(rt, self + 0x38u);
        if (entry == 0u) call(rt, ctx, guest::null_object_check, {0x08CAFB04u});
        const u32 size = call_virtual(rt, ctx, entry, 0x120u, {entry});
        const u32 scaled = static_cast<u32>(static_cast<s32>(index) * static_cast<s32>(size));
        ++index;
        const u32 key = word(rt, record + 0x1Cu);
        u32 offset = key + scaled;
        if (key == 0u) {
            const u32 owner = word(rt, record + 0x18u);
            if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08CAFB0Cu});
            offset = word(rt, owner + 0xCu) + scaled;
        }
        call(rt, ctx, 0x08A57B54u, {frame.at(0u), list, stamp, offset});
        const u32 result = word(rt, frame.at(0u));
        if (result == 0u) call(rt, ctx, guest::null_object_check, {0x08CAFBB4u});
        call(rt, ctx, 0x08A56974u, {result});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    } while (index < word(rt, self + 0x3Cu));
    give(ctx, 0u);
}

// a0 = owner, a1 = record, a2 = count, a3 = output. Scales the virtual +0x120 size of owner+0x38 by the count, adds the record's
// +0x1C (or the +0xC of its +0x18), resolves that extent with 0x08A57B54(owner+0x38, record+0x18, extent) into a frame holder,
// gives it to output through 0x08A56824 and releases it.
void func_08A5B4D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 output = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 list = owner + 0x38u;
    const u32 entry = word(rt, owner + 0x38u);
    if (entry == 0u) call(rt, ctx, guest::null_object_check, {0x08CAFB04u});
    const u32 size = call_virtual(rt, ctx, entry, 0x120u, {entry});
    const u32 scaled = static_cast<u32>(static_cast<s32>(size) * static_cast<s32>(count));
    const u32 key = word(rt, record + 0x1Cu);
    u32 extent = key + scaled;
    if (key == 0u) {
        const u32 node = word(rt, record + 0x18u);
        if (node == 0u) call(rt, ctx, guest::null_object_check, {0x08CAFB0Cu});
        extent = word(rt, node + 0xCu) + scaled;
    }
    call(rt, ctx, 0x08A57B54u, {frame.at(0u), list, record + 0x18u, extent});
    const u32 result = word(rt, frame.at(0u));
    if (result == 0u) call(rt, ctx, guest::null_object_check, {0x08CAFBB4u});
    call(rt, ctx, 0x08A56824u, {result, output});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// Takes the 64-bit value at a0+0x18 (low) / +0x1C (high) through 0x08B6EE4C; when its answer is <= 0 it calls 0x08B6EE80 on the
// value halved logically (plus the low bit) and 0x08B71328 on that result twice, else only 0x08B6EE80 on the value.
void func_08A5D9D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 value_hi = word(rt, record + 0x1Cu);
    const u32 value_lo = word(rt, record + 0x18u);
    const u32 answer = call(rt, ctx, 0x08B6EE4Cu, {value_lo, value_hi, 0u, 0u});
    const u32 carry = value_hi << 31;
    if (signed_of(answer) > 0) {
        call(rt, ctx, 0x08B6EE80u, {value_lo, value_hi});
        return;
    }
    const u32 half_lo = (value_lo >> 1) | carry;
    const u32 half_hi = value_hi >> 1;
    const u32 low = (value_lo & 1u) | half_lo;
    call(rt, ctx, 0x08B6EE80u, {low, half_hi});
    const u32 result_lo = given(ctx), result_hi = given_high(ctx);
    call(rt, ctx, 0x08B71328u, {result_lo, result_hi, result_lo, result_hi});
}

// a0 = self, a1 = output holder, a3 = holder. Converts the 64-bit value at self+0x18/+0x1C through 0x08B6EE4C/0x08B6EE80 (halving
// with 0x08B71328 when the answer is <= 0), divides it (0x08B6683C) by the virtual +0x50 value of the holder's object (converted
// the same way), converts the quotient (0x08B6F1B8), stores it as a long in a frame holder (0x08A5DEE8), moves it to output and
// releases both.
void func_08A5E4E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 output = argument(ctx, 1);
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 high = word(rt, self + 0x1Cu);
    const u32 low = word(rt, self + 0x18u);
    auto convert = [&](u32 lo, u32 hi) -> u64 {
        const u32 answer = call(rt, ctx, 0x08B6EE4Cu, {lo, hi, 0u, 0u});
        if (signed_of(answer) > 0) {
            call(rt, ctx, 0x08B6EE80u, {lo, hi});
            return (static_cast<u64>(given_high(ctx)) << 32) | given(ctx);
        }
        const u32 half_lo = (lo >> 1) | (hi << 31);
        const u32 half_hi = hi >> 1;
        call(rt, ctx, 0x08B6EE80u, {(lo & 1u) | half_lo, half_hi});
        const u32 result_lo = given(ctx), result_hi = given_high(ctx);
        call(rt, ctx, 0x08B71328u, {result_lo, result_hi, result_lo, result_hi});
        return (static_cast<u64>(given_high(ctx)) << 32) | given(ctx);
    };
    const u64 numerator = convert(low, high);
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB0080u});
    const u32 size_lo = call_virtual(rt, ctx, object, 0x50u, {object});
    const u32 size_hi = given_high(ctx);
    const u64 denominator = convert(size_lo, size_hi);
    const u32 quotient_lo = call(rt, ctx, 0x08B6683Cu, {static_cast<u32>(numerator), static_cast<u32>(numerator >> 32),
                                                        static_cast<u32>(denominator), static_cast<u32>(denominator >> 32)});
    const u32 quotient_hi = given_high(ctx);
    const u32 converted_lo = call(rt, ctx, 0x08B6F1B8u, {quotient_lo, quotient_hi});
    const u32 converted_hi = given_high(ctx);
    call(rt, ctx, 0x08A5DEE8u, {frame.at(0u), given(ctx), converted_lo, converted_hi});
    const u32 made = word(rt, frame.at(0u));
    if (output != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {output, made});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// a0 = self, a2 = holder of an object whose virtual +0x4C value is wrapped by 0x08A5FA8C into a frame temporary, handed to self
// through 0x08A76ABC and released; returns self.
void func_08A5FAEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 holder = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB00F8u});
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + 0x4Cu);
    give_pair(ctx, method, table);
    const u32 value = call(rt, ctx, method, {object});
    call(rt, ctx, 0x08A5FA8Cu, {frame.at(0u), value});
    call(rt, ctx, 0x08A76ABCu, {self, frame.at(0u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    give(ctx, self);
}

} // namespace st_08A554BC
} // namespace gt::game

GT_DECOMP(0x08A57930u, gt::game::st_08A554BC::func_08A57930, gt::ReturnKind::Word);
GT_DECOMP(0x08A57D74u, gt::game::st_08A554BC::func_08A57D74, gt::ReturnKind::Word);
GT_DECOMP(0x08A584B8u, gt::game::st_08A554BC::func_08A584B8, gt::ReturnKind::Word);
GT_DECOMP(0x08A58634u, gt::game::st_08A554BC::func_08A58634, gt::ReturnKind::Word);
GT_DECOMP(0x08A5B2D0u, gt::game::st_08A554BC::func_08A5B2D0, gt::ReturnKind::Word);
GT_DECOMP(0x08A5B4D8u, gt::game::st_08A554BC::func_08A5B4D8, gt::ReturnKind::Word);
GT_DECOMP(0x08A5D9D4u, gt::game::st_08A554BC::func_08A5D9D4, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08A5E4E0u, gt::game::st_08A554BC::func_08A5E4E0, gt::ReturnKind::Word);
GT_DECOMP(0x08A5FAECu, gt::game::st_08A554BC::func_08A5FAEC, gt::ReturnKind::Word);
