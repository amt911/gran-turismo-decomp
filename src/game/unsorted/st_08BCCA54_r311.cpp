// Structured rewrites of functions from 08BCCA54 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BCCA54_r311 {

using namespace gt::game::structured;

namespace {

// Copy-constructs the vector of 2-byte elements {begin, end, capacity end} at `vector` from the one at `source`; `copy`
// (0x08BDD8D8 or 0x08BDD910) moves the elements and returns the new end, `scratch` is the callee's 1-byte scratch.
static void copy_vector_r311(Runtime &rt, AllegrexContext &ctx, u32 vector, u32 source, u32 copy, u32 scratch) {
    const u32 source_end = word(rt, source + 4u);
    const u32 source_begin = word(rt, source);
    put(rt, vector + 4u, 0u);
    const s32 count = signed_of(source_end - source_begin) >> 1;
    put(rt, vector, 0u);
    put(rt, vector + 8u, 0u);
    u32 bytes = 0u;
    u32 buffer = 0u;
    if (count != 0) {
        bytes = static_cast<u32>(count) * 2u;
        buffer = call(rt, ctx, guest::malloc, {bytes});
    }
    put(rt, vector + 4u, buffer);
    put(rt, vector, buffer);
    const u32 from = word(rt, source);
    const u32 to = word(rt, source + 4u);
    put(rt, vector + 8u, buffer + bytes);
    const u32 end = call(rt, ctx, copy, {from, to, buffer, scratch});
    put(rt, vector + 4u, end);
}

} // namespace

