// Structured rewrites of functions from 08A554BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A554BC_r08 {

using namespace gt::game::structured;

// Appends the item in holder a2 to the byte buffer at a1+0x1C (or the +0xC of a1+0x18): copies the item's data (virtual +0xDC) up to
// its position (virtual +0xD8, limited by the length at a0+0x38), then zero-fills the rest. v0 is the length on an early exit.
void func_08A554BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 buffer = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    const u32 item_holder = argument(ctx, 2);
    u32 data = 0u, position = 0u, rest = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        data = word(rt, holder + 0x1Cu);
        if (data == 0u) {
            const u32 node = word(rt, holder + 0x18u);
            if (node == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF634u});
            data = word(rt, node + 0xCu);
        }
        const u32 length = word(rt, buffer + 0x38u);
        give(ctx, length);
        if (length == 0u) return;
        const u32 item = word(rt, item_holder);
        if (item == 0u) return;
        position = length - 1u;
        const u32 at = call_virtual(rt, ctx, item, 0xD8u, {item});
        if (at < word(rt, buffer + 0x38u)) {
            const u32 again = word(rt, item_holder);
            if (again == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF60Cu});
            position = call_virtual(rt, ctx, again, 0xD8u, {again});
        }
        const u32 source = word(rt, item_holder);
        if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF60Cu});
        const u32 bytes = call_virtual(rt, ctx, source, 0xDCu, {source, 0u});
        call(rt, ctx, guest::memcpy, {data, bytes, position});
        rest = word(rt, buffer + 0x38u) - position;
    }
    tail_call(ctx, guest::memset, {data + position, 0u, rest});
}

// Picks the destination at a1+0x1C (or the +0xC of a1+0x18 when null) and, when *a2 is an object, calls its virtual +0x40 with
// (object, a1, a2) and stores the returned pair at the destination; otherwise v0 stays as the lookup left it.
void func_08A59434(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    u32 destination = word(rt, record + 0x1Cu);
    give(ctx, destination);
    GuestFrame frame(ctx, 0x10u);
    if (destination == 0u) {
        const u32 node = word(rt, record + 0x18u);
        if (node == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF934u});
        destination = word(rt, node + 0xCu);
    }
    const u32 object = word(rt, source);
    if (object == 0u) return;
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + 0x40u);
    give_pair(ctx, method, table);
    const u32 low = call(rt, ctx, method, {object, record, source});
    put(rt, destination, low);
    put(rt, destination + 4u, given_high(ctx));
}

