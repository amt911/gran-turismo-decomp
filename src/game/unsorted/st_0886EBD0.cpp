// Structured rewrites of functions from 0886EBD0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0886EBD0 {

using namespace gt::game::structured;

namespace {

// Gives the item its method at table +8 (fed by 0x0887BD94(kind)), then calls slot 0x14 (owner) and slot 0x18 (name) of the
// item found again at offset `field` of the pair that `pair_slot` points to.
static void set_up_item_023(Runtime &rt, AllegrexContext &ctx, u32 owner, u32 pair_slot, u32 field, u32 item, u32 kind, u32 name) {
    const u32 method = word(rt, word(rt, item) + 8u);
    const u32 code = call(rt, ctx, 0x0887BD94u, {kind});
    call(rt, ctx, method, {item, code});
    const u32 attached = word(rt, word(rt, pair_slot) + field);
    call_virtual(rt, ctx, attached, 0x14u, {attached, owner});
    const u32 pair = word(rt, pair_slot);
    const u32 named = word(rt, pair + field);
    call_virtual(rt, ctx, named, 0x18u, {named, name, pair});
}

// Copies three words (a float vector) from one address to another.
static void copy_vector_023(Runtime &rt, u32 from, u32 to) {
    const u32 x = word(rt, from), y = word(rt, from + 4u), z = word(rt, from + 8u);
    put(rt, to, x);
    put(rt, to + 4u, y);
    put(rt, to + 8u, z);
}

} // namespace

// Resets the object: when 0x0886A9A0(object, 5) answers non-zero, releases through 0x0886F884 / 0x0886AA0C; then clears the
// three parts of the member at +0x70 and two of its flag bytes.
void func_0886EBD0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    if (call(rt, ctx, 0x0886A9A0u, {object, 5u}) != 0u) {
        call(rt, ctx, 0x0886F884u, {word(rt, object + 0x70u) + 0x64u});
        call(rt, ctx, 0x0886AA0Cu, {object, 5u});
    }
    call(rt, ctx, 0x08873194u, {word(rt, object + 0x70u), 0u, 0u});
    call(rt, ctx, 0x088730B0u, {word(rt, object + 0x70u), 0u, 0u});
    call(rt, ctx, 0x08873260u, {word(rt, object + 0x70u), 0u, 0u});
    const u32 member = word(rt, object + 0x70u);
    put8(rt, member + 0x7Cu, 0u);
    put8(rt, word(rt, object + 0x70u) + 0x140u, 0u);
    give(ctx, member);
}

// When the flag byte at object +0x140 is set, rebuilds the matrices of the member at +0xC from the data at +0x150 and +0x190.
void func_0886F0E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x120u);
    const u32 member = object + 0xCu;
    const u32 first = frame.at(0x40u), second = frame.at(0xC0u), third = frame.at(0x80u);
    const u32 flag = u8_at(rt, object + 0x140u);
    give(ctx, flag);
    if (flag == 0u) return;
    call(rt, ctx, 0x08872484u, {third, object});
    call(rt, ctx, 0x08B4E9CCu, {third, third, object + 0x190u});
    call(rt, ctx, 0x08AF4604u, {second, member});
    call(rt, ctx, 0x08B4E9CCu, {second, second, object + 0x150u});
    call(rt, ctx, 0x088728B0u, {object});
    call(rt, ctx, 0x08B4E734u, {first, third});
    call(rt, ctx, 0x08AF4478u, {member, first}, {1.0f});
    call(rt, ctx, 0x08B4E734u, {frame.at(0u), second});
    call(rt, ctx, 0x08AF4504u, {member, frame.at(0u)});
}

// Constructor: builds the 0x1D0-byte member kept at +0x70, sets the shared static at 0x08D752F8 once (kept at +0x74) and
// ends in 0x0886AAA4(object, member).
void func_0886F5FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 guard = 0x08D752F0u, shared = 0x08D752F8u;
    u32 attached;
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x0886AD04u, {object});
        put(rt, object, 0x08CBF7D8u);
        const u32 member = call(rt, ctx, 0x08B62344u, {0x1D0u});
        call(rt, ctx, 0x0887347Cu, {member});
        call(rt, ctx, 0x0886FC04u, {member + 0x64u});
        const u32 empty_string = 0x08D75298u + 0xCu;
        put_float(rt, member + 0x84u, 1.0f);
        put(rt, member + 0x90u, 0x08CD71E8u);
        put(rt, member + 0x134u, empty_string);
        put(rt, member + 0x130u, empty_string);
        put(rt, member + 0x78u, 0u);
        put8(rt, member + 0x7Cu, 0u);
        put(rt, member + 0x80u, 0u);
        put8(rt, member + 0x138u, 0u);
        put(rt, member + 0x13Cu, 0u);
        put8(rt, member + 0x140u, 0u);
        put(rt, object + 0x70u, member);
        const s32 built = s8_at(rt, guard);
        give(ctx, static_cast<u32>(built));
        if (built == 0 && call(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {
            put(rt, shared, 0x08CBF810u);
            give(ctx, 0x08CBF810u);
            call(rt, ctx, 0x08B64494u, {guard});
        }
        attached = word(rt, object + 0x70u);
        put(rt, object + 0x74u, shared);
    }
    tail_call(ctx, 0x0886AAA4u, {object, attached});
}

