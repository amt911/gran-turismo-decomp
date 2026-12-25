// Structured rewrites of functions from 08B398CC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B398CC_r249 {

using namespace gt::game::structured;

namespace {

// Copies the pointer of the {table, pointer} handle at `source` into the one at `destination`, releasing the old one (count at
// +4, virtual +4 when it drops to zero) and retaining the new one.
static void assign_handle_r249(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 source) {
    const u32 old = word(rt, destination + 4u);
    if (old != 0u) {
        const u32 uses = word(rt, old + 4u) - 1u;
        put(rt, old + 4u, uses);
        if (uses == 0u) call_virtual(rt, ctx, old, 4u, {old});
    }
    const u32 next = word(rt, source + 4u);
    put(rt, destination + 4u, next);
    if (next != 0u) put(rt, next + 4u, word(rt, next + 4u) + 1u);
}

} // namespace

// (out, source, state_holder): builds a {table, pointer} handle at out and advances the state. State 0 makes a payload from
// source+0xC; state 2 builds one from source and, if the next state is 3 and byte +0xD of *source is set, a second one.
void func_08B398CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 state_holder = argument(ctx, 2);
    const u32 basic_table = 0x08CDA8F8u;
    const u32 derived_table = 0x08CDA908u;
    GuestFrame frame(ctx, 0x50u);
    const u32 held = frame.at(0x18u);
    const u32 state = word(rt, state_holder);
    put(rt, held + 4u, 0u);
    put(rt, held, derived_table);

    if (state == 0u) {
        const u32 created = call(rt, ctx, 0x08B62344u, {0x24u});
        call(rt, ctx, 0x08B39484u, {created, source + 0xCu});
        const u32 temporary = frame.at(0x10u);
        put(rt, temporary, basic_table);
        put(rt, temporary + 4u, created);
        if (created != 0u) put(rt, created + 4u, word(rt, created + 4u) + 1u);
        put(rt, temporary, derived_table);
        assign_handle_r249(rt, ctx, held, temporary);
        call(rt, ctx, 0x08C50CCCu, {temporary});
        put(rt, state_holder, call(rt, ctx, 0x08B39148u, {source}));
    } else if (state == 2u) {
        const u32 kept = call(rt, ctx, 0x08B1EB40u, {word(rt, source)});
        put(rt, state_holder, call(rt, ctx, 0x08B39148u, {source}));
        const u32 built = frame.at(8u);
        call(rt, ctx, 0x08B396D4u, {built, source, state_holder});
        assign_handle_r249(rt, ctx, held, built);
        call(rt, ctx, 0x08C50CCCu, {built});
        if (word(rt, state_holder) != 3u) {
            put(rt, state_holder, call(rt, ctx, 0x08B388D4u, {0x08CB5600u}));
            put(rt, out, derived_table);
            put(rt, out + 4u, 0u);
            call(rt, ctx, 0x08C50CCCu, {held});
            give(ctx, out);
            return;
        }
        if (u8_at(rt, word(rt, source) + 0xDu) != 0u) {
            const u32 created = call(rt, ctx, 0x08B62344u, {0x24u});
            call(rt, ctx, 0x08B39548u, {created, 4u, kept, held});
            const u32 extra = frame.at(0u);
            put(rt, extra, basic_table);
            put(rt, extra + 4u, created);
            if (created != 0u) put(rt, created + 4u, word(rt, created + 4u) + 1u);
            put(rt, extra, derived_table);
            assign_handle_r249(rt, ctx, held, extra);
            call(rt, ctx, 0x08C50CCCu, {extra});
        }
        put(rt, state_holder, call(rt, ctx, 0x08B39148u, {source}));
    }

    const u32 payload = word(rt, held + 4u);
    put(rt, out, basic_table);
    put(rt, out + 4u, payload);
    if (payload != 0u) put(rt, payload + 4u, word(rt, payload + 4u) + 1u);
    put(rt, out, derived_table);
    call(rt, ctx, 0x08C50CCCu, {held});
    give(ctx, out);
}

