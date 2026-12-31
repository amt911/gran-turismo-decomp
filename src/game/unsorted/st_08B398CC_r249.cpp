// Structured rewrites of functions from 08B398CC on, in address order (each was a register-style body before; same address, same behaviour).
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
GT_FUNCTION(0x08B398CCu, parse_pattern_atom, Void, (Game &game, Ptr<Object_08B398CC> out, Ptr<Object_08B388FC> source, Ptr<Object_08B396D4_2> state_holder)) {
    const u32 basic_table = methods_08CDA8F8;
    const u32 derived_table = methods_08CDA908;
    GT_FRAME(0x50u);
    const u32 held = frame.at(0x18u);
    const u32 state = state_holder->code;
    put(game, held + 4u, 0u);
    put(game, held, derived_table);

    if (state == 0u) {
        const Ptr<Object_08B38C00> created = static_cast<u32>(operator_new(game, 0x24u));
        func_08B39484(game, created, address_of(source->slot));
        const u32 temporary = frame.at(0x10u);
        put(game, temporary, basic_table);
        put(game, temporary + 4u, created);
        if (created != 0u) created->reference_count += 1u;
        put(game, temporary, derived_table);
        assign_handle_r249(game.rt, game.ctx, held, temporary);
        Class_08CDA908_destroy(game, temporary);
        state_holder->code = dispatch_token(game, source);
    } else if (state == 2u) {
        const u32 kept = func_08B1EB40(game, source->f0);
        state_holder->code = dispatch_token(game, source);
        GT_LOCAL(Object_08B395AC_2, built, 8u);
        parse_alternation(game, &built, source, state_holder);
        assign_handle_r249(game.rt, game.ctx, held, address_of(built));
        Class_08CDA908_destroy(game, pointer_cast<Object_08B39804>(&built));
        if (state_holder->code != 3u) {
            state_holder->code = report_pattern_error(game, text_08CB5600);
            out->f0 = derived_table;
            out->f4 = 0u;
            Class_08CDA908_destroy(game, held);
            return;
        }
        if (source->f0->fD != 0u) {
            const Ptr<Object_08B39548> created = static_cast<u32>(operator_new(game, 0x24u));
            func_08B39548(game, created, 4u, kept, held);
            const u32 extra = frame.at(0u);
            put(game, extra, basic_table);
            put(game, extra + 4u, created);
            if (created != 0u) created->f4 += 1u;
            put(game, extra, derived_table);
            assign_handle_r249(game.rt, game.ctx, held, extra);
            Class_08CDA908_destroy(game, extra);
        }
        state_holder->code = dispatch_token(game, source);
    }

    const Ptr<Object_08B398CC_payload> payload = word(game, held + 4u);
    out->f0 = basic_table;
    out->f4 = payload;
    if (payload != 0u) payload->f4 += 1u;
    out->f0 = derived_table;
    Class_08CDA908_destroy(game, held);
}

// (self, -, -, record, kind): when kind is 0xC, the halfword at record + 8 is below 0x20 and the signed halfword at
// record + 0xA is non-negative, tail-calls 0x08B40B48 with a1 = the first and a2 = the second.
GT_FUNCTION(0x08B40BE0u, handle_table_entry_message, Void, (Game &game, Ptr<Object_08B08450> self, u32, u32, Ptr<Object_08B40BE0_3> record, u32 kind)) {
    if (kind != 0xCu) return;
    const u32 field = record->f8;
    if (field >= 0x20u) {
        return;
    }
    const s32 offset = record->fA;
    if (offset < 0) return;
    set_table_entry(game, self, field, static_cast<u32>(offset));
}

// (self, a1, -, -, kind, -, t2, t3): when kind is 0xC, calls 0x08B3F098 on self + 0x8DC with t2, t3; a non-null record gets
// the pair from virtual +0x8C(self, 0) at +0x30 / +0x34 and is passed to 0x08B40950 with 0x2711 and a zeroed block.
GT_FUNCTION(0x08B4135Cu, stamp_and_send_element, Void, (Game &game, Ptr<Object_08B08450> self, u32 second, u32, u32, u32 kind, u32, u32 low, u32 high)) {
    if (kind != 0xCu) return;
    GT_FRAME(0x20u);
    const Ptr<Object_08B42618_1> record = find_element_by_word_pair(game, address_of(self->slot_map), second, low, high);
    if (record == 0u) return;
    const GuestResult both = call_virtual(game, self, 0x8Cu, {self, 0u});
    record->f30 = both.v0;
    record->f34 = both.v1;
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    put(game, frame.at(8u), 0u);
    send_to_entry(game, self, pointer_cast<Object_08B40950_1>(record), 0x2711u, frame.at(0u), 0xCu, 1u);
}

// (self, -, -, record, kind): when kind is 0xC, finds among the records at self + 0x454 (flag byte at +0x400, key at +0x200)
// one whose key is the halfword at record + 8, and stores the halfword at record + 0xA at +0x16 of its object.
GT_FUNCTION(0x08B416B0u, set_item_group_by_number, Void, (Game &game, Ptr<Object_08B416B0> self, u32, u32, Ptr<Object_08B416B0_3> record, u32 kind)) {
    if (kind != 0xCu) return;
    const Ptr<Object_08B416B0_base> base = address_of(self->base);
    const u32 count = base->count;
    if (count == 0u) return;
    const s32 key = record->key;
    for (u32 index = 0u; index != count; ++index) {
        const u32 flag = base->flags[index];
        if (flag == 0u) continue;
        const u32 candidate = base->candidates[index];
        if (signed_of(candidate) != key) continue;
        if (signed_of(index) < 0) return;
        const Ptr<Object_08B416B0_pointer> pointer = base->pointer_table[index];
        if (pointer == 0u) return;
        const Ptr<Object_08B416B0_object> object = pointer->f0;
        if (object == 0u) return;
        const u32 value = static_cast<u32>(record->fA);
        object->group_number = value;
        return;
    }
}

// (self): clears self + 0xBC. With virtual +0xA0 nonzero, looks up the 64-bit id from the +0xB0 object's virtual +0x3C and
// flags the entry; else passes its virtual +0x1C pair to 0x08B429D0. Returns 1, or 0 with self + 0xBC = -1.
GT_FUNCTION(0x08B44F40u, Class_08CDA9A0_flag_record_from_child_id, Word, (Game &game, Ptr<Object_08B08450> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08ACD7F4_1> lock = address_of(self->mutex);
    self->fBC = 0u;
    if (call_virtual(game, self, 0xA0u, {self}).v0 != 0u) {
        gt_libc_page_heap_heap_lock(game, lock);
        const Ptr<Object_08B46270> object = self->owner;
        const GuestResult both = call_virtual(game, object, 0x3Cu, {object});
        const Ptr<Object_08B42618_1> entry = find_element_by_word_pair(game, address_of(self->slot_map), 0u, both.v0, both.v1);
        if (entry != 0u) {
            entry->f5 = 1u;
            gt_libc_page_heap_heap_unlock(game, lock);
            self->flags[3u] = 1u;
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
    const Ptr<Object_08B46270> object = self->owner;
    const GuestResult both_2 = call_virtual(game, object, 0x1Cu, {object});
    put(game, frame.at(0xCu), both_2.v1);
    put(game, frame.at(8u), both_2.v0);
    gt_libc_page_heap_heap_unlock(game, lock);
    if (send_to_flagged_record(game, self, 3u, frame.at(0u), 0x10u, 1u) != 0u) {
        return 1u;
    } else {
        self->fBC = 0xFFFFFFFFu;
        return 0u;
    }
}

} // namespace gt::game
