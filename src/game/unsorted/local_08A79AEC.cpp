// Functions that share the helpers of this file.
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

GT_FUNCTION(0x08A79AECu, func_08A79AEC, Word, (Game &game, u32 result, u32 object)) {
    constexpr u32 kIteratorText = 0x08CB0E90u;
    constexpr u32 kDictionaryText = 0x08CB0F20u;
    constexpr u32 kPairText = 0x08CB0E38u;
    Frame frame(game, 0x50u);
    const u32 container = frame.at(0xCu);
    if (call_pointer(game, word(game, word(game, object) + 0x78u), {object}).v0 != 0u) {
        const u32 size = call_pointer(game, word(game, word(game, object) + 0x7Cu), {object}).v0;
        func_08A98C1C(game, container, size);
        if (size != 0u) {
            const u32 element = frame.at(8u);
            u32 index = 0u;
            do {
                const u32 target = word(game, word(game, container) + 0x14u) + 4u * index;
                const u32 method = word(game, word(game, object) + 0x84u);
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
    if (call_pointer(game, word(game, word(game, object) + 0x90u), {object}).v0 == 0u) {
        func_08A76AA0(game, result);
        return result;
    }
    const u32 iterator_ref = frame.at(0x10u);
    const u32 pair_ref = frame.at(0x14u);
    const u32 key_slot = frame.at(4u);
    const u32 value_slot = frame.at(0u);
    func_08A813F4(game, container);
    call_pointer(game, word(game, word(game, object) + 0xA8u), {iterator_ref, object});
    for (;;) {
        u32 holder = checked(game, iterator_ref, kIteratorText);
        u32 inner = word(game, holder + 0x14u);
        if (call_pointer(game, word(game, word(game, inner) + 0x8u), {inner}).v0 == 0u) break;
        inner = word(game, holder + 0x14u);
        call_pointer(game, word(game, word(game, inner) + 0xCu), {inner, container});
        holder = checked(game, iterator_ref, kIteratorText);
        func_08A76ABC(game, pair_ref, word(game, holder + 0x14u) + 4u);
        const u32 dictionary = checked(game, container, kDictionaryText);
        const u32 setter = word(game, word(game, dictionary) + 0xA0u);
        u32 pair_value = checked(game, pair_ref, kPairText);
        call_pointer(game, word(game, word(game, pair_value) + 0x84u), {key_slot, pair_value, 0u});
        pair_value = checked(game, pair_ref, kPairText);
        call_pointer(game, word(game, word(game, pair_value) + 0x84u), {value_slot, pair_value, 1u});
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
