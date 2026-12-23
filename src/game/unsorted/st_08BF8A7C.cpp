// Structured rewrites of functions from 08BF8A7C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BF8A7C {

using namespace gt::game::structured;

namespace {

// Copies one 8-byte element (both words are read before either is written).
static void copy_pair_440(Runtime &rt, u32 from, u32 to) {
    const u32 low = word(rt, from), high = word(rt, from + 4u);
    put(rt, to, low);
    put(rt, to + 4u, high);
}

} // namespace

// Asks object (argument 1) through virtual slot 0x114 for a node; 0 if there is none or 0x089BD608 answers the node itself,
// 1 if 0x089BD4DC answers 0 for it, else whether that answer equals the field at +0x1C of argument 0.
void func_08BF8A7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 node = call_virtual(rt, ctx, object, 0x114u, {object});
    u32 answer = 0u;
    if (node != 0u && call(rt, ctx, 0x089BD608u, {node}) != node) {
        if (call(rt, ctx, 0x089BD4DCu, {node}) == 0u) {
            answer = 1u;
        } else {
            const u32 other = call(rt, ctx, 0x089BD4DCu, {node});
            answer = other == word(rt, self + 0x1Cu) ? 1u : 0u;
        }
    }
    give(ctx, answer);
}

// Empties the circular list around the sentinel (argument 0): each node has the holder at +8 destroyed and its 0xC bytes freed.
void func_08BF8B64(Runtime &rt, AllegrexContext &ctx) {
    const u32 sentinel = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    u32 node = word(rt, sentinel);
    while (node != sentinel) {
        const u32 next = word(rt, node);
        call(rt, ctx, guest::holder_destroy, {node + 8u});
        call(rt, ctx, 0x08A5BC54u, {node, 0xCu, 4u});
        node = next;
    }
}

// Destroys the tree (argument 0) from node (argument 1): recurses into the child at +0xC, frees the 0x18-byte node and goes on
// with the one at +8.
void func_08BF913C(Runtime &rt, AllegrexContext &ctx) {
    const u32 tree = argument(ctx, 0);
    u32 node = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    while (node != 0u) {
        call(rt, ctx, 0x08BF913Cu, {tree, word(rt, node + 0xCu)});
        const u32 next = word(rt, node + 8u);
        call(rt, ctx, 0x08A5BC54u, {node, 0x18u, 4u});
        node = next;
    }
}

// Builds the container at argument 0 from the 8-byte items in [argument 1, argument 2): stores the count, gets room for them
// from 0x08BF9270 and, if its second result is positive, copies the items with 0x08BF930C.
void func_08BF933C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 begin = argument(ctx, 1);
    const u32 count = static_cast<u32>(signed_of(argument(ctx, 2) - begin) >> 3);
    u32 low, high;
    {
        GuestFrame frame(ctx, 0x30u);
        put(rt, self, count);
        put(rt, self + 4u, 0u);
        put(rt, self + 8u, 0u);
        const u64 result = call_wide(rt, ctx, 0x08BF9270u, {count, 0u, count});
        low = static_cast<u32>(result);
        high = static_cast<u32>(result >> 32);
        put(rt, self + 4u, high);
        put(rt, self + 8u, low);
        if (signed_of(high) <= 0) return;
    }
    tail_call(ctx, 0x08BF930Cu, {low, high, begin, self});
}

// Inserts a 0x18-byte node holding the pair at argument 3 into the tree at argument 0 + 4, next to argument 2; it goes left
// when argument 1 is set, argument 2 is the header or the key is below that node's. Returns the node.
void func_08BF981C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 force_left = argument(ctx, 1);
    const u32 position = argument(ctx, 2);
    const u32 source = argument(ctx, 3);
    const u32 header = self + 4u;
    GuestFrame frame(ctx, 0x20u);
    u32 left = 1u;
    if (force_left == 0u && position != header) left = word(rt, source) < word(rt, position + 0x10u) ? 1u : 0u;
    const u32 node = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    if (node + 0x10u != 0u) copy_pair_440(rt, source, node + 0x10u);
    call(rt, ctx, 0x08B5F2B8u, {left, node, position, header});
    const u32 size = word(rt, self + 0x14u) + 1u;
    put(rt, self + 0x14u, size);
    give_pair(ctx, node, size);
}

