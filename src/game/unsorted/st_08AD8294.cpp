// Structured rewrites of functions from 08AD8294 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Fills two 0x10-byte records of `object`: for index 0 and 1 runs virtual slot +0x28 with (object, index), then marks byte +8 with 0xFF.
void func_08AD8294(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    for (u32 index = 0u; index != 2u; ++index) {
        call_virtual(rt, ctx, object, 0x28u, {object, index});
        put8(rt, object + index * 0x10u + 8u, 0xFFu);
    }
}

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

// (list, wanted, out): steps through `list` with 0x08AD8754, decoding each name with 0x08AD85F0 until one equals `wanted`;
// that decoded value goes to 0x08B7BB6C(out, value) and the result is 1. Returns 0 when there is no match.
void func_08AD8800(Runtime &rt, AllegrexContext &ctx) {
    u32 cursor = argument(ctx, 0);
    const u32 wanted = argument(ctx, 1);
    const u32 out = argument(ctx, 2);
    GuestFrame frame(ctx, 0x820u);
    if (cursor == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 token = frame.at(0u);
    const u32 decoded = frame.at(0x400u);
    u32 value;
    do {
        cursor = call(rt, ctx, 0x08AD8754u, {cursor, token});
        if (s8_at(rt, cursor) == 0 && s8_at(rt, token) == 0) {
            give(ctx, 0u);
            return;
        }
        value = call(rt, ctx, 0x08AD85F0u, {token, decoded, 0x08C908A4u, 0x08C908A8u});
    } while (call(rt, ctx, guest::strcmp, {decoded, wanted}) != 0u);
    call(rt, ctx, 0x08B7BB6Cu, {out, value});
    give(ctx, 1u);
}

// (list, out): walks the nodes (+4 next, +8 value; a negative value is the end), copying each value into `out` when it is not null.
// Returns the number of nodes.
void func_08AD8C5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 list = argument(ctx, 0);
    u32 out = argument(ctx, 1);
    const bool store = out != 0u;
    u32 node = word(rt, list + 4u);
    if (s32_at(rt, node + 8u) < 0) node = 0u;
    u32 count = 0u;
    while (node != 0u) {
        ++count;
        if (store) put(rt, out, word(rt, node + 8u));
        u32 next = word(rt, node + 4u);
        out += 4u;
        if (s32_at(rt, next + 8u) < 0) next = 0u;
        node = next;
    }
    give(ctx, count);
}

// Drains queue number `index` (+0 entries of 0x10 bytes, +4 count, +0xC head): sends each entry's four words through 0x08AD98F0,
// then, under the lock, drops it and advances the head modulo the capacity.
void func_08AD9958(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = argument(ctx, 0);
    constexpr u32 manager = 0x08D405D0u;
    GuestFrame frame(ctx, 0x10u);
    const u32 queue = word(rt, manager + 0x18u) + index * 16u;
    s32 count = s32_at(rt, queue + 4u);
    while (count > 0) {
        const u32 head = word(rt, queue + 0xCu);
        const u32 entry = word(rt, queue) + head * 16u;
        call(rt, ctx, 0x08AD98F0u,
             {word(rt, entry), word(rt, entry + 4u), word(rt, entry + 8u), word(rt, entry + 0xCu)});
        call(rt, ctx, 0x08AEB808u);
        const s32 next = signed_of(word(rt, queue + 0xCu) + 1u);
        const s32 capacity = s32_at(rt, manager + 0x1Cu);
        if (capacity == 0) {
            rt.unsupported(0x08AD99C8u, 0x000001CDu, "break 0, 7: queue capacity is zero");
            return;
        }
        put(rt, queue + 4u, word(rt, queue + 4u) - 1u);
        const u32 new_head = static_cast<u32>(remainder(next, capacity));
        put(rt, queue + 0xCu, new_head);
        call(rt, ctx, 0x08AEB82Cu, {new_head});
        count = s32_at(rt, queue + 4u);
    }
    give(ctx, static_cast<u32>(count));
}

// Shutdown, when the flag at 0x08D405FC is set: releases every node of the list at 0x08D40600 with 0x08ADA528, frees the block
// at +0x24 with 0x08AD85C8 and clears the state.
void func_08AD9FF0(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 state = 0x08D405FCu;
    constexpr u32 list = 0x08D40600u;
    GuestFrame frame(ctx, 0x10u);
    const u32 active = word(rt, state);
    if (active == 0u) {
        give(ctx, active);
        return;
    }
    while (true) {
        u32 node = word(rt, list + 4u);
        if (s32_at(rt, node + 8u) < 0) node = 0u;
        if (node == 0u) break;
        give(ctx, node);
        call(rt, ctx, 0x08ADA528u, {word(rt, node + 8u)});
    }
    give(ctx, 0u);
    call(rt, ctx, 0x08AD85C8u, {word(rt, state + 0x24u)});
    put(rt, state, 0u);
    put(rt, state + 0x28u, 0u);
    for (u32 offset = 4u; offset <= 0x24u; offset += 4u) put(rt, state + offset, 0u);
}

