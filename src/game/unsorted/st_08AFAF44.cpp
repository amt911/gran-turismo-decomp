// Structured rewrites of functions from 08AFAF44 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AFAF44 {

using namespace gt::game::structured;

namespace {

// The caller's stack pointer (the word at entry sp holds the caller's first stack argument).
static u32 stack_pointer_400(AllegrexContext &ctx) {
    return ctx.gpr[29];
}

} // namespace

// Prepares the object self: runs virtual +0x14 with the caller's arguments, stores the config fields, calls the
// preparer at self+0x2C with 0x08B52B70, and on success stores a1/a2 and runs virtual +0x34. Returns 1 when prepared.
void func_08AFAF44(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    const u32 arg4 = argument(ctx, 4);
    const u32 arg5 = argument(ctx, 5);
    const u32 arg6 = argument(ctx, 6);
    const u32 arg7 = argument(ctx, 7);
    GuestFrame frame(ctx, 0x30u);
    call_virtual(rt, ctx, self, 0x14u, {self, first, second, third, arg4, arg5, arg6, arg7});
    put(rt, self + 0x28u, static_cast<s32>(arg5) < 2 ? 0u : arg5);
    put(rt, self + 0xCu, arg4);
    put(rt, frame.at(0u), arg6);
    const u32 result = call(rt, ctx, 0x08B52B70u, {self + 0x2Cu, first, second, third, arg4, arg5, 0u, 0u});
    const u32 prepared = result != 0u ? 1u : 0u;
    if (prepared != 0u) {
        put(rt, self + 4u, first);
        put(rt, self + 8u, second);
        call_virtual(rt, ctx, self, 0x34u, {self, 0u, 0u, first, second});
    }
    give(ctx, prepared);
}

// Constructor for self: runs 0x08AFB360(self), sets the vtable to 0x08CD77F0 and tail-calls 0x08B52B48(self + 0x2C).
void func_08AFB4E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08AFB360u, {self});
        put(rt, self, 0x08CD77F0u);
    }
    tail_call(ctx, 0x08B52B48u, {self + 0x2Cu});
}

// Walks the linked list starting at the halfword index in self + 0xEC (table at list + 0x44, 8 bytes per link),
// calling 0x08B016F4(list, link) for each link, then sets self + 0xEC to -1.
void func_08AFD994(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 list = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    const s32 index = s16_at(rt, self + 0xECu);
    if (index < 0) return;
    const u32 table_slot = list + 0x44u;
    u32 link = word(rt, table_slot) + (static_cast<u32>(index) << 3);
    while (link != 0u) {
        const s32 halfword = s16_at(rt, link + 6u);
        u32 next = 0u;
        if (halfword >= 0) next = word(rt, table_slot) + (static_cast<u32>(halfword) << 3);
        call(rt, ctx, 0x08B016F4u, {list, link});
        link = next;
    }
    put16(rt, self + 0xECu, 0xFFFFu);
    give(ctx, 0xFFFFFFFFu);
}