// Rotates the 8-byte elements [first, middle) and [middle, last) (lengths len1, len2), parking the half that fits in buffer
// (size elements), else in place with 0x08BF95F0. Returns the new position of the old first element.
void func_08BFA134(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 middle = argument(ctx, 1);
    const u32 last = argument(ctx, 2);
    const s32 len1 = signed_of(argument(ctx, 3));
    const s32 len2 = signed_of(argument(ctx, 4));
    const u32 buffer = argument(ctx, 5);
    const s32 size = signed_of(argument(ctx, 6));
    GuestFrame frame(ctx, 0x10u);
    if (len2 < len1 && size >= len2) {
        u32 parked_end = buffer;
        const s32 second_count = signed_of(last - middle) >> 3;
        for (s32 i = 0; i < second_count; ++i, parked_end += 8u) copy_pair_440(rt, middle + i * 8u, parked_end);
        u32 end = last;
        const s32 first_count = signed_of(middle - first) >> 3;
        for (s32 i = 0; i < first_count; ++i) {
            end -= 8u;
            copy_pair_440(rt, middle - (i + 1) * 8u, end);
        }
        u32 out = first;
        const s32 parked = signed_of(parked_end - buffer) >> 3;
        for (s32 i = 0; i < parked; ++i, out += 8u) copy_pair_440(rt, buffer + i * 8u, out);
        give(ctx, out);
    } else if (size >= len1) {
        u32 parked_end = buffer;
        const s32 first_count = signed_of(middle - first) >> 3;
        for (s32 i = 0; i < first_count; ++i, parked_end += 8u) copy_pair_440(rt, first + i * 8u, parked_end);
        const s32 second_count = signed_of(last - middle) >> 3;
        for (s32 i = 0; i < second_count; ++i) copy_pair_440(rt, middle + i * 8u, first + i * 8u);
        u32 start = last;
        const s32 parked = signed_of(parked_end - buffer) >> 3;
        for (s32 i = 0; i < parked; ++i) {
            parked_end -= 8u;
            start -= 8u;
            copy_pair_440(rt, parked_end, start);
        }
        give(ctx, start);
    } else {
        call(rt, ctx, 0x08BF95F0u, {first, middle, last});
        give(ctx, first + ((last - middle) & ~7u));
    }
}

// Merges the sorted 8-byte elements [first, middle) and [middle, last) (lengths len1, len2) using buffer: a half that fits is
// parked and merged (0x08BF9DBC / 0x08BF9C34), else both are cut, the middle rotated and each side merged by recursion.
void func_08BFA3E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 middle = argument(ctx, 1);
    const u32 last = argument(ctx, 2);
    const s32 len1 = signed_of(argument(ctx, 3));
    const s32 len2 = signed_of(argument(ctx, 4));
    const u32 buffer = argument(ctx, 5);
    const u32 size = argument(ctx, 6);
    const u32 extra = argument(ctx, 7);
    if (len2 >= len1 && signed_of(size) >= len1) {
        u32 parked_end = buffer;
        const s32 count = signed_of(middle - first) >> 3;
        for (s32 i = 0; i < count; ++i, parked_end += 8u) copy_pair_440(rt, first + i * 8u, parked_end);
        tail_call(ctx, 0x08BF9DBCu, {buffer, parked_end, middle, last, first, buffer, size, extra});
        return;
    }
    if (signed_of(size) >= len2) {
        u32 parked_end = buffer;
        const s32 count = signed_of(last - middle) >> 3;
        for (s32 i = 0; i < count; ++i, parked_end += 8u) copy_pair_440(rt, middle + i * 8u, parked_end);
        tail_call(ctx, 0x08BF9C34u, {first, middle, buffer, parked_end, last, buffer, size, extra});
        return;
    }
    u32 first_cut, second_cut, new_middle;
    s32 left1, left2;
    {
        GuestFrame frame(ctx, 0x40u);
        if (len2 < len1) {
            left1 = len1 / 2;
            first_cut = first + left1 * 8u;
            second_cut = call(rt, ctx, 0x08BFA370u, {middle, last, first_cut});
            left2 = signed_of(second_cut - middle) >> 3;
        } else {
            left2 = len2 / 2;
            second_cut = middle + left2 * 8u;
            first_cut = call(rt, ctx, 0x08BFA300u, {first, middle, second_cut});
            left1 = signed_of(first_cut - first) >> 3;
        }
        new_middle = call(rt, ctx, 0x08BFA134u,
                          {first_cut, middle, second_cut, static_cast<u32>(len1 - left1), static_cast<u32>(left2), buffer, size});
        call(rt, ctx, 0x08BFA3E0u,
             {first, first_cut, new_middle, static_cast<u32>(left1), static_cast<u32>(left2), buffer, size, new_middle});
    }
    tail_call(ctx, 0x08BFA3E0u,
              {new_middle, second_cut, last, static_cast<u32>(len1 - left1), static_cast<u32>(len2 - left2), buffer, size, new_middle});
}

