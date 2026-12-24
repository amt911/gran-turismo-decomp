// Structured rewrites of functions from 08C4F32C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C4F32C_r2289 {

using namespace gt::game::structured;

namespace {

static void keep_object_r2289(AllegrexContext &ctx, u32 object) { ctx.gpr[17] = object; }

} // namespace

// Reserves room for a1 16-byte elements in the vector a0 {begin, end, capacity end}; more than 0x0FFFFFFF raises the
// length error 0x08B5ADDC. v0 is the new end pointer when it grew, else 0.
void func_08C4F32C(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    u32 source = vector;  // where the current bounds are read from
    u32 wanted = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    if (0x0FFFFFFFu < wanted) {
        call_full(rt, ctx, 0x08B5ADDCu, {0x08CB538Cu});
        // a0 and a1 are read on as the error handler leaves them; the stores still go to the vector.
        source = argument(ctx, 0);
        wanted = argument(ctx, 1);
    }
    const u32 capacity_end = word(rt, source + 8u);
    const u32 begin = word(rt, source);
    const u32 capacity = static_cast<u32>(signed_of(capacity_end - begin) >> 4);
    if (capacity < wanted) {
        const u32 end = word(rt, source + 4u);
        const u32 size = static_cast<u32>(signed_of(end - begin) >> 4);
        u32 storage = 0u;
        u32 bytes = 0u;
        if (wanted != 0u) {
            bytes = wanted * 16u;
            storage = call(rt, ctx, 0x08B35DA0u, {bytes});
        }
        call(rt, ctx, 0x08C4F268u, {begin, end, storage, frame.at(0u)});
        const u32 old_begin = word(rt, vector);
        const u32 old_end = word(rt, vector + 4u);
        call(rt, ctx, 0x08C4F218u, {old_begin, old_end, frame.at(1u)});
        const u32 old_storage = word(rt, vector);
        if (old_storage != 0u) call(rt, ctx, 0x08B35254u, {old_storage});
        const u32 new_end = storage + size * 16u;
        put(rt, vector + 8u, storage + bytes);
        put(rt, vector + 4u, new_end);
        put(rt, vector, storage);
        give(ctx, new_end);
        return;
    }
    give(ctx, 0u);  // the failed `capacity < wanted` test
}

// (a0 = this, a1 = a signed byte): the object at +0x7C holds a 256-byte table at +0x1D and a flag at +0x1C (0 empty,
// 1 built, 2 mismatch). An empty table is filled 0..255, built by the virtual at +0x1C and compared with memcmp; then
// the virtual at +0x18 is called with the byte. A built one reads the table entry. Without an object it calls 0x08B5A9FC.
void func_08C5477C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 byte = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 1))));
    GuestFrame frame(ctx, 0x110u);
    const u32 object = word(rt, self + 0x7Cu);
    if (object == 0u) {
        // The original never returns from here to restore s1: it stays holding the null object.
        keep_object_r2289(ctx, object);
        call(rt, ctx, 0x08B5A9FCu, {self, byte});
        call(rt, ctx, 0x08C54880u);
        return;
    }
    if (s8_at(rt, object + 0x1Cu) != 0) {
        give(ctx, static_cast<u32>(static_cast<s32>(s8_at(rt, object + 0x1Du + (byte & 0xFFu)))));
        return;
    }
    for (u32 i = 0u; i != 0x100u; ++i) put8(rt, frame.at(0u) + i, i);
    const u32 table = object + 0x1Du;
    call_pointer(rt, ctx, word(rt, word(rt, object) + 0x1Cu), {object, frame.at(0u), frame.at(0x100u), table});
    put8(rt, object + 0x1Cu, 1u);
    const u32 mismatch = call(rt, ctx, 0x08B36170u, {frame.at(0u), table, 0x100u});
    if (mismatch != 0u) put8(rt, object + 0x1Cu, 2u);
    call_pointer(rt, ctx, word(rt, word(rt, object) + 0x18u), {object, byte});
    give(ctx, static_cast<u32>(static_cast<s32>(static_cast<s8>(given(ctx)))));
}

} // namespace st_08C4F32C_r2289
} // namespace gt::game

GT_DECOMP(0x08C4F32Cu, gt::game::st_08C4F32C_r2289::func_08C4F32C, gt::ReturnKind::Word);
GT_DECOMP(0x08C5477Cu, gt::game::st_08C4F32C_r2289::func_08C5477C, gt::ReturnKind::Word);