// (object, keep, source): unless `keep` is non-zero, drops the two items of the pair at +0x5C and makes both again from
// `source` (virtual slot 0x18), setting each one up; the last virtual call (slot 0x28) is a tail jump.
void func_088721DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 keep = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    u32 last, table;
    {
        GuestFrame frame(ctx, 0x20u);
        if (keep != 0u) return;
        const u32 pair_slot = object + 0x5Cu;
        u32 pair = word(rt, pair_slot);
        for (u32 field = 0u; field <= 4u; field += 4u) {
            const u32 old = word(rt, pair + field);
            if (old != 0u) {
                call_virtual(rt, ctx, old, 0x2Cu, {old});
                put(rt, word(rt, pair_slot) + field, 0u);
                pair = word(rt, pair_slot);
            }
        }
        give(ctx, 0u);
        u32 made = 0u;
        if (source != 0u) made = call_virtual(rt, ctx, source, 0x18u, {source});
        put(rt, pair, made);
        pair = word(rt, pair_slot);
        const u32 first = word(rt, pair);
        if (first != 0u) {
            set_up_item_023(rt, ctx, object, pair_slot, 0u, first, 3u, 0x08B96E54u);
            const u32 item = word(rt, word(rt, pair_slot));
            const u32 methods = word(rt, item);
            call_pointer(rt, ctx, word(rt, methods + 0x28u), {item, methods});
            pair = word(rt, pair_slot);
        }
        give(ctx, 0u);
        u32 other = 0u;
        if (source != 0u) other = call_virtual(rt, ctx, source, 0x18u, {source});
        put(rt, pair + 4u, other);
        const u32 current = word(rt, pair_slot);
        const u32 second = word(rt, current + 4u);
        give(ctx, current);
        if (second == 0u) return;
        set_up_item_023(rt, ctx, object, pair_slot, 4u, second, 4u, 0x08B96E5Cu);
        last = word(rt, word(rt, pair_slot) + 4u);
        table = word(rt, last);
    }
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0x28u), {last});
}

// (object, owner): refreshes the field at +0x130; when bit 1 of the word at +0x100 is set and 0x0886CBE8 answers non-zero
// for it, ends in 0x08B507B8(field).
void func_088723F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 owner = argument(ctx, 1);
    const u32 field = object + 0x130u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B4E648u, {field, owner});
        const u32 enabled = bit_field(word(rt, object + 0x100u), 1u, 1u);
        give(ctx, enabled);
        if (enabled == 0u) return;
        if (call(rt, ctx, 0x0886CBE8u, {owner, field, word(rt, object + 0x104u)}) == 0u) return;
    }
    tail_call(ctx, 0x08B507B8u, {field});
}

// (object, source): takes two matrices from `source` (virtual slots 0xC and 8), stores them at +0x80 and +0xC0 and sets the
// byte at +0x74.
void func_08872834(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x90u);
    call_virtual(rt, ctx, source, 0xCu, {frame.at(0x40u), source});
    call(rt, ctx, 0x08B4E734u, {object + 0x80u, frame.at(0x40u)});
    call_virtual(rt, ctx, source, 8u, {frame.at(0u), source});
    call(rt, ctx, 0x08B4E734u, {object + 0xC0u, frame.at(0u)});
    put8(rt, object + 0x74u, 1u);
    give(ctx, 1u);
}

