// Structured rewrites of functions from 08A1F8FC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CAA.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08A3.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A1F8FC {

using namespace gt::game::structured;

namespace {

// Shared shape of 0x08A225B0 and 0x08A22C08 (a0 = result holder, a2 = count, a3 = slot holding a value object; 0x08A22050 gets the target):
// with count > 0 passes the value's virtual +0x54 to `setter` on target+0x14, otherwise wraps what `getter` reads there in a new float object.
static void property_apply_r511(Runtime &rt, AllegrexContext &ctx, u32 setter, u32 getter) {
    const u32 out = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 slot = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08A22050u, {frame.at(4u), argument(ctx, 1), argument(ctx, 2), slot});
    const u32 target = word(rt, frame.at(4u));
    if (target == 0u) call(rt, ctx, guest::null_object_check, {text_08CAAA84});
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
    const u32 property = target + 0x14u;
    if (count > 0) {
        const u32 object = word(rt, slot);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {text_08CAAA48});
        const u32 table = word(rt, object);
        const u32 method = word(rt, table + 0x54u);
        give_pair(ctx, method, table);
        const float value = call_float(rt, ctx, method, {object});
        call(rt, ctx, setter, {property}, {value});
        return;
    }
    const float current = call_float(rt, ctx, getter, {property});
    call(rt, ctx, guest::new_float_object, {frame.at(0u)}, {current});
    if (out != frame.at(0u)) call(rt, ctx, guest::holder_reset, {out, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

} // namespace

} // namespace st_08A1F8FC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A1F8FC;

// (out, count, slot): with count > 0, formats the slot object's virtual +0x40 (instances of the class of 0x08A82A5C) or +0x3C value
// into a temporary string and assigns it to `out` as a new object.
GT_FUNCTION(0x08A1F8FCu, MAX_LAPTIME1000_GetMoneyString, Void, (Game &game, u32 out, s32 count, Ptr<Object_08A1F8FC_2> slot)) {
    GT_FRAME(0xA0u);
    if (count <= 0) return;
    const u32 value = slot->f0;
    if (value == 0u) gt_core_null_object_check(game);
    const u32 type = hLong_the_class(game);
    const bool is_instance = gt_game_isInstanceOf(game, value, type) != 0u;
    const u32 object = slot->f0;
    if (object == 0u) gt_core_null_object_check(game);
    GT_LOCAL(u8, text, 0xCu);
    if (is_instance) {
        const GuestResult both = call_virtual(game, object, 0x40u, {object});
        const u32 low = both.v0;
        const u32 high = both.v1;
        format_money_string(game, low, high, &text, 0x80u);
    } else {
        const u32 number = call_virtual(game, object, 0x3Cu, {object}).v0;
        func_08ABE760(game, number, &text, 0x80u);
    }
    GT_LOCAL(u32, string, 4u);
    GT_LOCAL(u32, holder, 8u);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&string), &text, frame.at(1u));
    StringObject_make(game, &holder, &string);
    if (out != address_of(holder)) gt_core_holder_reset(game, out, holder);
    gt_core_holder_destroy(game, &holder);
    const u32 characters = string;
    const u32 header = characters - 0xCu;
    if (header == &g_empty_string_sentinel) {  // the shared empty string is never released
        return;
    }
    if (signed_of(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu)) <= 0) {
        String_free_block(game, header);
    }
}

// (-, -, count, objects): with count >= 4, passes the virtual +0x3C value of each of the first four objects to 0x08B0997C
// with its index, on the receiver held at 0x08CF6648.
GT_FUNCTION(0x08A2E128u, MPDINetwork_setupTimeout, Void, (Game &game, u32, u32, s32 count, Ptr<u32> objects)) {
    if (count < 4) return;
    Ptr<Object_08B0997C> receiver = 0u;
    u32 value = 0u;
    {
        GT_FRAME(0x20u);
        for (u32 index = 0u; index < 4u; ++index) {
            const u32 object = objects[index];
            receiver = g_pdi_network;  // read before the null check
            if (object == 0u) gt_core_null_object_check(game);
            value = call_virtual(game, object, 0x3Cu, {object}).v0;
            if (index < 3u) set_timeout(game, receiver, index, value);
        }
    }
    set_timeout(game, receiver, 3u, value);
}