// (self, -, -, record, kind): when kind is 0xC, the halfword at record + 8 is below 0x20 and the signed halfword at
// record + 0xA is non-negative, tail-calls 0x08B40B48 with a1 = the first and a2 = the second.
void func_08B40BE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 3);
    give(ctx, 0xCu);
    if (argument(ctx, 4) != 0xCu) return;
    const u32 field = u16_at(rt, record + 8u);
    if (field >= 0x20u) {
        give(ctx, 0u);
        return;
    }
    const s32 offset = s16_at(rt, record + 0xAu);
    give(ctx, static_cast<u32>(offset));
    if (offset < 0) return;
    tail_call(ctx, 0x08B40B48u, {argument(ctx, 0), field, static_cast<u32>(offset), record});
}

// (self, a1, -, -, kind, -, t2, t3): when kind is 0xC, calls 0x08B3F098 on self + 0x8DC with t2, t3; a non-null record gets
// the pair from virtual +0x8C(self, 0) at +0x30 / +0x34 and is passed to 0x08B40950 with 0x2711 and a zeroed block.
void func_08B4135C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    give(ctx, 0xCu);
    if (argument(ctx, 4) != 0xCu) return;
    const u32 second = argument(ctx, 1);
    const u32 low = argument(ctx, 6);
    const u32 high = argument(ctx, 7);
    GuestFrame frame(ctx, 0x20u);
    const u32 record = call(rt, ctx, 0x08B3F098u, {self + 0x8DCu, second, low, high});
    if (record == 0u) return;
    call_virtual(rt, ctx, self, 0x8Cu, {self, 0u});
    put(rt, record + 0x30u, given(ctx));
    put(rt, record + 0x34u, given_high(ctx));
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(8u), 0u);
    call(rt, ctx, 0x08B40950u, {self, record, 0x2711u, frame.at(0u), 0xCu, 1u});
}

// (self, -, -, record, kind): when kind is 0xC, finds among the records at self + 0x454 (flag byte at +0x400, key at +0x200)
// one whose key is the halfword at record + 8, and stores the halfword at record + 0xA at +0x16 of its object.
void func_08B416B0(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0xCu);
    if (argument(ctx, 4) != 0xCu) return;
    const u32 base = argument(ctx, 0) + 0x454u;
    const u32 record = argument(ctx, 3);
    const u32 count = word(rt, base + 0x480u);
    if (count == 0u) return;
    const s32 key = s16_at(rt, record + 8u);
    for (u32 index = 0u; index != count; ++index) {
        const u32 flag = u8_at(rt, base + 0x400u + index);
        give(ctx, flag);
        if (flag == 0u) continue;
        const u32 candidate = word(rt, base + 0x200u + index * 4u);
        give(ctx, candidate);
        if (signed_of(candidate) != key) continue;
        give(ctx, index * 4u);
        if (signed_of(index) < 0) return;
        const u32 pointer = word(rt, base + index * 4u);
        give(ctx, pointer);
        if (pointer == 0u) return;
        const u32 object = word(rt, pointer);
        if (object == 0u) return;
        const u32 value = static_cast<u32>(s16_at(rt, record + 0xAu));
        give(ctx, value);
        put16(rt, object + 0x16u, value);
        return;
    }
}

// (self): clears self + 0xBC. With virtual +0xA0 nonzero, looks up the 64-bit id from the +0xB0 object's virtual +0x3C and
// flags the entry; else passes its virtual +0x1C pair to 0x08B429D0. Returns 1, or 0 with self + 0xBC = -1.
void func_08B44F40(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 lock = self + 0x12Cu;
    put(rt, self + 0xBCu, 0u);
    if (call_virtual(rt, ctx, self, 0xA0u, {self}) != 0u) {
        call(rt, ctx, guest::heap_lock, {lock});
        const u32 object = word(rt, self + 0xB0u);
        call_virtual(rt, ctx, object, 0x3Cu, {object});
        const u32 entry = call(rt, ctx, 0x08B3F098u, {self + 0x8DCu, 0u, given(ctx), given_high(ctx)});
        if (entry != 0u) {
            put8(rt, entry + 5u, 1u);
            call(rt, ctx, guest::heap_unlock, {lock});
            put8(rt, self + 0xB9u, 1u);
            give(ctx, 1u);
            return;
        }
        call(rt, ctx, guest::heap_unlock, {lock});
        put(rt, self + 0xBCu, 0xFFFFFFFFu);
        give(ctx, 0u);
        return;
    }
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(8u), 0u);
    put(rt, frame.at(0xCu), 0u);
    call(rt, ctx, guest::heap_lock, {lock});
    const u32 object = word(rt, self + 0xB0u);
    call_virtual(rt, ctx, object, 0x1Cu, {object});
    put(rt, frame.at(0xCu), given_high(ctx));
    put(rt, frame.at(8u), given(ctx));
    call(rt, ctx, guest::heap_unlock, {lock});
    if (call(rt, ctx, 0x08B429D0u, {self, 3u, frame.at(0u), 0x10u, 1u}) != 0u) {
        give(ctx, 1u);
    } else {
        put(rt, self + 0xBCu, 0xFFFFFFFFu);
        give(ctx, 0u);
    }
}

