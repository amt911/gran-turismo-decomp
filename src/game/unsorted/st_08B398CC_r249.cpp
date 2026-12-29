// Structured rewrites of functions from 08B398CC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D6C.hpp"
#include "gt/globals/08C95.hpp"
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CDA.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/08B4.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "gt/render/commands.hpp"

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
using render::Command;
using namespace st_08B398CC_r249;

// (out, source, state_holder): builds a {table, pointer} handle at out and advances the state. State 0 makes a payload from
// source+0xC; state 2 builds one from source and, if the next state is 3 and byte +0xD of *source is set, a second one.
GT_FUNCTION(0x08B398CCu, func_08B398CC, Void, (Game &game, Ptr<Object_08B398CC> out, Ptr<Object_08B388FC> source, Ptr<Object_08B396D4_2> state_holder)) {
    const u32 basic_table = methods_08CDA8F8;
    const u32 derived_table = methods_08CDA908;
    GT_FRAME(0x50u);
    const u32 held = frame.at(0x18u);
    const u32 state = state_holder->f0;
    put(game, held + 4u, 0u);
    put(game, held, derived_table);

    if (state == 0u) {
        const Ptr<Object_08B38C00> created = static_cast<u32>(func_08B62344(game, 0x24u));
        func_08B39484(game, created, address_of(source->fC));
        const u32 temporary = frame.at(0x10u);
        put(game, temporary, basic_table);
        put(game, temporary + 4u, created);
        if (created != 0u) created->f4 += 1u;
        put(game, temporary, derived_table);
        assign_handle_r249(game.rt, game.ctx, held, temporary);
        func_08C50CCC(game, temporary);
        state_holder->f0 = func_08B39148(game, source);
    } else if (state == 2u) {
        const u32 kept = func_08B1EB40(game, source->f0);
        state_holder->f0 = func_08B39148(game, source);
        GT_LOCAL(Object_08B395AC_2, built, 8u);
        func_08B396D4(game, &built, source, state_holder);
        assign_handle_r249(game.rt, game.ctx, held, address_of(built));
        func_08C50CCC(game, pointer_cast<Object_08B39804>(&built));
        if (state_holder->f0 != 3u) {
            state_holder->f0 = func_08B388D4(game, text_08CB5600);
            out->f0 = derived_table;
            out->f4 = 0u;
            func_08C50CCC(game, held);
            return;
        }
        if (source->f0->fD != 0u) {
            const Ptr<Object_08B39548> created = static_cast<u32>(func_08B62344(game, 0x24u));
            func_08B39548(game, created, 4u, kept, held);
            const u32 extra = frame.at(0u);
            put(game, extra, basic_table);
            put(game, extra + 4u, created);
            if (created != 0u) created->f4 += 1u;
            put(game, extra, derived_table);
            assign_handle_r249(game.rt, game.ctx, held, extra);
            func_08C50CCC(game, extra);
        }
        state_holder->f0 = func_08B39148(game, source);
    }

    const Ptr<Object_08B398CC_payload> payload = word(game, held + 4u);
    out->f0 = basic_table;
    out->f4 = payload;
    if (payload != 0u) payload->f4 += 1u;
    out->f0 = derived_table;
    func_08C50CCC(game, held);
}

// (self, -, -, record, kind): when kind is 0xC, the halfword at record + 8 is below 0x20 and the signed halfword at
// record + 0xA is non-negative, tail-calls 0x08B40B48 with a1 = the first and a2 = the second.
GT_FUNCTION(0x08B40BE0u, func_08B40BE0, Void, (Game &game, Ptr<Object_08B08450> a0, u32, u32, Ptr<Object_08B40BE0_3> record, u32 a4)) {
    if (a4 != 0xCu) return;
    const u32 field = record->f8;
    if (field >= 0x20u) {
        return;
    }
    const s32 offset = record->fA;
    if (offset < 0) return;
    func_08B40B48(game, a0, field, static_cast<u32>(offset));
}

// (self, a1, -, -, kind, -, t2, t3): when kind is 0xC, calls 0x08B3F098 on self + 0x8DC with t2, t3; a non-null record gets
// the pair from virtual +0x8C(self, 0) at +0x30 / +0x34 and is passed to 0x08B40950 with 0x2711 and a zeroed block.
GT_FUNCTION(0x08B4135Cu, func_08B4135C, Void, (Game &game, Ptr<Object_08B08450> self, u32 second, u32, u32, u32 a4, u32, u32 low, u32 high)) {
    if (a4 != 0xCu) return;
    GT_FRAME(0x20u);
    const Ptr<Object_08B42618_1> record = func_08B3F098(game, address_of(self->f8DC), second, low, high);
    if (record == 0u) return;
    const GuestResult both = call_virtual(game, self, 0x8Cu, {self, 0u});
    record->f30 = both.v0;
    record->f34 = both.v1;
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    put(game, frame.at(8u), 0u);
    func_08B40950(game, self, pointer_cast<Object_08B40950_1>(record), 0x2711u, frame.at(0u), 0xCu, 1u);
}

