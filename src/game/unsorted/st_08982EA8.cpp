// Structured rewrites of functions from 08982EA8 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Constructor of the object in a0: base class, vtables, the member at +0xF0, the one-node list at +0x1E4 and the default fields.
void func_08982EA8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x0896BDF8u, {self});
    put(rt, self, 0x08CCCAB8u);
    const u32 member = self + 0xF0u;
    put(rt, self + 0x38u, 0x08CCCCF4u);
    call(rt, ctx, 0x08984824u, {member});
    const u32 empty_header = 0x08D74FD0u;
    const u32 empty_text = empty_header + 0xCu;
    const u32 head = self + 0x1E4u;
    put(rt, self + 0x1E0u, empty_text);
    put(rt, head, head);
    put(rt, head + 4u, head);
    put(rt, frame.at(4u), empty_text);
    const u32 node = call(rt, ctx, 0x08A5BC20u, {0xCu, 4u});
    if (node + 8u != 0u) call(rt, ctx, 0x08B88F44u, {node + 8u, frame.at(4u)});
    call(rt, ctx, 0x08B5C078u, {node, head});
    const u32 text = word(rt, frame.at(4u));
    const u32 header = text - 0xCu;
    if (header != empty_header) {
        const s32 uses = signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}));
        if (uses <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    put(rt, self + 0x1ECu, 1u);
    put(rt, self + 0x1F0u, 0u);
    call(rt, ctx, 0x08A76AA0u, {self + 0x1F4u});
    call(rt, ctx, 0x08A76AA0u, {self + 0x1F8u});
    put_float(rt, self + 0x200u, 1.0f);
    const u32 first_pair = self + 0x21Cu;
    const u32 second_pair = self + 0x228u;
    put8(rt, self + 0x1FCu, 0u);
    for (u32 offset = 0x204u; offset <= 0x206u; ++offset) put8(rt, self + offset, 0u);
    for (u32 offset = 0x208u; offset <= 0x21Cu; offset += 4u) put(rt, self + offset, 0u);
    put(rt, first_pair + 8u, 0u);
    put(rt, first_pair + 4u, 0u);
    put(rt, second_pair + 8u, 0u);
    put(rt, second_pair + 4u, 0u);
    put(rt, self + 0x228u, 0u);
    put_float(rt, self + 0x238u, 10.0f);
    put(rt, self + 0x23Cu, 0u);
    put(rt, self + 0x234u, 0u);
    put8(rt, member + 0xC4u, 1u);
    put8(rt, member + 0x38u, 0u);
    put8(rt, member + 0x36u, 0u);
    put8(rt, member + 0x37u, 0u);
    give(ctx, first_pair);
}

// Stores the 64-bit result of 0x08B2E05C(a0) at a0+0xD8.
void func_089833D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u64 value = call_wide(rt, ctx, 0x08B2E05Cu, {self});
    put(rt, self + 0xD8u, static_cast<u32>(value));
    put(rt, self + 0xDCu, static_cast<u32>(value >> 32));
}

// a2 lists five source objects: the first one's virtual +0x3C goes to a0+0xE0, the floats of the others' virtual +0x54 to the
// array of four at the pointer in a0+0xE4.
void func_08983A18(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 sources = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 first = word(rt, sources);
    if (first == 0u) call(rt, ctx, guest::null_object_check, {0x08CA383Cu});
    put(rt, self + 0xE0u, call_virtual(rt, ctx, first, 0x3Cu, {first}));
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 source = word(rt, sources + 4u + index * 4u);
        const u32 values = word(rt, self + 0xE4u);
        if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CA383Cu});
        put_float(rt, values + index * 4u, virtual_float_343(rt, ctx, source, 0x54u));
    }
}