// Calls the member function described at +0x14 / +0x18 of argument 0 (odd: virtual) on argument 1, then the one at +0x1C / +0x20
// on what the first returned.
void func_08BFDF44(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 base = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 adjust = word(rt, self + 0x18u);
    const u32 method = word(rt, self + 0x14u);
    const u32 object = base + static_cast<u32>(signed_of(adjust) >> 1);
    u32 target = method;
    if ((adjust & 1u) != 0u) {
        const u32 slot = word(rt, object) + method;
        target = word(rt, slot);
        give(ctx, slot);
    } else {
        give(ctx, 0u);
    }
    const u32 value = call(rt, ctx, target, {object, base, method, target});
    const u32 next_adjust = word(rt, self + 0x20u);
    const u32 next_object = value + static_cast<u32>(signed_of(next_adjust) >> 1);
    u32 next_target;
    if ((next_adjust & 1u) != 0u) {
        const u32 next_method = word(rt, self + 0x1Cu);
        next_target = word(rt, word(rt, next_object) + next_method);
    } else {
        next_target = word(rt, self + 0x1Cu);
    }
    call_pointer(rt, ctx, next_target, {next_object, value});
}

// Converts argument 4 (0x08AA2A30), passes the word at argument 2 through the two member functions of argument 0 (+0x14 and
// +0x1C), the second also given the converted value, and stores the text made from the result in the holder at argument 1.
void func_08BFE018(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    const u32 input = argument(ctx, 4);
    GuestFrame frame(ctx, 0x30u);
    const u32 converted = call(rt, ctx, 0x08AA2A30u, {input});
    const u32 adjust = word(rt, self + 0x18u);
    const u32 base = word(rt, source);
    const u32 method = word(rt, self + 0x14u);
    const u32 object = base + static_cast<u32>(signed_of(adjust) >> 1);
    u32 target = method;
    if ((adjust & 1u) != 0u) {
        const u32 slot = word(rt, object) + method;
        target = word(rt, slot);
        give(ctx, slot);
    }
    const u32 value = call(rt, ctx, target, {object, adjust, method, target});
    const u32 next_adjust = word(rt, self + 0x20u);
    const u32 next_object = value + static_cast<u32>(signed_of(next_adjust) >> 1);
    u32 next_target;
    if ((next_adjust & 1u) != 0u) {
        const u32 next_method = word(rt, self + 0x1Cu);
        next_target = word(rt, word(rt, next_object) + next_method);
    } else {
        next_target = word(rt, self + 0x1Cu);
    }
    const u32 picked = call_pointer(rt, ctx, next_target, {next_object, converted});
    const u32 text = frame.at(0u);
    call(rt, ctx, 0x08B8C564u, {text, picked});
    if (destination != text) call(rt, ctx, guest::holder_reset, {destination, word(rt, text)});
    call(rt, ctx, guest::holder_destroy, {text});
}

// Destroys the tree (argument 0) from node (argument 1): recurses into the child at +0xC, releases the members at +0x14 and
// +0x10, frees the 0x18-byte node and goes on with the one at +8.
void func_08BFEDA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 tree = argument(ctx, 0);
    u32 node = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    while (node != 0u) {
        call(rt, ctx, 0x08BFEDA4u, {tree, word(rt, node + 0xCu)});
        const u32 next = word(rt, node + 8u);
        call(rt, ctx, guest::holder_destroy, {node + 0x14u});
        call(rt, ctx, 0x08A69D68u, {node + 0x10u});
        call(rt, ctx, 0x08A5BC54u, {node, 0x18u, 4u});
        node = next;
    }
}

