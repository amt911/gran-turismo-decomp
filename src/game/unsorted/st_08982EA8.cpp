// Structured rewrites of functions from 08982EA8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0896.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08982EA8 {

using namespace gt::game::structured;

namespace {

// The virtual function in `slot` of the object, called for its float result; v0 holds the target as the callee starts.
static float virtual_float_343(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot) {
    const u32 method = word(rt, word(rt, object) + slot);
    give(ctx, method);
    return call_float(rt, ctx, method, {object});
}

} // namespace

} // namespace st_08982EA8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08982EA8;

// Constructor of the object in a0: base class, vtables, the member at +0xF0, the one-node list at +0x1E4 and the default fields.
GT_FUNCTION(0x08982EA8u, func_08982EA8, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    func_0896BDF8(game, self);
    put(game, self, 0x08CCCAB8u);
    const u32 member = self + 0xF0u;
    put(game, self + 0x38u, 0x08CCCCF4u);
    func_08984824(game, member);
    const u32 empty_header = 0x08D74FD0u;
    const u32 empty_text = empty_header + 0xCu;
    const u32 head = self + 0x1E4u;
    put(game, self + 0x1E0u, empty_text);
    put(game, head, head);
    put(game, head + 4u, head);
    put(game, frame.at(4u), empty_text);
    const u32 node = func_08A5BC20(game, 0xCu, 4u);
    if (node + 8u != 0u) func_08B88F44(game, node + 8u, frame.at(4u));
    func_08B5C078(game, node, head);
    const u32 text = word(game, frame.at(4u));
    const u32 header = text - 0xCu;
    if (header != empty_header) {
        const s32 uses = signed_of(func_08B60804(game, text - 4u, 0xFFFFFFFFu));
        if (uses <= 0) func_08B8542C(game, header);
    }
    put(game, self + 0x1ECu, 1u);
    put(game, self + 0x1F0u, 0u);
    func_08A76AA0(game, self + 0x1F4u);
    func_08A76AA0(game, self + 0x1F8u);
    put_float(game, self + 0x200u, 1.0f);
    const u32 first_pair = self + 0x21Cu;
    const u32 second_pair = self + 0x228u;
    put8(game, self + 0x1FCu, 0u);
    for (u32 offset = 0x204u; offset <= 0x206u; ++offset) put8(game, self + offset, 0u);
    for (u32 offset = 0x208u; offset <= 0x21Cu; offset += 4u) put(game, self + offset, 0u);
    put(game, first_pair + 8u, 0u);
    put(game, first_pair + 4u, 0u);
    put(game, second_pair + 8u, 0u);
    put(game, second_pair + 4u, 0u);
    put(game, self + 0x228u, 0u);
    put_float(game, self + 0x238u, 10.0f);
    put(game, self + 0x23Cu, 0u);
    put(game, self + 0x234u, 0u);
    put8(game, member + 0xC4u, 1u);
    put8(game, member + 0x38u, 0u);
    put8(game, member + 0x36u, 0u);
    put8(game, member + 0x37u, 0u);
}

// Stores the 64-bit result of 0x08B2E05C(a0) at a0+0xD8.
GT_FUNCTION(0x089833D0u, func_089833D0, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u64 value = func_08B2E05C(game);
    put(game, self + 0xD8u, static_cast<u32>(value));
    put(game, self + 0xDCu, static_cast<u32>(value >> 32));
}

// a2 lists five source objects: the first one's virtual +0x3C goes to a0+0xE0, the floats of the others' virtual +0x54 to the
// array of four at the pointer in a0+0xE4.
GT_FUNCTION(0x08983A18u, func_08983A18, Void, (Game &game, u32 self, u32, u32 sources)) {
    Frame frame(game, 0x20u);
    const u32 first = word(game, sources);
    if (first == 0u) gt_core_null_object_check(game);
    put(game, self + 0xE0u, call_virtual(game, first, 0x3Cu, {first}).v0);
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 source = word(game, sources + 4u + index * 4u);
        const u32 values = word(game, self + 0xE4u);
        if (source == 0u) gt_core_null_object_check(game);
        put_float(game, values + index * 4u, virtual_float_343(game.rt, game.ctx, source, 0x54u));
    }
}

