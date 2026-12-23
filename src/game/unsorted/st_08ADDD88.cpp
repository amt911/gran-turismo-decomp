// Structured rewrites of functions from 08ADDD88 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ADDD88 {

using namespace gt::game::structured;

namespace {

// A list node, or 0 when its key at +8 is negative (the end of the list). v0 is left at that test's result.
static u32 live_node_615(Runtime &rt, AllegrexContext &ctx, u32 node) {
    const bool ended = s32_at(rt, node + 8u) < 0;
    give(ctx, ended ? 1u : 0u);
    return ended ? 0u : node;
}

// Takes `node` out of the ring it links itself into (a node that links to itself is alone).
static void unlink_node_615(Runtime &rt, u32 node) {
    const u32 first = word(rt, node);
    if (first == node) return;
    const u32 next = word(rt, node + 4u);
    put(rt, first + 4u, next);
    const u32 previous = word(rt, node + 4u);
    put(rt, node + 4u, node);
    put(rt, previous, first);
    put(rt, node, node);
}

// Links the (already unlinked) `node` in before the sentinel `ring`.
static void link_front_615(Runtime &rt, u32 ring, u32 node) {
    const u32 head = word(rt, ring);
    put(rt, node + 4u, ring);
    put(rt, head + 4u, node);
    const u32 back = word(rt, node + 4u);
    put(rt, node, head);
    put(rt, back, node);
}

} // namespace

// Looks up slot `index` in the pool table at 0x08D40674 (count at +0x28, base at +0x24, 0x100 bytes per slot): a valid
// index whose slot has bit 0 of +0xC set and bit 1 of +0x8B clear is returned. Otherwise reports through 0x08AD83B8 when
// `report` (a1) is set and the flag word at 0x08CDFB3C has bit 1, then returns 0.
void func_08ADDD88(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kPool = 0x08D40674u;
    const u32 index = argument(ctx, 0);
    const u32 report = argument(ctx, 1);
    if (signed_of(index) >= 0 && signed_of(word(rt, kPool + 0x28u) - 1u) >= signed_of(index)) {
        const u32 slot = word(rt, kPool + 0x24u) + index * 0x100u;
        if ((word(rt, slot + 0xCu) & 1u) != 0u && (u8_at(rt, slot + 0x8Bu) & 2u) == 0u) {
            give(ctx, slot);
            return;
        }
    }
    if (report != 0u && (word(rt, 0x08CDFB3Cu) & 2u) != 0u) {
        call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB44u), 0x08C90FE4u, 0x6Au, 0x08C90FF0u, index});
    }
    give(ctx, 0u);
}

// Initialises the pool at 0x08D40674 for `self` (a0): clears it, asks 0x08AD8960 for the block count of the table
// 0x08C9100C, fills 32 size-range slots, allocates a count*0x100 buffer, sets up the two list heads and fills the free
// list. Answers 1, or 0 when the buffer allocation fails.
void func_08ADDE30(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kPool = 0x08D40674u;
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, guest::memset, {kPool, 0u, 0x2BCu});
    call(rt, ctx, 0x08AD8960u, {self, 0x08C9100Cu, frame.at(0u), 0x20u});
    const u32 count = word(rt, frame.at(0u));
    put(rt, kPool + 0x30u, 0x1000u);
    put(rt, kPool + 0x2Cu, 0x1000u);
    for (u32 slot = 0u; slot < 32u; ++slot) {
        put(rt, kPool + slot * 8u + 0x34u, 0x1000u);
        put(rt, kPool + slot * 8u + 0x38u, 0x1000u);
        put(rt, kPool + slot * 8u + 0x134u, 0u);
        put(rt, kPool + slot * 8u + 0x138u, count - 1u);
    }
    put(rt, kPool + 0x28u, count);
    const u32 buffer = call(rt, ctx, 0x08AD84B4u, {count << 8, 1u});
    put(rt, kPool + 0x24u, buffer);
    if (buffer == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 head_a = kPool + 4u;
    const u32 head_b = kPool + 0x14u;
    put(rt, head_a, head_a);
    put(rt, head_a + 4u, head_a);
    put(rt, head_a + 8u, 0xFFFFFFFFu);
    put(rt, head_a + 0xCu, 0u);
    put(rt, head_b, head_b);
    put(rt, head_b + 4u, head_b);
    put(rt, head_b + 8u, 0xFFFFFFFFu);
    put(rt, head_b + 0xCu, 0u);
    call(rt, ctx, 0x08AD8C18u, {head_b, buffer, word(rt, kPool + 0x28u), 0x100u});
    put(rt, kPool, 1u);
    give(ctx, 1u);
}

