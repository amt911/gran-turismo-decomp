// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Calls two member functions in a chain. `self` holds two member pointers (function at +0x14 and +0x1C, packed this-offset
// and virtual flag at +0x18 and +0x20): the first runs on `base`, the second on the first one's result, which it also receives.
u32 call_member_chain(Game &game, u32 self, u32 base) {
    Frame frame(game, 0x10u);
    const u32 first_packed = word(game, self + 0x18u);
    const u32 first_function = word(game, self + 0x14u);
    const u32 first_object = base + static_cast<u32>(static_cast<s32>(first_packed) >> 1);
    u32 first = first_function;
    u32 first_entry = 0u;
    if ((first_packed & 1u) != 0u) {
        first_entry = word(game, first_object) + first_function;
        first = word(game, first_entry);
    }
    high_word_before(game, first_packed);
    low_word_before(game, first_entry);
    const u32 result = call_address(game, first, {first_object, base, first_function, first}).v0;
    const u32 second_packed = word(game, self + 0x20u);
    const u32 adjust = static_cast<u32>(static_cast<s32>(second_packed) >> 1);
    const u32 second_object = result + adjust;
    u32 second;
    if ((second_packed & 1u) != 0u) {
        const u32 second_function = word(game, self + 0x1Cu);
        second = word(game, word(game, second_object) + second_function);
        high_word_before(game, second_function);
    } else {
        second = word(game, self + 0x1Cu);
        high_word_before(game, adjust);
    }
    frame.close();
    return call_pointer(game, second, {second_object, result}).v0;
}

} // namespace

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08BEB148u, func_08BEB148, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08BEB69Cu, func_08BEB69C, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08BF0390u, func_08BF0390, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08BF2464u, func_08BF2464, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08BF270Cu, func_08BF270C, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08BF3738u, func_08BF3738, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08BF3E1Cu, func_08BF3E1C, Word, (Game &game, Ptr<Object_08BF3AF8> self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08BF69CCu, func_08BF69CC, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08BF8408u, func_08BF8408, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08BFC680u, func_08BFC680, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08BFC928u, func_08BFC928, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08C006CCu, func_08C006CC, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08C02570u, func_08C02570, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08C03CB0u, func_08C03CB0, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08C04298u, func_08C04298, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08C05738u, func_08C05738, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08C059E0u, func_08C059E0, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08C07784u, func_08C07784, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08C08A14u, func_08C08A14, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08C0A274u, func_08C0A274, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08C0A7C8u, func_08C0A7C8, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08C0BF88u, func_08C0BF88, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08C0F294u, func_08C0F294, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08C10700u, func_08C10700, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08C13508u, func_08C13508, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08C13DF0u, func_08C13DF0, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08C13F8Cu, func_08C13F8C, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08C140E0u, func_08C140E0, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08C2D004u, func_08C2D004, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08C37200u, func_08C37200, Word, (Game &game, Ptr<Object_08C36BAC> self, u32 base)) {
    return call_member_chain(game, self, base);
}

} // namespace gt::game