// (mode, format, value pointer): appends the GE commands for one value to the display list and returns the new list pointer
// (the float command returns the command word). Mode 2 returns 2, format >= 12 returns 0.
void func_08B57598(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 0);
    const u32 format = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    if (mode == 2u) {
        give(ctx, 2u);
        return;
    }
    if (format >= 12u) {
        give(ctx, 0u);
        return;
    }
    auto append = [&](std::initializer_list<u32> words) -> u32 {
        u32 cursor = word(rt, hot::kGuListPointer);
        for (const u32 value : words) {
            put(rt, cursor, value);
            cursor += 4u;
        }
        put(rt, hot::kGuListPointer, cursor);
        return cursor;
    };
    const u32 entry = 0x08C956F8u + format * 4u;
    // The jump table of the switch: the cases are the addresses of the original code blocks.
    switch (word(rt, entry)) {
    case 0x08B575D0u: {
        const u32 value = call(rt, ctx, 0x08B57F14u, {source});
        give(ctx, append({0x54000000u | bit_field(value, 0u, 24u)}));
        return;
    }
    case 0x08B575FCu: {
        const u32 value = call(rt, ctx, 0x08B57F14u, {source});
        give(ctx, append({0x55000000u | bit_field(value, 0u, 24u)}));
        return;
    }
    case 0x08B57628u: {
        const u32 value = call(rt, ctx, 0x08B57F14u, {source});
        give(ctx, append({0x56000000u | bit_field(value, 0u, 24u), 0x58000000u | value >> 24}));
        return;
    }
    case 0x08B57664u: {
        const u32 value = call(rt, ctx, 0x08B57F14u, {source});
        give(ctx, append({0x57000000u | bit_field(value, 0u, 24u)}));
        return;
    }
    case 0x08B57690u: {
        const u32 value = call(rt, ctx, 0x08B57F14u, {source});
        give(ctx, append({0x55000000u | bit_field(value, 0u, 24u), 0x56000000u | bit_field(value, 0u, 24u),
                          0x58000000u | value >> 24}));
        return;
    }
    case 0x08B576D8u: {
        const float converted = static_cast<float>(s32_at(rt, source));
        give_float(ctx, converted);
        const u32 command = 0x5B000000u | bit_field(bits_of(converted), 8u, 24u);
        append({command});
        give(ctx, command);
        return;
    }
    default:
        give(ctx, entry);
        return;
    }
}

} // namespace st_08B398CC_r249
} // namespace gt::game

GT_DECOMP(0x08B398CCu, gt::game::st_08B398CC_r249::func_08B398CC, gt::ReturnKind::Word);
GT_DECOMP(0x08B40BE0u, gt::game::st_08B398CC_r249::func_08B40BE0, gt::ReturnKind::Word);
GT_DECOMP(0x08B4135Cu, gt::game::st_08B398CC_r249::func_08B4135C, gt::ReturnKind::Word);
GT_DECOMP(0x08B416B0u, gt::game::st_08B398CC_r249::func_08B416B0, gt::ReturnKind::Word);
GT_DECOMP(0x08B44F40u, gt::game::st_08B398CC_r249::func_08B44F40, gt::ReturnKind::Word);
GT_DECOMP(0x08B57598u, gt::game::st_08B398CC_r249::func_08B57598, gt::ReturnKind::Word);
