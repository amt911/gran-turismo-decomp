// Structured rewrites of functions from 08BFC9B0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08C0.hpp"
#include "gt/types/08C1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BFC9B0 {

using namespace gt::game::structured;

namespace {

// A pointer to member function bound to an object. The descriptor holds the code (or vtable offset) at +0 and, at +4,
// twice the this-adjustment plus the "virtual" flag. slot is the vtable entry's address, 0 for a non-virtual one.
struct Method_r517 {
    u32 object;
    u32 code;
    u32 adjust;
    u32 slot;
    u32 target;
};
static Method_r517 bind_method_r517(Game &game, u32 descriptor, u32 base) {
    const u32 code = word(game, descriptor);
    const u32 adjust = word(game, descriptor + 4u);
    const u32 object = base + static_cast<u32>(signed_of(adjust) >> 1);
    if ((adjust & 1u) == 0u) return {object, code, adjust, 0u, code};
    const u32 slot = word(game, object) + code;
    return {object, code, adjust, slot, word(game, slot)};
}

} // namespace

} // namespace st_08BFC9B0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BFC9B0;

// Calls the getter method at self+0x14 on base, then tail-calls the method at self+0x24 on what it returned, passing value.
GT_FUNCTION(0x08BFC9B0u, Class_08CCEB70_set_value_on_member_result, Word, (Game &game, u32 self, u32 base, u32 value)) {
    Method_r517 consumer;
    {
        GT_FRAME(0x10u);
        const Method_r517 getter = bind_method_r517(game, self + 0x14u, base);
        const u32 result = call_pointer(game, getter.target, {getter.object, base, getter.code}).v0;
        consumer = bind_method_r517(game, self + 0x24u, result);
    }
    low_word_before(game, consumer.slot);
    return call_address(game, consumer.target, {consumer.object, value}).v0;
}

// Chains the methods at self+0x14 (on *base_slot) and self+0x1C; 0x08B8C564 builds a local from the result,
// which is stored to out (unless out is the local itself) and then destroyed.
GT_FUNCTION(0x08C00298u, Class_08CCF0C8_get_bound_bool, Word, (Game &game, u32 self, u32 out, Ptr<Object_08C00298_2> base_slot)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 base = base_slot->f0;
    const Method_r517 first = bind_method_r517(game, self + 0x14u, base);
    const u32 middle = call_pointer(game, first.target, {first.object, first.code, base, first.adjust}).v0;
    const Method_r517 second = bind_method_r517(game, self + 0x1Cu, middle);
    const u32 result = call_pointer(game, second.target, {second.object, middle}).v0;
    assign_bool_value(game, address_of(local_0), result);
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// Calls the getter method at self+0x14 on *base_slot, converts source with 0x08B8C5D4 to a float and passes it
// to the method at self+0x24 of what the getter returned.
GT_FUNCTION(0x08C05924u, Class_08CCF538_set_float_through_getter, Word, (Game &game, u32 self, Ptr<Object_08C05924_1> base_slot, u32 source)) {
    Method_r517 setter;
    float converted = 0.0f;
    {
        GT_FRAME(0x10u);
        const u32 base = base_slot->base;
        const Method_r517 getter = bind_method_r517(game, self + 0x14u, base);
        const u32 result = call_pointer(game, getter.target, {getter.object, base, getter.code, getter.adjust}).v0;
        setter = bind_method_r517(game, self + 0x24u, result);
        converted = func_08B8C5D4(game, source);
    }
    return call_address(game, setter.target, {setter.object}, {converted}).v0;
}

// Calls the getter method at self+0x14 on *base_slot, converts source with 0x08B8C5D4 to a float and passes it
// to the method at self+0x24 of what the getter returned.
GT_FUNCTION(0x08C0A1B8u, Class_08CCF9A0_set_float_through_getter, Word, (Game &game, u32 self, Ptr<Object_08C0A1B8_1> base_slot, u32 source)) {
    Method_r517 setter;
    float converted = 0.0f;
    {
        GT_FRAME(0x10u);
        const u32 base = base_slot->base;
        const Method_r517 getter = bind_method_r517(game, self + 0x14u, base);
        const u32 result = call_pointer(game, getter.target, {getter.object, base, getter.code, getter.adjust}).v0;
        setter = bind_method_r517(game, self + 0x24u, result);
        converted = func_08B8C5D4(game, source);
    }
    return call_address(game, setter.target, {setter.object}, {converted}).v0;
}

// Calls the getter method at self+0x14 on base, then tail-calls the method at self+0x1C on what it returned.
GT_FUNCTION(0x08C104F0u, Class_08CCFF40_call_getter_then_method, Word, (Game &game, u32 self, u32 base)) {
    u32 result = 0u;
    Method_r517 consumer;
    {
        GT_FRAME(0x10u);
        const Method_r517 getter = bind_method_r517(game, self + 0x14u, base);
        low_word_before(game, getter.slot);
        result = call_address(game, getter.target, {getter.object, base, getter.code, getter.target}).v0;
        consumer = bind_method_r517(game, self + 0x1Cu, result);
    }
    return call_pointer(game, consumer.target, {consumer.object, result}).v0;
}

// Chains the methods at self+0x14 (on *base_slot) and self+0x1C; 0x08BE9040 builds a local from the result,
// which is stored to out (unless out is the local itself) and then destroyed.
GT_FUNCTION(0x08C13EC0u, Class_08CD0230_call_integer_getter_chain, Word, (Game &game, u32 self, u32 out, Ptr<Object_08C13EC0_2> base_slot)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 base = base_slot->base;
    const Method_r517 first = bind_method_r517(game, self + 0x14u, base);
    const u32 middle = call_pointer(game, first.target, {first.object, first.code, base, first.adjust}).v0;
    const Method_r517 second = bind_method_r517(game, self + 0x1Cu, middle);
    const u32 result = call_pointer(game, second.target, {second.object, middle}).v0;
    assign_integer_value(game, address_of(local_0), result);
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace gt::game
