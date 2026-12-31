// Structured rewrites of functions from 08A95DB4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A95DB4 {

using namespace gt::game::structured;

} // namespace st_08A95DB4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A95DB4;

// Registration entry for one script binding: calls 0x08A95D64 with `initialize` (a0) = 1 and `priority` (a1) = 0xFFFF.
GT_FUNCTION(0x08A95DB4u, hByte_enlist_at_start, Word, (Game &game)) {
    return hByte_enlist_class(game, 1u, 0xFFFFu);
}

// Fetches the object stored at 0x08CFF680 and tail-calls 0x08A96EC0 with it; leaves 0x08D00000 in v0.
GT_FUNCTION(0x08A97060u, hByte_fill_class, Word, (Game &game)) {
    return hByte_register_members(game, g_byte_class_handle);
}

// Registration entry for one script binding: calls 0x08A97684 with `initialize` (a0) = 1 and `priority` (a1) = 0xFFFF.
GT_FUNCTION(0x08A976D4u, hBool_enlist_at_start, Word, (Game &game)) {
    return hBool_enlist_class(game, 1u, 0xFFFFu);
}

// Fetches the object stored at 0x08CFF6A4 and tail-calls 0x08A97FF8 with it; leaves 0x08D00000 in v0.
GT_FUNCTION(0x08A98188u, hBool_fill_class, Word, (Game &game)) {
    return hBool_register_members(game, g_bool_class_handle);
}

// Registration entry for one script binding: calls 0x08A98374 with `initialize` (a0) = 1 and `priority` (a1) = 0xFFFF.
GT_FUNCTION(0x08A983C4u, hArray_enlist_at_start, Word, (Game &game)) {
    return hArray_enlist_class(game, 1u, 0xFFFFu);
}

// Mode-1 guard (mode = a2): fetches a holder into the frame with 0x08A98674, then with its object (value) and `second` (a3)
// runs 0x08A9ABA0, checks a null object, and destroys the holder; other modes do nothing and return 1 in v0.
GT_FUNCTION(0x08A9AC60u, Array_each, Word, (Game &game, u32, Ptr<Object_0881E0AC_3> source, u32 mode, Ptr<Object_08A9ABA0_1> second)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (mode == 1u) {
        hArray_holder_from(game, &local_0, source);
        const Ptr<Object_08A9ABA0> value = local_0;
        if (value == 0u) gt_core_null_object_check(game);
        for_each_element(game, value, second);
        return gt_core_holder_destroy(game, &local_0);
    }
    return 1u;
}

// Sets element `i` of the vector at this+0x14 to *value (growing it with 0x08A9AF28 when out of range); a different slot
// is reset through guest::holder_reset.
GT_FUNCTION(0x08A9AFD4u, hArray_set_element, Word, (Game &game, Ptr<hArray> self, u32 index, Ptr<Object_08A9AFD4_2> value)) {
    GT_FRAME(0x10u);
    Ptr<u32> base = self->elements.f0[0u];
    const s32 count = signed_of(self->elements.f0[1u] - base) >> 2;
    if (!(index < static_cast<u32>(count))) {
        resize_to_power_of_two(game, self, index);
        base = self->elements.f0[0u];
    }
    const Ptr<u32> slot = address_of(base[index]);
    if (slot != value) { frame.close(); return gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(slot), value->f0); }
    return slot;
}

// Fetches the object stored at 0x08CFF6C4 and tail-calls 0x08A9B404 with it; leaves 0x08D00000 in v0.
GT_FUNCTION(0x08A9B73Cu, hArray_fill_class, Word, (Game &game)) {
    return hArray_register_members(game, g_array_class_handle);
}

// Registration entry for one script binding: calls 0x08A9B7AC with `initialize` (a0) = 1 and `priority` (a1) = 0xFFFF.
GT_FUNCTION(0x08A9B7FCu, hAny_enlist_at_start, Word, (Game &game)) {
    return hAny_enlist_class(game, 1u, 0xFFFFu);
}

// Fetches the object stored at 0x08CFF6E0 and tail-calls 0x08A9B808 with it; leaves 0x08D00000 in v0.
GT_FUNCTION(0x08A9B8D0u, hAny_fill_class, Word, (Game &game)) {
    return hAny_register_members(game, g_any_class_handle);
}

// Constructor of the object at `self` (a0): base init 0x08A5B828, vtable 0x08CD48C0, self-linked list heads at +0x10 and
// +0x24, 0x08A76AB4 on the four +0x34..+0x40 nodes, table 0x08D74FDC+0xC at +0x44/+0x48, 0x08B28DCC on +0x4C, 0x08A98A70 on
// +0x74/+0x78, byte 0 at +0x7C.
GT_FUNCTION(0x08A9DBE0u, Class_08CD48C0_construct_2, Void, (Game &game, Ptr<Object_08A9CEFC> self)) {
    GT_FRAME(0x10u);
    Class_08CD2318_construct(game, pointer_cast<Object_08A5B828>(self));
    self->method_table = methods_08CD48C0;
    const Ptr<Object_08C301B0> head = address_of(self->string_tree);
    const u32 link = self + 0x10u;
    const Ptr<Object_08C2F9A4> pair = address_of(self->list_head);
    const Ptr<Object_08C2F9F0> tail = self + 0x2Cu;
    head->sentinel = link;
    head->f14 = 0u;
    head->f4 = 0u;
    head->subtree = 0u;
    head->first_node = link;
    pair->f4 = pair;
    self->list_head.head = pointer_cast<Object_08A9CEFC_end>(pair);
    tail->f0 = tail;
    tail->f4 = tail;
    Holder_copy(game, address_of(self->core_holder), &g_empty_holder);
    Holder_copy(game, self + 0x38u, &g_empty_holder);
    Holder_copy(game, self + 0x3Cu, &g_empty_holder);
    Holder_copy(game, self + 0x40u, &g_empty_holder);
    const u32 table_ref = &g_empty_string_table;
    put(game, self + 0x48u, table_ref);
    put(game, self + 0x44u, table_ref);
    LightMutex_create(game, address_of(self->mutex));
    hArray_new_object(game, self + 0x74u);
    hArray_new_object(game, self + 0x78u);
    put8(game, self + 0x7Cu, 0u);
}

} // namespace gt::game