// Reads the word table at 0x08D40674 + 0x234 + 4*`index` (a0) when the index is below 0x20; otherwise asserts through
// 0x08AD83B8 when the flag word at 0x08CDFB3C is odd and answers 0.
void func_08ADEACC(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = argument(ctx, 0);
    if (index < 0x20u) {
        give(ctx, word(rt, 0x08D40674u + index * 4u + 0x234u));
        return;
    }
    if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u) {
        call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C90FE4u, 0x2D4u, 0x08C9101Cu, index});
    }
    give(ctx, 0u);
}

// (kind, id, key, owner, flags, node). kind 3 or 4 keeps `node`, otherwise func_08ADC1CC decides whether the call is
// valid at all (its zero answer is -2, or an assert and -2). A zero node is asked from func_08ADC348. func_08ADD8D8
// fills the 0x20-byte record at sp from (id, node). flags bits: 16-23 pick the size range index, 0x20 sets/clears bit 6
// of the stored flags byte from the record's +0x18, bit 8 takes the stored "selector" from +0x10, bit 4 runs the
// duplicate counts against the record's +0xC limit (over the limit answers -3). The object then takes a node from the
// pool family (func_08AEB808 / func_08AEB82C guard it), is initialised, gets its four halfword ids either from
// func_08ADBD58(id) or -1, its name either 0x80 or func_08ADD800(id, node), and is linked into 0x08D40678. The node's
// block size is the answer; -1 when the pool has none.
void func_08ADEBA0(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kPool = 0x08D40674u;
    const u32 kind = argument(ctx, 0);
    const u32 id = argument(ctx, 1);
    const u32 key = argument(ctx, 2);
    const u32 owner = argument(ctx, 3);
    u32 flags = argument(ctx, 4);
    u32 node_arg = argument(ctx, 5);
    GuestFrame frame(ctx, 0x60u);
    put(rt, frame.at(0x20u), owner);
    if ((kind - 3u) >= 2u) {
        if (call(rt, ctx, 0x08ADC1CCu, {id}) == 0u) {
            if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u) {
                call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C90FE4u, 0x316u, 0x08C9106Cu, id});
            }
            give(ctx, 0xFFFFFFFEu);
            return;
        }
    }
    if (node_arg == 0u) node_arg = call(rt, ctx, 0x08ADC348u, {id, kind, key, word(rt, frame.at(0x20u))});
    call(rt, ctx, 0x08ADD8D8u, {id, node_arg, frame.at(0u), word(rt, frame.at(0x20u))});
    const u32 info = word(rt, frame.at(0u));
    s32 index = signed_of((flags >> 16) & 0xFFu) - 1;
    if (index < 0) {
        bool resolved = false;
        if (signed_of(id) >= 0) {
            index = signed_of(call(rt, ctx, 0x08ADCD54u, {id}));
            resolved = index >= 0;
        }
        if (!resolved && (info & 2u) != 0u) index = signed_of(word(rt, frame.at(8u)));
    }
    const u32 index_value = index >= 0 ? static_cast<u32>(index < 31 ? index : 31) : 0u;
    if ((info & 0x20u) != 0u) {
        flags = word(rt, frame.at(0x18u)) == 0u ? (flags & ~0x40u) : (flags | 0x40u);
    }
    const u32 selector = (info & 8u) != 0u ? word(rt, frame.at(0x10u)) : 0u;
    if ((info & 4u) != 0u) {
        call(rt, ctx, 0x08AEB808u);
        u32 count = 0u;
        if (signed_of(selector) >= 0x80) {
            for (u32 walk = live_node_615(rt, ctx, word(rt, 0x08D4067Cu)); walk != 0u;
                 walk = live_node_615(rt, ctx, word(rt, walk + 4u)))
                if (u8_at(rt, walk + 0x1Cu) == selector) ++count;
        } else if (signed_of(selector) > 0) {
            for (u32 walk = live_node_615(rt, ctx, word(rt, 0x08D4067Cu)); walk != 0u;
                 walk = live_node_615(rt, ctx, word(rt, walk + 4u))) {
                if (static_cast<u32>(s16_at(rt, walk + 0x12u)) == id && u8_at(rt, walk + 0x1Cu) == selector) ++count;
            }
        } else {
            for (u32 walk = live_node_615(rt, ctx, word(rt, 0x08D4067Cu)); walk != 0u;
                 walk = live_node_615(rt, ctx, word(rt, walk + 4u))) {
                if (static_cast<u32>(s16_at(rt, walk + 0x12u)) == id && word(rt, walk + 0x14u) == key &&
                    word(rt, walk + 0x18u) == word(rt, frame.at(0x20u)))
                    ++count;
            }
        }
        call(rt, ctx, 0x08AEB82Cu);
        put(rt, frame.at(0x24u), 0xFFFFFFFDu);
        if (count >= word(rt, frame.at(0xCu))) {
            if (signed_of(id) >= 0) call(rt, ctx, 0x08ADC230u, {id});
            give(ctx, word(rt, frame.at(0x24u)));
            return;
        }
    }
    call(rt, ctx, 0x08AEB808u);
    const u32 limits = kPool + 0x134u + index_value * 8u;
    const u32 low = word(rt, limits);
    const u32 high = word(rt, limits + 4u);
    u32 found = 0u;
    if (low == 0u && high == word(rt, kPool + 0x28u) - 1u) {
        found = live_node_615(rt, ctx, word(rt, kPool + 0x18u));
        if (found != 0u) unlink_node_615(rt, found);
    } else {
        for (u32 walk = live_node_615(rt, ctx, word(rt, kPool + 0x18u)); walk != 0u;
             walk = live_node_615(rt, ctx, word(rt, walk + 4u))) {
            const s32 size = signed_of(word(rt, walk + 8u));
            if (size >= signed_of(low) && signed_of(high) >= size) {
                found = walk;
                break;
            }
        }
    }
    call(rt, ctx, 0x08AEB82Cu);
    if (found == 0u) {
        if ((word(rt, 0x08CDFB3Cu) & 2u) != 0u) {
            call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB44u), 0x08C90FE4u, 0x39Du, 0x08C9104Cu, id, key,
                                        word(rt, frame.at(0x20u))});
        }
        put(rt, frame.at(0x24u), 0xFFFFFFFFu);
        if (signed_of(id) >= 0) call(rt, ctx, 0x08ADC230u, {id});
        give(ctx, word(rt, frame.at(0x24u)));
        return;
    }
    put(rt, found + 0x0Cu, 1u);
    put8(rt, found + 0x11u, flags);
    put(rt, found + 0x14u, key);
    put8(rt, found + 0x1Cu, selector);
    put(rt, found + 0x18u, word(rt, frame.at(0x20u)));
    put8(rt, found + 0x1Du, 0xFFu);
    put16(rt, found + 0x20u, index_value);
    put16(rt, found + 0x2Cu, 0x1000u);
    put8(rt, found + 0x10u, kind);
    put16(rt, found + 0x12u, id);
    put16(rt, found + 0x24u, 0x1000u);
    put16(rt, found + 0x26u, 0x1000u);
    put(rt, found + 0x38u, 0u);
    put16(rt, found + 0x2Au, 0x1000u);
    put16(rt, found + 0x2Eu, 0x1000u);
    put(rt, found + 0x30u, 0u);
    put(rt, found + 0x34u, 0u);
    put8(rt, found + 0xE9u, 0u);
    put(rt, found + 0x94u, node_arg);
    put(rt, found + 0x90u, word(rt, 0x08CDFBB4u + kind * 4u));
    for (u32 i = 0u; i != 3u; ++i) {
        put16(rt, found + 0x3Cu + i * 0x1Au, 0u);
        put16(rt, found + 0x3Eu + i * 0x1Au, 0u);
        put8(rt, found + 0x8Au + i * 2u, 0u);
        put8(rt, found + 0x8Bu + i * 2u, 0u);
    }
    const u32 ids = signed_of(id) >= 0 ? call(rt, ctx, 0x08ADBD58u, {id}) : 0u;
    for (u32 i = 0u; i != 4u; ++i) {
        put16(rt, found + 0xA8u + i * 2u, ids != 0u ? u16_at(rt, ids + i * 2u) : 0xFFFFu);
    }
    put16(rt, found + 0x22u, 0xFFFFu);
    put(rt, found + 0x98u, 0u);
    put(rt, found + 0x9Cu, 0u);
    put(rt, found + 0xA0u, 0u);
    put(rt, found + 0xA4u, 0u);
    for (u32 at = 0xB0u; at <= 0xD0u; at += 4u) put(rt, found + at, 0u);
    call(rt, ctx, guest::memset, {found + 0xD4u, 0x80u, 0x10u});
    put16(rt, found + 0xEAu, 0xFFFFu);
    put8(rt, found + 0xE4u, 0u);
    put8(rt, found + 0xE5u, 0u);
    put8(rt, found + 0xE6u, 0xFFu);
    put8(rt, found + 0xE7u, 0xFFu);
    put8(rt, found + 0xE8u, 0u);
    put(rt, found + 0xECu, 0u);
    put(rt, found + 0xF0u, 0u);
    if ((u8_at(rt, found + 0x8Bu) & 1u) != 1u) {
        call(rt, ctx, 0x08AEB808u);
        put8(rt, found + 0x8Au, u8_at(rt, found + 0x8Au) | 1u);
        put8(rt, found + 0x8Bu, u8_at(rt, found + 0x8Bu) | 1u);
        call(rt, ctx, 0x08AEB82Cu);
    }
    if (word(rt, kPool + 0x2B4u) != 0u && signed_of(id) >= 0) {
        const u32 sub = word(rt, found + 0x94u);
        if (sub == 0u || s8_at(rt, sub) == 0) {
            put16(rt, found + 0x28u, 0x80u);
        } else {
            put16(rt, found + 0x28u, call(rt, ctx, 0x08ADD800u, {id, sub}));
        }
    } else {
        put16(rt, found + 0x28u, 0x80u);
    }
    call(rt, ctx, 0x08ADDF88u, {found, 1u});
    call(rt, ctx, 0x08AEB808u);
    unlink_node_615(rt, found);
    link_front_615(rt, 0x08D40678u, found);
    call(rt, ctx, 0x08AEB82Cu);
    give(ctx, word(rt, found + 8u));
}

