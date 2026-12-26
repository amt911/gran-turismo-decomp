// Structured rewrites of functions from 08BADF14 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BADF14 {

using namespace gt::game::structured;

// Introsort loop over 8-byte records [first, last) with depth limit `limit` (a2): under 0x88 bytes returns 1; a zero limit
// or the limit reached tail-calls 0x08BDAA80; each round picks a median pivot by key, splits with 0x08BDA6D8, recurses on
// the upper part and continues on the lower.
void func_08BDABCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0), limit = argument(ctx, 2);
    u32 last = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    if (signed_of(last - first) < 0x88) {
        give(ctx, 1u);
        return;
    }
    if (limit == 0u) {
        give(ctx, 0u);
        tail_call(ctx, 0x08BDAA80u, {first, last, last, argument(ctx, 3)});
        return;
    }
    u32 depth = limit;
    put(rt, frame.at(0x14u), 0u);
    for (;;) {
        const s32 count = signed_of(last - first) >> 3;
        const u32 middle = first + static_cast<u32>(count / 2) * 8u;
        const u32 middle_key = word(rt, middle), first_key = word(rt, first);
        put(rt, frame.at(0x10u), last - 8u);
        const s32 first_middle = signed_of(call(rt, ctx, 0x08B35FD8u, {first_key, middle_key}));
        depth -= 1u;
        u32 pivot = first;
        u32 last_key;
        if (first_middle < 0) {
            last_key = word(rt, last - 8u);
            if (signed_of(call(rt, ctx, 0x08B35FD8u, {middle_key, last_key})) < 0) {
                pivot = middle;
            } else if (signed_of(call(rt, ctx, 0x08B35FD8u, {first_key, last_key})) < 0) {
                pivot = word(rt, frame.at(0x10u));
            }
        } else {
            last_key = word(rt, last - 8u);
            if (signed_of(call(rt, ctx, 0x08B35FD8u, {first_key, last_key})) >= 0) {
                if (signed_of(call(rt, ctx, 0x08B35FD8u, {middle_key, last_key})) < 0) {
                    pivot = word(rt, frame.at(0x10u));
                } else {
                    pivot = middle;
                }
            }
        }
        const u32 low = word(rt, pivot), high = word(rt, pivot + 4u);
        put(rt, frame.at(0u), low);
        const u32 rounds = word(rt, frame.at(0x14u));
        put(rt, frame.at(4u), high);
        put(rt, frame.at(0x14u), rounds + 1u);
        const u32 split = call(rt, ctx, 0x08BDA6D8u, {first, last, frame.at(0u), last_key});
        call(rt, ctx, 0x08BDABCCu, {split, last, depth, split});
        if (signed_of(split - first) < 0x88) {
            give(ctx, 1u);
            return;
        }
        last = split;
        if (word(rt, frame.at(0x14u)) == limit) {
            give(ctx, limit);
            tail_call(ctx, 0x08BDAA80u, {first, last, last, split});
            return;
        }
    }
}

// Heap build over 8-byte records [start, end) (a0, a1): under 16 bytes does nothing and returns 1; otherwise calls
// 0x08BDB668(start, index, count) for index from (count - 2) / 2 down to 0 with the record at that index in t0:t1.
void func_08BDB740(Runtime &rt, AllegrexContext &ctx) {
    const u32 start = argument(ctx, 0);
    const s32 length = signed_of(argument(ctx, 1) - start);
    GuestFrame frame(ctx, 0x20u);
    if (length < 0x10) {
        give(ctx, 1u);
        return;
    }
    const s32 count = length >> 3;
    const s32 top = (count - 2) / 2;
    u32 record = start + static_cast<u32>(top) * 8u;
    u32 spare = argument(ctx, 3);
    for (s32 index = top; index >= 0; --index) {
        const u32 low = word(rt, record), high = word(rt, record + 4u);
        call(rt, ctx, 0x08BDB668u, {start, static_cast<u32>(index), static_cast<u32>(count), spare, low, high});
        spare = 0u;
        record -= 8u;
    }
}

