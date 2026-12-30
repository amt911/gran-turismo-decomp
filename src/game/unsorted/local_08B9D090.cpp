// Functions that share the helpers of this file.
#include "gt/globals/08C89.hpp"
#include "gt/globals/08C8A.hpp"
#include "gt/globals/08CC0.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08CC4.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Initialises one static pair: when the guard byte is zero and the object can be acquired, fills the object's
// fields and lists and calls cxa_guard_release; returns the object in v0 and the last high word in v1.
u64 static_pair(Game &game, u32 guard, u32 object, u32 inner, u32 outer) {
    GT_FRAME(0x10u);
    const u32 flag = static_cast<u32>(s8_at(game, guard));
    u32 high = 0x08D70000u;
    if (flag == 0u) {
        const u64 acquired = cxa_guard_acquire(game, guard);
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
            (void)cxa_guard_release(game, guard);
            high = second_list;  // v1 still holds it
        }
    }
    return pair(object, high);
}

} // namespace

// Initialises the static pair guarded at 08D754B8, returning its object.
GT_FUNCTION(0x08B9D090u, func_08B9D090, DoubleWord, (Game &game)) {
    return static_pair(game, data_08D754B8, data_08D75928, data_record_type_descriptor, methods_08CC0DC8);
}

// Initialises the static pair guarded at 08D75620, returning its object.
GT_FUNCTION(0x08B9D2BCu, func_08B9D2BC, DoubleWord, (Game &game)) {
    return static_pair(game, data_08D75620, data_08D75960, data_record_type_descriptor, methods_08CC0D08);
}

// Initialises the static pair guarded at 08D754D8, returning its object.
GT_FUNCTION(0x08B9D4E8u, func_08B9D4E8, DoubleWord, (Game &game)) {
    return static_pair(game, data_08D754D8, data_08D75998, data_record_type_descriptor, methods_08CC0BF8);
}

// Initialises the static pair guarded at 08D754E0, returning its object.
GT_FUNCTION(0x08B9D714u, func_08B9D714, DoubleWord, (Game &game)) {
    return static_pair(game, data_08D754E0, data_08D759D0, data_record_type_descriptor, methods_08CC07C8);
}

// Initialises the static pair guarded at 08D75500, returning its object.
GT_FUNCTION(0x08B9D958u, func_08B9D958, DoubleWord, (Game &game)) {
    return static_pair(game, data_08D75500, data_08D75A08, data_record_type_descriptor, methods_08CC05C8);
}

// Initialises the static pair guarded at 08D75540, returning its object.
GT_FUNCTION(0x08B9DB84u, func_08B9DB84, DoubleWord, (Game &game)) {
    return static_pair(game, data_08D75540, data_08D75A40, data_record_type_descriptor, methods_08CC02D8);
}

// Initialises the static pair guarded at 08D75548, returning its object.
GT_FUNCTION(0x08B9E47Cu, func_08B9E47C, DoubleWord, (Game &game)) {
    return static_pair(game, data_08D75548, data_08D75AE8, data_record_type_descriptor, methods_08CC0110);
}

// Initialises the static pair guarded at 08D75550, returning its object.
GT_FUNCTION(0x08B9E6A8u, func_08B9E6A8, DoubleWord, (Game &game)) {
    return static_pair(game, data_08D75550, data_08D75B20, data_record_type_descriptor, methods_08CC0028);
}

// Initialises the static pair guarded at 08D76028, returning its object.
GT_FUNCTION(0x08BB964Cu, func_08BB964C, DoubleWord, (Game &game)) {
    return static_pair(game, data_08D76028, data_08D76090, data_08C8A384, methods_08CC3D58);
}

// Initialises the static pair guarded at 08D76020, returning its object.
GT_FUNCTION(0x08BB9860u, func_08BB9860, DoubleWord, (Game &game)) {
    return static_pair(game, data_08D76020, data_08D760C8, data_08C8A384, methods_08CC3C98);
}

// Initialises the static pair guarded at 08D761F0, returning its object.
GT_FUNCTION(0x08BC50ACu, get_static_pair_object, DoubleWord, (Game &game)) {
    return static_pair(game, data_static_pair_object_is_ready, data_static_pair_object_storage, data_static_type_descriptor, methods_08CC4CD0);
}

// Initialises the static pair guarded at 08D76208, returning its object.
GT_FUNCTION(0x08BC593Cu, init_static_pair, DoubleWord, (Game &game)) {
    return static_pair(game, data_static_pair_is_ready, data_08D76750, data_static_type_descriptor, methods_08CC4940);
}

// Initialises the static pair guarded at 08D76260, returning its object.
GT_FUNCTION(0x08BC5DA8u, func_08BC5DA8, DoubleWord, (Game &game)) {
    return static_pair(game, data_08D76260, data_08D767AC, data_static_type_descriptor, methods_08CC4560);
}

// Initialises the static pair guarded at 08D761F8, returning its object.
GT_FUNCTION(0x08BC6018u, func_08BC6018, DoubleWord, (Game &game)) {
    return static_pair(game, data_08D761F8, data_08D767E4, data_static_type_descriptor, methods_08CC4428);
}

} // namespace gt::game
