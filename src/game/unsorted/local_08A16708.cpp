// Functions that share the helpers of this file.
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 copy_order_state(Game &game, u32 to, u32 from, u32 scratch) {
    u32 result = 0u;
    put(game, to, word(game, from));
    for (u32 k = 4u; k != 0x10u; k += 4u) put(game, to + k, word(game, from + k));
    put8(game, to + 0x10u, u8_at(game, from + 0x10u));
    put8(game, to + 0x11u, u8_at(game, from + 0x11u));
    for (u32 k = 0x14u; k != 0x3Cu; k += 4u) put(game, to + k, word(game, from + k));
    for (u32 k = 0x3Cu; k != 0x48u; k += 4u) put(game, to + k, 0u);
    const u32 bytes = (word(game, from + 0x40u) - word(game, from + 0x3Cu)) & ~0xFu;
    const u32 memory = func_08A5BC20(game, bytes, 4u);
    const u32 first = word(game, from + 0x3Cu), last = word(game, from + 0x40u);  // read again after the call
    put(game, to + 0x44u, memory + bytes);
    put(game, to + 0x3Cu, memory);
    put(game, to + 0x40u, memory);
    put(game, to + 0x40u, (result = func_08C15F9C(game, first, last, memory)));
    put(game, to + 0x48u, word(game, from + 0x48u));
    return result;
}

void destroy_order_state(Game &game, u32 object, u32 scratch) {
    func_08BF5B28(game, word(game, object + 0x3Cu), word(game, object + 0x40u));
    const u32 memory = word(game, object + 0x3Cu);
    if (memory == 0u) {
        return;
    }
    func_08A5BC54(game, memory);
}

void copy_entry(Runtime &rt, u32 to, u32 from) {
    for (u32 k = 0u; k != 0x2Cu; k += 4u) put(rt, to + k, word(rt, from + k));
}

} // namespace

// func_08A16708(state, entries, view): moves the focus of `view` along its focusable entries (a vector of 0x2C-byte
// records, the first word an id). state+0xC = view+0x124, state+0x10 / +0x11 = bits 3 / 4 of view+0x138, state+0x34 =
// func_089A318C(view) (the focused id), state+0x38 = the first of func_089A3130(view), func_08965CE0(...)... with bit
// 0x02000000 in +0xE0 (unchanged when there is none). func_08C15E8C(entries, begin, end) and
// func_08969B98(view, &x, &y, 0, 0) / func_08A15F08(state, entries, view, 0, x, y) prepare them; empty -> 0. The
// entries are sorted with the state as comparator, copied by value three times (copy_order_state):
// func_08C18650(begin, end, 2 * floor(log2(count)), &copy) then func_08C16F58(begin, end, &copy) (an introsort). The
// new id is the first entry's (mode state+0 = 0), the one after the focused id (1; the first when it is last or
// missing), the one before it (2; the last when it is first or missing) or 0; answers 0 when it equals the focused id,
// else func_089A301C(view, id) and 1.
GT_FUNCTION(0x08A16708u, func_08A16708, Word, (Game &game, u32 state, u32 entries, u32 view)) {
    Frame frame(game, 0x130u);
    put(game, state + 0xCu, word(game, view + 0x124u));
    put8(game, state + 0x10u, (word(game, view + 0x138u) >> 3) & 1u);
    put8(game, state + 0x11u, (word(game, view + 0x138u) >> 4) & 1u);
    const u32 focused = func_089A318C(game, view);
    put(game, state + 0x34u, focused);
    for (u32 node = func_089A3130(game, view); node != 0u; node = func_08965CE0(game, node)) {
        if ((word(game, node + 0xE0u) & 0x02000000u) != 0u) {
            put(game, state + 0x38u, node);
            break;
        }
    }
    func_08C15E8C(game, entries, word(game, entries), word(game, entries + 4u));
    func_08969B98(game, view, frame.at(8u), frame.at(0xCu), 0u, 0u);
    func_08A15F08(game, state, entries, view, 0u, float_at(game, frame.at(8u)), float_at(game, frame.at(0xCu)));
    const u32 begin = word(game, entries);
    const u32 end = word(game, entries + 4u);
    if (begin == end) {
        return 0u;
    }
    const u32 comparator = frame.at(0xA8u);
    copy_order_state(game, comparator, state, frame.at(5u));
    s32 count = static_cast<s32>(static_cast<u32>(static_cast<s32>(end - begin) >> 2) * 0xBA2E8BA3u);  // (end - begin) / 0x2C
    u32 depth = 0u;
    if (count != 1) {
        u32 steps = 0u;
        do {
            count >>= 1;
            ++steps;
        } while (count != 1);
        depth = steps * 2u;
    }
    copy_order_state(game, frame.at(0x5Cu), comparator, frame.at(4u));
    func_08C18650(game, begin, end, depth, frame.at(0x5Cu));
    destroy_order_state(game, frame.at(0x5Cu), frame.at(3u));
    copy_order_state(game, frame.at(0x10u), comparator, frame.at(2u));
    func_08C16F58(game, begin, end, frame.at(0x10u));
    destroy_order_state(game, frame.at(0x10u), frame.at(1u));
    destroy_order_state(game, comparator, frame.at(0u));
    const u32 mode = word(game, state);
    const u32 key = word(game, state + 0x34u);
    const u32 first = word(game, entries);
    const u32 last = word(game, entries + 4u);
    u32 chosen = 0u;
    if (mode == 0u) {
        chosen = word(game, first);
    } else if (mode == 1u) {
        u32 next = last;
        for (u32 entry = first; entry != last; entry += 0x2Cu) {
            if (word(game, entry) == key) {
                next = entry + 0x2Cu;
                break;
            }
        }
        chosen = word(game, next == last ? first : next);
    } else if (mode == 2u) {
        u32 found = first;
        for (u32 entry = last; entry != first;) {
            entry -= 0x2Cu;
            if (word(game, entry) == key) {
                found = entry == first ? last : entry;
                break;
            }
        }
        chosen = word(game, (found == first ? last : found) - 0x2Cu);
    }
    if (chosen == key) {
        return 0u;
    }
    func_089A301C(game, view, chosen);
    return 1u;
}