// Heap-sort step over 8-byte records [start, end) (a0, a1): under 16 bytes returns 1; otherwise moves the first record over the
// top one and sifts with 0x08BDB668(start, 0, left / 8) while 16 bytes or more remain, ending with v0 = 1.
void func_08BDB9EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 start = argument(ctx, 0), end = argument(ctx, 1);
    const u32 length = end - start;
    GuestFrame frame(ctx, 0x20u);
    if (signed_of(length) < 0x10) {
        give(ctx, 1u);
        return;
    }
    u32 record = end;
    s32 left = signed_of(length);
    u32 spare = argument(ctx, 3);
    do {
        record -= 8u;
        left -= 8;
        const u32 first = word(rt, start), second = word(rt, start + 4u);
        const u32 low = word(rt, record), high = word(rt, record + 4u);
        put(rt, record, first);
        put(rt, record + 4u, second);
        call(rt, ctx, 0x08BDB668u, {start, 0u, static_cast<u32>(left >> 3), spare, low, high});
        spare = 0u;
    } while (left >= 0x10);
    give(ctx, 1u);
}

} // namespace st_08BADF14
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BADF14;

// Tail-calls the virtual method at slot 0x80 of the object at *self with (self, 0).
GT_FUNCTION(0x08BADF14u, func_08BADF14, Word, (Game &game, u32 self)) {
    const u32 table = word(game, self);
    low_word_before(game, table);
    return call_address(game, word(game, table + 0x80u), {self, 0u}).v0;
}

// Assigns the pooled handle *other (count at +0x10 raised when non-null) to *self, releasing the old one through
// 0x08BB1F48's pool (0x08BB1D0C allocator, node at +0x1C, 0x08BB1FF0) when its count drops to zero. Returns self.
GT_FUNCTION(0x08BB2660u, func_08BB2660, Void, (Game &game, u32 self, u32 other)) {
    Frame frame(game, 0x30u);
    const u32 incoming = word(game, other);
    if (incoming != 0u) put(game, incoming + 0x10u, word(game, incoming + 0x10u) + 1u);
    const u32 old = word(game, self);
    put(game, self, incoming);
    if (old != 0u) {
        const u32 uses = word(game, old + 0x10u) - 1u;
        put(game, old + 0x10u, uses);
        if (uses == 0u) {
            const u32 link = word(game, old + 0xCu);
            const u32 pool = func_08BB1F48(game);
            put(game, frame.at(0u), 4u);
            u32 node = word(game, pool + 0x34u);
            if (node == 0u || word(game, node + 0x10u) != 4u) {
                node = word(game, func_08BB1D0C(game, word(game, pool + 0x24u), word(game, pool + 0x28u), frame.at(0u), 0x08BB1B40u));
                put(game, pool + 0x34u, node);
            }
            if (link != 0u) {
                const u32 count = word(game, node + 0x1Cu) - 1u;
                const u32 head = word(game, node + 0xCu);
                put(game, node + 0x1Cu, count);
                put(game, link, head);
                put(game, node + 0xCu, link);
            }
            put(game, old + 0xCu, 0u);
            func_08BB1FF0(game, old);
            const u32 handles = func_08BB1F48(game);
            put(game, frame.at(0u), 0x14u);
            u32 entry = word(game, handles + 0x34u);
            if (entry == 0u || word(game, entry + 0x10u) != 0x14u) {
                entry = word(game, func_08BB1D0C(game, word(game, handles + 0x24u), word(game, handles + 0x28u), frame.at(0u), 0x08BB1B40u));
                put(game, handles + 0x34u, entry);
            }
            const u32 count = word(game, entry + 0x1Cu) - 1u;
            const u32 head = word(game, entry + 0xCu);
            put(game, entry + 0x1Cu, count);
            put(game, old, head);
            put(game, entry + 0xCu, old);
        }
    }
}

// Tail-calls the virtual method at slot +8 of the object in a1 on itself, or returns immediately when it is null.
GT_FUNCTION(0x08BDAEBCu, func_08BDAEBC, Void, (Game &game, u32, u32 object)) {
    if (object == 0u) return;
    const u32 table = word(game, object);
    call_address(game, word(game, table + 8u), {object, object});
}

} // namespace gt::game

GT_DECOMP(0x08BDABCCu, gt::game::st_08BADF14::func_08BDABCC, gt::ReturnKind::Word);
GT_DECOMP(0x08BDB740u, gt::game::st_08BADF14::func_08BDB740, gt::ReturnKind::Word);
GT_DECOMP(0x08BDB9ECu, gt::game::st_08BADF14::func_08BDB9EC, gt::ReturnKind::Word);
