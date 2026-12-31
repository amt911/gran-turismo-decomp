// Shapes shared by GT's Adhoc natives, the C++ functions that the scripts call: `native(out, self, count, arguments)` reads its
// arguments through the virtual functions of the Adhoc objects and hands a new object back in the holder `out`.
// A holder is one word on the stack that points to an object and counts as one of its users.
#pragma once

#include "gt/globals/08D74.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game::natives {

using namespace structured;

// Virtual functions of an Adhoc object: where each one is in its table.
inline constexpr u32 kToString = 0x0Cu;  // (out, object): *out = a std::string
inline constexpr u32 kToBool = 0x30u;    // (object)
inline constexpr u32 kToInt = 0x3Cu;     // (object)
inline constexpr u32 kToULong = 0x50u;   // (object): 64 bits
inline constexpr u32 kToFloat = 0x54u;   // (object)
inline constexpr u32 kDefined = 0x98u;   // (object, name)

inline u32 to_int(Game &game, u32 object) { return call_virtual(game, object, kToInt, {object}).v0; }
inline float to_float(Game &game, u32 object) { return call_virtual(game, object, kToFloat, {object}).f0; }
inline void to_string(Game &game, u32 object, u32 out) { call_virtual(game, object, kToString, {out, object}); }
// Argument `index` as a whole number.
inline u32 int_argument(Game &game, u32 arguments, u32 index) { return to_int(game, word(game, arguments + 4u * index)); }

// ~std::string (libstdc++, copy on write) for the string whose characters are at `text`: one user less, and the last one destroys it.
// The empty string that everybody shares is not counted.
inline void release_string(Game &game, u32 text) {
    constexpr u32 kHead = 0xCu;  // length, capacity, count, then the characters
    constexpr u32 kEmpty = &g_empty_string_sentinel;
    if (text - kHead == kEmpty) return;
    if (signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, text - kHead);
}

// *out = the object that `made` holds, and `made` lets go of it.
inline void hand_back(Game &game, u32 out, u32 made) {
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    gt_core_holder_destroy(game, made);
}
// *out = a new object with a value. `made` is a holder in the frame of the caller.
inline void return_integer(Game &game, u32 out, u32 made, u32 value) {
    adhoc_new_integer_object(game, made, value);
    hand_back(game, out, made);
}
inline void return_float(Game &game, u32 out, u32 made, float value) {
    adhoc_new_float_object(game, made, value);
    hand_back(game, out, made);
}
inline void return_bool(Game &game, u32 out, u32 made, u32 value) {
    adhoc_new_bool_object(game, made, value);
    hand_back(game, out, made);
}
// 64 bits, as two words.
inline void return_long(Game &game, u32 out, u32 made, u32 low, u32 high) {
    adhoc_new_long_object(game, made, 0u, low, high);
    hand_back(game, out, made);
}
// From a std::string, which stays as it is.
inline void return_string(Game &game, u32 out, u32 made, u32 string) {
    StringObject_make(game, made, string);
    hand_back(game, out, made);
}

// The engine object behind `self`: `as_class(holder, self)` checks the class, `core_of(object)` gives the engine object.
template <typename AsClass, typename CoreOf>
u32 core_of_self(Game &game, u32 self, u32 holder, AsClass as_class, CoreOf core_of) {
    as_class(game, holder, self);
    const u32 core = core_of(game, word(game, holder));
    gt_core_holder_destroy(game, holder);
    return core;
}

} // namespace gt::game::natives
