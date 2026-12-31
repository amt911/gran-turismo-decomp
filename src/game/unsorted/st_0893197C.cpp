// Structured rewrites of functions from 0893197C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8B.hpp"
#include "gt/globals/08CF2.hpp"
#include "gt/types/0883.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0893197C {

using namespace gt::game::structured;

} // namespace st_0893197C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0893197C;

// Returns the signed byte at `index` (argument 1) of the table at 0x08C8B25C.
GT_FUNCTION(0x0893197Cu, func_0893197C, Word, (Game &game, u32, u32 index)) {
    return static_cast<u32>(table_08C8B25C[index]);
}

// Returns byte `index` (argument 1) of the array at +0x78 of the data at object+4, or 0 for an index of 16 or more.
GT_FUNCTION(0x08931ADCu, get_byte_array_entry, Word, (Game &game, Ptr<Object_089316D0> object, u32 index)) {
    u32 value = 0u;
    if (signed_of(index) < 16) value = object->inner->f78[index];
    return value;
}

// Returns halfword `index` (argument 1, signed) of the array at +0x38 of the data at object+4, or 0 for an index of 16 or more.
GT_FUNCTION(0x08931AFCu, get_halfword_array_entry, Word, (Game &game, Ptr<Object_089316D0> object, u32 index)) {
    s32 value = 0;
    if (signed_of(index) < 16) value = object->inner->f38[index];
    return static_cast<u32>(value);
}

// Sets the two 64-bit fields at +8 and +0x10 of the object to all ones and goes on in 0x08931B20.
GT_FUNCTION(0x08931B58u, reset_ids_and_release, Void, (Game &game, Ptr<Object_08838DA8> object)) {
    const u32 all_ones = 0xFFFFFFFFu;
    object->second_id = all_ones;
    object->third_id = all_ones;
    object->f8 = all_ones;
    object->fC = all_ones;
    release_held_member(game, object);
}

// Returns 1 unless the 64-bit field at object+8 is all ones.
GT_FUNCTION(0x089324B4u, has_primary_id, Word, (Game &game, Ptr<Object_0892C9F0> object)) {
    const bool all_ones = object->primary_record[0u].f8[0u] == 0xFFFFFFFFu && object->primary_record[0u].f8[1u] == 0xFFFFFFFFu;
    return all_ones ? 0u : 1u;
}

// Returns 1 unless the 64-bit field at object+0x100 is all ones.
GT_FUNCTION(0x08932570u, has_secondary_id, Word, (Game &game, Ptr<Object_0892C9F0> object)) {
    const bool all_ones = word(game, object + 0x100u) == 0xFFFFFFFFu && word(game, object + 0x104u) == 0xFFFFFFFFu;
    return all_ones ? 0u : 1u;
}

// Returns 1 when the 64-bit field at object+0xE8 is all ones.
GT_FUNCTION(0x08933844u, is_first_id_unset, Word, (Game &game, Ptr<Object_08933844> object)) {
    const bool all_ones = object->first_id_low == 0xFFFFFFFFu && object->fEC == 0xFFFFFFFFu;
    return all_ones ? 1u : 0u;
}

// Returns 1 when the 64-bit field at object+0xF8 is all ones.
GT_FUNCTION(0x08933868u, is_second_id_unset, Word, (Game &game, Ptr<Object_08933868> object)) {
    const bool all_ones = object->second_id_low == 0xFFFFFFFFu && object->fFC == 0xFFFFFFFFu;
    return all_ones ? 1u : 0u;
}

// Takes the block held by the global at 0x08CF2968, clears the global and passes the block on to 0x08B64654.
GT_FUNCTION(0x0893388Cu, func_0893388C, Void, (Game &game)) {
    const Ptr<Object_0893388C_global> global = &g_session_object;
    const u32 block = global->block;
    global->block = 0u;
      // the high half of the global's address
    operator_delete(game, block);
}

// Has 0x08935D44 fill a record on the stack for its first two arguments and returns the word at +0x14 of it.
GT_FUNCTION(0x08935F44u, get_entry_sixth_word, Word, (Game &game, Ptr<Object_08935F44> object, u32 position)) {
    GT_FRAME(0x30u);
    const u32 record = frame.at(0u);
    read_entry_at_position(game, pointer_cast<Object_08932730>(object), position, record);
    return word(game, record + 0x14u);
}

// Calls 0x08936154(object, i, i) for the signed byte i at object+0x10, unless i is -1.
GT_FUNCTION(0x08936184u, get_selected_model_code, Word, (Game &game, Ptr<Object_0892C9F0> object)) {
    const s32 index = s8_at(game, object + 0x10u);
    if (index != -1) {
        const u32 slot = static_cast<u32>(index);
        return get_entry_first_string(game, object, slot);
    }
    return 0u;
}

} // namespace gt::game