// (object, out, source): reads three vectors and two scalars from `source`; while the object's time (+0x24 plus +0x3C) is
// below 1, blends them from the values saved at +0x48..+0x70. Writes the result into `out`, its distance at +0x38.
void func_08872AC8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0xE0u);
    if (source == 0u) return;
    const u32 eye = frame.at(0x78u), target = frame.at(0x84u), up = frame.at(0x90u);
    call_virtual(rt, ctx, source, 0xA0u, {source, eye, source});
    call_virtual(rt, ctx, source, 0xA4u, {source, target, word(rt, source)});
    call_virtual(rt, ctx, source, 0xA8u, {source, up});
    float angle = call_float(rt, ctx, word(rt, word(rt, source) + 0xACu), {source});
    const u32 get_depth = word(rt, word(rt, source) + 0xB0u);
    give(ctx, get_depth);
    float depth = call_float(rt, ctx, get_depth, {source});
    if (angle < 1.0f) return;
    const float time = float_at(rt, object + 0x24u) + float_at(rt, object + 0x3Cu);
    if (time < 1.0f) {
        const u32 saved_eye = object + 0x48u, saved_target = object + 0x54u, saved_up = object + 0x60u;

        const u32 eye_delta = frame.at(0x54u), eye_step = frame.at(0x60u), eye_blend = frame.at(0x6Cu);
        copy_vector_023(rt, eye, eye_delta);
        call(rt, ctx, 0x08B4AA68u, {eye_delta, eye_delta, saved_eye});
        copy_vector_023(rt, eye_delta, eye_step);
        call(rt, ctx, 0x08B4A5E8u, {eye_step}, {time});
        copy_vector_023(rt, saved_eye, eye_blend);
        call(rt, ctx, 0x08B4AA34u, {eye_blend, eye_blend, eye_step});
        copy_vector_023(rt, eye_blend, eye);

        const u32 target_delta = frame.at(0x30u), target_step = frame.at(0x3Cu), target_blend = frame.at(0x48u);
        copy_vector_023(rt, target, target_delta);
        call(rt, ctx, 0x08B4AA68u, {target_delta, target_delta, saved_target});
        copy_vector_023(rt, target_delta, target_step);
        call(rt, ctx, 0x08B4A5E8u, {target_step}, {time});
        copy_vector_023(rt, saved_target, target_blend);
        call(rt, ctx, 0x08B4AA34u, {target_blend, target_blend, target_step});
        copy_vector_023(rt, target_blend, target);

        const u32 up_delta = frame.at(0xCu), up_step = frame.at(0x18u), up_blend = frame.at(0x24u);
        copy_vector_023(rt, up, up_delta);
        call(rt, ctx, 0x08B4AA68u, {up_delta, up_delta, saved_up});
        copy_vector_023(rt, up_delta, up_step);
        call(rt, ctx, 0x08B4A5E8u, {up_step}, {time});
        copy_vector_023(rt, saved_up, up_blend);
        call(rt, ctx, 0x08B4AA34u, {up_blend, up_blend, up_step});

        const float saved_depth = float_at(rt, object + 0x70u);
        const float saved_angle = float_at(rt, object + 0x6Cu);
        depth = saved_depth + psp_mul(time, depth - saved_depth);
        angle = saved_angle + psp_mul(time, angle - saved_angle);
        copy_vector_023(rt, up_blend, up);
    }
    const u32 offset = frame.at(0u);
    copy_vector_023(rt, eye, offset);
    call(rt, ctx, 0x08B4AA68u, {offset, offset, target});
    const float distance = std::sqrt(call_float(rt, ctx, 0x08B4A720u, {offset}));
    call(rt, ctx, 0x08AF4408u, {out, eye, target, up});
    call(rt, ctx, 0x08AF4458u, {out}, {angle});
    put_float(rt, out + 0x3Cu, depth);
    put_float(rt, out + 0x38u, distance);
}

