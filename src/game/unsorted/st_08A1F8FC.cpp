// Structured rewrites of functions from 08A1F8FC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A1F8FC {

using namespace gt::game::structured;

namespace {

// Shared shape of 0x08A225B0 and 0x08A22C08 (a0 = result holder, a2 = count, a3 = slot holding a value object; 0x08A22050 gets the target):
// with count > 0 passes the value's virtual +0x54 to `setter` on target+0x14, otherwise wraps what `getter` reads there in a new float object.
static void property_apply_r511(Runtime &rt, AllegrexContext &ctx, u32 setter, u32 getter) {
    const u32 out = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 slot = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08A22050u, {frame.at(4u), argument(ctx, 1), argument(ctx, 2), slot});
    const u32 target = word(rt, frame.at(4u));
    if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CAAA84u});
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
    const u32 property = target + 0x14u;
    if (count > 0) {
        const u32 object = word(rt, slot);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAAA48u});
        const u32 table = word(rt, object);
        const u32 method = word(rt, table + 0x54u);
        give_pair(ctx, method, table);
        const float value = call_float(rt, ctx, method, {object});
        call(rt, ctx, setter, {property}, {value});
        return;
    }
    const float current = call_float(rt, ctx, getter, {property});
    call(rt, ctx, guest::new_float_object, {frame.at(0u)}, {current});
    if (out != frame.at(0u)) call(rt, ctx, guest::holder_reset, {out, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

} // namespace

// (out, count, slot): with count > 0, formats the slot object's virtual +0x40 (instances of the class of 0x08A82A5C) or +0x3C value
// into a temporary string and assigns it to `out` as a new object.
void func_08A1F8FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 slot = argument(ctx, 2);
    GuestFrame frame(ctx, 0xA0u);
    if (count <= 0) return;
    const u32 value = word(rt, slot);
    if (value == 0u) call(rt, ctx, guest::null_object_check, {0x08CAA480u});
    const u32 type = call(rt, ctx, 0x08A82A5Cu);
    const bool is_instance = call(rt, ctx, guest::isInstanceOf, {value, type}) != 0u;
    const u32 object = word(rt, slot);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAA480u});
    const u32 text = frame.at(0xCu);
    if (is_instance) {
        const u32 low = call_virtual(rt, ctx, object, 0x40u, {object});
        const u32 high = given_high(ctx);
        call(rt, ctx, 0x08ABE53Cu, {low, high, text, 0x80u});
    } else {
        const u32 number = call_virtual(rt, ctx, object, 0x3Cu, {object});
        call(rt, ctx, 0x08ABE760u, {number, text, 0x80u});
    }
    const u32 string = frame.at(4u);
    const u32 holder = frame.at(8u);
    call(rt, ctx, 0x08B85EB8u, {string, text, frame.at(1u)});
    call(rt, ctx, 0x08A6D2D4u, {holder, string});
    if (out != holder) call(rt, ctx, guest::holder_reset, {out, word(rt, holder)});
    call(rt, ctx, guest::holder_destroy, {holder});
    const u32 characters = word(rt, string);
    const u32 header = characters - 0xCu;
    if (header == 0x08D74FD0u) {  // the shared empty string is never released
        give(ctx, 0x08D74FD0u);
        return;
    }
    if (signed_of(call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
}

// (result holder, target ref, count, slot): sets the property from the slot value (0x08AB879C), or returns it (0x08AB87A8) when count <= 0.
void func_08A225B0(Runtime &rt, AllegrexContext &ctx) {
    property_apply_r511(rt, ctx, 0x08AB879Cu, 0x08AB87A8u);
}

// (result holder, target ref, count, slot): sets the property from the slot value (0x08AB8840), or returns it (0x08AB884C) when count <= 0.
void func_08A22C08(Runtime &rt, AllegrexContext &ctx) {
    property_apply_r511(rt, ctx, 0x08AB8840u, 0x08AB884Cu);
}

// (-, -, count, objects): with count >= 4, passes the virtual +0x3C value of each of the first four objects to 0x08B0997C
// with its index, on the receiver held at 0x08CF6648.
void func_08A2E128(Runtime &rt, AllegrexContext &ctx) {
    const s32 count = signed_of(argument(ctx, 2));
    const u32 objects = argument(ctx, 3);
    if (count < 4) return;
    u32 receiver = 0u;
    u32 value = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        for (u32 index = 0u; index < 4u; ++index) {
            const u32 object = word(rt, objects + index * 4u);
            receiver = word(rt, 0x08CF6648u);  // read before the null check
            if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAC378u});
            value = call_virtual(rt, ctx, object, 0x3Cu, {object});
            if (index < 3u) call(rt, ctx, 0x08B0997Cu, {receiver, index, value});
        }
    }
    tail_call(ctx, 0x08B0997Cu, {receiver, 3u, value});
}

