// Structured rewrites of functions from 0886EBD0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/shared.hpp"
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
    const u32 x = word(rt, from);
    const u32 y = word(rt, from + 4u);
    const u32 z = word(rt, from + 8u);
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
GT_FUNCTION(0x0886EBD0u, reset_child_five_and_member, Void, (Game &game, Ptr<Object_0886EBD0> object)) {
    GT_FRAME(0x10u);
    if (get_child(game, pointer_cast<Object_0886A9A0>(object), 5u) != 0u) {
        func_0886F884(game);
        remove_child(game, pointer_cast<Object_0886AA0C>(object), 5u);
    }
    set_enabled_and_path(game, object->child, 0u, 0u);
    set_flag_and_text_2(game, object->child, 0u, 0u);
    set_item_flag_and_name(game, object->child, 0u, 0u);
    const Ptr<Object_08872150> member = object->child;
    member->f7C = 0u;
    object->child->f140 = 0u;
}

// When the flag byte at object +0x140 is set, rebuilds the matrices of the member at +0xC from the data at +0x150 and +0x190.
GT_FUNCTION(0x0886F0E0u, rebuild_camera_matrices, Void, (Game &game, Ptr<Object_0886F0E0> object)) {
    GT_FRAME(0x120u);
    GT_LOCAL(Object_08AF4504_1, local_0, 0u);
    const Ptr<Object_08872834_1> member = address_of(object->view_matrix);
    const u32 first = frame.at(0x40u);
    const u32 second = frame.at(0xC0u);
    const u32 third = frame.at(0x80u);
    const u32 flag = object->f140;
    if (flag == 0u) return;
    Class_08CBFA00_build_view_matrix(game, third, object);
    func_08B4E9CC(game, third, third, object + 0x190u);
    build_perspective_from_parameters(game, second, member);
    func_08B4E9CC(game, second, second, object + 0x150u);
    func_088728B0(game, object);
    copy_matrix4_vfpu(game, first, third);
    set_look_at_pulled_back(game, pointer_cast<Object_08872548_1>(member), first, 1.0f);
    copy_matrix4_vfpu(game, address_of(local_0), second);
    get_perspective_parameters(game, member, &local_0);
}

// Constructor: builds the 0x1D0-byte member kept at +0x70, sets the shared static at 0x08D752F8 once (kept at +0x74) and
// ends in 0x0886AAA4(object, member).
GT_FUNCTION(0x0886F5FCu, construct_first_child, Void, (Game &game, Ptr<Object_0886E980> object, Ptr<u8> name, Ptr<Object_0886AF24> index)) {
    const Ptr<s8> guard = pointer_cast<s8>(&g_08D752F0);
    const Ptr<u32> shared = &g_08D752F8;
    u32 attached;
    {
        GT_FRAME(0x20u);
        Class_08CBF710_construct_2(game, pointer_cast<Object_08854CAC>(object), name, index);
        object->method_table = methods_08CBF7D8;
        const Ptr<Object_08872150> member = static_cast<u32>(operator_new(game, 0x1D0u));
        func_0887347C(game, member);
        Class_08CBF868_construct_2(game, member + 0x64u);
        const u32 empty_string = table_shared_text;
        member->f84 = 1.0f;
        member->method_table = methods_08CD71E8;
        member->second_string = empty_string;
        member->first_string = empty_string;
        member->f78 = 0u;
        member->f7C = 0u;
        member->f80 = 0.0f;
        member->f138 = 0u;
        member->f13C = 0u;
        member->f140 = 0u;
        object->child = member;
        const s32 built = *guard;
        if (built == 0 && static_cast<u32>(cxa_guard_acquire(game, guard)) != 0u) {
            *shared = methods_08CBF810;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
        }
        attached = object->child;
        object->shared = shared;
    }
    attach_child_by_kind(game, pointer_cast<Object_0886A9C0>(object), pointer_cast<Object_0886AAA4_1>(Ptr<Object_08872150>(attached)));
}

