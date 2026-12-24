// Structured rewrites of functions from 0896B750 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0896B750 {

using namespace gt::game::structured;

namespace {

// Has the stream object fill a temporary string (and the byte value beside it) through its virtual +8, then drops the
// string's body again. Returns that byte; the frame is the caller's 0x30 bytes.
static u32 read_stream_byte_563(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 stream) {
    const u32 emptyBody = 0x08D74FD0u;
    put(rt, frame.at(8u), emptyBody + 0xCu);
    put(rt, frame.at(0xCu), 0xFFFFFFFFu);
    put(rt, frame.at(0x10u), frame.at(1u));
    put(rt, frame.at(4u), 0x08CCD9C0u);
    call_virtual(rt, ctx, stream, 8u, {stream, frame.at(4u), word(rt, stream)});
    const u32 data = word(rt, frame.at(8u));
    const u32 body = data - 0xCu;
    put(rt, frame.at(4u), 0x08CCD990u);
    give(ctx, 0x08CCD990u);
    if (body != emptyBody) {
        const s32 references = signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu}));
        if (references <= 0) call(rt, ctx, 0x08B8542Cu, {body, frame.at(0u)});
    }
    return u8_at(rt, frame.at(1u));
}

} // namespace

// Calls 0x0896A35C(object, 0, 0, 0, &out) and stores out times the float argument at object+0xC0; sets flag bit 20 at +0xE0.
void func_0896B750(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const float factor = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x0896A35Cu, {object, 0u, 0u, 0u, frame.at(0u)});
    const float scaled = psp_mul(float_at(rt, frame.at(0u)), factor);
    put(rt, object + 0xE0u, word(rt, object + 0xE0u) | 0x00100000u);
    put_float(rt, object + 0xC0u, scaled);
    give(ctx, 0x00100000u);
}

// Gets a total from 0x0896A35C(object, 0, 0, &total, 0) and returns object+0xBC divided by it, or 0 unless it is positive.
void func_0896B97C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x0896A35Cu, {object, 0u, 0u, frame.at(0u), 0u});
    const float total = float_at(rt, frame.at(0u));
    float ratio = 0.0f;
    if (0.0f < total) ratio = float_at(rt, object + 0xBCu) / total;
    give_float(ctx, ratio);
}

// Reads a byte from the stream (argument 1) and hands it to 0x0896A824 for the object (argument 0).
void func_08972420(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 stream = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 value = read_stream_byte_563(rt, ctx, frame, stream);
    call(rt, ctx, 0x0896A824u, {object, value});
}

// Reads a byte from the stream (argument 1) and hands it to 0x08965DDC for the object (argument 0).
void func_08972AB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 stream = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 value = read_stream_byte_563(rt, ctx, frame, stream);
    call(rt, ctx, 0x08965DDCu, {object, value});
}

// Constructor: runs the base 0x08A76ACC on the object, sets its vtable, clears +0x18/+0x20/+0x24 and sets the byte +0x14.
void func_08973BE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A76ACCu, {object});
    put(rt, object, 0x08CBA718u);
    put(rt, object + 0x20u, 0u);
    put(rt, object + 0x24u, 0u);
    put8(rt, object + 0x14u, 1u);
    put(rt, object + 0x18u, 0u);
    give(ctx, 1u);
}

// Address of +0x28 in a 48-byte entry of the table at object+0xA8: entry +0xA4, counted from the end (virtual +0x1C8
// gives the count) when the byte +0x8C is set.
void func_08974718(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    u32 index;
    if (u8_at(rt, object + 0x8Cu) != 0u) {
        const u32 count = call_virtual(rt, ctx, object, 0x1C8u, {object});
        index = count - word(rt, object + 0xA4u) - 1u;
    } else {
        index = word(rt, object + 0xA4u);
    }
    give(ctx, word(rt, object + 0xA8u) + index * 48u + 0x28u);
}

