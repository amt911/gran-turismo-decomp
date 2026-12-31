// Structured rewrites of functions from 0888D2E8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC1.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088D.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0888D2E8 {

using namespace gt::game::structured;

} // namespace st_0888D2E8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0888D2E8;

// For each of the count halfword keys: when 0x088DB2C8(self->+4, key) finds the key, 0x0888D088 runs with the
// entry's +0x70 value; otherwise self's virtual slot 0x6C runs with the key pointer. low/high are the low bytes
// of t0/t1.
GT_FUNCTION(0x0888D2E8u, Class_08CC1B78_apply_or_forward_each_key, Void, (Game &game, Ptr<Object_0888B1F8> self, u32 second, Ptr<u16> keys, u32 count, u32 low_word, u32 high_word)) {
    const u32 low = low_word & 0xFFu;
    const u32 high = high_word & 0xFFu;
    if (signed_of(count) <= 0) return;
    GT_FRAME(0x40u);
    const u32 slot = frame.at(0u);
    for (u32 index = 0u; index != count; ++index) {
        const u32 key = keys[index];
        put16(game, slot, key);
        if (is_mask_bit_set_2(game, self->entry_list, key) != 0u) {
            const Ptr<Object_0888D2E8_entry> entry = get_slot_subobject(game, self->entry_list, key);
            check_limit_then_call_virtual(game, self, second, key, entry->bound, 1u);
        } else {
            call_virtual(game, self, 0x6Cu, {self, second, slot, 1u, low, high});
        }
    }
}

// Looks up the object at *(self + 4) for key first and sets bit 0 (flag zero) or bit 1 of its byte +0x198; the
// flag-zero path also queues a 0x18-tagged record (second at +8, first at +0xC) through 0x088936A4.
GT_FUNCTION(0x0888D82Cu, Class_08CC1B78_flag_entry_by_mode, Word, (Game &game, Ptr<Object_0888B1F8> self, u32 first, u32 second, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0xB0u);
    if (flag == 0u) {
        const Ptr<Object_0888D82C_object> object = get_slot_subobject(game, self->entry_list, first);
        object->f198 |= 1u;
        return object;
    }
    const Ptr<Object_0888D82C_object_v2> object = get_slot_subobject(game, self->entry_list, first);
    object->f198 |= 2u;
    put(game, frame.at(0u), 0x18u);
    put(game, frame.at(8u), second);
    put(game, frame.at(0xCu), first);
    return invoke_object_callback(game, pointer_cast<Object_088936A4>(self->callback_target), frame.at(0u));
}

// Initializes self: vtable 0x08CC1B78 at +0, the six arguments at +4..+0x18, and zeros at +0x34 and +0x1C..+0x2C.
GT_FUNCTION(0x0888E77Cu, Class_08CC1B78_construct, Void, (Game &game, Ptr<Object_0888B1F8> self, Ptr<Object_08865F04_2> field_4, Ptr<Object_0888E77C_2> field_8, u32 field_C, Ptr<Object_0888E77C_4> field_10, Ptr<Object_08865F04_2> field_14, Ptr<Object_08865F04_4> field_18)) {
    self->method_table = pointer_cast<Object_0888D088_table>(methods_08CC1B78);
    self->entry_list = field_4;
    self->race_manager = field_8;
    self->fC = field_C;
    self->f10 = field_10;
    self->f14 = field_14;
    self->callback_target = field_18;
    self->record_table = 0u;
    self->state = 0u;
    self->notify_callback = 0u;
    self->close_callback = 0u;
    self->message_handler = 0u;
    self->hook_callback = 0u;
}

// Calls 0x0888FF7C(a0, a1); when non-zero, 0x0888FE78(a0, a1) runs and the answer is 1 when signed a2 is below
// its result, else 0; when 0x0888FF7C answers 0 the answer is 0.
GT_FUNCTION(0x08890004u, is_item_index_in_range, Word, (Game &game, u32 object, u32 second, u32 limit)) {
    GT_FRAME(0x10u);
    if (has_entry_with_id(game, object, second) == 0u) {
        return 0u;
    }
    const u32 count = get_entry_item_count(game, object, second);
    return signed_of(limit) < signed_of(count) ? 1u : 0u;
}

// Calls 0x0888FC28(first, second); when non-zero, stores first at object+0 and second at object+4, calls
// 0x08890068(object) and answers 1; otherwise answers 0.
GT_FUNCTION(0x08890288u, attach_replay_buffer, Word, (Game &game, Ptr<Object_0888F53C> object, Ptr<Object_0888F53C_1> first, u32 second)) {
    GT_FRAME(0x10u);
    if (is_replay_header_valid(game, first) == 0u) {
        return 0u;
    }
    object->header = first;
    object->f4 = second;
    relocate_file_pointers(game, object);
    return 1u;
}

// Calls 0x0888F548(object) for a record; when its byte-swapped +4 is non-zero, the answer is byte-swapped +0xDC
// alone, else that plus word(object); returns that base plus index * 32.
GT_FUNCTION(0x0889095Cu, get_entry_address_for_stream_record, Word, (Game &game, Ptr<u32> object, u32 index)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0889095C_record> record = func_0888F548(game, pointer_cast<Object_0888F53C>(object));
    const u32 table = __builtin_bswap32(record->table);
    const u32 base = __builtin_bswap32(record->f4) != 0u ? table : table + *object;
    return base + index * 32u;
}

// Calls 0x0888F550(object) for a record; when its byte-swapped +4 is non-zero, the answer is byte-swapped +0xDC
// alone, else that plus word(object); returns that base plus index * 32.
GT_FUNCTION(0x088909BCu, get_entry_address_for_group_check, Word, (Game &game, Ptr<u32> object, u32 index)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088909BC_record> record = func_0888F550(game, pointer_cast<Object_0888F550>(object));
    const Ptr<Object_088909BC_result> table = __builtin_bswap32(record->table);
    const Ptr<Object_088909BC_result> base = __builtin_bswap32(record->f4) != 0u ? table : Ptr<Object_088909BC_result>(table + *object);
    return base + index * 32u;
}

// Calls 0x0888F548(object) for a record; when its byte-swapped +4 is non-zero, the answer is byte-swapped +0xEC
// alone, else that plus word(object); returns that base plus index * 32.
GT_FUNCTION(0x08890AC0u, get_secondary_entry_address, Word, (Game &game, Ptr<u32> object, u32 index)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08890AC0_record> record = func_0888F548(game, pointer_cast<Object_0888F53C>(object));
    const u32 table = __builtin_bswap32(record->table);
    const u32 base = __builtin_bswap32(record->f4) != 0u ? table : table + *object;
    return base + index * 32u;
}

// Calls 0x0888F548(object) for a record; when its byte-swapped +4 is non-zero, the answer is byte-swapped +0xF4
// alone, else that plus word(object); returns that base plus index * 16.
GT_FUNCTION(0x08890B44u, get_tertiary_entry_address, Word, (Game &game, Ptr<u32> object, u32 index)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08890B44_record> record = func_0888F548(game, pointer_cast<Object_0888F53C>(object));
    const u32 table = __builtin_bswap32(record->table);
    const u32 base = __builtin_bswap32(record->f4) != 0u ? table : table + *object;
    return base + index * 16u;
}

} // namespace gt::game

