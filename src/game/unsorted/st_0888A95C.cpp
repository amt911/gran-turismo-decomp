// Structured rewrites of functions from 0888A95C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0888A95C {

using namespace gt::game::structured;

// Initialises a record: a u16 at +0x14, two words at +0x20/+0x24, a 16-word table copied from t0 at +0x28, and a ready byte at +0x11.
void func_0888A95C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 half = argument(ctx, 1);
    const u32 first = argument(ctx, 2);
    const u32 second = argument(ctx, 3);
    const u32 source = argument(ctx, 4);
    put16(rt, self + 0x14u, half);
    put(rt, self + 0x20u, first);
    put(rt, self + 0x24u, second);
    for (u32 i = 0; i != 0x10u; ++i) put(rt, self + 0x28u + i * 4u, word(rt, source + i * 4u));
    put8(rt, self + 0x11u, 1u);
    give(ctx, 1u);
}

// Builds a message record {0xB, byte at +8, value at +0xC} on the frame and posts it through 0x088936A4(word(self+0x18)); first forwards the
// byte to 0x08891EF8 when the word at +0x1C is 1.
void func_0888B5CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 byte = argument(ctx, 1) & 0xFFu;
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0xB0u);
    if (word(rt, self + 0x1Cu) == 1u) call(rt, ctx, 0x08891EF8u, {word(rt, self + 0x14u), byte});
    put(rt, frame.at(0u), 0xBu);
    put8(rt, frame.at(8u), byte);
    put(rt, frame.at(0xCu), value);
    call(rt, ctx, 0x088936A4u, {word(rt, self + 0x18u), frame.at(0u)});
}

// Builds an 0x13 record with a 64-bit tick count and a millisecond duration (a3 / 1000.0f), converts the ticks to seconds through 0x08B6EF68 and
// posts the record via 0x088936A4(word(self+0x18)).
void func_0888B980(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 low = argument(ctx, 1);
    const u32 high = argument(ctx, 2);
    const s32 milliseconds = signed_of(argument(ctx, 3));
    const u32 extra = argument(ctx, 4);
    GuestFrame frame(ctx, 0xB0u);
    const float length = static_cast<float>(milliseconds) / 1000.0f;
    const u32 source = word(rt, self + 4u);
    put(rt, frame.at(0x10u), extra);
    put(rt, frame.at(0xCu), high);
    put(rt, frame.at(8u), low);
    put(rt, frame.at(0u), 0x13u);
    put_float(rt, frame.at(0x14u), length);
    const GuestResult count = call_full(rt, ctx, 0x088D9C70u, {source, low, high, static_cast<u32>(milliseconds), extra});
    float ticks;
    if (static_cast<s32>(call(rt, ctx, 0x08B6EE4Cu, {count.v0, count.v1, 0u, 0u})) > 0) {
        ticks = call_float(rt, ctx, 0x08B6EF68u, {count.v0, count.v1});
    } else {
        const u32 half_low = count.v0 >> 1 | count.v1 << 31;
        const u32 half_high = count.v1 >> 1;
        ticks = call_float(rt, ctx, 0x08B6EF68u, {half_low, half_high}) * 2.0f;
    }
    const float seconds = ticks / 1000.0f;
    const u32 sink = word(rt, self + 0x18u);
    put_float(rt, frame.at(0x18u), seconds);
    call(rt, ctx, 0x088936A4u, {sink, frame.at(0u)});
}

// Calls 0x088D7744(word(self+4), 1), then posts a record {0x15, first at +8, second at +0xC} through 0x088936A4(word(self+0x18)).
void func_0888BA60(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    GuestFrame frame(ctx, 0xB0u);
    call(rt, ctx, 0x088D7744u, {word(rt, self + 4u), 1u});
    put(rt, frame.at(8u), first);
    put(rt, frame.at(0xCu), second);
    put(rt, frame.at(0u), 0x15u);
    call(rt, ctx, 0x088936A4u, {word(rt, self + 0x18u), frame.at(0u)});
}