// Looks up the string at argument 1 in the tree of argument 0 (header at +4, root at +8; node key at +0x10, length at -0xC of
// the text). Returns the last node whose key is not above it, or the header if that node's key differs downwards or none is.
void func_08C00EB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 tree = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 header = tree + 4u;
    GuestFrame frame(ctx, 0x30u);
    u32 node = word(rt, tree + 8u);
    u32 best = header;
    if (node != 0u) {
        const u32 wanted = word(rt, key);
        while (node != 0u) {
            const u32 node_length = word(rt, word(rt, node + 0x10u) - 0xCu);
            const u32 wanted_length = word(rt, wanted - 0xCu);
            const u32 common = wanted_length < node_length ? wanted_length : node_length;
            s32 order = signed_of(node_length - wanted_length);
            const s32 compared = signed_of(call(rt, ctx, guest::memcmp, {word(rt, node + 0x10u), wanted, common}));
            if (compared != 0) order = compared;
            if (order < 0) {
                node = word(rt, node + 0xCu);
            } else {
                best = node;
                node = word(rt, node + 8u);
            }
        }
    }
    u32 result = header;
    if (best != header) {
        const u32 wanted = word(rt, key);
        const u32 wanted_length = word(rt, wanted - 0xCu);
        const u32 node_length = word(rt, word(rt, best + 0x10u) - 0xCu);
        const u32 common = node_length < wanted_length ? node_length : wanted_length;
        s32 order = signed_of(wanted_length - node_length);
        const s32 compared = signed_of(call(rt, ctx, guest::memcmp, {wanted, word(rt, best + 0x10u), common}));
        if (compared != 0) order = compared;
        if (order >= 0) result = best;
    }
    give(ctx, result);
}

// As 0x08BF981C, but only the key word of argument 3 is copied; the rest (argument 3 + 4) is built at node + 0x14 by
// 0x08B88F44. Returns the node.
void func_08C013AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 force_left = argument(ctx, 1);
    const u32 position = argument(ctx, 2);
    const u32 source = argument(ctx, 3);
    const u32 header = self + 4u;
    GuestFrame frame(ctx, 0x20u);
    u32 left = 1u;
    if (force_left == 0u && position != header) left = word(rt, source) < word(rt, position + 0x10u) ? 1u : 0u;
    const u32 node = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    if (node + 0x10u != 0u) {
        put(rt, node + 0x10u, word(rt, source));
        call(rt, ctx, 0x08B88F44u, {node + 0x14u, source + 4u});
    }
    call(rt, ctx, 0x08B5F2B8u, {left, node, position, header});
    const u32 size = word(rt, self + 0x14u) + 1u;
    put(rt, self + 0x14u, size);
    give_pair(ctx, node, size);
}

} // namespace st_08BF8A7C
} // namespace gt::game

GT_DECOMP(0x08BF8A7Cu, gt::game::st_08BF8A7C::func_08BF8A7C, gt::ReturnKind::Word);
GT_DECOMP(0x08BF8B64u, gt::game::st_08BF8A7C::func_08BF8B64, gt::ReturnKind::Word);
GT_DECOMP(0x08BF913Cu, gt::game::st_08BF8A7C::func_08BF913C, gt::ReturnKind::Word);
GT_DECOMP(0x08BF933Cu, gt::game::st_08BF8A7C::func_08BF933C, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08BF981Cu, gt::game::st_08BF8A7C::func_08BF981C, gt::ReturnKind::Word);
GT_DECOMP(0x08BFA134u, gt::game::st_08BF8A7C::func_08BFA134, gt::ReturnKind::Word);
GT_DECOMP(0x08BFA3E0u, gt::game::st_08BF8A7C::func_08BFA3E0, gt::ReturnKind::Word);
GT_DECOMP(0x08BFDF44u, gt::game::st_08BF8A7C::func_08BFDF44, gt::ReturnKind::Word);
GT_DECOMP(0x08BFE018u, gt::game::st_08BF8A7C::func_08BFE018, gt::ReturnKind::Word);
GT_DECOMP(0x08BFEDA4u, gt::game::st_08BF8A7C::func_08BFEDA4, gt::ReturnKind::Word);
GT_DECOMP(0x08C00EB8u, gt::game::st_08BF8A7C::func_08C00EB8, gt::ReturnKind::Word);
GT_DECOMP(0x08C013ACu, gt::game::st_08BF8A7C::func_08C013AC, gt::ReturnKind::Word);
