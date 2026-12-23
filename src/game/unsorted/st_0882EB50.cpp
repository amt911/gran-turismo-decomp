// Structured rewrites of functions from 0882EB50 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0882EB50 {

using namespace gt::game::structured;

namespace {

// Boxes `number` in the holder at `temp`, assigns it to the array slot and releases the temporary.
static void store_integer_r501(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 number, u32 temp) {
    call(rt, ctx, 0x08A85B1Cu, {temp, number});
    if (slot != temp) call(rt, ctx, 0x08A5BAD8u, {slot, word(rt, temp)});
    call(rt, ctx, 0x08A5B9ECu, {temp});
}

// The integer of a script value (virtual +0x3C); a null value is reported first.
static u32 integer_of_r501(Runtime &rt, AllegrexContext &ctx, u32 value) {
    if (value == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9CA54u});
    return call_virtual(rt, ctx, value, 0x3Cu, {value});
}

} // namespace

// Script property of a target setting (out, self, count, args): with count > 0 writes the integer of args[0] into the target, else
// reads the target's value into `out`.
void func_0882EB50(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 args = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (count > 0) {
        const u32 holder = frame.at(8u);
        call(rt, ctx, 0x088297A8u, {holder});
        const u32 object = word(rt, holder);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9A2F8u});
        const u32 target = call(rt, ctx, 0x088294D0u, {object});
        call(rt, ctx, 0x08A5B9ECu, {holder});
        const u32 value = word(rt, args);
        if (value == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9A2B4u});
        const u32 number = call_virtual(rt, ctx, value, 0x3Cu, {value});
        call(rt, ctx, 0x0885E734u, {target, number});
        return;
    }
    const u32 holder = frame.at(4u);
    call(rt, ctx, 0x088297A8u, {holder});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9A2F8u});
    const u32 target = call(rt, ctx, 0x088294D0u, {object});
    call(rt, ctx, 0x08A5B9ECu, {holder});
    const u32 number = call(rt, ctx, 0x0885E728u, {target});
    const u32 made = frame.at(0u);
    call(rt, ctx, 0x08A85B1Cu, {made, number});
    if (out != made) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, made)});
    call(rt, ctx, 0x08A5B9ECu, {made});
}

// (out, count, value): with count > 0 loads the spec of the car `value` names and puts into `out` a text: the default one, or the
// entry of a five-name table chosen by 0x08932890.
void func_0883C5BC(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 table = 0x08C8832Cu;
    constexpr u32 empty_text = 0x08D74FD0u;
    const u32 out = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 value = argument(ctx, 2);
    const u32 name0 = word(rt, table), name1 = word(rt, table + 4u), name2 = word(rt, table + 8u);
    const u32 name3 = word(rt, table + 0xCu), name4 = word(rt, table + 0x10u);
    GuestFrame frame(ctx, 0x1D0u);
    put(rt, frame.at(0x14u), name0);
    put(rt, frame.at(0x18u), name1);
    put(rt, frame.at(0x1Cu), name2);
    put(rt, frame.at(0x20u), name3);
    put(rt, frame.at(0x24u), name4);
    give(ctx, table);
    if (count <= 0) return;
    const u32 spec = frame.at(0x28u);
    call(rt, ctx, 0x0893600Cu, {spec});
    const u64 code = call_wide(rt, ctx, 0x0883B848u, {value});
    call(rt, ctx, 0x08935B10u, {spec, argument(ctx, 1), static_cast<u32>(code), static_cast<u32>(code >> 32)});
    u32 source, text, name, allocator, scratch;
    if (call(rt, ctx, 0x08932944u, {spec}) == 0u) {
        source = frame.at(0xCu);
        text = frame.at(0x10u);
        name = 0x08C9C45Cu;
        allocator = frame.at(3u);
        scratch = frame.at(1u);
    } else {
        const u32 kind = call(rt, ctx, 0x08932890u, {spec});
        source = frame.at(4u);
        text = frame.at(8u);
        name = word(rt, frame.at(0x14u) + kind * 4u);
        allocator = frame.at(2u);
        scratch = frame.at(0u);
    }
    call(rt, ctx, 0x08B85EB8u, {source, name, allocator});
    call(rt, ctx, 0x08A6D2D4u, {text, source});
    if (out != text) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, text)});
    call(rt, ctx, 0x08A5B9ECu, {text});
    const u32 data = word(rt, source);
    const u32 rep = data - 0xCu;
    give(ctx, empty_text);
    if (rep != empty_text) {
        if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {rep, scratch});
    }
    call(rt, ctx, 0x08932448u, {spec});
}