// (result holder, object ref): makes a second object with 0x08A3F988, copies the member +0x14 (through its virtual +0x10)
// and the 0xED bytes at +0x18 from the source into it, and returns it in the holder.
void func_08A3FE08(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 source_holder = frame.at(0u);
    const u32 clone_holder = frame.at(4u);
    call(rt, ctx, 0x08A3F76Cu, {source_holder, argument(ctx, 1), argument(ctx, 2), argument(ctx, 3)});
    call(rt, ctx, 0x08A3F988u, {clone_holder});
    const u32 source = word(rt, source_holder);
    u32 clone = word(rt, clone_holder);
    if (source == 0u) {
        call(rt, ctx, guest::null_object_check, {0x08CADA50u});
        clone = word(rt, clone_holder);
    }
    if (clone == 0u) call(rt, ctx, guest::null_object_check, {0x08CADA84u});
    const u32 member = word(rt, source + 0x14u);
    const u32 copied_member = call_virtual(rt, ctx, member, 0x10u, {member});
    u32 from = source + 0x18u;
    u32 to = clone + 0x18u;
    const bool aligned = ((from | to) & 3u) == 0u;
    put(rt, clone + 0x14u, copied_member);
    if (aligned) {
        for (const u32 end = source + 0xF8u; from != end; from += 0x10u, to += 0x10u) {
            const u32 first = word(rt, from), second = word(rt, from + 4u);
            const u32 third = word(rt, from + 8u), fourth = word(rt, from + 0xCu);
            put(rt, to, first);
            put(rt, to + 4u, second);
            put(rt, to + 8u, third);
            put(rt, to + 0xCu, fourth);
        }
        const u32 first = word(rt, from), second = word(rt, from + 4u), third = word(rt, from + 8u);
        put(rt, to, first);
        put(rt, to + 4u, second);
        put(rt, to + 8u, third);
        put8(rt, to + 0xCu, u8_at(rt, from + 0xCu));
    } else {
        for (const u32 end = source + 0x100u; from != end; from += 8u, to += 8u) {
            const u32 first = u16_at(rt, from), second = u16_at(rt, from + 2u);
            const u32 third = u16_at(rt, from + 4u), fourth = u16_at(rt, from + 6u);
            put16(rt, to, first);
            put16(rt, to + 2u, second);
            put16(rt, to + 4u, third);
            put16(rt, to + 6u, fourth);
        }
        const u32 first = u16_at(rt, from), second = u16_at(rt, from + 2u);
        put16(rt, to, first);
        put16(rt, to + 2u, second);
        put8(rt, to + 4u, u8_at(rt, from + 4u));
    }
    if (out != clone_holder) call(rt, ctx, guest::holder_reset, {out, word(rt, clone_holder)});
    call(rt, ctx, guest::holder_destroy, {clone_holder});
    call(rt, ctx, guest::holder_destroy, {source_holder});
}

// (object, list, slot): with an empty slot, hands each of the object's +0x3C entries to 0x08A56824 with the slot; otherwise, when the
// slot value's virtual +0x78 is true, stores up to that many items (virtual +0x7C / +0x84) into the list.
void func_08A5AB64(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 list = argument(ctx, 1);
    const u32 slot = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    const u32 held = word(rt, slot);
    if (held == 0u) {
        if (word(rt, self + 0x3Cu) != 0u) {
            u32 index = 0u;
            do {
                const u32 source = word(rt, self + 0x38u);
                if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CAFB04u});
                const u32 stride = call_virtual(rt, ctx, source, 0x120u, {source});
                const u32 offset = index * stride;
                ++index;
                u32 base = word(rt, list + 0x1Cu);
                if (base == 0u) {
                    const u32 storage = word(rt, list + 0x18u);
                    if (storage == 0u) call(rt, ctx, guest::null_object_check, {0x08CAFB0Cu});
                    base = word(rt, storage + 0xCu);
                }
                call(rt, ctx, 0x08A57B54u, {frame.at(4u), self + 0x38u, list + 0x18u, base + offset});
                const u32 item = word(rt, frame.at(4u));
                if (item == 0u) call(rt, ctx, guest::null_object_check, {0x08CAFBB4u});
                call(rt, ctx, 0x08A56824u, {item, slot});
                call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
            } while (index < word(rt, self + 0x3Cu));
        }
        give(ctx, 0u);
        return;
    }
    if (call_virtual(rt, ctx, held, 0x78u, {held}) == 0u) return;
    const u32 sized = word(rt, slot);
    if (sized == 0u) call(rt, ctx, guest::null_object_check, {0x08CAFB14u});
    u32 count = call_virtual(rt, ctx, sized, 0x7Cu, {sized});
    const u32 limit = word(rt, self + 0x3Cu);
    const bool clamped = limit < count;
    if (clamped) count = limit;
    if (count == 0u) {
        give(ctx, clamped ? 1u : 0u);
        return;
    }
    u32 index = 0u;
    do {
        const u32 source = word(rt, slot);
        if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CAFB14u});
        call_virtual(rt, ctx, source, 0x84u, {frame.at(0u), source, index});
        call(rt, ctx, 0x08A5670Cu, {list, index, frame.at(0u)});
        ++index;
        call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    } while (count != index);
}

} // namespace st_08A1F8FC
} // namespace gt::game

GT_DECOMP(0x08A1F8FCu, gt::game::st_08A1F8FC::func_08A1F8FC, gt::ReturnKind::Word);
GT_DECOMP(0x08A225B0u, gt::game::st_08A1F8FC::func_08A225B0, gt::ReturnKind::Word);
GT_DECOMP(0x08A22C08u, gt::game::st_08A1F8FC::func_08A22C08, gt::ReturnKind::Word);
GT_DECOMP(0x08A2E128u, gt::game::st_08A1F8FC::func_08A2E128, gt::ReturnKind::Word);
GT_DECOMP(0x08A3FE08u, gt::game::st_08A1F8FC::func_08A3FE08, gt::ReturnKind::Word);
GT_DECOMP(0x08A5AB64u, gt::game::st_08A1F8FC::func_08A5AB64, gt::ReturnKind::Word);
