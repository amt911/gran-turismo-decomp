// Structured rewrites of functions from 08B346BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B346BC {

using namespace gt::game::structured;

namespace {

// The handle at `target` takes the object held by the handle at `source` (+4): the old one drops a use (virtual +4 at zero), the new one gains one.
static void take_value_125(Runtime &rt, AllegrexContext &ctx, u32 target, u32 source) {
    if (target == source) return;
    const u32 old = word(rt, target + 4u);
    if (old != 0u) {
        const u32 uses = word(rt, old + 4u) - 1u;
        put(rt, old + 4u, uses);
        if (uses == 0u) call_virtual(rt, ctx, old, 4u, {old});
    }
    const u32 value = word(rt, source + 4u);
    put(rt, target + 4u, value);
    if (value != 0u) put(rt, value + 4u, word(rt, value + 4u) + 1u);
}

} // namespace

// With interrupts masked, detaches the object's pending list (+8 head, +0xC tail) and appends it to the list at +0x14 when +0x20 is set.
// Otherwise every detached node is passed on (its word +4) to 0x08C7A990 after unmasking.
void func_08B346BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 mask = call(rt, ctx, 0x08C7A888u, {object});
    const u32 state = word(rt, object + 0x20u);
    u32 head = word(rt, object + 8u);
    const u32 tail = word(rt, object + 0xCu);
    put(rt, object + 8u, 0u);
    put(rt, object + 0xCu, 0u);
    const u32 queue_tail = word(rt, object + 0x14u);
    if (state != 0u && head != 0u) {
        if (queue_tail == 0u) put(rt, object + 0x10u, head);
        else put(rt, queue_tail, head);
        put(rt, object + 0x14u, tail);
        head = 0u;
    }
    give(ctx, state);
    call(rt, ctx, 0x08C7A8A8u, {mask, tail});
    for (u32 node = head; node != 0u;) {
        const u32 value = word(rt, node + 4u);
        const u32 next = word(rt, node);
        call(rt, ctx, 0x08C7A990u, {value});
        node = next;
    }
}

// Takes the recursive lock (argument 0): +0x18 owner thread, +0x20 depth, +0/+4 queue of waiters; a waiter sleeps and retries.
// With the flag (argument 1) set, a negative +0x24 takes the earlier depth and +0x1C the id from 0x08B2E0B0.
void func_08B34748(Runtime &rt, AllegrexContext &ctx) {
    const u32 lock = argument(ctx, 0);
    const u32 flag = argument(ctx, 1) & 0xFFu;
    GuestFrame frame(ctx, 0x40u);
    const u32 thread = call(rt, ctx, 0x08B2E6DCu, {lock});
    bool queued;
    do {
        u32 id = 0xFFFFFFFFu;
        if (flag != 0u) id = call(rt, ctx, 0x08B2E0B0u);
        const u32 mask = call(rt, ctx, 0x08C7A888u);
        const u32 depth = word(rt, lock + 0x20u);
        u32 answer;
        queued = false;
        if (depth == 0u) {
            answer = mask;
            put(rt, lock + 0x18u, thread);
            put(rt, lock + 0x20u, 1u);
        } else {
            answer = word(rt, lock + 0x18u);
            if (thread == answer) {
                answer = depth + 1u;
                put(rt, lock + 0x20u, answer);
            } else {
                answer = word(rt, lock + 4u);
                const u32 waiter = frame.at(0u);
                put(rt, waiter, 0u);
                put(rt, waiter + 4u, thread);
                put(rt, waiter + 8u, 0xFFFFFFFFu);
                put(rt, waiter + 0xCu, 0u);
                put(rt, waiter + 0x10u, 0xFFFFFFFFu);
                if (answer != 0u) put(rt, answer, waiter);
                else put(rt, lock, waiter);
                put(rt, lock + 4u, waiter);
                queued = true;
            }
        }
        if (flag != 0u && !queued) {
            answer = word(rt, lock + 0x24u);
            if (signed_of(answer) < 0) {
                put(rt, lock + 0x24u, depth);
                put(rt, lock + 0x1Cu, id);
            }
        }
        give(ctx, answer);
        call(rt, ctx, 0x08C7A8A8u, {mask});
        if (queued) {
            if (flag != 0u) call(rt, ctx, 0x08B2E0A4u, {id});
            call(rt, ctx, 0x08C7AA98u);
        }
    } while (queued);
}

