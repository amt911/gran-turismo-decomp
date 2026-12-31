// Functions that share the helpers of this file.
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08C7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Shared destructor: sets the given vtable, has the owner (+0x10) release the item at +0xC, then sets the base vtable.
u32 destroy_owned(Game &game, u32 object, u32 vtable) {
    GT_FRAME(0x10u);
    put(game, object, vtable);
    const u32 owner = word(game, object + 0x10u);
    if (owner != 0u) {
        call_virtual(game, owner, 0u, {owner, word(game, object + 0xCu)});
        put(game, object + 0xCu, 0u);
        put(game, object + 0x10u, 0u);
    }
    put(game, object, methods_08CBF428);
    return methods_08CBF428;
}

} // namespace

// The 64-bit value of the object at *slot: an instance of the class of 0x08A6BF34 has its string (virtual +0xC) converted by
// 0x08931014, any other answers through virtual +0x50.
GT_FUNCTION(0x0883B950u, get_int64_value, DoubleWord, (Game &game, Ptr<Object_0883B950> slot)) {
    GT_FRAME(0x20u);
    const u32 value = slot->f0;
    if (value == 0u) gt_core_null_object_check(game);
    const u32 type = hString_the_class(game);
    const u32 is_instance = gt_game_isInstanceOf(game, value, type);
    const u32 object = slot->f0;
    if (object == 0u) gt_core_null_object_check(game);
    if (is_instance == 0u) {
        const GuestResult answer = call_virtual(game, object, 0x50u, {object});
        return pair(answer.v0, answer.v1);
    }
    const u32 text = frame.at(4u);
    call_virtual(game, object, 0xCu, {text, object});
    const u64 result = get_specdb_slot_34_value(game, word(game, text));
    const u32 characters = word(game, text);
    const u32 header = characters - 0xCu;
    if (header != &g_empty_string_sentinel) {
        if (static_cast<s32>(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu)) <= 0) String_free_block(game, header);
    }
    return result;
}

// Destructor (vtable 0x08CBF840).
GT_FUNCTION(0x0886FAF8u, Class_08CBF840_destroy, Word, (Game &game, Ptr<Object_0886F824> object)) {
    return destroy_owned(game, object, methods_08CBF840);
}

// Destructor (vtable 0x08CBF890).
GT_FUNCTION(0x0886FE50u, Class_08CBF890_destroy, Word, (Game &game, Ptr<Object_0886FDB0> object)) {
    return destroy_owned(game, object, methods_08CBF890);
}

// Destructor (vtable 0x08CBF8B8).
GT_FUNCTION(0x0886FFFCu, Class_08CBF8B8_destroy, Word, (Game &game, u32 object)) {
    return destroy_owned(game, object, methods_08CBF8B8);
}

// Destructor (vtable 0x08CBF8E0).
GT_FUNCTION(0x088701A8u, Class_08CBF8E0_destroy, Word, (Game &game, u32 object)) {
    return destroy_owned(game, object, methods_08CBF8E0);
}

// Scans the string in cell `self` from `index` on and returns the first index whose byte makes find_byte_in_memory(set, byte, count)
// answer zero; -1 when the range is empty or none does. The length is at data - 0xC.
GT_FUNCTION(0x08C73C00u, find_first_not_in_set, Word, (Game &game, Ptr<Object_08C73C00> self, Ptr<u8> set, u32 index, u32 count)) {
    GT_FRAME(0x20u);
    u32 data = self->f0;
    if (!(index < word(game, data - 0xCu))) return 0xFFFFFFFFu;
    for (;;) {
        const u32 byte = static_cast<u32>(s8_at(game, data + index));
        if (find_byte_in_memory(game, set, byte, count) == 0u) return index;
        data = self->f0;
        ++index;
        if (!(index < word(game, data - 0xCu))) return 0xFFFFFFFFu;
    }
}

} // namespace gt::game
