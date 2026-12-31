// Functions that share the helpers of this file.
#include "gt/globals/08CB0.hpp"
#include "gt/types/08A7.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 checked(Game &game, u32 ref_slot, u32 text) {
    const u32 object = word(game, ref_slot);
    if (object == 0u) (void)gt_core_null_object_check(game);
    return object;
}

} // namespace

GT_FUNCTION(0x08A79AECu, hObject_copy_container, Word, (Game &game, u32 result, Ptr<Object_08A79AEC_1> object)) {
    constexpr u32 kIteratorText = text_08CB0E90;
    constexpr u32 kDictionaryText = text_08CB0F20;
    constexpr u32 kPairText = text_08CB0E38;
    GT_FRAME(0x50u);
    GT_LOCAL(u32, container, 0xCu);
    if (call_pointer(game, object->method_table->f78, {object}).v0 != 0u) {
        const u32 size = call_pointer(game, object->method_table->f7C, {object}).v0;
        ArrayObject_make(game, &container, size);
        if (size != 0u) {
            GT_LOCAL(u32, element, 8u);
            u32 index = 0u;
            do {
                const u32 target = word(game, container + 0x14u) + 4u * index;
                const u32 method = object->method_table->f84;
                call_pointer(game, method, {address_of(element), object, index});
                ++index;
                if (target != address_of(element)) (void)gt_core_holder_reset(game, target, element);
                gt_core_holder_destroy(game, &element);
            } while (index != size);
        }
        Holder_copy_3(game, result, &container);
        gt_core_holder_destroy(game, &container);
        return result;
    }
    if (call_pointer(game, object->method_table->f90, {object}).v0 == 0u) {
        Holder_make_empty(game, result);
        return result;
    }
    GT_LOCAL(u32, iterator_ref, 0x10u);
    GT_LOCAL(u32, pair_ref, 0x14u);
    GT_LOCAL(u32, key_slot, 4u);
    GT_LOCAL(u32, value_slot, 0u);
    hMap_new_object(game, &container);
    call_pointer(game, object->method_table->fA8, {address_of(iterator_ref), object});
    for (;;) {
        Ptr<Object_08A79AEC_holder> holder = checked(game, address_of(iterator_ref), kIteratorText);
        Ptr<Object_08A79AEC_inner> inner = holder->inner;
        if (call_pointer(game, inner->method_table->f8, {inner}).v0 == 0u) break;
        inner = holder->inner;
        call_pointer(game, inner->method_table->fC, {inner, address_of(container)});
        holder = checked(game, address_of(iterator_ref), kIteratorText);
        Holder_copy_3(game, address_of(pair_ref), address_of(holder->inner->f4));
        const Ptr<Object_08A79AEC_dictionary> dictionary = checked(game, address_of(container), kDictionaryText);
        const u32 setter = dictionary->method_table->fA0;
        Ptr<Object_08A79AEC_pair_value> pair_value = checked(game, address_of(pair_ref), kPairText);
        call_pointer(game, pair_value->method_table->f84, {address_of(key_slot), pair_value, 0u});
        pair_value = checked(game, address_of(pair_ref), kPairText);
        call_pointer(game, pair_value->method_table->f84, {address_of(value_slot), pair_value, 1u});
        call_pointer(game, setter, {dictionary, address_of(key_slot), address_of(value_slot)});
        gt_core_holder_destroy(game, &value_slot);
        gt_core_holder_destroy(game, &key_slot);
        gt_core_holder_destroy(game, &pair_ref);
    }
    Holder_copy_3(game, result, &container);
    gt_core_holder_destroy(game, &iterator_ref);
    gt_core_holder_destroy(game, &container);
    return result;
}

} // namespace gt::game
