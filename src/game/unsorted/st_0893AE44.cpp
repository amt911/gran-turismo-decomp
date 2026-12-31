// Structured rewrites of functions from 0893AE44 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088A.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// this: clears the word at +0x740 of the object at word(this+8) unless its signed byte at +0x748 is 2.
// Leaves 2 in v0.
GT_FUNCTION(0x0893AE44u, clear_value_unless_state_two, Void, (Game &game, Ptr<Car> car)) {
    const Ptr<CarState> object = car->state;
    if (object->stored_mode != 2) object->stored_level = 0.0f;
}

// this: counts down the byte at +0x74A of the object at word(this+8) when it is set, clearing the word at +0x744 when it reaches 0.
GT_FUNCTION(0x0893AEF8u, count_down_and_clear, Void, (Game &game, Ptr<Car> self)) {
    const Ptr<CarState> object = self->state;
    const u32 count = object->countdown;
    const u32 next = (count - 1u) & 0xFFu;
    if (count != 0u) {
        object->countdown = next;
        if (next == 0u) object->f744 = 0.0f;
    }
}

// this: if 0x0893ECA4(this) is nonzero, returns trunc(word(this+8)->+0x77C * 8 + 0.5), else 0.
GT_FUNCTION(0x08940154u, get_level_in_eighths, Word, (Game &game, Ptr<Car> self)) {
    GT_FRAME(0x10u);
    const u32 ok = forward_to_embedded_object(game, self);
    u32 result = 0u;
    if (ok != 0u) {
        const float value = self->state->f778.f4;
        result = static_cast<u32>(gt::trunc_word(psp_mul(value, 8.0f) + 0.5f));
    }
    return result;
}

// (object, source): copies the byte at source+8 into word(object+8)+8, then decides a state byte at +9 from 0x0894D050(word(object))
// and the signed byte at source+0xA, and a mode byte at +6 from the signed byte at source+5.
GT_FUNCTION(0x08940290u, apply_request_modes, Void, (Game &game, Ptr<Car> self, Ptr<Object_08940218_1> source)) {
    GT_FRAME(0x10u);
    const Ptr<CarState> owner = self->state;
    owner->tire_offset = source->f8;
    const s32 index = source->index;
    const u32 answer = get_mode_code(game, self->world);
    if (answer != 0u) {
        owner->side_mode = 0u;
    } else if (index == -1) {
        owner->side_mode = owner->tire_offset;
    } else {
        owner->side_mode = static_cast<u32>(index) & 0xFFu;
    }
    const s32 mode = source->mode;
    if (mode == 1 || mode == 3) {
        owner->f6 = static_cast<u32>(mode);
    } else {
        owner->f6 = mode != 0 ? 2u : 0u;
    }
}

// (self, record): maps the signed byte at record+4 to a mode, calls 0x089525D4(self, mode), then stores the byte at record+0xD
// into word(self+8)+0xB and returns it.
GT_FUNCTION(0x0894052Cu, apply_mode_from_record, Void, (Game &game, Ptr<Car> self, Ptr<Object_08940218_1> record)) {
    GT_FRAME(0x10u);
    const s32 kind = record->kind;
    u32 mode = 1u;
    if (kind == 2) {
        mode = 2u;
    } else if (kind < 3) {
        mode = kind == 0 ? 0u : 1u;
    } else if (kind == 3) {
        mode = 3u;
    } else if (kind == 4) {
        mode = 4u;
    }
    const Ptr<CarState> target = self->state;
    func_089525D4(game, self, mode);
    const u32 value = record->fD;
    target->action_mask = value;
}

// (value): returns 100.0f / float(value & 0xFF).
GT_FUNCTION(0x089416B8u, get_inverse_percentage, Float, (Game &, u32 percentage)) {
    const float divisor = static_cast<float>(static_cast<s32>(percentage & 0xFFu));
    return 100.0f / divisor;
}

// (object, record, flag, factor): stores record's byte at +3 times 0.25 at object+0x40 and times 9.8 at object+0x44; with a
// nonzero flag they become the first value times factor and the second times factor. Returns the byte.
GT_FUNCTION(0x08941978u, set_values_from_record_byte, Void, (Game &game, Ptr<Object_0893D6A4> object, Ptr<Object_08941978_1> record, u32 limited, float factor)) {
    const u32 flag = limited & 0xFFu;
    const u32 count = record->count;
    const float first = static_cast<float>(static_cast<s32>(count)) * 0.25f;
    object->accel_divisor[1u] = first;
    const float scaled = first * factor;
    const float second = static_cast<float>(static_cast<s32>(record->count)) * 0.25f * float_of(0x411CCCCDu);
    object->maximum = second;
    if (flag != 0u) {
        object->maximum = factor * second;
        object->accel_divisor[1u] = scaled;
    }
}

// (this, index, value): stores value at byte index of word(this+8)+0x53F and returns 1 when 0 < index < 7, else 0.
GT_FUNCTION(0x089448ACu, set_balance_value, Void, (Game &game, Ptr<Car> writer, s32 index, u32 stored_value)) {
    const Ptr<CarState> object = writer->state;
    if (index > 0 && index < 7) {
        put8(game, object + static_cast<u32>(index) + 0x53Fu, stored_value);
    }
}

// Tail-calls 0x08944A7C with a0 = 1 and a1 = 0xFFFF.
GT_FUNCTION(0x08944AA0u, func_08944AA0, Void, (Game &game)) {
    init_static_global(game, 1u, 0xFFFFu);
}

} // namespace gt::game