// (self, -, -, record, kind): when kind is 0xC, finds among the records at self + 0x454 (flag byte at +0x400, key at +0x200)
// one whose key is the halfword at record + 8, and stores the halfword at record + 0xA at +0x16 of its object.
GT_FUNCTION(0x08B416B0u, func_08B416B0, Void, (Game &game, Ptr<Object_08B416B0> a0, u32, u32, Ptr<Object_08B416B0_3> record, u32 a4)) {
    if (a4 != 0xCu) return;
    const Ptr<Object_08B416B0_base> base = address_of(a0->f454);
    const u32 count = base->f480;
    if (count == 0u) return;
    const s32 key = record->f8;
    for (u32 index = 0u; index != count; ++index) {
        const u32 flag = base->f400[index];
        if (flag == 0u) continue;
        const u32 candidate = base->f200[index];
        if (signed_of(candidate) != key) continue;
        if (signed_of(index) < 0) return;
        const Ptr<Object_08B416B0_pointer> pointer = base->f0[index];
        if (pointer == 0u) return;
        const Ptr<Object_08B416B0_object> object = pointer->f0;
        if (object == 0u) return;
        const u32 value = static_cast<u32>(record->fA);
        object->f16 = value;
        return;
    }
}

// (self): clears self + 0xBC. With virtual +0xA0 nonzero, looks up the 64-bit id from the +0xB0 object's virtual +0x3C and
// flags the entry; else passes its virtual +0x1C pair to 0x08B429D0. Returns 1, or 0 with self + 0xBC = -1.
GT_FUNCTION(0x08B44F40u, func_08B44F40, Word, (Game &game, Ptr<Object_08B08450> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08ACD7F4_1> lock = address_of(self->f12C);
    self->fBC = 0u;
    if (call_virtual(game, self, 0xA0u, {self}).v0 != 0u) {
        gt_libc_page_heap_heap_lock(game, lock);
        const Ptr<Object_08B46270> object = self->fB0;
        const GuestResult both = call_virtual(game, object, 0x3Cu, {object});
        const Ptr<Object_08B42618_1> entry = func_08B3F098(game, address_of(self->f8DC), 0u, both.v0, both.v1);
        if (entry != 0u) {
            entry->f5 = 1u;
            gt_libc_page_heap_heap_unlock(game, lock);
            self->fB6[3u] = 1u;
            return 1u;
        }
        gt_libc_page_heap_heap_unlock(game, lock);
        self->fBC = 0xFFFFFFFFu;
        return 0u;
    }
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    put(game, frame.at(8u), 0u);
    put(game, frame.at(0xCu), 0u);
    gt_libc_page_heap_heap_lock(game, lock);
    const Ptr<Object_08B46270> object = self->fB0;
    const GuestResult both_2 = call_virtual(game, object, 0x1Cu, {object});
    put(game, frame.at(0xCu), both_2.v1);
    put(game, frame.at(8u), both_2.v0);
    gt_libc_page_heap_heap_unlock(game, lock);
    if (func_08B429D0(game, self, 3u, frame.at(0u), 0x10u, 1u) != 0u) {
        return 1u;
    } else {
        self->fBC = 0xFFFFFFFFu;
        return 0u;
    }
}

// (mode, format, value pointer): appends the GE commands for one value to the display list and returns the new list pointer
// (the float command returns the command word). Mode 2 returns 2, format >= 12 returns 0.
GT_FUNCTION(0x08B57598u, func_08B57598, Word, (Game &game, u32 mode, u32 format, Ptr<Object_08B57598_2> source)) {
    GT_FRAME(0x10u);
    if (mode == 2u) {
        return 2u;
    }
    if (format >= 12u) {
        return 0u;
    }
    auto append = [&](std::initializer_list<u32> words) -> u32 {
        const Ptr<render::List> list = render_state->list;
        u32 count = 0u;
        for (const u32 value : words) list->word[count++] = value;
        render_state->list = list + 4u * count;
        return list + 4u * count;
    };
    const Ptr<u32> entry = methods_08C956F8 + format * 4u;
    // The jump table of the switch: the cases are the addresses of the original code blocks.
    switch (*entry) {
    case 0x08B575D0u: {
        const u32 value = func_08B57F14(game, source);
        return append({render::command(Command::MaterialEmitted, value)});
    }
    case 0x08B575FCu: {
        const u32 value = func_08B57F14(game, source);
        return append({render::command(Command::MaterialAmbient, value)});
    }
    case 0x08B57628u: {
        const u32 value = func_08B57F14(game, source);
        return append({render::command(Command::MaterialDiffuse, value), render::command(Command::MaterialAlpha, value >> 24)});
    }
    case 0x08B57664u: {
        const u32 value = func_08B57F14(game, source);
        return append({render::command(Command::MaterialSpecular, value)});
    }
    case 0x08B57690u: {
        const u32 value = func_08B57F14(game, source);
        return append({render::command(Command::MaterialAmbient, value), render::command(Command::MaterialDiffuse, value),
                          render::command(Command::MaterialAlpha, value >> 24)});
    }
    case 0x08B576D8u: {
        const float converted = static_cast<float>(signed_of(source->f0));
        const u32 command = render::command(Command::MaterialShine, converted);
        append({command});
        return command;
    }
    default:
        return entry;
    }
}

} // namespace gt::game