// Builds count 16-byte entries at list from the table at self + 0xD8 (slice a3); returns the stack word at 0xE8.
// a0 = self, a1 = destination, a2 = index, a3 = slice, t0 = list, t1 = count, t2 = kind, t3 = other; stack: +0xE0..+0xEC.
void func_08AFDA58(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arg1 = argument(ctx, 1);
    const u32 arg2 = argument(ctx, 2);
    const u32 slice = argument(ctx, 3);
    u32 list = argument(ctx, 4);
    const s32 count = static_cast<s32>(argument(ctx, 5));
    const u32 kind = argument(ctx, 6);
    const u32 other = argument(ctx, 7);
    GuestFrame frame(ctx, 0xE0u);
    const u32 sp = frame.at(0u);
    put(rt, sp + 0x98u, slice);
    put(rt, sp + 0x90u, arg1);
    put(rt, sp + 0x94u, arg2);
    put(rt, sp + 0x9Cu, kind);
    const u32 base = word(rt, self + 0xD8u) + slice * 0x200u + 0x80u;
    if (count > 0) {
        for (u32 i = 0u;; ++i) {
            const u32 slot = call(rt, ctx, 0x08B03170u, {base, word(rt, sp + 0x9Cu), list, sp + 0x18u});
            if (static_cast<s32>(slot) >= 0) {
                put(rt, sp + 0x14u, list);
                const GuestResult object = call_full(rt, ctx, 0x08C46034u, {self, sp + 0x14u});
                put(rt, sp + 0x84u, object.v1);
                put(rt, sp + 0x38u, object.v1);
                put(rt, sp + 0x80u, object.v0);
                put(rt, sp + 0x34u, object.v0);
                const u32 vector = word(rt, object.v1);
                put_float(rt, sp + 0x6Cu, float_at(rt, vector));
                put_float(rt, sp + 0x70u, float_at(rt, vector + 4u));
                put_float(rt, sp + 0x74u, float_at(rt, vector + 8u));
                call(rt, ctx, 0x08BAC284u, {sp + 0x48u, object.v0, sp + 0x6Cu});
                const GuestResult placed = call_full(rt, ctx, 0x08BDCCB8u, {sp + 0x48u, self + 0x20u});
                put(rt, sp + 0x84u, placed.v1);
                put(rt, sp + 0x30u, placed.v1);
                put(rt, sp + 0x80u, placed.v0);
                put(rt, sp + 0x2Cu, placed.v0);
                call(rt, ctx, 0x08BAE2FCu, {sp + 0x54u, placed.v0, placed.v1});
                const u32 item = call(rt, ctx, 0x08C45D8Cu, {base + (slot << 4) + 0xE0u});
                const GuestResult located = call_full(rt, ctx, 0x08BAE278u, {self, item});
                put(rt, sp + 0x28u, located.v1);
                put(rt, sp + 0x84u, located.v1);
                put(rt, sp + 0x24u, located.v0);
                put(rt, sp + 0x80u, located.v0);
                const GuestResult source = call_full(rt, ctx, 0x08BAE28Cu, {sp + 0x24u});
                put(rt, sp + 0x10u, source.v0);
                call(rt, ctx, 0x08BAC284u, {sp + 0x6Cu, word(rt, source.v0), word(rt, source.v0 + 4u)});
                call(rt, ctx, 0x08BAE364u, {sp + 0x60u, sp + 0x6Cu});
                const GuestResult oriented = call_full(rt, ctx, 0x08BAC270u, {sp + 0x54u, other + 0x20u});
                put(rt, sp + 0x80u, oriented.v0);
                put(rt, sp + 0x84u, oriented.v1);
                put(rt, sp + 0x1Cu, oriented.v0);
                put(rt, sp + 0x20u, oriented.v1);
                call(rt, ctx, 0x08BAC428u, {sp + 0x3Cu, oriented.v0, oriented.v1});
                put(rt, sp + 0x00u, word(rt, sp + 0xE4u));
                put(rt, sp + 0x04u, i);
                put(rt, sp + 0x08u, sp + 0x3Cu);
                put(rt, sp + 0x0Cu, sp + 0x60u);
                const u32 made = call(rt, ctx, 0x08B01F0Cu,
                                      {word(rt, sp + 0x90u), sp + 0xE8u, 1u, word(rt, sp + 0x94u),
                                       word(rt, sp + 0x98u), slot, sp + 0x48u, word(rt, sp + 0xE0u)});
                if (made == 0u) break;
                put_float(rt, made + 0x30u, float_at(rt, sp + 0x18u));
                const u32 first = word(rt, self + 0xD8u);
                const u32 second = word(rt, other + 0xD8u);
                const float sum_y = float_at(rt, first + 0x68u) + float_at(rt, second + 0x68u);
                const float sum_x = float_at(rt, first + 0x64u) + float_at(rt, second + 0x64u);
                put_float(rt, made + 0x24u, sum_y * 0.5f);
                put_float(rt, made + 0x28u, sum_x * 0.5f);
                const u32 first2 = word(rt, self + 0xD8u);
                const u32 second2 = word(rt, other + 0xD8u);
                put_float(rt, made + 0x2Cu, float_at(rt, first2 + 0x6Cu) * float_at(rt, second2 + 0x6Cu));
                const u32 flags = word(rt, sp + 0xECu);
                put(rt, flags, word(rt, flags) | (1u << (i & 31u)));
            }
            list += 0x10u;
            if (static_cast<u32>(count) == i + 1u) break;
        }
    }
    give(ctx, word(rt, sp + 0xE8u));
}