// Constructor: allocates a 0x4B0-byte object, initialises all its members with their defaults and stores it in the holder
// at a0 (object at +0, zero at +4, flag byte at +8). Returns the holder.
void func_08BCCA54(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    GuestFrame frame(ctx, 0x50u);
    put(rt, frame.at(4u), holder);
    Saved(rt, ctx, frame, {{31u, 0x34u}, {30u, 0x30u}, {23u, 0x2Cu}, {22u, 0x28u}, {21u, 0x24u},
                           {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});
    const u32 object = call(rt, ctx, 0x08B62344u, {0x4B0u});
    call(rt, ctx, 0x08BA0210u, {object});
    call(rt, ctx, 0x08BA0140u, {object});
    call(rt, ctx, 0x08BA1C34u, {object});
    call(rt, ctx, 0x08BA2360u, {object + 4u});
    put_float(rt, object + 4u, 1.0f);
    call(rt, ctx, 0x08BA22D4u, {object + 8u});
    put_float(rt, object + 8u, 0.9f);
    call(rt, ctx, 0x08BA21E4u, {object + 0xCu});
    put_float(rt, object + 0xCu, 1000.0f);
    call(rt, ctx, 0x08BA20F4u, {object + 0x10u});
    put_float(rt, object + 0x10u, 1.0f);
    call(rt, ctx, 0x08BA2004u, {object + 0x14u});
    put(rt, object + 0x14u, 0u);
    call(rt, ctx, 0x08BA1F14u, {object + 0x18u});
    put_float(rt, object + 0x18u, 200.0f);
    call(rt, ctx, 0x08BA1E24u, {object + 0x1Cu});
    put(rt, object + 0x1Cu, 0u);
    call(rt, ctx, 0x08BA1BA8u, {object + 4u});
    call(rt, ctx, 0x08BA1704u, {object + 0x20u});
    call(rt, ctx, 0x08BA1678u, {object + 0x30u});
    put_float(rt, object + 0x30u, 100.0f);
    call(rt, ctx, 0x08BA1588u, {object + 0x34u});
    put_float(rt, object + 0x34u, 1000.0f);
    call(rt, ctx, 0x08BA1498u, {object + 0x38u});
    put(rt, object + 0x38u, 0u);
    call(rt, ctx, 0x08BA1AB8u, {object + 0x20u});
    call(rt, ctx, 0x08BA3718u, {object + 0x3Cu});
    call(rt, ctx, 0x08B9FE44u, {object + 0x3DCu});
    call(rt, ctx, 0x08BA1964u, {object + 0x3DCu});
    call(rt, ctx, 0x08BC624Cu, {object + 0x3ECu});
    put_float(rt, object + 0x3ECu, 1.0f);
    put_float(rt, object + 0x3F0u, 1.0f);
    put_float(rt, object + 0x3F4u, 1.0f);
    put_float(rt, object + 0x3F8u, 0.5f);
    put(rt, frame.at(0u), object + 0x458u);
    call(rt, ctx, 0x08BCC9C8u, {object + 0x3ECu});
    call(rt, ctx, 0x08BCBD68u, {object + 0x3FCu});
    call(rt, ctx, 0x08BCBCDCu, {object + 0x400u});
    call(rt, ctx, 0x08BCBBECu, {object + 0x404u});
    call(rt, ctx, 0x08BCBAFCu, {object + 0x408u});
    call(rt, ctx, 0x08BCBA0Cu, {object + 0x40Cu});
    call(rt, ctx, 0x08BCB91Cu, {object + 0x410u});
    call(rt, ctx, 0x08BCB82Cu, {object + 0x414u});
    call(rt, ctx, 0x08BCB73Cu, {object + 0x418u});
    call(rt, ctx, 0x08BCB64Cu, {object + 0x41Cu});
    call(rt, ctx, 0x08BCB55Cu, {object + 0x420u});
    put_float(rt, object + 0x420u, 0.1f);
    put_float(rt, object + 0x408u, 0.1f);
    put_float(rt, object + 0x410u, 0.1f);
    put_float(rt, object + 0x418u, 0.1f);
    put_float(rt, object + 0x41Cu, 0.5f);
    put_float(rt, object + 0x3FCu, 1.0f);
    put_float(rt, object + 0x400u, 0.5f);
    put_float(rt, object + 0x404u, 0.5f);
    put_float(rt, object + 0x40Cu, 0.5f);
    put_float(rt, object + 0x414u, 0.5f);
    call(rt, ctx, 0x08BCC93Cu, {object + 0x3FCu});
    call(rt, ctx, 0x08BC5B70u, {object + 0x424u});
    call(rt, ctx, 0x08BC5C54u, {object + 0x434u});
    put(rt, object + 0x424u, 0u);
    put_float(rt, object + 0x430u, 1.0f);
    put(rt, object + 0x428u, 0u);
    put(rt, object + 0x42Cu, 0u);
    put_float(rt, object + 0x434u, 1.0f);
    call(rt, ctx, 0x08BCC84Cu, {object + 0x424u});
    call(rt, ctx, 0x08BBA094u, {object + 0x438u});
    call(rt, ctx, 0x08BCC75Cu, {object + 0x438u});
    call(rt, ctx, 0x08BBA094u, {object + 0x448u});
    call(rt, ctx, 0x08BCC66Cu, {object + 0x448u});
    call(rt, ctx, 0x08BBA094u, {object + 0x458u});
    call(rt, ctx, 0x08BCC57Cu, {object + 0x458u});
    call(rt, ctx, 0x08BBA094u, {object + 0x468u});
    call(rt, ctx, 0x08BCC48Cu, {object + 0x468u});
    call(rt, ctx, 0x08BBA094u, {object + 0x478u});
    call(rt, ctx, 0x08BCC39Cu, {object + 0x478u});
    call(rt, ctx, 0x08BBA094u, {object + 0x488u});
    call(rt, ctx, 0x08BCC2ACu, {object + 0x488u});
    call(rt, ctx, 0x08BBA1DCu, {object + 0x498u});
    call(rt, ctx, 0x08BCC1BCu, {object + 0x498u});
    call(rt, ctx, 0x08BC52E0u, {object + 0x49Cu});
    put_float(rt, object + 0x49Cu, 100.0f);
    call(rt, ctx, 0x08BC53B0u, {object + 0x4A0u});
    put_float(rt, object + 0x4A0u, 1000.0f);
    call(rt, ctx, 0x08BC5480u, {object + 0x4A4u});
    put(rt, object + 0x4A4u, 0u);
    call(rt, ctx, 0x08BC5550u, {object + 0x4A8u});
    put8(rt, object + 0x4A8u, 0u);
    call(rt, ctx, 0x08BCC0CCu, {object + 0x49Cu});
    put(rt, object + 0x4ACu, 0u);
    put(rt, holder, 0u);
    put(rt, holder + 4u, 0u);
    put8(rt, holder + 8u, 0u);
    call(rt, ctx, 0x08BBD0E4u, {holder, object, 0u});
    put8(rt, holder + 8u, 1u);
    give(ctx, holder);
}

// Sorts 8-byte records [begin, middle) and [middle, end) (a0, a1, a2, a3 = byte flag): sifts the left part down with 0x08BDA87C,
// insertion-inserts each right record comparing keys with 0x08B35FD8, then calls 0x08BDA9C8(begin, middle, cursor).
void func_08BDAA80(Runtime &rt, AllegrexContext &ctx) {
    const u32 begin = argument(ctx, 0), middle = argument(ctx, 1), end = argument(ctx, 2);
    GuestFrame frame(ctx, 0x50u);
    const u32 span = middle - begin;
    const s32 count = signed_of(span) >> 3;
    put8(rt, frame.at(0x10u), argument(ctx, 3));
    if (signed_of(span) >= 16) {
        const s32 half = (count - 2) / 2;
        u32 record = begin + static_cast<u32>(half) * 8u;
        for (u32 index = 0u;; ++index) {
            const u32 low = word(rt, record);
            const u32 high = word(rt, record + 4u);
            put(rt, frame.at(8u), low);
            put(rt, frame.at(0xCu), high);
            record -= 8u;
            (void)call(rt, ctx, 0x08BDA87Cu,
                       {begin, static_cast<u32>(half) - index, static_cast<u32>(count), frame.at(8u), record + 8u});
            if (static_cast<u32>(half) == index) break;
        }
    }
    // A path that skips both loops keeps s0 as the caller left it (given(ctx)), otherwise cursor is the walk position.
    u32 cursor = given(ctx);
    if (middle < end) {
        cursor = middle;
        u32 probe = word(rt, cursor);
        for (;;) {
            const u32 head = word(rt, begin);
            const s32 order = signed_of(call(rt, ctx, 0x08B35FD8u, {probe, head}));
            if (order < 0) {
                const u32 head_high = word(rt, begin + 4u);
                const u32 probe_high = word(rt, cursor + 4u);
                put(rt, cursor, head);
                put(rt, cursor + 4u, head_high);
                put(rt, frame.at(4u), probe_high);
                put(rt, frame.at(0u), probe);
                (void)call(rt, ctx, 0x08BDA87Cu, {begin, 0u, static_cast<u32>(count), frame.at(0u), cursor});
            }
            cursor += 8u;
            if (cursor >= end) break;
            probe = word(rt, cursor);
        }
    }
    (void)call(rt, ctx, 0x08BDA9C8u, {begin, middle, cursor});
}

// Calls 0x089D76A8 on a scratch object in the frame, then takes the record at index of the vector at self+0xA8 (40-byte records).
// Below the record count (count / 5) it goes to 0x08BE5DC0, otherwise index minus the count goes to 0x08BE6DB8. The scratch object
// gets the vtable 0x08CCE6E0 and 0x089D6684 destroys it; that call's result is returned.
void func_08BE7134(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 container = self + 0xA8u;
    const u32 vtable = 0x08CCE6E0u;
    GuestFrame frame(ctx, 0x40u);
    const u32 temporary = frame.at(0u);
    call(rt, ctx, 0x089D76A8u, {temporary, index});
    const u32 begin = word(rt, self + 0xA8u);
    const u32 end = word(rt, container + 4u);
    const u32 count = static_cast<u32>(signed_of(end - begin) >> 3);
    const u32 limit = count / 5u;
    const u32 element = begin + index * 40u;
    put(rt, temporary, vtable);
    put(rt, frame.at(0x20u), 0u);
    put(rt, frame.at(0x24u), 0u);
    if (index < limit) {
        call(rt, ctx, 0x08BE5DC0u, {container, element, end, temporary});
    } else {
        call(rt, ctx, 0x08BE6DB8u, {container, end, index - limit, temporary});
    }
    give(ctx, vtable);  // v0 holds the vtable when the destroy call starts
    put(rt, temporary, vtable);
    call(rt, ctx, 0x089D6684u, {temporary});
}

// Calls 0x0896A35C with the second argument, zeros, self as its fourth and self+4 as its fifth argument, then returns self.
void func_08BE93EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x0896A35Cu, {value, 0u, 0u, self, self + 4u});
    }
    give(ctx, self);
}

