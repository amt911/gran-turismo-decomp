// Structured rewrites of functions from 088ED1EC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088ED1EC {

using namespace gt::game::structured;

// Updates the element (value, key, index) of the list at self: for an index inside the signed byte table at self+0xD4 whose
// byte is non-zero, 0x088DF13C/0x088DD0E4 decide whether 0x088F0F24 runs with flag 0 or 1 (index 3..5 with byte -1 compares
// a fractional part built from two virtual calls against the threshold at [self+0xCC][0]+index*84+0x14).
void func_088EFD54(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const s32 index = static_cast<s32>(argument(ctx, 3));
    GuestFrame frame(ctx, 0x50u);
    if (index < 0) return;
    const u32 table = self + 0xD4u;
    if (!(index < s32_at(rt, table + 4u))) {
        give(ctx, 0u);
        return;
    }
    const u32 byte_address = word(rt, table) + static_cast<u32>(index);
    if (s8_at(rt, byte_address) == 0) {
        give(ctx, byte_address);
        return;
    }
    const u32 object = word(rt, self + 4u);
    const u32 upper = word(rt, call(rt, ctx, 0x088DF13Cu, {object, static_cast<u32>(index)}) + 0x14u);
    const u32 lower = word(rt, call(rt, ctx, 0x088DF13Cu, {object, static_cast<u32>(index)}) + 0x18u);
    put(rt, frame.at(0u), static_cast<s32>(upper) < 1 ? 1u : 0u);
    if (call(rt, ctx, 0x088DD0E4u, {object, static_cast<u32>(index)}) != 0u) return;
    if (u8_at(rt, self + 0x24u) != 1u) {
        give(ctx, 1u);
        return;
    }
    if (object == 0u) {
        give(ctx, 1u);
        return;
    }
    if (value - 3u >= 3u) {
        give(ctx, 0u);
        return;
    }
    if (s8_at(rt, byte_address) != -1) {
        give(ctx, byte_address);
        return;
    }
    float adjustment = float_of(0x7F7FFFFFu);
    const u32 first = word(rt, self + 0xCu);
    const u32 second = word(rt, self + 8u);
    if (first != 0u && second != 0u) {
        const u32 described = call_virtual(rt, ctx, first, 0x5Cu, {first, 0u});
        if (described != 0u) {
            const float span = static_cast<float>(-static_cast<s32>(u8_at(rt, described + 0x19u) * 10u));
            const float answer = call_float(rt, ctx, word(rt, word(rt, second) + 0x14u), {second});
            if (answer < span) {
                adjustment = span - psp_mul(answer, static_cast<float>(ctx.fpu_float_to_word(span / answer, 1u)));
            } else if (span < 0.0f) {
                const float sum = span + answer;
                adjustment = sum - psp_mul(answer, static_cast<float>(ctx.fpu_float_to_word(span / answer, 1u)));
            }
        }
    }
    const u32 array = word(rt, self + 0xCCu);
    u32 visible = 0u;
    if (!(static_cast<s32>(lower) < static_cast<s32>(upper))) {
        const float threshold = float_at(rt, word(rt, array) + static_cast<u32>(index) * 84u + 0x14u);
        visible = threshold < adjustment ? 0u : 1u;
    }
    const u32 entry = word(rt, array + 8u) + static_cast<u32>(index) * 8u;
    if (word(rt, frame.at(0u)) == 0u && visible == 0u) {
        tail_call(ctx, 0x088F0F24u, {entry, object, static_cast<u32>(index), value, 0u});
        return;
    }
    call(rt, ctx, 0x088F0F24u, {entry, object, static_cast<u32>(index), value, 1u});
    if (word(rt, frame.at(0u)) != 0u) {
        give(ctx, word(rt, frame.at(0u)));
        return;
    }
    const u32 renewed = word(rt, word(rt, self + 0xCCu) + 8u) + static_cast<u32>(index) * 8u;
    tail_call(ctx, 0x088F0F24u, {renewed, object, static_cast<u32>(index), value, 0u});
}

} // namespace st_088ED1EC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088ED1EC;

// Resets self's vtable to 0x08CC3970 and drops what it owns: the buffers at +0x120 and +0x544, the objects at +0x118 and
// +0xAC (destroy then free), the listener at +0x114 (virtual slot 4), and the three containers at +0x1C8, +0xEC and +0xC4.
GT_FUNCTION(0x088ED1ECu, func_088ED1EC, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CC3970u);
        const u32 buffer = word(game, self + 0x120u);
        if (buffer != 0u) func_08B61FC0(game, buffer);
        const u32 other_buffer = word(game, self + 0x544u);
        if (other_buffer != 0u) func_08B61FC0(game, other_buffer);
        const u32 first_owned = word(game, self + 0x118u);
        if (first_owned != 0u) {
            func_088EF034(game, first_owned);
            func_08B64654(game, first_owned);
        }
        const u32 listener = word(game, self + 0x114u);
        if (listener != 0u) call_virtual(game, listener, 4u, {listener});
        const u32 second_owned = word(game, self + 0xACu);
        if (second_owned != 0u) {
            func_088EF428(game);
            func_08B64654(game, second_owned);
        }
        func_08B28DC4(game, self + 0x1C8u);
        func_08B28DC4(game, self + 0xECu);
    }
    return func_08B28DC4(game, self + 0xC4u);
}

