// Structured rewrites of functions from 08AD15FC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AD15FC {

using namespace gt::game::structured;

// Copies the vector at a2 (x, y, z, 0) to the stack, calls 0x08B4A774(result, a0, vector) and stores the result's x, y, z
// at a1 (+0, +4, +8). f2, f0, f1 end as the result's x, y, z (the registers the asm reloads last).
void func_08AD15FC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const Saved saved(rt, ctx, frame, {{16u, 0x20u}, {31u, 0x24u}});
    const u32 out = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    const float x = float_at(rt, source);
    const float y = float_at(rt, source + 4u);
    const float z = float_at(rt, source + 8u);
    put_float(rt, frame.at(0u), x);
    put_float(rt, frame.at(4u), y);
    put_float(rt, frame.at(8u), z);
    put(rt, frame.at(0xCu), 0u);  // the call's delay slot
    call(rt, ctx, 0x08B4A774u, {frame.at(0x10u), argument(ctx, 0), frame.at(0u)});
    const float rx = float_at(rt, frame.at(0x10u));
    const float ry = float_at(rt, frame.at(0x14u));
    const float rz = float_at(rt, frame.at(0x18u));
    put_float(rt, out, rx);
    put_float(rt, out + 4u, ry);
    put_float(rt, out + 8u, rz);
}

// a0 = object: clears its word +0x1C0, calls 0x08AD1528(object), then tail-calls 0x08AD1660(object).
void func_08AD1700(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        put(rt, object + 0x1C0u, 0u);  // the call's delay slot
        call(rt, ctx, 0x08AD1528u, {object});
    }
    tail_call(ctx, 0x08AD1660u, {object});
}

// a0 = this, a1 = four floats (w, x, y, z): fills a 4x4 matrix with the four rows from 0x08B4A6A0, adds 1 to the diagonal,
// zeros the upper-right terms and the bottom row's first three, stores it at this + 0x40 and passes it to
// 0x08B4E994(this, this + 0x40, this + 0x80 + this[+0x1C0] * 80). v0 = this[+0x1C0] * 64 when that call starts.
void func_08AD17C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x60u);
    const Saved saved(rt, ctx, frame, {{16u, 0x40u}, {17u, 0x44u}, {18u, 0x48u}, {31u, 0x4Cu}});
    const u32 matrix = self + 0x40u;
    const float w = float_at(rt, source);
    const float x = float_at(rt, source + 4u);
    const float y = float_at(rt, source + 8u);
    const float z = float_at(rt, source + 0xCu);
    for (u32 row = 0u; row < 0x40u; row += 0x10u) {
        put_float(rt, frame.at(row), w);
        put_float(rt, frame.at(row + 4u), x);
        put_float(rt, frame.at(row + 8u), y);
        put_float(rt, frame.at(row + 0xCu), z);
    }
    call_float(rt, ctx, 0x08B4A6A0u, {frame.at(0x00u)}, {w * -2.0f});
    call_float(rt, ctx, 0x08B4A6A0u, {frame.at(0x10u)}, {x * -2.0f});
    call_float(rt, ctx, 0x08B4A6A0u, {frame.at(0x20u)}, {y * -2.0f});
    call_float(rt, ctx, 0x08B4A6A0u, {frame.at(0x30u)}, {z * -2.0f});
    const float m00 = float_at(rt, frame.at(0x00u)) + 1.0f;
    const float m11 = float_at(rt, frame.at(0x14u)) + 1.0f;
    const float m22 = float_at(rt, frame.at(0x28u)) + 1.0f;
    put_float(rt, matrix + 0x00u, m00);
    put_float(rt, matrix + 0x04u, float_at(rt, frame.at(0x04u)));
    put_float(rt, matrix + 0x08u, float_at(rt, frame.at(0x08u)));
    put_float(rt, matrix + 0x0Cu, 0.0f);
    put_float(rt, matrix + 0x10u, float_at(rt, frame.at(0x10u)));
    put_float(rt, matrix + 0x14u, m11);
    put_float(rt, matrix + 0x18u, float_at(rt, frame.at(0x18u)));
    put_float(rt, matrix + 0x1Cu, 0.0f);
    put_float(rt, matrix + 0x20u, float_at(rt, frame.at(0x20u)));
    put_float(rt, matrix + 0x24u, float_at(rt, frame.at(0x24u)));
    put_float(rt, matrix + 0x28u, m22);
    put_float(rt, matrix + 0x2Cu, 0.0f);
    put_float(rt, matrix + 0x30u, float_at(rt, frame.at(0x30u)));
    put_float(rt, matrix + 0x34u, float_at(rt, frame.at(0x34u)));
    put_float(rt, matrix + 0x38u, float_at(rt, frame.at(0x38u)));
    put_float(rt, matrix + 0x3Cu, 1.0f);
    const u32 index = word(rt, self + 0x1C0u);
    give(ctx, index * 64u);
    call(rt, ctx, 0x08B4E994u, {self, matrix, self + index * 80u + 0x80u});
    give(ctx, index * 64u);
}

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

// a0 = this, a1 = a value: calls 0x08AD2060(this, value), then tail-calls 0x08C3DDB8(this + 0x2A4, value).
void func_08AD22D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        call(rt, ctx, 0x08AD2060u, {self, value});
    }
    tail_call(ctx, 0x08C3DDB8u, {self + 0x2A4u, value});
}

// a0 = object: calls 0x08AD3638(object); if the member +0x30 is set, tail-calls 0x08B64654(member), else returns 0.
void func_08AD384C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 member = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        call(rt, ctx, 0x08AD3638u, {self});
        member = word(rt, self + 0x30u);
    }
    if (member == 0u) {
        give(ctx, 0u);
        return;
    }
    tail_call(ctx, 0x08B64654u, {member});
}

