// Functions from 08BB4000 on, in address order.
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
GT_FUNCTION(0x08BB404Cu, func_08BB404C, Void, (Game &game, u32 self, u32 flag, u32 node, u32 key)) {
    Frame frame(game, 0x30u);
    const u32 end = self + 4u;
    u32 insert_left;
    if (flag != 0u) {
        insert_left = 1u;
    } else if (node == end) {
        insert_left = 1u;
    } else {
        const float key_at = float_at(game, word(game, key) + 8u);
        const float node_at = float_at(game, word(game, node + 0x10u) + 8u);
        insert_left = key_at < node_at ? 1u : 0u;
    }

    const u32 list = 0x08D75F5Cu;
    if (u8_at(game, 0x08D75F50u) == 0u) {
        if (static_cast<u32>(func_08B6441C(game, 0x08D75F50u)) != 0u) {
            put(game, list + 0x18u, 0x1001u);
            put(game, list + 0x0Cu, 0x08D75F68u);
            put(game, list + 0x10u, 0u);
            put(game, list + 0x04u, 0u);
            put(game, list + 0x08u, 0u);
            put(game, list + 0x14u, 0x08D75F68u);
            put(game, list + 0x1Cu, 0u);
            put(game, list + 0x20u, 0u);
            put(game, list + 0x24u, 0u);
            put(game, list, 0u);
            func_08B64494(game, 0x08D75F50u);
            func_08B77B1C(game, 0x088B8234u);
        }
    }
    u32 tail = 0u;
    u32 position = word(game, list + 0x14u);
    bool attach_key = true;
    bool final = false;
    for (;;) {
        const u32 holder = word(game, position);
        const u32 size = word(game, holder + 4u);
        if (size < 4u) {
            if (holder != word(game, list + 0x14u)) {
                position = holder;
                continue;
            }
            u32 count = word(game, list + 0x18u);
            u32 bytes;
            if (count < 5u) {
                count = 4u;
                bytes = 0x20u;
            } else {
                bytes = count << 3;
            }
            const u32 block = func_08B2B4D8(game, 0x10u, bytes);
            if (block == 0u) {
                tail = 0u;
                attach_key = true;
                final = true;
                break;
            }
            put(game, frame.at(0u), block);
            const u32 slot = word(game, list + 0x18u);
            const u32 begin = word(game, list + 0x04u);
            const u32 capacity_end = word(game, list + 0x08u);
            put(game, list + 0x18u, slot + (slot >> 1));
            if (begin == capacity_end) {
                func_08BB13D4(game, list, begin, frame.at(0u));
            } else {
                if (begin != 0u) put(game, begin, block);
                const u32 next_begin = (begin != 0u ? word(game, list + 0x04u) : begin) + 4u;
                put(game, list + 0x04u, next_begin);
            }
            put(game, list + 0x1Cu, count + word(game, list + 0x1Cu));
            const u32 allocated = word(game, frame.at(0u));
            put(game, allocated + 4u, count);
            const u32 total = count + word(game, list + 0x20u);
            put(game, list + 0x20u, total);
            u32 where = 0u;
            if (allocated + 8u != 0u) {
                where = word(game, list + 0x14u);
                u32 below_value = 0u;
                for (;;) {
                    const u32 node_key = word(game, where);
                    if (!(where < allocated)) {
                        if (where < node_key) {
                            where = node_key;
                            continue;
                        }
                        if (allocated < node_key) {
                            below_value = word(game, allocated + 4u);
                            break;
                        }
                        where = node_key;
                        continue;
                    }
                    if (allocated < node_key) {
                        below_value = word(game, allocated + 4u);
                        break;
                    }
                    if (where < node_key) {
                        where = node_key;
                        continue;
                    }
                    below_value = word(game, allocated + 4u);
                    break;
                }
                put(game, list + 0x20u, total - below_value);
                const u32 first_link = word(game, allocated + 4u);
                const u32 first_value = word(game, where);
                if (allocated + (first_link << 3) != first_value) {
                    put(game, allocated, first_value);
                } else {
                    put(game, allocated + 4u, first_link + word(game, first_value + 4u));
                    put(game, allocated, word(game, first_value));
                }
                const u32 second_link = word(game, where + 4u);
                if (allocated != where + (second_link << 3)) {
                    put(game, where, allocated);
                } else {
                    put(game, where + 4u, second_link + word(game, allocated + 4u));
                    put(game, where, word(game, allocated));
                }
                put(game, list + 0x14u, where);
            }
            // allocated + 8 == 0 or the search finished: continue from the list head, or finish at position 0.
            position = word(game, list + 0x14u);
            if (position != 0u) continue;
            tail = 0u;
            attach_key = true;
            final = true;
            break;
        }
        u32 tail_node = holder;
        if (size != 4u) {
            const u32 reduced = size - 4u;
            put(game, holder + 4u, reduced);
            tail_node = holder + (reduced << 3);
            put(game, tail_node + 4u, 4u);
        } else {
            put(game, position, word(game, holder));
        }
        put(game, list + 0x14u, position);
        const u32 next = word(game, list + 0x20u) + 4u;
        put(game, list + 0x20u, next);
        if (word(game, list + 0x24u) < next) put(game, list + 0x24u, next);
        tail = tail_node + 8u;
        attach_key = tail_node + 0x18u != 0u;
        final = true;
        break;
    }
    (void)final;
    if (attach_key) {
        const u32 key_value = word(game, key);
        put(game, tail + 0x10u, key_value);
        if (key_value != 0u) put(game, key_value + 0x10u, word(game, key_value + 0x10u) + 1u);
    }
    func_08B5F2B8(game, insert_left, tail, node, end);
    put(game, self + 0x14u, word(game, self + 0x14u) + 1u);
}

