// Functions that share the helpers of this file.
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 copy_elements_backward(Game &game, u32 end, u32 destination, s32 count) {
    for (s32 i = 0; i < count; ++i) {
        end -= 8u;
        const u32 first = word(game, end);
        const u32 second = word(game, end + 4u);
        destination -= 8u;
        put(game, destination, first);
        put(game, destination + 4u, second);
    }
    return destination;
}

} // namespace

GT_FUNCTION(0x08BF9C34u, func_08BF9C34, Void,
            (Game &game, u32 first_begin, u32 first_end, u32 second_begin, u32 second_end, u32 destination)) {
    const auto count_of = [](u32 end, u32 begin) { return static_cast<s32>(end - begin) >> 3; };
    if (first_begin == first_end) {
        (void)(copy_elements_backward(game, second_end, destination, count_of(second_end, second_begin)));
        return;
    }
    if (second_begin == second_end) {
        (void)(copy_elements_backward(game, first_end, destination, count_of(first_end, first_begin)));
        return;
    }
    u32 first_last = first_end - 8u;
    u32 second_last = second_end - 8u;
    for (;;) {
        const u32 second_object = word(game, second_last);
        const u32 first_object = word(game, first_last);
        const s32 second_key = static_cast<s32>(word(game, second_object + 0x134u));
        const s32 first_key = static_cast<s32>(word(game, first_object + 0x134u));
        bool take_first;
        if (second_key < first_key) take_first = true;
        else if (first_key < second_key) take_first = false;
        else take_first = static_cast<s32>(word(game, second_last + 4u)) < static_cast<s32>(word(game, first_last + 4u));
        if (take_first) {
            const u32 first_word = word(game, first_last);
            const u32 second_word = word(game, first_last + 4u);
            destination -= 8u;
            put(game, destination, first_word);
            put(game, destination + 4u, second_word);
            if (first_last == first_begin) {
                (void)(copy_elements_backward(game, second_last + 8u, destination,
                                                    count_of(second_last + 8u, second_begin)));
                return;
            }
            first_last -= 8u;
        } else {
            const u32 first_word = word(game, second_last);
            const u32 second_word = word(game, second_last + 4u);
            destination -= 8u;
            put(game, destination, first_word);
            put(game, destination + 4u, second_word);
            if (second_last == second_begin) {
                (void)(copy_elements_backward(game, first_last + 8u, destination,
                                                    count_of(first_last + 8u, first_begin)));
                return;
            }
            second_last -= 8u;
        }
    }
}

} // namespace gt::game
