// Structured rewrites of functions from 08B3E45C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B3E45C {

using namespace gt::game::structured;

namespace {

// With two NaN operands the first argument's payload wins, whatever order the host compiler picks: keep the argument order.
static float mul_r304(float a, float b) { return std::isnan(a) ? a + a : psp_mul(a, b); }
static float add_r304(float a, float b) { return std::isnan(a) ? a + a : a + b; }

} // namespace

// Fills the record at a0: a1 kind (half), a2 name (may be null), a3 data to copy (null: zeroed), t0 data size, t1 word,
// t2 / t3 bytes; on the stack a half, a byte, a signed half and the heap the two data blocks come from.
void func_08B3E45C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 kind = argument(ctx, 1);
    const u32 name = argument(ctx, 2);
    const u32 data = argument(ctx, 3);
    const u32 size = argument(ctx, 4);
    const u32 field_10 = argument(ctx, 5);
    const u32 field_14 = argument(ctx, 6) & 0xFFu;
    const u32 field_15 = argument(ctx, 7) & 0xFFu;
    GuestFrame frame(ctx, 0x40u);
    const u32 field_28 = static_cast<u32>(s16_at(rt, frame.at(0x48u)));
    const u32 heap = word(rt, frame.at(0x4Cu));
    const u32 field_8 = u8_at(rt, frame.at(0x44u));
    const u32 field_16 = u16_at(rt, frame.at(0x40u));
    put(rt, frame.at(0u), field_14);
    put(rt, frame.at(4u), field_15);
    put(rt, frame.at(8u), field_28);
    call(rt, ctx, 0x08B3E280u, {object});
    put16(rt, object, kind);
    put8(rt, object + 8u, field_8);
    put(rt, object + 0xCu, size);
    const u32 block = call(rt, ctx, 0x08B2CB18u, {heap, size, 0x10u});
    put(rt, object + 4u, block);
    if (data != 0u) {
        call(rt, ctx, guest::memcpy, {block, data, word(rt, object + 0xCu)});
    } else {
        call(rt, ctx, guest::memset, {block, 0u, word(rt, object + 0xCu)});
    }
    put(rt, object + 0x10u, field_10);
    const u32 second_size = word(rt, object + 0xCu);
    put8(rt, object + 0x14u, word(rt, frame.at(0u)));
    put16(rt, object + 0x16u, field_16);
    put8(rt, object + 0x15u, word(rt, frame.at(4u)));
    put16(rt, object + 0x28u, word(rt, frame.at(8u)));
    const u32 second_block = call(rt, ctx, 0x08B2CB18u, {heap, second_size, 0x10u});
    const u32 length = word(rt, object + 0xCu);
    put(rt, object + 0x58u, second_block);
    call(rt, ctx, guest::memset, {second_block, 0u, length});
    if (name != 0u) call(rt, ctx, 0x08B7C830u, {object + 0x34u, name, 0x20u});
    put(rt, object + 0x5Cu, heap);
}

// (a0 = object, a1 = byte address, a2 / a3 / t0 = values): 0x08B79794(0, 0), 0x08B7BBF4(first), 0x08B79794(0, object+0x10),
// 0x08B7BC8C(byte address, a2, a3, t0), 0x08B79794(0, second) and 0x08B35254(second); clears the byte at the address when
// 0x08B7BC8C gave zero. Returns what 0x08B35254 leaves.
void func_08B61010(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0), byte_address = argument(ctx, 1);
    const u32 arg2 = argument(ctx, 2), arg3 = argument(ctx, 3), arg4 = argument(ctx, 4);
    GuestFrame frame(ctx, 0x20u);
    Saved saved(rt, ctx, frame, {{16u, 0u}, {17u, 4u}, {18u, 8u}, {19u, 0xCu}, {20u, 0x10u}, {21u, 0x14u}});
    const u32 first = call(rt, ctx, 0x08B79794u, {0u, 0u});
    const u32 second = call(rt, ctx, 0x08B7BBF4u, {first});
    call(rt, ctx, 0x08B79794u, {0u, word(rt, object + 0x10u)});
    const u32 result = call(rt, ctx, 0x08B7BC8Cu, {byte_address, arg2, arg3, arg4});
    call(rt, ctx, 0x08B79794u, {0u, second});
    call(rt, ctx, guest::free, {second});
    if (result == 0u) put8(rt, byte_address, 0u);
}

} // namespace st_08B3E45C
} // namespace gt::game

GT_DECOMP(0x08B3E45Cu, gt::game::st_08B3E45C::func_08B3E45C, gt::ReturnKind::Word);
GT_DECOMP(0x08B61010u, gt::game::st_08B3E45C::func_08B61010, gt::ReturnKind::Word);
