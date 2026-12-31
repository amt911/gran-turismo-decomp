// Structured rewrites of functions from 0886BFC0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C9F.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC6.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/08B9.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0886BFC0 {

using namespace gt::game::structured;

} // namespace st_0886BFC0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0886BFC0;

// (self): runs the setup at member(+4)+0x88, looks up and releases the two named pieces (0x08C9F6C0 / 0x08C9F6BC),
// registers six more names through 0x0886BF44, initialises the member if needed and sets its state word +0x158 to 5.
GT_FUNCTION(0x0886BFC0u, remove_named_objects_and_set_state, Void, (Game &game, Ptr<Object_0886AF24> self)) {
    GT_FRAME(0x10u);
    func_0887D4E4(game, address_of(self->inner->f88));
    const Ptr<Object_0886E088> first = func_0886B9A4(game, pointer_cast<Object_0886B920>(self), text_08C9F6C0, text_08C9F6B4);
    if (first != 0u) remove_child_and_reset_transition(game, first);
    const Ptr<Object_0886EBD0> second = func_0886B9A4(game, pointer_cast<Object_0886B920>(self), text_08C9F6BC, text_08C9F6B4);
    if (second != 0u) reset_child_five_and_member(game, second);
    remove_objects_by_name(game, self, text_08C9F6C4);
    remove_objects_by_name(game, self, text_08C9F6C8);
    remove_objects_by_name(game, self, text_08C9F6CC);
    remove_objects_by_name(game, self, text_08C9F6D0);
    remove_objects_by_name(game, self, text_08C9F6D4);
    remove_objects_by_name(game, self, text_08C9F6D8);
    Ptr<Object_08B93A2C> member = pointer_cast<Object_08B93A2C>(self->inner);
    if (word(game, member + 0x158u) == 0u) {
        increment_held_first_counter(game, self);
        member = pointer_cast<Object_08B93A2C>(self->inner);
    }
    put(game, member + 0x158u, 5u);
}