// Releases a reference to the entry `id` (and then to each parent id at +0x12): when its count at +0x10 runs out the node goes to
// the free list at 0x08D40610, its block at +0x18 is freed and its callback at +0x44 runs.
void func_08ADA528(Runtime &rt, AllegrexContext &ctx) {
    u32 id = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    while (true) {
        const u32 node = call(rt, ctx, 0x08AD9E74u, {id, 0x08C90C44u});
        if (node == 0u) break;
        call(rt, ctx, 0x08AEB808u);
        const u32 remaining = u16_at(rt, node + 0x10u) - 1u;
        put16(rt, node + 0x10u, remaining);
        u32 block = 0u;
        u32 callback = 0u;
        u32 callback_first = 0u;
        u32 callback_second = 0u;
        s32 parent = -1;
        u32 left_in_v0 = remaining;
        if (static_cast<s16>(remaining) <= 0) {
            block = word(rt, node + 0x18u);
            callback = word(rt, node + 0x44u);
            callback_first = word(rt, node + 0x1Cu);
            parent = s16_at(rt, node + 0x12u);
            callback_second = word(rt, node + 0x24u);
            move_to_front_109(rt, node, 0x08D40610u);
            left_in_v0 = word(rt, node + 4u);
        }
        give(ctx, left_in_v0);
        call(rt, ctx, 0x08AEB82Cu);
        if (block != 0u) {
            callback_first = 0u;
            call(rt, ctx, 0x08AD85C8u, {block});
        }
        if (callback != 0u) call_pointer(rt, ctx, callback, {callback_first, callback_second});
        if (parent < 0) break;
        id = static_cast<u32>(parent);
    }
}

// (id, offset, destination, length): when the entry `id` exists, copies `length` bytes from `offset` in pieces limited by
// 0x08ADAB7C, each found by 0x08ADAA34. Returns the number of bytes copied.
void func_08ADADC8(Runtime &rt, AllegrexContext &ctx) {
    const u32 id = argument(ctx, 0);
    const u32 offset = argument(ctx, 1);
    const u32 destination = argument(ctx, 2);
    const s32 length = signed_of(argument(ctx, 3));
    GuestFrame frame(ctx, 0x30u);
    s32 done = 0;
    if (call(rt, ctx, 0x08AD9E74u, {id, 0x08C90CE4u}) != 0u) {
        while (done < length) {
            const u32 position = offset + static_cast<u32>(done);
            const s32 room = signed_of(call(rt, ctx, 0x08ADAB7Cu, {id, position}));
            const s32 rest = signed_of(static_cast<u32>(length) - static_cast<u32>(done));
            const u32 target = destination + static_cast<u32>(done);
            const s32 piece = rest < room ? rest : signed_of(call(rt, ctx, 0x08ADAB7Cu, {id, position}));
            if (piece <= 0) break;
            done = signed_of(static_cast<u32>(done) + static_cast<u32>(piece));
            const u32 source = call(rt, ctx, 0x08ADAA34u, {id, position});
            call(rt, ctx, guest::memcpy, {target, source, static_cast<u32>(piece)});
        }
    }
    give(ctx, static_cast<u32>(done));
}

