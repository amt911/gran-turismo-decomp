// Structured rewrites of functions from 08A155B8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A155B8 {

using namespace gt::game::structured;

// (object, point, point, float out_distance, float out_angle): returns 0 when `point` lies behind the object's slope
// (0.5 * (+0x14 + +0x1C) against 0.5 * (x + z)); otherwise measures the second point against the object's axis and
// writes the distance and the angle in degrees, returning 1 when the angle is below the object's limit at +0xC.
void func_08A155B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 point = argument(ctx, 1);
    const u32 other = argument(ctx, 2);
    const u32 out_distance = argument(ctx, 3);
    const u32 out_angle = argument(ctx, 4);
    GuestFrame frame(ctx, 0x20u);
    put(rt, out_angle, 0u);
    put_float(rt, out_distance, 10000.0f);
    const float low = float_at(rt, object + 0x14u);
    const float high = float_at(rt, object + 0x1Cu);
    if (!(psp_mul(low + high, 0.5f) < psp_mul(float_at(rt, point) + float_at(rt, point + 8u), 0.5f))) {
        give(ctx, 0u);
        return;
    }
    const float other_x = float_at(rt, other);
    const float other_z = float_at(rt, other + 8u);
    float dx;
    float dz;
    if (u8_at(rt, object + 0x10u) == 0u) {
        dx = (other_x - low) + 1.0f;
        dz = (other_z - low) + 1.0f;
    } else {
        dx = (other_x - high) + 1.0f;
        dz = (other_z - high) + 1.0f;
    }
    const float along = float_at(rt, other + 0xCu);
    const float limit = float_at(rt, object + 0x18u);
    const float other_along = float_at(rt, other + 4u);
    float candidate;
    float distance;
    if (along <= limit) {
        // c.le along, limit; bc1fl skips this path when false or unordered
        candidate = std::fabs(dx) < std::fabs(dz) ? dx : dz;
        distance = limit - along;
    } else if (!(float_at(rt, object + 0x20u) <= other_along)) {
        if (0.0f <= dx) {
            give(ctx, 1u);
            if (0.0f <= dz && !(dx < dz)) dx = dz;
            put_float(rt, out_distance, dx);
            return;
        }
        if (0.0f <= dz) {
            give(ctx, 1u);
            put_float(rt, out_distance, dz);
            return;
        }
        give(ctx, 0u);
        return;
    } else {
        candidate = std::fabs(dx) < std::fabs(dz) ? dx : dz;
        distance = other_along - float_at(rt, object + 0x20u);
    }
    const float angle = psp_mul(call_float(rt, ctx, 0x08B66FBCu, {}, {distance, candidate}) / float_of(0x40490FDBu), 180.0f);
    put_float(rt, out_distance, std::sqrt(psp_mul(candidate, candidate) + psp_mul(distance, distance)));
    put_float(rt, out_angle, angle);
    give(ctx, angle < float_at(rt, object + 0xCu) ? 1u : 0u);
}

// (object, ...): tail-calls 0x08A0D048 with the arguments shifted up one register; the word behind the object's word
// picks the order: zero passes (a1, a2, a3, t0, t1), non-zero (a1, t0, t1, a2, a3).
void func_08A17EBC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    const u32 fourth = argument(ctx, 4);
    const u32 fifth = argument(ctx, 5);
    const u32 flag = word(rt, word(rt, object));
    give(ctx, fourth);
    if (flag == 0u) {
        tail_call(ctx, 0x08A0D048u, {first, second, third, fourth, fifth});
    } else {
        tail_call(ctx, 0x08A0D048u, {first, fourth, fifth, second, third});
    }
}

// (self): sets the vtable 0x08CD0658, destroys the holder at +0x24, releases the buffer at +4 unless it is the empty
// body 0x08D74FD0, then calls 0x0897D548 and 0x08B64654 on self.
void func_08A19E50(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, 0x08CD0658u);
    call(rt, ctx, guest::holder_destroy, {self + 0x24u});
    const u32 buffer = word(rt, self + 4u);
    const u32 body = buffer - 0xCu;
    if (body != 0x08D74FD0u) {
        const s32 uses_left = signed_of(call(rt, ctx, 0x08B60804u, {buffer - 4u, 0xFFFFFFFFu}));
        if (uses_left <= 0) call(rt, ctx, 0x08B8542Cu, {body, frame.at(0u)});
    }
    call(rt, ctx, 0x0897D548u, {self});
    call(rt, ctx, 0x08B64654u, {self});
}

// (self): calls 0x08ACB0D8(self), clears self + 8 and tail-calls 0x08ACA948(self + 8).
void func_08A1B320(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08ACB0D8u, {self});
        put(rt, self + 8u, 0u);
    }
    tail_call(ctx, 0x08ACA948u, {self + 8u});
}