// a0 = self, a1 = output holder, a3 = holder. Takes the word at self+0x14 modulo the virtual +0x4C value of the object *a3,
// wraps it with 0x08A5FA8C into a frame holder, moves it to a1 and releases it.
void func_08A5FF2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 output = argument(ctx, 1);
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 first = word(rt, holder);
    if (first == 0u) call(rt, ctx, guest::null_object_check, {0x08CB00F8u});
    const u32 first_table = word(rt, first);
    const u32 first_method = word(rt, first_table + 0x4Cu);
    give_pair(ctx, first_method, first_table);
    call(rt, ctx, first_method, {first});
    const u32 second = word(rt, holder);
    const u32 dividend = word(rt, self + 0x14u);
    if (second == 0u) call(rt, ctx, guest::null_object_check, {0x08CB00F8u});
    const u32 second_table = word(rt, second);
    const u32 second_method = word(rt, second_table + 0x4Cu);
    give_pair(ctx, second_method, second_table);
    const u32 divisor = call(rt, ctx, second_method, {second});
    // `divu` with no zero check: the Allegrex leaves the dividend as the remainder.
    const u32 index = divisor == 0u ? dividend : dividend % divisor;
    call(rt, ctx, 0x08A5FA8Cu, {frame.at(0u), index});
    if (output != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {output, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// Takes the 64-bit value of virtual +0x58 of the object in holder a1, makes an object from it (0x08A8B098) and stores it
// in the holder a0.
void func_08A79214(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 object = word(rt, source);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB0E38u});
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + 0x58u);
    // The table is in v0, the target in a1, and v1 is left as it was: a callee may hand any of them back.
    give(ctx, table);
    const u32 low = call(rt, ctx, method, {object, method});
    const u32 high = given_high(ctx);
    call(rt, ctx, 0x08A8B098u, {frame.at(0u), 0u, low, high});
    if (out != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// Flips the index of the table 0x08D00440, runs the 0x08B5908C / 0x08B58F84 pair, hands 0x08AFA9F8 the 0xD4-byte entry of
// self+0xFC picked by the word at +0xF8, calls the +0x18 method of the object from 0x08AFAA04, registers a name and ends in 0x08B58874.
void func_08ACF010(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 base = self + 0xFCu;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 table = 0x08D00440u;
        const u32 previous = word(rt, table + 0xCu);
        const u32 second = word(rt, table + 8u);
        const u32 step = 1u - previous;
        const u32 first = word(rt, table + step * 4u);
        put(rt, table + 0xCu, step);
        call(rt, ctx, 0x08B5908Cu, {first, second, table, previous});
        call(rt, ctx, 0x08B58F84u);
        u32 entry = base + word(rt, self + 0xF8u) * 0xD4u;
        if (u8_at(rt, base + 0x426u) != 0u) entry += 0x1A8u;
        call(rt, ctx, 0x08AFA9F8u, {entry});
        call(rt, ctx, 0x08AFAA10u, {base + 0x350u});
        const u32 object = call(rt, ctx, 0x08AFAA04u);
        call_virtual(rt, ctx, object, 0x18u, {object});
        u32 index = 0u;
        if (s32_at(rt, self + 0x18u) < 2) {
            const float scale = float_of(0x358637BDu);
            const float limit = float_of(0x3C8CA11Cu);
            const float scaled = psp_mul(static_cast<float>(s32_at(rt, self + 0xF0u)), scale);
            if (!(limit <= scaled)) index = word(rt, self + 0xF8u);
        }
        give(ctx, index << 6);
        call(rt, ctx, 0x08B571F4u, {0x08CDFA88u + (index << 6)});
    }
    tail_call(ctx, 0x08B58874u, {0x6Du});
}

// Module initialiser for (initialize (a0) 1, priority (a1) 0xFFFF): registers the 2-byte table 0x08C90808 at
// 0x08D40580 and clears 0x08D4056C and the two 0x44-byte entries from 0x08D404E4.
void func_08AD4FE8(Runtime &rt, AllegrexContext &ctx) {
    if (argument(ctx, 0) != 1u) {
        give(ctx, 1u);
        return;
    }
    if (argument(ctx, 1) != 0xFFFFu) {
        give(ctx, 0xFFFFu);
        return;
    }
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B2095Cu, {0x08D40580u, 0x08C90808u, 2u});
    const u32 block = 0x08D4056Cu;
    put(rt, block + 0x10u, 0u);
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(rt, block + offset, 0u);
    for (u32 entry = 0x08D404E4u; entry != block; entry += 0x44u) {
        for (u32 offset = 0u; offset < 0x44u; offset += 4u) put(rt, entry + offset, 0u);
    }
    give(ctx, block);
}

} // namespace st_08A554BC_r08
} // namespace gt::game

GT_DECOMP(0x08A554BCu, gt::game::st_08A554BC_r08::func_08A554BC, gt::ReturnKind::Word);
GT_DECOMP(0x08A59434u, gt::game::st_08A554BC_r08::func_08A59434, gt::ReturnKind::Word);
GT_DECOMP(0x08A5FF2Cu, gt::game::st_08A554BC_r08::func_08A5FF2C, gt::ReturnKind::Word);
GT_DECOMP(0x08A79214u, gt::game::st_08A554BC_r08::func_08A79214, gt::ReturnKind::Word);
GT_DECOMP(0x08ACF010u, gt::game::st_08A554BC_r08::func_08ACF010, gt::ReturnKind::Word);
GT_DECOMP(0x08AD4FE8u, gt::game::st_08A554BC_r08::func_08AD4FE8, gt::ReturnKind::Word);
