// Functions from 08AAC000 on, in address order.
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08AAC03Cu, func_08AAC03C, Word, (Game &game, u32 out, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, source);
    if (object == 0u) return 0u;
    const u32 type = func_08AABFA8(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, word(game, source));
    return 1u;
}

GT_FUNCTION(0x08AAC154u, func_08AAC154, Word, (Game &game, u32 self, u32 argument_value)) {
    constexpr u32 kTableArgument = 0x08CF6ED8u;
    {
        Frame frame(game, 0x10u);
        func_08A52AB0(game, self, kTableArgument);
    }
    return func_08AAC0A8(game, self, argument_value);
}

GT_FUNCTION(0x08AAC194u, func_08AAC194, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        Frame frame(game, 0x10u);
        func_08A52AB0(game, self, 0x08CF6ED8u);
    }
    return func_08AAC0A8(game, self, argument_value);
}

GT_FUNCTION(0x08AAC1D4u, func_08AAC1D4, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A52AA0(game, a0, a1);
}

GT_FUNCTION(0x08AAC1DCu, func_08AAC1DC, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A52AA0(game, a0, a1);
}

GT_FUNCTION(0x08AAC1E4u, func_08AAC1E4, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A52AB0(game, a0, a1);
}

GT_FUNCTION(0x08AAC1ECu, func_08AAC1EC, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A52AB0(game, a0, a1);
}

GT_FUNCTION(0x08AAC1F4u, func_08AAC1F4, Word, (Game &game, u32 output, u32, u32 field)) {
    // Builds the formatted text of the field's value and assigns it to the output string.
    Frame frame(game, 0x20);
    u32 value = word(game, field + 0x1C);
    if (value == 0) {
        const u32 node = word(game, field + 0x18);
        if (node == 0) gt_core_null_object_check(game);
        value = word(game, node + 0xC);
    }
    func_08AB19B0(game, frame.at(0), u8_at(game, value));
    func_08A76ABC(game, output, frame.at(0));
    gt_core_holder_destroy(game, frame.at(0));
    return output;
}

// func_08AAC26C(_, a, b): the byte at (a's +0x1C, or the +0xC of a's +0x18) = the virtual +0x44 of the object *b (when set).
GT_FUNCTION(0x08AAC26Cu, func_08AAC26C, Void, (Game &game, u32, u32 a, u32 b)) {
    Frame frame(game, 0x10u);
    u32 target = word(game, a + 28u);
    if (target == 0u) {
        const u32 holder = word(game, a + 24u);
        if (holder == 0u) (void)gt_core_null_object_check(game);
        target = word(game, holder + 12u);
    }
    const u32 object = word(game, b);
    if (object == 0u) return;
    put8(game, target, call_pointer(game, word(game, word(game, object) + 68u), {object}).v0);
}

GT_FUNCTION(0x08AAC3C8u, func_08AAC3C8, Word, (Game &game, u32 out)) {
    // Creates a named 0x38-byte object and returns it through a smart pointer assigned to a0.
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 0x38u, 4u);
    func_08A69B3C(game, frame.at(0u), 0x08CB32A8u);
    func_08A52660(game, object, frame.at(0u));
    func_08A69D68(game, frame.at(0u));
    put(game, object, 0x08CD4CE0u);
    put(game, frame.at(4u), object);
    func_08A52AB0(game, frame.at(8u), frame.at(4u));
    if (out != frame.at(8u)) gt_core_holder_reset(game, out, word(game, frame.at(8u)));
    return gt_core_holder_destroy(game, frame.at(8u));
}

GT_FUNCTION(0x08AAC464u, func_08AAC464, Word, (Game &game)) {
    return word(game, 0x08CFF86Cu);
}

GT_FUNCTION(0x08AAC470u, func_08AAC470, Word, (Game &game)) {
    return func_08AAC464(game);
}

GT_FUNCTION(0x08AAC478u, func_08AAC478, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CFF86Cu, answer);
    return result;
}

