// Structured rewrites of functions from 0887BF44 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C89.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Initialises the object: vtable 0x08CBFE58, four 1.0f values at +4..+0x10 and zero at +0x14. v0 ends at object + 0x10.
GT_FUNCTION(0x0887BF44u, Class_08CBFE58_construct_2, Word, (Game &game, Ptr<Object_0887BE64> object)) {
    object->method_table = methods_08CBFE58;
    object->f14 = 0u;
    for (u32 i = 0u; i < 4u; ++i) object->f4[i] = 1.0f;
    return object + 0x10u;
}

// (value - center) pulled toward zero by the dead zone a3 (0 inside it), divided by (a2 - a3), as a float.
GT_FUNCTION(0x0887BF80u, normalize_with_dead_zone, Float, (Game &, u32 value, u32 center, u32 range, u32 dead_zone)) {
    const u32 offset = value - center;
    float numerator = 0.0f;
    if (signed_of(offset) > 0) {
        const s32 above = signed_of(offset - dead_zone);
        if (above >= 0) numerator = static_cast<float>(above);
    } else {
        const s32 below = signed_of(offset + dead_zone);
        if (below <= 0) numerator = static_cast<float>(below);
    }
    return numerator / static_cast<float>(signed_of(range - dead_zone));
}

// Forwards to 0x0886A948 with the first word of what the object holds at +4.
GT_FUNCTION(0x0887C5C8u, func_0887C5C8, Word, (Game &game, Ptr<Object_0887C4B4> self)) {
    const Ptr<Object_0887C2BC> holder = self->f4;
    return func_0886A948(game, holder->owner);
}

// Forwards to 0x0887C894 with the object held at +4, mode as given and the low bytes of a2 and a3.
GT_FUNCTION(0x0887C8F0u, func_0887C8F0, Word, (Game &game, Ptr<Object_0887C8E8> self, u32 mode, u32, u32)) {
    const Ptr<Object_0887C894> object = self->f4;
    return func_0887C894(game, object, mode);
}

// Calls 0x0887CB50 with 1 and 0xFFFF.
GT_FUNCTION(0x0887CC28u, func_0887CC28, Word, (Game &game)) {
    return construct_static_singletons(game, 1u, 0xFFFFu);
}

// When the block (a1) is not null, passes it and the object's field at +8 to 0x08B9CC90. v0 is the object.
GT_FUNCTION(0x0887CC34u, pass_block_if_present, Void, (Game &game, Ptr<Object_0887CC34> object, Ptr<Object_0887CC34_1> block)) {
    if (block == 0u) return;
    process_source_list_elements(game, block, object->f8);
}

// Forwards to 0x088807F8 with the object held at +0x70.
GT_FUNCTION(0x0887E8F0u, func_0887E8F0, Void, (Game &game, Ptr<Object_0887E8F0> self, Ptr<Object_08838DA8_1> value)) {
    func_088807F8(game, self->member, value);
}

// Whether 0x088841D0 answers non-zero for the object held at +0x74, a1 and the low bytes of a2 and a3.
GT_FUNCTION(0x0887EE40u, start_item_if_targeted, Void, (Game &game, Ptr<Object_08875418_1> self, u32 value, u32 a2, u32 a3)) {
    const u32 first_byte = a2 & 0xFFu;
    const u32 second_byte = a3 & 0xFFu;
    GT_FRAME(0x10u);
    start_named_item_if_targeted(game, self->member_holder.f0, value, first_byte, second_byte);
}

// True when the flag byte at +0x20 is set and 0x08883010 answers non-zero for the object held at +0x74.
GT_FUNCTION(0x0887F37Cu, Class_08CC1130_get_point_transform_if_active, Word, (Game &game, Ptr<Object_08875418_1> self, Ptr<Object_0887F37C_1> out, Ptr<u8> key)) {
    GT_FRAME(0x10u);
    const u32 flag = self->is_enabled;
    u32 result = 0u;
    if (flag != 0u) {
        result = get_named_point_transform(game, self->member_holder.f0, out, key) != 0u ? 1u : 0u;
    }
    return result;
}

// Destructor: hands the value at +0xC to the first virtual function of the owner at +0x10, clears both, leaves the base vtable.
GT_FUNCTION(0x08880980u, Class_08CC12A0_destroy, Word, (Game &game, Ptr<Object_08880468> object)) {
    GT_FRAME(0x10u);
    object->method_table = methods_08CC12A0;
    const u32 owner = object->listener_handle.f4;
    if (owner != 0u) {
        call_virtual(game, owner, 0u, {owner, object->listener_handle.f0});
        object->listener_handle.f0 = 0u;
        object->listener_handle.f4 = 0u;
    }
    object->method_table = methods_08CBF428;
    return methods_08CBF428;
}

// Index of the first of the 14 words of the table at 0x08C89898 for which 0x08B7B8C4(a0, word) answers 0, or -1.
GT_FUNCTION(0x088818A0u, find_string_index_in_table, Word, (Game &game, Ptr<u8> key)) {
    GT_FRAME(0x60u);
    for (u32 offset = 0u; offset < 0x38u; offset += 4u) put(game, frame.at(offset), word(game, data_string_index_table + offset));
    for (u32 index = 0u; index < 14u; ++index) {
        if (static_cast<u32>(libc_strcasecmp(game, key, word(game, frame.at(index * 4u)))) == 0u) {
            return index;
        }
    }
    return 0xFFFFFFFFu;
}

// Forwards to 0x0889DD6C with the object at +0x4C of the owner (held at self + 0xC) and the owner, or returns 0 without one.
GT_FUNCTION(0x08881FCCu, forward_to_owner_object, Word, (Game &game, Ptr<Object_08881FCC> self)) {
    const Ptr<Object_08881FCC_owner> owner = self->owner;
    const u32 object = owner->f4C;
    if (object == 0u) return 0u;
    return func_0889DD6C(game);
}

} // namespace gt::game
