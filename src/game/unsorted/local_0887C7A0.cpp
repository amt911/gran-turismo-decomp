// Functions that share the helpers of this file.
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Constructor of `self`: a new 0x368-byte block for `owner` at +4 (24 + 48 entries of 12 bytes) and, at +8, the address of a lazily
// initialised static.
GT_FUNCTION(0x0887C7A0u, func_0887C7A0, Void, (Game &game, Ptr<Object_0887C4B4> self, Ptr<Object_08854CAC> owner)) {
    GT_FRAME(0x20u);
    self->method_table = methods_08CBFE88;

    const Ptr<Object_0887C2BC> block = static_cast<u32>(operator_new(game, 0x368u));
    block->owner = owner;
    u32 entry = block + 4u;
    for (u32 i = 0u; i < 24u; ++i, entry += 0xCu) func_08AC26A4(game, address_of(Ptr<Object_0887C6AC_slot>(entry)->f8), 0u);
    entry = block + 0x124u;
    for (u32 i = 0u; i < 48u; ++i, entry += 0xCu) func_08AC26A4(game, address_of(Ptr<Object_0887C6AC_slot_v2>(entry)->f8), 0u);
    block->value_count = 0u;
    block->object_count = 0u;
    self->holder = block;

    const Ptr<s8> guard = table_08D753F8;
    const Ptr<u32> instance = &g_static_instance_methods;
    if (*guard == 0 && static_cast<u32>(cxa_guard_acquire(game, guard)) != 0u) {
        *instance = methods_08CBFED8;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
    }
    self->instance = instance;
}

// object = a0: when word +0x640 is set runs 0x088DBF0C, 0x088DBE80 and 0x088DBC40 on it; then one of the byte flags at
// +0x20 / +0x22 / +0x23 (or word +0x30 == 2 with byte +0x1F) picks a handler, else loops over 0x088D636C(object+4) into
// 0x088DD144(object, index, value, 0, 0); every path runs 0x088E06E8(object) and tail-calls 0x088DF63C(object).
GT_FUNCTION(0x088E1310u, update_race_state, Void, (Game &game, Ptr<Object_08865F04_2> object)) {
    GT_FRAME(0x10u);
    if (object->race_session.channel.node.f4 != 0u) {
        update_network_finish_sequence(game, object);
        handle_pending_session_result(game, object);
        process_pending_entries(game, object);
    }
    const auto finish = [&]() {
        update_race_slot_entries(game, object);
        frame.close();
        return update_slot_trackers(game, object);
    };
    if (u8_at(game, object + 0x20u) != 0u) {
        set_up_all_race_entries(game, object);
        put8(game, object + 0x20u, 0u);
        finish();
        return;
    }
    if (u8_at(game, object + 0x22u) != 0u) {
        reset_and_set_up_race(game, object);
        finish();
        return;
    }
    if (u8_at(game, object + 0x23u) != 0u || (word(game, object + 0x30u) == 2u && u8_at(game, object + 0x1Fu) != 0u)) {
        finish_race(game, object);
        finish();
        return;
    }
    for (u32 index = 0u;; ++index) {
        const s32 count = static_cast<s32>(func_088D9F80(game, object));
        if (!(static_cast<s32>(index) < count)) break;
        const u32 value = get_race_entry_kind(game, address_of(object->course_codes[0u]), index);
        set_up_race_entry(game, object, index, value, 0u, 0u);
    }
    finish();
}

// The 64-bit entry of object `object` whose rank equals `key` and whose value equals `value`. (0, 0x1F) when key is
// 0x1F; (-1, -1) when there is none, giving up at the first rank above key.
GT_FUNCTION(0x0892F95Cu, find_entry_by_rank_and_value, DoubleWord, (Game &game, Ptr<Object_0892C4B8_1> object, u32 key, u32 value)) {
    GT_FRAME(0x30u);
    if (key == 0x1Fu) return pair(0u, 0x1Fu);
    const s32 count = static_cast<s32>(func_0892F868(game, object));
    for (s32 index = 0; index < count; ++index) {
        const u64 entry = func_0892F878(game, object, static_cast<u32>(index));
        const u32 low = static_cast<u32>(entry);
        const u32 high = static_cast<u32>(entry >> 32);
        const u32 manager = SpecDB_instance(game);
        const u32 rank = func_0893656C(game, manager, static_cast<u32>(index), low, high);
        if (key == rank && func_0892F890(game, object, static_cast<u32>(index)) == value) return pair(low, high);
        if (key < rank) break;
    }
    return pair(0xFFFFFFFFu, 0xFFFFFFFFu);
}

} // namespace gt::game