GT_FUNCTION(0x08AAC49Cu, func_08AAC49C, Word, (Game &game)) {
    put(game, 0x08CFF86Cu, 0u);
    return ((0x08CFF86Cu + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08AAC4A8u, func_08AAC4A8, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CFF858u, 0x08CB32B8u, 0x38u, 0x08AAC478u, 0x08AAC888u, 0x08AAC49Cu);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08AAC504u, func_08AAC504, Word, (Game &game, u32 out, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, source);
    if (object == 0u) return 0u;
    const u32 type = func_08AAC470(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, word(game, source));
    return 1u;
}

// 0x08AAC570 (172 B): same shape as release_chain with first call 0x08AAC470, written out here: the final release
// 0x08A5B9EC gets a1 = the word loaded from sp (the asm's delay slot sets a1 = v0 on both paths), which the shared helper
// does not pass.
GT_FUNCTION(0x08AAC570u, func_08AAC570, Word, (Game &game, u32 self, u32 slot)) {
    Frame frame(game, 0x30u);
    const u32 sp = frame.at(0u);
    const u32 s0 = word(game, slot);
    if (s0 == 0u) {
        gt_core_holder_reset(game, self, 0u);
        return 1u;
    }
    const u32 a = func_08AAC470(game);
    const u32 b = gt_game_isInstanceOf(game, s0, a);
    if (b != 0u) {
        gt_core_holder_reset(game, self, word(game, slot));
        return 1u;
    }
    func_08A76AA0(game, sp);
    u32 s3 = 0u;
    const u32 v = word(game, sp);
    if (v != 0u) {
        gt_core_holder_reset(game, self, v);
        s3 = 1u;
    }
    gt_core_holder_destroy(game, sp);
    return s3;
}

GT_FUNCTION(0x08AAC61Cu, func_08AAC61C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A52AB0(game, a0, a1);
}

GT_FUNCTION(0x08AAC624u, func_08AAC624, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A52AB0(game, a0, a1);
}

GT_FUNCTION(0x08AAC62Cu, func_08AAC62C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A52AA0(game, a0, a1);
}

GT_FUNCTION(0x08AAC634u, func_08AAC634, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A52AA0(game, a0, a1);
}

GT_FUNCTION(0x08AAC63Cu, func_08AAC63C, Void, (Game &game, u32 out, u32 source)) {
    func_08A52AB0(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08AAC570(game, out, source);
}

GT_FUNCTION(0x08AAC67Cu, func_08AAC67C, Word, (Game &game, u32 self, u32 argument_value)) {
    constexpr u32 kTableArgument = 0x08CF6ED8u;
    {
        Frame frame(game, 0x10u);
        func_08A52AB0(game, self, kTableArgument);
    }
    return func_08AAC570(game, self, argument_value);
}

GT_FUNCTION(0x08AAC894u, func_08AAC894, Word, (Game &game, u32 out)) {
    // Creates a named 0x38-byte object and returns it through a smart pointer assigned to a0.
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 0x38u, 4u);
    func_08A69B3C(game, frame.at(0u), 0x08CB3320u);
    func_08A52660(game, object, frame.at(0u));
    func_08A69D68(game, frame.at(0u));
    put(game, object, 0x08CD4B68u);
    put(game, frame.at(4u), object);
    func_08A52AB0(game, frame.at(8u), frame.at(4u));
    if (out != frame.at(8u)) gt_core_holder_reset(game, out, word(game, frame.at(8u)));
    return gt_core_holder_destroy(game, frame.at(8u));
}

GT_FUNCTION(0x08AAC930u, func_08AAC930, Void, (Game &)) {
}

// The value at a1, clamped to 26 (unsigned).
GT_FUNCTION(0x08AAC958u, func_08AAC958, Word, (Game &game, u32, u32 a1)) {
    const u32 value = word(game, a1);
    return value < 0x1Bu ? value : 0x1Au;
}

// func_08AACAF8(self, key): returns self->+0x80 when the key string (a libstdc++ string slot) is empty or compares equal
// to the string func_08B85EB8(0x08CB3374) makes (length difference, func_08B36170 on the common length; that string
// released). Otherwise under the lock at self + 0x84 (func_08B344E0 / func_08B3457C) the map at self + 0x68 (end self + 0x6C)
// is searched with a copy of the key (func_08B88F44, hash func_08B29E88(0, text, length) at frame +0x14): func_08C34FE8
// finds an entry whose +0x18 is the result; else a 12-byte node (func_08A69520(0xC), key copy at +4, 0x1A at +8) is made and
// func_08C34770 (lower bound) / func_08C34C58 (insert at the hint, with the key copy as frame +0x18) put it into the map
// (the entry's +0x18 = the node; an existing entry with an equal hash and key gets the node directly). The key copy is
// released, the lock freed and the entry's node returned.
GT_FUNCTION(0x08AACAF8u, func_08AACAF8, Word, (Game &game, u32 self, u32 key)) {
    Frame frame(game, 0x60u);
    constexpr u32 kEmptyRep = 0x08D74FD0u;
    if (word(game, word(game, key) - 0xCu) == 0u) {
        return word(game, self + 0x80u);
    }
    func_08B85EB8(game, frame.at(4u), 0x08CB3374u, frame.at(3u));
    const u32 text = word(game, key);
    const u32 other = word(game, frame.at(4u));
    const u32 text_length = word(game, text - 0xCu);
    put(game, frame.at(0xCu), text_length);
    const u32 other_rep = other - 0xCu;
    const u32 other_length = word(game, other_rep);
    put(game, frame.at(8u), other_length);
    u32 difference = text_length - other_length;
    const u32 shorter = word(game, other_length < text_length ? frame.at(8u) : frame.at(0xCu));
    const u32 compared = gt_libc_memcmp(game, text, other, shorter);
    if (compared != 0u) difference = compared;
    if (other_rep != kEmptyRep) {
        if (!(signed_of(func_08B60804(game, other - 4u, 0xFFFFFFFFu)) > 0)) func_08B8542C(game, other_rep);
    }
    if (difference == 0u) {
        return word(game, self + 0x80u);
    }
    const u32 lock = self + 0x84u;
    const u32 map = self + 0x68u;
    const u32 end = self + 0x6Cu;
    const u32 copy = frame.at(0x10u);
    const u32 hash = frame.at(0x14u);
    const u32 pending = frame.at(0x18u);
    gt_libc_page_heap_heap_lock(game, lock);
    func_08B88F44(game, copy, key);
    const u32 copy_text = word(game, key);
    put(game, hash, gt_game_crc32(game, 0u, copy_text, word(game, copy_text - 0xCu)));
    const u32 found = func_08C34FE8(game, map, copy);
    u32 result;
    if (found != end) {
        result = word(game, found + 0x18u);
    } else {
        const u32 memory = func_08A69520(game, 0xCu);
        put(game, memory, 0u);
        func_08B88F44(game, memory + 4u, key);
        result = memory;
        put(game, result + 8u, 0x1Au);
        const u32 position = func_08C34770(game, map, copy);
        u32 entry = 0u;
        bool settled = false;
        bool insert = true;
        if (position != found) {
            const u32 entry_hash = word(game, position + 0x14u);
            entry = position;
            if (word(game, hash) < entry_hash) {
                insert = true;
            } else if (entry_hash < word(game, hash)) {
                insert = false;
                settled = true;
            } else {
                const u32 copy_length = word(game, word(game, copy) - 0xCu);
                put(game, frame.at(8u), copy_length);
                const u32 entry_length = word(game, word(game, position + 0x10u) - 0xCu);
                const u32 pick = entry_length < copy_length ? frame.at(0xCu) : frame.at(8u);
                put(game, frame.at(0xCu), entry_length);
                s32 order = static_cast<s32>(copy_length - entry_length);
                const u32 r = gt_libc_memcmp(game, word(game, copy), word(game, position + 0x10u), word(game, pick));
                if (r != 0u) order = static_cast<s32>(r);
                insert = order < 0;
                settled = !insert;
            }
        }
        if (settled) {
            put(game, entry + 0x18u, result);
        } else {
            func_08B88F44(game, pending, copy);
            put(game, frame.at(0x1Cu), word(game, hash));
            put(game, frame.at(0x20u), 0u);
            entry = func_08C34C58(game, map, position, pending);
            const u32 pending_text = word(game, pending);
            const u32 pending_rep = pending_text - 0xCu;
            if (pending_rep != kEmptyRep) {
                if (!(signed_of(func_08B60804(game, pending_text - 4u, 0xFFFFFFFFu)) > 0))
                    func_08B8542C(game, pending_rep);
            }
            put(game, entry + 0x18u, result);
        }
    }
    const u32 copy_final = word(game, copy);
    const u32 copy_rep = copy_final - 0xCu;
    if (copy_rep != kEmptyRep) {
        if (!(signed_of(func_08B60804(game, copy_final - 4u, 0xFFFFFFFFu)) > 0)) func_08B8542C(game, copy_rep);
    }
    gt_libc_page_heap_heap_unlock(game, lock);
    return result;
}

// 0x08AAD580: 0x08AACE40(this, 0); base = this + 0x68; 0x08B28DC4(this + 0x84); 0x08C345A8(base, word(base + 8)); unless this is 0
// or base, 26 times: 0x08A69D68(slot) with slot walking down from base - 4 by 4.
GT_FUNCTION(0x08AAD580u, func_08AAD580, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08AACE40(game, self, 0u);
    const u32 base = self + 0x68u;
    func_08B28DC4(game, self + 0x84u);
    func_08C345A8(game, base, word(game, base + 8u));
    if (self != 0u && self != base) {
        u32 slot = base - 4u;
        u32 remaining = 0x1Au;
        do {
            remaining -= 1u;
            func_08A69D68(game, slot);
            slot -= 4u;
        } while (remaining != 0u);
    }
}

// func_08AAD5F0(this): func_08A696E4 on the 26 words from this, +0x78 = +0x6C, +0x7C = 0, +0x6C = +0x70 = 0, +0x74 = +0x6C, +0x80 = 0,
// func_08B28DCC(this + 0x84), then func_08AACE40(this, 1) (tail call).
GT_FUNCTION(0x08AAD5F0u, func_08AAD5F0, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x20u);
        for (u32 k = 0u; k < 26u; ++k) (void)func_08A696E4(game, self + 4u * k);
        put(game, self + 120u, self + 108u);
        put(game, self + 124u, 0u);
        put(game, self + 108u, 0u);
        put(game, self + 112u, 0u);
        put(game, self + 116u, self + 108u);
        put(game, self + 128u, 0u);
        (void)func_08B28DCC(game, self + 132u);
    }
    func_08AACE40(game, self, 1u);
}