// (out, owner, set, value): game condition property, a record of a kind and three integers. set == 0 builds [kind, [n1, n2, n3]]
// into `out` (inner array for kinds 1-4 only); otherwise fills the record from the script array `value`.
void func_088467D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 owner = argument(ctx, 1);
    const u32 set = argument(ctx, 2);
    const u32 value = argument(ctx, 3);
    GuestFrame frame(ctx, 0x70u);
    if (set == 0u) {
        const u32 holder = frame.at(0x38u);
        call(rt, ctx, 0x088458D0u, {holder, owner});
        const u32 object = word(rt, holder);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9CA90u});
        const u32 condition = call(rt, ctx, 0x08845798u, {object});
        call(rt, ctx, 0x08A5B9ECu, {holder});
        const u32 outer = frame.at(0x40u);
        const u32 record = call(rt, ctx, 0x08894100u, {condition});
        call(rt, ctx, 0x08A98C1Cu, {outer, 2u});
        store_integer_r501(rt, ctx, word(rt, word(rt, outer) + 0x14u), word(rt, record), frame.at(0x34u));
        const u32 kind = word(rt, record);
        give(ctx, signed_of(kind) < 3 ? 1u : 4u);
        if (kind >= 1u && kind <= 4u) {
            const u32 inner = frame.at(0x3Cu);
            const u32 temps = 0x30u - (kind - 1u) * 0xCu;
            call(rt, ctx, 0x08A98C1Cu, {inner, 3u});
            for (u32 i = 0u; i < 3u; ++i) {
                const u32 slot = word(rt, word(rt, inner) + 0x14u) + i * 4u;
                store_integer_r501(rt, ctx, slot, word(rt, record + 4u + i * 4u), frame.at(temps - i * 4u));
            }
            const u32 array = word(rt, outer);
            const u32 slot = word(rt, array + 0x14u) + 4u;
            give(ctx, array);
            if (slot != inner) call(rt, ctx, 0x08A5BAD8u, {slot, word(rt, inner)});
            call(rt, ctx, 0x08A5B9ECu, {inner});
        }
        if (out != outer) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, outer)});
        call(rt, ctx, 0x08A5B9ECu, {outer});
        return;
    }
    const u32 array = frame.at(0x3Cu);
    call(rt, ctx, 0x08A98674u, {array, value});
    const u32 holder = frame.at(0u);
    call(rt, ctx, 0x088458D0u, {holder, owner});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9CA90u});
    const u32 condition = call(rt, ctx, 0x08845798u, {object});
    call(rt, ctx, 0x08A5B9ECu, {holder});
    const u32 record = call(rt, ctx, 0x0889410Cu, {condition});
    const u32 kind = integer_of_r501(rt, ctx, word(rt, word(rt, word(rt, array) + 0x14u)));
    put(rt, record, kind);
    const u32 items = word(rt, word(rt, array) + 0x14u);
    const bool has_numbers = word(rt, items + 4u) != 0u;
    give(ctx, !has_numbers ? 2u : signed_of(kind) < 3 ? 1u : 4u);
    if (has_numbers && kind >= 1u && kind <= 4u) {
        const u32 inner = frame.at(0x40u);
        call(rt, ctx, 0x08A98674u, {inner, items + 4u});
        // The count is taken from the pointer as first read (even a null one), the elements from the pointer read again.
        u32 first_read = word(rt, inner);
        u32 numbers = first_read;
        if (first_read == 0u) {
            call(rt, ctx, 0x08A5BB7Cu, {0x08C9CB60u});
            numbers = word(rt, inner);
        }
        if ((signed_of(word(rt, first_read + 0x18u) - word(rt, first_read + 0x14u)) >> 2) != 0) {
            put(rt, record + 4u, integer_of_r501(rt, ctx, word(rt, word(rt, numbers + 0x14u))));
            numbers = word(rt, inner);
        }
        first_read = numbers;
        if (first_read == 0u) {
            call(rt, ctx, 0x08A5BB7Cu, {0x08C9CB60u});
            numbers = word(rt, inner);
        }
        if (static_cast<u32>(signed_of(word(rt, first_read + 0x18u) - word(rt, first_read + 0x14u)) >> 2) >= 2u) {
            put(rt, record + 8u, integer_of_r501(rt, ctx, word(rt, word(rt, numbers + 0x14u) + 4u)));
            numbers = word(rt, inner);
        }
        if (numbers == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9CB60u});
        const u32 size = static_cast<u32>(signed_of(word(rt, numbers + 0x18u) - word(rt, numbers + 0x14u)) >> 2);
        const u32 last = word(rt, inner);
        give(ctx, last);
        if (size >= 3u) put(rt, record + 0xCu, integer_of_r501(rt, ctx, word(rt, word(rt, last + 0x14u) + 8u)));
        call(rt, ctx, 0x08A5B9ECu, {inner});
    }
    call(rt, ctx, 0x08A5B9ECu, {array});
}

} // namespace st_0882EB50
} // namespace gt::game

GT_DECOMP(0x0882EB50u, gt::game::st_0882EB50::func_0882EB50, gt::ReturnKind::Void);
GT_DECOMP(0x0883C5BCu, gt::game::st_0882EB50::func_0883C5BC, gt::ReturnKind::Word);
GT_DECOMP(0x088467D4u, gt::game::st_0882EB50::func_088467D4, gt::ReturnKind::Word);
