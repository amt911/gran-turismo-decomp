// Structured rewrites of functions from 08AD15FC on, in address order (each was a register-style body before; same address, same behaviour).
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

// a0 = object, a1 = record: sets the record's byte +0x5B, and when its signed halfword at +0xA is zero, locks the mutex
// at object + 0x40B0 (heap_lock), calls 0x08C3DBEC(object + 0x2A4, record) and tail-calls heap_unlock; v0 = 1.
void func_08AD1E98(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    const u32 mutex = self + 0x40B0u;
    give(ctx, 1u);
    bool unlock = false;
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
        const s32 count = s16_at(rt, record + 0xAu);
        put8(rt, record + 0x5Bu, 1u);  // the branch's delay slot
        if (count == 0) {
            call(rt, ctx, 0x08B344E0u, {mutex});
            call(rt, ctx, 0x08C3DBECu, {self + 0x2A4u, record});
            unlock = true;
        }
    }
    if (unlock) tail_call(ctx, 0x08B3457Cu, {mutex});
}

} // namespace st_08AD15FC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AD15FC;

// Copies the vector at a2 (x, y, z, 0) to the stack, calls 0x08B4A774(result, a0, vector) and stores the result's x, y, z
// at a1 (+0, +4, +8). f2, f0, f1 end as the result's x, y, z (the registers the asm reloads last).
GT_FUNCTION(0x08AD15FCu, func_08AD15FC, Void, (Game &game, u32 a0, u32 out, u32 source)) {
    Frame frame(game, 0x30u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x20u}, {31u, 0x24u}});
    const float x = float_at(game, source);
    const float y = float_at(game, source + 4u);
    const float z = float_at(game, source + 8u);
    put_float(game, frame.at(0u), x);
    put_float(game, frame.at(4u), y);
    put_float(game, frame.at(8u), z);
    put(game, frame.at(0xCu), 0u);  // the call's delay slot
    func_08B4A774(game, frame.at(0x10u), a0, frame.at(0u));
    const float rx = float_at(game, frame.at(0x10u));
    const float ry = float_at(game, frame.at(0x14u));
    const float rz = float_at(game, frame.at(0x18u));
    put_float(game, out, rx);
    put_float(game, out + 4u, ry);
    put_float(game, out + 8u, rz);
}

// a0 = object: clears its word +0x1C0, calls 0x08AD1528(object), then tail-calls 0x08AD1660(object).
GT_FUNCTION(0x08AD1700u, func_08AD1700, Void, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        put(game, object + 0x1C0u, 0u);  // the call's delay slot
        func_08AD1528(game, object);
    }
    func_08AD1660(game, object);
}

// a0 = this, a1 = a value: calls 0x08AD2060(this, value), then tail-calls 0x08C3DDB8(this + 0x2A4, value).
GT_FUNCTION(0x08AD22D4u, func_08AD22D4, Void, (Game &game, u32 self, u32 value)) {
    {
        Frame frame(game, 0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        func_08AD2060(game, self, value);
    }
    func_08C3DDB8(game, self + 0x2A4u, value);
}

// a0 = object: calls 0x08AD3638(object); if the member +0x30 is set, tail-calls 0x08B64654(member), else returns 0.
GT_FUNCTION(0x08AD384Cu, func_08AD384C, Void, (Game &game, u32 self)) {
    u32 member = 0u;
    {
        Frame frame(game, 0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        func_08AD3638(game, self);
        member = word(game, self + 0x30u);
    }
    if (member == 0u) {
        return;
    }
    func_08B64654(game, member);
}

// a0 = object: tail-jumps to the virtual method at slot +0x28 of the member object at a0 + 0x14, called with it as a0;
// v0 holds the vtable when the callee starts.
GT_FUNCTION(0x08AD3FBCu, func_08AD3FBC, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x14u);
    const u32 table = word(game, object);
    low_word_before(game, table);
    return call_address(game, word(game, table + 0x28u), {object}).v0;
}

// a0 = object: tail-jumps to the virtual method at slot +0x2C of the member object at a0 + 0x14, called with it as a0;
// v0 holds the vtable when the callee starts.
GT_FUNCTION(0x08AD3FD0u, func_08AD3FD0, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x14u);
    const u32 table = word(game, object);
    low_word_before(game, table);
    return call_address(game, word(game, table + 0x2Cu), {object}).v0;
}

// a0 = object: tail-jumps to the virtual method at slot +0x34 of the member object at a0 + 0x14, called with it as a0;
// v0 holds the vtable when the callee starts.
GT_FUNCTION(0x08AD3FE4u, func_08AD3FE4, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x14u);
    const u32 table = word(game, object);
    low_word_before(game, table);
    return call_address(game, word(game, table + 0x34u), {object}).v0;
}

// a0 = object: calls 0x08AD5358(object), then, when its flag byte at +0xC is set, frees the pointer at +0x4 and clears the
// flag and the two words beside it.
GT_FUNCTION(0x08AD5394u, func_08AD5394, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    func_08AD5358(game, self);
    const u32 owned = u8_at(game, self + 0xCu);
    if (owned != 0u) {
        gt_libc_free(game, word(game, self + 4u));
        put8(game, self + 0xCu, 0u);
        put(game, self + 8u, 0u);
        put(game, self + 4u, 0u);
    }
}

// a0 = this, a1 = index: the record pointer at this + index * 16 + 4; when its handle (word +0) is not negative, sets the
// record's word +4 = 0x08ADF258(handle, 0, 1). Then tail-jumps to the virtual slot +0x20 (this, index).
GT_FUNCTION(0x08AD5AC4u, func_08AD5AC4, Word, (Game &game, u32 self, u32 index, u32, u32, u32, u32, u32, u32)) {
      // what the early return leaves in v0
    const u32 record = word(game, self + index * 16u + 4u);
    const u32 handle = word(game, record);
    if (signed_of(handle) < 0) return self + index * 16u;
    {
        Frame frame(game, 0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
        put(game, record + 4u, func_08ADF258(game, handle, 0u, 1u));
    }
    return call_address(game, word(game, word(game, self) + 0x20u), {self, index}).v0;
}

} // namespace gt::game

GT_DECOMP(0x08AD1E98u, gt::game::st_08AD15FC::func_08AD1E98, gt::ReturnKind::Word);