// func_08BB4368(tree, key): finds where the key (a pointer to an object whose float at +8 orders the nodes) belongs in the tree {.., left +8,
// right +12, object +16, root tree[2]}: descends left when key < node (else right) to the last node visited (tree + 4 for an empty tree), then
// func_08BB404C(tree, 0, that node, key).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a non-empty tree: the descent was compared with the asm by hand (bc1fl: on !(key < node) the likely delay slot loads node[3], on key < node the fall-through loads node[2]; beqzl: a zero child ends with the node as parent (delay slot move r6, r3 runs only then), otherwise j with `move r3, r2`; NaN keys compare false and go right in both).
GT_FUNCTION(0x08BB4368u, func_08BB4368, Void, (Game &game, u32 tree, u32 key)) {
    u32 parent = tree + 4u;
    u32 node = word(game, tree + 8u);
    if (node != 0u) {
        const float key_value = float_at(game, word(game, key) + 8u);
        for (;;) {
            const float node_value = float_at(game, word(game, node + 16u) + 8u);
            const u32 next = key_value < node_value ? word(game, node + 8u) : word(game, node + 12u);
            if (next == 0u) {
                parent = node;
                break;
            }
            node = next;
        }
    }
    Frame frame(game, 0x10u);
    func_08BB404C(game, tree, 0u, parent, key);
}