// Copies the settings of the source record in a0 (floats, flag bytes, a mode) into the global target at 0x08CF68E8.
GT_FUNCTION(0x08983E84u, func_08983E84, Void, (Game &game, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 target = word(game, 0x08CF68E8u);
    func_08A4D57C(game, target, word(game, source + 0x30u));
    const float field_C0 = float_at(game, source + 0xC0u);
    const float field_BC = float_at(game, source + 0xBCu);
    u32 flags = word(game, target + 0x58u);
    put_float(game, target + 0x24u, field_C0);
    put_float(game, target + 0x20u, field_BC);
    put_float(game, target + 0x5Cu, float_at(game, source + 0x48u));
    put_float(game, target + 0x60u, float_at(game, source + 0x70u));
    put_float(game, target + 0x68u, float_at(game, source + 0xA0u));
    put_float(game, target + 0x64u, float_at(game, source + 0xA4u));
    flags = with_bit_field(flags, u8_at(game, source + 0x34u), 10u, 1u);
    put(game, target + 0x58u, flags);
    flags = with_bit_field(flags, u8_at(game, source + 0x35u), 11u, 1u);
    put(game, target + 0x58u, flags);
    flags = with_bit_field(flags, u8_at(game, source + 0x39u), 14u, 1u);
    put(game, target + 0x58u, flags);
    flags = with_bit_field(flags, u8_at(game, source + 0x36u), 9u, 1u);
    put(game, target + 0x58u, flags);
    if (u8_at(game, source + 0x38u) != 0u) {
        put8(game, target + 0x58u, func_08A4CCE8(game, target, word(game, source + 0x3Cu)));
        flags = word(game, target + 0x58u) | 0x100u;
        put(game, target + 0x58u, flags);
    } else {
        func_08A4D738(game, target, float_at(game, source + 0xB4u), float_at(game, source + 0xB8u));
        flags = word(game, target + 0x58u);
    }
    flags = with_bit_field(flags, u8_at(game, source + 0xA9u), 16u, 1u);
    put(game, target + 0x58u, flags);
}

// Clears a0+0x19C, hands a1 to 0x089CC2C4 on the object at a0+0x1E0 and sets the byte a0+0x1B4; returns 1.
GT_FUNCTION(0x0898952Cu, func_0898952C, Void, (Game &game, u32 self, u32 value)) {
    Frame frame(game, 0x10u);
    const u32 member = self + 0xF0u;
    put(game, member + 0xACu, 0u);
    const u32 owner = word(game, self + 0x1E0u);
    if (owner == 0u) gt_core_null_object_check(game);
    func_089CC2C4(game, owner, value);
    put8(game, member + 0xC4u, 1u);
}

// When a2 > 0: passes the result of virtual +0x3C of the object at *a3 to 0x089894E4 on the object 0x089896CC finds.
GT_FUNCTION(0x0898991Cu, MTextFace_reserveCapacity, Void, (Game &game, u32, u32 a1, s32 count, u32 source)) {
    Frame frame(game, 0x20u);
    if (count <= 0) return;
    func_089896CC(game, frame.at(0u), a1);
    const u32 holder = word(game, frame.at(0u));
    if (holder == 0u) gt_core_null_object_check(game);
    const u32 object = word(game, source);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = call_virtual(game, object, 0x3Cu, {object}).v0;
    func_089894E4(game, holder, value);
    gt_core_holder_destroy(game, frame.at(0u));
}

// Like 0x0898952C, but a1 is first turned into a temporary string (0x08B85EB8), which is released afterwards; returns 1.
GT_FUNCTION(0x0898A0CCu, func_0898A0CC, Word, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x30u);
    const u32 member = self + 0xF0u;
    const u32 temporary = frame.at(4u);
    put(game, member + 0xACu, 0u);
    const u32 owner = word(game, self + 0x1E0u);
    if (owner == 0u) gt_core_null_object_check(game);
    func_08B85EB8(game, temporary, source, frame.at(1u));
    func_089CC2C4(game, owner, temporary);
    const u32 text = word(game, temporary);
    const u32 header = text - 0xCu;
    if (header != 0x08D74FD0u) {
        const s32 uses = signed_of(func_08B60804(game, text - 4u, 0xFFFFFFFFu));
        if (uses <= 0) func_08B8542C(game, header);
    }
    put8(game, member + 0xC4u, 1u);
    return 1u;
}