// Counts the elements of source (0x088D46B8) that 0x088D4768 finds into a scratch slot and that 0x08B09C78 rejects;
// returns 1 when every element found passes, 0 otherwise. The walk stops at the first element not found.
GT_FUNCTION(0x088ED3F4u, func_088ED3F4, Void, (Game &game, u32, u32 source)) {
    Frame frame(game, 0x50u);
    const u32 scratch = frame.at(0u);
    const s32 count = static_cast<s32>(func_088D46B8(game, source));
    func_08B09F98(game, scratch);
    u32 rejected = 0u;
    if (count > 0) {
        for (s32 index = 0; index != count; ++index) {
            if (func_088D4768(game, source, scratch, 0xFFFFFFFFu) == 0u) break;
            const u32 unit = func_08B0979C(game);
            const u32 checked = func_08B09C78(game, unit, scratch);
            rejected += checked < 1u ? 1u : 0u;
        }
    }
    func_08B09290(game);
}

// Address of entry index in the table at self+4: the entries are 0x90 bytes each (index << 7 plus index << 4).
GT_FUNCTION(0x088EEE98u, func_088EEE98, Word, (Game &game, u32 self, u32 index)) {
    return word(game, self + 4u) + ((index << 4) + (index << 7));
}

// Builds the owner's object: a 0x3C block from 0x08B62344 initialised by 0x08B083E4 with vtable 0x08CC3A20, owner at +0x38
// and linked at owner+0; a 0x240 block from 0x08B6461C holds four 0x90 entries cleared (+0, byte +0x88, 0x40 bytes at +0x48 via
// memset), linked at owner+4; then tail-calls 0x08B28DCC(owner+8).
GT_FUNCTION(0x088EEF20u, func_088EEF20, Void, (Game &game, u32 owner)) {
    {
        Frame frame(game, 0x20u);
        const u32 object = static_cast<u32>(func_08B62344(game, 0x3Cu));
        func_08B083E4(game, object);
        put(game, object, 0x08CC3A20u);
        put(game, object + 0x38u, owner);
        put(game, owner, object);
        const u32 block = static_cast<u32>(func_08B6461C(game, 0x240u));
        u32 entry = block;
        for (u32 remaining = 4u; remaining != 0u; --remaining) {
            put(game, entry, 0u);
            put8(game, entry + 0x88u, 0u);
            gt_libc_memset(game, entry + 0x48u, 0u, 0x40u);
            entry += 0x90u;
        }
        put(game, owner + 4u, block);
    }
    func_08B28DCC(game, owner + 8u);
}

// Tears down self: locks self+8, frees the pointer at +4 (0x08B61FC0), clears +4, calls the virtual slot 4 of the object at
// self, unlocks, then tail-calls 0x08B28DC4(self+8).
GT_FUNCTION(0x088EEFC0u, func_088EEFC0, Word, (Game &game, u32 self)) {
    const u32 mutex = self + 8u;
    {
        Frame frame(game, 0x10u);
        gt_libc_page_heap_heap_lock(game, mutex);
        const u32 buffer = word(game, self + 4u);
        if (buffer != 0u) func_08B61FC0(game, buffer);
        const u32 owned = word(game, self);
        put(game, self + 4u, 0u);
        if (owned != 0u) call_virtual(game, owned, 4u, {owned});
        gt_libc_page_heap_heap_unlock(game, mutex);
    }
    return func_08B28DC4(game, mutex);
}

// Copies the 0x120 bytes at source into self+0x160 while holding the lock at self+4 (0x08B344E0), sets the byte flag at
// self+0x280, returns 1, and tail-calls the unlock 0x08B3457C.
GT_FUNCTION(0x088EF2C4u, func_088EF2C4, Void, (Game &game, u32 self, u32 source)) {
    {
        Frame frame(game, 0x10u);
        gt_libc_page_heap_heap_lock(game, self + 4u);
        u32 from = source;
        u32 to = self + 0x160u;
        do {
            put(game, to, word(game, from));
            put(game, to + 4u, word(game, from + 4u));
            put(game, to + 8u, word(game, from + 8u));
            put(game, to + 0xCu, word(game, from + 0xCu));
            from += 0x10u;
            to += 0x10u;
        } while (from != source + 0x120u);
        put8(game, self + 0x280u, 1u);
    }
    gt_libc_page_heap_heap_unlock(game, self + 4u);
}

// Forwards to 0x088EF8C4 with the field at +4 of the object at self+0xCC.
GT_FUNCTION(0x088EFD48u, func_088EFD48, Word, (Game &game, u32 self)) {
    return func_088EF8C4(game);
}

// Tail-calls 0x088F0794(1, 0xFFFF).
GT_FUNCTION(0x088F085Cu, func_088F085C, Word, (Game &game)) {
    return func_088F0794(game, 1u, 0xFFFFu);
}

// Halfword tick count at the pointer given, in seconds (60 ticks per second).
GT_FUNCTION(0x088F0F4Cu, func_088F0F4C, Float, (Game &game, u32 a0)) {
    const u32 ticks = u16_at(game, a0);
    return static_cast<float>(static_cast<s32>(ticks)) / 60.0f;
}

} // namespace gt::game

GT_DECOMP(0x088EFD54u, gt::game::st_088ED1EC::func_088EFD54, gt::ReturnKind::Word);
