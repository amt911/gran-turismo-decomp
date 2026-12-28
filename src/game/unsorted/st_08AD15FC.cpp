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

// Copies the vector at a2 (x, y, z, 0) to the stack, calls 0x08B4A774(result, a0, vector) and stores the result's x, y, z
// at a1 (+0, +4, +8). f2, f0, f1 end as the result's x, y, z (the registers the asm reloads last).
GT_FUNCTION(0x08AD15FCu, func_08AD15FC, Void, (Game &game, Ptr<Object_08AD1518> a0, Ptr<Vector3> out, Ptr<Vector3> source)) {
    Frame frame(game, 0x30u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x20u}, {31u, 0x24u}});
    const float x = source->x;
    const float y = source->y;
    const float z = source->z;
    put_float(game, frame.at(0u), x);
    put_float(game, frame.at(4u), y);
    put_float(game, frame.at(8u), z);
    put(game, frame.at(0xCu), 0u);  // the call's delay slot
    func_08B4A774(game, frame.at(0x10u), a0, frame.at(0u));
    const float rx = float_at(game, frame.at(0x10u));
    const float ry = float_at(game, frame.at(0x14u));
    const float rz = float_at(game, frame.at(0x18u));
    out->x = rx;
    out->y = ry;
    out->z = rz;
}

// a0 = object: clears its word +0x1C0, calls 0x08AD1528(object), then tail-calls 0x08AD1660(object).
GT_FUNCTION(0x08AD1700u, func_08AD1700, Void, (Game &game, Ptr<Object_08AD1528> object)) {
    {
        Frame frame(game, 0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        object->f1C0 = 0u;  // the call's delay slot
        func_08AD1528(game, object);
    }
    func_08AD1660(game, object);
}

// a0 = this, a1 = a value: calls 0x08AD2060(this, value), then tail-calls 0x08C3DDB8(this + 0x2A4, value).
GT_FUNCTION(0x08AD22D4u, func_08AD22D4, Void, (Game &game, Ptr<Object_08AD1518> self, Ptr<Object_08AD1BE4> value)) {
    {
        Frame frame(game, 0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        func_08AD2060(game, self, value);
    }
    func_08C3DDB8(game, address_of(self->f2A4), value);
}

// a0 = object: calls 0x08AD3638(object); if the member +0x30 is set, tail-calls 0x08B64654(member), else returns 0.
GT_FUNCTION(0x08AD384Cu, func_08AD384C, Void, (Game &game, Ptr<Object_08AC9240> self)) {
    Ptr<u32> member = 0u;
    {
        Frame frame(game, 0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        func_08AD3638(game, self);
        member = address_of(self->f30.f0->f0[0u]);
    }
    if (member == 0u) {
        return;
    }
    func_08B64654(game, member);
}

// a0 = object: tail-jumps to the virtual method at slot +0x28 of the member object at a0 + 0x14, called with it as a0;
// v0 holds the vtable when the callee starts.
GT_FUNCTION(0x08AD3FBCu, func_08AD3FBC, Word, (Game &game, Ptr<Object_08AD3FBC> a0)) {
    const Ptr<Object_08AD3FBC_object> object = a0->f14;
    const Ptr<Object_08AD3FBC_table> table = object->f0;
    low_word_before(game, table);
    return call_address(game, table->f28, {object}).v0;
}

// a0 = object: tail-jumps to the virtual method at slot +0x2C of the member object at a0 + 0x14, called with it as a0;
// v0 holds the vtable when the callee starts.
GT_FUNCTION(0x08AD3FD0u, func_08AD3FD0, Word, (Game &game, Ptr<Object_08AD3FD0> a0)) {
    const Ptr<Object_08AD3FD0_object> object = a0->f14;
    const Ptr<Object_08AD3FD0_table> table = object->f0;
    low_word_before(game, table);
    return call_address(game, table->f2C, {object}).v0;
}

// a0 = object: tail-jumps to the virtual method at slot +0x34 of the member object at a0 + 0x14, called with it as a0;
// v0 holds the vtable when the callee starts.
GT_FUNCTION(0x08AD3FE4u, func_08AD3FE4, Word, (Game &game, Ptr<Object_08AD3FE4> a0)) {
    const Ptr<Object_08AD3FE4_object> object = a0->f14;
    const Ptr<Object_08AD3FE4_table> table = object->f0;
    low_word_before(game, table);
    return call_address(game, table->f34, {object}).v0;
}

// a0 = object: calls 0x08AD5358(object), then, when its flag byte at +0xC is set, frees the pointer at +0x4 and clears the
// flag and the two words beside it.
GT_FUNCTION(0x08AD5394u, func_08AD5394, Void, (Game &game, Ptr<Object_08AD5358> self)) {
    Frame frame(game, 0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    func_08AD5358(game, self);
    const u32 owned = self->fC;
    if (owned != 0u) {
        gt_libc_free(game, self->f4);
        self->fC = 0u;
        self->f8 = 0u;
        self->f4 = 0u;
    }
}

// a0 = this, a1 = index: the record pointer at this + index * 16 + 4; when its handle (word +0) is not negative, sets the
// record's word +4 = 0x08ADF258(handle, 0, 1). Then tail-jumps to the virtual slot +0x20 (this, index).
GT_FUNCTION(0x08AD5AC4u, func_08AD5AC4, Word, (Game &game, Ptr<Object_08AD5834> self, u32 index, u32, u32, u32, u32, u32, u32)) {
      // what the early return leaves in v0
    const Ptr<Object_08AD5AC4_record> record = pointer_cast<Object_08AD5AC4_record>(self->f0[index].f4);
    const u32 handle = record->f0;
    if (signed_of(handle) < 0) return self + index * 16u;
    {
        Frame frame(game, 0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
        record->f4 = func_08ADF258(game, handle, 0u, 1u);
    }
    return call_slot(game, self, 0x20u, {self, index}).v0;
}

} // namespace gt::game

