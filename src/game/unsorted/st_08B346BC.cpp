// Structured rewrites of functions from 08B346BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_08B346BC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B346BC;

// With interrupts masked, detaches the object's pending list (+8 head, +0xC tail) and appends it to the list at +0x14 when +0x20 is set.
// Otherwise every detached node is passed on (its word +4) to 0x08C7A990 after unmasking.
GT_FUNCTION(0x08B346BCu, func_08B346BC, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    const u32 mask = call_address(game, 0x08C7A888u, {object}).v0;
    const u32 state = word(game, object + 0x20u);
    u32 head = word(game, object + 8u);
    const u32 tail = word(game, object + 0xCu);
    put(game, object + 8u, 0u);
    put(game, object + 0xCu, 0u);
    const u32 queue_tail = word(game, object + 0x14u);
    if (state != 0u && head != 0u) {
        if (queue_tail == 0u) put(game, object + 0x10u, head);
        else put(game, queue_tail, head);
        put(game, object + 0x14u, tail);
        head = 0u;
    }
    call_address(game, 0x08C7A8A8u, {mask, tail});
    for (u32 node = head; node != 0u;) {
        const u32 value = word(game, node + 4u);
        const u32 next = word(game, node);
        call_address(game, 0x08C7A990u, {value});
        node = next;
    }
}

// Takes the recursive lock (argument 0): +0x18 owner thread, +0x20 depth, +0/+4 queue of waiters; a waiter sleeps and retries.
// With the flag (argument 1) set, a negative +0x24 takes the earlier depth and +0x1C the id from 0x08B2E0B0.
GT_FUNCTION(0x08B34748u, func_08B34748, Void, (Game &game, u32 lock, u32 a1)) {
    const u32 flag = a1 & 0xFFu;
    Frame frame(game, 0x40u);
    const u32 thread = func_08B2E6DC(game);
    bool queued;
    do {
        u32 id = 0xFFFFFFFFu;
        if (flag != 0u) id = func_08B2E0B0(game);
        const u32 mask = call_address(game, 0x08C7A888u, {}).v0;
        const u32 depth = word(game, lock + 0x20u);
        u32 answer;
        queued = false;
        if (depth == 0u) {
            answer = mask;
            put(game, lock + 0x18u, thread);
            put(game, lock + 0x20u, 1u);
        } else {
            answer = word(game, lock + 0x18u);
            if (thread == answer) {
                answer = depth + 1u;
                put(game, lock + 0x20u, answer);
            } else {
                answer = word(game, lock + 4u);
                const u32 waiter = frame.at(0u);
                put(game, waiter, 0u);
                put(game, waiter + 4u, thread);
                put(game, waiter + 8u, 0xFFFFFFFFu);
                put(game, waiter + 0xCu, 0u);
                put(game, waiter + 0x10u, 0xFFFFFFFFu);
                if (answer != 0u) put(game, answer, waiter);
                else put(game, lock, waiter);
                put(game, lock + 4u, waiter);
                queued = true;
            }
        }
        if (flag != 0u && !queued) {
            answer = word(game, lock + 0x24u);
            if (signed_of(answer) < 0) {
                put(game, lock + 0x24u, depth);
                put(game, lock + 0x1Cu, id);
            }
        }
        call_address(game, 0x08C7A8A8u, {mask});
        if (queued) {
            if (flag != 0u) func_08B2E0A4(game, id);
            call_address(game, 0x08C7AA98u, {});
        }
    } while (queued);
}

// Waits on the object while the calling thread holds its lock: saves the lock state in a stack node linked at +8/+0xC,
// releases the lock, sleeps if 0x08B349C4 says so, takes the lock again and restores the state.
GT_FUNCTION(0x08B34B2Cu, func_08B34B2C, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x30u);
    const u32 thread = func_08B2E6DC(game);
    const u32 mask = call_address(game, 0x08C7A888u, {}).v0;
    const u32 depth = word(game, object + 0x20u);
    bool released = false;
    if (depth != 0u) {
        const u32 owner = word(game, object + 0x18u);
        if (thread == owner) {
            const u32 field_1C = word(game, object + 0x1Cu);
            const u32 field_24 = word(game, object + 0x24u);
            const u32 tail = word(game, object + 0xCu);
            const u32 waiter = frame.at(0u);
            put(game, waiter + 4u, thread);
            put(game, waiter + 8u, field_1C);
            put(game, waiter + 0xCu, depth);
            put(game, waiter + 0x10u, field_24);
            put(game, waiter, 0u);
            if (tail != 0u) put(game, tail, waiter);
            else put(game, object + 8u, waiter);
            put(game, object + 0x20u, 1u);
            put(game, object + 0xCu, waiter);
            put(game, object + 0x24u, 0xFFFFFFFFu);
            put(game, object + 0x1Cu, 0xFFFFFFFFu);
            released = true;
        }
    }
    call_address(game, 0x08C7A8A8u, {mask, depth});
    if (!released) return;
    if (static_cast<u32>(func_08B349C4(game, object, 0u)) != 0u) call_address(game, 0x08C7AA98u, {object});
    func_08B34748(game, object, 0u);
    const u32 saved_depth = word(game, frame.at(0xCu));
    const u32 saved_24 = word(game, frame.at(0x10u));
    const u32 saved_1C = word(game, frame.at(8u));
    put(game, object + 0x20u, saved_depth);
    put(game, object + 0x1Cu, saved_1C);
    put(game, object + 0x24u, saved_24);
}