// 0x08AAD860 (a0 = a base address): 0x08AAD7A0(); for 0x800 blocks from base + 0x7FF0 down, 0x08A5B9EC(block + 0xC) and
// 0x08A69D68(block + 8).
GT_FUNCTION(0x08AAD860u, func_08AAD860, Void, (Game &game, u32 base)) {
    Frame frame(game, 0x10u);
    func_08AAD7A0(game, base);
    if (base == 0u) return;
    u32 element = base + 0x8000u;
    for (u32 count = 0x800u; count != 0u; ) {
        element -= 0x10u;
        gt_core_holder_destroy(game, element + 0x0Cu);
        count -= 1u;
        func_08A69D68(game, element + 8u);
    }
}

// func_08AAD9C4(this): 2048 records of 16 bytes: +0x0 = 0, func_08A6972C(rec + 8, 0x08CF6FDC), func_08A5D438(rec + 12); then the word
// this + 0x8000 = 0 and func_08AAD7A0(this) (tail call).
GT_FUNCTION(0x08AAD9C4u, func_08AAD9C4, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x20u);
        for (u32 k = 0u; k < 2048u; ++k) {
            put(game, self + 16u * k, 0u);
            (void)func_08A6972C(game, self + 16u * k + 8u, 0x08CF6FDCu);
            (void)func_08A5D438(game, self + 16u * k + 12u);
        }
    }
    put(game, self + 32768u, 0u);
    func_08AAD7A0(game, self);
}

// After a call, v0 = 0x8000; a non-null this walks 0x800 steps down from this + 0x8000 - 0x10: a call at +0xC and one at +8 per step.
GT_FUNCTION(0x08AADA3Cu, func_08AADA3C, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08AAD7A0(game, self);
    if (self != 0u) {
        u32 p = self + 0x8000u - 0x10u;
        u32 remaining = 0x800u;
        do {
            gt_core_holder_destroy(game, p + 0xCu);
            remaining -= 1u;
            func_08A69D68(game, p + 0x8u);
            p -= 0x10u;
        } while (remaining != 0u);
    }
}

GT_FUNCTION(0x08AADA98u, func_08AADA98, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    u32 p = self;
    u32 n = 0x800u;
    do {
        put(game, p, 0u);
        func_08A6972C(game, p + 8u, 0x08CF6FDCu);
        --n;
        func_08A5D438(game, p + 0xCu);
        p += 0x10u;
    } while (n != 0u);
    put(game, self + 0x8000u, 0u);
    frame.close();
    return func_08AAD7A0(game, self);
}