// Waits on the object while the calling thread holds its lock: saves the lock state in a stack node linked at +8/+0xC,
// releases the lock, sleeps if 0x08B349C4 says so, takes the lock again and restores the state.
void func_08B34B2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 thread = call(rt, ctx, 0x08B2E6DCu, {object});
    const u32 mask = call(rt, ctx, 0x08C7A888u);
    const u32 depth = word(rt, object + 0x20u);
    bool released = false;
    if (depth != 0u) {
        const u32 owner = word(rt, object + 0x18u);
        give(ctx, owner);
        if (thread == owner) {
            const u32 field_1C = word(rt, object + 0x1Cu);
            const u32 field_24 = word(rt, object + 0x24u);
            const u32 tail = word(rt, object + 0xCu);
            const u32 waiter = frame.at(0u);
            put(rt, waiter + 4u, thread);
            put(rt, waiter + 8u, field_1C);
            put(rt, waiter + 0xCu, depth);
            put(rt, waiter + 0x10u, field_24);
            put(rt, waiter, 0u);
            if (tail != 0u) put(rt, tail, waiter);
            else put(rt, object + 8u, waiter);
            give(ctx, 1u);
            put(rt, object + 0x20u, 1u);
            put(rt, object + 0xCu, waiter);
            put(rt, object + 0x24u, 0xFFFFFFFFu);
            put(rt, object + 0x1Cu, 0xFFFFFFFFu);
            released = true;
        }
    }
    call(rt, ctx, 0x08C7A8A8u, {mask, depth});
    if (!released) return;
    if (call(rt, ctx, 0x08B349C4u, {object, 0u}) != 0u) call(rt, ctx, 0x08C7AA98u, {object});
    call(rt, ctx, 0x08B34748u, {object, 0u});
    const u32 saved_depth = word(rt, frame.at(0xCu));
    const u32 saved_24 = word(rt, frame.at(0x10u));
    const u32 saved_1C = word(rt, frame.at(8u));
    put(rt, object + 0x20u, saved_depth);
    put(rt, object + 0x1Cu, saved_1C);
    put(rt, object + 0x24u, saved_24);
    give(ctx, saved_1C);
}

// Opens with 0x08C7A930 on the object's four words; if the handle lies across the region described at 0x08D694C0/C4, it is
// opened again (recursively) and the first one is closed with 0x08C7A938. Returns the handle.
void func_08B35598(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 size_argument = word(rt, object + 8u);
    const u32 last_argument = word(rt, object + 0xCu);
    const u32 second_argument = word(rt, object + 4u);
    u32 handle = call(rt, ctx, 0x08C7A930u, {word(rt, object), second_argument, size_argument, last_argument});
    if (signed_of(handle) > 0) {
        put(rt, frame.at(0u), 0u);
        call(rt, ctx, 0x08C7A950u, {handle, frame.at(0u)});
        const u32 size = word(rt, object + 8u);
        const u32 region_size = word(rt, 0x08D694C0u);
        const u32 address = word(rt, frame.at(0u));
        const u32 region = word(rt, 0x08D694C4u);
        const u32 end = address + ((size + 0xFFu) & 0xFFFFFF00u);
        const u32 region_end = region + ((region_size + 0xFFu) & 0xFFFFFF00u);
        if (region < end && address < region_end) {
            const u32 replacement = call(rt, ctx, 0x08B35598u, {object});
            call(rt, ctx, 0x08C7A938u, {handle});
            handle = replacement;
        }
    }
    give(ctx, handle);
}