// (object, keep, source): unless `keep` is non-zero, drops the two items of the pair at +0x5C and makes both again from
// `source` (virtual slot 0x18), setting each one up; the last virtual call (slot 0x28) is a tail jump.
GT_FUNCTION(0x088721DCu, Class_08CBFA00_rebuild_item_pair, Void, (Game &game, Ptr<Object_08872150> object, u32 keep, u32 source)) {
    u32 last;
    u32 table;
    {
        GT_FRAME(0x20u);
        if (keep != 0u) return;
        const Ptr<Object_088721DC_pair_slot> pair_slot = address_of(object->pair_slot);
        Ptr<Object_08872548> pair = pair_slot->pair;
        for (u32 field = 0u; field <= 4u; field += 4u) {
            const u32 old = word(game, pair + field);
            if (old != 0u) {
                call_virtual(game, old, 0x2Cu, {old});
                put(game, pair_slot->pair + field, 0u);
                pair = pair_slot->pair;
            }
        }
        Ptr<Object_088721DC_first> made = 0u;
        if (source != 0u) made = call_virtual(game, source, 0x18u, {source}).v0;
        pair->f0 = made;
        pair = pair_slot->pair;
        const Ptr<Object_088721DC_first> first = pair->f0;
        if (first != 0u) {
            set_up_item_023(game.rt, game.ctx, object, pair_slot, 0u, first, 3u, 0x08B96E54u);
            const Ptr<Object_088721DC_first> item = pair_slot->pair->f0;
            const Ptr<Object_088721DC_methods> methods = item->method_table;
            call_pointer(game, methods->callback, {item, methods});
            pair = pair_slot->pair;
        }
        Ptr<Object_088721DC_last> other = 0u;
        if (source != 0u) other = call_virtual(game, source, 0x18u, {source}).v0;
        pair->last = other;
        const Ptr<Object_08872548> current = pair_slot->pair;
        const Ptr<Object_088721DC_last> second = current->last;
        if (second == 0u) return;
        set_up_item_023(game.rt, game.ctx, object, pair_slot, 4u, second, 4u, 0x08B96E5Cu);
        last = pair_slot->pair->last;
        table = Ptr<Object_088721DC_last>(last)->f0;
    }
    call_address(game, Ptr<Object_088721DC_table>(table)->f28, {last});
}

// (object, owner): refreshes the field at +0x130; when bit 1 of the word at +0x100 is set and 0x0886CBE8 answers non-zero
// for it, ends in 0x08B507B8(field).
GT_FUNCTION(0x088723F4u, refresh_matrix_from_path, Void, (Game &game, Ptr<Object_088723F4> object, Ptr<Object_0886AF24> owner)) {
    const Ptr<Object_0886CBE8_1> field = address_of(object->f130);
    {
        GT_FRAME(0x10u);
        func_08B4E648(game, field);
        const u32 enabled = bit_field(object->enabled, 1u, 1u);
        if (enabled == 0u) return;
        if (invoke_method_by_dotted_path(game, owner, field, object->f104) == 0u) return;
    }
    func_08B507B8(game, field);
}

// (object, source): takes two matrices from `source` (virtual slots 0xC and 8), stores them at +0x80 and +0xC0 and sets the
// byte at +0x74.
GT_FUNCTION(0x08872834u, copy_two_matrices, Void, (Game &game, Ptr<Object_08872834> object, Ptr<Object_08872834_1> source)) {
    GT_FRAME(0x90u);
    call_virtual(game, source, 0xCu, {frame.at(0x40u), source});
    copy_matrix4_vfpu(game, object + 0x80u, frame.at(0x40u));
    call_virtual(game, source, 8u, {frame.at(0u), source});
    copy_matrix4_vfpu(game, object + 0xC0u, frame.at(0u));
    object->f74 = 1u;
}