// (object): resets the list at member(+4)+0x1F4 around the node at +0x1F8 and leaves 0x08B95120's result in v0.
GT_FUNCTION(0x0886C74Cu, clear_tree, Void, (Game &game, Ptr<Object_0886C74C> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0886C74C_base> base = self->base;
    const Ptr<Object_08B95120> block = address_of(base->block);
    const u32 node = base + 0x1F8u;
    release_string_tree(game, block, block->f8);
    block->f10 = node;
    block->f14 = 0u;
    block->fC = node;
    block->f8 = 0u;
}

// (owner): constructor of a large object (vtable 0x08CBF748 then 0x08CC6850): allocates a 0x338-byte body, builds its
// members, zeroes its arrays and lists, copies a 14-byte run, parks the body at owner+4 and returns body+0x330.
GT_FUNCTION(0x0886DB78u, func_0886DB78, Word, (Game &game, Ptr<Object_0886AF24> owner)) {
    GT_FRAME(0x20u);
    owner->method_table = methods_08CBF748;
    const Ptr<Object_08B93A2C> body = static_cast<u32>(operator_new(game, 0x338u));
    Class_08CBF758_construct(game, body);
    const Ptr<Object_0890AFC0> block = address_of(body->f60);
    body->fC = 0u;
    body->f28 = 0u;
    body->f2C = 0u;
    body->f30 = 0u;
    body->f34 = 0u;
    func_0887D080(game, address_of(body->f38));
    body->f44 = 0u;
    create_default_settings_2(game, block);
    body->f68 = 0u;
    body->f6C = 0u;
    body->f70 = 0u;
    body->f74 = 0u;
    body->f78 = 0u;
    body->f7C = 0u;
    body->f80 = 0u;
    body->f84 = 0u;
    func_0887DE44(game, address_of(body->f88), owner);
    body->fF8.method_table = methods_08CC6838;
    body->fEC = 0u;
    body->fF0 = 0u;
    body->fF4 = 0u;
    put(game, body + 0xFCu, 0u);
    body->fF8.third_block = 0u;
    put(game, body + 0x104u, 0u);
    body->fF8.second_block = 0u;
    LightMutex_create(game, body + 0x110u);
    const u32 one = bits_of(1.0f);
    put(game, body + 0x150u, 0u);
    const Ptr<Object_0886CE44_v1> node = address_of(body->f15C);
    const Ptr<u32> array = address_of(body->f184);
    body->fF8.method_table = methods_08CC6850;
    put(game, body + 0x138u, 0u);
    body->fF8.f44 = 0u;
    put(game, body + 0x144u, 0u);
    put(game, body + 0x148u, one);
    put8(game, body + 0x14Cu, 0u);
    put(game, body + 0x154u, 0u);
    put(game, body + 0x158u, 0u);
    put(game, body + 0x15Cu, 0u);
    const u32 flags = node->flags & ~7u;
    node->f8 = one;
    node->fC = 0u;
    const u32 unit = node->f8;
    const u32 zero = node->fC;
    node->flags = flags;
    node->pair_first = unit;
    node->pair_second = zero;
    node->f4 = one;
    node->second_pair_first = unit;
    node->second_pair_second = zero;
    put(game, body + 0x180u, 0u);
    for (u32 i = 0; i < 16u; ++i) array[i] = 0u;
    const Ptr<Object_0886CE44_list_b> list1 = address_of(body->list_b);
    const Ptr<Object_0886CE44_list_a> list2 = address_of(body->list_a);
    const Ptr<Object_0886CE44_list_c> list3 = address_of(body->list_c);
    const u32 node1 = body + 0x1C8u;
    const u32 node2 = body + 0x1E0u;
    const u32 node3 = body + 0x1F8u;
    list1->f14 = 0u;
    list1->tail = node1;
    list1->head = node1;
    list2->tail = node2;
    list2->head = node2;
    list1->f4 = 0u;
    list1->f8 = 0u;
    list2->f4 = 0u;
    list2->f14 = 0u;
    list2->f8 = 0u;
    list3->tail = node3;
    list3->f4 = 0u;
    list3->f14 = 0u;
    list3->f8 = 0u;
    list3->head = node3;
    body->f32C = 0u;
    gt_libc_memset(game, body + 0x20Cu, 0u, 0x100u);
    gt_libc_memset(game, address_of(body->text), 0u, 0x20u);
    const Ptr<u8> tail = address_of(body->text);
    for (u32 i = 0; i < 14u; ++i) tail[i] = table_08C9F754[i];
    for (u32 i = 0; i < 3u; ++i) {
        body->f10[i] = 0u;
        body->f1C[i] = 0u;
    }
    for (u32 i = 0; i < 2u; ++i) {
        body->f48[i] = 0u;
        body->f50[i] = 0u;
        body->f58[i] = block;
    }
    const Ptr<Object_0886DB78_result> result = address_of(body->f330);
    result->f0 = 0u;
    result->f4 = 0u;
    result->f2 = 0u;
    owner->inner = pointer_cast<Object_0886AF24_inner>(body);
    return result;
}

// (self, value): when 0x0886A9A0(self, 6) is zero, prepares member(+0x70)+0x28; 0x08874BE0 on that member with value answers
// 1, or 0 after 0x0886AA0C(self, 6) when it answers zero.
GT_FUNCTION(0x0886DF90u, set_source_or_remove_child, Void, (Game &game, Ptr<Object_0886DF90> self, u32 value)) {
    GT_FRAME(0x10u);
    if (get_child(game, pointer_cast<Object_0886A9A0>(self), 6u) == 0u)
        attach_child_by_kind(game, pointer_cast<Object_0886A9C0>(self), address_of(self->child->f28));
    const u32 answer = set_source_from_spec_3(game, address_of(self->child->f28), value);
    if (answer != 0u) {
        return;
    }
    remove_child(game, pointer_cast<Object_0886AA0C>(self), 6u);
}

// (self): destructor: vtable 0x08CBF7D8, 0x0886AA0C(self, 5), 0x0886AA0C(self, 2), calls slot 0 of the object at +0x74 with
// self[0x70], clears +0x70/+0x74, 0x0886A858(self), then tail-calls 0x08B64654(self).
GT_FUNCTION(0x0886E980u, Class_08CBF7D8_destroy_and_free, Void, (Game &game, Ptr<Object_0886E980> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CBF7D8;
        remove_child(game, pointer_cast<Object_0886AA0C>(self), 5u);
        remove_child(game, pointer_cast<Object_0886AA0C>(self), 2u);
        const Ptr<u32> object = self->shared;
        if (object != 0u) {
            call_virtual(game, object, 0u, {object, self->child});
            self->shared = 0u;
            self->child = 0u;
        }
        func_0886A858(game, pointer_cast<Object_08854CAC>(self));
    }
    operator_delete(game, self);
}

// (self): destructor: vtable 0x08CBF7D8, 0x0886AA0C(self, 5), 0x0886AA0C(self, 2), calls slot 0 of the object at +0x74 with
// self[0x70] and clears +0x70/+0x74, then tail-calls 0x0886A858(self).
GT_FUNCTION(0x0886F1F4u, func_0886F1F4, Word, (Game &game, Ptr<Object_0886E980> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CBF7D8;
        remove_child(game, pointer_cast<Object_0886AA0C>(self), 5u);
        remove_child(game, pointer_cast<Object_0886AA0C>(self), 2u);
        const Ptr<u32> object = self->shared;
        if (object != 0u) {
            call_virtual(game, object, 0u, {object, self->child});
            self->shared = 0u;
            self->child = 0u;
        }
    }
    return func_0886A858(game, pointer_cast<Object_08854CAC>(self));
}

// (self): destructor: vtable 0x08CBF7D8, 0x0886AA0C(self, 5), 0x0886AA0C(self, 2), calls slot 0 of the object at +0x74 with
// self[0x70] and clears +0x70/+0x74, then tail-calls 0x0886A858(self).
GT_FUNCTION(0x0886F268u, Class_08CBF7D8_destroy, Word, (Game &game, Ptr<Object_0886E980> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CBF7D8;
        remove_child(game, pointer_cast<Object_0886AA0C>(self), 5u);
        remove_child(game, pointer_cast<Object_0886AA0C>(self), 2u);
        const Ptr<u32> object = self->shared;
        if (object != 0u) {
            call_virtual(game, object, 0u, {object, self->child});
            self->shared = 0u;
            self->child = 0u;
        }
    }
    return func_0886A858(game, pointer_cast<Object_08854CAC>(self));
}

} // namespace gt::game