// Variadic front end: spills arguments 1-7 to the stack and calls 0x08B3A710 with argument 0, a pointer to them and the rest.
void func_08B376B4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    for (u32 i = 1u; i < 8u; ++i) put(rt, frame.at(0x20u + i * 4u), argument(ctx, i));
    const u32 list = frame.at(0x24u);
    put(rt, frame.at(0u), list);
    give(ctx, list);
    call(rt, ctx, 0x08B3A710u,
         {argument(ctx, 0), list, argument(ctx, 2), argument(ctx, 3), argument(ctx, 4), argument(ctx, 5), argument(ctx, 6),
          argument(ctx, 7)});
}

// Searches the 8-byte entries of argument 0 with 0x08B3772C for the reader (argument 1) and writes the match to the reader's
// output (+0xC) as two offsets from its base (+0), or -1/-1. Returns whether there was a match.
void func_08B37954(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 0);
    const u32 reader = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 count = word(rt, table + 0xCu);
    const u32 entries = word(rt, table + 4u);
    const u32 position = word(rt, reader + 0x10u);
    const u32 match = call(rt, ctx, 0x08B3772Cu, {table, entries + count * 8u, reader});
    put(rt, word(rt, reader + 0xCu), 0xFFFFFFFFu);
    put(rt, word(rt, reader + 0xCu) + 4u, 0xFFFFFFFFu);
    u32 found = 0u;
    if (match != 0u) {
        const u32 base = word(rt, reader);
        const u32 output = word(rt, reader + 0xCu);
        found = 1u;
        put(rt, output, position - base);
        const u32 base_again = word(rt, reader);
        const u32 output_again = word(rt, reader + 0xCu);
        put(rt, output_again + 4u, match - base_again);
    }
    give(ctx, found);
}

// Size of a list of 0x1C-byte nodes (argument 0 + 4; kind at +8, child list at +0x14): each node adds its child's size
// plus 0 (kind 2), 2 (kinds 3 and 4) or 1 (kind 1); any other kind ends the list.
void func_08B37B44(Runtime &rt, AllegrexContext &ctx) {
    u32 cursor = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    u32 total = 0u;
    while (true) {
        const u32 node = word(rt, cursor + 4u);
        if (node == 0u) break;
        const u32 kind = u16_at(rt, node + 8u);
        u32 extra;
        if (kind == 2u) extra = 0u;
        else if (kind == 3u || kind == 4u) extra = 2u;
        else if (kind == 1u) extra = 1u;
        else break;
        total += call(rt, ctx, 0x08B37B44u, {node + 0x14u}) + extra;
        cursor = word(rt, cursor + 4u) + 0x1Cu;
    }
    give(ctx, total);
}

// Depth-first walk of a graph: marks node `index` (argument 2) in the bit set (argument 1) and recurses into each unmarked
// target of its edge list (table at argument 0 + 4) whose type is, or converts to, the one at 0x08D694D8.
void func_08B37C24(Runtime &rt, AllegrexContext &ctx) {
    const u32 graph = argument(ctx, 0);
    const u32 visited = argument(ctx, 1);
    const s32 index = signed_of(argument(ctx, 2));
    GuestFrame frame(ctx, 0x20u);
    const u32 mark = word(rt, visited) + static_cast<u32>(index / 8);
    put8(rt, mark, (1u << (static_cast<u32>(index % 8) & 31u)) | u8_at(rt, mark));
    const u32 table = word(rt, graph + 4u);
    u32 edge = word(rt, table + static_cast<u32>(index) * 4u);
    give(ctx, table);
    for (; edge != 0u; edge = word(rt, edge + 0xCu)) {
        const u32 type = word(rt, edge + 4u);
        const u32 wanted = word(rt, 0x08D694D8u);
        if (type != wanted) {
            if (type == 0u || wanted == 0u) {
                give(ctx, wanted);
                continue;
            }
            const u32 type_id = call_virtual(rt, ctx, type, 8u, {type});
            const u32 wanted_type = word(rt, 0x08D694D8u);
            if (type_id != call_virtual(rt, ctx, wanted_type, 8u, {wanted_type})) continue;
            const u32 source = word(rt, edge + 4u);
            if (call_virtual(rt, ctx, source, 0xCu, {source, word(rt, 0x08D694D8u)}) == 0u) continue;
        }
        const s32 target = s32_at(rt, edge + 8u);
        const u32 byte = u8_at(rt, word(rt, visited) + static_cast<u32>(target / 8));
        const s32 bit = target % 8;
        give(ctx, static_cast<u32>(bit));
        if (((byte >> (static_cast<u32>(bit) & 31u)) & 1u) == 0u) {
            call(rt, ctx, 0x08B37C24u, {graph, visited, static_cast<u32>(target)});
        }
    }
}