// (object, out, source): reads three vectors and two scalars from `source`; while the object's time (+0x24 plus +0x3C) is
// below 1, blends them from the values saved at +0x48..+0x70. Writes the result into `out`, its distance at +0x38.
GT_FUNCTION(0x08872AC8u, blend_look_at_view, Void, (Game &game, Ptr<Object_08872054> object, Ptr<Object_08872548_1> out, Ptr<Object_08872AC8_2> source)) {
    GT_FRAME(0xE0u);
    if (source == 0u) return;
    const u32 eye = frame.at(0x78u);
    GT_LOCAL(float, target, 0x84u);
    GT_LOCAL(Object_08AF43EC_1, up, 0x90u);
    call_virtual(game, source, 0xA0u, {source, eye, source});
    call_virtual(game, source, 0xA4u, {source, address_of(target), source->f0});
    call_virtual(game, source, 0xA8u, {source, address_of(up)});
    float angle = call_pointer(game, source->f0->fAC, {source}).f0;
    const u32 get_depth = source->f0->fB0;
    low_word_before(game, get_depth);
    float depth = call_pointer(game, get_depth, {source}).f0;
    if (angle < 1.0f) return;
    const float time = object->easing.f0 + object->easing.current_value;
    if (time < 1.0f) {
        const Ptr<float> saved_eye = address_of(object->eye);
        const Ptr<float> saved_target = address_of(object->target);
        const Ptr<float> saved_up = address_of(object->up);

        GT_LOCAL(float, eye_delta, 0x54u);
        GT_LOCAL(float, eye_step, 0x60u);
        GT_LOCAL(float, eye_blend, 0x6Cu);
        copy_vector_023(game, eye, address_of(eye_delta));
        subtract_vector3(game, &eye_delta, &eye_delta, saved_eye);
        copy_vector_023(game, address_of(eye_delta), address_of(eye_step));
        scale_vector3(game, &eye_step, time);
        copy_vector_023(game, saved_eye, address_of(eye_blend));
        add_vector3(game, &eye_blend, &eye_blend, &eye_step);
        copy_vector_023(game, address_of(eye_blend), eye);

        GT_LOCAL(float, target_delta, 0x30u);
        GT_LOCAL(float, target_step, 0x3Cu);
        GT_LOCAL(float, target_blend, 0x48u);
        copy_vector_023(game, address_of(target), address_of(target_delta));
        subtract_vector3(game, &target_delta, &target_delta, saved_target);
        copy_vector_023(game, address_of(target_delta), address_of(target_step));
        scale_vector3(game, &target_step, time);
        copy_vector_023(game, saved_target, address_of(target_blend));
        add_vector3(game, &target_blend, &target_blend, &target_step);
        copy_vector_023(game, address_of(target_blend), address_of(target));

        GT_LOCAL(float, up_delta, 0xCu);
        GT_LOCAL(float, up_step, 0x18u);
        GT_LOCAL(float, up_blend, 0x24u);
        copy_vector_023(game, address_of(up), address_of(up_delta));
        subtract_vector3(game, &up_delta, &up_delta, saved_up);
        copy_vector_023(game, address_of(up_delta), address_of(up_step));
        scale_vector3(game, &up_step, time);
        copy_vector_023(game, saved_up, address_of(up_blend));
        add_vector3(game, &up_blend, &up_blend, &up_step);

        const float saved_depth = object->depth;
        const float saved_angle = object->angle;
        depth = saved_depth + psp_mul(time, depth - saved_depth);
        angle = saved_angle + psp_mul(time, angle - saved_angle);
        copy_vector_023(game, address_of(up_blend), address_of(up));
    }
    GT_LOCAL(Vector3, offset, 0u);
    copy_vector_023(game, eye, address_of(offset));
    subtract_vector3(game, &offset.x, &offset.x, &target);
    const float distance = std::sqrt(get_squared_length_vector3(game, &offset));
    set_look_at_vectors(game, out, eye, pointer_cast<Object_08AF43D0_1>(&target), &up);
    func_08AF4458(game, pointer_cast<Object_08AF4458>(out), angle);
    out->depth = depth;
    out->distance = distance;
}

