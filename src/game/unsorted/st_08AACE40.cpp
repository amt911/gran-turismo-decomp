// Structured rewrites of functions from 08AACE40 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB3.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/08AB.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Builds the chain `dest` (a0) from the source (a1): writes dest's header (0x08D74FD0 + 0xC), then when a temporary of the
// source is not null, takes the next element, recurses on it, adds it to dest (0x08B89054), releases it (0x08B60804 /
// 0x08B8542C unless its block is 0x08D74FD0), releases the temporary and adds the tail (0x08BEED1C); finally takes the last
// element (0x08AAE224), adds and releases it the same way. Returns dest.
GT_FUNCTION(0x08AAECB0u, build_qualified_identifier, Void, (Game &game, Ptr<u32> dest, Ptr<Object_08AAE224_1> source)) {
    constexpr u32 kEmpty = &g_empty_string_sentinel;
    GT_FRAME(0x40u);
    GT_LOCAL(u32, first_slot, 0x10u);
    GT_LOCAL(u32, tail_slot, 8u);
    GT_LOCAL(u32, element_slot, 0xCu);
    const u32 last_slot = frame.at(0x4u);

    // The shared-pointer release: the block sits at data-0xC; 0x08B60804(data-4, -1) drops the count and
    // 0x08B8542C(block, scratch) frees it at zero.
    auto release_element = [&](u32 data, u32 scratch) {
        const u32 block = data - 0xCu;
        if (block == kEmpty) return;
        if (s32(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) > 0) return;
        String_free_block(game, block);
    };

    *dest = kEmpty + 0xCu;
    set_from_source_object(game, &first_slot, pointer_cast<Object_08AAE358_1>(source));
    const u32 first = first_slot;
    gt_core_holder_destroy(game, &first_slot);
    if (first != 0u) {
        set_from_source_object(game, &tail_slot, pointer_cast<Object_08AAE358_1>(source));
        const Ptr<Object_08AAE224_1> tail = tail_slot;
        if (tail == 0u) gt_core_null_object_check(game);
        build_qualified_identifier(game, &element_slot, tail);
        append_byte_string_in_place(game, pointer_cast<Object_08B89054>(dest), pointer_cast<Object_08B89054_1>(&element_slot));
        release_element(element_slot, frame.at(1u));
        gt_core_holder_destroy(game, &tail_slot);
        String_append_text(game, pointer_cast<Object_08BEED1C>(dest), text_08CB39C8, 2u);
    }
    quote_member_identifier_if_needed(game, last_slot, source);
    append_byte_string_in_place(game, pointer_cast<Object_08B89054>(dest), last_slot);
    release_element(word(game, last_slot), frame.at(0u));
}

// Resets the object at self: writes vtable 0x08CD4A58 to *self; unless the sub-object at word(self+0x24) - 0xC is the
// 0x08D74FD0 singleton, drops the count at inner-4 (0x08B60804) and, if that returned <= 0, frees it (0x08B8542C(inner-0xC, sp)).
// Then calls 0x08B1E9F0(self+0x14) and 0x08A780B0(self); returns what 0x08A780B0 returns.
GT_FUNCTION(0x08AB47A0u, hRegexp_destroy_2, Word, (Game &game, Ptr<hRegexp> self)) {
    GT_FRAME(0x20u);
    const u32 inner = self->string_data;
    const u32 sub = inner - 0xCu;
    self->method_table = methods_of_hRegexp;
    if (sub != &g_empty_string_sentinel) {
        const s32 result = static_cast<s32>(exchange_and_add(game, inner - 4u, 0xFFFFFFFFu));
        if (result <= 0) String_free_block(game, sub);
    }
    destroy_hregexp_member(game, address_of(self->f14));
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

// object: if object and *object are set, calls the virtual slot +0x18 of *object with it and returns that call's result;
// returns 0 when either is null.
GT_FUNCTION(0x08ABBAE0u, forward_name_to_object, Word, (Game &game, Ptr<Object_08ABBAE0> object, u32 name, u32 a2)) {
    GT_FRAME(0x10u);
    if (object == 0u) {
        return 0u;
    }
    const u32 inner = object->f0;
    if (inner == 0u) {
        return 0u;
    }
    return call_virtual(game, inner, 0x18u, {inner, name, a2}).v0;
}

} // namespace gt::game
