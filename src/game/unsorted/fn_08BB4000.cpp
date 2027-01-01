// Functions from 08BB4000 on, in address order.
#include "gt/globals/08D75.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// 0x08BB404C: allocator + tree insert. s6 = "the key sorts before the node" flag (the node's word at +0x10 points at a
// record whose float at +8 is the sort key); the global 0x08D75F5C is the allocator's state, created on first use.
// a1 non-zero (or a2 == a0 + 4) sorts before unconditionally.
GT_FUNCTION(0x08BB404Cu, insert_node_by_float_key, Void, (Game &game, Ptr<Object_08BB404C> self, u32 flag, Ptr<Object_08B5F174> node, Ptr<Object_08BB404C_3> key)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08BB13D4_2, local_0, 0u);
    const Ptr<Object_08B5F174> end = address_of(self->header);
    u32 insert_left;
    if (flag != 0u) {
        insert_left = 1u;
    } else if (node == end) {
        insert_left = 1u;
    } else {
        const float key_at = key->key_value->f8;
        const float node_at = float_at(game, node->entry.f0 + 8u);
        insert_left = key_at < node_at ? 1u : 0u;
    }

    const Ptr<Object_08BB13D4> list = &g_pool_state;
    if (g_pool_state_is_ready->is_initialized == 0u) {
        if (static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_pool_state_is_ready))) != 0u) {
            list->f18 = 0x1001u;
            list->name = pointer_cast<Object_08BB1544_name>(&g_pool_list_sentinel);
            list->f10 = 0u;
            list->end = 0u;
            list->capacity = 0u;
            list->f14 = pointer_cast<Object_08BB1544_name>(&g_pool_list_sentinel);
            list->f1C = 0u;
            list->f20 = 0u;
            list->f24 = 0u;
            list->begin = 0u;
            cxa_guard_release(game, &g_pool_state_is_ready);
            libc_atexit(game, 0x088B8234u);
        }
    }
    u32 tail = 0u;
    Ptr<Object_08BB1544_name> position = list->f14;
    bool attach_key = true;
    bool final = false;
    for (;;) {
        const Ptr<Object_08BB1544_name> holder = position->next_block;
        const u32 size = holder->entries[0u].f0;
        if (size < 4u) {
            if (holder != list->f14) {
                position = holder;
                continue;
            }
            u32 count = list->f18;
            u32 bytes;
            if (count < 5u) {
                count = 4u;
                bytes = 0x20u;
            } else {
                bytes = count << 3;
            }
            const u32 block = allocate_aligned_with_retry(game, 0x10u, bytes);
            if (block == 0u) {
                tail = 0u;
                attach_key = true;
                final = true;
                break;
            }
            local_0.f0 = block;
            const u32 slot = list->f18;
            const Ptr<Object_08BB1314_1> begin = list->end;
            const u32 capacity_end = list->capacity;
            list->f18 = slot + (slot >> 1);
            if (begin == capacity_end) {
                insert_word_with_malloc_growth(game, list, pointer_cast<Object_08BB13D4_1>(begin), &local_0);
            } else {
                if (begin != 0u) begin->f0 = block;
                const Ptr<Object_08BB1314_1> next_begin = (begin != 0u ? u32(list->end) : begin.address) + 4u;
                list->end = next_begin;
            }
            list->f1C = count + list->f1C;
            const Ptr<Object_08BB1544_name> allocated = local_0.f0;
            allocated->entries[0u].f0 = count;
            const u32 total = count + list->f20;
            list->f20 = total;
            Ptr<Object_08BB1544_name> where = 0u;
            if (allocated + 8u != 0u) {
                where = list->f14;
                u32 below_value = 0u;
                for (;;) {
                    const Ptr<Object_08BB1544_name> node_key = where->next_block;
                    if (!(where < allocated)) {
                        if (where < node_key) {
                            where = node_key;
                            continue;
                        }
                        if (allocated < node_key) {
                            below_value = allocated->entries[0u].f0;
                            break;
                        }
                        where = node_key;
                        continue;
                    }
                    if (allocated < node_key) {
                        below_value = allocated->entries[0u].f0;
                        break;
                    }
                    if (where < node_key) {
                        where = node_key;
                        continue;
                    }
                    below_value = allocated->entries[0u].f0;
                    break;
                }
                list->f20 = total - below_value;
                const u32 first_link = allocated->entries[0u].f0;
                const Ptr<Object_08BB1544_name> first_value = where->next_block;
                if (allocated + (first_link << 3) != first_value) {
                    allocated->next_block = first_value;
                } else {
                    allocated->entries[0u].f0 = first_link + first_value->entries[0u].f0;
                    allocated->next_block = first_value->next_block;
                }
                const u32 second_link = where->entries[0u].f0;
                if (allocated != where + (second_link << 3)) {
                    where->next_block = allocated;
                } else {
                    where->entries[0u].f0 = second_link + allocated->entries[0u].f0;
                    where->next_block = allocated->next_block;
                }
                list->f14 = where;
            }
            // allocated + 8 == 0 or the search finished: continue from the list head, or finish at position 0.
            position = list->f14;
            if (position != 0u) continue;
            tail = 0u;
            attach_key = true;
            final = true;
            break;
        }
        u32 tail_node = holder;
        if (size != 4u) {
            const u32 reduced = size - 4u;
            holder->entries[0u].f0 = reduced;
            tail_node = holder + (reduced << 3);
            put(game, tail_node + 4u, 4u);
        } else {
            position->next_block = holder->next_block;
        }
        list->f14 = position;
        const u32 next = list->f20 + 4u;
        list->f20 = next;
        if (list->f24 < next) list->f24 = next;
        tail = tail_node + 8u;
        attach_key = tail_node + 0x18u != 0u;
        final = true;
        break;
    }
    (void)final;
    if (attach_key) {
        const Ptr<Object_08BB404C_key_value> key_value = key->key_value;
        put(game, tail + 0x10u, key_value);
        if (key_value != 0u) key_value->reference_count += 1u;
    }
    tree_insert_and_rebalance(game, insert_left, tail, pointer_cast<Object_08B5F2B8_1>(node), end);
    self->header.entry.f0 += 1u;
}

