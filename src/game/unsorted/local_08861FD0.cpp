// Functions that share the helpers of this file.
#include "gt/globals/08D6C.hpp"
#include "gt/types/0885.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/render/commands.hpp"
#include "gt/vfpu.hpp"


namespace gt::game {

using namespace structured;
using render::Command;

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
GT_FUNCTION(0x08861FD0u, func_08861FD0, Word, (Game &game, Ptr<Object_0885E41C> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_0885DDD8> owner = self->f0;
    u32 carried = 0u;
    if (owner->f3FDB != 0u) {
        carried = owner->f3FD9;
        func_08861CB0(game, self, address_of(owner->f5AC->f4[0u]), owner->f3FD8, carried, owner->f3FDA, 1u);
    }
    for (u32 i = 0u; i < 8u; ++i) owner->f3E98[i].f0 = 0xFFu;
    const u32 side = owner->f3E78 ^ 1u;
    const Ptr<Object_08865F04_2> settings = owner->f5AC;
    owner->f3E78 = side;
    const Ptr<Object_0889365C> base = owner + side * 7224u + 0x600u;
    const Ptr<Object_0888A9B8> block = address_of(base->f8);
    call_address(game, 0x0888AB4Cu, {block, u8_at(game, settings + 0x27u) ^ 1u, settings});
    owner->f5B8->f34 = block;
    for (u32 i = 0u; i < 4u; ++i) {
        const Ptr<Object_0885F938_entry> record = address_of(owner->f4120[i]);
        const Ptr<Object_08861FD0_target> target = base + 0x1578u + i * 0x1B0u;
        if (record->f17 == 0u) continue;
        u32 key_low = 0xFFFFFFFFu;
        u32 key_high = 0xFFFFFFFFu;
        if (record->f1A != 0u) {
            key_low = record->f30;
            key_high = record->f34;
        }
        func_0888A9B8(game, block, i, address_of(record->f6), carried, key_low, key_high, 1u);
        put_unaligned(game, target + 8u, unaligned_word(game, record));
        const u32 first = record->f38;
        const u32 second = record->f3C;
        target->f0 = first;
        target->f4 = second;
        const Ptr<Object_08861FD0_object> object = func_0885E41C(game, self, i, first, second);
        object->fA = 0u;
        object->f8 = i;
    }
    const u32 value = func_0885E4B8(game, self);
    block->f1C32 = value;
    return value;
}

// The address at which the display list a1 is to be called: a copy of it from the cache a0, or the list itself when the cache is off or
// full. List: +0 commands, +4 table of the addresses inside it (8 bytes each), +8 size, +0xC entries of the table, +0x10 its cache entry.
// Cache entry: +0 its list, +4 the copy, +0xC the frame of its last use. Cache: +4 in use, +8 the current frame.
GT_FUNCTION(0x08B54D28u, func_08B54D28, Word, (Game &game, Ptr<Object_08B54810> cache, Ptr<Object_08B53258> list)) {
    GT_FRAME(0x20u);
    const u32 commands = list->f0;
    const u32 size = list->f8;
    if (cache->f4 == 0u || cache->f8 < 2u) {
        list->f10 = 0u;
        return commands;
    }
    if (const Ptr<Object_08B54858_1> known = list->f10; known != 0u) {
        if (known->f0 == list) {
            const u32 copy = known->f4;
            known->fC = cache->f8;
            return copy;
        }
        list->f10 = 0u;
    }
    if (g_08D6CDE8 >= 500u) return commands;
    const Ptr<Object_08B54858_1> entry = func_08B54984(game, cache, list, size);
    if (entry == 0u) return commands;

    const u32 current_frame = cache->f8;
    const u32 copy = entry->f4;
    entry->fC = current_frame;
    list->f10 = entry;
    u32 to = copy;
    u32 from = commands;
    for (s32 left = signed_of(size); left > 0; left -= 0x40, to += 0x40u, from += 0x40u)
        copy_block_h00(game, to, from);

    // An entry of kind 0 names a BASE + VADDR pair of commands: they must point into the copy.
    u32 entries = list->fC;
    Ptr<Object_08B53258_entry> address = list->f4.f0;
    for (u32 i = 0u; i < entries; ++i, ++address) {
        if (u8_at(game, address) != 0u) continue;
        const u32 target = address->f4 + copy;
        const Ptr<Object_08B54D28_command> command = (address->f0 >> 8) + copy;
        command->f4 = render::command(Command::Vertices, target);
        command->f0 = render::base_of(target);
        entries = list->fC;
    }
    return entry->f4;
}

} // namespace gt::game
