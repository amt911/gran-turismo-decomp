// Functions that share the helpers of this file.
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/088D.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void copy_words(Game &game, u32 source, u32 destination, u32 bytes) {
    for (u32 at = 0u; at != bytes; at += 4u) put(game, destination + at, word(game, source + at));
}

void copy_halves(Game &game, u32 source, u32 destination, u32 bytes) {
    for (u32 at = 0u; at != bytes; at += 2u)
        put16(game, destination + at, u16_at(game, source + at));
}

void copy_record(Game &game, u32 holder, u32 source_slot) {
    copy_words(game, word(game, source_slot), word(game, holder), 0x60u);

    u32 source = word(game, source_slot) + 0x60u;
    u32 destination = word(game, holder) + 0x60u;
    if (((source | destination) & 3u) == 0u) copy_words(game, source, destination, 0x20u);
    else copy_halves(game, source, destination, 0x20u);
    put16(game, destination + 0x20u, u16_at(game, source + 0x20u));

    source = word(game, source_slot) + 0x82u;
    destination = word(game, holder) + 0x82u;
    if (((source | destination) & 3u) == 0u) {
        copy_words(game, source, destination, 0x90u);
        put(game, destination + 0x90u, word(game, source + 0x90u));
    } else {
        copy_halves(game, source, destination, 0x90u);
        // The last four bytes: the halfword at +2 is read and written before the one at +0.
        put16(game, destination + 0x92u, u16_at(game, source + 0x92u));
        put16(game, destination + 0x90u, u16_at(game, source + 0x90u));
    }
}

} // namespace

GT_FUNCTION(0x088D63E8u, construct_from_source_slot, Void, (Game &game, Ptr<Object_088D63E8> holder, u32 source_slot)) {
    constexpr u32 kGuard = &g_race_parameter_block_is_ready;
    constexpr u32 kStatic = &g_race_parameter_block;
    constexpr u32 kStaticVtable = methods_08CC36F8;
    GT_FRAME(0x20u);

    const Ptr<Object_088D63E8_record> record = static_cast<u32>(operator_new(game, 0x118u));
    func_088EF524(game, address_of(record->f82));
    holder->record = record;
    // The function-local static: constructed on first use.
    if (s8_at(game, kGuard) == 0) {
        if (static_cast<u32>(cxa_guard_acquire(game, kGuard)) != 0u) {
            put(game, kStatic, kStaticVtable);
            cxa_guard_release(game, kGuard);
        }
    }
    holder->f4 = kStatic;
    copy_record(game, holder, source_slot);
}

} // namespace gt::game