// func_08C1683C(last, value, order): libstdc++'s __unguarded_linear_insert: entries before `last` move up while
// func_08A15D54(order, value, previous) holds, then *last = *value. v0 = value+0x28, the last word copied.
GT_FUNCTION(0x08C1683Cu, func_08C1683C, Void, (Game &game, u32 last, u32 value, u32 order)) {
    Frame frame(game, 0x20u);
    for (u32 previous = last - 0x2Cu; func_08A15D54(game, order, value, previous) != 0u; previous -= 0x2Cu) {
        copy_entry(game, last, previous);
        last = previous;
    }
    copy_entry(game, last, value);
}

// func_08C16B9C(first, last, order): libstdc++'s __insertion_sort of the focus entries: each entry (copied to sp+0x30)
// that goes before the first one (func_08A15D54(order, &value, first)) shifts [first, i) up by one entry and becomes
// the first; any other goes through func_08C1683C(i, &copy at sp+4, &order copy at sp+0x5C) (copy_order_state).
// v0: order+0x3C for a single entry, value+0x28 after a move to the front, else the destructor's.
GT_FUNCTION(0x08C16B9Cu, func_08C16B9C, Void, (Game &game, u32 first, u32 last, u32 order)) {
    Frame frame(game, 0xF0u);
    if (first == last) return;
      // the delay slot of the second check
    const u32 value = frame.at(0x30u);
    for (u32 entry = first + 0x2Cu; entry != last; entry += 0x2Cu) {
        copy_entry(game, value, entry);
        if (func_08A15D54(game, order, value, first) != 0u) {
            for (u32 to = entry; to != first; to -= 0x2Cu) copy_entry(game, to, to - 0x2Cu);
            copy_entry(game, first, value);
            continue;
        }
        copy_entry(game, frame.at(4u), value);
        copy_order_state(game, frame.at(0x5Cu), order, frame.at(1u));
        func_08C1683C(game, entry, frame.at(4u), frame.at(0x5Cu));
        destroy_order_state(game, frame.at(0x5Cu), frame.at(0u));
    }
}

