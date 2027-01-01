// Structured rewrites of functions from 08AC8A40 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D00.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Tail-calls 0x08AC899C with (1, 0xFFFF).
GT_FUNCTION(0x08AC8A40u, func_08AC8A40, Void, (Game &game)) {
    initialize_or_destroy_statics(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08AC899C with (0, 0xFFFF).
GT_FUNCTION(0x08AC8A4Cu, func_08AC8A4C, Void, (Game &game)) {
    initialize_or_destroy_statics(game, 0u, 0xFFFFu);
}

// Calls 0x08AD343C with 0x08D00000 and returns its result.
GT_FUNCTION(0x08AC8D84u, Class_08CD67F0_remove_global_entry_by_name, Word, (Game &game, Ptr<Object_08AC8BDC>, Ptr<u8> key)) {
    GT_FRAME(0x10u);
    return remove_entry_by_name(game, pointer_cast<Object_08AD343C>(&g_named_entry_table), key);
}

// Tail-calls 0x08AC8E2C with (1, 0xFFFF).
GT_FUNCTION(0x08AC8F5Cu, func_08AC8F5C, Void, (Game &game)) {
    manage_eight_entry_table(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08AC8E2C with (0, 0xFFFF).
GT_FUNCTION(0x08AC8F68u, func_08AC8F68, Void, (Game &game)) {
    manage_eight_entry_table(game, 0u, 0xFFFFu);
}

// a2 is a name: 0x08AD337C(0x08D00000) gives an object (0 ends with 0); 0x08B10204(frame + 0x40, name, 1) builds a 0x3C-byte
// block that is copied to the bottom of the frame; when its first word is zero 0x08AD35C8(the word at +0x20) runs and the object gets
// bytes +0xC / +0xD = 1, +4 = that word, +8 = the word at +0x10; v0 = 1 then, else 0.
GT_FUNCTION(0x08AC8FDCu, Class_08CD67F0_load_sound_bank, Word, (Game &game, Ptr<Object_08AC8BDC>, Ptr<u8> key, u32 name)) {
    GT_FRAME(0x90u);
    const Ptr<Object_08AD337C_result> object = add_entry_by_name(game, pointer_cast<Object_08AD3310>(&g_named_entry_table), key);
    if (object == 0u) {
        return 0u;
    }
    request_file_with_zero_pair_2(game, frame.at(0x40), name, 1u);
    for (u32 offset = 0u; offset < 0x30u; offset += 4u) put(game, frame.at(offset), word(game, frame.at(0x40u + offset)));
    const u32 tail = frame.at(0x70);
    put(game, frame.at(0x30), word(game, tail));
    put(game, frame.at(0x34), word(game, tail + 4u));
    put(game, frame.at(0x38), word(game, tail + 8u));
    if (word(game, frame.at(0)) != 0u) {
        return 0u;
    }
    const Ptr<Object_08AD35C8> member = word(game, frame.at(0x20));
    relocate_sound_bank(game, member);
    object->fD = 1u;
    object->sound_bank = member;
    object->f8 = word(game, frame.at(0x10));
    object->fC = 1u;
    return 1u;
}

// Frees 0x08B2B6F4(0x08D00178) with guest::free.
GT_FUNCTION(0x08AC939Cu, Class_08CD6890_free_global_block, Void, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 block = func_08B2B6F4(game, pointer_cast<Object_08AD68C8>(&g_voice_pool));
    frame.close();
    gt_libc_free(game, block);
}

// Calls 0x08AD52AC(a1, out) and returns its result.
GT_FUNCTION(0x08AC9498u, Class_08CD6890_copy_header_by_format, Word, (Game &game, Ptr<Object_08AC9294>, Ptr<Object_08AC9498_1> a1, u32 out)) {
    GT_FRAME(0x10u);
    return copy_header_by_format(game, a1, out);
}

// Tail-calls 0x08AD5098(a1, source).
GT_FUNCTION(0x08AC94B8u, func_08AC94B8, Word, (Game &game, Ptr<Object_08AC9294>, Ptr<Object_08AC94B8_1> a1, Ptr<Object_08AC94B8_2> source)) {
    return apply_or_copy_reverb_settings(game, a1, source);
}

// Tail-calls 0x08AD5658 with the word at record+4 and a2 & 0xFF.
GT_FUNCTION(0x08AC9630u, func_08AC9630, Word, (Game &game, Ptr<Object_08AC9294>, Ptr<Object_08AC9630_1> record, u32 a2, Ptr<Object_08AC9294>, Ptr<Object_08AC9294>, Ptr<Object_08AC9294>, Ptr<Object_08AC9294>, Ptr<Object_08AC9294>)) {
    const Ptr<Object_08AD5658> object = record->f4;
    return stop_and_forget_slot(game, object, a2 & 0xFFu);
}

// Calls 0x08AC99A4(a0, a1); when it returns 0, allocates a 0x40-byte record (0x08B62344, initialised by 0x08AD38E4), stores
// a0 at +0x10 and a1 at +0x14, and registers it with 0x08B1FBEC(0x08D00114, record). Returns the record, or 0 when the check fails.
GT_FUNCTION(0x08AC99F4u, add_record_if_absent, Word, (Game &game, u32 self, u32 value)) {
    GT_FRAME(0x10u);
    Ptr<Object_0886B5A4> record = 0u;
    const Ptr<Object_08AC99A4_result> absent = find_node_by_key_pair(game, self, value);
    if (absent == 0u) {
        record = static_cast<u32>(operator_new(game, 0x40u));
        initialize_and_clear_fields_2(game, record);
        record->key[1u] = self;
        record->key[2u] = value;
        append_node_to_doubly_linked_list(game, &g_record_list, record);
    }
    return record;
}

// Calls 0x08B1CE38, then tail-calls 0x08AC99F4(v0, v1) with the returned pair.
GT_FUNCTION(0x08AC9A68u, add_record_by_name_hash, Word, (Game &game, Ptr<u8> at)) {
    GT_FRAME(0x10u);
    const u64 pair = compute_rotating_string_hash(game, at);
    const u32 low = static_cast<u32>(pair);
    const u32 high = static_cast<u32>(pair >> 32);
    frame.close();
    return add_record_if_absent(game, low, high);
}

} // namespace gt::game