// Dispatches the selector (< 67) through the jump table at 0x08C8FEA8 and returns the selected call's result
// (0 for a selector of 67 or more). The entries that build a temporary on the stack destroy it after the handler.
GT_FUNCTION(0x08AADB10u, func_08AADB10, Word, (Game &game, u32 selector)) {
    Frame frame(game, 0x90u);
    if (selector >= 0x43u) return 0u;
    constexpr u32 kState = 0x08CF6FDCu;
    constexpr u32 kOther = 0x08CF6FD0u;
    u32 result = 0u;
    switch (selector) {
    case 0: result = func_08A64CC8(game, 0u); break;
    case 1: result = func_08A64D88(game); break;
    case 2: result = func_08A64B7C(game, kState); break;
    case 3: {
        const u32 object = frame.at(0x70u);
        func_08A75BDC(game, object, kState);
        result = func_08A64E8C(game, object);
        func_08A75A88(game, object);
        break;
    }
    case 4: result = func_08A64FF0(game, kOther); break;
    case 5: result = func_08A65154(game, kOther); break;
    case 6: result = func_08A652B0(game, 0u); break;
    case 7: {
        const u32 object = frame.at(0x64u);
        func_08A75BDC(game, object, kState);
        result = func_08A653F0(game, kState, object);
        func_08A75A88(game, object);
        break;
    }
    case 8: result = func_08A65584(game); break;
    case 9: result = func_08A65680(game, 0.0f); break;
    case 10: {
        const u32 object = frame.at(0x18u);
        func_08A90470(game, object, 0x08CF6ED8u);
        result = func_08A64A4C(game, kState, object);
        gt_core_holder_destroy(game, object);
        break;
    }
    case 11: {
        const u32 object = frame.at(0x58u);
        func_08A75BDC(game, object, kState);
        result = func_08A657E0(game, object, kState, kState);
        func_08A75A88(game, object);
        break;
    }
    case 12: result = func_08A6598C(game, 0u); break;
    case 13: result = func_08A65A54(game, 0u); break;
    case 14: result = func_08A65B1C(game, 0u); break;
    case 15: result = func_08A65BE4(game, 0u); break;
    case 16: result = func_08A65CAC(game, 0u); break;
    case 17: result = func_08A648D0(game, kState); break;
    case 18: result = func_08A65D74(game, 0u); break;
    case 19: result = func_08A65E3C(game, 0u); break;
    case 20: {
        const u32 object = frame.at(0x14u);
        func_08A90470(game, object, 0x08CF6ED8u);
        result = func_08A647A0(game, kState, object);
        gt_core_holder_destroy(game, object);
        break;
    }
    case 21: {
        const u32 object = frame.at(0x4Cu);
        func_08A75BDC(game, object, kState);
        result = func_08A65F0C(game, object);
        func_08A75A88(game, object);
        break;
    }
    case 22: result = func_08A66060(game); break;
    case 23: result = func_08A66110(game); break;
    case 24: result = func_08A66204(game); break;
    case 25: result = func_08A66300(game, 0u); break;
    case 26: result = func_08A663C0(game); break;
    case 27: result = func_08A66478(game, 3u); break;
    case 28: result = func_08A64624(game, kState); break;
    case 29: {
        const u32 object = frame.at(0x10u);
        func_08B85EB8(game, object, 0x08C8FEA4u, frame.at(3u));
        result = func_08A66548(game, object);
        const u32 characters = word(game, object);
        if (characters - 0xCu != 0x08D74FD0u) {
            if (signed_of(func_08B60804(game, characters - 4u, 0xFFFFFFFFu)) <= 0) {
                func_08B8542C(game, characters - 0xCu);
            }
        }
        break;
    }
    case 30: result = func_08A66750(game, 0u); break;
    case 31: result = func_08A66810(game); break;
    case 32: result = func_08A668C8(game, 0u); break;
    case 33: result = func_08A66998(game, kOther); break;
    case 34: result = func_08A66AFC(game, kOther); break;
    case 35: {
        const u32 object = frame.at(0x40u);
        func_08A75BDC(game, object, kState);
        result = func_08A66C60(game, object);
        func_08A75A88(game, object);
        break;
    }
    case 36: {
        const u32 object = frame.at(0x34u);
        func_08A75BDC(game, object, kState);
        result = func_08A66E04(game, object);
        func_08A75A88(game, object);
        break;
    }
    case 37: {
        const u32 object = frame.at(0x28u);
        func_08A75BDC(game, object, kState);
        result = func_08A66F68(game, object);
        func_08A75A88(game, object);
        break;
    }
    case 38: {
        const u32 object = frame.at(0x1Cu);
        func_08A75BDC(game, object, kState);
        result = func_08A6710C(game, object);
        func_08A75A88(game, object);
        break;
    }
    case 39: {
        const u32 object = frame.at(0xCu);
        func_08B85EB8(game, object, 0x08C8FEA4u, frame.at(2u));
        result = func_08A67270(game, object);
        const u32 characters = word(game, object);
        if (characters - 0xCu != 0x08D74FD0u) {
            if (signed_of(func_08B60804(game, characters - 4u, 0xFFFFFFFFu)) <= 0) {
                func_08B8542C(game, characters - 0xCu);
            }
        }
        break;
    }
    case 40: {
        const u32 object = frame.at(8u);
        func_08A90470(game, object, 0x08CF6ED8u);
        result = func_08A67480(game, object);
        gt_core_holder_destroy(game, object);
        break;
    }
    case 41: {
        const u32 object = frame.at(4u);
        func_08A90470(game, object, 0x08CF6ED8u);
        result = func_08A675E4(game, object);
        gt_core_holder_destroy(game, object);
        break;
    }
    case 42: result = func_08A67740(game, 0u); break;
    case 43: result = func_08A67810(game, 0u, 0u); break;
    case 44: result = func_08A678E0(game); break;
    case 45: result = func_08A679E4(game, 0u, 0u); break;
    case 46: result = func_08A67ABC(game, 0u); break;
    case 47: result = func_08A67B7C(game); break;
    case 48: result = func_08A67C80(game, kState); break;
    case 49: result = func_08A67DE4(game, 0u, 0u); break;
    case 50: result = func_08A67EBC(game, 0u); break;
    case 51: result = func_08A67F7C(game); break;
    case 52: result = func_08A68070(game); break;
    case 53: result = func_08A68120(game); break;
    case 54: result = func_08A68214(game); break;
    case 55: result = func_08A68310(game, 3u); break;
    case 56: result = func_08A683D0(game); break;
    case 57: result = func_08A68480(game); break;
    case 58: result = func_08A6857C(game, 0u); break;
    case 59: result = func_08A6864C(game, 0u, 0u); break;
    case 60: result = func_08A6872C(game, 0u, 0u); break;
    case 61: result = func_08A687FC(game); break;
    case 62: result = func_08A688F0(game); break;
    case 63: result = func_08A689EC(game, 0u); break;
    case 64: result = func_08A68AB4(game, 0u); break;
    case 65: result = func_08A68B7C(game, 0u); break;
    default: result = func_08A68C3C(game); break;
    }
    return result;
}

GT_FUNCTION(0x08AAE204u, func_08AAE204, Word, (Game &game, u32 a0, u32 a1)) {
    return gt_core_holder_copy_2(game, a0, a1);
}

