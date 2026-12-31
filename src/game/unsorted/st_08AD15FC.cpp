// Structured rewrites of functions from 08AD15FC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08AC.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AD15FC {

using namespace gt::game::structured;

} // namespace st_08AD15FC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AD15FC;

// Copies the vector at a2 (x, y, z, 0) to the stack, calls 0x08B4A774(result, m, vector) and stores the result's x, y, z
// at a1 (+0, +4, +8). f2, f0, f1 end as the result's x, y, z (the registers the asm reloads last).
GT_FUNCTION(0x08AD15FCu, transform_direction_by_matrix, Void, (Game &game, Ptr<Object_08AD1518> m, Ptr<Vector3> out, Ptr<Vector3> source)) {
    GT_FRAME(0x30u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x20u}, {31u, 0x24u}});
    const float x = source->x;
    const float y = source->y;
    const float z = source->z;
    put_float(game, frame.at(0u), x);
    put_float(game, frame.at(4u), y);
    put_float(game, frame.at(8u), z);
    put(game, frame.at(0xCu), 0u);  // the call's delay slot
    transform_vector4_by_matrix(game, frame.at(0x10u), m, frame.at(0u));
    const float rx = float_at(game, frame.at(0x10u));
    const float ry = float_at(game, frame.at(0x14u));
    const float rz = float_at(game, frame.at(0x18u));
    out->x = rx;
    out->y = ry;
    out->z = rz;
}

// a0 = object: clears its word +0x1C0, calls 0x08AD1528(object), then tail-calls 0x08AD1660(object).
GT_FUNCTION(0x08AD1700u, reset_matrices_2, Void, (Game &game, Ptr<Object_08AD1528> object)) {
    {
        GT_FRAME(0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        object->entry_index = 0u;  // the call's delay slot
        reset_base_matrix(game, object);
    }
    load_identity_matrix(game, object);
}

// a0 = this, a1 = a value: calls 0x08AD2060(this, value), then tail-calls 0x08C3DDB8(this + 0x2A4, value).
GT_FUNCTION(0x08AD22D4u, release_item_and_pool_node, Void, (Game &game, Ptr<Object_08AD1518> self, Ptr<Object_08AD1BE4> value)) {
    {
        GT_FRAME(0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        release_slot_item_between_hooks(game, self, value);
    }
    release_pool_node(game, address_of(self->pool), value);
}

// a0 = object: calls 0x08AD3638(object); if the member +0x30 is set, tail-calls 0x08B64654(member), else returns 0.
GT_FUNCTION(0x08AD384Cu, release_owned_memory, Void, (Game &game, Ptr<Object_08AC9240> self)) {
    Ptr<u32> member = 0u;
    {
        GT_FRAME(0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        release_owned_pointers(game, self);
        member = address_of(self->record_list.begin->f0[0u]);
    }
    if (member == 0u) {
        return;
    }
    operator_delete(game, member);
}

// self = object: tail-jumps to the virtual method at slot +0x28 of the member object at self + 0x14, called with it as self;
// v0 holds the vtable when the callee starts.
GT_FUNCTION(0x08AD3FBCu, func_08AD3FBC, Word, (Game &game, Ptr<Object_08AD3FBC> self)) {
    const Ptr<Object_08AD3FBC_object> object = self->f14;
    const Ptr<Object_08AD3FBC_table> table = object->method_table;
    low_word_before(game, table);
    return call_address(game, table->method, {object}).v0;
}

// self = object: tail-jumps to the virtual method at slot +0x2C of the member object at self + 0x14, called with it as self;
// v0 holds the vtable when the callee starts.
GT_FUNCTION(0x08AD3FD0u, func_08AD3FD0, Word, (Game &game, Ptr<Object_08AD3FD0> self)) {
    const Ptr<Object_08AD3FD0_object> object = self->f14;
    const Ptr<Object_08AD3FD0_table> table = object->method_table;
    low_word_before(game, table);
    return call_address(game, table->method, {object}).v0;
}

// self = object: tail-jumps to the virtual method at slot +0x34 of the member object at self + 0x14, called with it as self;
// v0 holds the vtable when the callee starts.
GT_FUNCTION(0x08AD3FE4u, func_08AD3FE4, Word, (Game &game, Ptr<Object_08AD3FE4> self)) {
    const Ptr<Object_08AD3FE4_object> object = self->f14;
    const Ptr<Object_08AD3FE4_table> table = object->f0;
    low_word_before(game, table);
    return call_address(game, table->method, {object}).v0;
}

// a0 = object: calls 0x08AD5358(object), then, when its flag byte at +0xC is set, frees the pointer at +0x4 and clears the
// flag and the two words beside it.
GT_FUNCTION(0x08AD5394u, release_record_and_free_buffer, Void, (Game &game, Ptr<Object_08AD5358> self)) {
    GT_FRAME(0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    release_held_record(game, self);
    const u32 owned = self->is_owned;
    if (owned != 0u) {
        gt_libc_free(game, self->buffer);
        self->is_owned = 0u;
        self->length = 0u;
        self->buffer = 0u;
    }
}

// a0 = this, a1 = index: the record pointer at this + index * 16 + 4; when its handle (word +0) is not negative, sets the
// record's word +4 = 0x08ADF258(handle, 0, 1). Then tail-jumps to the virtual slot +0x20 (this, index).
GT_FUNCTION(0x08AD5AC4u, Class_08CD6EA0_start_slot_sound, Word, (Game &game, Ptr<Object_08AD5834> self, u32 index, u32, u32, u32, u32, u32, u32)) {
      // what the early return leaves in v0
    const Ptr<Object_08AD5AC4_record> record = pointer_cast<Object_08AD5AC4_record>(self->entries[index].f4);
    const u32 handle = record->handle;
    if (signed_of(handle) < 0) return self + index * 16u;
    {
        GT_FRAME(0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
        record->request_result = post_slot_descriptor_request(game, handle, 0u, 1u);
    }
    return call_slot(game, self, 0x20u, {self, index}).v0;
}

} // namespace gt::game

