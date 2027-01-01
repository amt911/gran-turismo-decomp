// Structured rewrites of functions from 08AB57E4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D74.hpp"
#include "gt/types/08AB.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (destination, -, mode, object): copies the text carried by the holder in mode 0 (through the 0x1C field) or, in mode 1,
// stores the result of the object's virtual +0x3C (word at object+0) into the holder's +0x1C; any other mode returns 1.
GT_FUNCTION(0x08AB57E4u, hBinaryWriter_endian, Word, (Game &game, u32 destination, u32 holder_source, u32 mode, Ptr<Object_08AB57E4_3> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (mode == 0u) {
        GT_LOCAL(u32, source, 4u);
        GT_LOCAL(u32, text, 8u);
        hBinaryWriter_holder_from(game, address_of(source), holder_source);
        const Ptr<Object_08AB57E4_held> held = source;
        if (held == 0u) gt_core_null_object_check(game);
        const u32 value = held->f1C;
        adhoc_new_integer_object(game, address_of(text), value);
        if (destination != address_of(text)) gt_core_holder_reset(game, destination, text);
        gt_core_holder_destroy(game, &text);
        return gt_core_holder_destroy(game, &source);
    }
    if (mode != 1u) return 1u;
    hBinaryWriter_holder_from(game, address_of(local_0), holder_source);
    const Ptr<Object_08AB57E4_held_v2> held = local_0;
    if (held == 0u) gt_core_null_object_check(game);
    const u32 inner = object->inner;
    if (inner == 0u) gt_core_null_object_check(game);
    const u32 result = call_virtual(game, inner, 0x3Cu, {inner}).v0;
    held->f1C = result;
    return gt_core_holder_destroy(game, &local_0);
}

// (output): looks up the text 0x08AB61DC, builds a one-byte record from its character (0x08AB5EFC) and formats it into
// `output` (0x08A6D2D4, copied via 0x08A5BAD8); the record's text is released at the end (v0 = that release's answer).
GT_FUNCTION(0x08AB6564u, adhoc_init_2B2654_readChar, Void, (Game &game, u32 output, u32 source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u8, local_2, 2u);
    GT_LOCAL(u32, local, 0xCu);
    GT_LOCAL(u32, record, 4u);
    GT_LOCAL(u32, text, 8u);
    hBinaryReader_holder_from(game, address_of(local), source);
    const u32 holder = local;
    if (holder == 0u) gt_core_null_object_check(game);
    const u32 value = static_cast<u32>(hBinaryReader_readByte(game, holder));
    local_2 = value;
    gt_core_holder_destroy(game, &local);
    create_chars_from_bytes(game, pointer_cast<mBlob>(&record), &local_2, 1u, frame.at(1u));
    StringObject_make(game, &text, &record);
    if (output != address_of(text)) gt_core_holder_reset(game, output, text);
    gt_core_holder_destroy(game, &text);
    const u32 block = record;
    const u32 inner = block - 0xCu;
    if (inner == &g_empty_string_sentinel) {
        return;
    }
    if (signed_of(exchange_and_add(game, block - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, inner);
}

// (self): 0x08B93CD8(self, text, frame) runs, self+8 is cleared, 0x08BAFF30(self) runs unless the count at word(self)-4 is
// negative; self+4 takes the (reloaded) word at self and 0x08AB836C(self) ends it (v0 = its answer).
GT_FUNCTION(0x08AB85F0u, Tokenizer_start, Void, (Game &game, Ptr<Object_08AB85F0> self, u32 text)) {
    GT_FRAME(0x20u);
    String_construct_characters(game, pointer_cast<Object_08B93CD8>(self), text, frame.at(0u));
    u32 head = self->f0;
    self->count = 0u;
    const s32 count = s32_at(game, head - 4u);
    if (count >= 0) {
        make_string_unshareable(game, pointer_cast<Object_08BAFF30>(self));
        head = self->f0;
    }
    self->head = head;
    skip_blank_characters(game, pointer_cast<Object_08AB836C>(self));
}

// (text, a1): 0x08AD3C38(text) gives a value that is handed to the tail-called 0x08AD3CB0(value, a1).
GT_FUNCTION(0x08ABA410u, get_record_by_name, Word, (Game &game, Ptr<u8> text, u32 argument_1)) {
    u32 value;
    {
        GT_FRAME(0x10u);
        value = find_global_entry_by_string(game, text);
    }
    return get_record_from_global_table(game, value, argument_1);
}

// (self, record, value, flag; f12/f13 = floats): when word(record+4) is zero, 0x08AD3BA4(value, f12, f13) gives a value
// that is tail-called into 0x08ABADE0(self, value, flag & 0xFF, f12, f13); otherwise v0 = 0.
GT_FUNCTION(0x08ABAF40u, Class_08CD6018_make_request_by_key, Word,
            (Game &game, Ptr<Object_08ABA43C> self, Ptr<Object_08ABAF40_1> record, Ptr<u8> value, u32 flag_word, float first_float, float second_float)) {
    Ptr<Object_08ABADE0_1> answer = 0u;
    const u32 flag = flag_word & 0xFFu;
    {
        GT_FRAME(0x20u);
        if (record->f4 != 0u) {
            return 0u;
        }
        answer = find_global_record_by_key(game, value);
    }
    return make_request_record_2(game, self, answer, flag, first_float, second_float);
}

// (self, a1, a2, index, flags; f12/f13 = floats): 0x08AD3C5C(a2, a1, f12, f13) gives a table with a count at +0x10; a
// negative index is taken modulo the count (unsigned), the element's +0x14 word goes through 0x08AD3B5C and the result
// is tail-called into 0x08ABADE0(self, converted, flags & 0xFF, index). Returns 0 when the table, count or index is bad.
GT_FUNCTION(0x08ABAFCCu, Class_08CD6018_request_table_entry_by_name, Word,
            (Game &game, Ptr<Object_08ABA43C> self, u32 argument_1, Ptr<u8> argument_2, u32 index, u32 flags_word, float first_float, float second_float)) {
    Ptr<Object_08ABADE0_1> answer = 0u;
    const u32 flags = flags_word & 0xFFu;
    {
        GT_FRAME(0x30u);
        const Ptr<Object_08ABAFCC_found> found = find_global_table_by_name(game, argument_2);
        if (found == 0u) {
            return 0u;
        }
        const u32 count = found->f10;
        if (count == 0u) {
            return 0u;
        }
        u32 position;
        if (static_cast<s32>(index) >= 0) {
            position = index;
        } else {
            position = get_time_mixed_random(game) % count;
        }
        if (position >= count) {
            return 0u;
        }
        const u32 inner = found->f14[position];
        answer = get_global_record_by_index(game, inner);
    }
    return make_request_record_2(game, self, answer, flags, first_float, second_float);
}

} // namespace gt::game
