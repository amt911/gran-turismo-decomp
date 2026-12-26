// Structured rewrites of functions from 0896B750 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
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

// Copies the four floats at object+0x1C8..0x1D4 to the four pointer arguments that follow the object.
void func_089772F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    for (u32 i = 0u; i < 4u; ++i) {
        put(rt, argument(ctx, i + 1u), word(rt, object + 0x1C8u + i * 4u));
    }
}

} // namespace st_0896B750
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0896B750;

// Calls 0x0896A35C(object, 0, 0, 0, &out) and stores out times the float argument at object+0xC0; sets flag bit 20 at +0xE0.
GT_FUNCTION(0x0896B750u, func_0896B750, Word, (Game &game, u32 object, float factor)) {
    Frame frame(game, 0x30u);
    func_0896A35C(game, object, 0u, 0u, 0u, frame.at(0u));
    const float scaled = psp_mul(float_at(game, frame.at(0u)), factor);
    put(game, object + 0xE0u, word(game, object + 0xE0u) | 0x00100000u);
    put_float(game, object + 0xC0u, scaled);
    return 0x00100000u;
}

// Gets a total from 0x0896A35C(object, 0, 0, &total, 0) and returns object+0xBC divided by it, or 0 unless it is positive.
GT_FUNCTION(0x0896B97Cu, func_0896B97C, Float, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    func_0896A35C(game, object, 0u, 0u, frame.at(0u), 0u);
    const float total = float_at(game, frame.at(0u));
    float ratio = 0.0f;
    if (0.0f < total) ratio = float_at(game, object + 0xBCu) / total;
    return ratio;
}

// Reads a byte from the stream (argument 1) and hands it to 0x0896A824 for the object (argument 0).
GT_FUNCTION(0x08972420u, func_08972420, Void, (Game &game, u32 object, u32 stream)) {
    Frame frame(game, 0x30u);
    const u32 value = read_stream_byte_563(game.rt, game.ctx, frame, stream);
    func_0896A824(game, object, value);
}

// Reads a byte from the stream (argument 1) and hands it to 0x08965DDC for the object (argument 0).
GT_FUNCTION(0x08972AB0u, func_08972AB0, Word, (Game &game, u32 object, u32 stream)) {
    Frame frame(game, 0x30u);
    const u32 value = read_stream_byte_563(game.rt, game.ctx, frame, stream);
    return func_08965DDC(game, object, value);
}

// Constructor: runs the base 0x08A76ACC on the object, sets its vtable, clears +0x18/+0x20/+0x24 and sets the byte +0x14.
GT_FUNCTION(0x08973BE0u, func_08973BE0, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    func_08A76ACC(game, object);
    put(game, object, 0x08CBA718u);
    put(game, object + 0x20u, 0u);
    put(game, object + 0x24u, 0u);
    put8(game, object + 0x14u, 1u);
    put(game, object + 0x18u, 0u);
    return 1u;
}

// Address of +0x28 in a 48-byte entry of the table at object+0xA8: entry +0xA4, counted from the end (virtual +0x1C8
// gives the count) when the byte +0x8C is set.
GT_FUNCTION(0x08974718u, func_08974718, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    u32 index;
    if (u8_at(game, object + 0x8Cu) != 0u) {
        const u32 count = call_virtual(game, object, 0x1C8u, {object}).v0;
        index = count - word(game, object + 0xA4u) - 1u;
    } else {
        index = word(game, object + 0xA4u);
    }
    return word(game, object + 0xA8u) + index * 48u + 0x28u;
}

// Address of +0x20 in a 48-byte entry of the table at object+0xA8: entry +0xA4, counted from the end (virtual +0x1C8
// gives the count) when the byte +0x8C is set.
GT_FUNCTION(0x089749A4u, func_089749A4, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    u32 index;
    if (u8_at(game, object + 0x8Cu) != 0u) {
        const u32 count = call_virtual(game, object, 0x1C8u, {object}).v0;
        index = count - word(game, object + 0xA4u) - 1u;
    } else {
        index = word(game, object + 0xA4u);
    }
    return word(game, object + 0xA8u) + index * 48u + 0x20u;
}

// Destructor: restores the two vtables (+0, +0x38), runs 0x08BE5BC0 on the words +0xA8/+0xAC, frees the block +0xA8
// and finishes with the base 0x089D8D30.
GT_FUNCTION(0x08974E9Cu, func_08974E9C, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    const u32 first = word(game, object + 0xA8u);
    const u32 second = word(game, object + 0xACu);
    put(game, object, 0x08CCCF88u);
    put(game, object + 0x38u, 0x08CCD174u);
    func_08BE5BC0(game, first, second, frame.at(0u));
    const u32 block = word(game, object + 0xA8u);
    if (block != 0u) gt_libc_free(game, block);
    return func_089D8D30(game, object);
}

// Passes the second argument on to the callback at object+0x1AC, when one is set.
GT_FUNCTION(0x08977658u, func_08977658, Void, (Game &game, u32 object, u32 value)) {
    const u32 callback = word(game, object + 0x1ACu);
    if (callback != 0u) call_address(game, callback, {value});
}

// Static set-up for (1, 0xFFFF) only: runs 0x08A92114 on a table of 0x210, then tail calls 0x08B2095C.
GT_FUNCTION(0x089776D8u, func_089776D8, Void, (Game &game, u32 initialize, u32 priority)) {
    {
        Frame frame(game, 0x10u);
        if (initialize != 1u) {
            return;
        }
        if (priority != 0xFFFFu) return;
        func_08A92114(game, 0x08CF404Cu, 0x08CA2F48u, 0x210u, 0x08977228u, 0x0897A238u, 0x0897724Cu);
    }
    func_08B2095C(game, 0x08CF4068u, 0x08C8BDACu, 2u);
}

} // namespace gt::game

GT_DECOMP(0x089772F4u, gt::game::st_0896B750::func_089772F4, gt::ReturnKind::Word);