GT_FUNCTION(0x08AAE20Cu, func_08AAE20C, Void, (Game &game, u32 a0, u32 a1)) {
    gt_core_holder_copy_2(game, a0, a1);
}

GT_FUNCTION(0x08AAE214u, func_08AAE214, Void, (Game &game, u32 a0, u32 a1)) {
    gt_core_holder_copy(game, a0, a1);
}

GT_FUNCTION(0x08AAE21Cu, func_08AAE21C, Word, (Game &game, u32 a0, u32 a1)) {
    return gt_core_holder_copy(game, a0, a1);
}

GT_FUNCTION(0x08AAE224u, func_08AAE224, Void, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    {
        const u32 self = a0;
        func_08A6A40C(game, self, word(game, a1 + 0x10u));
    }
}

GT_FUNCTION(0x08AAE318u, func_08AAE318, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08AAE204(game, a0, a1);
}

GT_FUNCTION(0x08AAE320u, func_08AAE320, Void, (Game &game, u32 a0, u32 a1)) {
    func_08AAE204(game, a0, a1);
}

GT_FUNCTION(0x08AAE328u, func_08AAE328, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), a1);
    func_08AAE320(game, self, frame.at(0u));
    return self;
}

GT_FUNCTION(0x08AAE3A0u, func_08AAE3A0, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08AAE21C(game, a0, a1);
}

GT_FUNCTION(0x08AAE3A8u, func_08AAE3A8, Void, (Game &game, u32 a0, u32 a1)) {
    func_08AAE21C(game, a0, a1);
}

// func_08A76C88 with other constants:
GT_FUNCTION(0x08AAE3B0u, func_08AAE3B0, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    {
        const u32 self = a0;
        func_08AAE204(game, self, 0x08CF6ED8u);
        return self;
    }
}

// Formats into a1 (08A767EC) the name of the entry at +0x14 and two words of the record at +0x10.
GT_FUNCTION(0x08AAE4B4u, func_08AAE4B4, Word, (Game &game, u32 self, u32 a1, u32, u32, u32, u32, u32, u32)) {
    const u32 slot = word(game, self + 0x14u);
    const u32 record = word(game, self + 0x10u);
    const u32 at = (slot << 2) + 0x08CDFA60u;
    const u32 name = word(game, at);
    const u32 number = word(game, record + 0x4u);
    return func_08A767EC(game, a1, 0x08CB3980u, name, number, record);
}

// func_08AAE5F0(self): func_08C2B010(self+0x24) is compared with self+0x28; when they differ, func_08B5F444(that, self+0x28)
// answers a record whose +0x14 string is destroyed and whose +0x10 is released by func_08A69D68 and func_08A5BC54(record,
// 0x18, 4), and the counter at self+0x24->+0x14 drops by one.
GT_FUNCTION(0x08AAE5F0u, func_08AAE5F0, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    const u32 found = func_08C2B010(game, self + 0x24u, a1);
    if (found != self + 0x28u) {
        const u32 record = func_08B5F444(game, found, self + 0x28u);
        gt_core_holder_destroy(game, record + 0x14u);
        func_08A69D68(game, record + 0x10u);
        func_08A5BC54(game, record);
        put(game, self + 0x24u + 0x14u, word(game, self + 0x24u + 0x14u) - 1u);
    }
}

// 0x08AAE994(self): destructor-shaped. Stores the vtable 0x08CD5618 at +0, runs func_08C2ADCC from the three words at
// +0x3C, +0x40, +0x44 into the frame, frees the array those delimit (last - first as a word count times 4, when the
// first is not null), releases the member pair around +0x24, runs func_08AAE904 and frees self (0x48 bytes,
// alignment 4).
GT_FUNCTION(0x08AAE994u, func_08AAE994, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    put(game, self, 0x08CD5618u);
    func_08C2ADCC(game, word(game, self + 0x3Cu), word(game, self + 0x40u), frame.at(0u));
    const u32 first = word(game, self + 0x3Cu);
    if (first != 0u) func_08A5BC54(game, first);
    func_08C2AE10(game, self + 0x24u, word(game, self + 0x2Cu));
    func_08AAE904(game, self);
    func_08A5BC54(game, self);
}

