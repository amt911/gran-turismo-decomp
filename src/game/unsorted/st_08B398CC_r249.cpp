// Structured rewrites of functions from 08B398CC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_08B398CC_r249
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B398CC_r249;

// (out, source, state_holder): builds a {table, pointer} handle at out and advances the state. State 0 makes a payload from
// source+0xC; state 2 builds one from source and, if the next state is 3 and byte +0xD of *source is set, a second one.
GT_FUNCTION(0x08B398CCu, func_08B398CC, Void, (Game &game, u32 out, u32 source, u32 state_holder)) {
    const u32 basic_table = 0x08CDA8F8u;
    const u32 derived_table = 0x08CDA908u;
    Frame frame(game, 0x50u);
    const u32 held = frame.at(0x18u);
    const u32 state = word(game, state_holder);
    put(game, held + 4u, 0u);
    put(game, held, derived_table);

    if (state == 0u) {
        const u32 created = static_cast<u32>(func_08B62344(game, 0x24u));
        func_08B39484(game, created, source + 0xCu);
        const u32 temporary = frame.at(0x10u);
        put(game, temporary, basic_table);
        put(game, temporary + 4u, created);
        if (created != 0u) put(game, created + 4u, word(game, created + 4u) + 1u);
        put(game, temporary, derived_table);
        assign_handle_r249(game.rt, game.ctx, held, temporary);
        func_08C50CCC(game, temporary);
        put(game, state_holder, func_08B39148(game, source));
    } else if (state == 2u) {
        const u32 kept = func_08B1EB40(game, word(game, source));
        put(game, state_holder, func_08B39148(game, source));
        const u32 built = frame.at(8u);
        func_08B396D4(game, built, source, state_holder);
        assign_handle_r249(game.rt, game.ctx, held, built);
        func_08C50CCC(game, built);
        if (word(game, state_holder) != 3u) {
            put(game, state_holder, func_08B388D4(game, 0x08CB5600u));
            put(game, out, derived_table);
            put(game, out + 4u, 0u);
            func_08C50CCC(game, held);
            return;
        }
        if (u8_at(game, word(game, source) + 0xDu) != 0u) {
            const u32 created = static_cast<u32>(func_08B62344(game, 0x24u));
            func_08B39548(game, created, 4u, kept, held);
            const u32 extra = frame.at(0u);
            put(game, extra, basic_table);
            put(game, extra + 4u, created);
            if (created != 0u) put(game, created + 4u, word(game, created + 4u) + 1u);
            put(game, extra, derived_table);
            assign_handle_r249(game.rt, game.ctx, held, extra);
            func_08C50CCC(game, extra);
        }
        put(game, state_holder, func_08B39148(game, source));
    }

    const u32 payload = word(game, held + 4u);
    put(game, out, basic_table);
    put(game, out + 4u, payload);
    if (payload != 0u) put(game, payload + 4u, word(game, payload + 4u) + 1u);
    put(game, out, derived_table);
    func_08C50CCC(game, held);
}

// (self, -, -, record, kind): when kind is 0xC, the halfword at record + 8 is below 0x20 and the signed halfword at
// record + 0xA is non-negative, tail-calls 0x08B40B48 with a1 = the first and a2 = the second.
GT_FUNCTION(0x08B40BE0u, func_08B40BE0, Void, (Game &game, u32 a0, u32, u32, u32 record, u32 a4)) {
    if (a4 != 0xCu) return;
    const u32 field = u16_at(game, record + 8u);
    if (field >= 0x20u) {
        return;
    }
    const s32 offset = s16_at(game, record + 0xAu);
    if (offset < 0) return;
    func_08B40B48(game, a0, field, static_cast<u32>(offset));
}

// (self, a1, -, -, kind, -, t2, t3): when kind is 0xC, calls 0x08B3F098 on self + 0x8DC with t2, t3; a non-null record gets
// the pair from virtual +0x8C(self, 0) at +0x30 / +0x34 and is passed to 0x08B40950 with 0x2711 and a zeroed block.
GT_FUNCTION(0x08B4135Cu, func_08B4135C, Void, (Game &game, u32 self, u32 second, u32, u32, u32 a4, u32, u32 low, u32 high)) {
    if (a4 != 0xCu) return;
    Frame frame(game, 0x20u);
    const u32 record = func_08B3F098(game, self + 0x8DCu, second, low, high);
    if (record == 0u) return;
    const GuestResult both = call_virtual(game, self, 0x8Cu, {self, 0u});
    put(game, record + 0x30u, both.v0);
    put(game, record + 0x34u, both.v1);
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    put(game, frame.at(8u), 0u);
    func_08B40950(game, self, record, 0x2711u, frame.at(0u), 0xCu, 1u);
}

