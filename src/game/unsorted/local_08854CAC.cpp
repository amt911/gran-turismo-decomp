// Functions that share the helpers of this file.
#include "gt/globals/08CB8.hpp"
#include "gt/globals/08CBD.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC0.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08CCC.hpp"
#include "gt/globals/08CD0.hpp"
#include "gt/globals/08CD1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Scans backwards from min(start, count - 1) for a byte that find_byte_in_memory(value, byte, context) accepts.
// The count is at word(self) - 0xC, and the base pointer is re-read from self on every step.
// Returns the index found or -1 when the count is zero, no byte matches, or context is required and zero.
// When match_is_zero, find_byte_in_memory answering 0 is the match; otherwise a non-zero answer is the match.
u32 find_byte_backward(Game &game, u32 self, u32 value, u32 start, u32 context, bool require_context,
                       bool match_is_zero) {
    GT_FRAME(0x20u);
    const u32 count = word(game, word(game, self) - 0xCu);
    if (count == 0u || (require_context && context == 0u)) return 0xFFFFFFFFu;
    const u32 last = count - 1u;
    u32 index = start < last ? start : last;
    const u32 steps = index + 1u;
    u32 step = 0u;
    do {
        const u32 character = static_cast<u32>(s8_at(game, word(game, self) + index));
        const u32 answer = find_byte_in_memory(game, value, character, context);
        if ((answer == 0u) == match_is_zero) return index;
        ++step;
        index -= 1u;
    } while (step != steps);
    return 0xFFFFFFFFu;
}

// Runs the base constructor named by base on self, then writes the vtable at +0 and zeroes the two members.
// The byte form stores the high member with sb. Returns the vtable address, as the original leaves it in v0.
u32 construct(Game &game, u32 self, u32 base, u32 vtable, u32 zero_high, u32 zero_low, bool high_is_byte,
              u32 first = 0u, u32 second = 0u) {
    GT_FRAME(0x10u);
    switch (base) {
    case 0x08A76ACCu: SlotObject_construct(game, self); break;
    case 0x0887E1E0u: func_0887E1E0(game, self); break;
    case 0x0886AD04u: Class_08CBF710_construct_2(game, self, first, second); break;
    case 0x08926D60u: Class_08CC60B8_construct_2(game, self); break;
    case 0x089E4AECu: Class_08CCF8B0_construct(game, self, first); break;
    default: break;
    }
    put(game, self, vtable);
    if (high_is_byte) put8(game, self + zero_high, 0u);
    else put(game, self + zero_high, 0u);
    put(game, self + zero_low, 0u);
    return vtable;
}

} // namespace

// Constructs the object: base constructor SlotObject_construct, vtable at +0, members +0x18 and +0x14 zeroed.
GT_FUNCTION(0x08854CACu, mCarParameter_construct_4, Word, (Game &game, Ptr<Object_08854CAC> self)) {
    return construct(game, self, 0x08A76ACCu, methods_of_mCarParameter, 0x18u, 0x14u, false);
}

// The 0x0887E1E0 family: vtable at +0, members at +0x10 / +0x0C zeroed.
GT_FUNCTION(0x0886FA20u, Class_08CBF840_construct, Word, (Game &game, Ptr<Object_08854CAC> self)) {
    return construct(game, self, 0x0887E1E0u, methods_08CBF840, 0x10u, 0x0Cu, false);
}

// The 0x0887E1E0 family: vtable at +0, members at +0x10 / +0x0C zeroed.
GT_FUNCTION(0x0886FBCCu, Class_08CBF868_construct, Word, (Game &game, Ptr<Object_08854CAC> self)) {
    return construct(game, self, 0x0887E1E0u, methods_08CBF868, 0x10u, 0x0Cu, false);
}

// The 0x0887E1E0 family: vtable at +0, members at +0x10 / +0x0C zeroed.
GT_FUNCTION(0x0886FD78u, Class_08CBF890_construct, Word, (Game &game, Ptr<Object_08854CAC> self)) {
    return construct(game, self, 0x0887E1E0u, methods_08CBF890, 0x10u, 0x0Cu, false);
}

// The 0x0887E1E0 family: vtable at +0, members at +0x10 / +0x0C zeroed.
GT_FUNCTION(0x0886FF24u, Class_08CBF8B8_construct, Word, (Game &game, Ptr<Object_08854CAC> self)) {
    return construct(game, self, 0x0887E1E0u, methods_08CBF8B8, 0x10u, 0x0Cu, false);
}

// The 0x0887E1E0 family: vtable at +0, members at +0x10 / +0x0C zeroed.
GT_FUNCTION(0x0886FF5Cu, Class_08CBF8B8_construct_2, Word, (Game &game, Ptr<Object_08854CAC> self)) {
    return construct(game, self, 0x0887E1E0u, methods_08CBF8B8, 0x10u, 0x0Cu, false);
}

// The 0x0887E1E0 family: vtable at +0, members at +0x10 / +0x0C zeroed.
GT_FUNCTION(0x088700D0u, Class_08CBF8E0_construct, Word, (Game &game, Ptr<Object_08854CAC> self)) {
    return construct(game, self, 0x0887E1E0u, methods_08CBF8E0, 0x10u, 0x0Cu, false);
}