// 0x08ADFDE0 (a0 = table index, a1 = value): 0x08ADDCD4(a0, 0x08C91144) names the record; 0x08ADFCEC(record, a1)
// when set. v0 = that answer (0 when the name is not found).
void func_08ADFDE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 found = call(rt, ctx, 0x08ADDCD4u, {argument(ctx, 0), 0x08C91144u});
    if (found != 0u) {
        call(rt, ctx, 0x08ADFCECu, {found, value});
        return;
    }
    give(ctx, found);
}

// Looks up the record that 0x08ADDCD4 finds (key 0x08C9121C). When it exists, the record's byte (signed), halfword (signed),
// word, word and byte (unsigned) go to the pointers a1..t1 that are set; returns 1 when found, else 0.
void func_08AE0BAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 out_byte = argument(ctx, 1);
    const u32 out_half = argument(ctx, 2);
    const u32 out_word = argument(ctx, 3);
    const u32 out_word2 = argument(ctx, 4);
    const u32 out_byte2 = argument(ctx, 5);
    GuestFrame frame(ctx, 0x20u);
    const u32 record = call(rt, ctx, 0x08ADDCD4u, {argument(ctx, 0), 0x08C9121Cu});
    if (record == 0u) {
        give(ctx, 0u);
        return;
    }
    if (out_byte != 0u) put(rt, out_byte, static_cast<u32>(s8_at(rt, record + 0x10u)));
    if (out_half != 0u) put(rt, out_half, static_cast<u32>(s16_at(rt, record + 0x12u)));
    if (out_word != 0u) put(rt, out_word, word(rt, record + 0x14u));
    if (out_word2 != 0u) put(rt, out_word2, word(rt, record + 0x18u));
    if (out_byte2 != 0u) put(rt, out_byte2, u8_at(rt, record + 0x11u));
    give(ctx, 1u);
}