// insert_by_float_key(tree, key): finds where the key (a pointer to an object whose float at +8 orders the nodes) belongs in the tree {.., left +8,
// right +12, object +16, root tree[2]}: descends left when key < node (else right) to the last node visited (tree + 4 for an empty tree), then
// insert_node_by_float_key(tree, 0, that node, key).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a non-empty tree: the descent was compared with the asm by hand (bc1fl: on !(key < node) the likely delay slot loads node[3], on key < node the fall-through loads node[2]; beqzl: a zero child ends with the node as parent (delay slot move r6, r3 runs only then), otherwise j with `move r3, r2`; NaN keys compare false and go right in both).
GT_FUNCTION(0x08BB4368u, insert_by_float_key, Void, (Game &game, Ptr<Object_08BB404C> tree, Ptr<Object_08BB404C_3> key)) {
    Ptr<Object_08B5F174> parent = address_of(tree->header);
    Ptr<Object_08B5F174> node = pointer_cast<Object_08B5F174>(tree->header.parent.root);
    if (node != 0u) {
        const float key_value = key->key_value->f8;
        for (;;) {
            const float node_value = float_at(game, node->entry.f0 + 8u);
            const Ptr<Object_08B5F174> next = key_value < node_value ? Ptr<Object_08B5F174>(node->leftmost.leftmost) : Ptr<Object_08B5F174>(node->rightmost.f0);
            if (next == 0u) {
                parent = node;
                break;
            }
            node = next;
        }
    }
    GT_FRAME(0x10u);
    insert_node_by_float_key(game, tree, 0u, parent, key);
}