// Copies the settings of the source record in a0 (floats, flag bytes, a mode) into the global target at 0x08CF68E8.
void func_08983E84(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 target = word(rt, 0x08CF68E8u);
    call(rt, ctx, 0x08A4D57Cu, {target, word(rt, source + 0x30u)});
    const float field_C0 = float_at(rt, source + 0xC0u);
    const float field_BC = float_at(rt, source + 0xBCu);
    u32 flags = word(rt, target + 0x58u);
    put_float(rt, target + 0x24u, field_C0);
    put_float(rt, target + 0x20u, field_BC);
    put_float(rt, target + 0x5Cu, float_at(rt, source + 0x48u));
    put_float(rt, target + 0x60u, float_at(rt, source + 0x70u));
    put_float(rt, target + 0x68u, float_at(rt, source + 0xA0u));
    put_float(rt, target + 0x64u, float_at(rt, source + 0xA4u));
    flags = with_bit_field(flags, u8_at(rt, source + 0x34u), 10u, 1u);
    put(rt, target + 0x58u, flags);
    flags = with_bit_field(flags, u8_at(rt, source + 0x35u), 11u, 1u);
    put(rt, target + 0x58u, flags);
    flags = with_bit_field(flags, u8_at(rt, source + 0x39u), 14u, 1u);
    put(rt, target + 0x58u, flags);
    flags = with_bit_field(flags, u8_at(rt, source + 0x36u), 9u, 1u);
    put(rt, target + 0x58u, flags);
    if (u8_at(rt, source + 0x38u) != 0u) {
        put8(rt, target + 0x58u, call(rt, ctx, 0x08A4CCE8u, {target, word(rt, source + 0x3Cu)}));
        flags = word(rt, target + 0x58u) | 0x100u;
        put(rt, target + 0x58u, flags);
    } else {
        call(rt, ctx, 0x08A4D738u, {target, flags}, {float_at(rt, source + 0xB4u), float_at(rt, source + 0xB8u)});
        flags = word(rt, target + 0x58u);
    }
    flags = with_bit_field(flags, u8_at(rt, source + 0xA9u), 16u, 1u);
    put(rt, target + 0x58u, flags);
    give(ctx, flags);
}

// Clears a0+0x19C, hands a1 to 0x089CC2C4 on the object at a0+0x1E0 and sets the byte a0+0x1B4; returns 1.
void func_0898952C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 member = self + 0xF0u;
    put(rt, member + 0xACu, 0u);
    const u32 owner = word(rt, self + 0x1E0u);
    if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08CA39B4u});
    call(rt, ctx, 0x089CC2C4u, {owner, value});
    put8(rt, member + 0xC4u, 1u);
    give(ctx, 1u);
}

// When a2 > 0: passes the result of virtual +0x3C of the object at *a3 to 0x089894E4 on the object 0x089896CC finds.
void func_0898991C(Runtime &rt, AllegrexContext &ctx) {
    const s32 count = signed_of(argument(ctx, 2));
    const u32 source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (count <= 0) return;
    call(rt, ctx, 0x089896CCu, {frame.at(0u)});
    const u32 holder = word(rt, frame.at(0u));
    if (holder == 0u) call(rt, ctx, guest::null_object_check, {0x08CA39F0u});
    const u32 object = word(rt, source);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA39E8u});
    const u32 value = call_virtual(rt, ctx, object, 0x3Cu, {object});
    call(rt, ctx, 0x089894E4u, {holder, value});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Like 0x0898952C, but a1 is first turned into a temporary string (0x08B85EB8), which is released afterwards; returns 1.
void func_0898A0CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 member = self + 0xF0u;
    const u32 temporary = frame.at(4u);
    put(rt, member + 0xACu, 0u);
    const u32 owner = word(rt, self + 0x1E0u);
    if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08CA39B4u});
    call(rt, ctx, 0x08B85EB8u, {temporary, source, frame.at(1u)});
    call(rt, ctx, 0x089CC2C4u, {owner, temporary});
    const u32 text = word(rt, temporary);
    const u32 header = text - 0xCu;
    if (header != 0x08D74FD0u) {
        const s32 uses = signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}));
        if (uses <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    put8(rt, member + 0xC4u, 1u);
    give(ctx, 1u);
}