// owner, index, flag, descriptor, named: builds a record {3, index, flag, pair from 0x088A5EE0(descriptor+8, index, flag, descriptor), name},
// bumps the counter pair at owner->0x34 + 0x1560 + 0x1B0*index and posts the record via 0x088936A4(owner->0x18).
void func_0888BF70(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 flag = argument(ctx, 2) != 0u ? 1u : 0u;
    const u32 descriptor = argument(ctx, 3);
    const u32 named = argument(ctx, 4);
    GuestFrame frame(ctx, 0xB0u);
    put(rt, frame.at(0u), 3u);
    put8(rt, frame.at(0xCu), flag);
    put(rt, frame.at(8u), index);
    const GuestResult pair = call_full(rt, ctx, 0x088A5EE0u, {descriptor + 8u, index, flag, descriptor});
    put(rt, frame.at(0x10u), pair.v0);
    put(rt, frame.at(0x14u), pair.v1);
    if (named != 0u) {
        const u32 name = call(rt, ctx, 0x08896FB8u, {named + 0x20u});
        call(rt, ctx, 0x08B7C830u, {frame.at(0x18u), name, 0x80u});
    } else {
        put8(rt, frame.at(0x18u), 0u);
    }
    const u32 counters = word(rt, owner + 0x34u);
    const u32 slot = counters + index * 0x1B0u + 0x1560u;
    if (counters != 0u) {
        const u32 first = u16_at(rt, slot);
        const u32 second = u16_at(rt, slot + 4u);
        put16(rt, slot + 2u, second);
        put16(rt, slot, first + 1u);
    }
    call(rt, ctx, 0x088936A4u, {word(rt, owner + 0x18u), frame.at(0u)});
}

// self, key, flag, descriptor, text_holder: builds a {2, key, flag, pair from 0x088A5EE0(descriptor+8, key, flag, descriptor), text} record,
// posts it via 0x088936A4(self->0x18), then calls the virtual +0x10 with 0 on the object 0x088DA588(self->4, key) when non-null.
void func_0888CFCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 flag = argument(ctx, 2) != 0u ? 1u : 0u;
    const u32 descriptor = argument(ctx, 3);
    const u32 text_holder = argument(ctx, 4);
    GuestFrame frame(ctx, 0xB0u);
    put(rt, frame.at(0u), 2u);
    put(rt, frame.at(8u), key);
    put8(rt, frame.at(0xCu), flag);
    const GuestResult pair = call_full(rt, ctx, 0x088A5EE0u, {descriptor + 8u, key, flag, descriptor});
    put(rt, frame.at(0x10u), pair.v0);
    put(rt, frame.at(0x14u), pair.v1);
    if (text_holder != 0u) {
        const u32 text = call(rt, ctx, 0x08896FB8u, {text_holder + 0x20u});
        call(rt, ctx, 0x08B7C830u, {frame.at(0x18u), text, 0x80u});
    } else {
        put8(rt, frame.at(0x18u), 0u);
    }
    call(rt, ctx, 0x088936A4u, {word(rt, self + 0x18u), frame.at(0u)});
    const u32 object = call(rt, ctx, 0x088DA588u, {word(rt, self + 4u), key});
    if (object != 0u) call_virtual(rt, ctx, object, 0x10u, {object, 0u});
}

// self, a, b, c, d: with a live session (self->4->0x630) whose message 0x0889414C(self->0xC) is kind 9 and not past the session count, calls
// 0x0888D088(self, a, b, race->0x74, 1); otherwise posts a {0xE, b, c, d} record through 0x088936A4(self->0x18).
void func_0888D20C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    const u32 fourth = argument(ctx, 4);
    GuestFrame frame(ctx, 0xC0u);
    const u32 session = word(rt, word(rt, self + 4u) + 0x630u);
    if (session != 0u) {
        const u32 message = call(rt, ctx, 0x0889414Cu, {word(rt, self + 0xCu)});
        if (word(rt, message) == 9u && !(signed_of(word(rt, session + 0x1Cu)) < signed_of(word(rt, message + 4u)))) {
            const u32 race = call(rt, ctx, 0x088DA788u, {word(rt, self + 4u), second});
            call(rt, ctx, 0x0888D088u, {self, first, second, word(rt, race + 0x74u), 1u});
            return;
        }
    }
    put(rt, frame.at(0u), 0xEu);
    put(rt, frame.at(8u), second);
    put(rt, frame.at(0xCu), third);
    put(rt, frame.at(0x10u), fourth);
    call(rt, ctx, 0x088936A4u, {word(rt, self + 0x18u), frame.at(0u)});
}

} // namespace st_0888A95C
} // namespace gt::game

GT_DECOMP(0x0888A95Cu, gt::game::st_0888A95C::func_0888A95C, gt::ReturnKind::Word);
GT_DECOMP(0x0888B5CCu, gt::game::st_0888A95C::func_0888B5CC, gt::ReturnKind::Word);
GT_DECOMP(0x0888B980u, gt::game::st_0888A95C::func_0888B980, gt::ReturnKind::Word);
GT_DECOMP(0x0888BA60u, gt::game::st_0888A95C::func_0888BA60, gt::ReturnKind::Word);
GT_DECOMP(0x0888BF70u, gt::game::st_0888A95C::func_0888BF70, gt::ReturnKind::Word);
GT_DECOMP(0x0888CFCCu, gt::game::st_0888A95C::func_0888CFCC, gt::ReturnKind::Word);
GT_DECOMP(0x0888D20Cu, gt::game::st_0888A95C::func_0888D20C, gt::ReturnKind::Void);
