// The object of 0x120 bytes that keeps the bodies in contact and their solver, made by the two constructors of its holder (the compiler wrote each one twice).
#include "gt/types/08B0.hpp"
#include "gt/types/08B6.hpp"
#include "gt/types/08C4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

namespace gt::game {

using namespace structured;

namespace {

constexpr u32 kWorldBytes = 0x120u;
constexpr u32 kDefaultCount = 0x40u, kDefaultRecords = 0x100u, kDefaultRoom = 0x60u;
constexpr u32 kFilterGuard = 0x08D77330u, kFilter = 0x08D77338u, kFilterMethods = 0x08CD79B0u;  // a static object, made the first time

constexpr float kGravity = -9.8f;
constexpr u32 kSteps = 5u;
constexpr float kSmallestDistance = 2.5e-5f;       // 0.005 squared
constexpr float kSmallestTurn = 0.00121846967f;  // 2 degrees in radians, squared

// A list without nodes: no first nor last one (-1), no free one, and who holds it.
void empty_list(Game &game, u32 list, u32 holder) {
    put16(game, list, 0xFFFFu);
    put16(game, list + 2u, 0xFFFFu);
    put(game, list + 4u, 0u);
    put(game, list + 8u, holder);
}
void empty_vector(Game &game, u32 vector) {
    for (u32 word_of_it = 0u; word_of_it < 3u; ++word_of_it) put(game, vector + 4u * word_of_it, 0u);
}

// Makes the world of `holder` with room for `bodies` bodies and `pairs` pairs (0: 0x40 of each), and goes on with the memory of the holder itself.
void make_world(Game &game, u32 holder, u32 room, u32 bodies, u32 pairs) {
    {
        GT_FRAME(0x40u);
        const u32 body_count = bodies != 0u ? bodies : kDefaultCount;
        const u32 pair_count = pairs != 0u ? pairs : kDefaultCount;
        const u32 record_count = pairs != 0u ? pairs * 4u : kDefaultRecords;
        const u32 world = operator_new(game, kWorldBytes);
        const u32 records = world, order = world + 0x2Cu, islands = world + 0x38u, cells = world + 0x44u, contacts = world + 0x60u, links = world + 0x7Cu, found = world + 0xA8u;
        for (const u32 vector : {records, order, islands, cells, contacts, links, found}) empty_vector(game, vector);
        empty_list(game, records + 0xCu, records);
        empty_list(game, records + 0x1Cu, records);
        empty_list(game, cells + 0xCu, cells);
        empty_list(game, contacts + 0xCu, contacts);
        empty_list(game, links + 0xCu, links);
        empty_list(game, links + 0x1Cu, links);
        reserve_240_byte_records(game, records, body_count);
        reserve_halfword_capacity(game, order, body_count);
        reserve_word_capacity_2(game, found, pair_count);
        reserve_words(game, islands, 2u);
        reserve_eight_byte_records(game, cells, 0x20u);
        reserve_large_records(game, contacts, record_count);
        reserve_six_byte_records(game, links, body_count);

        put(game, world + 0xB4u, 0u);
        put_float(game, world + 0xB8u, kGravity);
        put(game, world + 0xBCu, 0u);
        put(game, world + 0xC0u, 0u);
        put8(game, world + 0xC4u, 0u);
        for (const u32 vector : {0xC8u, 0xD4u, 0xE0u, 0xECu}) empty_vector(game, world + vector);
        put(game, world + 0xF8u, 0u);
        put(game, world + 0x108u, kSteps);
        put_float(game, world + 0x10Cu, kSmallestDistance);
        put_float(game, world + 0x110u, kSmallestTurn);
        put_float(game, world + 0x114u, 0.1f);
        put_float(game, world + 0x118u, 0.1f);
        put_float(game, world + 0x11Cu, 0.5f);
        put(game, holder, world);

        if (u8_at(game, kFilterGuard) == 0u && static_cast<u32>(cxa_guard_acquire(game, kFilterGuard)) != 0u) {
            put(game, kFilter, kFilterMethods);
            cxa_guard_release(game, kFilterGuard);
        }
        put(game, holder + 4u, kFilter);
    }
    func_08B039F8(game, holder, room != 0u ? room : kDefaultRoom, 0x10u);
}

} // namespace

GT_FUNCTION(0x08B04D98u, construct_contact_world, Void, (Game &game, u32 holder, u32 room, u32 bodies, u32 pairs)) {
    make_world(game, holder, room, bodies, pairs);
}
GT_FUNCTION(0x08B05084u, construct_contact_world_2, Void, (Game &game, u32 holder, u32 room, u32 bodies, u32 pairs)) {
    make_world(game, holder, room, bodies, pairs);
}

} // namespace gt::game