// Looks the string a1 up through the object at a0+0x1E0 and continues in 0x0898A0CC with the value found, or in 0x0898952C
// with a1 itself when there is none; an empty string does nothing and returns 0.
void func_0898A220(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    u32 found = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 owner = word(rt, self + 0x1E0u);
        if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08CA39B4u});
        call(rt, ctx, 0x089CBFDCu, {owner, name});
        if (word(rt, word(rt, name) - 0xCu) == 0u) {
            give(ctx, 0u);
            return;
        }
        const u32 table = call(rt, ctx, 0x089BD4DCu, {self});
        const u32 current_owner = word(rt, self + 0x1E0u);
        if (current_owner == 0u) call(rt, ctx, guest::null_object_check, {0x08CA39B4u});
        const u32 key = call(rt, ctx, 0x089CBF68u, {current_owner});
        found = call(rt, ctx, 0x08968668u, {table, key, name});
    }
    if (found != 0u) {
        tail_call(ctx, 0x0898A0CCu, {self, found});
    } else {
        tail_call(ctx, 0x0898952Cu, {self, name});
    }
}

// Script accessor of the float at +0x1B0: with a2 > 0 sets it (and +0x134) from the object at *a3, else returns it boxed in a0.
void func_0898C538(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (count <= 0) {
        const u32 finder = frame.at(4u);
        call(rt, ctx, 0x089896CCu, {finder});
        const u32 holder = word(rt, finder);
        if (holder == 0u) call(rt, ctx, guest::null_object_check, {0x08CA39F0u});
        const float value = float_at(rt, holder + 0x1B0u);
        const u32 boxed = frame.at(8u);
        call(rt, ctx, guest::new_float_object, {boxed}, {value});
        const u32 object = word(rt, boxed);
        if (result != boxed) call(rt, ctx, guest::holder_reset, {result, object});
        call(rt, ctx, guest::holder_destroy, {boxed});
        call(rt, ctx, guest::holder_destroy, {finder});
        return;
    }
    const u32 finder = frame.at(0u);
    call(rt, ctx, 0x089896CCu, {finder});
    const u32 holder = word(rt, finder);
    if (holder == 0u) call(rt, ctx, guest::null_object_check, {0x08CA39F0u});
    const u32 object = word(rt, source);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA39E8u});
    const float value = virtual_float_343(rt, ctx, object, 0x54u);
    const u32 member = holder + 0xF0u;
    put8(rt, member + 0xC4u, 1u);
    put_float(rt, member + 0xC0u, value);
    put_float(rt, member + 0x44u, value);
    give(ctx, 1u);
    call(rt, ctx, guest::holder_destroy, {finder});
}

// Redraws the global object at 0x08CF68E8 with entry a1 of a0+0x228, then sets the byte a0+0x428+a1 to one more than the
// line count computed from the object's floats; returns how much the byte changed.
void func_0898DB58(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 global = 0x08CF68E8u;
    const u32 object = word(rt, global);
    const u32 count_address = index + self + 0x428u;
    const u32 flags = word(rt, object + 0x58u);
    const float start = float_at(rt, object + 0x2Cu);
    put(rt, object + 0x58u, with_bit_field(flags, 0u, 16u, 1u));
    const u32 entry = word(rt, self + index * 4u + 0x228u);
    call(rt, ctx, 0x08A4DB50u, {word(rt, global), entry, object});
    call(rt, ctx, 0x08A4D764u, {word(rt, global)});
    const u32 current = word(rt, global);
    const s32 before = s8_at(rt, count_address);
    const float line_height = psp_mul(float_at(rt, current + 0x68u) + 14.0f, float_at(rt, current + 0x24u));
    const float height = float_at(rt, current + 0x2Cu) - start;
    const float lines = (height + psp_mul(line_height, -0.5f)) / line_height;
    const u32 next = static_cast<u32>(gt::trunc_word(lines)) + 1u;
    put8(rt, count_address, next);
    give(ctx, next - static_cast<u32>(before));
}

