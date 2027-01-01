// The copies of the meshes that change: which ones there are, when they were used last, and the memory that they leave.
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/globals/08D6C.hpp"
#include "gt/render/gpu.hpp"
#include "gt/types/08B5.hpp"
#include "gt/vfpu.hpp"

namespace gt::game {

using namespace structured;
using render::Command;
namespace gpu = render::gpu;

namespace {

// Copies four 16-byte blocks from one address to another through the VFPU registers.
void copy_block_h00(Game &game, u32 to, u32 from) {
    for (u32 offset = 0u; offset < 0x40u; offset += 0x10u) {
        const u32 vector = offset % 0x20u == 0u ? 1u : 0u;
        vfpu::load_quad(game.rt, game.ctx, vector, from + offset);
        vfpu::store_quad(game.rt, game.ctx, vector, to + offset);
    }
}

// 0x08B54984: allocates a block of a1-tagged memory of a2 rounded up to 0x400 from the pool a0: finds a free chunk (0x08B54884); an exact
// fit is unlinked (0x08B548E4) and tagged, a larger one is split: a node from 0x08B54810 takes the front part, the chunk shrinks and is
// re-inserted (0x08B54940). Returns the block record or 0.
u32 pool_allocate_block(Game &game, u32 pool, u32 tag, u32 a2) {
    const u32 wanted = (a2 + 0x3FFu) & ~0x3FFu;
    GT_FRAME(0x20u);
    u32 block = find_best_fit_node(game, pool, wanted);
    if (block != 0u) {
        const u32 size = word(game, block + 8u);
        if (wanted == size) {
            remove_node_2(game, pool, block);
            put(game, block, tag);
        } else {
            const u32 node = allocate_node_2(game, pool);
            if (node == 0u) {
                block = 0u;
            } else {
                remove_node_2(game, pool, block);
                const u32 start = word(game, block + 4u);
                put(game, node + 8u, wanted);
                put(game, node + 4u, start);
                const u32 chunk_start = word(game, block + 4u);
                const u32 chunk_size = word(game, block + 8u);
                put(game, node, tag);
                put(game, block + 4u, wanted + chunk_start);
                put(game, block + 8u, chunk_size - wanted);
                insert_node_sorted_2(game, pool, block);
                block = node;
            }
        }
    } else {
        block = 0u;
    }
    return block;
}

// 0x08B54940: inserts the node a1 into the list headed at a0 + 0x14 in key order (key at +8; the cursor holds the link to patch): the node
// is linked in, its own links (+0xC, +0x10, +0x14, +0) are cleared and a back pointer to the link goes to +0x18. v0 is the last key
// comparison (untouched when the list is empty).
void insert_sorted(Game &game, u32 head, u32 node) {
    u32 link = head + 0x14u;
    for (;;) {
        const u32 next = word(game, link);
        if (next == 0u) break;
        const bool before = word(game, node + 8u) < word(game, next + 8u);
        link = before ? next + 0x14u : next + 0x10u;
    }
    put(game, link, node);
    put(game, node + 0x18u, link);
    put(game, node + 0xCu, 0u);
    put(game, node + 0x10u, 0u);
    put(game, node + 0x14u, 0u);
    put(game, node, 0u);
}

} // namespace

GT_FUNCTION(0x08B54810u, allocate_node_2, Word, (Game &game, Ptr<Object_08B54810> pool)) {
    Ptr<Object_08B54858_1> node = pool->f10.f8;
    if (node != 0u) {
        pool->f10.f8 = node->prev.next;
        return node;
    }
    const u32 index = pool->f10.f0;
    if (static_cast<s32>(index) < 0x200) {
        pool->f10.f0 = index + 1u;
        node = index * 28u + pool + 0x1Cu;
    }
    return node;
}

// 0x08B54858: clears the seven words of the node at a1 (offsets 0x0-0x18), then pushes it onto the
// list whose head is a0->[0x18]: node->[0x14] = old head, a0->[0x18] = node; returns the old head (v0).
GT_FUNCTION(0x08B54858u, free_node, Void, (Game &game, Ptr<Object_08B54810> head, Ptr<Object_08B54858_1> node)) {
    node->prev.next = 0u;
    node->fC = 0u;
    node->size = 0u;
    node->address = 0u;
    node->user = 0u;
    node->next.next = 0u;
    node->f18 = 0u;
    const Ptr<Object_08B54858_1> previous = head->f10.f8;
    node->prev.next = previous;
    head->f10.f8 = node;
}

GT_FUNCTION(0x08B54884u, find_best_fit_node, Word, (Game &game, Ptr<Object_08B54810> pool, u32 key)) {
    Ptr<Object_08B54858_1> node = pool->f10.f4;
    Ptr<Object_08B54858_1> remembered = 0u;
    while (node != 0u && key != node->size) {
        if (key < node->size) {
            remembered = node;
            node = node->prev.next;
        } else {
            node = node->next.next;
        }
    }
    if (node == 0u) node = remembered;
    return node;
}

// 0x08B548E4: unlinks the node at a1 (nothing when it is 0). Its predecessor slot (+0x18) takes its successor (+0x10); the
// successor's back link (+0x18) points at that slot. The node's +0x14 chain is then spliced after the last node of the chain
// starting at that successor (or at the slot itself when there is none), and the node's three links are cleared.
// v0 is the node's +0x14 link (its successor in the chain), v1 the last slot written to.
GT_FUNCTION(0x08B548E4u, remove_node_2, Void, (Game &game, Ptr<Object_08B54810>, Ptr<Object_08B54858_1> node)) {
    if (node == 0u) return;
    const Ptr<Object_08B548E4_slot> slot = node->f18;
    const Ptr<Object_08B54858_1> next = node->next.next;
    slot->next = next;
    if (next != 0u) next->f18 = slot;
    Ptr<Object_08B548E4_slot> tail = slot;
    if (next != 0u) {
        Ptr<Object_08B54858_1> current = next;
        tail = address_of(current->prev);
        Ptr<Object_08B54858_1> following = current->prev.next;
        while (following != 0u) {
            current = following;
            tail = address_of(current->prev);
            following = current->prev.next;
        }
    }
    const Ptr<Object_08B54858_1> after = node->prev.next;
    if (after != 0u) {
        tail->next = after;
        after->f18 = tail;
    }
    node->f18 = 0u;
    node->prev.next = 0u;
    node->next.next = 0u;
}

GT_FUNCTION(0x08B54940u, insert_node_sorted_2, Void, (Game &game, Ptr<Object_08B54810> head, Ptr<Object_08B54858_1> node)) {
    insert_sorted(game, head, node);
}

GT_FUNCTION(0x08B54984u, allocate_block_2, Word, (Game &game, Ptr<Object_08B54810> pool, Ptr<Object_08B53258> tag, u32 size)) {
    return pool_allocate_block(game, pool, tag, size);
}

// Cleans a pool's block table (count at pool+0x10, 0x1C-byte entries): releases the blocks whose age reaches `limit`, then
// merges used blocks that touch each other, keeping them sorted by address in a table on the stack. Returns the number
// released.
GT_FUNCTION(0x08B54A64u, release_stale_blocks, Void, (Game &game, Ptr<Object_08B54810> pool, u32 limit)) {
    GT_FRAME(0x820u);
    u32 released = 0u;
    for (s32 index = 0; index < signed_of(pool->f10.f0); ++index) {
        const Ptr<Object_08B54A64_entry> entry = pool + 0x10u + static_cast<u32>(index) * 0x1Cu;
        const Ptr<Object_08B54858_1> block = address_of(entry->block);
        const Ptr<Object_08B53258> user = block->user;
        if (user != 0u) {
            const u32 stamp = entry->block.fC;
            if (pool->age - stamp >= limit) {
                user->f10 = 0u;
                insert_node_sorted_2(game, pool, block);
                ++released;
            }
        }
    }

    // block+4 is its address, +8 its size, +0x18 the in-use flag.
    s32 kept = 0;
    for (s32 index = 0; index < signed_of(pool->f10.f0); ++index) {
        Ptr<Object_08B54858_1> block = pool + 0x1Cu + static_cast<u32>(index) * 0x1Cu;
        if (block->f18 == 0u) continue;
        if (kept != 0) {
            const u32 address = block->address;
            s32 upper = kept - 1;
            s32 lower = 0;
            if (upper > 0) {
                do {
                    const s32 middle = (upper + lower) / 2;
                    const Ptr<Object_08B54A64_probe> probe = word(game, frame.at(static_cast<u32>(middle) * 4u));
                    if (probe->address < address) lower = middle + 1;
                    else upper = middle;
                } while (lower < upper);
            }
            const Ptr<Object_08B54A64_nearest> nearest = word(game, frame.at(static_cast<u32>(lower) * 4u));
            const s32 position = lower + (nearest->address < address ? 1 : 0);
            if (position > 0) {
                const Ptr<Object_08B54A64_before> before = word(game, frame.at(static_cast<u32>(position - 1) * 4u));
                const u32 before_size = before->size;
                if (address == before->f4 + before_size) {
                    before->size = before_size + block->size;
                    remove_node_2(game, pool, block);
                    free_node(game, pool, block);
                    continue;
                }
            }
            if (position < kept) {
                u32 slot = frame.at(static_cast<u32>(position) * 4u);
                const Ptr<Object_08B54A64_after> after = word(game, slot);
                const u32 size = block->size;
                if (address + size == after->f4) {
                    const u32 after_size = after->size;
                    after->f4 = address;
                    after->size = after_size + size;
                    remove_node_2(game, pool, block);
                    free_node(game, pool, block);
                    continue;
                }
                // Move the pointers from `position` up by one place; the last one is appended below.
                for (s32 moved = 0; moved != kept - position; ++moved, slot += 4u) {
                    const Ptr<Object_08B54858_1> displaced = word(game, slot);
                    put(game, slot, block);
                    block = displaced;
                }
            }
        }
        put(game, frame.at(static_cast<u32>(kept) * 4u), block);
        ++kept;
    }
}

// Whether no used entry is within one step of the current position.
GT_FUNCTION(0x08B54C80u, has_no_recent_entry, Word, (Game &game, Ptr<Object_08B54C80> self)) {
    const s32 count = static_cast<s32>(self->f10.f0);
    u32 result = 1u;
    if (count >= 2 && word(game, self->f10.f4 + 0x8u) != self->f4) {
        Ptr<Object_08B54C80_entry> entry = address_of(self->f10);
        s32 i = 0;
        do {
            const u32 used = entry->is_used;
            ++i;
            if (used != 0u && self->f8 - entry->timestamp < 2u) {
                result = 0u;
                break;
            }
            ++entry;
        } while (count != i);
    }
    return result;
}

// Runs release_stale_blocks(self, 2), adds 1 to the word at self+8 and clears two globals.
GT_FUNCTION(0x08B54CE4u, release_stale_and_advance_age, Word, (Game &game, Ptr<Object_08B54810> self)) {
    GT_FRAME(0x10u);
    release_stale_blocks(game, self, 2u);
    self->age += 1u;
    g_08D6CDEC = 0u;
    g_cached_list_count = 0u;
    return 0x08D70000u;
}

// The address at which the display list a1 is to be called: a copy of it from the cache a0, or the list itself when the cache is off or
// full. List: +0 commands, +4 table of the addresses inside it (8 bytes each), +8 size, +0xC entries of the table, +0x10 its cache entry.
// Cache entry: +0 its list, +4 the copy, +0xC the frame of its last use. Cache: +4 in use, +8 the current frame.
GT_FUNCTION(0x08B54D28u, get_cached_list_address, Word, (Game &game, Ptr<Object_08B54810> cache, Ptr<Object_08B53258> list)) {
    GT_FRAME(0x20u);
    const u32 commands = list->command_block;
    const u32 size = list->size;
    if (cache->pool_size == 0u || cache->age < 2u) {
        list->f10 = 0u;
        return commands;
    }
    if (const Ptr<Object_08B54858_1> known = list->f10; known != 0u) {
        if (known->user == list) {
            const u32 copy = known->address;
            known->fC = cache->age;
            return copy;
        }
        list->f10 = 0u;
    }
    if (g_cached_list_count >= 500u) return commands;
    const Ptr<Object_08B54858_1> entry = allocate_block_2(game, cache, list, size);
    if (entry == 0u) return commands;

    const u32 current_frame = cache->age;
    const u32 copy = entry->address;
    entry->fC = current_frame;
    list->f10 = entry;
    u32 to = copy;
    u32 from = commands;
    for (s32 left = signed_of(size); left > 0; left -= 0x40, to += 0x40u, from += 0x40u)
        copy_block_h00(game, to, from);

    // An entry of kind 0 names a BASE + VADDR pair of commands: they must point into the copy.
    u32 entries = list->entry_count;
    Ptr<Object_08B53258_entry> address = list->f4.f0;
    for (u32 i = 0u; i < entries; ++i, ++address) {
        if (u8_at(game, address) != 0u) continue;
        const u32 target = address->target_address + copy;
        const Ptr<Object_08B54D28_command> command = (address->command_address >> 8) + copy;
        command->vertex_command = gpu::vertices(target);
        command->base_address = render::base_of(target);
        entries = list->entry_count;
    }
    return entry->address;
}

// Resets the object in a0 with `count` (a1) records of 0x1C bytes, takes a node from 0x08B54810 and links it at +0x14 with
// the object's words at +0 and +4.
GT_FUNCTION(0x08B54E98u, initialize_block_pool, Word, (Game &game, Ptr<Object_08B54810> object, s32 count)) {
    GT_FRAME(0x10u);
    if (count > 0) {
        u32 record = object + 0x10u;
        for (s32 i = 0; i < count; ++i) {
            put(game, record + 0x18u, 0u);
            put(game, record + 0x14u, 0u);
            put(game, record + 0x10u, 0u);
            put(game, record + 0xCu, 0u);
            put(game, record + 0x20u, 0u);
            put(game, record + 0x1Cu, 0u);
            put(game, record + 0x24u, 0u);
            record += 0x1Cu;
        }
    }
    object->f10.f8 = 0u;
    object->age = 0u;
    object->f10.f0 = 0u;
    const Ptr<Object_08B54858_1> node = allocate_node_2(game, object);
    object->f10.f4 = node;
    node->f18 = object + 0x14u;
    const u32 first = object->pool_start;
    put(game, object->f10.f4 + 4u, first);
    const u32 second = object->pool_size;
    const Ptr<Object_08B54858_1> linked = object->f10.f4;
    linked->size = second;
    return linked;
}

// func_08B54F24(object = a0, start, bytes): object[0] = start, object[4] = bytes, then the tail jump initialize_block_pool(object, 0x200, bytes).
GT_FUNCTION(0x08B54F24u, func_08B54F24, Void, (Game &game, Ptr<Object_08B54810> object, u32 start, u32 bytes)) {
    object->pool_start = start;
    object->pool_size = bytes;  // the delay slot of the j
    initialize_block_pool(game, object, 0x200u);
}

// Clears the first two words and continues with size 0x200.
GT_FUNCTION(0x08B54F34u, func_08B54F34, Word, (Game &game, Ptr<Object_08B54810> self)) {
    self->pool_size = 0u;
    self->pool_start = 0u;
    return initialize_block_pool(game, self, 0x200u);
}

// func_08B54F34 with other constants:
GT_FUNCTION(0x08B54F44u, func_08B54F44, Word, (Game &game, Ptr<Object_08B54810> self)) {
    self->pool_size = 0u;
    self->pool_start = 0u;
    return initialize_block_pool(game, self, 0x200u);
}

} // namespace gt::game