// Looks the string a1 up through the object at a0+0x1E0 and continues in 0x0898A0CC with the value found, or in 0x0898952C
// with a1 itself when there is none; an empty string does nothing and returns 0.
GT_FUNCTION(0x0898A220u, func_0898A220, Void, (Game &game, u32 self, u32 name)) {
    u32 found = 0u;
    {
        Frame frame(game, 0x20u);
        const u32 owner = word(game, self + 0x1E0u);
        if (owner == 0u) gt_core_null_object_check(game);
        func_089CBFDC(game, owner, name);
        if (word(game, word(game, name) - 0xCu) == 0u) {
            return;
        }
        const u32 table = func_089BD4DC(game, self);
        const u32 current_owner = word(game, self + 0x1E0u);
        if (current_owner == 0u) gt_core_null_object_check(game);
        const u32 key = func_089CBF68(game, current_owner);
        found = func_08968668(game, table, key, name);
    }
    if (found != 0u) {
        func_0898A0CC(game, self, found);
    } else {
        func_0898952C(game, self, name);
    }
}

// Script accessor of the float at +0x1B0: with a2 > 0 sets it (and +0x134) from the object at *a3, else returns it boxed in a0.
GT_FUNCTION(0x0898C538u, func_0898C538, Word, (Game &game, u32 result, u32 a1, s32 count, u32 source)) {
    Frame frame(game, 0x20u);
    if (count <= 0) {
        const u32 finder = frame.at(4u);
        func_089896CC(game, finder, a1);
        const u32 holder = word(game, finder);
        if (holder == 0u) gt_core_null_object_check(game);
        const float value = float_at(game, holder + 0x1B0u);
        const u32 boxed = frame.at(8u);
        adhoc_new_float_object(game, boxed, value);
        const u32 object = word(game, boxed);
        if (result != boxed) gt_core_holder_reset(game, result, object);
        gt_core_holder_destroy(game, boxed);
        return gt_core_holder_destroy(game, finder);
    }
    const u32 finder = frame.at(0u);
    func_089896CC(game, finder, a1);
    const u32 holder = word(game, finder);
    if (holder == 0u) gt_core_null_object_check(game);
    const u32 object = word(game, source);
    if (object == 0u) gt_core_null_object_check(game);
    const float value = virtual_float_343(game.rt, game.ctx, object, 0x54u);
    const u32 member = holder + 0xF0u;
    put8(game, member + 0xC4u, 1u);
    put_float(game, member + 0xC0u, value);
    put_float(game, member + 0x44u, value);
    return gt_core_holder_destroy(game, finder);
}