// 0x08AAEE04 (out = a0, container = a1, other = a2): container-assign body. It returns out on every path (v0 =
// word of the frame's +0x60 slot, which holds a0). Word container +0x14 == 7 returns at once. An empty word
// container +0x38 (word +0x38 is the +0x14 of container + 0x24) builds one node from the temporary pair at frame
// +0x34 (func_08AAE20C / func_08AAE214 copy it into the node allocated by func_08A5BC20 and set up by
// func_08A5B828, vtables 0x08CD5E30 / 0x08CD5E80), hands it to the slot at frame +0x38 through func_08AB6F54 and
// releases both temporaries. Otherwise the old list (container + 0x3C / +0x40, 12-byte elements counted through
// the modular-inverse divide by 12 the asm does) is walked down (func_08B5F100) into frame +0x50 with a node from
// func_08AB6F54 when it was non-empty, sorted through func_08C366E8 / 0x08C35C80 when it is a single group, then
// every not-yet-flagged element (byte +8 clear) gets one: func_08AAE358 + a virtual call (vtable +0x20) on the
// element's object into frame +0x40, or the pair at +0x1C / +0x18 when it is not the same object, plus the
// func_08B85EB8 key copy and a node from func_08A5BC20 / func_08A5B828 (vtable 0x08CD5E58) built with
// func_08B88F44 and func_08AB6F54; the temporaries are then released (func_08A5B9EC / func_08AB70EC / func_08B5C094
// / func_08A5BC54 / func_08B60804 / func_08B8542C) and the element is flagged. Null pointers reach the library's
// diagnostic at 0x08A5BB7C with the message addresses 0x08CB39CC / 0x08CB39D8 / 0x08CB39A4. After an element's parent
// is read, the list that is tested and appended to is the one held in the slot at frame +0x3C, in both branches.
GT_FUNCTION(0x08AAEE04u, func_08AAEE04, Word, (Game &game, u32 a0, u32 s3, u32 s5)) {
    Frame frame(game, 0xA0u);
    const u32 sp = frame.at(0u);
    const u32 s6 = s3 + 0x3Cu;
    put(game, sp + 0x60u, a0);
    gt_core_holder_copy_2(game, a0, 0x08CF6ED8u);
    if (word(game, s3 + 0x14u) == 7u) {
        return word(game, sp + 0x60u);
    }
    if (word(game, s3 + 0x38u) == 0u) {
        const u32 temp = sp + 0x34u;
        put(game, sp + 0x30u, s3);
        func_08AAE20C(game, temp, sp + 0x30u);
        const u32 node = func_08A5BC20(game, 0x20u, 4u);
        func_08A5B828(game, node);
        put(game, node, 0x08CD5E30u);
        func_08AAE214(game, node + 0xCu, temp);
        put(game, node, 0x08CD5E80u);
        put8(game, node + 0x10u, 0u);
        put(game, node + 0x14u, 0u);
        put(game, node + 0x1Cu, 0u);
        put(game, node + 0x18u, 0u);
        const u32 slot = sp + 0x38u;
        put(game, sp + 0x10u, node);
        func_08AB6F54(game, slot, sp + 0x10u);
        const u32 out = word(game, sp + 0x60u);
        if (out != slot) (void)gt_core_holder_reset(game, out, word(game, slot));
        gt_core_holder_destroy(game, slot);
        gt_core_holder_destroy(game, temp);
        return word(game, sp + 0x60u);
    }

    const u32 self_link = s3 + 0x28u;
    if (word(game, s3 + 0x3Cu) == word(game, s6 + 4u)) {
        u32 s1 = word(game, s3 + 0x30u);
        if (s1 != self_link) {
            const u32 temp = sp + 0x50u;
            const u32 word_slot = sp + 0x4Cu;
            for (;;) {
                const u32 table = word(game, s1 + 0x10u);
                put(game, word_slot, word(game, table + 4u));
                func_08AAE214(game, temp, s1 + 0x14u);
                u32 node = word(game, s6 + 4u);
                const bool full = node == word(game, s6 + 8u);
                put8(game, sp + 0x54u, 0u);  // the flag of the element being appended: C356C8 reads it too
                if (full) {
                    func_08C356C8(game, s6, word(game, s3 + 0x40u), word_slot);
                } else {
                    if (node != 0u) {
                        put(game, node, word(game, word_slot));
                        func_08AAE214(game, node + 4u, temp);
                        put8(game, node + 8u, u8_at(game, sp + 0x54u));
                        node = word(game, s6 + 4u);
                    }
                    put(game, s6 + 4u, node + 0xCu);
                }
                gt_core_holder_destroy(game, temp);
                const u32 next = func_08B5F100(game, s1);
                if (self_link == next) break;
                s1 = next;
            }
        }
        const u32 begin = word(game, s3 + 0x3Cu);
        const u32 end = word(game, s3 + 0x40u);
        if (begin != end) {
            const u32 span = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
            const u32 elements = span * 0xAAAAAAABu;
            u32 depth = 0u;
            if (elements != 1u) {
                u32 shifted = elements;
                do {
                    shifted >>= 1;
                    ++depth;
                } while (shifted != 1u);
                depth <<= 1;
            }
            func_08C366E8(game, begin, end, depth);
            func_08C35C80(game, begin, end);
        }
    }

    const u32 list_temp = sp + 0x2Cu;
    const u32 slot = sp + 0x3Cu;
    const u32 pair_temp = sp + 0x48u;
    const u32 first_temp = sp + 0x40u;
    put(game, sp + 0x28u, s3);
    func_08AAE20C(game, list_temp, sp + 0x28u);
    u32 node = func_08A5BC20(game, 0x20u, 4u);
    func_08A5B828(game, node);
    put(game, node, 0x08CD5E30u);
    func_08AAE214(game, node + 0xCu, list_temp);
    put(game, node, 0x08CD5E80u);
    put8(game, node + 0x10u, 0u);
    put(game, node + 0x14u, 0u);
    put(game, node + 0x1Cu, 0u);
    put(game, node + 0x18u, 0u);
    put(game, sp + 0xCu, node);
    func_08AB6F54(game, slot, sp + 0xCu);
    gt_core_holder_destroy(game, list_temp);

    u32 index = 0u;
    u32 offset = 0u;
    for (;;) {
        const u32 begin = word(game, s3 + 0x3Cu);
        const u32 span = static_cast<u32>(static_cast<s32>(word(game, s6 + 4u) - begin) >> 2);
        const u32 elements = span * 0xAAAAAAABu;
        if (!(index < elements)) break;
        const u32 element = begin + offset;
        if (u8_at(game, element + 8u) == 0u) {
            put8(game, element + 8u, 1u);
            u32 target = word(game, word(game, s3 + 0x3Cu) + offset + 4u);
            if (target == 0u) (void)gt_core_null_object_check(game);
            func_08AAE358(game, sp + 0x24u, target);
            target = word(game, sp + 0x24u);
            gt_core_holder_destroy(game, sp + 0x24u);
            if (target == s3) {
                u32 object = word(game, word(game, s3 + 0x3Cu) + offset + 4u);
                if (object == 0u) (void)gt_core_null_object_check(game);
                call_slot(game, object, 0x20u, {first_temp, object, s5});
                if (word(game, first_temp) != 0u) {
                    const u32 held = word(game, slot);
                    if (held == 0u) (void)gt_core_null_object_check(game);
                    func_08AB70EC(game, held, first_temp);
                }
            } else {
                const u32 held_list = word(game, slot);
                if (held_list == 0u) (void)gt_core_null_object_check(game);
                if (word(game, held_list + 0x14u) != word(game, held_list + 0x18u)) {
                    const u32 made = func_08A5BC20(game, 0xCu, 4u);
                    if (made + 8u != 0u) (void)func_08AB6F6C(game, made + 8u, slot);
                    func_08B5C078(game, made, s5);
                }
                u32 object = word(game, word(game, s3 + 0x3Cu) + offset + 4u);
                if (object == 0u) (void)gt_core_null_object_check(game);
                func_08AAE358(game, first_temp, object);
                object = word(game, first_temp);
                if (object == 0u) (void)gt_core_null_object_check(game);
                call_slot(game, object, 0x20u, {sp + 0x44u, object, s5});
                if (word(game, sp + 0x44u) != 0u) {
                    const u32 made = func_08A5BC20(game, 0xCu, 4u);
                    if (made + 8u != 0u) (void)func_08AB6F6C(game, made + 8u, sp + 0x44u);
                    func_08B5C078(game, made, s5);
                }
                if (word(game, s5) != s5) {
                    const u32 entry = word(game, s5 + 4u);
                    if (word(game, entry + 8u) == word(game, slot)) {
                        func_08B5C094(game, entry);
                        gt_core_holder_destroy(game, entry + 8u);
                        func_08A5BC54(game, entry);
                    } else {
                        put(game, sp + 0x18u, s3);
                        func_08AAE20C(game, sp + 0x1Cu, sp + 0x18u);
                        const u32 copy = func_08A5BC20(game, 0x20u, 4u);
                        func_08A5B828(game, copy);
                        put(game, copy, 0x08CD5E30u);
                        func_08AAE214(game, copy + 0xCu, sp + 0x1Cu);
                        put(game, copy, 0x08CD5E80u);
                        put8(game, copy + 0x10u, 0u);
                        put(game, copy + 0x14u, 0u);
                        put(game, copy + 0x1Cu, 0u);
                        put(game, copy + 0x18u, 0u);
                        put(game, sp + 0x8u, copy);
                        func_08AB6F54(game, sp + 0x20u, sp + 0x8u);
                        gt_core_holder_reset(game, slot, word(game, sp + 0x20u));
                        gt_core_holder_destroy(game, sp + 0x20u);
                        gt_core_holder_destroy(game, sp + 0x1Cu);
                    }
                }
                const u32 key = word(game, s3 + 0x3Cu) + offset;
                func_08B85EB8(game, sp + 0x14u, word(game, key), sp + 1u);
                const u32 key_next = key + 4u;
                const u32 made = func_08A5BC20(game, 0x18u, 4u);
                func_08A5B828(game, made);
                put(game, made, 0x08CD5E30u);
                func_08AAE214(game, made + 0xCu, key_next);
                put(game, made, 0x08CD5E58u);
                put8(game, made + 0x10u, 0u);
                func_08B88F44(game, made + 0x14u, sp + 0x14u);
                put(game, sp + 0x4u, made);
                func_08AB6F54(game, pair_temp, sp + 0x4u);
                const u32 owner = word(game, sp + 0x14u);
                if (owner - 0xCu != 0x08D74FD0u) {
                    if (!(static_cast<s32>(func_08B60804(game, owner - 4u, 0xFFFFFFFFu)) > 0)) {
                        func_08B8542C(game, owner - 0xCu);
                    }
                }
                const u32 held = word(game, slot);
                if (held == 0u) (void)gt_core_null_object_check(game);
                func_08AB70EC(game, held, pair_temp);
                gt_core_holder_destroy(game, pair_temp);
                gt_core_holder_destroy(game, sp + 0x44u);
            }
            gt_core_holder_destroy(game, first_temp);
        }
        ++index;
        offset += 0xCu;
    }

    const u32 final = word(game, slot);
    if (final == 0u) (void)gt_core_null_object_check(game);
    if (word(game, final + 0x14u) != word(game, final + 0x18u)) {
        const u32 out = word(game, sp + 0x60u);
        if (out != slot) (void)gt_core_holder_reset(game, out, word(game, slot));
    }
    gt_core_holder_destroy(game, slot);
    return word(game, sp + 0x60u);
}