// Scales the float the first callee (0x0896A35C) writes at the scratch slot: f12 is kept at frame+0x10 and the callee gets
// (self, 0, 0, scratch, 0); then frame+0x10 = scratch * -0.5 + f12 goes to 0x0896A9C4 as (self, &frame+0x10, 0, 0, 0).
void func_08BE9618(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float input = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 scratch = frame.at(0u);
    const u32 value = frame.at(0x10u);
    put_float(rt, value, input);
    call(rt, ctx, 0x0896A35Cu, {self, 0u, 0u, scratch, 0u});
    const float scaled = float_at(rt, scratch) * -0.5f + float_at(rt, value);
    put_float(rt, value, scaled);
    call(rt, ctx, 0x0896A9C4u, {self, value, 0u, 0u, 0u});
}

} // namespace st_08BCCA54_r311
} // namespace gt::game

GT_DECOMP(0x08BCCA54u, gt::game::st_08BCCA54_r311::func_08BCCA54, gt::ReturnKind::Word);
GT_DECOMP(0x08BDAA80u, gt::game::st_08BCCA54_r311::func_08BDAA80, gt::ReturnKind::Word);
GT_DECOMP(0x08BE7134u, gt::game::st_08BCCA54_r311::func_08BE7134, gt::ReturnKind::Word);
GT_DECOMP(0x08BE93ECu, gt::game::st_08BCCA54_r311::func_08BE93EC, gt::ReturnKind::Word);
GT_DECOMP(0x08BE9618u, gt::game::st_08BCCA54_r311::func_08BE9618, gt::ReturnKind::Word);
