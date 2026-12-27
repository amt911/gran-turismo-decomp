// Functions that share the helpers of this file.
#include "gt/types/08A5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 object_of(Game &game, u32 reference, u32 name) {
    const u32 object = word(game, reference);
    if (object == 0u) gt_core_null_object_check(game);
    return object;
}

} // namespace

GT_FUNCTION(0x08A5B070u, func_08A5B070, Word, (Game &game, Ptr<Object_08A56884> source, Ptr<Object_08A5B070_1> destination, Ptr<Object_08808608> argument_value)) {
    u32 result = 0u;
    constexpr u32 kArgumentName = 0x08CAFB14u;
    constexpr u32 kBufferName = 0x08CAFB04u;
    Frame frame(game, 0x50u);
    const u32 element = frame.at(0u);  // the element reference
    const u32 view = frame.at(4u);     // the view reference

    u32 object = object_of(game, argument_value, kArgumentName);
    if (call_pointer(game, Ptr<Object_08A5B070_object>(object)->f0->f78, {object}).v0 != 0u) {
        object = object_of(game, argument_value, kArgumentName);
        const u32 length = call_pointer(game, Ptr<Object_08A5B070_object>(object)->f0->f7C, {object}).v0;
        const u32 limit = source->f38.f0[1u];
        const u32 count = limit < length ? limit : length;
          // sltu v0, v1, v0 (movn leaves it)
        if (count == 0u) return limit < length ? 1u : 0u;
        for (u32 index = 0u;;) {
            const Ptr<Object_08A5B070_holder> holder = object_of(game, source + 0x38u, kBufferName);
            const u32 stride = call_pointer(game, holder->f0->f120, {holder}).v0;
            const u32 offset = index * stride;
            Ptr<u8> data = destination->f18.f0[1u];
            if (data == 0u) {
                const Ptr<Object_08A5B070_reference> reference = destination->f18.f0[0u];
                if (reference == 0u) gt_core_null_object_check(game);
                data = reference->fC;
            }
            func_08A57B54(game, view, address_of(source->f38), address_of(destination->f18), address_of(data[offset]));
            const Ptr<Object_08A5B070_made> made = word(game, view);
            if (made == 0u) gt_core_null_object_check(game);
            const u32 store = made->f0->fF4;
            const Ptr<u32> item = object_of(game, argument_value, kArgumentName);
            low_word_before(game, *item); call_slot(game, item, 0x84u, {element, item, index});
            ++index;
            call_address(game, store, {made, element});  // jalr s2: v0 is not the target
            gt_core_holder_destroy(game, element);
            result = gt_core_holder_destroy(game, view);
            if (index == count) break;
        }
        return result;
    }

    object = object_of(game, argument_value, kArgumentName);
    if ((result = call_pointer(game, Ptr<Object_08A5B070_object_v2>(object)->f0->fD4, {object}).v0) == 0u) return result;
    const u32 store = destination->f0->fE0;
    object = object_of(game, argument_value, kArgumentName);
    const u32 first = call_pointer(game, Ptr<Object_08A5B070_object_v3>(object)->f0->fDC, {object, 0u}).v0;
    object = object_of(game, argument_value, kArgumentName);
    const u32 second = call_pointer(game, Ptr<Object_08A5B070_object_v4>(object)->f0->fD8, {object}).v0;
    low_word_before(game, second); return call_address(game, store, {destination, 0u, first, second}).v0;  // jalr s2: v0 stays the 0xD8 result
}

} // namespace gt::game