// Sets the flag byte +0x17 of the entry `id`: 0 when another flagged entry of the list at 0x08D40604 (other than its parent)
// overlaps its range [+0x1C, +0x1C + +0x20), otherwise 1. Returns the flag, or 0 when there is no entry.
void func_08ADB138(Runtime &rt, AllegrexContext &ctx) {
    const u32 id = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 record = call(rt, ctx, 0x08AD9E74u, {id, 0x08C90D30u});
    if (record == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 size = word(rt, record + 0x20u);
    const s32 begin = s32_at(rt, record + 0x1Cu);
    call(rt, ctx, 0x08AEB808u);
    const s32 end = signed_of(static_cast<u32>(begin) + size);
    u32 node = word(rt, 0x08D40604u);
    if (s32_at(rt, node + 8u) < 0) node = 0u;
    bool overlapped = false;
    while (node != 0u) {
        if (record != node) {
            const u32 node_id = word(rt, node + 8u);
            if (static_cast<u32>(s16_at(rt, record + 0x12u)) != node_id) {
                const s32 start = s32_at(rt, node + 0x1Cu);
                const u32 node_size = word(rt, node + 0x20u);
                const bool starts_inside = start >= begin && start < end;
                const bool covers_begin = begin >= start && begin < signed_of(static_cast<u32>(start) + node_size);
                if ((starts_inside || covers_begin) && s8_at(rt, node + 0x17u) != 0) {
                    overlapped = true;
                    break;
                }
            }
        }
        u32 next = word(rt, node + 4u);
        if (s32_at(rt, next + 8u) < 0) next = 0u;
        node = next;
    }
    const u32 flag = overlapped ? 0u : 1u;
    if (!overlapped) put8(rt, record + 0x17u, flag);
    call(rt, ctx, 0x08AEB82Cu);
    give(ctx, flag);
}

// Creates an entry for `id` with 0x08ADB278: marks it (+0x10 = 1), starts it, moves it to the front of the list at 0x08D40644,
// then runs 0x08ADD674 on it and, if its +0x70 is set, 0x08AE2088(1).
void func_08ADBA04(Runtime &rt, AllegrexContext &ctx) {
    const u32 id = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 node = call(rt, ctx, 0x08ADB278u, {id, 0x08C90DECu});
    if (node == 0u) return;
    put8(rt, node + 0x10u, 1u);
    call(rt, ctx, 0x08ADF910u, {id, 0u});
    call(rt, ctx, 0x08ADC27Cu, {id, 1u});
    call(rt, ctx, 0x08AEB808u);
    move_to_front_109(rt, node, 0x08D40644u);
    const u32 child = word(rt, node + 0x70u);
    give(ctx, word(rt, node));
    call(rt, ctx, 0x08ADD674u, {node});
    call(rt, ctx, 0x08AEB82Cu);
    if (child != 0u) call(rt, ctx, 0x08AE2088u, {1u});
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

// (a, b, round, limit, scale): 64-bit integer of the entry's word +0xC times `scale` (soft double), passed through 0x08ADCF48
// when `round` is set; -1 when there is no entry.
void func_08ADD114(Runtime &rt, AllegrexContext &ctx) {
    const u32 round = argument(ctx, 2);
    const u32 limit = argument(ctx, 3);
    const float scale = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 entry = call(rt, ctx, 0x08ADBE98u, {argument(ctx, 0), argument(ctx, 1), 0u});
    if (entry == 0u) {
        give_pair(ctx, 0xFFFFFFFFu, 0xFFFFFFFFu);
        return;
    }
    const GuestResult value = call_full(rt, ctx, 0x08B71CE0u, {word(rt, entry + 0xCu)});
    const GuestResult factor = call_full(rt, ctx, 0x08B70F28u, {}, {scale});
    const GuestResult product = call_full(rt, ctx, 0x08B71394u, {value.v0, value.v1, factor.v0, factor.v1});
    const GuestResult integer = call_full(rt, ctx, 0x08B6F300u, {product.v0, product.v1});
    u32 low = integer.v0;
    u32 high = integer.v1;
    if (round != 0u) {
        // a1 is not set here: the callee gets what 0x08B6F300 left in it.
        low = call(rt, ctx, 0x08ADCF48u, {entry, integer.a1, integer.v0, integer.v1, limit});
        high = static_cast<u32>(signed_of(low) >> 31);
    }
    give_pair(ctx, low, high);
}

} // namespace st_08AD8294
} // namespace gt::game

GT_DECOMP(0x08AD8294u, gt::game::st_08AD8294::func_08AD8294, gt::ReturnKind::Word);
GT_DECOMP(0x08AD83B8u, gt::game::st_08AD8294::func_08AD83B8, gt::ReturnKind::Word);
GT_DECOMP(0x08AD8800u, gt::game::st_08AD8294::func_08AD8800, gt::ReturnKind::Word);
GT_DECOMP(0x08AD8C5Cu, gt::game::st_08AD8294::func_08AD8C5C, gt::ReturnKind::Word);
GT_DECOMP(0x08AD9958u, gt::game::st_08AD8294::func_08AD9958, gt::ReturnKind::Word);
GT_DECOMP(0x08AD9FF0u, gt::game::st_08AD8294::func_08AD9FF0, gt::ReturnKind::Word);
GT_DECOMP(0x08ADA528u, gt::game::st_08AD8294::func_08ADA528, gt::ReturnKind::Word);
GT_DECOMP(0x08ADADC8u, gt::game::st_08AD8294::func_08ADADC8, gt::ReturnKind::Word);
GT_DECOMP(0x08ADB138u, gt::game::st_08AD8294::func_08ADB138, gt::ReturnKind::Word);
GT_DECOMP(0x08ADBA04u, gt::game::st_08AD8294::func_08ADBA04, gt::ReturnKind::Word);
GT_DECOMP(0x08ADBD84u, gt::game::st_08AD8294::func_08ADBD84, gt::ReturnKind::Word);
GT_DECOMP(0x08ADD114u, gt::game::st_08AD8294::func_08ADD114, gt::ReturnKind::DoubleWord);
