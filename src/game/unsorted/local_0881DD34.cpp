// Functions that share the helpers of this file.
#include "gt/globals/08C99.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Appends an element to a vector, growing it when full, and returns the caller's a1 value as the original leaves it.
u32 push_back(Game &game, u32 vector, u32 element) {
    const u32 end = word(game, vector + 4u);
    if (end == word(game, vector + 8u)) {
        const GuestResult result = call_address(game, 0x08B8A03Cu, {vector, end, element});
        return result.a1;
    }
    if (end != 0u) {
        Holder_copy_3(game, end, element);
        const u32 next = word(game, vector + 4u) + 4u;
        put(game, vector + 4u, next);
        return next;
    }
    put(game, vector + 4u, 4u);
    return 4u;
}

} // namespace

// Adds up to 30 entries from the object at +0x354 into the owner's list; flag selects text or plain records.
GT_FUNCTION(0x0881DD34u, list_favorite_cars, Void, (Game &game, Ptr<u32> owner, u32 object, u32 flag)) {
    const u32 masked_flag = flag & 0xFFu;
    GT_FRAME(0x50u);
    const u32 text = frame.at(4u);
    GT_LOCAL(u32, plain, 0u);
    const u32 object_slot = frame.at(0x10u);
    put(game, object_slot, object);

    (void)hArray_new_object(game, owner);
    Ptr<Object_08857B24_1> entry = word(game, object_slot) + 0x354u;
    for (u32 done = 0u; done != 0x1Eu; ++done, ++entry) {
        const u64 key = CarParameter_car_code(game, entry);
        if (key == 0xFFFFFFFFFFFFFFFFull) break;
        if (masked_flag != 0u) {
            const u64 again = CarParameter_car_code(game, entry);
            const GuestResult color = call_address(game, 0x088A6164u, {entry});
            const u32 low_code = static_cast<u32>(again);
            const u32 high_code = static_cast<u32>(again >> 32);
            const u32 code = get_color_owned_count(game, word(game, object_slot), color.a1, low_code, high_code, color.v0);
            const Ptr<Object_08A8220C> holder = *owner;
            if (holder == 0u) (void)call_address(game, 0x08A5BB7Cu, {text_08C99264});
            const u64 low = CarParameter_car_code(game, entry);
            const GuestResult high_color = call_address(game, 0x088A6164u, {entry});
            func_0884CD28(game, text, high_color.a1, static_cast<u32>(low), static_cast<u32>(low >> 32), high_color.v0, code);
            const u32 after_push = push_back(game, holder + 0x14u, text);
            (void)call_address(game, 0x08A5B9ECu, {text, after_push});
        } else {
            const Ptr<Object_08A8220C> holder = *owner;
            if (holder == 0u) (void)call_address(game, 0x08A5BB7Cu, {text_08C99264});
            make_car_parameter_holder(game, address_of(plain), entry, 0u);
            const u32 after_push = push_back(game, holder + 0x14u, address_of(plain));
            (void)call_address(game, 0x08A5B9ECu, {address_of(plain), after_push});
        }
    }
}

} // namespace gt::game