// Address of +0x20 in a 48-byte entry of the table at object+0xA8: entry +0xA4, counted from the end (virtual +0x1C8
// gives the count) when the byte +0x8C is set.
void func_089749A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    u32 index;
    if (u8_at(rt, object + 0x8Cu) != 0u) {
        const u32 count = call_virtual(rt, ctx, object, 0x1C8u, {object});
        index = count - word(rt, object + 0xA4u) - 1u;
    } else {
        index = word(rt, object + 0xA4u);
    }
    give(ctx, word(rt, object + 0xA8u) + index * 48u + 0x20u);
}

// Destructor: restores the two vtables (+0, +0x38), runs 0x08BE5BC0 on the words +0xA8/+0xAC, frees the block +0xA8
// and finishes with the base 0x089D8D30.
void func_08974E9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 first = word(rt, object + 0xA8u);
    const u32 second = word(rt, object + 0xACu);
    put(rt, object, 0x08CCCF88u);
    put(rt, object + 0x38u, 0x08CCD174u);
    call(rt, ctx, 0x08BE5BC0u, {first, second, frame.at(0u)});
    const u32 block = word(rt, object + 0xA8u);
    give(ctx, block);
    if (block != 0u) call(rt, ctx, guest::free, {block});
    call(rt, ctx, 0x089D8D30u, {object});
}

// Copies the four floats at object+0x1C8..0x1D4 to the four pointer arguments that follow the object.
void func_089772F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    for (u32 i = 0u; i < 4u; ++i) {
        put(rt, argument(ctx, i + 1u), word(rt, object + 0x1C8u + i * 4u));
    }
}

// Passes the second argument on to the callback at object+0x1AC, when one is set.
void func_08977658(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 callback = word(rt, object + 0x1ACu);
    if (callback != 0u) tail_call(ctx, callback, {value});
}

// Static set-up for (1, 0xFFFF) only: runs 0x08A92114 on a table of 0x210, then tail calls 0x08B2095C.
void func_089776D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 initialize = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        if (initialize != 1u) {
            give(ctx, 1u);
            return;
        }
        give(ctx, 0xFFFFu);
        if (priority != 0xFFFFu) return;
        call(rt, ctx, 0x08A92114u, {0x08CF404Cu, 0x08CA2F48u, 0x210u, 0x08977228u, 0x0897A238u, 0x0897724Cu});
    }
    tail_call(ctx, 0x08B2095Cu, {0x08CF4068u, 0x08C8BDACu, 2u});
}

} // namespace st_0896B750
} // namespace gt::game

GT_DECOMP(0x0896B750u, gt::game::st_0896B750::func_0896B750, gt::ReturnKind::Word);
GT_DECOMP(0x0896B97Cu, gt::game::st_0896B750::func_0896B97C, gt::ReturnKind::Float);
GT_DECOMP(0x08972420u, gt::game::st_0896B750::func_08972420, gt::ReturnKind::Word);
GT_DECOMP(0x08972AB0u, gt::game::st_0896B750::func_08972AB0, gt::ReturnKind::Word);
GT_DECOMP(0x08973BE0u, gt::game::st_0896B750::func_08973BE0, gt::ReturnKind::Word);
GT_DECOMP(0x08974718u, gt::game::st_0896B750::func_08974718, gt::ReturnKind::Word);
GT_DECOMP(0x089749A4u, gt::game::st_0896B750::func_089749A4, gt::ReturnKind::Word);
GT_DECOMP(0x08974E9Cu, gt::game::st_0896B750::func_08974E9C, gt::ReturnKind::Word);
GT_DECOMP(0x089772F4u, gt::game::st_0896B750::func_089772F4, gt::ReturnKind::Word);
GT_DECOMP(0x08977658u, gt::game::st_0896B750::func_08977658, gt::ReturnKind::Word);
GT_DECOMP(0x089776D8u, gt::game::st_0896B750::func_089776D8, gt::ReturnKind::Word);
