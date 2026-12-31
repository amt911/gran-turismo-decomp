// Structured rewrites of functions from 088705D4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0886.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Per-frame update of the record at self+0xC with the owner at self+8: applies its three pending values and its pending block,
// then advances the angle at record+0x90 by (object's virtual +0x1C) * 0x0886B0F8(owner) * record[0x94] and rotates by it.
GT_FUNCTION(0x088705D4u, update_pending_values_and_rotation, Word, (Game &game, Ptr<Object_088705D4> self, Ptr<Object_088705D4_1> object)) {
    GT_FRAME(0xD0u);
    GT_LOCAL(u32, local_80, 0x80u);
    const Ptr<Object_0886CBE8_1> record = self->record;
    const Ptr<Object_0886AF24> owner = self->owner;
    local_80 = self + 0xCu;
    const u32 values = frame.at(0u);
    for (u32 i = 0u; i < 3u; ++i) {
        const u32 pending = record->pending_items[i].f0;
        if (pending == 0u) continue;
        const u32 name = record->pending_items[i].f8;
        float value = record->pending_items[i].f4;
        if (invoke_method_by_dotted_path(game, owner, values, name) != 0u) value = value + float_at(game, values + 0x30u + 4u * i);
        record->rotation_vector.position[i] = value;
        record->pending_items[i].f0 = 0u;
    }
    const u32 text = record->text;
    const u32 length = word(game, text - 0xCu);
    if (length != 0u) {
        const u32 block = frame.at(0x40u);
        if (invoke_method_by_dotted_path(game, owner, block, text) != 0u) {
            const u32 whole = record->f8C;
            if (whole != 0u) {
                const u32 x = word(game, block + 0x30u);
                const u32 y = word(game, block + 0x34u);
                const u32 z = word(game, block + 0x38u);
                const u32 w = word(game, block + 0x3Cu);
                put(game, frame.at(4u), y);
                put(game, frame.at(8u), z);
                put(game, frame.at(0xCu), w);
                put(game, frame.at(0u), x);
                bits(record->rotation_vector.position[0u]) = x;
                bits(record->rotation_vector.position[1u]) = word(game, frame.at(4u));
                bits(record->rotation_vector.position[2u]) = word(game, frame.at(8u));
                bits(record->rotation_w) = word(game, frame.at(0xCu));
                func_08B4E9D4(game, record, record + 0x40u);
            } else {
                func_08B4E9CC(game, record, block, record + 0x40u);
            }
        }
    }
    const u32 method = object->method_table->f1C;
    low_word_before(game, method);
    const float step = call_pointer(game, method, {object}).f0;
    const float factor = get_value_unless_flagged(game, pointer_cast<Object_0886B0F8>(self->owner));
    const float amount = psp_mul(step, factor);
    const Ptr<Object_088705D4_holder> holder = local_80;
    const Ptr<Object_0886CBE8_1> current = holder->current;
    const float rate = current->rate;
    float angle = current->angle;
    if (!(rate == 0.0f)) {
        angle = angle + psp_mul(amount, rate);
        current->angle = angle;
        if (angle <= -180.0f) {
            do {
                angle = angle + 360.0f;
            } while (angle <= -180.0f);
            current->angle = angle;
        }
        if (180.0f < angle) {
            do {
                angle = angle - 360.0f;
            } while (180.0f < angle);
            current->angle = angle;
        }
    }
    if (angle == 0.0f) return holder;
    const u32 x = bits(current->rotation_vector.position[0u]);
    const u32 y = bits(current->rotation_vector.position[1u]);
    const u32 z = bits(current->rotation_vector.position[2u]);
    const u32 w = bits(current->rotation_w);
    put(game, frame.at(0u), x);
    put(game, frame.at(4u), y);
    put(game, frame.at(8u), z);
    put(game, frame.at(0xCu), w);
    const u32 result = build_rotation_y(game, current, current->angle * float_of(0x3C8EFA35u));
    bits(current->rotation_vector.position[0u]) = word(game, frame.at(0u));
    bits(current->rotation_vector.position[1u]) = word(game, frame.at(4u));
    bits(current->rotation_vector.position[2u]) = word(game, frame.at(8u));
    bits(current->rotation_w) = word(game, frame.at(0xCu));
    return result;
}

// Stores a float into the object at self+0x44 (+0x1C): the float at self+0x164, or what the +0x50 virtual of the owner at
// self+0x48 leaves in f0 when that owner's +0x14 virtual answers non-zero (arg goes to +0x50); when bit 14 of self+0x78 is
// set, 0x08B6728C runs first with the value and 1.0 and its f0 is stored.
GT_FUNCTION(0x08884BD8u, update_held_object_value, Void, (Game &game, Ptr<Object_088737EC> self, u32 arg)) {
    GT_FRAME(0x10u);
    Ptr<Object_08AF7FF8_1> target = bits(self->container.fC);
    if (target == 0u) return;
    bool loaded = true;
    float value = 0.0f;
    const Ptr<Object_08884B98_object> owner = bits(self->f48.f0);
    if (owner != 0u) {
        if (call_virtual(game, owner, 0x14u, {owner}).v0 != 0u) {
            const Ptr<Object_08884B98_object> owner_again = bits(self->f48.f0);
            const u32 method = owner_again->method_table->f50;
            low_word_before(game, method);
            value = call_pointer(game, method, {owner_again, arg}).f0;
            loaded = false;
        }
        target = bits(self->container.fC);
    }
    if (loaded) {
        value = float_at(game, self + 0x164u);
    }
    const u32 limited = bit_field(word(game, self + 0x78u), 14u, 1u);
    if (limited != 0u) value = compute_float_remainder_checked(game, value, 1.0f);
    target->height = value;
}

} // namespace gt::game
