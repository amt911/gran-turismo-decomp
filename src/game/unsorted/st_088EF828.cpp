// Structured rewrites of functions from 088EF828 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088EF828 {

using namespace gt::game::structured;

// a0 = self, a1 = object, a2 = extra, f12 = scale: asks object->vtable[0x1C]() for a handle, has the handle's virtual
// slot 8 fill a 0x44-tagged descriptor in the frame, then calls 0x08B4A430(-frame[0x34], frame[0x38]).
void func_088F1000(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    const u32 extra = argument(ctx, 2);
    const float scale = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x80u);
    const Saved saved(rt, ctx, frame, {{16u, 0x60u}, {17u, 0x64u}, {18u, 0x68u}, {20u, 0x70u}, {31u, 0x6Cu}});
    const u32 handle = call_virtual(rt, ctx, object, 0x1Cu, {object});
    put(rt, frame.at(0x0u), 0x44u);
    put(rt, frame.at(0x4u), 0u);
    put(rt, frame.at(0x8u), extra);
    put(rt, frame.at(0xCu), self);
    put_float(rt, frame.at(0x10u), scale);
    put(rt, frame.at(0x14u), 0u);
    call_virtual(rt, ctx, handle, 0x8u, {handle, object, frame.at(0x0u)});
    call_full(rt, ctx, 0x08B4A430u, {}, {-float_at(rt, frame.at(0x34u)), float_at(rt, frame.at(0x38u))});
}

// a0 = object: fills two floats at frame[0] and frame[4] with 0x08B498AC(frame + 4, frame, object->0x34), then returns
// f0 = object->0x24 * frame[0] + object->0x28 * frame[4].
void func_088F121C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    call_full(rt, ctx, 0x08B498ACu, {frame.at(4u), frame.at(0u)}, {float_at(rt, self + 0x34u)});
    const float first = float_at(rt, frame.at(0u));
    const float second = float_at(rt, frame.at(4u));
    give_float(ctx, float_at(rt, self + 0x24u) * first + float_at(rt, self + 0x28u) * second);
}

} // namespace st_088EF828
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088EF828;

// Copies the 0x90-byte halfword table at 0x08CDD650 to a0 (16-byte word blocks when both are 4-aligned, else 8-byte
// halfword blocks), then writes the halfword just past the table at a0 + 0x90 and returns it.
GT_FUNCTION(0x088EF828u, func_088EF828, Word, (Game &game, u32 dst)) {
    const u32 table = 0x08CDD650u;
    const u32 end = table + 0x90u;
    u32 out = dst;
    if (((dst | table) & 3u) != 0u) {
        for (u32 in = table; in != end; in += 8u, out += 8u) {
            put16(game, out, u16_at(game, in));
            put16(game, out + 2u, u16_at(game, in + 2u));
            put16(game, out + 4u, u16_at(game, in + 4u));
            put16(game, out + 6u, u16_at(game, in + 6u));
        }
    } else {
        for (u32 in = table; in != end; in += 0x10u, out += 0x10u) {
            put(game, out, word(game, in));
            put(game, out + 4u, word(game, in + 4u));
            put(game, out + 8u, word(game, in + 8u));
            put(game, out + 0xCu, word(game, in + 0xCu));
        }
    }
    const u32 tail = u16_at(game, end);
    put16(game, out, tail);
    return tail;
}

// Forwards (a1, a2, a3, t0 & 0xFF) to 0x088DA6A8.
GT_FUNCTION(0x088F0F24u, func_088F0F24, Void, (Game &game, u32, u32 a1, u32 a2, u32 a3, u32 a4)) {
    Frame frame(game, 0x10u);
    func_088DA6A8(game, a1, a2, a3, a4 & 0xFFu);
}

// a0 = object: installs the vtable 0x08CC3B48, calls 0x088F1C98(object), destroys the held member at +0xC through its
// first virtual slot (passing +8) and clears +8/+0xC, then installs 0x08CBF518 and tail-calls 0x08B64654(object).
GT_FUNCTION(0x088F1CC0u, func_088F1CC0, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        put(game, self, 0x08CC3B48u);
        func_088F1C98(game, self);
        const u32 held = word(game, self + 0xCu);
        if (held != 0u) {
            call_virtual(game, held, 0u, {held, word(game, self + 8u)});
            put(game, self + 0xCu, 0u);
            put(game, self + 8u, 0u);
        }
        put(game, self, 0x08CBF518u);
    }
    func_08B64654(game, self);
}