// (self): calls 0x08ACB0D8(self), clears self + 8 and tail-calls 0x08ACA948(self + 8).
void func_08A1B34C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08ACB0D8u, {self});
        put(rt, self + 8u, 0u);
    }
    tail_call(ctx, 0x08ACA948u, {self + 8u});
}

// (self): builds a name from 0x08CAA224, calls virtual +0x108 with it and releases it; obtains 0x08A76A94, retains it
// and stores it at self + 0x38 releasing the old one; registers 0x08B8850C, two 0x08B87108 handlers and 0x08B8D51C.
void func_08A1C5CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 name = frame.at(0x4u);
    const u32 handler = word(rt, word(rt, self) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {name, 0x08CAA224u, frame.at(0x1u)});
    call(rt, ctx, handler, {self, name});
    const u32 text = word(rt, name);
    if (text - 0xCu != 0x08D74FD0u) {
        const s32 uses_left = signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}));
        if (uses_left <= 0) call(rt, ctx, 0x08B8542Cu, {text - 0xCu, frame.at(0u)});
    }
    const u32 value = call(rt, ctx, 0x08A76A94u);
    if (value != 0u) call(rt, ctx, guest::object_retain_weak, {value});
    const u32 old = word(rt, self + 0x38u);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});
    put(rt, self + 0x38u, value);
    call(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x08A1CA40u});
    call(rt, ctx, 0x08B87108u, {self, 0x08CAA278u, 0x08A1C704u});
    call(rt, ctx, 0x08B87108u, {self, 0x08CAA28Cu, 0x08A1C3B0u});
    call(rt, ctx, 0x08B8D51Cu, {self, 0x08CAA2A0u, 0x08A1C408u, 0u});
}

// (object): zeroes 0x600 bytes at the object, stores the kind for the global index at 0x08D69524 at +4, calls
// 0x08B2ED74 for the record at +8, stores 0x600 at +0 and four 0x08B2E314 results at +0xC..+0x18.
void func_08A1CDBC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, guest::memset, {object, 0u, 0x600u});
    const u32 index = word(rt, 0x08D69524u);
    u32 kind = 0u;
    if (index < 0xDu) {
        const u32 entry = word(rt, 0x08C8E464u + index * 4u);
        switch (entry) {
        case 0x08A1CE08u: kind = 0xBu; break;
        case 0x08A1CE10u: kind = 0u; break;
        case 0x08A1CE18u: kind = 1u; break;
        case 0x08A1CE20u: kind = 2u; break;
        case 0x08A1CE28u: kind = 3u; break;
        case 0x08A1CE30u: kind = 4u; break;
        case 0x08A1CE38u: kind = 5u; break;
        case 0x08A1CE40u: kind = 6u; break;
        case 0x08A1CE48u: kind = 7u; break;
        case 0x08A1CE50u: kind = 8u; break;
        case 0x08A1CE58u: kind = 9u; break;
        case 0x08A1CE60u: kind = 0xAu; break;
        default: break;
        }
    }
    put(rt, object + 4u, kind);
    call(rt, ctx, 0x08B2ED74u, {9u, object + 8u});
    put(rt, object, 0x600u);
    put(rt, object + 0xCu, call(rt, ctx, 0x08B2E314u, {5u, 0xFFFFFFFFu}));
    put(rt, object + 0x10u, call(rt, ctx, 0x08B2E314u, {3u, 2u}));
    put(rt, object + 0x14u, call(rt, ctx, 0x08B2E314u, {3u, 0u}));
    put(rt, object + 0x18u, call(rt, ctx, 0x08B2E314u, {6u, 0xFFFFFFFFu}));
}