// Opens with 0x08C7A930 on the object's four words; if the handle lies across the region described at 0x08D694C0/C4, it is
// opened again (recursively) and the first one is closed with 0x08C7A938. Returns the handle.
GT_FUNCTION(0x08B35598u, func_08B35598, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    const u32 size_argument = word(game, object + 8u);
    const u32 last_argument = word(game, object + 0xCu);
    const u32 second_argument = word(game, object + 4u);
    u32 handle = call_address(game, 0x08C7A930u, {word(game, object), second_argument, size_argument, last_argument}).v0;
    if (signed_of(handle) > 0) {
        put(game, frame.at(0u), 0u);
        call_address(game, 0x08C7A950u, {handle, frame.at(0u)});
        const u32 size = word(game, object + 8u);
        const u32 region_size = word(game, 0x08D694C0u);
        const u32 address = word(game, frame.at(0u));
        const u32 region = word(game, 0x08D694C4u);
        const u32 end = address + ((size + 0xFFu) & 0xFFFFFF00u);
        const u32 region_end = region + ((region_size + 0xFFu) & 0xFFFFFF00u);
        if (region < end && address < region_end) {
            const u32 replacement = func_08B35598(game, object);
            call_address(game, 0x08C7A938u, {handle});
            handle = replacement;
        }
    }
    return handle;
}

// Searches the 8-byte entries of argument 0 with 0x08B3772C for the reader (argument 1) and writes the match to the reader's
// output (+0xC) as two offsets from its base (+0), or -1/-1. Returns whether there was a match.
GT_FUNCTION(0x08B37954u, func_08B37954, Word, (Game &game, u32 table, u32 reader)) {
    Frame frame(game, 0x10u);
    const u32 count = word(game, table + 0xCu);
    const u32 entries = word(game, table + 4u);
    const u32 position = word(game, reader + 0x10u);
    const u32 match = func_08B3772C(game, table, entries + count * 8u, reader);
    put(game, word(game, reader + 0xCu), 0xFFFFFFFFu);
    put(game, word(game, reader + 0xCu) + 4u, 0xFFFFFFFFu);
    u32 found = 0u;
    if (match != 0u) {
        const u32 base = word(game, reader);
        const u32 output = word(game, reader + 0xCu);
        found = 1u;
        put(game, output, position - base);
        const u32 base_again = word(game, reader);
        const u32 output_again = word(game, reader + 0xCu);
        put(game, output_again + 4u, match - base_again);
    }
    return found;
}

// Size of a list of 0x1C-byte nodes (argument 0 + 4; kind at +8, child list at +0x14): each node adds its child's size
// plus 0 (kind 2), 2 (kinds 3 and 4) or 1 (kind 1); any other kind ends the list.
GT_FUNCTION(0x08B37B44u, func_08B37B44, Word, (Game &game, u32 cursor)) {
    Frame frame(game, 0x20u);
    u32 total = 0u;
    while (true) {
        const u32 node = word(game, cursor + 4u);
        if (node == 0u) break;
        const u32 kind = u16_at(game, node + 8u);
        u32 extra;
        if (kind == 2u) extra = 0u;
        else if (kind == 3u || kind == 4u) extra = 2u;
        else if (kind == 1u) extra = 1u;
        else break;
        total += func_08B37B44(game, node + 0x14u) + extra;
        cursor = word(game, cursor + 4u) + 0x1Cu;
    }
    return total;
}

// Pushes a new 16-byte node onto bucket `argument 1` of the table at argument 0 + 4: it holds the handle's (argument 3)
// object, with a use added, the value (argument 2) and the old head.
GT_FUNCTION(0x08B380C4u, func_08B380C4, Void, (Game &game, u32 map, u32 bucket, u32 value, u32 handle)) {
    Frame frame(game, 0x20u);
    const u32 node = static_cast<u32>(func_08B62344(game, 0x10u));
    const u32 buckets = word(game, map + 4u);
    const u32 object = word(game, handle + 4u);
    const u32 slot = buckets + bucket * 4u;
    const u32 head = word(game, slot);
    put(game, node, 0x08CDA8F8u);
    put(game, node + 4u, object);
    if (object != 0u) put(game, object + 4u, word(game, object + 4u) + 1u);
    put(game, node, 0x08CDA8E8u);
    put(game, node + 8u, value);
    put(game, node + 0xCu, head);
    put(game, slot, node);
}

