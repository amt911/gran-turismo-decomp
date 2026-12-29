// Functions that share the helpers of this file.
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/shared.hpp"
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
    const u32 memory = allocate_memory(game, bytes, 4u);
    const u32 first = word(game, from + 0x3Cu);
    const u32 last = word(game, from + 0x40u);  // read again after the call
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
    free_memory(game, memory);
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
GT_FUNCTION(0x08A16708u, func_08A16708, Word, (Game &game, Ptr<Object_08A15534> state, Ptr<Object_08A15F08_1> entries, Ptr<Object_08968668> view)) {
    GT_FRAME(0x130u);
    GT_LOCAL(float, local_8, 8u);
    GT_LOCAL(float, local_C, 0xCu);
    GT_LOCAL(Object_08A15534, local_10, 0x10u);
    GT_LOCAL(Object_08A15534, local_5C, 0x5Cu);
    bits(state->fC) = view->f124;
    state->f10 = (word(game, view + 0x138u) >> 3) & 1u;
    state->f11 = (word(game, view + 0x138u) >> 4) & 1u;
    const Ptr<Object_08808D54> focused = func_089A318C(game, view);
    state->f34 = focused;
    for (Ptr<Object_08808D54> node = func_089A3130(game, view); node != 0u; node = func_08965CE0(game, node)) {
        if ((node->fE0 & 0x02000000u) != 0u) {
            state->f38 = node;
            break;
        }
    }
    func_08C15E8C(game, entries, pointer_cast<Object_08C15E8C_1>(entries->f0), pointer_cast<Object_08C15E8C_2>(entries->f4));
    func_08969B98(game, pointer_cast<Object_08965BE0>(view), &local_8, &local_C, 0u, 0u);
    func_08A15F08(game, state, entries, pointer_cast<Object_08808D54>(view), 0u, local_8, local_C);
    const Ptr<Object_08A15800_1> begin = entries->f0;
    const Ptr<Object_08A15800_1> end = entries->f4;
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
    copy_order_state(game, address_of(local_5C), comparator, frame.at(4u));
    func_08C18650(game, begin, end, depth, &local_5C);
    destroy_order_state(game, address_of(local_5C), frame.at(3u));
    copy_order_state(game, address_of(local_10), comparator, frame.at(2u));
    func_08C16F58(game, pointer_cast<Object_08C16B9C>(begin), end, &local_10);
    destroy_order_state(game, address_of(local_10), frame.at(1u));
    destroy_order_state(game, comparator, frame.at(0u));
    const u32 mode = bits(state->f0.x);
    const Ptr<Object_08808D54> key = state->f34;
    const Ptr<Object_08A15800_1> first = entries->f0;
    const Ptr<Object_08A15800_1> last = entries->f4;
    Ptr<Object_08808D54> chosen = 0u;
    if (mode == 0u) {
        chosen = first->f0;
    } else if (mode == 1u) {
        Ptr<Object_08A15800_1> next = last;
        for (Ptr<Object_08A15800_1> entry = first; entry != last; ++entry) {
            if (entry->f0 == key) {
                next = entry + 0x2Cu;
                break;
            }
        }
        chosen = word(game, next == last ? first : next);
    } else if (mode == 2u) {
        Ptr<Object_08A15800_1> found = first;
        for (Ptr<Object_08A15800_1> entry = last; entry != first;) {
            --entry;
            if (entry->f0 == key) {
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
GT_FUNCTION(0x08C1683Cu, func_08C1683C, Void, (Game &game, Ptr<Object_08A15800_1> last, Ptr<Object_08A15800_1> value, Ptr<Object_08A15534> order)) {
    GT_FRAME(0x20u);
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
GT_FUNCTION(0x08C16B9Cu, func_08C16B9C, Void, (Game &game, Ptr<Object_08C16B9C> first, u32 last, Ptr<Object_08A15534> order)) {
    GT_FRAME(0xF0u);
    GT_LOCAL(Object_08A15800_1, local_4, 4u);
    GT_LOCAL(Object_08A15534, local_5C, 0x5Cu);
    if (first == last) return;
      // the delay slot of the second check
    GT_LOCAL(Object_08A15800_1, value, 0x30u);
    for (u32 entry = first + 0x2Cu; entry != last; entry += 0x2Cu) {
        copy_entry(game, address_of(value), entry);
        if (func_08A15D54(game, order, &value, address_of(first->f0)) != 0u) {
            for (u32 to = entry; to != first; to -= 0x2Cu) copy_entry(game, to, to - 0x2Cu);
            copy_entry(game, first, address_of(value));
            continue;
        }
        copy_entry(game, address_of(local_4), address_of(value));
        copy_order_state(game, address_of(local_5C), order, frame.at(1u));
        func_08C1683C(game, entry, &local_4, &local_5C);
        destroy_order_state(game, address_of(local_5C), frame.at(0u));
    }
}

// func_08C16F58(first, last, order): libstdc++'s __final_insertion_sort over the 0x2C-byte focus entries with the
// ordering state (copy_order_state) as comparator: more than 16 entries -> func_08C16B9C(first, first + 16, &copy),
// then func_08C1683C(i, &value, &copy) (__unguarded_linear_insert) for each later entry, the value a copy of *i at
// sp+8 and a fresh comparator copy each time; otherwise func_08C16B9C(first, last, &copy).
GT_FUNCTION(0x08C16F58u, func_08C16F58, Void, (Game &game, Ptr<Object_08C16B9C> first, Ptr<Object_08A15800_1> last, Ptr<Object_08A15534> order)) {
    GT_FRAME(0x1A0u);
    GT_LOCAL(Object_08A15534, local_34, 0x34u);
    GT_LOCAL(Object_08A15534, local_80, 0x80u);
    GT_LOCAL(Object_08A15534, local_118, 0x118u);
    const s32 count = static_cast<s32>(static_cast<u32>(static_cast<s32>(last - first) >> 2) * 0xBA2E8BA3u);  // (last - first) / 0x2C
    if (count < 0x11) {
        copy_order_state(game, address_of(local_80), order, frame.at(1u));
        func_08C16B9C(game, first, last, &local_80);
        destroy_order_state(game, address_of(local_80), frame.at(0u));
        return;
    }
    const u32 middle = first + 0x2C0u;
    copy_order_state(game, address_of(local_118), order, frame.at(7u));
    func_08C16B9C(game, first, middle, &local_118);
    destroy_order_state(game, address_of(local_118), frame.at(6u));
    const u32 kept = frame.at(0xCCu);
    copy_order_state(game, kept, order, frame.at(5u));
    for (u32 entry = middle; entry != last; entry += 0x2Cu) {
        for (u32 k = 0u; k != 0x2Cu; k += 4u) put(game, frame.at(8u + k), word(game, entry + k));
        copy_order_state(game, address_of(local_34), kept, frame.at(4u));
        func_08C1683C(game, entry, frame.at(8u), &local_34);
        destroy_order_state(game, address_of(local_34), frame.at(3u));
    }
    destroy_order_state(game, kept, frame.at(2u));
}

// func_08C18650(first, last, depth, order): libstdc++'s __introsort_loop over the 0x2C-byte focus entries with the
// ordering state as comparator (func_08A15D54(&copy, a, b) = a before b). While more than 16 entries remain: with no
// depth left func_08C17E04(first, last, last, &copy) (partial_sort) ends it; otherwise the median of first, middle and
// last - 1 is copied to sp+8 as the pivot, func_08C1667C(first, last, &pivot, &copy) partitions, this function sorts
// (cut, last) with depth - 1 and `last` becomes the cut. Each use takes a fresh comparator copy (copy_order_state).
// v0 = 1 when the range starts short enough, the entries left (< 17) after the last cut, else the partial sort's last call.
GT_FUNCTION(0x08C18650u, func_08C18650, Void, (Game &game, Ptr<Object_08A15800_1> first, Ptr<Object_08A15800_1> last, u32 depth, Ptr<Object_08A15534> order)) {
    GT_FRAME(0x1C0u);
    GT_LOCAL(Object_08A15534, local_34, 0x34u);
    GT_LOCAL(Object_08A15534, local_80, 0x80u);
    GT_LOCAL(Object_08A15534, local_118, 0x118u);
    const auto entries = [&](Ptr<Object_08A15800_1> end) { return static_cast<s32>(static_cast<u32>(static_cast<s32>(end - first) >> 2) * 0xBA2E8BA3u); };
    s32 count = entries(last);
    while (count >= 0x11) {
        if (depth == 0u) {
            copy_order_state(game, address_of(local_118), order, frame.at(7u));
            func_08C17E04(game, first, last, last, &local_118);
            destroy_order_state(game, address_of(local_118), frame.at(6u));
            return;
        }
        --depth;
        const Ptr<Object_08A15800_1> middle = first + static_cast<u32>(count / 2) * 0x2Cu;
        const Ptr<Object_08A15800_1> back = last - 0x2Cu;
        GT_LOCAL(Object_08A15534, compare, 0xCCu);
        copy_order_state(game, address_of(compare), order, frame.at(5u));
        const auto before = [&](Ptr<Object_08A15800_1> a, Ptr<Object_08A15800_1> b) { return func_08A15D54(game, &compare, a, b) != 0u; };
        u32 median;
        if (before(first, middle)) {
            median = before(middle, back) ? middle.address : (before(first, back) ? back.address : first.address);
        } else {
            median = before(first, back) ? first.address : (before(middle, back) ? back.address : middle.address);
        }
        for (u32 k = 0u; k != 0x2Cu; k += 4u) put(game, frame.at(8u + k), word(game, median + k));
        copy_order_state(game, address_of(local_80), order, frame.at(4u));
        const Ptr<Object_08A15800_1> cut = func_08C1667C(game, first, last, frame.at(8u), &local_80);
        destroy_order_state(game, address_of(local_80), frame.at(3u));
        destroy_order_state(game, address_of(compare), frame.at(2u));
        copy_order_state(game, address_of(local_34), order, frame.at(1u));
        func_08C18650(game, cut, last, depth, &local_34);
        destroy_order_state(game, address_of(local_34), frame.at(0u));
        last = cut;
        count = entries(last);
    }
}

} // namespace gt::game