GT_FUNCTION(0x08AAF4B0u, func_08AAF4B0, Word, (Game &game)) {
    return word(game, 0x08CFF898u);
}

GT_FUNCTION(0x08AAF4BCu, func_08AAF4BC, Word, (Game &game)) {
    return func_08AAF4B0(game);
}

GT_FUNCTION(0x08AAF4C4u, func_08AAF4C4, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CFF898u, answer);
    return result;
}

GT_FUNCTION(0x08AAF4E8u, func_08AAF4E8, Word, (Game &game)) {
    put(game, 0x08CFF898u, 0u);
    return ((0x08CFF898u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08AAF4F4u, func_08AAF4F4, Void, (Game &)) {
}

GT_FUNCTION(0x08AAF4FCu, func_08AAF4FC, Void, (Game &)) {
}

GT_FUNCTION(0x08AAF504u, func_08AAF504, Void, (Game &)) {
}

GT_FUNCTION(0x08AAF50Cu, func_08AAF50C, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CFF884u, 0x08CB39F0u, 0x1Cu, 0x08AAF4C4u, 0x08AAFB68u, 0x08AAF4E8u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08AAF568u, func_08AAF568, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08AAF570u, func_08AAF570, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08AAF578u, func_08AAF578, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08AAF580u, func_08AAF580, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08AAF634u, func_08AAF634, Word, (Game &game, u32 self, u32 argument_value)) {
    constexpr u32 kTableArgument = 0x08CF6ED8u;
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, self, kTableArgument);
    }
    return func_08AAF588(game, self, argument_value);
}

GT_FUNCTION(0x08AAF674u, func_08AAF674, Word, (Game &game, u32 self, u32 argument_value)) {
    constexpr u32 kTableArgument = 0x08CF6ED8u;
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, self, kTableArgument);
    }
    return func_08AAF588(game, self, argument_value);
}