// allocate_pool_block(request): a first-fit allocator over a circular free list of {next, size-in-8-byte-units} blocks. The state
// block at 0x08D75F5C (list head +0x14, growth size +0x18, block vector +4 / +8 / +0xC, in use +0x1C / +0x20, peak +0x24)
// is set up on first use behind the guard byte 0x08D75F50 (cxa_guard_acquire / cxa_guard_release / libc_atexit). need =
// (request + 7) / 8 + 1 units; the first block big enough is split (the tail returned) or unlinked, the use counters
// updated and the block + 8 returned. Walking the whole ring without a fit grows the pool: a block of
// max(need, growth) units from allocate_aligned_with_retry(0x10, bytes) (0 when that fails) is recorded in the vector (insert_word_with_malloc_growth when
// full), growth *= 1.5, and the block is put into the address-ordered ring, merged with the neighbours that touch it.
GT_FUNCTION(0x08BB6964u, allocate_pool_block, Word, (Game &game, u32 request)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08BB13D4_2, local_0, 0u);
    constexpr Ptr<Object_08BB13D4> state = &g_pool_state;
    constexpr Ptr<u8> guard = pointer_cast<u8>(&g_pool_state_is_ready);
    if (static_cast<u32>(static_cast<s32>(static_cast<s8>(*guard))) == 0u) {
        if (static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(guard))) != 0u) {
            state->f18 = 0x1001u;
            state->name = pointer_cast<Object_08BB1544_name>(&g_pool_list_sentinel);
            state->f10 = 0u;
            state->end = 0u;
            state->capacity = 0u;
            state->f14 = pointer_cast<Object_08BB1544_name>(&g_pool_list_sentinel);
            state->f1C = 0u;
            state->f20 = 0u;
            state->f24 = 0u;
            state->begin = 0u;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
            libc_atexit(game, 0x088B8234u);
        }
    }
    const u32 need = ((request + 7u) >> 3) + 1u;
    Ptr<Object_08BB1544_name> previous = state->f14;
    Ptr<Object_08BB1544_name> block = previous->next_block;
    u32 size = block->entries[0u].f0;
    for (;;) {
        if (!(size < need)) {
            u32 chosen = block;
            if (need == size) {
                previous->next_block = block->next_block;
            } else {
                const u32 rest = size - need;
                block->entries[0u].f0 = rest;
                chosen = block + (rest << 3);
                put(game, chosen + 4u, need);
            }
            const u32 used = need + state->f20;
            const u32 peak = state->f24;
            state->f14 = previous;
            state->f20 = used;
            if (peak < used) state->f24 = used;
            return chosen + 8u;
        }
        if (state->f14 != block) {
            previous = block;
            block = previous->next_block;
            size = block->entries[0u].f0;
            continue;
        }
        u32 units = state->f18;
        if (!(need < units)) units = need;
        const u32 memory = allocate_aligned_with_retry(game, 0x10u, units << 3);
        local_0.f0 = memory;
        if (memory == 0u) {
            return 0u;
        }
        const u32 growth = state->f18;
        Ptr<Object_08BB1314_1> vector_end = state->end;
        const u32 vector_capacity = state->capacity;
        state->f18 = growth + (growth >> 1);
        if (vector_end == vector_capacity) {
            insert_word_with_malloc_growth(game, state, pointer_cast<Object_08BB13D4_1>(vector_end), &local_0);
        } else {
            if (vector_end != 0u) {
                vector_end->f0 = memory;
                vector_end = state->end;
            }
            state->end = vector_end + 4u;
        }
        const Ptr<Object_08BB1544_name> fresh = local_0.f0;
        state->f1C = units + state->f1C;
        fresh->entries[0u].f0 = units;
        const u32 total = units + state->f20;
        state->f20 = total;
        if (fresh + 8u != 0u) {
            Ptr<Object_08BB1544_name> at = state->f14;
            for (;;) {
                const bool below = at < fresh;
                const Ptr<Object_08BB1544_name> next = at->next_block;
                if (below && fresh < next) break;
                const bool ascending = at < next;
                if (ascending) {
                    at = next;
                    continue;
                }
                if (below || fresh < next) break;
                at = next;
            }
            state->f20 = total - fresh->entries[0u].f0;
            const u32 fresh_size = fresh->entries[0u].f0;
            const Ptr<Object_08BB1544_name> after = at->next_block;
            if (fresh + (fresh_size << 3) != after) {
                fresh->next_block = after;
            } else {
                const u32 after_size = after->entries[0u].f0;
                const Ptr<Object_08BB1544_name> after_next = after->next_block;
                fresh->entries[0u].f0 = fresh_size + after_size;
                fresh->next_block = after_next;
            }
            const u32 at_size = at->entries[0u].f0;
            if (fresh != at + (at_size << 3)) {
                at->next_block = fresh;
            } else {
                const u32 merged = fresh->entries[0u].f0;
                const Ptr<Object_08BB1544_name> merged_next = fresh->next_block;
                at->entries[0u].f0 = at_size + merged;
                at->next_block = merged_next;
            }
            state->f14 = at;
        }
        previous = state->f14;
        if (previous == 0u) {
            return 0u;
        }
        block = previous->next_block;
        size = block->entries[0u].f0;
    }
}

} // namespace gt::game
