// Structured rewrites of functions from 088676F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBF.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0885.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088D.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (self, unused, list, counter, voices, skip): per-item voice weights of a sound mixer update; moves each voice float toward
// the item's clamped weight, bumps *voices and starts new voices (0x088DA588/0x08892F74/0x08892FE4/0x088A3BD0) while they last.
GT_FUNCTION(0x088676F0u, update_voice_weights, Void, (Game &game, Ptr<Object_0885DD70> self, Ptr<u32>, Ptr<Object_088676F0_2> list, Ptr<Object_088676F0_3> counter, Ptr<Object_088676F0_4> voices, u32 skip)) {
    GT_FRAME(0xD0u);
    GT_LOCAL(Object_088A3BD0_1, local_0, 0u);
    put(game, frame.at(0x84u), voices);
    put(game, frame.at(0x88u), skip);
    const Ptr<Object_08892F74> base = get_voice_table_record(game, address_of(self->session));
    Ptr<Object_088676F0_begin> begin = list->begin;
    const u32 end = list->end;
    put(game, frame.at(0x80u), end);
    if (end == begin) return;
    s32 processed = 0;
    for (Ptr<Object_088676F0_begin> item = begin; item != end; ++item) {
        const s32 remaining = (signed_of(end - begin) >> 3) - processed;
        const float value = item->f0;
        const u32 payload = item->payload;
        float weight = (std::fabs(value) - 100.0f) * -0.01f + 1.0f;
        if (weight < 0.0f) {
            weight = 0.0f;
        } else if (weight > 1.0f) {
            weight = 1.0f;
        }
        if (remaining >= 2) weight *= 0.4f;
        if (remaining >= 4) weight = 0.0f;
        const float current = self->voice_weights[payload];
        self->voice_weights[payload] = current + (weight - current) * 0.08f;
        voices->voice_count += 1u;
        const float level = self->voice_weights[payload];
        ++processed;
        if (level <= 0.0f) continue;
        if (signed_of(counter->f0) >= 6) continue;
        if (remaining >= 5) continue;
        const u32 object = get_slot_selected_object(game, self->f5AC, payload);
        if (object == 0u) continue;
        const u32 slot = counter->f0;
        base->slot_voice_weights[slot] = self->voice_weights[payload];
        base->slot_payloads[slot] = payload;
        const u32 opening = call_virtual(game, object, 0x50u, {object}).v0;
        set_long_text(game, base, counter->f0, opening);
        const u32 closing = call_virtual(game, object, 0x54u, {object}).v0;
        set_short_text(game, base, counter->f0, closing);
        const Ptr<Object_088A3BD0> record = get_entry_vehicle(game, self->f5AC, payload);
        if (record != 0u && payload != skip) {
            get_car_state_values(game, record, &local_0, frame.at(0x40u));
            const u32 index = counter->f0;
            base->f2644[index] = local_0.f18;
            base->f265C[index] = local_0.f1C;
            base->f2674[index] = local_0.f14;
            counter->f0 = index + 1u;
        } else {
            const u32 index = counter->f0;
            base->f2644[index] = 0.0f;
            base->f265C[index] = 0.0f;
            base->f2674[index] = 0.0f;
        }
    }
}

// Resets `self` (a0): sets the vtable 0x08CBFA98, calls 0x088740A8(self[0xC]), calls virtual slot 0 with
// (object, self[0xC]) for the object at self[0x10] and clears both fields, then sets the vtable 0x08CBF428.
GT_FUNCTION(0x088742C8u, Class_08CBFA98_destroy, Word, (Game &game, Ptr<Object_088738E8> self)) {
    GT_FRAME(0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
    self->method_table = methods_08CBFA98;
    clear_record_holders(game, self->held_object);
    const u32 object = self->f10;
    if (object != 0u) {
        call_virtual(game, object, 0u, {object, self->held_object});
        self->held_object = 0u;
        self->f10 = 0u;
    }
    self->method_table = methods_08CBF428;
    return methods_08CBF428;
}

} // namespace gt::game
