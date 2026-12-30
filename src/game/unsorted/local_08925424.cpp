// Functions that share the helpers of this file.
#include "gt/globals/08CC5.hpp"
#include "gt/types/0891.hpp"
#include "gt/types/0892.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

u32 alloc(Game &game, u32 size) { return static_cast<u32>(operator_new(game, size)); }
// An object of two words: the table of functions and a zero.
u32 vtable_object(Game &game, u32 vtable) {
    const u32 object = alloc(game, 8u);
    put(game, object, vtable);
    put(game, object + 4u, 0u);
    return object;
}

} // namespace

// Builds the object at self: clears its fields and the two sub-objects at +0x200 and +0x220, then creates the chain of builders
// and keeps some of them at +0x250..+0x280. Gives what the last builder returns.
GT_FUNCTION(0x08925424u, construct_builder_chain, Word, (Game &game, Ptr<Object_0891FC34_3> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_0891FC34_2> sub_a = address_of(self->camera_state);
    const Ptr<Object_0891FC34_2> sub_b = address_of(self->f220);
    const u32 object_vtable = methods_08CC5E20;
    const float fifty = 50.0f;

    Class_08CC60B8_construct_2(game, pointer_cast<u32>(self));
    self->method_table = pointer_cast<Object_0891C64C_table>(methods_08CC5DC8);
    self->index = 0xFFFFFFFFu;
    self->target_vehicle = 0u;
    for (u32 i = 0u; i < 4u; ++i) self->f24C[i] = 0u;
    self->state = 0u;
    self->camera_state.f0 = 0u;
    sub_a->f4 = 0u;
    sub_a->f8 = 0u;
    self->camera_state.fC = 0u;
    self->camera_state.f14 = 0u;
    self->camera_state.f10 = 0u;
    sub_a->f18 = fifty;
    sub_a->f1C = 0u;
    self->key = 0u;
    sub_b->f0 = 0u;
    sub_b->f4 = 0u;
    sub_b->f8 = 0u;
    self->f220.fC = 0u;
    self->f220.f14 = 0u;
    self->f220.f10 = 0u;
    sub_b->f18 = fifty;
    sub_b->f1C = 0u;
    self->f1F8 = 33.0f;
    for (u32 i = 0u; i < 13u; ++i) self->slots[i].f0 = 0u;
    self->kind = 0u;

    // Chain of builders: each allocation is handed to the builder with the previous object.
    const u32 first_holder = vtable_object(game, object_vtable);
    const Ptr<Object_0891FC34> first = alloc(game, 0x14u);
    Class_08CC5E80_construct(game, first, first_holder, sub_a, self, 1u);
    const Ptr<Object_089201B4> second = alloc(game, 0x38u);
    Class_08CC5EA0_construct_2(game, second, first, self);
    const Ptr<Object_08920E78_1> third = alloc(game, 0x2E8u);
    construct_builder_chain_member(game, third, second, self, 0u);
    const Ptr<Object_08920C68> fourth = alloc(game, 0x1D4u);
    Class_08CC5EE0_construct_2(game, fourth, third, self, 0u);
    const Ptr<Object_0891FC94> fifth = alloc(game, 0x10u);
    Class_08CC5F00_construct(game, fifth, fourth, self);
    const Ptr<Object_0892020C> at_250 = alloc(game, 0x14u);
    Class_08CC5F60_construct(game, at_250, fifth, self);
    self->slots[0u].f0 = pointer_cast<Object_0891FD68_object>(at_250);

    const u32 sixth_holder = vtable_object(game, object_vtable);
    const Ptr<Object_0891FC34> sixth = alloc(game, 0x14u);
    Class_08CC5E80_construct(game, sixth, sixth_holder, sub_a, self, 7u);
    const Ptr<Object_08920BA8> seventh = alloc(game, 0xF8u);
    Class_08CC5EC0_construct_2(game, seventh, sixth, self);
    const Ptr<Object_08920E78_1> eighth = alloc(game, 0x2E8u);
    construct_builder_chain_member(game, eighth, seventh, self, 1u);
    const Ptr<Object_08920C68> ninth = alloc(game, 0x1D4u);
    Class_08CC5EE0_construct_2(game, ninth, eighth, self, 1u);
    const Ptr<Object_0891FC94> tenth = alloc(game, 0x10u);
    Class_08CC5F00_construct(game, tenth, ninth, self);
    const Ptr<Object_0892063C> at_254 = alloc(game, 0x14u);
    Class_08CC5F80_construct_2(game, at_254, tenth, self);
    self->slots[1u].f0 = pointer_cast<Object_0891FD68_object>(at_254);

    const Ptr<Object_089211A0> root = alloc(game, 0x30u);
    Class_08CC5F20_construct(game, root, 0u, self);
    const Ptr<Object_0891FC94> root_next = alloc(game, 0x10u);
    Class_08CC5F00_construct(game, root_next, root, self);
    const Ptr<Object_0891FC34> root_last = alloc(game, 0x14u);
    Class_08CC5E80_construct(game, root_last, root_next, sub_a, self, 9u);
    const Ptr<Object_0891FCD8> at_25c = alloc(game, 0x10u);
    Class_08CC5FE0_construct(game, at_25c, root_last, sub_a, self);
    self->slots[3u].f0 = pointer_cast<Object_0891FD68_object>(at_25c);

    const u32 holder_260 = vtable_object(game, object_vtable);
    const Ptr<Object_0891FC94> step_260 = alloc(game, 0x10u);
    Class_08CC5F00_construct(game, step_260, holder_260, self);
    const Ptr<Object_0891FC34> at_260 = alloc(game, 0x14u);
    Class_08CC5E80_construct(game, at_260, step_260, sub_a, self, 0x25u);
    self->slots[4u].f0 = pointer_cast<Object_0891FD68_object>(at_260);

    const u32 holder_264 = vtable_object(game, object_vtable);
    const Ptr<Object_0891FC94> step_264 = alloc(game, 0x10u);
    Class_08CC5F00_construct(game, step_264, holder_264, self);
    const Ptr<Object_0891FC34> at_264 = alloc(game, 0x14u);
    Class_08CC5E80_construct(game, at_264, step_264, sub_a, self, 0x25u);
    self->slots[5u].f0 = pointer_cast<Object_0891FD68_object>(at_264);

    const u32 holder_268 = vtable_object(game, object_vtable);
    const Ptr<Object_0891FC94> step_268 = alloc(game, 0x10u);
    Class_08CC5F00_construct(game, step_268, holder_268, self);
    const Ptr<Object_0891FC34> built_268 = alloc(game, 0x14u);
    Class_08CC5E80_construct(game, built_268, step_268, sub_a, self, 0x25u);
    const Ptr<Object_0892020C> at_268 = alloc(game, 0x14u);
    Class_08CC5F60_construct(game, at_268, built_268, self);
    self->slots[6u].f0 = pointer_cast<Object_0891FD68_object>(at_268);

    const u32 holder_26c = vtable_object(game, object_vtable);
    const Ptr<Object_0891FC34> at_26c = alloc(game, 0x14u);
    Class_08CC5E80_construct(game, at_26c, holder_26c, sub_a, self, 0x27u);
    self->slots[7u].f0 = pointer_cast<Object_0891FD68_object>(at_26c);

    const u32 holder_258 = vtable_object(game, object_vtable);
    const Ptr<Object_0891FC34> step_258 = alloc(game, 0x14u);
    Class_08CC5E80_construct(game, step_258, holder_258, sub_a, self, 7u);
    const Ptr<Object_08920E78_1> at_258 = alloc(game, 0x2E8u);
    construct_builder_chain_member(game, at_258, step_258, self, 2u);
    self->slots[2u].f0 = pointer_cast<Object_0891FD68_object>(at_258);

    const u32 holder_278 = vtable_object(game, object_vtable);
    const Ptr<Object_0891FD28> step_278 = alloc(game, 0xCu);
    Class_08CC5FA0_construct(game, step_278, holder_278, self);
    const Ptr<Object_0891FC34> at_278 = alloc(game, 0x14u);
    Class_08CC5E80_construct(game, at_278, step_278, sub_b, self, 0x27u);
    self->slots[10u].f0 = pointer_cast<Object_0891FD68_object>(at_278);

    // Object 0x08CC5E40 with its own vtable; the 0x08CC5E60 object gets no zero word.
    const u32 holder_270 = vtable_object(game, methods_08CC5E40);
    const Ptr<Object_0891FC94> step_270 = alloc(game, 0x10u);
    Class_08CC5F00_construct(game, step_270, holder_270, self);
    const Ptr<u32> at_270 = alloc(game, 8u);
    func_08925FE4(game, pointer_cast<Object_08925FE4>(at_270), step_270);
    *at_270 = methods_08CC5E60;
    self->slots[8u].f0 = pointer_cast<Object_0891FD68_object>(at_270);

    const u32 holder_280 = vtable_object(game, object_vtable);
    const Ptr<Object_08920468> step_280 = alloc(game, 0x38u);
    Class_08CC6000_construct_2(game, step_280, holder_280, self, 0u);
    const Ptr<Object_08920E78_1> at_280 = alloc(game, 0x2E8u);
    construct_builder_chain_member(game, at_280, step_280, self, 2u);
    self->slots[12u].f0 = pointer_cast<Object_0891FD68_object>(at_280);

    const u32 holder_274 = vtable_object(game, object_vtable);
    const Ptr<Object_08920468> at_274 = alloc(game, 0x38u);
    Class_08CC6000_construct_2(game, at_274, holder_274, self, 0u);
    self->slots[9u].f0 = pointer_cast<Object_0891FD68_object>(at_274);

    const u32 holder_27c = vtable_object(game, object_vtable);
    const Ptr<Object_08920468> at_27c = alloc(game, 0x38u);
    const u32 left = Class_08CC6000_construct_2(game, at_27c, holder_27c, self, 1u);
    self->slots[11u].f0 = pointer_cast<Object_0891FD68_object>(at_27c);
    return left;
}

} // namespace gt::game