// Builds two stack keys and writes the 16-byte key of each record of the block at word(self+0xD8) + index*0x200 + 0x80
// into destination. a0 = self, a1 = destination, a2 = index, a3 = second, t0 = argument. Returns the record count.
void func_08B0066C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 destination = argument(ctx, 1);
    const u32 index = argument(ctx, 2);
    const u32 second = argument(ctx, 3);
    const u32 argument_value = argument(ctx, 4);
    GuestFrame frame(ctx, 0x90u);
    const GuestResult key = call_full(rt, ctx, 0x08C45F08u, {second, argument_value});
    put(rt, frame.at(0x60u), key.v0);
    put(rt, frame.at(0x64u), key.v1);
    put(rt, frame.at(0xCu), key.v0);
    put(rt, frame.at(0x10u), key.v1);
    call(rt, ctx, 0x08C46184u, {frame.at(0x14u), key.v0, key.v1});
    const u32 record = word(rt, self + 0xD8u) + index * 0x200u + 0x80u;
    const u32 end = record + bit_field(word(rt, record + 0x1FCu), 8, 4) * 16u;
    put(rt, frame.at(0u), record);
    if (end != record) {
        u32 current = record;
        while (current != end) {
            const u32 item = call(rt, ctx, 0x08C45D84u, {frame.at(0u)});
            const GuestResult copy = call_full(rt, ctx, 0x08C45F1Cu, {frame.at(0x14u), item});
            put(rt, frame.at(4u), copy.v0);
            put(rt, frame.at(8u), copy.v1);
            put(rt, frame.at(0x60u), copy.v0);
            put(rt, frame.at(0x64u), copy.v1);
            call(rt, ctx, 0x08C46A5Cu, {destination, copy.v0, copy.v1});
            destination += 0x10u;
            current = word(rt, frame.at(0u)) + 0x10u;
            put(rt, frame.at(0u), current);
        }
    }
    give(ctx, bit_field(word(rt, record + 0x1FCu), 8, 4));
}

// Runs 0x08B01070(target, self), sets the target's half +6 to self's half +0x50, records the target's index in the
// table at self + 0x58 into self's +0x50 (and +0x52 when +0x50 was -1) and bumps the counter at +0x54. Returns the count.
void func_08B016F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B01070u, {target, self});
    const u32 slot = self + 0x50u;
    put16(rt, target + 6u, static_cast<u32>(s16_at(rt, slot)));
    u32 index = 0xFFFFFFFFu;
    if (target != 0u) {
        const u32 difference = target - word(rt, word(rt, self + 0x58u));
        index = static_cast<u32>(static_cast<s16>(static_cast<s32>(difference) >> 3));
    }
    if (s16_at(rt, slot) == -1) put16(rt, slot + 2u, index);
    put16(rt, slot, index);
    const u32 count = word(rt, slot + 4u) + 1u;
    put(rt, slot + 4u, count);
    give(ctx, count);
}

// Sets bit 0x80 of the entry's halfword at +0xE2 (entries of 0xF0 bytes from word(self)); when the bit was clear it
// resolves the entry through 0x08C46E38 and updates self+0x2C with 0x08C46DDC if it changed. Returns the halfword.
void func_08B01778(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0u), index);
    const u32 entry = word(rt, self) + index * 0xF0u;
    u32 result = u16_at(rt, entry + 0xE2u) & 0x80u;
    if (result == 0u) {
        const u32 value = call(rt, ctx, 0x08C46E38u, {word(rt, self + 0x2Cu), word(rt, self + 0x30u), frame.at(0u)});
        if (value != word(rt, self + 0x30u)) {
            call(rt, ctx, 0x08C46DDCu, {self + 0x2Cu, value});
        }
        result = u16_at(rt, entry + 0xE2u) | 0x80u;
        put16(rt, entry + 0xE2u, result);
    }
    give(ctx, result);
}

} // namespace st_08AFAF44
} // namespace gt::game

GT_DECOMP(0x08AFAF44u, gt::game::st_08AFAF44::func_08AFAF44, gt::ReturnKind::Word);
GT_DECOMP(0x08AFB4E8u, gt::game::st_08AFAF44::func_08AFB4E8, gt::ReturnKind::Word);
GT_DECOMP(0x08AFD994u, gt::game::st_08AFAF44::func_08AFD994, gt::ReturnKind::Word);
GT_DECOMP(0x08AFDA58u, gt::game::st_08AFAF44::func_08AFDA58, gt::ReturnKind::Word);
GT_DECOMP(0x08B0066Cu, gt::game::st_08AFAF44::func_08B0066C, gt::ReturnKind::Word);
GT_DECOMP(0x08B016F4u, gt::game::st_08AFAF44::func_08B016F4, gt::ReturnKind::Word);
GT_DECOMP(0x08B01778u, gt::game::st_08AFAF44::func_08B01778, gt::ReturnKind::Word);