// (out holder, count, args): a script native; does nothing for count <= 0. Takes the object at args[0], calls its
// virtual +0xDC and +0xD8, fills four words through 0x08A1EC18, calls 0x08AF771C and 0x08AF7B0C, builds two strings
// from 0x08CF6ED8, puts them into a map cell (0x08A6BA44 / 0x08A6BBE8) and moves the result into `out`.
void func_08A1F328(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 args = argument(ctx, 2);
    GuestFrame frame(ctx, 0x50u);
    if (count <= 0) return;
    const auto object = [&]() {
        const u32 value = word(rt, args);
        if (value == 0u) call(rt, ctx, guest::null_object_check, {0x08CAA480u});
        return value;
    };
    u32 object_handle = object();
    const u32 slot_dc = word(rt, word(rt, object_handle) + 0xDCu);
    const u32 primary = call_pointer(rt, ctx, slot_dc, {object_handle, 0u});
    object_handle = object();
    const u32 slot_d8 = word(rt, word(rt, object_handle) + 0xD8u);
    const u32 secondary = call_pointer(rt, ctx, slot_d8, {object_handle});
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(8u), 0u);
    put(rt, frame.at(0xCu), 0u);
    put(rt, frame.at(0x10u), 0u);
    call(rt, ctx, 0x08A1EC18u, {primary, secondary, frame.at(4u), frame.at(8u), frame.at(0xCu), frame.at(0x10u)});
    const u32 target = word(rt, frame.at(4u));
    call(rt, ctx, 0x08AF771Cu, {target, word(rt, frame.at(0xCu))});
    call(rt, ctx, 0x08AF7B0Cu, {target, 0xFFFFFFFFu});
    const u32 name_one = frame.at(0x14u);
    const u32 scratch = frame.at(0x20u);
    call(rt, ctx, 0x08A76AACu, {name_one, 0x08CF6ED8u});
    call(rt, ctx, 0x08A44D9Cu, {scratch, target, word(rt, frame.at(8u)), 0u});
    if (name_one != scratch) call(rt, ctx, guest::holder_reset, {name_one, word(rt, scratch)});
    call(rt, ctx, guest::holder_destroy, {scratch});
    const u32 name_two = frame.at(0x18u);
    call(rt, ctx, 0x08A76AACu, {name_two, 0x08CF6ED8u});
    call(rt, ctx, 0x08A44D9Cu, {scratch, word(rt, frame.at(0xCu)), word(rt, frame.at(0x10u)), 0u});
    if (name_two != scratch) call(rt, ctx, guest::holder_reset, {name_two, word(rt, scratch)});
    call(rt, ctx, guest::holder_destroy, {scratch});
    const u32 cell = frame.at(0x1Cu);
    call(rt, ctx, 0x08A6BA44u, {cell});
    u32 slot = call(rt, ctx, 0x08A6BBE8u, {cell, 0x08CAA624u});
    if (slot != name_one) call(rt, ctx, guest::holder_reset, {slot, word(rt, name_one)});
    slot = call(rt, ctx, 0x08A6BBE8u, {cell, 0x08CAA62Cu});
    if (slot != name_two) call(rt, ctx, guest::holder_reset, {slot, word(rt, name_two)});
    call(rt, ctx, 0x08A76ABCu, {frame.at(0u), cell});
    if (out != frame.at(0u)) call(rt, ctx, guest::holder_reset, {out, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    call(rt, ctx, guest::holder_destroy, {cell});
    call(rt, ctx, guest::holder_destroy, {name_two});
    call(rt, ctx, guest::holder_destroy, {name_one});
}

// (object, count, holder): for count > 0 calls 0x08AC32A4(object), reads the object at the holder (null check
// 0x08CAA6B4), calls its virtual +0x54, and calls 0x08AC337C with the first result and f0 as f12.
void func_08A1FF94(Runtime &rt, AllegrexContext &ctx) {
    const u32 object_arg = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 holder = argument(ctx, 2);
    {
        GuestFrame frame(ctx, 0x10u);
        if (count <= 0) return;
        const u32 kept = call(rt, ctx, 0x08AC32A4u, {object_arg});
        const u32 object = word(rt, holder);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAA6B4u});
        const float f = call_float(rt, ctx, word(rt, word(rt, object) + 0x54u), {object});
        call(rt, ctx, 0x08AC337Cu, {kept}, {f});
    }
}

} // namespace st_08A155B8
} // namespace gt::game

GT_DECOMP(0x08A155B8u, gt::game::st_08A155B8::func_08A155B8, gt::ReturnKind::Word);
GT_DECOMP(0x08A17EBCu, gt::game::st_08A155B8::func_08A17EBC, gt::ReturnKind::Word);
GT_DECOMP(0x08A19E50u, gt::game::st_08A155B8::func_08A19E50, gt::ReturnKind::Word);
GT_DECOMP(0x08A1B320u, gt::game::st_08A155B8::func_08A1B320, gt::ReturnKind::Word);
GT_DECOMP(0x08A1B34Cu, gt::game::st_08A155B8::func_08A1B34C, gt::ReturnKind::Word);
GT_DECOMP(0x08A1C5CCu, gt::game::st_08A155B8::func_08A1C5CC, gt::ReturnKind::Word);
GT_DECOMP(0x08A1CDBCu, gt::game::st_08A155B8::func_08A1CDBC, gt::ReturnKind::Word);
GT_DECOMP(0x08A1F328u, gt::game::st_08A155B8::func_08A1F328, gt::ReturnKind::Word);
GT_DECOMP(0x08A1FF94u, gt::game::st_08A155B8::func_08A1FF94, gt::ReturnKind::Word);
