// Functions that share the helpers of this file.
#include "gt/types/088A.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088A.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 load_any(Game &game, u32 address) {
    u32 value = 0;
    for (u32 i = 0; i < 4u; ++i) value |= static_cast<u32>(u8_at(game, address + i)) << (8u * i);
    return value;
}

void store_any(Game &game, u32 address, u32 value) {
    for (u32 i = 0; i < 4u; ++i) put8(game, address + i, static_cast<u8>(value >> (8u * i)));
}

} // namespace

// Reads a serialised object (two blocks and an 8-byte tail) and returns the source advanced past it.
GT_FUNCTION(0x088A6C80u, deserialize_car_parameter, Word, (Game &game, Ptr<Object_088A5450> out, Ptr<Object_088A6C80_1> source)) {
    GT_FRAME(0x10u);
    u32 to = out + 0x4u;
    u32 from = source;
    const u32 middle = source + 0x30u;
    do {
        const u32 a = load_any(game, from);
        const u32 b = load_any(game, from + 0x4u);
        const u32 c = load_any(game, from + 0x8u);
        const u32 d = load_any(game, from + 0xCu);
        put(game, to, a);
        put(game, to + 0x4u, b);
        put(game, to + 0x8u, c);
        put(game, to + 0xCu, d);
        from += 0x10u;
        to += 0x10u;
    } while (from != middle);
    to = out + 0x38u;
    from = middle;
    const u32 end = source + 0x4B0u;
    do {
        const u32 a = load_any(game, from);
        const u32 b = load_any(game, from + 0x4u);
        const u32 c = load_any(game, from + 0x8u);
        const u32 d = load_any(game, from + 0xCu);
        put(game, to, a);
        put(game, to + 0x4u, b);
        put(game, to + 0x8u, c);
        put(game, to + 0xCu, d);
        from += 0x10u;
        to += 0x10u;
    } while (from != end);
    const u32 tail = middle + 0x480u;
    const u32 low = load_any(game, tail);
    const u32 high = load_any(game, tail + 0x4u);
    store_any(game, out + 0x4B8u, low);
    store_any(game, out + 0x4B8u + 0x4u, high);
    const u32 size = func_088A6C70(game);
    return source + size;
}

// Reads a serialised object whose 0x180-byte block is stored three times, and returns the source advanced past it.
GT_FUNCTION(0x088A71A4u, read_serialized_data, Word, (Game &game, Ptr<Object_088A5450> self, u32 source)) {
    GT_FRAME(0x10u);
    reset_car_parameter_record(game, self);
    u32 to = self + 0x4u;
    u32 from = source;
    const u32 block = source + 0x30u;
    do {
        const u32 a = load_any(game, from);
        const u32 b = load_any(game, from + 0x4u);
        const u32 c = load_any(game, from + 0x8u);
        const u32 d = load_any(game, from + 0xCu);
        put(game, to, a);
        put(game, to + 0x4u, b);
        put(game, to + 0x8u, c);
        put(game, to + 0xCu, d);
        from += 0x10u;
        to += 0x10u;
    } while (from != block);
    Ptr<Object_0892C9F0> copy = self + 0x38u;
    const u32 end = block + 0x180u;
    for (u32 i = 0; i != 3u; ++i) {
        from = block;
        to = copy;
        do {
            const u32 a = load_any(game, from);
            const u32 b = load_any(game, from + 0x4u);
            const u32 c = load_any(game, from + 0x8u);
            const u32 d = load_any(game, from + 0xCu);
            put(game, to, a);
            put(game, to + 0x4u, b);
            put(game, to + 0x8u, c);
            put(game, to + 0xCu, d);
            from += 0x10u;
            to += 0x10u;
        } while (from != end);
        ++copy;
    }
    const u32 size = func_088A5740(game);
    return source + size;
}

} // namespace gt::game