// Builds the result handle (argument 0) with 0x08B3A1C4; while the token kind at argument 2 is 1, parses the rest
// recursively and joins both values into a new node of kind 2. Returns the result handle.
GT_FUNCTION(0x08B396D4u, func_08B396D4, Void, (Game &game, u32 result, u32 context, u32 token)) {
    Frame frame(game, 0x30u);
    func_08B3A1C4(game, result, context, token);
    if (word(game, result + 4u) != 0u && word(game, token) == 1u) {
        const u32 next_token = func_08B39148(game, context);
        const u32 rest = frame.at(8u);
        put(game, token, next_token);
        func_08B396D4(game, rest, context, token);
        if (word(game, rest + 4u) != 0u) {
            const u32 value = static_cast<u32>(func_08B62344(game, 0x24u));
            func_08B38C78(game, value, 2u, result, rest);
            const u32 joined = frame.at(0u);
            put(game, joined, 0x08CDA8F8u);
            put(game, joined + 4u, value);
            if (value != 0u) put(game, value + 4u, word(game, value + 4u) + 1u);
            put(game, joined, 0x08CDA908u);
            take_value_125(game.rt, game.ctx, result, joined);
            func_08C50CCC(game, joined);
        }
        func_08C50CCC(game, rest);
    }
}

// Builds the value of the result handle (argument 0) for the node (argument 2) in the context (argument 1): after
// 0x08B39B80, an empty result gets a new node of kind 5 (none for kind 14), a filled one is combined with a recursive parse.
GT_FUNCTION(0x08B3A1C4u, func_08B3A1C4, Void, (Game &game, u32 result, u32 context, u32 node)) {
    Frame frame(game, 0x50u);
    func_08B39B80(game, result, context, node);
    if (word(game, result + 4u) != 0u) {
        const u32 inner = frame.at(0u);
        const u32 combined = frame.at(8u);
        func_08B3A1C4(game, inner, context, node);
        func_08B395AC(game, combined, context, result, inner);
        take_value_125(game.rt, game.ctx, result, combined);
        func_08C50CCC(game, combined);
        func_08C50CCC(game, inner);
    } else if (word(game, node) != 0xEu) {
        const u32 first = frame.at(0x18u);
        const u32 second = frame.at(0x10u);
        put(game, first + 4u, 0u);
        put(game, first, 0x08CDA908u);
        put(game, second + 4u, 0u);
        put(game, second, 0x08CDA908u);
        const u32 value = static_cast<u32>(func_08B62344(game, 0x24u));
        func_08B38C78(game, value, 5u, first, second);
        const u32 wrapper = frame.at(0x20u);
        put(game, wrapper, 0x08CDA8F8u);
        put(game, wrapper + 4u, value);
        if (value != 0u) put(game, value + 4u, word(game, value + 4u) + 1u);
        put(game, wrapper, 0x08CDA908u);
        take_value_125(game.rt, game.ctx, result, wrapper);
        func_08C50CCC(game, wrapper);
        func_08C50CCC(game, second);
        func_08C50CCC(game, first);
    }
}

// Passes the entries of the record (argument 1; size at +2, data at +4) to 0x08B215B8 for the destination (argument 0),
// with a count derived from the size: size - 8 below 16, (size - 16) / 7 below 72, else 0.
GT_FUNCTION(0x08B3A480u, func_08B3A480, Void, (Game &game, u32 destination, u32 record)) {
    Frame frame(game, 0x50u);
    const u32 size = u16_at(game, record + 2u);
    const u32 in_range = size - 0x10u < 0x38u ? 1u : 0u;
    u32 count = size - 8u;
    if (count >= 8u) count = in_range != 0u ? (size - 0x10u) / 7u : 0u;
    const u32 handle = func_08B21894(game, record);
    const u32 scratch = frame.at(0u);
    func_08B217A0(game, scratch);
    const u32 limit = in_range != 0u ? 0x96u : 0u;
    put8(game, scratch + 4u, 0x4Bu);
    if (count != 0u) func_08B217AC(game, scratch, handle, 0x4Bu, limit, 0u);
    func_08B215B8(game, destination, count, record + 4u, scratch, 0u);
}

} // namespace gt::game

GT_DECOMP(0x08B376B4u, gt::game::st_08B346BC::func_08B376B4, gt::ReturnKind::Word);
