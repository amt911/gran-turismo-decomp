// Methods of Adhoc's String class (initializer 0x26B010: toInt, toLong, toULong, upcase, substr, ...)
// and pdistd.AsciiStringHash. A string object keeps a libstdc++ std::string; self is fetched as
// a string (kSelfAsString) or converted with toString (vslot 3).
#include "gt/globals/08CB0.hpp"
#include "gt/types/08A4.hpp"
#include "gt/types/08A6.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/natives.hpp"

namespace gt::game {

using namespace structured;

namespace {

using namespace natives;

constexpr u32 kToLongSlot = 0x40u;
constexpr u32 kToULongSlot = 0x50u;
constexpr u32 kSubstrWhat = text_08CB07A8;

// The native-page calls go through their address constants: natives.hpp already declares them.
inline void destroy_holder(Game &game, u32 holder) {
    (void)call_address(game, gt_core_holder_destroy_address, {holder});
}

inline void check_null_object(Game &game) {
    (void)call_address(game, gt_core_null_object_check_address, {});
}

// A signed 64-bit Adhoc object in `out`, built in the holder `made`, then handed back to `result`.
inline void return_signed_long(Game &game, u32 result, u32 made, u32 low, u32 high) {
    (void)call_address(game, new_long_holder_from_words_address, {made, 0u, low, high});
    hand_back(game, result, made);
}

} // namespace

// String.toLong([base]) -> 64-bit integer: no argument converts self through its toLong vslot,
// one argument parses self as a string in that base.
GT_FUNCTION(0x08A6CD70u, adhoc_init_26B010_toLong, Void, (Game &game, u32 result, Ptr<u32> self_holder, u32 argc, Ptr<Object_08A6CD70_3> argv)) {
    GT_FRAME(0x20u);
    if (argc == 0u) {
        const u32 self = *self_holder;
        if (self == 0u) check_null_object(game);
        high_word_before(game, word(game, self));
        const GuestResult value = call_virtual(game, self, kToLongSlot, {self});
        return_signed_long(game, result, frame.at(0x8u), value.v0, value.v1);
    } else if (argc == 1u) {
        GT_LOCAL(u32, self, 0u);
        (void)call_address(game, convert_to_string_address, {address_of(self), self_holder});
        const u32 string = self;
        if (string == 0u) check_null_object(game);
        const u32 object = argv->f0;
        if (object == 0u) check_null_object(game);
        const u32 base = to_int(game, object);
        const GuestResult value = call_pointer(game, func_08A6C248_address, {string, base});
        return_signed_long(game, result, frame.at(0x4u), value.v0, value.v1);
        destroy_holder(game, address_of(self));
    }
}

// String.toULong([base]) -> 64-bit unsigned integer: no argument converts self through its toULong vslot,
// one argument parses self as a string in that base.
GT_FUNCTION(0x08A6CE98u, adhoc_init_26B010_toULong, Void, (Game &game, u32 result, Ptr<u32> self_holder, u32 argc, Ptr<Object_08A6CE98_3> argv)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    if (argc == 0u) {
        const u32 self = *self_holder;
        if (self == 0u) check_null_object(game);
        high_word_before(game, word(game, self));
        const GuestResult value = call_virtual(game, self, kToULongSlot, {self});
        return_long(game, result, address_of(local_8), value.v0, value.v1);
    } else if (argc == 1u) {
        GT_LOCAL(u32, self, 0u);
        (void)call_address(game, convert_to_string_address, {address_of(self), self_holder});
        const u32 string = self;
        if (string == 0u) check_null_object(game);
        const u32 object = argv->f0;
        if (object == 0u) check_null_object(game);
        const u32 base = to_int(game, object);
        const GuestResult value = call_pointer(game, func_08A6BFBC_address, {string, base});
        return_long(game, result, address_of(local_4), value.v0, value.v1);
        destroy_holder(game, address_of(self));
    }
}

// String.upcase() -> a new upper-case string, converted from self as a string.
GT_FUNCTION(0x08A6F9ECu, adhoc_init_26B010_upcase, Void, (Game &game, u32 result, u32 self_holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    (void)call_address(game, convert_to_string_address, {address_of(local_0), self_holder});
    const u32 string = local_0;
    if (string == 0u) check_null_object(game);
    (void)call_address(game, convert_to_upper_case_address, {address_of(local_4), string});
    hand_back(game, result, address_of(local_4));
    destroy_holder(game, address_of(local_0));
}

// String.substr() -> self; substr(pos) / substr(pos, n) -> the substring (std::string::substr,
// which throws when pos is past the end).
GT_FUNCTION(0x08A6E0DCu, adhoc_init_26B010_substr, Void, (Game &game, u32 result, Ptr<Object_08A6E0DC_1> self_holder, u32 argc, Ptr<Object_08A6E0DC_3> argv)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    if (argc == 0u) {
        (void)call_address(game, convert_to_string_address, {frame.at(0x18u), self_holder});
        (void)call_address(game, convert_to_string_address, {address_of(local_14), self_holder});
        hand_back(game, result, address_of(local_14));
        destroy_holder(game, frame.at(0x18u));
        return;
    }
    const u32 self_object = self_holder->f0;
    if (self_object == 0u) check_null_object(game);
    if (argc == 1u) {
        to_string(game, self_object, frame.at(0x18u));
        const u32 argument = argv->f0;
        if (argument == 0u) check_null_object(game);
        const u32 pos = to_int(game, argument);
        if (word(game, word(game, frame.at(0x18u)) - 0xCu) < pos) {
            (void)throw_out_of_range(game, kSubstrWhat);
            (void)call_address(game, construct_substring_address, {address_of(local_C)});
            return_string(game, result, address_of(local_8), address_of(local_C));
            release_string(game, local_4);
            release_string(game, word(game, frame.at(0x18u)));
            return;
        }
        (void)call_address(game, construct_substring_address, {address_of(local_C), frame.at(0x18u), pos, 0xFFFFFFFFu});
        return_string(game, result, address_of(local_10), address_of(local_C));
        release_string(game, local_C);
        release_string(game, word(game, frame.at(0x18u)));
        return;
    }
    to_string(game, self_object, frame.at(0x18u));
    const u32 first_argument = argv->f0;
    if (first_argument == 0u) check_null_object(game);
    const u32 pos = to_int(game, first_argument);
    const u32 second_argument = argv->f4;
    if (second_argument == 0u) check_null_object(game);
    const u32 count = to_int(game, second_argument);
    if (word(game, word(game, frame.at(0x18u)) - 0xCu) < pos) {
        (void)throw_out_of_range(game, kSubstrWhat);
        (void)call_address(game, construct_substring_address, {address_of(local_4), frame.at(0x18u), pos});
        return_string(game, result, address_of(local_8), address_of(local_4));
        release_string(game, local_4);
        release_string(game, word(game, frame.at(0x18u)));
        return;
    }
    (void)call_address(game, construct_substring_address, {address_of(local_4), frame.at(0x18u), pos, count});
    return_string(game, result, address_of(local_8), address_of(local_4));
    release_string(game, local_4);
    release_string(game, word(game, frame.at(0x18u)));
}

// pdistd.AsciiStringHash(text) -> 64-bit hash. Module function: (result, argc, argv).
GT_FUNCTION(0x08A4C8D8u, pdistd_AsciiStringHash, Void, (Game &game, u32 result, u32 argc, Ptr<Object_08A4C8D8_2> argv)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    if (static_cast<s32>(argc) <= 0) return;
    const u32 object = argv->f0;
    if (object == 0u) check_null_object(game);
    to_string(game, object, frame.at(0x8u));
    const u64 hash = compute_rotating_string_hash(game, word(game, frame.at(0x8u)));
    return_long(game, result, address_of(local_4), static_cast<u32>(hash), static_cast<u32>(hash >> 32));
    release_string(game, word(game, frame.at(0x8u)));
}

} // namespace gt::game