// Script accessor of the float at +0x1A0 as a flag: with a2 > 0 sets it to 1.0 when virtual +0x3C of *a3 answers 0 (else 0.0),
// else returns in a0 a boxed integer saying whether it is <= 0.
void func_0898EF54(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (count <= 0) {
        const u32 finder = frame.at(4u);
        call(rt, ctx, 0x0898E170u, {finder});
        const u32 holder = word(rt, finder);
        if (holder == 0u) call(rt, ctx, guest::null_object_check, {0x08CA3CB8u});
        const u32 is_off = float_at(rt, holder + 0x1A0u) <= 0.0f ? 1u : 0u;
        const u32 boxed = frame.at(8u);
        call(rt, ctx, guest::new_integer_object, {boxed, is_off});
        const u32 object = word(rt, boxed);
        if (result != boxed) call(rt, ctx, guest::holder_reset, {result, object});
        call(rt, ctx, guest::holder_destroy, {boxed});
        call(rt, ctx, guest::holder_destroy, {finder});
        return;
    }
    const u32 finder = frame.at(0u);
    call(rt, ctx, 0x0898E170u, {finder});
    const u32 holder = word(rt, finder);
    if (holder == 0u) call(rt, ctx, guest::null_object_check, {0x08CA3CB8u});
    const u32 object = word(rt, source);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA3C7Cu});
    const u32 answer = call_virtual(rt, ctx, object, 0x3Cu, {object});
    put_float(rt, holder + 0x1A0u, answer == 0u ? 1.0f : 0.0f);
    call(rt, ctx, guest::holder_destroy, {finder});
}

// Script accessor of the float at +0x1F0: a2 == 0 returns it boxed in a0, a2 == 1 sets it from the object at *a3.
void func_0898F360(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 count = argument(ctx, 2);
    const u32 source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (count == 0u) {
        const u32 finder = frame.at(4u);
        call(rt, ctx, 0x0898E170u, {finder});
        const u32 holder = word(rt, finder);
        if (holder == 0u) call(rt, ctx, guest::null_object_check, {0x08CA3CB8u});
        const float value = float_at(rt, holder + 0x1F0u);
        const u32 boxed = frame.at(8u);
        call(rt, ctx, guest::new_float_object, {boxed}, {value});
        const u32 object = word(rt, boxed);
        if (result != boxed) call(rt, ctx, guest::holder_reset, {result, object});
        call(rt, ctx, guest::holder_destroy, {boxed});
        call(rt, ctx, guest::holder_destroy, {finder});
        return;
    }
    give(ctx, 1u);
    if (count != 1u) return;
    const u32 finder = frame.at(0u);
    call(rt, ctx, 0x0898E170u, {finder});
    const u32 holder = word(rt, finder);
    if (holder == 0u) call(rt, ctx, guest::null_object_check, {0x08CA3CB8u});
    const u32 object = word(rt, source);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA3C7Cu});
    put_float(rt, holder + 0x1F0u, virtual_float_343(rt, ctx, object, 0x54u));
    call(rt, ctx, guest::holder_destroy, {finder});
}

} // namespace st_08982EA8
} // namespace gt::game

GT_DECOMP(0x08982EA8u, gt::game::st_08982EA8::func_08982EA8, gt::ReturnKind::Word);
GT_DECOMP(0x089833D0u, gt::game::st_08982EA8::func_089833D0, gt::ReturnKind::Word);
GT_DECOMP(0x08983A18u, gt::game::st_08982EA8::func_08983A18, gt::ReturnKind::Word);
GT_DECOMP(0x08983E84u, gt::game::st_08982EA8::func_08983E84, gt::ReturnKind::Word);
GT_DECOMP(0x0898952Cu, gt::game::st_08982EA8::func_0898952C, gt::ReturnKind::Word);
GT_DECOMP(0x0898991Cu, gt::game::st_08982EA8::func_0898991C, gt::ReturnKind::Word);
GT_DECOMP(0x0898A0CCu, gt::game::st_08982EA8::func_0898A0CC, gt::ReturnKind::Word);
GT_DECOMP(0x0898A220u, gt::game::st_08982EA8::func_0898A220, gt::ReturnKind::Word);
GT_DECOMP(0x0898C538u, gt::game::st_08982EA8::func_0898C538, gt::ReturnKind::Word);
GT_DECOMP(0x0898DB58u, gt::game::st_08982EA8::func_0898DB58, gt::ReturnKind::Word);
GT_DECOMP(0x0898EF54u, gt::game::st_08982EA8::func_0898EF54, gt::ReturnKind::Word);
GT_DECOMP(0x0898F360u, gt::game::st_08982EA8::func_0898F360, gt::ReturnKind::Word);