// func_08C16F58(first, last, order): libstdc++'s __final_insertion_sort over the 0x2C-byte focus entries with the
// ordering state (copy_order_state) as comparator: more than 16 entries -> func_08C16B9C(first, first + 16, &copy),
// then func_08C1683C(i, &value, &copy) (__unguarded_linear_insert) for each later entry, the value a copy of *i at
// sp+8 and a fresh comparator copy each time; otherwise func_08C16B9C(first, last, &copy).
GT_FUNCTION(0x08C16F58u, func_08C16F58, Void, (Game &game, u32 first, u32 last, u32 order)) {
    Frame frame(game, 0x1A0u);
    const s32 count = static_cast<s32>(static_cast<u32>(static_cast<s32>(last - first) >> 2) * 0xBA2E8BA3u);  // (last - first) / 0x2C
    if (count < 0x11) {
        copy_order_state(game, frame.at(0x80u), order, frame.at(1u));
        func_08C16B9C(game, first, last, frame.at(0x80u));
        destroy_order_state(game, frame.at(0x80u), frame.at(0u));
        return;
    }
    const u32 middle = first + 0x2C0u;
    copy_order_state(game, frame.at(0x118u), order, frame.at(7u));
    func_08C16B9C(game, first, middle, frame.at(0x118u));
    destroy_order_state(game, frame.at(0x118u), frame.at(6u));
    const u32 kept = frame.at(0xCCu);
    copy_order_state(game, kept, order, frame.at(5u));
    for (u32 entry = middle; entry != last; entry += 0x2Cu) {
        for (u32 k = 0u; k != 0x2Cu; k += 4u) put(game, frame.at(8u + k), word(game, entry + k));
        copy_order_state(game, frame.at(0x34u), kept, frame.at(4u));
        func_08C1683C(game, entry, frame.at(8u), frame.at(0x34u));
        destroy_order_state(game, frame.at(0x34u), frame.at(3u));
    }
    destroy_order_state(game, kept, frame.at(2u));
}

// func_08C18650(first, last, depth, order): libstdc++'s __introsort_loop over the 0x2C-byte focus entries with the
// ordering state as comparator (func_08A15D54(&copy, a, b) = a before b). While more than 16 entries remain: with no
// depth left func_08C17E04(first, last, last, &copy) (partial_sort) ends it; otherwise the median of first, middle and
// last - 1 is copied to sp+8 as the pivot, func_08C1667C(first, last, &pivot, &copy) partitions, this function sorts
// (cut, last) with depth - 1 and `last` becomes the cut. Each use takes a fresh comparator copy (copy_order_state).
// v0 = 1 when the range starts short enough, the entries left (< 17) after the last cut, else the partial sort's last call.
GT_FUNCTION(0x08C18650u, func_08C18650, Void, (Game &game, u32 first, u32 last, u32 depth, u32 order)) {
    Frame frame(game, 0x1C0u);
    const auto entries = [&](u32 end) { return static_cast<s32>(static_cast<u32>(static_cast<s32>(end - first) >> 2) * 0xBA2E8BA3u); };
    s32 count = entries(last);
    while (count >= 0x11) {
        if (depth == 0u) {
            copy_order_state(game, frame.at(0x118u), order, frame.at(7u));
            func_08C17E04(game, first, last, last, frame.at(0x118u));
            destroy_order_state(game, frame.at(0x118u), frame.at(6u));
            return;
        }
        --depth;
        const u32 middle = first + static_cast<u32>(count / 2) * 0x2Cu;
        const u32 back = last - 0x2Cu;
        const u32 compare = frame.at(0xCCu);
        copy_order_state(game, compare, order, frame.at(5u));
        const auto before = [&](u32 a, u32 b) { return func_08A15D54(game, compare, a, b) != 0u; };
        u32 median;
        if (before(first, middle)) {
            median = before(middle, back) ? middle : (before(first, back) ? back : first);
        } else {
            median = before(first, back) ? first : (before(middle, back) ? back : middle);
        }
        for (u32 k = 0u; k != 0x2Cu; k += 4u) put(game, frame.at(8u + k), word(game, median + k));
        copy_order_state(game, frame.at(0x80u), order, frame.at(4u));
        const u32 cut = func_08C1667C(game, first, last, frame.at(8u), frame.at(0x80u));
        destroy_order_state(game, frame.at(0x80u), frame.at(3u));
        destroy_order_state(game, compare, frame.at(2u));
        copy_order_state(game, frame.at(0x34u), order, frame.at(1u));
        func_08C18650(game, cut, last, depth, frame.at(0x34u));
        destroy_order_state(game, frame.at(0x34u), frame.at(0u));
        last = cut;
        count = entries(last);
    }
}

} // namespace gt::game
