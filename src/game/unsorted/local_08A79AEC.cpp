// Functions that share the helpers of this file.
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

GT_FUNCTION(0x08A79AECu, func_08A79AEC, Word, (Game &game, u32 result, Ptr<Object_08A79AEC_1> object)) {
    constexpr u32 kIteratorText = 0x08CB0E90u;
    constexpr u32 kDictionaryText = 0x08CB0F20u;
    constexpr u32 kPairText = 0x08CB0E38u;
    Frame frame(game, 0x50u);
    const u32 container = frame.at(0xCu);
    if (call_pointer(game, object->f0->f78, {object}).v0 != 0u) {
        const u32 size = call_pointer(game, object->f0->f7C, {object}).v0;
        func_08A98C1C(game, container, size);
        if (size != 0u) {
            const u32 element = frame.at(8u);
            u32 index = 0u;
            do {
                const u32 target = word(game, word(game, container) + 0x14u) + 4u * index;
                const u32 method = object->f0->f84;
                call_pointer(game, method, {element, object, index});
                ++index;
                if (target != element) (void)gt_core_holder_reset(game, target, word(game, element));
                gt_core_holder_destroy(game, element);
            } while (index != size);
        }
        func_08A76ABC(game, result, container);
        gt_core_holder_destroy(game, container);
        return result;
    }
    if (call_pointer(game, object->f0->f90, {object}).v0 == 0u) {
        func_08A76AA0(game, result);
        return result;
    }
    const u32 iterator_ref = frame.at(0x10u);
    const u32 pair_ref = frame.at(0x14u);
    const u32 key_slot = frame.at(4u);
    const u32 value_slot = frame.at(0u);
    func_08A813F4(game, container);
    call_pointer(game, object->f0->fA8, {iterator_ref, object});
    for (;;) {
        Ptr<Object_08A79AEC_holder> holder = checked(game, iterator_ref, kIteratorText);
        Ptr<Object_08A79AEC_inner> inner = holder->f14;
        if (call_pointer(game, inner->f0->f8, {inner}).v0 == 0u) break;
        inner = holder->f14;
        call_pointer(game, inner->f0->fC, {inner, container});
        holder = checked(game, iterator_ref, kIteratorText);
        func_08A76ABC(game, pair_ref, address_of(holder->f14->f4));
        const Ptr<Object_08A79AEC_dictionary> dictionary = checked(game, container, kDictionaryText);
        const u32 setter = dictionary->f0->fA0;
        Ptr<Object_08A79AEC_pair_value> pair_value = checked(game, pair_ref, kPairText);
        call_pointer(game, pair_value->f0->f84, {key_slot, pair_value, 0u});
        pair_value = checked(game, pair_ref, kPairText);
        call_pointer(game, pair_value->f0->f84, {value_slot, pair_value, 1u});
        call_pointer(game, setter, {dictionary, key_slot, value_slot});
        gt_core_holder_destroy(game, value_slot);
        gt_core_holder_destroy(game, key_slot);
        gt_core_holder_destroy(game, pair_ref);
    }
    func_08A76ABC(game, result, container);
    gt_core_holder_destroy(game, iterator_ref);
    gt_core_holder_destroy(game, container);
    return result;
}

} // namespace gt::game