// func_08BB6964(request): a first-fit allocator over a circular free list of {next, size-in-8-byte-units} blocks. The state
// block at 0x08D75F5C (list head +0x14, growth size +0x18, block vector +4 / +8 / +0xC, in use +0x1C / +0x20, peak +0x24)
// is set up on first use behind the guard byte 0x08D75F50 (func_08B6441C / func_08B64494 / func_08B77B1C). need =
// (request + 7) / 8 + 1 units; the first block big enough is split (the tail returned) or unlinked, the use counters
// updated and the block + 8 returned. Walking the whole ring without a fit grows the pool: a block of
// max(need, growth) units from func_08B2B4D8(0x10, bytes) (0 when that fails) is recorded in the vector (func_08BB13D4 when
// full), growth *= 1.5, and the block is put into the address-ordered ring, merged with the neighbours that touch it.
GT_FUNCTION(0x08BB6964u, func_08BB6964, Word, (Game &game, u32 request)) {
    Frame frame(game, 0x30u);
    constexpr u32 state = 0x08D75F5Cu;
    constexpr u32 guard = 0x08D75F50u;
    if (static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, guard)))) == 0u) {
        if (static_cast<u32>(func_08B6441C(game, guard)) != 0u) {
            put(game, state + 0x18u, 0x1001u);
            put(game, state + 0xCu, 0x08D75F68u);
            put(game, state + 0x10u, 0u);
            put(game, state + 4u, 0u);
            put(game, state + 8u, 0u);
            put(game, state + 0x14u, 0x08D75F68u);
            put(game, state + 0x1Cu, 0u);
            put(game, state + 0x20u, 0u);
            put(game, state + 0x24u, 0u);
            put(game, state, 0u);
            func_08B64494(game, guard);
            func_08B77B1C(game, 0x088B8234u);
        }
    }
    const u32 need = ((request + 7u) >> 3) + 1u;
    u32 previous = word(game, state + 0x14u);
    u32 block = word(game, previous);
    u32 size = word(game, block + 4u);
    for (;;) {
        if (!(size < need)) {
            u32 chosen = block;
            if (need == size) {
                put(game, previous, word(game, block));
            } else {
                const u32 rest = size - need;
                put(game, block + 4u, rest);
                chosen = block + (rest << 3);
                put(game, chosen + 4u, need);
            }
            const u32 used = need + word(game, state + 0x20u);
            const u32 peak = word(game, state + 0x24u);
            put(game, state + 0x14u, previous);
            put(game, state + 0x20u, used);
            if (peak < used) put(game, state + 0x24u, used);
            return chosen + 8u;
        }
        if (word(game, state + 0x14u) != block) {
            previous = block;
            block = word(game, previous);
            size = word(game, block + 4u);
            continue;
        }
        u32 units = word(game, state + 0x18u);
        if (!(need < units)) units = need;
        const u32 memory = func_08B2B4D8(game, 0x10u, units << 3);
        put(game, frame.at(0u), memory);
        if (memory == 0u) {
            return 0u;
        }
        const u32 growth = word(game, state + 0x18u);
        u32 vector_end = word(game, state + 4u);
        const u32 vector_capacity = word(game, state + 8u);
        put(game, state + 0x18u, growth + (growth >> 1));
        if (vector_end == vector_capacity) {
            func_08BB13D4(game, state, vector_end, frame.at(0u));
        } else {
            if (vector_end != 0u) {
                put(game, vector_end, memory);
                vector_end = word(game, state + 4u);
            }
            put(game, state + 4u, vector_end + 4u);
        }
        const u32 fresh = word(game, frame.at(0u));
        put(game, state + 0x1Cu, units + word(game, state + 0x1Cu));
        put(game, fresh + 4u, units);
        const u32 total = units + word(game, state + 0x20u);
        put(game, state + 0x20u, total);
        if (fresh + 8u != 0u) {
            u32 at = word(game, state + 0x14u);
            for (;;) {
                const bool below = at < fresh;
                const u32 next = word(game, at);
                if (below && fresh < next) break;
                const bool ascending = at < next;
                if (ascending) {
                    at = next;
                    continue;
                }
                if (below || fresh < next) break;
                at = next;
            }
            put(game, state + 0x20u, total - word(game, fresh + 4u));
            const u32 fresh_size = word(game, fresh + 4u);
            const u32 after = word(game, at);
            if (fresh + (fresh_size << 3) != after) {
                put(game, fresh, after);
            } else {
                const u32 after_size = word(game, after + 4u);
                const u32 after_next = word(game, after);
                put(game, fresh + 4u, fresh_size + after_size);
                put(game, fresh, after_next);
            }
            const u32 at_size = word(game, at + 4u);
            if (fresh != at + (at_size << 3)) {
                put(game, at, fresh);
            } else {
                const u32 merged = word(game, fresh + 4u);
                const u32 merged_next = word(game, fresh);
                put(game, at + 4u, at_size + merged);
                put(game, at, merged_next);
            }
            put(game, state + 0x14u, at);
        }
        previous = word(game, state + 0x14u);
        if (previous == 0u) {
            return 0u;
        }
        block = word(game, previous);
        size = word(game, block + 4u);
    }
}

} // namespace gt::game
