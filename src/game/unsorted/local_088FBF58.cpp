// Functions that share the helpers of this file.
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC4.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/08BC.hpp"
#include "gt/types/08C3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 atomic_add(Game &game, u32 address, u32 delta) {
    const u32 old = word(game, address);
    put(game, address, old + delta);
    return old;
}

} // namespace

// Takes the next pool slot's shared pointer into the ring of the member at +0x10, then continues.
GT_FUNCTION(0x088FBF58u, Class_08CC4280_store_slot_and_update_item, Void, (Game &game, Ptr<Object_088FBC04> self, Ptr<Object_088FBC98_1> argument_value, Ptr<Object_088FBC98_2> extra)) {
    {
        GT_FRAME(0x30u);
        const Ptr<Object_088FBE28_slots> pool = address_of(self->slots);
        const u32 index = func_08B1BE48(game, argument_value->f10);
        const Ptr<Object_088FBE28_slot> source = pool->source_slot;
        const Ptr<Object_088FBE28_slot> slot = address_of(pool->slot_array[index]);
        const u32 value = source->f0;
        const Ptr<Object_088FBF58_held> held = slot->target.held;
        slot->f0 = value;
        const Ptr<Object_088FBF58_held> incoming = source->target.held;
        if (incoming != held) {
            const Ptr<Object_088FBF58_target> target = address_of(slot->target);
            if (incoming != 0u) atomic_add(game, incoming + 4u, 1u);
            const Ptr<Object_088FBF58_held> old = target->held;
            if (old != 0u && atomic_add(game, old + 4u, 0xFFFFFFFFu) == 1u) {
                call_pointer(game, old->method_table->f8, {old});
                if (atomic_add(game, old + 8u, 0xFFFFFFFFu) == 1u) call_pointer(game, old->method_table->fC, {old});
            }
            target->held = incoming;
        }
        pool->source_slot = slot;
    }
    update_current_item_for_object(game, pointer_cast<Object_088FBC1C>(self), argument_value, extra);
}

// Releases what it holds, sets the method tables of its bases and frees the object.
GT_FUNCTION(0x08BC1058u, Class_08CC4280_destroy_and_delete, Void, (Game &game, Ptr<Object_088F200C> self)) {
    {
        GT_FRAME(0x20u);
        const u32 begin = self + 0x10u;
        u32 cursor = self + 0x28u;
        self->method_table = methods_08CC4280;
        self->second_method_table = methods_08CC42D0;
        self->third_method_table = methods_08CC42E4;
        if (begin != 0u) {
            while (cursor != begin) {
                cursor -= 8u;
                const Ptr<Object_08BC1048_block> block = Ptr<Object_08BC1048_cursor>(cursor)->f4;
                if (block == 0u) continue;
                if (atomic_add(game, block + 4u, 0xFFFFFFFFu) != 1u) continue;
                call_pointer(game, block->method_table->f8, {block});
                if (atomic_add(game, block + 8u, 0xFFFFFFFFu) != 1u) continue;
                call_pointer(game, block->method_table->fC, {block});
            }
        }
        self->third_method_table = methods_08CBF560;
        self->second_method_table = methods_08CBF548;
        self->method_table = methods_08CBF518;
    }
    operator_delete(game, self);
}

// The entries of its other bases: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08BC1048u, Class_08CC42E4_destroy, Void, (Game &game, u32 part)) {
    Class_08CC4280_destroy_and_delete(game, part - 0xCu);
}

GT_FUNCTION(0x08BC1050u, Class_08CC42D0_destroy_and_delete, Void, (Game &game, u32 part)) {
    Class_08CC4280_destroy_and_delete(game, part - 0x8u);
}

// Releases what it holds, sets the method tables of its bases.
GT_FUNCTION(0x08BC23F8u, Class_08CC4280_destroy, Word, (Game &game, Ptr<Object_088F200C> self)) {
    GT_FRAME(0x20u);
    const u32 begin = self + 0x10u;
    u32 cursor = self + 0x28u;
    self->method_table = methods_08CC4280;
    self->second_method_table = methods_08CC42D0;
    self->third_method_table = methods_08CC42E4;
    if (begin != 0u) {
        while (cursor != begin) {
            cursor -= 8u;
            const Ptr<Object_08BC23E8_block> block = Ptr<Object_08BC1048_cursor>(cursor)->f4;
            if (block == 0u) continue;
            if (atomic_add(game, block + 4u, 0xFFFFFFFFu) != 1u) continue;
            call_pointer(game, block->f0->f8, {block});
            if (atomic_add(game, block + 8u, 0xFFFFFFFFu) != 1u) continue;
            call_pointer(game, block->f0->fC, {block});
        }
    }
    self->method_table = methods_08CBF518;
    self->third_method_table = methods_08CBF560;
    self->second_method_table = methods_08CBF548;
    return methods_08CBF548;
}

// The entries of its other bases: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08BC23E8u, Class_08CC42E4_destroy_2, Word, (Game &game, u32 part)) {
    return Class_08CC4280_destroy(game, part - 0xCu);
}

GT_FUNCTION(0x08BC23F0u, Class_08CC42D0_destroy, Word, (Game &game, u32 part)) {
    return Class_08CC4280_destroy(game, part - 0x8u);
}

// Destroys an object: releases its twelve-slot pointer array, deletes both child lists and frees it.
GT_FUNCTION(0x08C3F200u, Class_08CD7018_destroy, Void, (Game &game, Ptr<u32>, Ptr<Object_08C3F200_1> self)) {
    {
        GT_FRAME(0x20u);
        if (self == 0u) return;
        const u32 begin = self + 0x18u;
        u32 cursor = self + 0x298u;
        if (begin != 0u) {
            while (cursor != begin) {
                cursor -= 0x14u;
                const Ptr<Object_08C3F200_block> block = Ptr<Object_08C3F200_cursor>(cursor)->f4;
                if (block == 0u) continue;
                if (atomic_add(game, block + 4u, 0xFFFFFFFFu) != 1u) continue;
                call_pointer(game, block->method_table->f8, {block});
                if (atomic_add(game, block + 8u, 0xFFFFFFFFu) != 1u) continue;
                call_pointer(game, block->method_table->fC, {block});
            }
        }
        Ptr<Object_08C3F200_next> root = self->root;
        const u32 spare = self->spare;
        self->f14 = 0u;
        self->f10 = spare;
        self->fC = root;
        if (root != 0u) {
            Ptr<Object_08C3F200_next> node = root->node;
            if (node != 0u) {
                do {
                    const Ptr<Object_08C3F200_next> next = node->node;
                    gt_libc_free(game, node);
                    node = next;
                } while (node != 0u);
                root = self->root;
            }
            if (root != 0u) {
                node = root;
                do {
                    const Ptr<Object_08C3F200_next> next = node->next;
                    gt_libc_free(game, node);
                    node = next;
                } while (node != 0u);
            }
        }
    }
    operator_delete(game, self);
}

} // namespace gt::game
