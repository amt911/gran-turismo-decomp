// Structured rewrites of functions from 08AD8294 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AD8294 {

using namespace gt::game::structured;

namespace {

// Unlinks `node` from whatever circular list it is in (+0 next, +4 previous) and puts it at the front of the list at `anchor`.
static void move_to_front_109(Runtime &rt, u32 node, u32 anchor) {
    const u32 next = word(rt, node);
    put(rt, node + 0xCu, 0u);
    if (next != node) {
        put(rt, next + 4u, word(rt, node + 4u));
        const u32 previous = word(rt, node + 4u);
        put(rt, node + 4u, node);
        put(rt, previous, next);
        put(rt, node, node);
    }
    const u32 front = word(rt, anchor);
    put(rt, node + 4u, anchor);
    put(rt, front + 4u, node);
    const u32 link = word(rt, node + 4u);
    put(rt, node, front);
    put(rt, link, node);
}

} // namespace

// Logs a message: (buffer, path, four format values). Formats the header with the text after the path's first '/' (the whole path
// if there is none), expands it with the values at sp+0x820 and hands the result to 0x08AD8464.
void func_08AD83B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 buffer = argument(ctx, 0);
    const u32 path = argument(ctx, 1);
    const u32 first = argument(ctx, 2);
    const u32 second = argument(ctx, 3);
    const u32 extra_a = argument(ctx, 6);
    const u32 extra_b = argument(ctx, 7);
    GuestFrame frame(ctx, 0x830u);
    put(rt, frame.at(0x820u), argument(ctx, 4));
    put(rt, frame.at(0x824u), argument(ctx, 5));
    put(rt, frame.at(0x828u), extra_a);
    put(rt, frame.at(0x82Cu), extra_b);
    const u32 slash = call(rt, ctx, 0x08B7C9E4u, {path, 0x2Fu});
    const u32 name = slash != 0u ? slash + 1u : path;
    call(rt, ctx, guest::sprintf, {frame.at(0u), 0x08C9084Cu, buffer, name, first, second});
    call(rt, ctx, guest::vsprintf, {frame.at(0x400u), frame.at(0u), frame.at(0x820u)});
    // The logger is variadic and saves these registers: what the earlier calls left in them is passed on.
    call(rt, ctx, 0x08AD8464u,
         {frame.at(0x400u), frame.at(0u), frame.at(0x820u), name, first, second, extra_a, extra_b});
}

// Looks `name` up among the entries listed by 0x08ADB39C (into a stack array): returns word +8 of the first entry whose name
// (+0x18) is equal, or 0.
void func_08ADBD84(Runtime &rt, AllegrexContext &ctx) {
    const u32 name = argument(ctx, 0);
    GuestVarFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08AEB808u);
    const u32 entries = frame.alloca_bytes(word(rt, 0x08D40630u) * 4u, 0xFu, 4);
    const s32 total = signed_of(call(rt, ctx, 0x08ADB39Cu, {entries}));
    call(rt, ctx, 0x08AEB82Cu);
    for (s32 index = 0; index < total; ++index) {
        const u32 entry = word(rt, entries + static_cast<u32>(index) * 4u);
        const u32 entry_name = word(rt, entry + 0x18u);
        if (entry_name != 0u && call(rt, ctx, guest::strcmp, {entry_name, name}) == 0u) {
            give(ctx, word(rt, entry + 8u));
            return;
        }
    }
    give(ctx, 0u);
}

} // namespace st_08AD8294
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AD8294;

// (list, wanted, out): steps through `list` with 0x08AD8754, decoding each name with 0x08AD85F0 until one equals `wanted`;
// that decoded value goes to 0x08B7BB6C(out, value) and the result is 1. Returns 0 when there is no match.
GT_FUNCTION(0x08AD8800u, func_08AD8800, Word, (Game &game, u32 cursor, u32 wanted, u32 out)) {
    Frame frame(game, 0x820u);
    if (cursor == 0u) {
        return 0u;
    }
    const u32 token = frame.at(0u);
    const u32 decoded = frame.at(0x400u);
    u32 value;
    do {
        cursor = func_08AD8754(game, cursor, token);
        if (s8_at(game, cursor) == 0 && s8_at(game, token) == 0) {
            return 0u;
        }
        value = func_08AD85F0(game, token, decoded, 0x08C908A4u, 0x08C908A8u);
    } while (gt_libc_strcmp(game, decoded, wanted) != 0u);
    func_08B7BB6C(game, out, value);
    return 1u;
}

// Shutdown, when the flag at 0x08D405FC is set: releases every node of the list at 0x08D40600 with 0x08ADA528, frees the block
// at +0x24 with 0x08AD85C8 and clears the state.
GT_FUNCTION(0x08AD9FF0u, func_08AD9FF0, Void, (Game &game)) {
    constexpr u32 state = 0x08D405FCu;
    constexpr u32 list = 0x08D40600u;
    Frame frame(game, 0x10u);
    const u32 active = word(game, state);
    if (active == 0u) {
        return;
    }
    while (true) {
        u32 node = word(game, list + 4u);
        if (s32_at(game, node + 8u) < 0) node = 0u;
        if (node == 0u) break;
        func_08ADA528(game, word(game, node + 8u));
    }
    func_08AD85C8(game, word(game, state + 0x24u));
    put(game, state, 0u);
    put(game, state + 0x28u, 0u);
    for (u32 offset = 4u; offset <= 0x24u; offset += 4u) put(game, state + offset, 0u);
}

