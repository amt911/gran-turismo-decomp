// Structured rewrites of functions from 0888A95C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Initialises a record: a u16 at +0x14, two words at +0x20/+0x24, a 16-word table copied from t0 at +0x28, and a ready byte at +0x11.
GT_FUNCTION(0x0888A95Cu, func_0888A95C, Word, (Game &game, u32 self, u32 half, u32 first, u32 second, u32 source)) {
    put16(game, self + 0x14u, half);
    put(game, self + 0x20u, first);
    put(game, self + 0x24u, second);
    for (u32 i = 0; i != 0x10u; ++i) put(game, self + 0x28u + i * 4u, word(game, source + i * 4u));
    put8(game, self + 0x11u, 1u);
    return 1u;
}

// Builds a message record {0xB, byte at +8, value at +0xC} on the frame and posts it through 0x088936A4(word(self+0x18)); first forwards the
// byte to 0x08891EF8 when the word at +0x1C is 1.
GT_FUNCTION(0x0888B5CCu, func_0888B5CC, Word, (Game &game, u32 self, u32 a1, u32 value)) {
    const u32 byte = a1 & 0xFFu;
    Frame frame(game, 0xB0u);
    if (word(game, self + 0x1Cu) == 1u) func_08891EF8(game, word(game, self + 0x14u), byte);
    put(game, frame.at(0u), 0xBu);
    put8(game, frame.at(8u), byte);
    put(game, frame.at(0xCu), value);
    return func_088936A4(game, word(game, self + 0x18u), frame.at(0u));
}

// Calls 0x088D7744(word(self+4), 1), then posts a record {0x15, first at +8, second at +0xC} through 0x088936A4(word(self+0x18)).
GT_FUNCTION(0x0888BA60u, func_0888BA60, Word, (Game &game, u32 self, u32 first, u32 second)) {
    Frame frame(game, 0xB0u);
    func_088D7744(game, word(game, self + 4u), 1u);
    put(game, frame.at(8u), first);
    put(game, frame.at(0xCu), second);
    put(game, frame.at(0u), 0x15u);
    return func_088936A4(game, word(game, self + 0x18u), frame.at(0u));
}

// owner, index, flag, descriptor, named: builds a record {3, index, flag, pair from 0x088A5EE0(descriptor+8, index, flag, descriptor), name},
// bumps the counter pair at owner->0x34 + 0x1560 + 0x1B0*index and posts the record via 0x088936A4(owner->0x18).
GT_FUNCTION(0x0888BF70u, func_0888BF70, Word, (Game &game, u32 owner, u32 index, u32 a2, u32 descriptor, u32 named)) {
    const u32 flag = a2 != 0u ? 1u : 0u;
    Frame frame(game, 0xB0u);
    put(game, frame.at(0u), 3u);
    put8(game, frame.at(0xCu), flag);
    put(game, frame.at(8u), index);
    const u64 pair = CarParameter_car_code(game, descriptor + 8u);
    put(game, frame.at(0x10u), static_cast<u32>(pair));
    put(game, frame.at(0x14u), static_cast<u32>(pair >> 32));
    if (named != 0u) {
        const u32 name = func_08896FB8(game, named + 0x20u);
        func_08B7C830(game, frame.at(0x18u), name, 0x80u);
    } else {
        put8(game, frame.at(0x18u), 0u);
    }
    const u32 counters = word(game, owner + 0x34u);
    const u32 slot = counters + index * 0x1B0u + 0x1560u;
    if (counters != 0u) {
        const u32 first = u16_at(game, slot);
        const u32 second = u16_at(game, slot + 4u);
        put16(game, slot + 2u, second);
        put16(game, slot, first + 1u);
    }
    return func_088936A4(game, word(game, owner + 0x18u), frame.at(0u));
}

// self, key, flag, descriptor, text_holder: builds a {2, key, flag, pair from 0x088A5EE0(descriptor+8, key, flag, descriptor), text} record,
// posts it via 0x088936A4(self->0x18), then calls the virtual +0x10 with 0 on the object 0x088DA588(self->4, key) when non-null.
GT_FUNCTION(0x0888CFCCu, func_0888CFCC, Word, (Game &game, u32 self, u32 key, u32 a2, u32 descriptor, u32 text_holder)) {
    const u32 flag = a2 != 0u ? 1u : 0u;
    Frame frame(game, 0xB0u);
    put(game, frame.at(0u), 2u);
    put(game, frame.at(8u), key);
    put8(game, frame.at(0xCu), flag);
    const u64 pair = CarParameter_car_code(game, descriptor + 8u);
    put(game, frame.at(0x10u), static_cast<u32>(pair));
    put(game, frame.at(0x14u), static_cast<u32>(pair >> 32));
    if (text_holder != 0u) {
        const u32 text = func_08896FB8(game, text_holder + 0x20u);
        func_08B7C830(game, frame.at(0x18u), text, 0x80u);
    } else {
        put8(game, frame.at(0x18u), 0u);
    }
    func_088936A4(game, word(game, self + 0x18u), frame.at(0u));
    const u32 object = func_088DA588(game, word(game, self + 4u), key);
    if (object != 0u) return call_virtual(game, object, 0x10u, {object, 0u}).v0;
    return object;
}

// self, a, b, c, d: with a live session (self->4->0x630) whose message 0x0889414C(self->0xC) is kind 9 and not past the session count, calls
// 0x0888D088(self, a, b, race->0x74, 1); otherwise posts a {0xE, b, c, d} record through 0x088936A4(self->0x18).
GT_FUNCTION(0x0888D20Cu, func_0888D20C, Void, (Game &game, u32 self, u32 first, u32 second, u32 third, u32 fourth)) {
    Frame frame(game, 0xC0u);
    const u32 session = word(game, word(game, self + 4u) + 0x630u);
    if (session != 0u) {
        const u32 message = func_0889414C(game, word(game, self + 0xCu));
        if (word(game, message) == 9u && !(signed_of(word(game, session + 0x1Cu)) < signed_of(word(game, message + 4u)))) {
            const u32 race = func_088DA788(game, word(game, self + 4u), second);
            func_0888D088(game, self, first, second, word(game, race + 0x74u), 1u);
            return;
        }
    }
    put(game, frame.at(0u), 0xEu);
    put(game, frame.at(8u), second);
    put(game, frame.at(0xCu), third);
    put(game, frame.at(0x10u), fourth);
    func_088936A4(game, word(game, self + 0x18u), frame.at(0u));
}

} // namespace gt::game
