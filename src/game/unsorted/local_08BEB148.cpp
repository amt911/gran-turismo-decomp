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
    GT_FRAME(0x10u);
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
GT_FUNCTION(0x08BEB148u, Class_08CCDCD8_call_member_chain, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08BEB69Cu, Class_08CCDC00_call_member_chain, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08BF0390u, Class_08CCE258_call_member_chain, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08BF2464u, Class_08CCE450_call_member_chain, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08BF270Cu, Class_08CCE408_call_member_chain, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08BF3738u, Class_08CCE4B0_call_member_chain, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08BF3E1Cu, Class_08CCE4F8_call_member_chain, Word, (Game &game, Ptr<Object_08BF3AF8> self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08BF69CCu, Class_08CCE838_call_member_chain, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08BF8408u, Class_08CCE9E8_call_member_chain, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08BFC680u, Class_08CCEBB8_call_member_chain, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08BFC928u, Class_08CCEB70_call_member_chain, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08C006CCu, Class_08CCF080_call_member_chain, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08C02570u, Class_08CCF290_call_member_chain, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08C03CB0u, Class_08CCF3B0_call_member_chain, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08C04298u, Class_08CCF2D8_call_member_chain, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08C05738u, Class_08CCF580_call_member_chain, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08C059E0u, Class_08CCF538_call_member_chain, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08C07784u, Class_08CCF6E8_call_member_chain, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08C08A14u, Class_08CCF868_call_member_chain, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08C0A274u, Class_08CCF9A0_call_member_chain, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08C0A7C8u, Class_08CCF910_call_member_chain, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08C0BF88u, Class_08CCFBB8_call_member_chain, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08C0F294u, Class_08CCFDD8_call_member_chain, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08C10700u, Class_08CCFEF8_call_member_chain, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08C13508u, Class_08CD0110_call_member_chain, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08C13DF0u, Class_08CD01A0_call_member_chain, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08C13F8Cu, Class_08CD0230_call_member_chain, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08C140E0u, Class_08CD01E8_call_member_chain, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08C2D004u, Class_08CD4418_call_member_chain, Word, (Game &game, u32 self, u32 base)) {
    return call_member_chain(game, self, base);
}

// Runs the chain of the two member functions of `self`, starting on `base`.
GT_FUNCTION(0x08C37200u, Class_08CD5690_call_member_chain, Word, (Game &game, Ptr<Object_08C36BAC> self, u32 base)) {
    return call_member_chain(game, self, base);
}

} // namespace gt::game
