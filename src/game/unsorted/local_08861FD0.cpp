// Functions that share the helpers of this file.
#include "gt/functions/0885.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/vfpu.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Copies four 16-byte blocks from one address to another through the VFPU registers.
void copy_block_h00(Game &game, u32 to, u32 from) {
    for (u32 offset = 0u; offset < 0x40u; offset += 0x10u) {
        const u32 vector = offset % 0x20u == 0u ? 1u : 0u;
        vfpu::load_quad(game.rt, game.ctx, vector, from + offset);
        vfpu::store_quad(game.rt, game.ctx, vector, to + offset);
    }
}

} // namespace

// Commits the four records of the owner at *self into the unused one of its two blocks and makes that block current.
// Takes the object pointer self; returns the value the last helper leaves in v0.
GT_FUNCTION(0x08861FD0u, func_08861FD0, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 owner = word(game, self);
    u32 carried = 0u;
    if (u8_at(game, owner + 0x3FDBu) != 0u) {
        carried = u8_at(game, owner + 0x3FD9u);
        func_08861CB0(game, self, word(game, owner + 0x5ACu) + 4u, u8_at(game, owner + 0x3FD8u), carried,
                      u8_at(game, owner + 0x3FDAu), 1u);
    }
    for (u32 i = 0u; i < 8u; ++i) put8(game, owner + 0x3E98u + i * 0x18u, 0xFFu);
    const u32 side = word(game, owner + 0x3E78u) ^ 1u;
    const u32 settings = word(game, owner + 0x5ACu);
    put(game, owner + 0x3E78u, side);
    const u32 base = owner + side * 7224u + 0x600u;
    const u32 block = base + 8u;
    call_address(game, 0x0888AB4Cu, {block, u8_at(game, settings + 0x27u) ^ 1u, settings});
    put(game, word(game, owner + 0x5B8u) + 0x34u, block);
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 record = owner + 0x4120u + i * 0x50u;
        const u32 target = base + 0x1578u + i * 0x1B0u;
        if (u8_at(game, record + 0x17u) == 0u) continue;
        u32 key_low = 0xFFFFFFFFu;
        u32 key_high = 0xFFFFFFFFu;
        if (u8_at(game, record + 0x1Au) != 0u) {
            key_low = word(game, record + 0x30u);
            key_high = word(game, record + 0x34u);
        }
        func_0888A9B8(game, block, i, record + 6u, carried, key_low, key_high, 1u);
        put_unaligned(game, target + 8u, unaligned_word(game, record));
        const u32 first = word(game, record + 0x38u);
        const u32 second = word(game, record + 0x3Cu);
        put(game, target, first);
        put(game, target + 4u, second);
        const u32 object = func_0885E41C(game, self, i, first, second);
        put16(game, object + 0xAu, 0u);
        put8(game, object + 8u, i);
    }
    const u32 value = func_0885E4B8(game, self);
    put16(game, block + 0x1C32u, value);
    return value;
}

// The address at which the display list a1 is to be called: a copy of it from the cache a0, or the list itself when the cache is off or
// full. List: +0 commands, +4 table of the addresses inside it (8 bytes each), +8 size, +0xC entries of the table, +0x10 its cache entry.
// Cache entry: +0 its list, +4 the copy, +0xC the frame of its last use. Cache: +4 in use, +8 the current frame.
GT_FUNCTION(0x08B54D28u, func_08B54D28, Word, (Game &game, u32 cache, u32 list)) {
    Frame frame(game, 0x20u);
    const u32 commands = word(game, list), size = word(game, list + 8u);
    if (word(game, cache + 4u) == 0u || word(game, cache + 8u) < 2u) {
        put(game, list + 0x10u, 0u);
        return commands;
    }
    if (const u32 known = word(game, list + 0x10u); known != 0u) {
        if (word(game, known) == list) {
            const u32 copy = word(game, known + 4u);
            put(game, known + 0xCu, word(game, cache + 8u));
            return copy;
        }
        put(game, list + 0x10u, 0u);
    }
    if (word(game, 0x08D6CDE8u) >= 500u) return commands;
    const u32 entry = func_08B54984(game, cache, list, size);
    if (entry == 0u) return commands;

    const u32 current_frame = word(game, cache + 8u), copy = word(game, entry + 4u);
    put(game, entry + 0xCu, current_frame);
    put(game, list + 0x10u, entry);
    u32 to = copy, from = commands;
    for (s32 left = signed_of(size); left > 0; left -= 0x40, to += 0x40u, from += 0x40u)
        copy_block_h00(game, to, from);

    // An entry of kind 0 names a BASE + VADDR pair of commands: they must point into the copy.
    u32 entries = u16_at(game, list + 0xCu), address = word(game, list + 4u);
    for (u32 i = 0u; i < entries; ++i, address += 8u) {
        if (u8_at(game, address) != 0u) continue;
        const u32 target = word(game, address + 4u) + copy;
        const u32 command = (word(game, address) >> 8) + copy;
        put(game, command + 4u, 0x01000000u | (target & 0x00FFFFFFu));
        put(game, command, 0x10000000u | (target >> 24) << 16);
        entries = u16_at(game, list + 0xCu);
    }
    return word(game, entry + 4u);
}

} // namespace gt::game
