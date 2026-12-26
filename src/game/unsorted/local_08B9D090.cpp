// Functions that share the helpers of this file.
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Initialises one static pair: when the guard byte is zero and the object can be acquired, fills the object's
// fields and lists and calls func_08B64494; returns the object in v0 and the last high word in v1.
u64 static_pair(Game &game, u32 guard, u32 object, u32 inner, u32 outer) {
    Frame frame(game, 0x10u);
    const u32 flag = static_cast<u32>(s8_at(game, guard));
    u32 high = 0x08D70000u;
    if (flag == 0u) {
        const u64 acquired = func_08B6441C(game, guard);
        high = static_cast<u32>(acquired >> 32);
        if (static_cast<u32>(acquired) != 0u) {
            const u32 first_list = object + 0xCu;
            const u32 second_list = object + 0x1Cu;
            if (object != 0u) {
                put(game, object + 8u, inner);
                put(game, object + 4u, 0u);
                put(game, first_list, 0u);
                put(game, first_list + 8u, 0u);
                put(game, second_list + 8u, 0u);
                put(game, first_list + 4u, 0u);
                put(game, second_list + 4u, 0u);
                put(game, second_list, 0u);
                put(game, object + 0x2Cu, 0u);
                put(game, object, outer);
                put(game, object + 0x30u, 0u);
            }
            const u64 result = func_08B64494(game, guard);
            high = static_cast<u32>(result >> 32);
        }
    }
    return pair(object, high);
}

} // namespace

// Initialises the static pair guarded at 08D754B8, returning its object.
GT_FUNCTION(0x08B9D090u, func_08B9D090, DoubleWord, (Game &game)) {
    return static_pair(game, 0x08D754B8u, 0x08D75928u, 0x08C89848u, 0x08CC0DC8u);
}

// Initialises the static pair guarded at 08D75620, returning its object.
GT_FUNCTION(0x08B9D2BCu, func_08B9D2BC, DoubleWord, (Game &game)) {
    return static_pair(game, 0x08D75620u, 0x08D75960u, 0x08C89848u, 0x08CC0D08u);
}

// Initialises the static pair guarded at 08D754D8, returning its object.
GT_FUNCTION(0x08B9D4E8u, func_08B9D4E8, DoubleWord, (Game &game)) {
    return static_pair(game, 0x08D754D8u, 0x08D75998u, 0x08C89848u, 0x08CC0BF8u);
}

// Initialises the static pair guarded at 08D754E0, returning its object.
GT_FUNCTION(0x08B9D714u, func_08B9D714, DoubleWord, (Game &game)) {
    return static_pair(game, 0x08D754E0u, 0x08D759D0u, 0x08C89848u, 0x08CC07C8u);
}

// Initialises the static pair guarded at 08D75500, returning its object.
GT_FUNCTION(0x08B9D958u, func_08B9D958, DoubleWord, (Game &game)) {
    return static_pair(game, 0x08D75500u, 0x08D75A08u, 0x08C89848u, 0x08CC05C8u);
}

// Initialises the static pair guarded at 08D75540, returning its object.
GT_FUNCTION(0x08B9DB84u, func_08B9DB84, DoubleWord, (Game &game)) {
    return static_pair(game, 0x08D75540u, 0x08D75A40u, 0x08C89848u, 0x08CC02D8u);
}

// Initialises the static pair guarded at 08D75548, returning its object.
GT_FUNCTION(0x08B9E47Cu, func_08B9E47C, DoubleWord, (Game &game)) {
    return static_pair(game, 0x08D75548u, 0x08D75AE8u, 0x08C89848u, 0x08CC0110u);
}

// Initialises the static pair guarded at 08D75550, returning its object.
GT_FUNCTION(0x08B9E6A8u, func_08B9E6A8, DoubleWord, (Game &game)) {
    return static_pair(game, 0x08D75550u, 0x08D75B20u, 0x08C89848u, 0x08CC0028u);
}

// Initialises the static pair guarded at 08D76028, returning its object.
GT_FUNCTION(0x08BB964Cu, func_08BB964C, DoubleWord, (Game &game)) {
    return static_pair(game, 0x08D76028u, 0x08D76090u, 0x08C8A384u, 0x08CC3D58u);
}

// Initialises the static pair guarded at 08D76020, returning its object.
GT_FUNCTION(0x08BB9860u, func_08BB9860, DoubleWord, (Game &game)) {
    return static_pair(game, 0x08D76020u, 0x08D760C8u, 0x08C8A384u, 0x08CC3C98u);
}

// Initialises the static pair guarded at 08D761F0, returning its object.
GT_FUNCTION(0x08BC50ACu, func_08BC50AC, DoubleWord, (Game &game)) {
    return static_pair(game, 0x08D761F0u, 0x08D766D8u, 0x08C8A47Cu, 0x08CC4CD0u);
}

// Initialises the static pair guarded at 08D76208, returning its object.
GT_FUNCTION(0x08BC593Cu, func_08BC593C, DoubleWord, (Game &game)) {
    return static_pair(game, 0x08D76208u, 0x08D76750u, 0x08C8A47Cu, 0x08CC4940u);
}

// Initialises the static pair guarded at 08D76260, returning its object.
GT_FUNCTION(0x08BC5DA8u, func_08BC5DA8, DoubleWord, (Game &game)) {
    return static_pair(game, 0x08D76260u, 0x08D767ACu, 0x08C8A47Cu, 0x08CC4560u);
}

// Initialises the static pair guarded at 08D761F8, returning its object.
GT_FUNCTION(0x08BC6018u, func_08BC6018, DoubleWord, (Game &game)) {
    return static_pair(game, 0x08D761F8u, 0x08D767E4u, 0x08C8A47Cu, 0x08CC4428u);
}

} // namespace gt::game