// Redraws the global object at 0x08CF68E8 with entry a1 of a0+0x228, then sets the byte a0+0x428+a1 to one more than the
// line count computed from the object's floats; returns how much the byte changed.
GT_FUNCTION(0x0898DB58u, func_0898DB58, Word, (Game &game, u32 self, u32 index)) {
    Frame frame(game, 0x20u);
    const u32 global = 0x08CF68E8u;
    const u32 object = word(game, global);
    const u32 count_address = index + self + 0x428u;
    const u32 flags = word(game, object + 0x58u);
    const float start = float_at(game, object + 0x2Cu);
    put(game, object + 0x58u, with_bit_field(flags, 0u, 16u, 1u));
    const u32 entry = word(game, self + index * 4u + 0x228u);
    func_08A4DB50(game, word(game, global), entry);
    func_08A4D764(game, word(game, global));
    const u32 current = word(game, global);
    const s32 before = s8_at(game, count_address);
    const float line_height = psp_mul(float_at(game, current + 0x68u) + 14.0f, float_at(game, current + 0x24u));
    const float height = float_at(game, current + 0x2Cu) - start;
    const float lines = (height + psp_mul(line_height, -0.5f)) / line_height;
    const u32 next = static_cast<u32>(gt::trunc_word(lines)) + 1u;
    put8(game, count_address, next);
    return next - static_cast<u32>(before);
}

// Script accessor of the float at +0x1A0 as a flag: with a2 > 0 sets it to 1.0 when virtual +0x3C of *a3 answers 0 (else 0.0),
// else returns in a0 a boxed integer saying whether it is <= 0.
GT_FUNCTION(0x0898EF54u, func_0898EF54, Word, (Game &game, u32 result, u32 a1, s32 count, u32 source)) {
    Frame frame(game, 0x20u);
    if (count <= 0) {
        const u32 finder = frame.at(4u);
        func_0898E170(game, finder, a1);
        const u32 holder = word(game, finder);
        if (holder == 0u) gt_core_null_object_check(game);
        const u32 is_off = float_at(game, holder + 0x1A0u) <= 0.0f ? 1u : 0u;
        const u32 boxed = frame.at(8u);
        adhoc_new_integer_object(game, boxed, is_off);
        const u32 object = word(game, boxed);
        if (result != boxed) gt_core_holder_reset(game, result, object);
        gt_core_holder_destroy(game, boxed);
        return gt_core_holder_destroy(game, finder);
    }
    const u32 finder = frame.at(0u);
    func_0898E170(game, finder, a1);
    const u32 holder = word(game, finder);
    if (holder == 0u) gt_core_null_object_check(game);
    const u32 object = word(game, source);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 answer = call_virtual(game, object, 0x3Cu, {object}).v0;
    put_float(game, holder + 0x1A0u, answer == 0u ? 1.0f : 0.0f);
    return gt_core_holder_destroy(game, finder);
}

// Script accessor of the float at +0x1F0: a2 == 0 returns it boxed in a0, a2 == 1 sets it from the object at *a3.
GT_FUNCTION(0x0898F360u, func_0898F360, Word, (Game &game, u32 result, u32 a1, u32 count, u32 source)) {
    Frame frame(game, 0x20u);
    if (count == 0u) {
        const u32 finder = frame.at(4u);
        func_0898E170(game, finder, a1);
        const u32 holder = word(game, finder);
        if (holder == 0u) gt_core_null_object_check(game);
        const float value = float_at(game, holder + 0x1F0u);
        const u32 boxed = frame.at(8u);
        adhoc_new_float_object(game, boxed, value);
        const u32 object = word(game, boxed);
        if (result != boxed) gt_core_holder_reset(game, result, object);
        gt_core_holder_destroy(game, boxed);
        return gt_core_holder_destroy(game, finder);
    }
    if (count != 1u) return 1u;
    const u32 finder = frame.at(0u);
    func_0898E170(game, finder, a1);
    const u32 holder = word(game, finder);
    if (holder == 0u) gt_core_null_object_check(game);
    const u32 object = word(game, source);
    if (object == 0u) gt_core_null_object_check(game);
    put_float(game, holder + 0x1F0u, virtual_float_343(game.rt, game.ctx, object, 0x54u));
    return gt_core_holder_destroy(game, finder);
}

} // namespace gt::game
