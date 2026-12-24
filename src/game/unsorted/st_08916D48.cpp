// Structured rewrites of functions from 08916D48 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08916D48 {

using namespace gt::game::structured;

namespace {

// Builds the stream reader descriptor: its type, the name 0x08D74FDC (static empty string), no limit, and where the value goes.
static void make_reader_r263(Runtime &rt, u32 reader, u32 type, u32 destination) {
    put(rt, reader + 4u, 0x08D74FDCu);
    put(rt, reader + 8u, 0xFFFFFFFFu);
    put(rt, reader + 0xCu, destination);
    put(rt, reader, type);
}

// Destroys a reader descriptor: drops its reference to the name unless it is the static empty string (0x08D74FD0).
static void destroy_reader_r263(Runtime &rt, AllegrexContext &ctx, u32 reader, u32 scratch) {
    const u32 name = word(rt, reader + 4u);
    const u32 header = name - 0xCu;
    put(rt, reader, 0x08CCD990u);
    give(ctx, 0x08CCD990u);
    if (header == 0x08D74FD0u) return;
    const s32 uses = signed_of(call(rt, ctx, 0x08B60804u, {name - 4u, 0xFFFFFFFFu}));
    if (uses <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

// Updates the object's helper (+4) from a source and a provider (virtual +0x6C fills a frame point): re-keys the helper when
// the source's handle (+0xC, virtual +8) changed, averages the provider's point into the helper, and forwards the results to
// an optional receiver (t0). a2 is the flag that gates the whole update.
void func_08916D48(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 flag = argument(ctx, 2);
    const u32 provider = argument(ctx, 3);
    const u32 receiver = argument(ctx, 4);
    GuestFrame frame(ctx, 0x30u);
    if (flag == 0u) return;
    if (provider == 0u) return;
    const u32 helper = self + 4u;
    const u32 handle = word(rt, source + 0xCu);
    if (handle != 0u) {
        const u32 key = call_virtual(rt, ctx, handle, 8u, {handle});
        const bool stale = u8_at(rt, self + 0x14u) == 0u || key != word(rt, self + 0x10u);
        if (stale) {
            call(rt, ctx, 0x0890AF70u, {helper, word(rt, source + 0xCu)});
            put8(rt, self + 0x14u, 1u);
            call(rt, ctx, 0x0890AEC4u, {helper});
            put(rt, self + 0x10u, key);
        }
    }
    const u32 count = call_virtual(rt, ctx, provider, 0x6Cu, {provider, frame.at(0u)});
    const u32 point = call(rt, ctx, 0x0890AF40u, {helper});
    if (count != 0u && point != 0u) {
        const float inverse = 1.0f / static_cast<float>(static_cast<s32>(count + 1u));
        for (u32 i = 0u; i < 3u; ++i) {
            const float sum = float_at(rt, frame.at(4u * i)) + float_at(rt, point + 4u * i);
            put_float(rt, frame.at(4u * i), psp_mul(inverse, sum));
        }
        call(rt, ctx, 0x0890AF48u, {helper, frame.at(0u)});
    } else {
        call(rt, ctx, 0x0890AF48u, {helper, 0u});
    }
    call(rt, ctx, 0x0890AEBCu, {helper}, {float_at(rt, source + 0x1Cu)});
    call(rt, ctx, 0x0890AEB4u, {helper, word(rt, source + 0xCu)});
    if (receiver == 0u) return;
    call(rt, ctx, 0x0890AF20u, {helper, frame.at(0u)});
    call_virtual(rt, ctx, receiver, 8u, {receiver, frame.at(0u)});
    const u32 helper_point = call(rt, ctx, 0x0890AF40u, {helper});
    call_virtual(rt, ctx, receiver, 0xCu, {receiver, helper_point});
}

// (a0 = object): tail-calls the virtual slot +0x44 of the object's vtable with the same arguments.
void func_089260C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 table = word(rt, object);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0x44u), {object, argument(ctx, 1), argument(ctx, 2), argument(ctx, 3)});
}

// 0x089277B4() answers an object; tail-calls its virtual slot +8 with the object.
void func_089277BC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{31u, 0x0u}});
    call(rt, ctx, 0x089277B4u);
    const u32 object = given(ctx);
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + 8u);
    give(ctx, target);
    tail_call(ctx, target, {object});
}

// Prepares the object a0 for a1 bytes with parameter a2: 0x08939F4C runs first; when word(a0 + 0x10) is zero the offset
// (a1 - a1 % 8 + 0x18) is stored at +0xC and a buffer of offset * a2 bytes is allocated (0x08B35DA0) into +0x10, with
// a1 at +4 and a2 at +8. Then 0x08939F54 and the tail call to 0x0893A2AC.
void func_0893A31C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const s32 length = signed_of(argument(ctx, 1));
    const u32 param = argument(ctx, 2);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08939F4Cu, {object});
        const u32 offset = static_cast<u32>(length - length % 8 + 0x18);
        if (word(rt, object + 0x10u) == 0u) {
            put(rt, object + 0xCu, offset);
            const u32 buffer = call(rt, ctx, 0x08B35DA0u, {offset * param});
            put(rt, object + 0x10u, buffer);
            put(rt, object + 4u, argument(ctx, 1));
            put(rt, object + 8u, param);
        }
        call(rt, ctx, 0x08939F54u, {object});
    }
    tail_call(ctx, 0x0893A2ACu, {object});
}

// Weighted sum of squares over `count` (byte at a0 + 0x149D) floats: sum of weight[i] * (x[i]^2 + y[i]^2), x = a1, y = a2,
// weight = a3. Returns (f13 - sum) * f12 + sum.
void func_089424EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 count = u8_at(rt, argument(ctx, 0) + 0x149Du);
    const u32 xs = argument(ctx, 1), ys = argument(ctx, 2), weights = argument(ctx, 3);
    const float scale = float_argument(ctx, 0), target = float_argument(ctx, 1);
    float sum = 0.0f;
    for (u32 index = 0u; index < count; ++index) {
        const float x = float_at(rt, xs + index * 4u);
        const float y = float_at(rt, ys + index * 4u);
        const float weight = float_at(rt, weights + index * 4u);
        sum = sum + weight * (x * x + y * y);
    }
    give_float(ctx, psp_mul(target - sum, scale) + sum);
}

// Reads one field from the stream (a1) through its virtual +8; the value stays in the frame and is not used.
void func_08970938(Runtime &rt, AllegrexContext &ctx) {
    const u32 stream = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 table = word(rt, stream);
    const u32 reader = frame.at(0x8u);
    make_reader_r263(rt, reader, 0x08CCD978u, frame.at(0x4u));
    call_pointer(rt, ctx, word(rt, table + 8u), {stream, reader, table});
    destroy_reader_r263(rt, ctx, reader, frame.at(0u));
}

} // namespace st_08916D48
} // namespace gt::game

GT_DECOMP(0x08916D48u, gt::game::st_08916D48::func_08916D48, gt::ReturnKind::Word);
GT_DECOMP(0x089260C8u, gt::game::st_08916D48::func_089260C8, gt::ReturnKind::Word);
GT_DECOMP(0x089277BCu, gt::game::st_08916D48::func_089277BC, gt::ReturnKind::Word);
GT_DECOMP(0x0893A31Cu, gt::game::st_08916D48::func_0893A31C, gt::ReturnKind::Word);
GT_DECOMP(0x089424ECu, gt::game::st_08916D48::func_089424EC, gt::ReturnKind::Float);
GT_DECOMP(0x08970938u, gt::game::st_08916D48::func_08970938, gt::ReturnKind::Word);
