// Structured rewrites of functions from 0886EBD0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_0886EBD0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0886EBD0;

// Resets the object: when 0x0886A9A0(object, 5) answers non-zero, releases through 0x0886F884 / 0x0886AA0C; then clears the
// three parts of the member at +0x70 and two of its flag bytes.
GT_FUNCTION(0x0886EBD0u, func_0886EBD0, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    if (func_0886A9A0(game, object, 5u) != 0u) {
        func_0886F884(game);
        func_0886AA0C(game, object, 5u);
    }
    func_08873194(game, word(game, object + 0x70u), 0u, 0u);
    func_088730B0(game, word(game, object + 0x70u), 0u, 0u);
    func_08873260(game, word(game, object + 0x70u), 0u, 0u);
    const u32 member = word(game, object + 0x70u);
    put8(game, member + 0x7Cu, 0u);
    put8(game, word(game, object + 0x70u) + 0x140u, 0u);
}

// When the flag byte at object +0x140 is set, rebuilds the matrices of the member at +0xC from the data at +0x150 and +0x190.
GT_FUNCTION(0x0886F0E0u, func_0886F0E0, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x120u);
    const u32 member = object + 0xCu;
    const u32 first = frame.at(0x40u), second = frame.at(0xC0u), third = frame.at(0x80u);
    const u32 flag = u8_at(game, object + 0x140u);
    if (flag == 0u) return;
    func_08872484(game, third, object);
    func_08B4E9CC(game, third, third, object + 0x190u);
    func_08AF4604(game, second, member);
    func_08B4E9CC(game, second, second, object + 0x150u);
    func_088728B0(game, object);
    func_08B4E734(game, first, third);
    func_08AF4478(game, member, first, 1.0f);
    func_08B4E734(game, frame.at(0u), second);
    func_08AF4504(game, member, frame.at(0u));
}

// Constructor: builds the 0x1D0-byte member kept at +0x70, sets the shared static at 0x08D752F8 once (kept at +0x74) and
// ends in 0x0886AAA4(object, member).
GT_FUNCTION(0x0886F5FCu, func_0886F5FC, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    const u32 guard = 0x08D752F0u, shared = 0x08D752F8u;
    u32 attached;
    {
        Frame frame(game, 0x20u);
        func_0886AD04(game, object, a1, a2);
        put(game, object, 0x08CBF7D8u);
        const u32 member = static_cast<u32>(func_08B62344(game, 0x1D0u));
        func_0887347C(game, member);
        func_0886FC04(game, member + 0x64u);
        const u32 empty_string = 0x08D75298u + 0xCu;
        put_float(game, member + 0x84u, 1.0f);
        put(game, member + 0x90u, 0x08CD71E8u);
        put(game, member + 0x134u, empty_string);
        put(game, member + 0x130u, empty_string);
        put(game, member + 0x78u, 0u);
        put8(game, member + 0x7Cu, 0u);
        put(game, member + 0x80u, 0u);
        put8(game, member + 0x138u, 0u);
        put(game, member + 0x13Cu, 0u);
        put8(game, member + 0x140u, 0u);
        put(game, object + 0x70u, member);
        const s32 built = s8_at(game, guard);
        if (built == 0 && static_cast<u32>(func_08B6441C(game, guard)) != 0u) {
            put(game, shared, 0x08CBF810u);
            func_08B64494(game, guard);
        }
        attached = word(game, object + 0x70u);
        put(game, object + 0x74u, shared);
    }
    func_0886AAA4(game, object, attached);
}

// (object, keep, source): unless `keep` is non-zero, drops the two items of the pair at +0x5C and makes both again from
// `source` (virtual slot 0x18), setting each one up; the last virtual call (slot 0x28) is a tail jump.
GT_FUNCTION(0x088721DCu, func_088721DC, Void, (Game &game, u32 object, u32 keep, u32 source)) {
    u32 last, table;
    {
        Frame frame(game, 0x20u);
        if (keep != 0u) return;
        const u32 pair_slot = object + 0x5Cu;
        u32 pair = word(game, pair_slot);
        for (u32 field = 0u; field <= 4u; field += 4u) {
            const u32 old = word(game, pair + field);
            if (old != 0u) {
                call_virtual(game, old, 0x2Cu, {old});
                put(game, word(game, pair_slot) + field, 0u);
                pair = word(game, pair_slot);
            }
        }
        u32 made = 0u;
        if (source != 0u) made = call_virtual(game, source, 0x18u, {source}).v0;
        put(game, pair, made);
        pair = word(game, pair_slot);
        const u32 first = word(game, pair);
        if (first != 0u) {
            set_up_item_023(game.rt, game.ctx, object, pair_slot, 0u, first, 3u, 0x08B96E54u);
            const u32 item = word(game, word(game, pair_slot));
            const u32 methods = word(game, item);
            call_pointer(game, word(game, methods + 0x28u), {item, methods});
            pair = word(game, pair_slot);
        }
        u32 other = 0u;
        if (source != 0u) other = call_virtual(game, source, 0x18u, {source}).v0;
        put(game, pair + 4u, other);
        const u32 current = word(game, pair_slot);
        const u32 second = word(game, current + 4u);
        if (second == 0u) return;
        set_up_item_023(game.rt, game.ctx, object, pair_slot, 4u, second, 4u, 0x08B96E5Cu);
        last = word(game, word(game, pair_slot) + 4u);
        table = word(game, last);
    }
    call_address(game, word(game, table + 0x28u), {last});
}