// (self, -, -, record, kind): when kind is 0xC, finds among the records at self + 0x454 (flag byte at +0x400, key at +0x200)
// one whose key is the halfword at record + 8, and stores the halfword at record + 0xA at +0x16 of its object.
GT_FUNCTION(0x08B416B0u, func_08B416B0, Void, (Game &game, u32 a0, u32, u32, u32 record, u32 a4)) {
    if (a4 != 0xCu) return;
    const u32 base = a0 + 0x454u;
    const u32 count = word(game, base + 0x480u);
    if (count == 0u) return;
    const s32 key = s16_at(game, record + 8u);
    for (u32 index = 0u; index != count; ++index) {
        const u32 flag = u8_at(game, base + 0x400u + index);
        if (flag == 0u) continue;
        const u32 candidate = word(game, base + 0x200u + index * 4u);
        if (signed_of(candidate) != key) continue;
        if (signed_of(index) < 0) return;
        const u32 pointer = word(game, base + index * 4u);
        if (pointer == 0u) return;
        const u32 object = word(game, pointer);
        if (object == 0u) return;
        const u32 value = static_cast<u32>(s16_at(game, record + 0xAu));
        put16(game, object + 0x16u, value);
        return;
    }
}

// (self): clears self + 0xBC. With virtual +0xA0 nonzero, looks up the 64-bit id from the +0xB0 object's virtual +0x3C and
// flags the entry; else passes its virtual +0x1C pair to 0x08B429D0. Returns 1, or 0 with self + 0xBC = -1.
GT_FUNCTION(0x08B44F40u, func_08B44F40, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 lock = self + 0x12Cu;
    put(game, self + 0xBCu, 0u);
    if (call_virtual(game, self, 0xA0u, {self}).v0 != 0u) {
        gt_libc_page_heap_heap_lock(game, lock);
        const u32 object = word(game, self + 0xB0u);
        const GuestResult both = call_virtual(game, object, 0x3Cu, {object});
        const u32 entry = func_08B3F098(game, self + 0x8DCu, 0u, both.v0, both.v1);
        if (entry != 0u) {
            put8(game, entry + 5u, 1u);
            gt_libc_page_heap_heap_unlock(game, lock);
            put8(game, self + 0xB9u, 1u);
            return 1u;
        }
        gt_libc_page_heap_heap_unlock(game, lock);
        put(game, self + 0xBCu, 0xFFFFFFFFu);
        return 0u;
    }
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    put(game, frame.at(8u), 0u);
    put(game, frame.at(0xCu), 0u);
    gt_libc_page_heap_heap_lock(game, lock);
    const u32 object = word(game, self + 0xB0u);
    const GuestResult both_2 = call_virtual(game, object, 0x1Cu, {object});
    put(game, frame.at(0xCu), both_2.v1);
    put(game, frame.at(8u), both_2.v0);
    gt_libc_page_heap_heap_unlock(game, lock);
    if (func_08B429D0(game, self, 3u, frame.at(0u), 0x10u, 1u) != 0u) {
        return 1u;
    } else {
        put(game, self + 0xBCu, 0xFFFFFFFFu);
        return 0u;
    }
}

// (mode, format, value pointer): appends the GE commands for one value to the display list and returns the new list pointer
// (the float command returns the command word). Mode 2 returns 2, format >= 12 returns 0.
GT_FUNCTION(0x08B57598u, func_08B57598, Word, (Game &game, u32 mode, u32 format, u32 source)) {
    Frame frame(game, 0x10u);
    if (mode == 2u) {
        return 2u;
    }
    if (format >= 12u) {
        return 0u;
    }
    auto append = [&](std::initializer_list<u32> words) -> u32 {
        u32 cursor = word(game, hot::kGuListPointer);
        for (const u32 value : words) {
            put(game, cursor, value);
            cursor += 4u;
        }
        put(game, hot::kGuListPointer, cursor);
        return cursor;
    };
    const u32 entry = 0x08C956F8u + format * 4u;
    // The jump table of the switch: the cases are the addresses of the original code blocks.
    switch (word(game, entry)) {
    case 0x08B575D0u: {
        const u32 value = func_08B57F14(game, source);
        return append({0x54000000u | bit_field(value, 0u, 24u)});
    }
    case 0x08B575FCu: {
        const u32 value = func_08B57F14(game, source);
        return append({0x55000000u | bit_field(value, 0u, 24u)});
    }
    case 0x08B57628u: {
        const u32 value = func_08B57F14(game, source);
        return append({0x56000000u | bit_field(value, 0u, 24u), 0x58000000u | value >> 24});
    }
    case 0x08B57664u: {
        const u32 value = func_08B57F14(game, source);
        return append({0x57000000u | bit_field(value, 0u, 24u)});
    }
    case 0x08B57690u: {
        const u32 value = func_08B57F14(game, source);
        return append({0x55000000u | bit_field(value, 0u, 24u), 0x56000000u | bit_field(value, 0u, 24u),
                          0x58000000u | value >> 24});
    }
    case 0x08B576D8u: {
        const float converted = static_cast<float>(s32_at(game, source));
        const u32 command = 0x5B000000u | bit_field(bits_of(converted), 8u, 24u);
        append({command});
        return command;
    }
    default:
        return entry;
    }
}

} // namespace gt::game