// Releases a reference to the entry `id` (and then to each parent id at +0x12): when its count at +0x10 runs out the node goes to
// the free list at 0x08D40610, its block at +0x18 is freed and its callback at +0x44 runs.
GT_FUNCTION(0x08ADA528u, func_08ADA528, Void, (Game &game, u32 id)) {
    Frame frame(game, 0x20u);
    while (true) {
        const u32 node = func_08AD9E74(game, id, 0x08C90C44u);
        if (node == 0u) break;
        func_08AEB808(game);
        const u32 remaining = u16_at(game, node + 0x10u) - 1u;
        put16(game, node + 0x10u, remaining);
        u32 block = 0u;
        u32 callback = 0u;
        u32 callback_first = 0u;
        u32 callback_second = 0u;
        s32 parent = -1;
        if (static_cast<s16>(remaining) <= 0) {
            block = word(game, node + 0x18u);
            callback = word(game, node + 0x44u);
            callback_first = word(game, node + 0x1Cu);
            parent = s16_at(game, node + 0x12u);
            callback_second = word(game, node + 0x24u);
            move_to_front_109(game, node, 0x08D40610u);
        }
        func_08AEB82C(game);
        if (block != 0u) {
            callback_first = 0u;
            func_08AD85C8(game, block);
        }
        if (callback != 0u) call_pointer(game, callback, {callback_first, callback_second});
        if (parent < 0) break;
        id = static_cast<u32>(parent);
    }
}

// (id, offset, destination, length): when the entry `id` exists, copies `length` bytes from `offset` in pieces limited by
// 0x08ADAB7C, each found by 0x08ADAA34. Returns the number of bytes copied.
GT_FUNCTION(0x08ADADC8u, func_08ADADC8, Word, (Game &game, u32 id, u32 offset, u32 destination, s32 length, u32, u32, u32, u32)) {
    Frame frame(game, 0x30u);
    s32 done = 0;
    if (func_08AD9E74(game, id, 0x08C90CE4u) != 0u) {
        while (done < length) {
            const u32 position = offset + static_cast<u32>(done);
            const s32 room = signed_of(func_08ADAB7C(game, id, position));
            const s32 rest = signed_of(static_cast<u32>(length) - static_cast<u32>(done));
            const u32 target = destination + static_cast<u32>(done);
            const s32 piece = rest < room ? rest : signed_of(func_08ADAB7C(game, id, position));
            if (piece <= 0) break;
            done = signed_of(static_cast<u32>(done) + static_cast<u32>(piece));
            const u32 source = func_08ADAA34(game, id, position);
            gt_libc_memcpy(game, target, source, static_cast<u32>(piece));
        }
    }
    return static_cast<u32>(done);
}

// Sets the flag byte +0x17 of the entry `id`: 0 when another flagged entry of the list at 0x08D40604 (other than its parent)
// overlaps its range [+0x1C, +0x1C + +0x20), otherwise 1. Returns the flag, or 0 when there is no entry.
GT_FUNCTION(0x08ADB138u, func_08ADB138, Word, (Game &game, u32 id)) {
    Frame frame(game, 0x10u);
    const u32 record = func_08AD9E74(game, id, 0x08C90D30u);
    if (record == 0u) {
        return 0u;
    }
    const u32 size = word(game, record + 0x20u);
    const s32 begin = s32_at(game, record + 0x1Cu);
    func_08AEB808(game);
    const s32 end = signed_of(static_cast<u32>(begin) + size);
    u32 node = word(game, 0x08D40604u);
    if (s32_at(game, node + 8u) < 0) node = 0u;
    bool overlapped = false;
    while (node != 0u) {
        if (record != node) {
            const u32 node_id = word(game, node + 8u);
            if (static_cast<u32>(s16_at(game, record + 0x12u)) != node_id) {
                const s32 start = s32_at(game, node + 0x1Cu);
                const u32 node_size = word(game, node + 0x20u);
                const bool starts_inside = start >= begin && start < end;
                const bool covers_begin = begin >= start && begin < signed_of(static_cast<u32>(start) + node_size);
                if ((starts_inside || covers_begin) && s8_at(game, node + 0x17u) != 0) {
                    overlapped = true;
                    break;
                }
            }
        }
        u32 next = word(game, node + 4u);
        if (s32_at(game, next + 8u) < 0) next = 0u;
        node = next;
    }
    const u32 flag = overlapped ? 0u : 1u;
    if (!overlapped) put8(game, record + 0x17u, flag);
    func_08AEB82C(game);
    return flag;
}

} // namespace gt::game

GT_DECOMP(0x08AD83B8u, gt::game::st_08AD8294::func_08AD83B8, gt::ReturnKind::Word);
GT_DECOMP(0x08ADBD84u, gt::game::st_08AD8294::func_08ADBD84, gt::ReturnKind::Word);