// 0x08AE0CD8 (a0 = the object, a1 = an argument): calls 0x08ADDCD4(object, 0). A zero result returns 0. Otherwise the word at +0xD0 of
// that result is the next object: a zero one returns 0, a nonzero one calls 0x08AD9A04(0, 0, it, object, argument) and
// returns its v0.
void func_08AE0CD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 arg = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 record = call(rt, ctx, 0x08ADDCD4u, {object, 0u});
    if (record == 0u) return;
    const u32 inner = word(rt, record + 0xD0u);
    if (inner == 0u) {
        give(ctx, inner);
        return;
    }
    call(rt, ctx, 0x08AD9A04u, {0u, 0u, inner, object, arg});
}

// 0x08AE1CBC (a0 = table index, a1 = 16-bit value): 0x08ADDCD4(a0, 0x08C913AC) names the record; its half +0xEA = a1.
void func_08AE1CBC(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 found = call(rt, ctx, 0x08ADDCD4u, {argument(ctx, 0), 0x08C913ACu});
    if (found != 0u) put16(rt, found + 0xEAu, value);
    give(ctx, found);
}

} // namespace st_08ADDD88
} // namespace gt::game

GT_DECOMP(0x08ADDD88u, gt::game::st_08ADDD88::func_08ADDD88, gt::ReturnKind::Word);
GT_DECOMP(0x08ADDE30u, gt::game::st_08ADDD88::func_08ADDE30, gt::ReturnKind::Word);
GT_DECOMP(0x08ADEACCu, gt::game::st_08ADDD88::func_08ADEACC, gt::ReturnKind::Word);
GT_DECOMP(0x08ADEBA0u, gt::game::st_08ADDD88::func_08ADEBA0, gt::ReturnKind::Word);
GT_DECOMP(0x08ADFDE0u, gt::game::st_08ADDD88::func_08ADFDE0, gt::ReturnKind::Word);
GT_DECOMP(0x08AE0BACu, gt::game::st_08ADDD88::func_08AE0BAC, gt::ReturnKind::Word);
GT_DECOMP(0x08AE0CD8u, gt::game::st_08ADDD88::func_08AE0CD8, gt::ReturnKind::Word);
GT_DECOMP(0x08AE1CBCu, gt::game::st_08ADDD88::func_08AE1CBC, gt::ReturnKind::Word);
