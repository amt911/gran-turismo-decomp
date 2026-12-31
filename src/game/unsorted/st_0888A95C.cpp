// Structured rewrites of functions from 0888A95C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0886.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Initialises a record: a u16 at +0x14, two words at +0x20/+0x24, a 16-word table copied from t0 at +0x28, and a ready byte at +0x11.
GT_FUNCTION(0x0888A95Cu, init_record, Word, (Game &game, Ptr<Object_0888A95C> self, u32 half, u32 first, u32 second, Ptr<u32> source)) {
    self->half = half;
    self->f20 = first;
    self->f24 = second;
    for (u32 i = 0; i != 0x10u; ++i) self->f28[i] = source[i];
    self->f11 = 1u;
    return 1u;
}

// Builds a message record {0xB, byte at +8, value at +0xC} on the frame and posts it through 0x088936A4(word(self+0x18)); first forwards the
// byte to 0x08891EF8 when the word at +0x1C is 1.
GT_FUNCTION(0x0888B5CCu, Class_08CC1B78_post_byte_value_message, Word, (Game &game, Ptr<Object_0888B1F8> self, u32 byte_word, u32 value)) {
    const u32 byte = byte_word & 0xFFu;
    GT_FRAME(0xB0u);
    if (self->state == 1u) func_08891EF8(game, self->f14, byte);
    put(game, frame.at(0u), 0xBu);
    put8(game, frame.at(8u), byte);
    put(game, frame.at(0xCu), value);
    return invoke_object_callback(game, pointer_cast<Object_088936A4>(self->callback_target), frame.at(0u));
}

// Calls 0x088D7744(word(self+4), 1), then posts a record {0x15, first at +8, second at +0xC} through 0x088936A4(word(self+0x18)).
GT_FUNCTION(0x0888BA60u, Class_08CC1B78_set_busy_and_post_message, Word, (Game &game, Ptr<Object_0888B1F8> self, u32 first, u32 second)) {
    GT_FRAME(0xB0u);
    set_first_busy_flag(game, self->entry_list, 1u);
    put(game, frame.at(8u), first);
    put(game, frame.at(0xCu), second);
    put(game, frame.at(0u), 0x15u);
    return invoke_object_callback(game, pointer_cast<Object_088936A4>(self->callback_target), frame.at(0u));
}

// owner, index, flag, descriptor, named: builds a record {3, index, flag, pair from 0x088A5EE0(descriptor+8, index, flag, descriptor), name},
// bumps the counter pair at owner->0x34 + 0x1560 + 0x1B0*index and posts the record via 0x088936A4(owner->0x18).
GT_FUNCTION(0x0888BF70u, Class_08CC1B78_post_car_record_and_count, Word, (Game &game, Ptr<Object_0888B1F8> owner, u32 index, u32 raw_flag, u32 descriptor, Ptr<Object_0888BF70_4> named)) {
    const u32 flag = raw_flag != 0u ? 1u : 0u;
    GT_FRAME(0xB0u);
    GT_LOCAL(u8, local_18, 0x18u);
    put(game, frame.at(0u), 3u);
    put8(game, frame.at(0xCu), flag);
    put(game, frame.at(8u), index);
    const u64 pair = CarParameter_car_code(game, descriptor + 8u);
    put(game, frame.at(0x10u), static_cast<u32>(pair));
    put(game, frame.at(0x14u), static_cast<u32>(pair >> 32));
    if (named != 0u) {
        const Ptr<u8> name = func_08896FB8(game, address_of(named->name));
        libc_strncpy(game, &local_18, name, 0x80u);
    } else {
        local_18 = 0u;
    }
    const Ptr<Object_08861538_1> counters = owner->record_table;
    const Ptr<Object_0888B88C_uses> slot = address_of(counters->counters[index]);
    if (counters != 0u) {
        const u32 first = slot->use_count;
        const u32 second = slot->f4;
        slot->f2 = second;
        slot->use_count = first + 1u;
    }
    return invoke_object_callback(game, pointer_cast<Object_088936A4>(owner->callback_target), frame.at(0u));
}

// self, key, flag, descriptor, text_holder: builds a {2, key, flag, pair from 0x088A5EE0(descriptor+8, key, flag, descriptor), text} record,
// posts it via 0x088936A4(self->0x18), then calls the virtual +0x10 with 0 on the object 0x088DA588(self->4, key) when non-null.
GT_FUNCTION(0x0888CFCCu, Class_08CC1B78_post_car_record_and_notify, Word, (Game &game, Ptr<Object_0888B1F8> self, u32 key, u32 raw_flag, u32 descriptor, Ptr<Object_0888CFCC_4> text_holder)) {
    const u32 flag = raw_flag != 0u ? 1u : 0u;
    GT_FRAME(0xB0u);
    GT_LOCAL(u8, local_18, 0x18u);
    put(game, frame.at(0u), 2u);
    put(game, frame.at(8u), key);
    put8(game, frame.at(0xCu), flag);
    const u64 pair = CarParameter_car_code(game, descriptor + 8u);
    put(game, frame.at(0x10u), static_cast<u32>(pair));
    put(game, frame.at(0x14u), static_cast<u32>(pair >> 32));
    if (text_holder != 0u) {
        const Ptr<u8> text = func_08896FB8(game, address_of(text_holder->text));
        libc_strncpy(game, &local_18, text, 0x80u);
    } else {
        local_18 = 0u;
    }
    invoke_object_callback(game, pointer_cast<Object_088936A4>(self->callback_target), frame.at(0u));
    const u32 object = get_slot_selected_object(game, self->entry_list, key);
    if (object != 0u) return call_slot(game, object, 0x10u, {object, 0u}).v0;
    return object;
}

// self, a, b, c, d: with a live session (self->4->0x630) whose message 0x0889414C(self->0xC) is kind 9 and not past the session count, calls
// 0x0888D088(self, a, b, race->0x74, 1); otherwise posts a {0xE, b, c, d} record through 0x088936A4(self->0x18).
GT_FUNCTION(0x0888D20Cu, Class_08CC1B78_dispatch_or_post_message, Void, (Game &game, Ptr<Object_0888B1F8> self, u32 first, u32 second, u32 third, u32 fourth)) {
    GT_FRAME(0xC0u);
    const Ptr<Object_088E7790> session = pointer_cast<Object_088E7790>(self->entry_list->race_session.channel.depth);
    if (session != 0u) {
        const Ptr<Object_0888D20C_message> message = func_0889414C(game, self->fC);
        if (message->message_type == 9u && !(signed_of(session->slot_index) < signed_of(message->slot_index))) {
            const Ptr<Object_0888D20C_race> race = get_slot_subobject(game, self->entry_list, second);
            check_limit_then_call_virtual(game, self, first, second, race->bound, 1u);
            return;
        }
    }
    put(game, frame.at(0u), 0xEu);
    put(game, frame.at(8u), second);
    put(game, frame.at(0xCu), third);
    put(game, frame.at(0x10u), fourth);
    invoke_object_callback(game, pointer_cast<Object_088936A4>(self->callback_target), frame.at(0u));
}

} // namespace gt::game