// Pushes a new 16-byte node onto bucket `argument 1` of the table at argument 0 + 4: it holds the handle's (argument 3)
// object, with a use added, the value (argument 2) and the old head.
void func_08B380C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 map = argument(ctx, 0);
    const u32 bucket = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    const u32 handle = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 node = call(rt, ctx, 0x08B62344u, {0x10u});
    const u32 buckets = word(rt, map + 4u);
    const u32 object = word(rt, handle + 4u);
    const u32 slot = buckets + bucket * 4u;
    const u32 head = word(rt, slot);
    put(rt, node, 0x08CDA8F8u);
    put(rt, node + 4u, object);
    if (object != 0u) put(rt, object + 4u, word(rt, object + 4u) + 1u);
    put(rt, node, 0x08CDA8E8u);
    put(rt, node + 8u, value);
    put(rt, node + 0xCu, head);
    put(rt, slot, node);
    give(ctx, 0x08CDA8E8u);
}

// Builds the result handle (argument 0) with 0x08B3A1C4; while the token kind at argument 2 is 1, parses the rest
// recursively and joins both values into a new node of kind 2. Returns the result handle.
void func_08B396D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 context = argument(ctx, 1);
    const u32 token = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08B3A1C4u, {result, context, token});
    if (word(rt, result + 4u) != 0u && word(rt, token) == 1u) {
        const u32 next_token = call(rt, ctx, 0x08B39148u, {context});
        const u32 rest = frame.at(8u);
        put(rt, token, next_token);
        call(rt, ctx, 0x08B396D4u, {rest, context, token});
        if (word(rt, rest + 4u) != 0u) {
            const u32 value = call(rt, ctx, 0x08B62344u, {0x24u});
            call(rt, ctx, 0x08B38C78u, {value, 2u, result, rest});
            const u32 joined = frame.at(0u);
            put(rt, joined, 0x08CDA8F8u);
            put(rt, joined + 4u, value);
            if (value != 0u) put(rt, value + 4u, word(rt, value + 4u) + 1u);
            put(rt, joined, 0x08CDA908u);
            take_value_125(rt, ctx, result, joined);
            call(rt, ctx, 0x08C50CCCu, {joined});
        }
        call(rt, ctx, 0x08C50CCCu, {rest});
    }
    give(ctx, result);
}

