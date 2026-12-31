// Adhoc's boxed value types: integer, float, boolean and 64-bit integer objects, and the factories
// every native uses to return one (src/game/adhoc/value.cpp calls them). Each object is an Adhoc
// object (vtable, strong and weak counts — src/core/refcount.cpp) with the value after it.
//
// Name evidence: the decompiled natives that return integers, floats, booleans and 64-bit codes
// through these factories (MUnit getters, Math.sqrt, MSpecDB.isDirt, MSpecDB.getCarCode...), and the
// stored width (word, float register, byte, doubleword).
#include "gt/globals/08CB8.hpp"
#include "gt/globals/08CBB.hpp"
#include "gt/globals/08CBC.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A8.hpp"
#include "gt/types/08A9.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

namespace {

// Adhoc's boxed value types: integer, float, boolean and 64-bit integer objects, and the factories
// every native uses to return one (src/game/adhoc/value.cpp calls them). Each object is an Adhoc
// object (vtable, strong and weak counts — src/core/refcount.cpp) with the value after it.
//
// Name evidence: the decompiled natives that return integers, floats, booleans and 64-bit codes
// through these factories (MUnit getters, Math.sqrt, MSpecDB.isDirt, MSpecDB.getCarCode...), and the
// stored width (word, float register, byte, doubleword).

constexpr std::uint32_t kIntegerVtable = methods_of_hInt;
constexpr std::uint32_t kFloatVtable = methods_of_hFloat;
constexpr std::uint32_t kBoolVtable = methods_of_hBool;
constexpr std::uint32_t kLongVtable = methods_of_hULong;

constexpr std::uint32_t kValue = 0x14u;      // integer, float, boolean (byte)
constexpr std::uint32_t kLongValue = 0x18u;  // 64-bit integer (low word; high word at +0x1C)

// *out = a holder of the freshly constructed `object` (the original passes it through a stack slot).
void hand_out(Game &game, std::uint32_t out, std::uint32_t slot, std::uint32_t object) {
    put(game, slot, object);
    (void)Holder_copy(game, out, slot);
}

} // namespace

// Constructs an integer object at `object` holding `value`.
GT_FUNCTION(0x08A854CCu, adhoc_construct_integer, Void, (Game &game, Ptr<Object_08A854CC> object, u32 value)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(object));
    object->f14 = value;
    object->method_table = kIntegerVtable;
}

// Constructs a float object at `object` holding `value`.
GT_FUNCTION(0x08A87708u, adhoc_construct_float, Void, (Game &game, Ptr<Object_08A87708> object, float value)) {
    GT_FRAME(0x20u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(object));
    object->f14 = std::bit_cast<std::uint32_t>(value);
    object->method_table = kFloatVtable;
}

// Constructs a boolean object at `object` holding the low byte of `value`.
GT_FUNCTION(0x08A973BCu, adhoc_construct_bool, Void, (Game &game, Ptr<Object_08A973BC> object, u32 value)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(object));
    object->f14 = static_cast<std::uint8_t>(value);
    object->method_table = kBoolVtable;
}

// Constructs a 64-bit integer object at `object` holding the low:high pair.
GT_FUNCTION(0x08A5D7A0u, adhoc_construct_long, Void, (Game &game, Ptr<Object_08A5D7A0> object, u32, u32 low, u32 high)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(object));
    object->low = low;
    object->f1C = high;
    object->f0 = kLongVtable;
}

// Allocates and constructs an integer object holding `value`, and hands it out through `out`.
GT_FUNCTION(0x08A85B1Cu, adhoc_new_integer_object, Void, (Game &game, u32 out, u32 value)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08A854CC> object = allocate_memory(game, 0x18u, 4u);
    adhoc_construct_integer(game, object, value);
    hand_out(game, out, frame.at(0u), object);
}

// Allocates and constructs a float object holding `value`, and hands it out through `out`.
GT_FUNCTION(0x08A87EECu, adhoc_new_float_object, Void, (Game &game, u32 out, float value)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08A87708> object = allocate_memory(game, 0x18u, 4u);
    adhoc_construct_float(game, object, value);
    hand_out(game, out, frame.at(0u), object);
}

// Allocates and constructs a boolean object holding `value`, and hands it out through `out`.
GT_FUNCTION(0x08A97A6Cu, adhoc_new_bool_object, Void, (Game &game, u32 out, u32 value)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08A973BC> object = allocate_memory(game, 0x18u, 4u);
    adhoc_construct_bool(game, object, value & 0xFFu);
    hand_out(game, out, frame.at(0u), object);
}

// Allocates and constructs a 64-bit integer object holding low:high, and hands it out through `out`.
GT_FUNCTION(0x08A5DEE8u, adhoc_new_long_object, Void, (Game &game, Ptr<u32> out, u32, u32 low, u32 high)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08A5D7A0> object = allocate_memory(game, 0x20u, 4u);
    adhoc_construct_long(game, object, 0u, low, high);
    hand_out(game, out, frame.at(0u), object);
}

} // namespace gt::game
