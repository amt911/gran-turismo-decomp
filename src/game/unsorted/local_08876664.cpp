// Functions that share the helpers of this file.
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/08B9.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

bool own_count_down(Game &game, u32 address) {
    const u32 old = word(game, address);
    put(game, address, old - 1u);
    return old == 1u;
}

void release_shared(Game &game, u32 object) {
    if (!own_count_down(game, object + 4u)) return;
    call_virtual(game, object, 8u, {object});
    if (own_count_down(game, object + 8u)) call_virtual(game, object, 0xCu, {object});
}

} // namespace

// construct_five_shared_pairs(self = a0): fills five pairs of shared pointers (self + 4 .. + 0x28): each pair is a 0x38-byte
// object (vtable 0x08CBFCF8, the empty wide-string data 0x08D7529C at +0xC / +0x10 / +0x30) and a 0x10-byte
// control block (vtable 0x08CBFD78, counts 1 / 1) pointing back at it; ignore_variadic_arguments links the pair, the previous
// pair is released. v0 = 5.
GT_FUNCTION(0x08876664u, construct_five_shared_pairs, Word, (Game &game, Ptr<Object_08876664> self)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    constexpr u32 kEmptyData = table_shared_text;

    self->f0 = 0u;
    for (u32 offset = 4u; offset <= 0x28u; offset += 4u) put(game, self + offset, 0u);

    Ptr<Object_08876664_pair_value> pair_value = address_of(self->pair_values);
    u32 index = 0;
    do {
        const Ptr<Object_088756C8> object = static_cast<u32>(operator_new(game, 0x38u));
        object->method_table = pointer_cast<Object_088756C8_kept_v1>(methods_08CBFD38);
        object->f4 = 0u;
        object->f8 = 0u;
        object->fC = kEmptyData;
        object->f10 = kEmptyData;
        object->f14 = 0u;
        object->f18 = 0u;
        object->f1C = 0u;
        object->f20 = 0u;
        put8(game, object + 0x24u, 0u);
        put8(game, object + 0x25u, 0u);
        const u32 flags = object->flags;
        object->method_table = pointer_cast<Object_088756C8_kept_v1>(methods_08CBFCF8);
        object->flags = flags & ~0x00010000u;  // ins v0, zero, 16, 1
        object->f30 = kEmptyData;

        local_0 = object;
        const Ptr<Object_08B995F4> control = static_cast<u32>(operator_new(game, 0x10u));
        control->method_table = methods_08CBFD78;
        control->f4 = 1u;
        control->f8 = 1u;
        control->child = object;
        put(game, frame.at(4u), control);
        ignore_variadic_arguments(game, frame.at(4u), object, object);

        // Both new words are read back from the frame: ignore_variadic_arguments gets its address and can change them.
        const u32 old_control = pair_value->control;
        const u32 new_object = local_0;
        const u32 old_object = pair_value->f0;
        const u32 new_control = word(game, frame.at(4u));
        local_0 = old_object;
        pair_value->f0 = new_object;
        pair_value->control = new_control;
        put(game, frame.at(4u), old_control);
        if (old_control != 0u && own_count_down(game, old_control + 4u)) {
            call_virtual(game, old_control, 8u, {old_control, old_control});
            if (own_count_down(game, old_control + 8u)) call_virtual(game, old_control, 0xCu, {old_control});
        }
        index += 1;
        ++pair_value;
    } while (index != 5u);
    return 5u;
}

// destroy_shared_pointer_list(self = a0): destructor of the shared-pointer list: destroy_shared_entry_range_2(self + 0x20 word, self + 0x24 word,
// frame) runs first, gt_libc_free frees the +0x20 object, then the four owned controls at +0x1C / +0x14 / +0xC / +4
// are released in that order. Return value left as the original leaves it.
GT_FUNCTION(0x08B905CCu, destroy_shared_pointer_list, Void, (Game &game, Ptr<Object_08B905CC> self)) {
    GT_FRAME(0x20u);
    const u32 sp = frame.at(0u);

    destroy_shared_entry_range_2(game, self->begin, self->end, sp);
    const Ptr<Object_088E884C_1> object = self->begin;
    if (object != 0u) gt_libc_free(game, object);

    u32 owned = self->f1C;
    if (owned != 0u) release_shared(game, owned);
    owned = self->f14;
    if (owned != 0u) release_shared(game, owned);
    owned = self->fC;
    if (owned != 0u) release_shared(game, owned);
    owned = self->f4;
    if (owned != 0u) release_shared(game, owned);
}

} // namespace gt::game