// Constructor: base and the member at +0xC, a 0x170-byte state kept at +0x5C, the shared static 0x08D753AC linked at +0x60,
// three parameters of the member; ends in 0x08872548(state, member).
GT_FUNCTION(0x0887347Cu, func_0887347C, Void, (Game &game, Ptr<Object_08872150> object)) {
    const Ptr<Object_08872548_1> member = address_of(object->vectors);
    const Ptr<s8> guard = &g_table_flag_is_ready;
    const Ptr<u32> shared = &g_shared_methods_table;
    {
        GT_FRAME(0x20u);
        func_0887E1E0(game, pointer_cast<Object_0887E1B0>(object));
        Class_08CD72C0_construct(game, member);
        object->position.x = float_of(methods_08CBFA00);
        object->vectors.method_table = pointer_cast<Object_08872548_table>(methods_08CBFA2C);
        const Ptr<Object_08872548> state = static_cast<u32>(operator_new(game, 0x170u));
        state->f0 = 0u;
        state->last = 0u;
        create_default_settings_2(game, address_of(state->settings));
        const Ptr<Object_088725E4_packet> transform = address_of(state->packet);
        const u32 empty_string = table_shared_text;
        state->f14 = 3.0f;
        state->f10 = 0u;
        transform->f0 = 0u;
        transform->f8 = 1.0f;
        transform->fC = 0u;
        const u32 flags = transform->flags;
        const u32 one = bits(transform->f8);
        const u32 zero = transform->fC;
        transform->flags = with_bit_field(flags, 0u, 0u, 3u);
        bits(transform->first_x) = one;
        bits(transform->first_y) = zero;
        transform->f4 = 1.0f;
        bits(transform->second_x) = one;
        bits(transform->second_y) = zero;
        const u32 options = state->options;
        put(game, state + 0x10Cu, empty_string);
        state->options = with_bit_field(options, 0u, 0u, 4u);
        state->name.string_data = empty_string;
        put(game, state + 0x108u, empty_string);
        state->f74 = 0u;
        state->f18 = 0u;
        state->f20 = 0u;
        state->f1C = 0u;
        transform->flags |= 4u;
        object->pair_slot.pair = state;
        const s32 built = *guard;
        if (built == 0 && static_cast<u32>(cxa_guard_acquire(game, guard)) != 0u) {
            *shared = methods_08CBFA60;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
        }
        object->pair_slot.vtable = shared;
        func_08AF4468(game, pointer_cast<Object_08AF4468>(member), 1.0f);
        func_08AF4470(game, pointer_cast<Object_08AF4470>(member), 200.0f);
        func_08AF4460(game, member, float_of(0x3FE1E1E2u));
    }
    copy_state_from_source(game, object->pair_slot.pair, member);
}

// (holder, mode, source): in mode 1, drops the object in `holder` (virtual slot 0x2C), makes a new one from `source` (slot
// 0x18) and sets it up; the last virtual call (slot 0x28) is a tail jump. Any other mode returns 1.
GT_FUNCTION(0x088737ECu, replace_held_object, Word, (Game &game, Ptr<Object_088737EC> holder, u32 mode, u32 source)) {
    u32 last;
    u32 table;
    {
        GT_FRAME(0x10u);
        if (mode != 1u) return 1u;
        const Ptr<Object_088737EC_result> old = holder->held_object;
        Ptr<Object_088737EC_result> result = old;
        if (old != 0u) {
            const Ptr<Object_088737EC_methods> methods = old->method_table;
            low_word_before(game, methods);
            result = call_address(game, methods->method_pointer, {old}).v0;
            holder->held_object = 0u;
        }
        Ptr<Object_088737EC_result> made = 0u;
        if (source != 0u) made = (result = call_virtual(game, source, 0x18u, {source}).v0);
        holder->held_object = made;
        if (made == 0u) return result;
        const u32 method = made->method_table->f8;
        const u32 code = get_offset_table_value(game, 0xEu);
        call_address(game, method, {made, code});
        const Ptr<Object_088737EC_result> attached = holder->held_object;
        call_virtual(game, attached, 0x14u, {attached, holder});
        const Ptr<Object_088737EC_result> named = holder->held_object;
        call_virtual(game, named, 0x18u, {named, 0x08B97450u});
        last = holder->held_object;
        table = Ptr<Object_088737EC_result>(last)->method_table;
    }
    low_word_before(game, table);
    return call_address(game, Ptr<Object_088737EC_methods>(table)->f28, {last}).v0;
}

} // namespace gt::game