// Constructor: base and the member at +0xC, a 0x170-byte state kept at +0x5C, the shared static 0x08D753AC linked at +0x60,
// three parameters of the member; ends in 0x08872548(state, member).
void func_0887347C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 member = object + 0xCu;
    const u32 guard = 0x08D75398u, shared = 0x08D753ACu;
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x0887E1E0u, {object});
        call(rt, ctx, 0x08AF464Cu, {member});
        put(rt, object, 0x08CBFA00u);
        put(rt, object + 0xCu, 0x08CBFA2Cu);
        const u32 state = call(rt, ctx, 0x08B62344u, {0x170u});
        put(rt, state, 0u);
        put(rt, state + 4u, 0u);
        call(rt, ctx, 0x0890B2F4u, {state + 8u});
        const u32 transform = state + 0x24u, empty_string = 0x08D75298u + 0xCu;
        put_float(rt, state + 0x14u, 3.0f);
        put(rt, state + 0x10u, 0u);
        put(rt, transform, 0u);
        put_float(rt, transform + 8u, 1.0f);
        put(rt, transform + 0xCu, 0u);
        const u32 flags = word(rt, transform + 0x20u);
        const u32 one = word(rt, transform + 8u), zero = word(rt, transform + 0xCu);
        put(rt, transform + 0x20u, with_bit_field(flags, 0u, 0u, 3u));
        put(rt, transform + 0x10u, one);
        put(rt, transform + 0x14u, zero);
        put_float(rt, transform + 4u, 1.0f);
        put(rt, transform + 0x18u, one);
        put(rt, transform + 0x1Cu, zero);
        const u32 options = word(rt, state + 0x100u);
        put(rt, state + 0x10Cu, empty_string);
        put(rt, state + 0x100u, with_bit_field(options, 0u, 0u, 4u));
        put(rt, state + 0x104u, empty_string);
        put(rt, state + 0x108u, empty_string);
        put8(rt, state + 0x74u, 0u);
        put(rt, state + 0x18u, 0u);
        put(rt, state + 0x20u, 0u);
        put(rt, state + 0x1Cu, 0u);
        put(rt, transform + 0x20u, word(rt, transform + 0x20u) | 4u);
        put(rt, object + 0x5Cu, state);
        const s32 built = s8_at(rt, guard);
        give(ctx, static_cast<u32>(built));
        if (built == 0 && call(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {
            put(rt, shared, 0x08CBFA60u);
            give(ctx, 0x08CBFA60u);
            call(rt, ctx, 0x08B64494u, {guard});
        }
        put(rt, object + 0x60u, shared);
        call(rt, ctx, 0x08AF4468u, {member}, {1.0f});
        call(rt, ctx, 0x08AF4470u, {member}, {200.0f});
        call(rt, ctx, 0x08AF4460u, {member}, {float_of(0x3FE1E1E2u)});
    }
    tail_call(ctx, 0x08872548u, {word(rt, object + 0x5Cu), member});
}

// (holder, mode, source): in mode 1, drops the object in `holder` (virtual slot 0x2C), makes a new one from `source` (slot
// 0x18) and sets it up; the last virtual call (slot 0x28) is a tail jump. Any other mode returns 1.
void func_088737EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 mode = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    u32 last, table;
    {
        GuestFrame frame(ctx, 0x10u);
        give(ctx, 1u);
        if (mode != 1u) return;
        const u32 old = word(rt, holder);
        give(ctx, old);
        if (old != 0u) {
            const u32 methods = word(rt, old);
            give(ctx, methods);
            call(rt, ctx, word(rt, methods + 0x2Cu), {old});
            put(rt, holder, 0u);
        }
        u32 made = 0u;
        if (source != 0u) made = call_virtual(rt, ctx, source, 0x18u, {source});
        put(rt, holder, made);
        if (made == 0u) return;
        const u32 method = word(rt, word(rt, made) + 8u);
        const u32 code = call(rt, ctx, 0x0887BD94u, {0xEu});
        call(rt, ctx, method, {made, code});
        const u32 attached = word(rt, holder);
        call_virtual(rt, ctx, attached, 0x14u, {attached, holder});
        const u32 named = word(rt, holder);
        call_virtual(rt, ctx, named, 0x18u, {named, 0x08B97450u});
        last = word(rt, holder);
        table = word(rt, last);
    }
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0x28u), {last});
}

} // namespace st_0886EBD0
} // namespace gt::game

GT_DECOMP(0x0886EBD0u, gt::game::st_0886EBD0::func_0886EBD0, gt::ReturnKind::Word);
GT_DECOMP(0x0886F0E0u, gt::game::st_0886EBD0::func_0886F0E0, gt::ReturnKind::Word);
GT_DECOMP(0x0886F5FCu, gt::game::st_0886EBD0::func_0886F5FC, gt::ReturnKind::Word);
GT_DECOMP(0x088721DCu, gt::game::st_0886EBD0::func_088721DC, gt::ReturnKind::Word);
GT_DECOMP(0x088723F4u, gt::game::st_0886EBD0::func_088723F4, gt::ReturnKind::Word);
GT_DECOMP(0x08872834u, gt::game::st_0886EBD0::func_08872834, gt::ReturnKind::Word);
GT_DECOMP(0x08872AC8u, gt::game::st_0886EBD0::func_08872AC8, gt::ReturnKind::Word);
GT_DECOMP(0x0887347Cu, gt::game::st_0886EBD0::func_0887347C, gt::ReturnKind::Word);
GT_DECOMP(0x088737ECu, gt::game::st_0886EBD0::func_088737EC, gt::ReturnKind::Word);