// (result holder, object ref): makes a second object with 0x08A3F988, copies the member +0x14 (through its virtual +0x10)
// and the 0xED bytes at +0x18 from the source into it, and returns it in the holder.
GT_FUNCTION(0x08A3FE08u, mGamePort_data, Word, (Game &game, u32 out, u32 source_reference)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, source_holder, 0u);
    GT_LOCAL(u32, clone_holder, 4u);
    mGamePort_holder_from_2(game, &source_holder, source_reference);
    mGameInputData_new_object_2(game, &clone_holder);
    const Ptr<Object_08A3FE08_source> source = source_holder;
    Ptr<Object_08A3FE08_clone> clone = clone_holder;
    if (source == 0u) {
        gt_core_null_object_check(game);
        clone = clone_holder;
    }
    if (clone == 0u) gt_core_null_object_check(game);
    const u32 member = source->f14;
    const u32 copied_member = call_virtual(game, member, 0x10u, {member}).v0;
    u32 from = source + 0x18u;
    u32 to = clone + 0x18u;
    const bool aligned = ((from | to) & 3u) == 0u;
    clone->f14 = copied_member;
    if (aligned) {
        for (const u32 end = source + 0xF8u; from != end; from += 0x10u, to += 0x10u) {
            const u32 first = word(game, from);
            const u32 second = word(game, from + 4u);
            const u32 third = word(game, from + 8u);
            const u32 fourth = word(game, from + 0xCu);
            put(game, to, first);
            put(game, to + 4u, second);
            put(game, to + 8u, third);
            put(game, to + 0xCu, fourth);
        }
        const u32 first = word(game, from);
        const u32 second = word(game, from + 4u);
        const u32 third = word(game, from + 8u);
        put(game, to, first);
        put(game, to + 4u, second);
        put(game, to + 8u, third);
        put8(game, to + 0xCu, u8_at(game, from + 0xCu));
    } else {
        for (const u32 end = source + 0x100u; from != end; from += 8u, to += 8u) {
            const u32 first = u16_at(game, from);
            const u32 second = u16_at(game, from + 2u);
            const u32 third = u16_at(game, from + 4u);
            const u32 fourth = u16_at(game, from + 6u);
            put16(game, to, first);
            put16(game, to + 2u, second);
            put16(game, to + 4u, third);
            put16(game, to + 6u, fourth);
        }
        const u32 first = u16_at(game, from);
        const u32 second = u16_at(game, from + 2u);
        put16(game, to, first);
        put16(game, to + 2u, second);
        put8(game, to + 4u, u8_at(game, from + 4u));
    }
    if (out != address_of(clone_holder)) gt_core_holder_reset(game, out, clone_holder);
    gt_core_holder_destroy(game, &clone_holder);
    return gt_core_holder_destroy(game, &source_holder);
}

// (object, list, slot): with an empty slot, hands each of the object's +0x3C entries to 0x08A56824 with the slot; otherwise, when the
// slot value's virtual +0x78 is true, stores up to that many items (virtual +0x7C / +0x84) into the list.
GT_FUNCTION(0x08A5AB64u, stArray_set_value, Word, (Game &game, Ptr<stArray> self, Ptr<Object_08A54104_1> list, Ptr<Object_08A5AB64_2> slot)) {
    u32 result = 0u;
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const u32 held = slot->held;
    if (held == 0u) {
        if (self->count != 0u) {
            u32 index = 0u;
            do {
                const Ptr<stArray> source = self->holder;
                if (source == 0u) gt_core_null_object_check(game);
                const u32 stride = call_virtual(game, source, 0x120u, {source}).v0;
                const u32 offset = index * stride;
                ++index;
                u32 base = list->f1C;
                if (base == 0u) {
                    const Ptr<Object_08A54104_owner> storage = list->data_buffer;
                    if (storage == 0u) gt_core_null_object_check(game);
                    base = storage->base_address;
                }
                construct_st_record(game, address_of(local_4), address_of(self->holder), list + 0x18u, base + offset);
                const Ptr<Object_08A54104_1> item = local_4;
                if (item == 0u) gt_core_null_object_check(game);
                set_record_value_2(game, item, slot);
                gt_core_holder_destroy(game, &local_4);
            } while (index < self->count);
        }
        return 0u;
    }
    if ((result = call_virtual(game, held, 0x78u, {held}).v0) == 0u) return result;
    const u32 sized = slot->held;
    if (sized == 0u) gt_core_null_object_check(game);
    u32 count = call_virtual(game, sized, 0x7Cu, {sized}).v0;
    const u32 limit = self->count;
    const bool clamped = limit < count;
    if (clamped) count = limit;
    if (count == 0u) {
        return clamped ? 1u : 0u;
    }
    u32 index = 0u;
    do {
        const u32 source = slot->held;
        if (source == 0u) gt_core_null_object_check(game);
        call_virtual(game, source, 0x84u, {address_of(local_0), source, index});
        set_element_2(game, list, index, address_of(local_0));
        ++index;
        result = gt_core_holder_destroy(game, &local_0);
    } while (count != index);
    return result;
}

} // namespace gt::game
