// Functions that share the helpers of this file.
#include "gt/globals/08CF5.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08A8.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/08AB.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void drop_buffer_reference(Game &game, u32 buffer, u32 frame_slot) {
    const u32 body = buffer - 0xCu;
    if (body == &g_empty_string_sentinel) return;
    const u32 references = exchange_and_add(game, buffer - 4u, 0xFFFFFFFFu);
    if (static_cast<s32>(references) <= 0) String_free_block(game, body);
}

// Under the lock 0x08CF575C: when 0 <= a1 < 0x089E6B00(a0), bit `bit` of the word at +0x20 of the record 0x089E5814(a0, a1) is set
// to the low bit of flag_word; the lock is then released by a tail call.
void set_record_flag(Game &game, u32 self, u32 index, u32 flag_word, unsigned bit) {
    const u32 flag = flag_word & 0xFFu;
    {
        GT_FRAME(0x20u);
        gt_libc_page_heap_heap_lock(game, &g_m_icon_box_items_mutex);
        if (static_cast<s32>(index) >= 0) {
            const u32 count = get_item_count(game, self);
            const bool inside = static_cast<s32>(index) < static_cast<s32>(count);
            if (inside) {
                const u32 record = get_current_array_element(game, self, index);
                put(game, record + 0x20u, (word(game, record + 0x20u) & ~(1u << bit)) | ((flag & 1u) << bit));
            }
        }
    }
    gt_libc_page_heap_heap_unlock(game, &g_m_icon_box_items_mutex);
}

// Like the string store of batch 197, with the value a flag: when the byte at +0x14 equals `skip_when_zero`'s sense the flag is
// `skip_value`, else it is whether the virtual at +0x30 of the object at *a3 (0x08A5BB7C when null) answers non-zero; 0x08A97A6C
// stores it into a scratch (frame +0), which is copied into a1 (0x08A5BAD8) unless it is a1 itself, then released.
u32 store_flag_string(Game &game, u32 self, u32 destination, u32 list, bool skip_when_zero, u32 skip_value) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 field = u8_at(game, self + 0x14u);
    u32 flag;
    if ((field == 0u) == skip_when_zero) {
        flag = skip_value;
    } else {
        const u32 object = word(game, list);
        if (object == 0u) gt_core_null_object_check(game);
        const u32 answer = call_pointer(game, word(game, word(game, object) + 0x30u), {object}).v0;
        flag = answer != 0u ? 1u : 0u;
    }
    adhoc_new_bool_object(game, address_of(local_0), flag);
    if (destination != address_of(local_0)) gt_core_holder_reset(game, destination, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// a0 = destination slot, source = pointer to a counted buffer: a buffer with a negative count (not shareable) is copied by
// 0x08C74458(body, frame, 0); otherwise one more reference is taken (0x08B6085C(buffer - 4, 1)) unless it is the shared empty body
// 0x08D77498; the buffer pointer goes to the slot.
u32 share_counted_buffer(Game &game, u32 destination, u32 source) {
    const u32 buffer = word(game, source);
    GT_FRAME(0x20u);
    const u32 body = buffer - 0xCu;
    if (static_cast<s32>(word(game, body + 8u)) < 0) {
        const u32 copy = clone_string_data(game, body, frame.at(0u), 0u);
        put(game, destination, copy);
        return copy;
    }
    if (body != &g_empty_string_rep) {
        func_08B6085C(game, buffer - 4u, 1u);
    }
    put(game, destination, buffer);
    return buffer;
}

} // namespace

GT_FUNCTION(0x089E6B2Cu, set_item_flag_bit20, Void, (Game &game, Ptr<Object_089699D8> self, u32 index, u32 flag_word)) {
    set_record_flag(game, self, index, flag_word, 20u);
}

GT_FUNCTION(0x089E6D0Cu, set_item_flag_bit19, Void, (Game &game, Ptr<Object_089699D8> self, u32 index, u32 flag_word)) {
    set_record_flag(game, self, index, flag_word, 19u);
}

GT_FUNCTION(0x089E71ECu, set_item_flag_bit18, Void, (Game &game, Ptr<Object_089699D8> self, u32 index, u32 flag_word)) {
    set_record_flag(game, self, index, flag_word, 18u);
}

GT_FUNCTION(0x089E73CCu, set_item_flag_bit17, Void, (Game &game, Ptr<Object_089699D8> self, u32 index, u32 flag_word)) {
    set_record_flag(game, self, index, flag_word, 17u);
}

GT_FUNCTION(0x089E75ACu, set_item_visible, Void, (Game &game, Ptr<Object_089699D8> self, u32 index, u32 flag_word)) {
    set_record_flag(game, self, index, flag_word, 16u);
}

GT_FUNCTION(0x08A5F2F0u, hULong_to_symbol, Word, (Game &game, Ptr<hULong> self, Ptr<Object_08A5F2F0_1> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, scratch, 4u);
    call_pointer(game, source->method_table->fC, {address_of(scratch)});
    set_interned_name(game, pointer_cast<Object_08A69654>(self), address_of(scratch));
    drop_buffer_reference(game, scratch, frame.at(0u));
    return self;
}