// (object, owner): refreshes the field at +0x130; when bit 1 of the word at +0x100 is set and 0x0886CBE8 answers non-zero
// for it, ends in 0x08B507B8(field).
GT_FUNCTION(0x088723F4u, func_088723F4, Void, (Game &game, u32 object, u32 owner)) {
    const u32 field = object + 0x130u;
    {
        Frame frame(game, 0x10u);
        func_08B4E648(game, field);
        const u32 enabled = bit_field(word(game, object + 0x100u), 1u, 1u);
        if (enabled == 0u) return;
        if (func_0886CBE8(game, owner, field, word(game, object + 0x104u)) == 0u) return;
    }
    func_08B507B8(game, field);
}

// (object, source): takes two matrices from `source` (virtual slots 0xC and 8), stores them at +0x80 and +0xC0 and sets the
// byte at +0x74.
GT_FUNCTION(0x08872834u, func_08872834, Void, (Game &game, u32 object, u32 source)) {
    Frame frame(game, 0x90u);
    call_virtual(game, source, 0xCu, {frame.at(0x40u), source});
    func_08B4E734(game, object + 0x80u, frame.at(0x40u));
    call_virtual(game, source, 8u, {frame.at(0u), source});
    func_08B4E734(game, object + 0xC0u, frame.at(0u));
    put8(game, object + 0x74u, 1u);
}

// (object, out, source): reads three vectors and two scalars from `source`; while the object's time (+0x24 plus +0x3C) is
// below 1, blends them from the values saved at +0x48..+0x70. Writes the result into `out`, its distance at +0x38.
GT_FUNCTION(0x08872AC8u, func_08872AC8, Void, (Game &game, u32 object, u32 out, u32 source)) {
    Frame frame(game, 0xE0u);
    if (source == 0u) return;
    const u32 eye = frame.at(0x78u), target = frame.at(0x84u), up = frame.at(0x90u);
    call_virtual(game, source, 0xA0u, {source, eye, source});
    call_virtual(game, source, 0xA4u, {source, target, word(game, source)});
    call_virtual(game, source, 0xA8u, {source, up});
    float angle = call_address(game, word(game, word(game, source) + 0xACu), {source}).f0;
    const u32 get_depth = word(game, word(game, source) + 0xB0u);
    low_word_before(game, get_depth);
    float depth = call_address(game, get_depth, {source}).f0;
    if (angle < 1.0f) return;
    const float time = float_at(game, object + 0x24u) + float_at(game, object + 0x3Cu);
    if (time < 1.0f) {
        const u32 saved_eye = object + 0x48u, saved_target = object + 0x54u, saved_up = object + 0x60u;

        const u32 eye_delta = frame.at(0x54u), eye_step = frame.at(0x60u), eye_blend = frame.at(0x6Cu);
        copy_vector_023(game, eye, eye_delta);
        func_08B4AA68(game, eye_delta, eye_delta, saved_eye);
        copy_vector_023(game, eye_delta, eye_step);
        func_08B4A5E8(game, eye_step, time);
        copy_vector_023(game, saved_eye, eye_blend);
        func_08B4AA34(game, eye_blend, eye_blend, eye_step);
        copy_vector_023(game, eye_blend, eye);

        const u32 target_delta = frame.at(0x30u), target_step = frame.at(0x3Cu), target_blend = frame.at(0x48u);
        copy_vector_023(game, target, target_delta);
        func_08B4AA68(game, target_delta, target_delta, saved_target);
        copy_vector_023(game, target_delta, target_step);
        func_08B4A5E8(game, target_step, time);
        copy_vector_023(game, saved_target, target_blend);
        func_08B4AA34(game, target_blend, target_blend, target_step);
        copy_vector_023(game, target_blend, target);

        const u32 up_delta = frame.at(0xCu), up_step = frame.at(0x18u), up_blend = frame.at(0x24u);
        copy_vector_023(game, up, up_delta);
        func_08B4AA68(game, up_delta, up_delta, saved_up);
        copy_vector_023(game, up_delta, up_step);
        func_08B4A5E8(game, up_step, time);
        copy_vector_023(game, saved_up, up_blend);
        func_08B4AA34(game, up_blend, up_blend, up_step);

        const float saved_depth = float_at(game, object + 0x70u);
        const float saved_angle = float_at(game, object + 0x6Cu);
        depth = saved_depth + psp_mul(time, depth - saved_depth);
        angle = saved_angle + psp_mul(time, angle - saved_angle);
        copy_vector_023(game, up_blend, up);
    }
    const u32 offset = frame.at(0u);
    copy_vector_023(game, eye, offset);
    func_08B4AA68(game, offset, offset, target);
    const float distance = std::sqrt(func_08B4A720(game, offset));
    func_08AF4408(game, out, eye, target, up);
    func_08AF4458(game, out, angle);
    put_float(game, out + 0x3Cu, depth);
    put_float(game, out + 0x38u, distance);
}

