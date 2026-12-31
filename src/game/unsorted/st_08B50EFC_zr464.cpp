// Structured rewrites of functions from 08B50EFC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D6E.hpp"
#include "gt/globals/08D72.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08B5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Compares two string records (each starting with a data pointer): 1 when equal, 0 when not. Equal data pointers answer 1
// at once; otherwise the blocks behind them (+0x10) are compared (a null one answering 0), then the temporaries at sp+8 / sp+4
// take both strings (0x08B5C4B0), are compared over the shorter length (0x08B36170) and released.
GT_FUNCTION(0x08B5C7D0u, is_locale_equal, Word, (Game &game, Ptr<Object_08B5C7D0> value, Ptr<Object_08B5C7D0_1> other_string)) {
    const Ptr<Object_08B5C7D0> left = value;
    const Ptr<Object_08B5C7D0_1> right = other_string;
    GT_FRAME(0x40u);
    u32 equal;
    {
        Saved saved(game.rt, game.ctx, frame, {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {19u, 0x2Cu}, {20u, 0x30u},
                                     {21u, 0x34u}, {22u, 0x38u}, {31u, 0x3Cu}});
        const Ptr<Object_08B5C7D0_left_data> left_data = left->f0;
        const Ptr<Object_08B5C7D0_right_data> right_data = right->right_data;
        if (left_data == right_data) {
            return 1u;
        }
        const Ptr<Object_08B5C7D0_left_rep> left_rep = left_data->f10;
        const Ptr<u8> left_string = left_rep->f0;
        if (left_string == 0u) {
            return 0u;
        }
        const Ptr<Object_08B5C7D0_right_rep> right_rep = right_data->right_rep;
        const Ptr<u8> right_string = right_rep->right_string;
        if (right_string == 0u) {
            return 0u;
        }
        if (gt_libc_strcmp(game, left_string, right_string) != 0u) {
            return 0u;
        }
        if (left_rep->f4 == 0u && right_rep->f4 == 0u) {
            return 1u;
        }
        build_name_value_string(game, frame.at(0x8u), pointer_cast<Object_08B5C4B0_1>(left));
        build_name_value_string(game, frame.at(0x4u), pointer_cast<Object_08B5C4B0_1>(right));
        const Ptr<Object_08838DA8_1> second = word(game, frame.at(0x4u));
        Ptr<Object_08838DA8_1> first = word(game, frame.at(0x8u));
        const u32 second_length = word(game, second - 0xCu);
        const u32 first_length = word(game, first - 0xCu);
        put(game, frame.at(0x10u), second_length);
        put(game, frame.at(0xCu), first_length);
        const Ptr<Object_08B5C7D0_shorter> shorter = second_length < first_length ? frame.at(0x10u) : frame.at(0xCu);
        const u32 compared = gt_libc_memcmp(game, first, second, shorter->length);
        u32 difference = first_length - second_length;
        if (compared != 0u) difference = compared;
        equal = difference < 1u ? 1u : 0u;
        // Release the two temporaries, except the shared representation at 0x08D77498.
        if (second - 0xCu != &g_empty_string_rep) {
            if (signed_of(exchange_and_add(game, second - 4u, 0xFFFFFFFFu)) <= 0)
                func_08C74884(game, second - 0xCu);
            first = word(game, frame.at(0x8u));
        }
        if (first - 0xCu != &g_empty_string_rep) {
            if (signed_of(exchange_and_add(game, first - 4u, 0xFFFFFFFFu)) <= 0)
                func_08C74884(game, first - 0xCu);
        }
    }
    return equal;
}

// Builds the two-word object at 0x08D726DC through 0x08B5D788(object, 2), stores it in the globals 0x08D6E120 and
// 0x08D6E124 and tail-calls 0x08B5C14C(0x08D726D8, object).
GT_FUNCTION(0x08B5DDFCu, initialize_global_object, Void, (Game &game)) {
    constexpr u32 kObject = &g_08D726DC;
    {
        GT_FRAME(0x10u);
        Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        construct_global_locale_object(game, kObject, 2u);
        g_global_object_handle = kObject;
        g_global_locale = kObject;
    }
      // the upper half of the global's address, still in v0
    func_08B5C14C(game, &g_once_initialized_object, kObject);
}

} // namespace gt::game
