// Structured rewrites of functions from 0887D364 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CC0.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Tail-calls the virtual method at slot 0x24 of the child stored at this+0x50, with the child as its argument; returns when there is no child.
GT_FUNCTION(0x0887D364u, forward_to_child_alternate, Void, (Game &game, Ptr<Object_0887D364> self, u32 a1)) {
    const Ptr<Object_0887D364_child> child = self->child;
    if (child == 0u) return;
    const u32 method = child->f0->f24;
    call_address(game, method, {child, a1});
}

// Sets the vtable 0x08CC1020 at object, releases the handle at object+0x74 through its first vtable method with (handle, object+0x70) and clears
// both, then tail-calls 0x0886A858(object).
GT_FUNCTION(0x0887E430u, Class_08CC1020_destroy, Word, (Game &game, Ptr<Object_0887E218> object)) {
    {
        GT_FRAME(0x10u);
        Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        object->method_table = methods_08CC1020;
        const Ptr<Object_0887E430_handle> handle = object->handle;
        if (handle != 0u) {
            const Ptr<u32> vtable = handle->method_table;
            call_pointer(game, *vtable, {handle, object->f70});
            object->handle = 0u;
            object->f70 = 0u;
        }
    }
    return func_0886A858(game, pointer_cast<Object_08854CAC>(object));
}

// Sets the vtable 0x08CC0FE8 at object, releases the handle at object+0x74 through its first vtable method with (handle, object+0x70) and clears
// both, then tail-calls 0x0886A858(object).
GT_FUNCTION(0x0887E630u, Class_08CC0FE8_destroy, Word, (Game &game, Ptr<Object_0887E1F8> object)) {
    {
        GT_FRAME(0x10u);
        Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        object->method_table = methods_08CC0FE8;
        const Ptr<Object_0887E630_handle> handle = object->handle;
        if (handle != 0u) {
            const Ptr<u32> vtable = handle->method_table;
            call_pointer(game, *vtable, {handle, object->f70});
            object->handle = 0u;
            object->f70 = 0u;
        }
    }
    return func_0886A858(game, pointer_cast<Object_08854CAC>(object));
}

// Sets the vtable 0x08CC1058 at object, releases the handle at object+0x74 through its first vtable method with (handle, object+0x70) and clears
// both, then tail-calls 0x0886A858(object).
GT_FUNCTION(0x0887E690u, Class_08CC1058_destroy, Word, (Game &game, Ptr<Object_0887E240> object)) {
    {
        GT_FRAME(0x10u);
        Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        object->method_table = methods_08CC1058;
        const Ptr<Object_0887E360_allocator> handle = pointer_cast<Object_0887E360_allocator>(object->allocator.method_table);
        if (handle != 0u) {
            const Ptr<u32> vtable = handle->vtable;
            call_pointer(game, *vtable, {handle, object->allocator.f0});
            object->allocator.method_table = 0u;
            object->allocator.f0 = 0u;
        }
    }
    return func_0886A858(game, pointer_cast<Object_08854CAC>(object));
}

// Sets the vtable 0x08CC1090 at object, releases the handle at object+0x74 through its first vtable method with (handle, object+0x70) and clears
// both, then tail-calls 0x0886A858(object).
GT_FUNCTION(0x0887E7C0u, Class_08CC1090_destroy, Word, (Game &game, Ptr<Object_0887E268> object)) {
    {
        GT_FRAME(0x10u);
        Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        object->method_table = methods_08CC1090;
        const Ptr<Object_0887E7C0_handle> handle = object->handle;
        if (handle != 0u) {
            const Ptr<u32> vtable = handle->method_table;
            call_pointer(game, *vtable, {handle, object->f70});
            object->handle = 0u;
            object->f70 = 0u;
        }
    }
    return func_0886A858(game, pointer_cast<Object_08854CAC>(object));
}

// Sets the vtable 0x08CC10C8 at self, calls 0x0886AA0C(self, 2), releases the handle at self+0x74 with (handle, self+0x70) and clears both, calls
// 0x0886A858(self), then tail-calls 0x08B64654(self).
GT_FUNCTION(0x0887E908u, Class_08CC10C8_destroy_and_free, Void, (Game &game, Ptr<Object_0887E8F0> self)) {
    {
        GT_FRAME(0x10u);
        Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        self->method_table = methods_08CC10C8;
        remove_child(game, pointer_cast<Object_0886AA0C>(self), 2u);
        const Ptr<Object_08BA458C> held = self->table;
        if (held != 0u) {
            call_pointer(game, *held->method_table, {held, self->member});
            self->table = 0u;
            self->member = 0u;
        }
        func_0886A858(game, pointer_cast<Object_08854CAC>(self));
    }
    operator_delete(game, self);
}

// Calls 0x0887C5A4(self+0x64), then tail-calls 0x0888119C(word(self+0x70)) with the float scale f12 as its float argument.
GT_FUNCTION(0x0887E978u, Class_08CC10C8_flush_queue_and_forward_scale, Word, (Game &game, Ptr<Object_0887E8F0> self, float scale)) {
    {
        GT_FRAME(0x20u);
        Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        func_0887C5A4(game, address_of(self->f64));
    }
    return func_0888119C(game, self->member, scale);
}