// a0 = object: installs the vtable 0x08CC3B48, calls 0x088F1C98(object), destroys the held member at +0xC through its
// first virtual slot (passing +8) and clears +8/+0xC, then installs 0x08CBF518 (also the result).
GT_FUNCTION(0x088F200Cu, func_088F200C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    put(game, self, 0x08CC3B48u);
    func_088F1C98(game, self);
    const u32 held = word(game, self + 0xCu);
    if (held != 0u) {
        call_virtual(game, held, 0u, {held, word(game, self + 8u)});
        put(game, self + 8u, 0u);
        put(game, self + 0xCu, 0u);
    }
    put(game, self, 0x08CBF518u);
    return 0x08CBF518u;
}

// a1 = record: rotates its six floats at +0x18..+0x2C back by two, then tail-calls 0x088F2F90(a0, a1, 0x08C8A2A0 +
// (a3 << 5), a2, a2, 4) with a3 as the new table base.
GT_FUNCTION(0x088F3254u, func_088F3254, Void, (Game &game, u32 a0, u32 record, u32 old_a2, u32 a3)) {
    const u32 table = 0x08C8A2A0u + (a3 << 5);
    const float at_18 = float_at(game, record + 0x18u);
    const float at_1c = float_at(game, record + 0x1Cu);
    const float at_20 = float_at(game, record + 0x20u);
    const float at_24 = float_at(game, record + 0x24u);
    const float at_28 = float_at(game, record + 0x28u);
    const float at_2c = float_at(game, record + 0x2Cu);
    put_float(game, record + 0x2Cu, at_20);
    put_float(game, record + 0x18u, at_24);
    put_float(game, record + 0x1Cu, at_28);
    put_float(game, record + 0x20u, at_2c);
    put_float(game, record + 0x24u, at_18);
    put_float(game, record + 0x28u, at_1c);
    func_088F2F90(game, a0, record, table, old_a2, old_a2, 4u);
}

// (a0, a1, a2, a3, t0): calls 0x088F4AB8(a0, a1, a2, a3, t0), then tail-calls 0x088F4C70(a0, a1, a2, t0).
GT_FUNCTION(0x088F553Cu, func_088F553C, Void, (Game &game, u32 self, u32 first, u32 second, u32 third, u32 fourth)) {
    {
        Frame frame(game, 0x20u);
        const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
        func_088F4AB8(game, self, first);
    }
    func_088F4C70(game, self, first, second, fourth);
}

// a0 = out (two words): allocates a 0x828-byte object with 0x08B62344, initialises its vtable and self-pointers, stores
// it at out[0] and its static companion at out[1] (initialising the guarded static once), then tail-calls 0x088F574C.
GT_FUNCTION(0x088F5670u, func_088F5670, Void, (Game &game, u32 out)) {
    const u32 guard = 0x08D76128u, holder = 0x08D76130u;
    {
        Frame frame(game, 0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
        const u32 p = static_cast<u32>(func_08B62344(game, 0x828u));
        put(game, p + 0x404u, 0u);
        put(game, p + 0x80Cu, 0u);
        put(game, p + 0x810u, 0x08CC3DF0u);
        put(game, p + 0x408u, 0x08CC3BA8u);
        put(game, p, 0x08CC3BA8u);
        put(game, p + 0x81Cu, 0x12345678u);
        put(game, p + 0x814u, p + 0x408u);
        put(game, p + 0x820u, 0u);
        put(game, p + 0x818u, p);
        put8(game, p + 0x824u, 1u);
        put(game, out, p);
        if (u8_at(game, guard) == 0u) {
            if (static_cast<u32>(func_08B6441C(game, guard)) != 0u) {
                put(game, holder, 0x08CC3E20u);
                func_08B64494(game, guard);
            }
        }
        put(game, out + 4u, holder);
    }
    func_088F574C(game);
}

} // namespace gt::game

GT_DECOMP(0x088F1000u, gt::game::st_088EF828::func_088F1000, gt::ReturnKind::Word);
GT_DECOMP(0x088F121Cu, gt::game::st_088EF828::func_088F121C, gt::ReturnKind::Word);