// Builds the value of the result handle (argument 0) for the node (argument 2) in the context (argument 1): after
// 0x08B39B80, an empty result gets a new node of kind 5 (none for kind 14), a filled one is combined with a recursive parse.
void func_08B3A1C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 context = argument(ctx, 1);
    const u32 node = argument(ctx, 2);
    GuestFrame frame(ctx, 0x50u);
    call(rt, ctx, 0x08B39B80u, {result, context, node});
    if (word(rt, result + 4u) != 0u) {
        const u32 inner = frame.at(0u);
        const u32 combined = frame.at(8u);
        call(rt, ctx, 0x08B3A1C4u, {inner, context, node});
        call(rt, ctx, 0x08B395ACu, {combined, context, result, inner});
        take_value_125(rt, ctx, result, combined);
        call(rt, ctx, 0x08C50CCCu, {combined});
        call(rt, ctx, 0x08C50CCCu, {inner});
    } else if (word(rt, node) != 0xEu) {
        const u32 first = frame.at(0x18u);
        const u32 second = frame.at(0x10u);
        put(rt, first + 4u, 0u);
        put(rt, first, 0x08CDA908u);
        put(rt, second + 4u, 0u);
        put(rt, second, 0x08CDA908u);
        const u32 value = call(rt, ctx, 0x08B62344u, {0x24u});
        call(rt, ctx, 0x08B38C78u, {value, 5u, first, second});
        const u32 wrapper = frame.at(0x20u);
        put(rt, wrapper, 0x08CDA8F8u);
        put(rt, wrapper + 4u, value);
        if (value != 0u) put(rt, value + 4u, word(rt, value + 4u) + 1u);
        put(rt, wrapper, 0x08CDA908u);
        take_value_125(rt, ctx, result, wrapper);
        call(rt, ctx, 0x08C50CCCu, {wrapper});
        call(rt, ctx, 0x08C50CCCu, {second});
        call(rt, ctx, 0x08C50CCCu, {first});
    }
    give(ctx, result);
}

// Passes the entries of the record (argument 1; size at +2, data at +4) to 0x08B215B8 for the destination (argument 0),
// with a count derived from the size: size - 8 below 16, (size - 16) / 7 below 72, else 0.
void func_08B3A480(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    const u32 size = u16_at(rt, record + 2u);
    const u32 in_range = size - 0x10u < 0x38u ? 1u : 0u;
    u32 count = size - 8u;
    if (count >= 8u) count = in_range != 0u ? (size - 0x10u) / 7u : 0u;
    const u32 handle = call(rt, ctx, 0x08B21894u, {record, in_range});
    const u32 scratch = frame.at(0u);
    call(rt, ctx, 0x08B217A0u, {scratch});
    const u32 limit = in_range != 0u ? 0x96u : 0u;
    put8(rt, scratch + 4u, 0x4Bu);
    if (count != 0u) call(rt, ctx, 0x08B217ACu, {scratch, handle, 0x4Bu, limit, 0u});
    call(rt, ctx, 0x08B215B8u, {destination, count, record + 4u, scratch, 0u});
    give(ctx, destination);
}

} // namespace st_08B346BC
} // namespace gt::game

GT_DECOMP(0x08B346BCu, gt::game::st_08B346BC::func_08B346BC, gt::ReturnKind::Word);
GT_DECOMP(0x08B34748u, gt::game::st_08B346BC::func_08B34748, gt::ReturnKind::Word);
GT_DECOMP(0x08B34B2Cu, gt::game::st_08B346BC::func_08B34B2C, gt::ReturnKind::Word);
GT_DECOMP(0x08B35598u, gt::game::st_08B346BC::func_08B35598, gt::ReturnKind::Word);
GT_DECOMP(0x08B376B4u, gt::game::st_08B346BC::func_08B376B4, gt::ReturnKind::Word);
GT_DECOMP(0x08B37954u, gt::game::st_08B346BC::func_08B37954, gt::ReturnKind::Word);
GT_DECOMP(0x08B37B44u, gt::game::st_08B346BC::func_08B37B44, gt::ReturnKind::Word);
GT_DECOMP(0x08B37C24u, gt::game::st_08B346BC::func_08B37C24, gt::ReturnKind::Word);
GT_DECOMP(0x08B380C4u, gt::game::st_08B346BC::func_08B380C4, gt::ReturnKind::Word);
GT_DECOMP(0x08B396D4u, gt::game::st_08B346BC::func_08B396D4, gt::ReturnKind::Word);
GT_DECOMP(0x08B3A1C4u, gt::game::st_08B346BC::func_08B3A1C4, gt::ReturnKind::Word);
GT_DECOMP(0x08B3A480u, gt::game::st_08B346BC::func_08B3A480, gt::ReturnKind::Word);