// Sets the vtable 0x08CC10C8 at object, calls 0x0886AA0C(object, 2), releases the handle at object+0x74 with (handle, object+0x70) and clears both,
// then tail-calls 0x0886A858(object).
GT_FUNCTION(0x0887E9B4u, Class_08CC10C8_destroy, Word, (Game &game, Ptr<Object_0887E8F0> object)) {
    {
        GT_FRAME(0x10u);
        Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        object->method_table = methods_08CC10C8;
        remove_child(game, pointer_cast<Object_0886AA0C>(object), 2u);
        const Ptr<Object_08BA458C> handle = object->table;
        if (handle != 0u) {
            const Ptr<u32> vtable = handle->method_table;
            call_pointer(game, *vtable, {handle, object->member});
            object->table = 0u;
            object->member = 0u;
        }
    }
    return func_0886A858(game, pointer_cast<Object_08854CAC>(object));
}

// Sets the vtable 0x08CC10C8 at self, calls 0x0886AA0C(self, 2), releases the handle at self+0x74 with (handle, self+0x70) and clears both, then
// tail-calls 0x0886A858(self).
GT_FUNCTION(0x0887EA1Cu, release_owned_handle, Word, (Game &game, Ptr<Object_0887E8F0> self)) {
    {
        GT_FRAME(0x10u);
        Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        self->method_table = methods_08CC10C8;
        remove_child(game, pointer_cast<Object_0886AA0C>(self), 2u);
        const Ptr<Object_08BA458C> owned = self->table;
        if (owned != 0u) {
            call_pointer(game, *owned->method_table, {owned, self->member});
            self->table = 0u;
            self->member = 0u;
        }
    }
    return func_0886A858(game, pointer_cast<Object_08854CAC>(self));
}

// Clears the flags at self+0x50/+0x51, then scans the text for tokens (space, comma or NUL separated): each token of up to 31 bytes is copied to a
// stack buffer, compared with 0x08CA0398 (equal clears +0x50) and 0x08CA039C (equal sets +0x51). Returns 1 when the text is empty, 0 otherwise.
GT_FUNCTION(0x0887EC04u, parse_flag_tokens, Void, (Game &game, Ptr<Object_0887E1B0> self, Ptr<u8> text)) {
    GT_FRAME(0x50u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {19u, 0x2Cu}, {20u, 0x30u},
                                 {21u, 0x34u}, {22u, 0x38u}, {23u, 0x3Cu}, {30u, 0x40u}, {31u, 0x44u}});
    self->low_flag_byte = 1u;
    self->high_flag_byte = 0u;
    if (text == 0u) {
        return;
    }
    Ptr<u8> cursor = text;
    for (;;) {
        u32 scan = 0u;
        for (;;) {
            const s32 c = s8(cursor[scan]);
            if (c == 0x20 || c == 0x2C || c == 0) break;
            ++scan;
        }
        const Ptr<Object_0887EC04_terminator> terminator = cursor + scan;
        if (signed_of(scan) > 0) {
            const u32 length = scan < 0x1Fu ? scan : 0x1Fu;
            libc_strncpy(game, frame.at(0x0u), cursor, length);
            put8(game, frame.at(0x0u) + length, 0u);
            const u32 answer = static_cast<u32>(libc_strcasecmp(game, frame.at(0x0u), text_08CA0398));
            if (answer == 0u) self->low_flag_byte = 0u;
            const u32 answer_2 = static_cast<u32>(libc_strcasecmp(game, frame.at(0x0u), text_08CA039C));
            if (answer_2 == 0u) self->high_flag_byte = 1u;
        }
        const s32 end = terminator->end;
        if (end == 0) {
            return;
        }
        cursor = address_of(terminator->cursor);
    }
}

// Sets the vtable 0x08CC1130 at self and 0x08CC116C at self+0x70, builds the members with 0x0886AA0C(self, 5/2/4/3), releases the handle at self+0x78
// with (handle, self+0x74) and clears both, sets self+0x70 to 0x08CC1180, calls 0x0886A858(self), then tail-calls 0x08B64654(self).
GT_FUNCTION(0x0887ED48u, Class_08CC1130_destroy_and_free, Void, (Game &game, Ptr<Object_08875418_1> self)) {
    {
        GT_FRAME(0x10u);
        Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        self->method_table = pointer_cast<Object_08BA5388>(methods_08CC1130);
        self->secondary_method_table = methods_08CC116C;
        remove_child(game, pointer_cast<Object_0886AA0C>(self), 5u);
        remove_child(game, pointer_cast<Object_0886AA0C>(self), 2u);
        remove_child(game, pointer_cast<Object_0886AA0C>(self), 4u);
        remove_child(game, pointer_cast<Object_0886AA0C>(self), 3u);
        const Ptr<Object_08BA46C4> object = pointer_cast<Object_08BA46C4>(self->member_holder.inner);
        if (object != 0u) {
            call_pointer(game, object->method_table->f0, {object, self->member_holder.f0});
            self->member_holder.inner = 0u;
            self->member_holder.f0 = 0u;
        }
        self->secondary_method_table = methods_08CC1180;
        func_0886A858(game, pointer_cast<Object_08854CAC>(self));
    }
    operator_delete(game, self);
}

// Clears the owner at holder+0x34 and the word at holder+0x30; when the owner was set, releases it with release_block; clears bit 0 of
// word(holder+0x38) and returns it.
GT_FUNCTION(0x08880874u, release_owner_and_clear_flag, Void, (Game &game, Ptr<Object_08880874> holder)) {
    GT_FRAME(0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
    const u32 owner = holder->owner;
    holder->f30 = 0u;
    holder->owner = 0u;
    if (owner != 0u) release_block(game, owner);
    const u32 flags = holder->flags & ~1u;
    holder->flags = flags;
}

} // namespace gt::game