GT_FUNCTION(0x08AAF838u, func_08AAF838, Void, (Game &game, u32 self, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    func_08A76ACC(game, self);
    put(game, self, 0x08CD3150u);
    func_08B88F44(game, self + 0x14u, a1);
    put(game, self + 0x18u, a2);
}

// New objects (x, y) handed to a wrapper: func_08AAF890 (28 bytes, func_08AAF838, func_08A76AB4),
// func_08A74A4C (24, func_08A74A08, func_08A802B4), func_08A744F0 (24, func_08A744AC, func_08A7263C),
// func_08A74F00 (24, func_08A74EBC, func_08A86CF8), func_08A8A2DC (32, func_08A8A278, func_08A5D190),
// func_08A7B544 (24, func_08A7B500, func_08A5D40C).
GT_FUNCTION(0x08AAF890u, func_08AAF890, Void, (Game &game, u32 self, u32 x, u32 y)) {
    Frame frame(game, 0x30u);
    const u32 object = func_08A5BC20(game, 28u, 4u);
    (void)func_08AAF838(game, object, x, y);
    put(game, frame.at(0u), object);
    func_08A76AB4(game, self, frame.at(0u));
}

// 0x08AAF900 (a0 = self, a1, a2): allocate 0x1C, constructor 0x08AAF838, consumer 0x08A76AB4.
GT_FUNCTION(0x08AAF900u, func_08AAF900, Word, (Game &game, u32 self, u32 a1, u32 a2)) {
    Frame frame(game, 0x30u);
    const u32 sp = frame.at(0u);
    const u32 block = func_08A5BC20(game, 0x1Cu, 4u);
    func_08AAF838(game, block, a1, a2);
    put(game, sp, block);
    return func_08A76AB4(game, self, sp);
}

// 0x08AAF970 (a0 = object, a1 = member source, a2 = member value): base 0x08A76ACC, vtable at +0, 0x08B88F44(+0x14, a1),
// then +0x18 = a2. v0 stays the 0x08B88F44 answer (the asm never rewrites it).
GT_FUNCTION(0x08AAF970u, func_08AAF970, Word, (Game &game, u32 self, u32 other, u32 value)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    func_08A76ACC(game, self);
    put(game, self, 0x08CD3150u);
    result = func_08B88F44(game, self + 0x14u, other);
    put(game, self + 0x18u, value);
    return result;
}

GT_FUNCTION(0x08AAFB74u, func_08AAFB74, Word, (Game &game)) {
    return word(game, 0x08CFF8B4u);
}

GT_FUNCTION(0x08AAFB80u, func_08AAFB80, Word, (Game &game)) {
    return func_08AAFB74(game);
}

GT_FUNCTION(0x08AAFB88u, func_08AAFB88, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CFF8B4u, answer);
    return result;
}

GT_FUNCTION(0x08AAFBACu, func_08AAFBAC, Word, (Game &game)) {
    put(game, 0x08CFF8B4u, 0u);
    return ((0x08CFF8B4u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08AAFBF8u, func_08AAFBF8, Void, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    {
        u32 value = a1 & 0xFFFFu;
        const u32 self = a0;
        func_08A76ACC(game, self);
        if (2u == 2u) put16(game, self + 0x14u, static_cast<u16>(value));
        else put8(game, self + 0x14u, static_cast<u8>(value));
        put(game, self, 0x08CD3838u);
    }
}

GT_FUNCTION(0x08AAFD04u, func_08AAFD04, Void, (Game &game, u32 a0, u32 a1)) {
    put16(game, a0 + 20u, static_cast<u16>(a1));
}

GT_FUNCTION(0x08AAFD0Cu, func_08AAFD0C, Void, (Game &)) {
}

// func_08C4F07C with other constants:
GT_FUNCTION(0x08AAFD14u, func_08AAFD14, Word, (Game &game, u32 a0)) {
    return u16_at(game, a0 + 0x14u);
}

// Whether the halfword at +0x14 is set.
GT_FUNCTION(0x08AAFD1Cu, func_08AAFD1C, Word, (Game &game, u32 a0)) {
    return u16_at(game, a0 + 0x14u) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08AAFD38u, func_08AAFD38, Word, (Game &game, u32 a0)) {
    return u16_at(game, a0 + 0x14u);
}

// The halfword at +0x14 as a 64-bit value.
GT_FUNCTION(0x08AAFD40u, func_08AAFD40, DoubleWord, (Game &game, u32 a0)) {
    return pair(u16_at(game, a0 + 0x14u), 0x0u);
}

GT_FUNCTION(0x08AAFD4Cu, func_08AAFD4C, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 20u);
}

GT_FUNCTION(0x08AAFD54u, func_08AAFD54, Word, (Game &game, u32 a0)) {
    return u16_at(game, a0 + 0x14u);
}

GT_FUNCTION(0x08AAFD5Cu, func_08AAFD5C, Word, (Game &game, u32 a0)) {
    return u16_at(game, a0 + 0x14u);
}

// func_08AAFD40 with other constants:
GT_FUNCTION(0x08AAFD64u, func_08AAFD64, DoubleWord, (Game &game, u32 a0)) {
    return pair(u16_at(game, a0 + 0x14u), 0x0u);
}

// Integer field converted to float.
GT_FUNCTION(0x08AAFD70u, func_08AAFD70, Float, (Game &game, u32 a0)) {
    const s32 value = u16_at(game, a0 + 0x14u);
    return static_cast<float>(value);
}

GT_FUNCTION(0x08AAFDC4u, func_08AAFDC4, Word, (Game &game, u32 self, u32 index)) {
    u32 kept_v1 = 0u;
    u32 count;
    {
        Frame frame(game, 0x10u);
        count = call_pointer(game, word(game, word(game, self) + 0xD8u), {self, index}).v0;
    }
    kept_v1 = index < count ? self + 20u + index : 0u;
    return kept_v1;
}

GT_FUNCTION(0x08AAFED0u, func_08AAFED0, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CFF8A0u, 0x08CB3A80u, 0x18u, 0x08AAFB88u, 0x08AB11CCu, 0x08AAFBACu);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08AAFF2Cu, func_08AAFF2C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08AAFF34u, func_08AAFF34, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08AAFF3Cu, func_08AAFF3C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08AAFF44u, func_08AAFF44, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08AAFF4Cu, func_08AAFF4C, Word, (Game &game, u32 out, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, source);
    if (object == 0u) return 0u;
    const u32 type = func_08AAFB80(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, word(game, source));
    return 1u;
}

GT_FUNCTION(0x08AAFFB8u, func_08AAFFB8, Word, (Game &game, u32 out, u32 source)) {
    const u32 object = word(game, source);
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = func_08AAFB80(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, word(game, source));
        return 1u;
    }
    Frame frame(game, 0x30u);
    const u32 made = frame.at(0u);
    func_08AA2508(game, made, source);
    u32 holds = 0u;
    const u32 value = word(game, made);
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, made);
    return holds;
}

} // namespace gt::game
