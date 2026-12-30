// Functions that share the helpers of this file.
#include "gt/globals/08CD6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// 0x08ABEF54 and 0x08ABF0D0 (a0 = this, identical bodies): the vtable word 0x08CD6390 is stored, 0x08ABF6C0(this + 0x144)
// and 0x08B28DC4(this + 0x11C) run, and for each of the 16 entries this + 0x110 / +0x114 / +0x118 (0x10 bytes apart,
// downwards from the highest) the +0x110 word is cleared and, when the +0x118 word is set, the array of 0x20-byte elements
// at +0x114 (their count in its word -4) is released through its first virtual from the last element down and its storage
// freed (0x08B61FC0), the +0x118 block too, and both words cleared. The vtable word 0x08CD63D8 is stored last (v0 = it).
u32 destroy_entry_array(Game &game, u32 self) {
    GT_FRAME(0x40u);
    put(game, self, methods_08CD6390);
    Class_08CD6420_destroy(game, self + 0x144u);
    LightMutex_delete_mutex(game, self + 0x11Cu);
    for (u32 index = 0u; index != 16u; ++index) {
        const u32 third = self + 0x110u - index * 0x10u;
        const u32 second = self + 0x114u - index * 0x10u;
        const u32 first = self + 0x118u - index * 0x10u;
        const u32 block = word(game, first);  // read before the delay slot's store
        put(game, third, 0u);
        if (block == 0u) continue;
        const u32 elements = word(game, second);
        if (elements == 0u) continue;  // the slot's other block stays
        u32 begin = elements;
        const u32 end = elements + (word(game, elements - 4u) << 5);
        if (elements != end) {
            u32 element = end - 0x20u;
            for (;;) {
                const u32 destroyed = element;
                call_pointer(game, word(game, word(game, element)), {element});
                begin = word(game, second);
                if (begin == destroyed) break;
                element -= 0x20u;
            }
        }
        operator_delete_array(game, begin - 4u);
        if (word(game, first) != 0u) operator_delete_array(game, word(game, first));
        put(game, second, 0u);
        put(game, first, 0u);
    }
    put(game, self, methods_08CD63D8);
    return methods_08CD63D8;
}

} // namespace

GT_FUNCTION(0x08ABEF54u, Class_08CD6390_destroy, Word, (Game &game, Ptr<Object_08869CCC_1> self)) {
    return destroy_entry_array(game, self);
}

} // namespace gt::game