// a0 = object: delta = object - its word +4; stores object at +4 and returns the old value when delta is 0. Otherwise
// moves the words +0x14 and +0x1C by delta when nonzero, calls 0x08AD3CFC(word +0x14 + 0x30*i, delta) for the count at +0x10,
// and for each pointer in the array at +0x1C (count at +0x18) moves it by delta when nonzero and calls 0x08AD3CDC.
// v0 = 0 at the end.
void func_08AD3D7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    const u32 old = word(rt, object + 0x4u);
    const u32 delta = object - old;
    give(ctx, old);
    put(rt, object + 0x4u, object);
    if (delta == 0u) return;
    const u32 list = word(rt, object + 0x14u);
    if (list != 0u) put(rt, object + 0x14u, list + delta);
    const u32 count = word(rt, object + 0x10u);
    if (count != 0u) {
        for (u32 index = 0u; index < count; ++index) {
            call(rt, ctx, 0x08AD3CFCu, {word(rt, object + 0x14u) + index * 0x30u, delta});
        }
    }
    const u32 table = word(rt, object + 0x1Cu);
    if (table != 0u) put(rt, object + 0x1Cu, table + delta);
    const u32 entries = word(rt, object + 0x18u);
    if (entries != 0u) {
        for (u32 index = 0u; index < entries; ++index) {
            const u32 slot = word(rt, object + 0x1Cu) + index * 4u;
            const u32 pointer = word(rt, slot);
            if (pointer != 0u) put(rt, slot, pointer + delta);
            call(rt, ctx, 0x08AD3CDCu, {word(rt, slot), delta});
        }
    }
    give(ctx, 0u);
}

// a0 = object: tail-jumps to the virtual method at slot +0x28 of the member object at a0 + 0x14, called with it as a0;
// v0 holds the vtable when the callee starts.
void func_08AD3FBC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0x14u);
    const u32 table = word(rt, object);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0x28u), {object});
}

// a0 = object: tail-jumps to the virtual method at slot +0x2C of the member object at a0 + 0x14, called with it as a0;
// v0 holds the vtable when the callee starts.
void func_08AD3FD0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0x14u);
    const u32 table = word(rt, object);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0x2Cu), {object});
}

// a0 = object: tail-jumps to the virtual method at slot +0x34 of the member object at a0 + 0x14, called with it as a0;
// v0 holds the vtable when the callee starts.
void func_08AD3FE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0x14u);
    const u32 table = word(rt, object);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0x34u), {object});
}

// a0 = object: calls 0x08AD5358(object), then, when its flag byte at +0xC is set, frees the pointer at +0x4 and clears the
// flag and the two words beside it.
void func_08AD5394(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    call(rt, ctx, 0x08AD5358u, {self});
    const u32 owned = u8_at(rt, self + 0xCu);
    give(ctx, owned);
    if (owned != 0u) {
        call(rt, ctx, 0x08B35254u, {word(rt, self + 4u)});
        put8(rt, self + 0xCu, 0u);
        put(rt, self + 8u, 0u);
        put(rt, self + 4u, 0u);
    }
}

// a0 = this, a1 = index: the record pointer at this + index * 16 + 4; when its handle (word +0) is not negative, sets the
// record's word +4 = 0x08ADF258(handle, 0, 1). Then tail-jumps to the virtual slot +0x20 (this, index).
void func_08AD5AC4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    give(ctx, self + index * 16u);  // what the early return leaves in v0
    const u32 record = word(rt, self + index * 16u + 4u);
    const u32 handle = word(rt, record);
    if (signed_of(handle) < 0) return;
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
        put(rt, record + 4u, call(rt, ctx, 0x08ADF258u, {handle, 0u, 1u}));
    }
    tail_call(ctx, word(rt, word(rt, self) + 0x20u), {self, index});
}

} // namespace st_08AD15FC
} // namespace gt::game

GT_DECOMP(0x08AD15FCu, gt::game::st_08AD15FC::func_08AD15FC, gt::ReturnKind::Word);
GT_DECOMP(0x08AD1700u, gt::game::st_08AD15FC::func_08AD1700, gt::ReturnKind::Word);
GT_DECOMP(0x08AD17C4u, gt::game::st_08AD15FC::func_08AD17C4, gt::ReturnKind::Word);
GT_DECOMP(0x08AD1E98u, gt::game::st_08AD15FC::func_08AD1E98, gt::ReturnKind::Word);
GT_DECOMP(0x08AD22D4u, gt::game::st_08AD15FC::func_08AD22D4, gt::ReturnKind::Word);
GT_DECOMP(0x08AD384Cu, gt::game::st_08AD15FC::func_08AD384C, gt::ReturnKind::Word);
GT_DECOMP(0x08AD3D7Cu, gt::game::st_08AD15FC::func_08AD3D7C, gt::ReturnKind::Word);
GT_DECOMP(0x08AD3FBCu, gt::game::st_08AD15FC::func_08AD3FBC, gt::ReturnKind::Word);
GT_DECOMP(0x08AD3FD0u, gt::game::st_08AD15FC::func_08AD3FD0, gt::ReturnKind::Word);
GT_DECOMP(0x08AD3FE4u, gt::game::st_08AD15FC::func_08AD3FE4, gt::ReturnKind::Word);
GT_DECOMP(0x08AD5394u, gt::game::st_08AD15FC::func_08AD5394, gt::ReturnKind::Word);
GT_DECOMP(0x08AD5AC4u, gt::game::st_08AD15FC::func_08AD5AC4, gt::ReturnKind::Word);