// Constructor: base and the member at +0xC, a 0x170-byte state kept at +0x5C, the shared static 0x08D753AC linked at +0x60,
// three parameters of the member; ends in 0x08872548(state, member).
GT_FUNCTION(0x0887347Cu, func_0887347C, Void, (Game &game, u32 object)) {
    const u32 member = object + 0xCu;
    const u32 guard = 0x08D75398u, shared = 0x08D753ACu;
    {
        Frame frame(game, 0x20u);
        func_0887E1E0(game, object);
        func_08AF464C(game, member);
        put(game, object, 0x08CBFA00u);
        put(game, object + 0xCu, 0x08CBFA2Cu);
        const u32 state = static_cast<u32>(func_08B62344(game, 0x170u));
        put(game, state, 0u);
        put(game, state + 4u, 0u);
        func_0890B2F4(game, state + 8u);
        const u32 transform = state + 0x24u, empty_string = 0x08D75298u + 0xCu;
        put_float(game, state + 0x14u, 3.0f);
        put(game, state + 0x10u, 0u);
        put(game, transform, 0u);
        put_float(game, transform + 8u, 1.0f);
        put(game, transform + 0xCu, 0u);
        const u32 flags = word(game, transform + 0x20u);
        const u32 one = word(game, transform + 8u), zero = word(game, transform + 0xCu);
        put(game, transform + 0x20u, with_bit_field(flags, 0u, 0u, 3u));
        put(game, transform + 0x10u, one);
        put(game, transform + 0x14u, zero);
        put_float(game, transform + 4u, 1.0f);
        put(game, transform + 0x18u, one);
        put(game, transform + 0x1Cu, zero);
        const u32 options = word(game, state + 0x100u);
        put(game, state + 0x10Cu, empty_string);
        put(game, state + 0x100u, with_bit_field(options, 0u, 0u, 4u));
        put(game, state + 0x104u, empty_string);
        put(game, state + 0x108u, empty_string);
        put8(game, state + 0x74u, 0u);
        put(game, state + 0x18u, 0u);
        put(game, state + 0x20u, 0u);
        put(game, state + 0x1Cu, 0u);
        put(game, transform + 0x20u, word(game, transform + 0x20u) | 4u);
        put(game, object + 0x5Cu, state);
        const s32 built = s8_at(game, guard);
        if (built == 0 && static_cast<u32>(func_08B6441C(game, guard)) != 0u) {
            put(game, shared, 0x08CBFA60u);
            func_08B64494(game, guard);
        }
        put(game, object + 0x60u, shared);
        func_08AF4468(game, member, 1.0f);
        func_08AF4470(game, member, 200.0f);
        func_08AF4460(game, member, float_of(0x3FE1E1E2u));
    }
    func_08872548(game, word(game, object + 0x5Cu), member);
}

// (holder, mode, source): in mode 1, drops the object in `holder` (virtual slot 0x2C), makes a new one from `source` (slot
// 0x18) and sets it up; the last virtual call (slot 0x28) is a tail jump. Any other mode returns 1.
GT_FUNCTION(0x088737ECu, func_088737EC, Word, (Game &game, u32 holder, u32 mode, u32 source)) {
    u32 result = 0u;
    u32 last, table;
    {
        Frame frame(game, 0x10u);
        if (mode != 1u) return 1u;
        const u32 old = word(game, holder);
        result = old;
        if (old != 0u) {
            const u32 methods = word(game, old);
            low_word_before(game, methods);
            result = call_address(game, word(game, methods + 0x2Cu), {old}).v0;
            put(game, holder, 0u);
        }
        u32 made = 0u;
        if (source != 0u) made = (result = call_virtual(game, source, 0x18u, {source}).v0);
        put(game, holder, made);
        if (made == 0u) return result;
        const u32 method = word(game, word(game, made) + 8u);
        const u32 code = func_0887BD94(game, 0xEu);
        call_address(game, method, {made, code});
        const u32 attached = word(game, holder);
        call_virtual(game, attached, 0x14u, {attached, holder});
        const u32 named = word(game, holder);
        call_virtual(game, named, 0x18u, {named, 0x08B97450u});
        last = word(game, holder);
        table = word(game, last);
    }
    low_word_before(game, table);
    return call_address(game, word(game, table + 0x28u), {last}).v0;
}

} // namespace gt::game
