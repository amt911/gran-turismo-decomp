// Functions that share the helpers of this file.
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CC0.hpp"
#include "gt/globals/08CF5.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 sext(u32 value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<u32>(static_cast<s32>(value << shift) >> shift);
}

// A function-local static, guarded by the flag byte at `flag`: 0x08B6441C(flag) says whether this call constructs it; the object at
// `object` is built by `construct(object, klass, size)`, gets `vtable`, is registered by 0x08B9D88C, and 0x08B64494(flag) ends the guard.
void construct_once(Game &game, u32 flag, u32 object, u32 klass, u32 size, u32 construct, u32 vtable) {
    bool end_guard = false;
    {
        GT_FRAME(0x10u);
        const u32 guard = sext(u8_at(game, flag), 8);
        if (guard == 0u) {
            const u32 acquired = static_cast<u32>(cxa_guard_acquire(game, flag));
            if (acquired != 0u) {
                if (object != 0u) {
                    call_address(game, construct, {object, klass, size});
                    put(game, object, vtable);
                    func_08B9D88C(game);
                }
                end_guard = true;
            }
        }
    }
    if (end_guard) cxa_guard_release(game, flag);
}

// a0 = self: when the virtual at +0x28 answers 0 the result is `fallback(self, self)`, else a handle is built in the frame
// (0x08A56884(frame, self)), the object at its address (0x08A5BB7C reports a null one) answers its virtual `slot`, and the handle is
// released (0x08A5B9EC); the result is that answer.
u32 answer_virtual(Game &game, u32 self, u32 fallback, u32 slot) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 available = call_pointer(game, word(game, word(game, self) + 0x28u), {self}).v0;
    u32 result;
    if (available == 0u) {
        result = call_address(game, fallback, {self, self}).v0;
    } else {
        build_held_value_from_object(game, pointer_cast<stArray>(&local_0), self);
        const u32 object = local_0;
        if (object == 0u) gt_core_null_object_check(game);
        result = call_pointer(game, word(game, word(game, object) + slot), {object}).v0;
        gt_core_holder_destroy(game, &local_0);
    }
    return result;
}

// Under the lock 0x08CF575C: whether 0 <= a1 < 0x089E6B00(a0) and a flag of the record 0x089E5A1C(a0, a1) (the bits of `mask` in the word
// at +0x20) is set; v0 = 1 or 0. The lock is released with 0x08B3457C(lock).
u32 record_flag_set(Game &game, u32 self, u32 index, u32 mask) {
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, &g_m_icon_box_items_mutex);
    bool set = false;
    if (static_cast<s32>(index) >= 0) {
        const u32 count = get_item_count(game, self);
        const bool inside = static_cast<s32>(index) < static_cast<s32>(count);
        if (inside) {
            const u32 record = get_current_array_element_2(game, self, index);
            const u32 bits = word(game, record + 0x20u) & mask;
            set = bits != 0u;
        }
    }
    gt_libc_page_heap_heap_unlock(game, &g_m_icon_box_items_mutex);
    return set ? 1u : 0u;
}

} // namespace

GT_FUNCTION(0x089E6C80u, has_item_flag_bit20, Word, (Game &game, Ptr<Object_089699D8> self, u32 index)) {
    return record_flag_set(game, self, index, 0x100000u);
}

GT_FUNCTION(0x089E6E60u, has_item_flag_bit19, Word, (Game &game, Ptr<Object_089699D8> self, u32 index)) {
    return record_flag_set(game, self, index, 0x80000u);
}

GT_FUNCTION(0x089E7340u, has_item_flag_bit18, Word, (Game &game, Ptr<Object_089699D8> self, u32 index)) {
    return record_flag_set(game, self, index, 0x40000u);
}

GT_FUNCTION(0x089E7520u, has_item_flag_bit17, Word, (Game &game, Ptr<Object_089699D8> self, u32 index)) {
    return record_flag_set(game, self, index, 0x20000u);
}

GT_FUNCTION(0x089E7700u, is_item_visible, Word, (Game &game, Ptr<Object_089699D8> self, u32 index)) {
    return record_flag_set(game, self, index, 0x10000u);
}

GT_FUNCTION(0x08A57034u, stRecord_to_bool, Word, (Game &game, Ptr<Object_08A54104_1> self)) {
    return answer_virtual(game, self, 0x08A76DA8u, 0x30u);
}

GT_FUNCTION(0x08A570C0u, stRecord_to_int8, Word, (Game &game, Ptr<Object_08A54104_1> self)) {
    return answer_virtual(game, self, 0x08A76DB0u, 0x34u);
}

GT_FUNCTION(0x08A5714Cu, stRecord_to_int16, Word, (Game &game, Ptr<Object_08A54104_1> self)) {
    return answer_virtual(game, self, 0x08A76DB8u, 0x38u);
}

GT_FUNCTION(0x08A571D8u, stRecord_to_int32, Word, (Game &game, Ptr<Object_08A54104_1> self)) {
    return answer_virtual(game, self, 0x08A76DC0u, 0x3Cu);
}

GT_FUNCTION(0x08A57304u, stRecord_to_uint8, Word, (Game &game, Ptr<Object_08A54104_1> self)) {
    return answer_virtual(game, self, 0x08A76DD4u, 0x44u);
}

GT_FUNCTION(0x08A57390u, stRecord_to_uint16, Word, (Game &game, Ptr<Object_08A54104_1> self)) {
    return answer_virtual(game, self, 0x08A76DDCu, 0x48u);
}

GT_FUNCTION(0x08A5741Cu, stRecord_to_uint32, Word, (Game &game, Ptr<Object_08A54104_1> self)) {
    return answer_virtual(game, self, 0x08A76DE4u, 0x4Cu);
}

GT_FUNCTION(0x08BA2D18u, func_08BA2D18, Void, (Game &game)) {
    construct_once(game, data_construct_once_record_1, data_08D75CF8, text_08CA024C, 0x70u, 0x08BA2CD4u, methods_08CC0B30);
}

GT_FUNCTION(0x08BA2E08u, func_08BA2E08, Void, (Game &game)) {
    construct_once(game, data_construct_once_record_2, data_08D75D08, text_08CA0264, 0x6Cu, 0x08BA2DC4u, methods_08CC0AE0);
}

GT_FUNCTION(0x08BA2EF8u, func_08BA2EF8, Void, (Game &game)) {
    construct_once(game, data_construct_once_record_3, data_08D75D18, text_08CA0278, 0x68u, 0x08BA2EB4u, methods_08CC0A90);
}

GT_FUNCTION(0x08BA2FE8u, func_08BA2FE8, Void, (Game &game)) {
    construct_once(game, data_construct_once_record_4, data_08D75D28, text_08CA0290, 0x64u, 0x08BA2FA4u, methods_08CC0A40);
}

GT_FUNCTION(0x08BA30D8u, func_08BA30D8, Void, (Game &game)) {
    construct_once(game, data_construct_once_record_5, data_08D75D38, text_08CA029C, 0x60u, 0x08BA3094u, methods_08CC09F0);
}

} // namespace gt::game
