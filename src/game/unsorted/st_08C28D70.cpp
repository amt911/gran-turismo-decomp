// Structured rewrites of functions from 08C28D70 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CD1.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/08C3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C28D70 {

using namespace gt::game::structured;

} // namespace st_08C28D70
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C28D70;

// Destructor of an object (a0): stores vtable 0x08CD41C8 at +0, destroys the holder at +8, stores vtable 0x08CD1F30
// at +0 and tail-calls the holder destructor on +4.
GT_FUNCTION(0x08C29860u, Class_08CD41C8_destroy, Word, (Game &game, Ptr<Object_08C28634> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CD41C8;
        gt_core_holder_destroy(game, self + 8u);
        self->method_table = methods_08CD1F30;
    }
    return gt_core_holder_destroy(game, address_of(self->core_holder));
}

// Copies the words in [first, last) (a0, a1) to the address at cursor (a2), advancing the cursor; a null cursor skips the
// stores; returns the advanced cursor.
GT_FUNCTION(0x08C2AA50u, copy_words_skipping_null_2, Word, (Game &game, Ptr<u32> first, u32 last, Ptr<u32> cursor)) {
    while (first != last) {
        if (cursor != 0u) *cursor = *first;
        ++first;
        ++cursor;
    }
    return cursor;
}

// Destructor of an object (a0): stores vtable 0x08CD48A8 at +0, destroys the holder at +4, stores vtable 0x08CBE7C8
// at +0 and tail-calls 0x08B64654(self).
GT_FUNCTION(0x08C2DE90u, Class_08CD48A8_destroy_and_free, Void, (Game &game, Ptr<Object_08C2DE50> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CD48A8;
        gt_core_holder_destroy(game, address_of(self->core_holder));
        self->method_table = methods_08CBE7C8;
    }
    operator_delete(game, self);
}

// Destroys a circular list whose head is a0 (the last node points back at the head): every node but the head is
// released with 0x08A5BC54(node, 0xC, 4), reading the next node before the call.
GT_FUNCTION(0x08C2F9A4u, free_list_nodes_3, Void, (Game &game, Ptr<Object_08C2F9A4> head)) {
    GT_FRAME(0x10u);
    Ptr<Object_08A9CEFC_end> node = head->head;
    while (node != head) {
        const Ptr<Object_08A9CEFC_end> next = node->f0;
        free_memory(game, node);
        node = next;
    }
}

// Divides the 64-bit value out[4]:out[0] by d = hi:lo (a3:a2) in steps of 4d, 4d, 2d and d: writes the remainder
// back to out[0] and out[4] and returns the quotient (v0) and the high word of the remainder (v1).
GT_FUNCTION(0x08C3029Cu, divide_u64_small_quotient, Word, (Game &game, Ptr<Object_08C3029C> out, u32, u32 lo, u32 hi)) {
    const u64 d = (static_cast<u64>(hi) << 32) | lo;
    const u64 d4 = d << 2;
    const u64 d2 = d << 1;
    u64 n = (static_cast<u64>(out->high_bits) << 32) | out->low_bits;
    u32 quotient = 0u;
    if (n >= d4) {
        n -= d4;
        quotient = 4u;
        if (n >= d4) {
            n -= d4;
            quotient = 8u;
        }
    }
    if (n >= d2) {
        n -= d2;
        quotient += 2u;
    }
    if (n >= d) {
        n -= d;
        quotient += 1u;
    }
    const u32 result = quotient;
    out->low_bits = static_cast<u32>(n);
    out->high_bits = static_cast<u32>(n >> 32);
    return result;
}

// For count (a1) entries 4 bytes apart starting at address (a0), calls 0x08B88F44(entry, argument a2) for each non-null
// entry; a zero count returns at once.
GT_FUNCTION(0x08C30E0Cu, fill_construct_strings, Void, (Game &game, u32 entry, u32 count, Ptr<u32> argument_value)) {
    GT_FRAME(0x20u);
    if (count == 0u) return;
    u32 index = 0u;
    do {
        ++index;
        if (entry != 0u) String_copy(game, entry, argument_value);
        entry += 4u;
    } while (count != index);
}

// Tail jump to 0x08AA195C(self, sign-extended low byte of a1).
GT_FUNCTION(0x08C31304u, func_08C31304, Void, (Game &game, Ptr<Object_08AA195C> self, u32 value)) {
    write_int8(game, self, static_cast<u32>(static_cast<s32>(static_cast<s8>(value))));
}

// Tail jump to 0x08AA19DC(self, sign-extended low halfword of a1).
GT_FUNCTION(0x08C3131Cu, func_08C3131C, Void, (Game &game, u32 self, u32 value)) {
    write_int16_big_endian(game, self, static_cast<u32>(static_cast<s32>(static_cast<s16>(value))));
}

} // namespace gt::game