// The 0x0887E1E0 family: vtable at +0, members at +0x10 / +0x0C zeroed.
GT_FUNCTION(0x08870108u, Class_08CBF8E0_construct_2, Word, (Game &game, Ptr<Object_08854CAC> self)) {
    return construct(game, self, 0x0887E1E0u, methods_08CBF8E0, 0x10u, 0x0Cu, false);
}

// The 0x0886AD04 family: vtable at +0, members at +0x74 / +0x70 zeroed; name and index go to the base constructor.
GT_FUNCTION(0x0887E528u, Class_08CC1020_construct, Word, (Game &game, Ptr<Object_08854CAC> self, u32 name, u32 index)) {
    return construct(game, self, 0x0886AD04u, methods_08CC1020, 0x74u, 0x70u, false, name, index);
}

// The 0x0886AD04 family: vtable at +0, members at +0x74 / +0x70 zeroed; name and index go to the base constructor.
GT_FUNCTION(0x0887E560u, Class_08CC0FE8_construct, Word, (Game &game, Ptr<Object_08854CAC> self, u32 name, u32 index)) {
    return construct(game, self, 0x0886AD04u, methods_08CC0FE8, 0x74u, 0x70u, false, name, index);
}

// The 0x0886AD04 family: vtable at +0, members at +0x74 / +0x70 zeroed; name and index go to the base constructor.
GT_FUNCTION(0x0887E598u, Class_08CC0FE8_construct_2, Word, (Game &game, Ptr<Object_08854CAC> self, u32 name, u32 index)) {
    return construct(game, self, 0x0886AD04u, methods_08CC0FE8, 0x74u, 0x70u, false, name, index);
}

// The 0x0886AD04 family: vtable at +0, members at +0x74 / +0x70 zeroed; name and index go to the base constructor.
GT_FUNCTION(0x0887E788u, Class_08CC1058_construct, Word, (Game &game, Ptr<Object_08854CAC> self, u32 name, u32 index)) {
    return construct(game, self, 0x0886AD04u, methods_08CC1058, 0x74u, 0x70u, false, name, index);
}

// The 0x0886AD04 family: vtable at +0, members at +0x74 / +0x70 zeroed; name and index go to the base constructor.
GT_FUNCTION(0x0887E8B8u, Class_08CC1090_construct, Word, (Game &game, Ptr<Object_08854CAC> self, u32 name, u32 index)) {
    return construct(game, self, 0x0886AD04u, methods_08CC1090, 0x74u, 0x70u, false, name, index);
}

// A bigger object, members at +0x1FC / +0x1E0 zeroed; base constructor Class_08CC60B8_construct_2.
GT_FUNCTION(0x0891C5DCu, Class_08CC5D18_construct, Word, (Game &game, Ptr<Object_08854CAC> self)) {
    return construct(game, self, 0x08926D60u, methods_08CC5D18, 0x1FCu, 0x1E0u, false);
}

// The +0x18 member is a byte (sb), +0x14 a word; base constructor SlotObject_construct.
GT_FUNCTION(0x08991634u, mSyncTimer_construct_2, Word, (Game &game, Ptr<Object_08854CAC> self)) {
    return construct(game, self, 0x08A76ACCu, methods_of_mSyncTimer, 0x18u, 0x14u, true);
}

// Constructs the object: base constructor SlotObject_construct, vtable at +0, members +0x18 and +0x14 zeroed.
GT_FUNCTION(0x089FD9B0u, mEvent_construct_2, Word, (Game &game, Ptr<Object_08854CAC> self)) {
    return construct(game, self, 0x08A76ACCu, methods_of_mEvent, 0x18u, 0x14u, false);
}

// mSyncTimer_construct_2 with other constants: +0x24 member is a byte, +0x20 a word; argument goes to Class_08CCF8B0_construct.
GT_FUNCTION(0x08A124FCu, Class_08CD03E0_construct, Word, (Game &game, Ptr<Object_08854CAC> self, u32 argument)) {
    return construct(game, self, 0x089E4AECu, methods_08CD03E0, 0x24u, 0x20u, true, argument);
}

// Constructs the object: base constructor SlotObject_construct, vtable at +0, members +0x18 and +0x14 zeroed.
GT_FUNCTION(0x08A31848u, mHttp3_construct_2, Word, (Game &game, Ptr<Object_08854CAC> self)) {
    return construct(game, self, 0x08A76ACCu, methods_of_mHttp3, 0x18u, 0x14u, false);
}

// The holder's string (word at +0 with its length at -0xC) is scanned backwards from min(bound, length - 1).
// find_byte_in_memory(object, the byte, argument) answers 0 for the character looked for, and the position found is returned.
// A zero-length string or no match answers -1.
GT_FUNCTION(0x08C7366Cu, find_last_not_in_set, Word, (Game &game, u32 self, Ptr<u8> object, u32 bound, u32 argument)) {
    return find_byte_backward(game, self, object, bound, argument, false, true);
}

// Scans the byte base at word(self) backwards from min(start, count - 1), where the count is at base - 0xC.
// find_byte_in_memory(value, byte, context) returning non-zero yields that index; a zero count or null context answers -1.
// The base pointer is re-read from the object every step.
GT_FUNCTION(0x08C73B40u, find_last_in_set, Word, (Game &game, u32 self, Ptr<u8> value, u32 start, u32 context)) {
    return find_byte_backward(game, self, value, start, context, true, false);
}

} // namespace gt::game