GT_FUNCTION(0x08A60B2Cu, hUInt_to_symbol, Word, (Game &game, Ptr<hUInt> self, Ptr<Object_08A60B2C_1> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, scratch, 4u);
    call_pointer(game, source->f0->fC, {address_of(scratch)});
    set_interned_name(game, pointer_cast<Object_08A69654>(self), address_of(scratch));
    drop_buffer_reference(game, scratch, frame.at(0u));
    return self;
}

GT_FUNCTION(0x08A74394u, hShort_to_symbol, Word, (Game &game, Ptr<hShort> self, Ptr<Object_08A74394_1> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, scratch, 4u);
    call_pointer(game, source->f0->fC, {address_of(scratch)});
    set_interned_name(game, pointer_cast<Object_08A69654>(self), address_of(scratch));
    drop_buffer_reference(game, scratch, frame.at(0u));
    return self;
}

GT_FUNCTION(0x08A84440u, hLong_to_symbol, Word, (Game &game, Ptr<hLong> self, Ptr<Object_08A84440_1> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, scratch, 4u);
    call_pointer(game, source->method_table->fC, {address_of(scratch)});
    set_interned_name(game, pointer_cast<Object_08A69654>(self), address_of(scratch));
    drop_buffer_reference(game, scratch, frame.at(0u));
    return self;
}

GT_FUNCTION(0x08A86B58u, hInt_to_symbol, Word, (Game &game, Ptr<hInt> self, Ptr<Object_08A86B58_1> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, scratch, 4u);
    call_pointer(game, source->method_table->fC, {address_of(scratch)});
    set_interned_name(game, pointer_cast<Object_08A69654>(self), address_of(scratch));
    drop_buffer_reference(game, scratch, frame.at(0u));
    return self;
}

// hULong_to_symbol with other constants:
GT_FUNCTION(0x08A88B80u, hFloat_to_symbol, Word, (Game &game, Ptr<hFloat> self, Ptr<Object_08A88B80_1> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, scratch, 4u);
    call_pointer(game, source->method_table->fC, {address_of(scratch)});
    set_interned_name(game, pointer_cast<Object_08A69654>(self), address_of(scratch));
    drop_buffer_reference(game, scratch, frame.at(0u));
    return self;
}

// hULong_to_symbol with other constants:
GT_FUNCTION(0x08A8BF00u, hDouble_to_symbol, Word, (Game &game, Ptr<hDouble> self, Ptr<Object_08A8BF00_1> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, scratch, 4u);
    call_pointer(game, source->method_table->fC, {address_of(scratch)});
    set_interned_name(game, pointer_cast<Object_08A69654>(self), address_of(scratch));
    drop_buffer_reference(game, scratch, frame.at(0u));
    return self;
}

GT_FUNCTION(0x08A97108u, hByte_to_symbol, Word, (Game &game, Ptr<hByte> self, Ptr<Object_08A97108_1> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, scratch, 4u);
    call_pointer(game, source->method_table->fC, {address_of(scratch)});
    set_interned_name(game, pointer_cast<Object_08A69654>(self), address_of(scratch));
    drop_buffer_reference(game, scratch, frame.at(0u));
    return self;
}

GT_FUNCTION(0x08A97DC8u, store_true_flag_string, Word, (Game &game, Ptr<Object_08A97DC8> self, u32 destination, u32, u32 list)) {
    return store_flag_string(game, self, destination, list, true, 0u);
}

GT_FUNCTION(0x08A97E4Cu, store_false_flag_string, Word, (Game &game, Ptr<Object_08A97DC8> self, u32 destination, u32, u32 list)) {
    return store_flag_string(game, self, destination, list, false, 1u);
}

GT_FUNCTION(0x08A98194u, hBool_to_symbol, Word, (Game &game, Ptr<hBool> self, Ptr<Object_08A98194_1> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, scratch, 4u);
    call_pointer(game, source->method_table->fC, {address_of(scratch)});
    set_interned_name(game, pointer_cast<Object_08A69654>(self), address_of(scratch));
    drop_buffer_reference(game, scratch, frame.at(0u));
    return self;
}

GT_FUNCTION(0x08AB1274u, hUShort_to_symbol, Word, (Game &game, Ptr<hUShort> self, Ptr<Object_08AB1274_1> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, scratch, 4u);
    call_pointer(game, source->method_table->fC, {address_of(scratch)});
    set_interned_name(game, pointer_cast<Object_08A69654>(self), address_of(scratch));
    drop_buffer_reference(game, scratch, frame.at(0u));
    return self;
}

GT_FUNCTION(0x08AB2A20u, hUByte_to_symbol, Word, (Game &game, Ptr<hUByte> self, Ptr<Object_08AB2A20_1> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, scratch, 4u);
    call_pointer(game, source->f0->fC, {address_of(scratch)});
    set_interned_name(game, pointer_cast<Object_08A69654>(self), address_of(scratch));
    drop_buffer_reference(game, scratch, frame.at(0u));
    return self;
}

GT_FUNCTION(0x08C745A8u, share_counted_buffer_2, Word, (Game &game, u32 destination, u32 source)) {
    return share_counted_buffer(game, destination, source);
}

GT_FUNCTION(0x08C7464Cu, share_counted_buffer_3, Word, (Game &game, u32 destination, u32 source)) {
    return share_counted_buffer(game, destination, source);
}

} // namespace gt::game
