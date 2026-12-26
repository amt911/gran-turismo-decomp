// Functions from 08874000 on, in address order.
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// 0x08874258: *a0 = 0x08CBFA98 (before the call); 0x088740A8(word(a0+0xC), a1); then a non-null word(a0+0x10)
// gets its slot 0 called with (obj, word(a0+0xC)), and a0+0xC and a0+0x10 are cleared; *a0 = 0x08CBF428; v0 = 0x08CBF428.
GT_FUNCTION(0x08874258u, func_08874258, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CBFA98u);
    func_088740A8(game, word(game, self + 0xCu));
    const u32 inner = word(game, self + 0x10u);
    if (inner != 0u) {
        const u32 vtable = word(game, inner);
        call_pointer(game, word(game, vtable), {inner, word(game, self + 0xCu)});
        put(game, self + 0xCu, 0u);
        put(game, self + 0x10u, 0u);
    }
    put(game, self, 0x08CBF428u);
    return 0x08CBF428u;
}

// Constructs a 0x28-byte object with two embedded tables, a 0x68-byte object and a 0x10-byte node, then tail-calls 08B8E380.
GT_FUNCTION(0x0887465Cu, func_0887465C, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 s3 = self + 0xCu;

    put(game, self, 0u);
    put(game, self + 0x4u, 0u);
    put(game, self + 0x8u, 0u);
    const u32 obj = static_cast<u32>(func_08B62344(game, 0x28u));
    put(game, obj, 0x08CBFC50u);
    const u32 s4 = 0x08D752A4u;
    put(game, obj + 0x4u, 0u);
    put(game, obj + 0x8u, 0u);
    put(game, obj + 0xCu, s4);
    put(game, obj + 0x10u, s4);
    for (u32 off = 0x14u; off <= 0x20u; off += 8u) {
        put(game, obj + off, 0u);
        put(game, obj + off + 0x4u, 0u);
    }
    put8(game, obj + 0x24u, 0u);
    put8(game, obj + 0x25u, 0u);
    put(game, obj, 0x08CBFC10u);
    put(game, obj + 0x24u, word(game, obj + 0x24u) & ~0x10000u);
    put(game, s3, obj);  // delay slot of the allocation below
    const u32 blk = static_cast<u32>(func_08B62344(game, 0x10u));
    put(game, blk, 0x08CBFC90u);
    put(game, blk + 0x4u, 1u);
    put(game, blk + 0xCu, obj);
    put(game, blk + 0x8u, 1u);
    put(game, s3 + 0x4u, blk);  // delay slot of the call below
    func_08B8E380(game, self + 0x10u, obj, obj, 1u);

    const u32 obj2 = static_cast<u32>(func_08B62344(game, 0x68u));
    put(game, obj2, 0x08CBFB30u);
    put(game, obj2 + 0x4u, 0u);
    put(game, obj2 + 0x8u, 0u);
    put(game, obj2 + 0xCu, s4);
    put(game, obj2 + 0x10u, s4);
    for (u32 off = 0x14u; off <= 0x20u; off += 8u) {
        put(game, obj2 + off, 0u);
        put(game, obj2 + off + 0x4u, 0u);
    }
    put8(game, obj2 + 0x24u, 0u);
    put8(game, obj2 + 0x25u, 0u);
    put(game, obj2, 0x08CBFAF0u);
    put(game, obj2 + 0x24u, word(game, obj2 + 0x24u) & ~0x10000u);
    const u32 s0 = self + 0x18u;
    put(game, self + 0x14u, obj2);  // delay slot of the allocation below
    const u32 blk2 = static_cast<u32>(func_08B62344(game, 0x10u));
    put(game, blk2 + 0x4u, 1u);
    put(game, blk2, 0x08CBFBB0u);
    put(game, blk2 + 0x8u, 1u);
    put(game, blk2 + 0xCu, obj2);
    put(game, self + 0x18u, blk2);
    frame.close();
    func_08B8E380(game, s0, obj2, obj2, 1u);
}

// 0x08874820 (a0 = object, a1 = key, a2 = spec string): when bit 0 of the halfword +0x26 of the record at a0 + 0xC is set, build a fresh 0x28-byte holder (vtable 0x08CBFC10) with its 16-byte reference block, swap it into the shared
// pointer at a0 + 0xC (releasing the old block: strong then weak count, virtual +8 / +0xC when they reach zero), then split the
// spec "prefix:body%tail" at its last ':' and last '%', and fill the record at +0xC: flags |= 0x10000, +8 = 0x0886B0A4(key),
// +4 = 0x0886B0C8(key, 0), kind byte +0x24 (1, or 2 with a tail), and the two names through 0x08B35F60 / 0x08B945C4 at
// +0xC / +0x10. Finishes with 0x08B98FB8(a0 + 0xC) and 0x0886BC14(key); v0 = 1.
GT_FUNCTION(0x08874820u, func_08874820, Word, (Game &game, u32 self, u32 key, u32 spec)) {
    Frame frame(game, 0x240u);
    const u32 shared = self + 0xCu;
    const u32 prefix_buffer = frame.at(8u);
    const u32 tail_buffer = frame.at(0x28u);
    const u32 body_buffer = frame.at(0x48u);
    if ((u16_at(game, word(game, shared) + 0x26u) & 1u) != 0u) {
        const u32 holder = static_cast<u32>(func_08B62344(game, 0x28u));
        put(game, holder, 0x08CBFC50u);
        put(game, holder + 4u, 0u);
        put(game, holder + 8u, 0u);
        put(game, holder + 0xCu, 0x08D75298u + 0xCu);
        put(game, holder + 0x10u, 0x08D75298u + 0xCu);
        for (u32 i = 0u; i < 2u; ++i) {
            put(game, holder + 0x14u + i * 8u, 0u);
            put(game, holder + 0x14u + 4u + i * 8u, 0u);
        }
        put8(game, holder + 0x24u, 0u);
        put8(game, holder + 0x25u, 0u);
        put(game, holder, 0x08CBFC10u);
        put(game, holder + 0x24u, word(game, holder + 0x24u) & ~(1u << 16));
        put(game, frame.at(0u), holder);
        const u32 block = static_cast<u32>(func_08B62344(game, 0x10u));
        put(game, block, 0x08CBFC90u);
        put(game, block + 4u, 1u);
        put(game, block + 0xCu, holder);
        put(game, block + 8u, 1u);
        put(game, frame.at(4u), block);
        func_08B8E380(game, frame.at(4u), holder, holder, 1u);
        const u32 new_holder = word(game, frame.at(0u));
        const u32 old_holder = word(game, shared);
        const u32 new_block = word(game, frame.at(4u));
        const u32 old_block = word(game, shared + 4u);
        put(game, frame.at(0u), old_holder);
        put(game, shared, new_holder);
        put(game, shared + 4u, new_block);
        put(game, frame.at(4u), old_block);
        if (old_block != 0u) {
            const u32 strong = word(game, old_block + 4u);
            put(game, old_block + 4u, strong - 1u);
            if (strong == 1u) {
                call_virtual(game, old_block, 8u, {old_block});
                const u32 weak = word(game, old_block + 8u);
                put(game, old_block + 8u, weak - 1u);
                if (weak == 1u) call_virtual(game, old_block, 0xCu, {old_block});
            }
        }
    }
    put8(game, body_buffer, 0u);
    put8(game, tail_buffer, 0u);
    put8(game, prefix_buffer, 0u);
    s32 colon = -1;
    s32 percent = -1;
    s32 length = 0;
    s32 body_start = 0;
    s32 middle = 0;
    if (u8_at(game, spec) != 0u) {
        s32 index = 0;
        u32 ch = u8_at(game, spec);
        do {
            const s32 signed_char = static_cast<s8>(ch);
            if (signed_char == 0x3A) colon = index;
            if (signed_char == 0x25) percent = index;
            ++index;
            ch = u8_at(game, spec + static_cast<u32>(index));
        } while (ch != 0u);
        length = index;
        if (colon >= 0) {
            gt_libc_memcpy(game, prefix_buffer, spec, static_cast<u32>(colon));
            put8(game, frame.at(8u + static_cast<u32>(colon)), 0u);
            body_start = colon + 1;
        } else {
            colon = 0;
            body_start = 0;
        }
        const s32 skipped = body_start;
        if (percent < 0) {
            middle = length - skipped;
        } else {
            const s32 tail_length = length - percent - 1;
            gt_libc_memcpy(game, tail_buffer, spec + static_cast<u32>(percent) + 1u, static_cast<u32>(tail_length));
            put8(game, frame.at(0x28u + static_cast<u32>(tail_length)), 0u);
            middle = percent - skipped;
        }
    }
    gt_libc_memcpy(game, body_buffer, spec + static_cast<u32>(body_start), static_cast<u32>(middle));
    put8(game, frame.at(0x48u + static_cast<u32>(middle)), 0u);
    u32 second_name = 0u;
    if (gt_libc_strcmp(game, prefix_buffer, 0x08C9F99Cu) == 0u) {
        const u32 first_buffer = frame.at(0x108u);
        gt_libc_sprintf(game, first_buffer, 0x08C9F9A4u, body_buffer);
        const u32 found = func_0886AF64(game, key);
        spec = first_buffer;
        if (found != 0u) {
            const u32 second_buffer = frame.at(0x188u);
            gt_libc_sprintf(game, second_buffer, 0x08C9F9B8u, body_buffer);
            second_name = second_buffer;
        }
    }
    const u32 record_holder = word(game, self + 0xCu);
    put(game, record_holder + 0x24u, word(game, record_holder + 0x24u) | 0x10000u);
    // The record pointer is reloaded in each call's delay slot, so the stores go to the pointer read before the call.
    const u32 handle_holder = word(game, self + 0xCu);
    const u32 handle = func_0886B0A4(game, key);
    put(game, handle_holder + 8u, handle);
    const u32 index_holder = word(game, self + 0xCu);
    const u32 index_value = func_0886B0C8(game, key);
    put(game, index_holder + 4u, index_value);
    const u32 record = word(game, self + 0xCu);
    if (second_name != 0u) {
        put8(game, record + 0x24u, 2u);
        const u32 size = gt_libc_strlen(game, second_name);
        func_08B945C4(game, record + 0xCu, second_name, size);
        const u32 size_two = gt_libc_strlen(game, spec);
        func_08B945C4(game, record + 0x10u, spec, size_two);
    } else {
        put8(game, record + 0x24u, 1u);
        const u32 size = gt_libc_strlen(game, spec);
        func_08B945C4(game, record + 0xCu, spec, size);
    }
    func_08B98FB8(game, shared);
    // The last callee's v1 and f0 are the exit values (v0 is then set to 1), so keep them.
    func_0886BC14(game, key);
    return 1u;
}

// 0x08874BE0 (a0 = object, a1): calls 0x08874820(*(object+0xC), *(object+8), a1); returns its v0.
GT_FUNCTION(0x08874BE0u, func_08874BE0, Word, (Game &game, u32 object, u32 a1)) {
    Frame frame(game, 0x10u);
    return func_08874820(game, word(game, object + 0xCu), word(game, object + 8u), a1);
}

// 0x08874FC4 (a0 = object, a1): calls 0x08874C04(*(object+0xC), *(object+8), a1); returns its v0.
GT_FUNCTION(0x08874FC4u, func_08874FC4, Word, (Game &game, u32 object, u32 a1)) {
    Frame frame(game, 0x10u);
    return func_08874C04(game, word(game, object + 0xCu), word(game, object + 8u), a1);
}

// func_08874FE8 (a0 = out, a1 = value): func_08B62344(0x858) allocates the block, func_088765D4(block, a1) stores the
// value in it, and the block is written to *out afterwards; v0 is the constructor's answer.
GT_FUNCTION(0x08874FE8u, func_08874FE8, Word, (Game &game, u32 out, u32 value)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    const u32 block = static_cast<u32>(func_08B62344(game, 0x858u));
    result = func_088765D4(game, block, value);
    put(game, out, block);
    return result;
}

// 0x08875038 (a0 = a word to store the new object in, a1 = its argument): 0x08B62344(0x858) creates it,
// 0x088765D4(it, a1) fills it, and the word at *a0 takes it. v0 = the fill's result.
GT_FUNCTION(0x08875038u, func_08875038, Void, (Game &game, u32 out, u32 argument_value)) {
    Frame frame(game, 0x10u);
    const u32 created = static_cast<u32>(func_08B62344(game, 0x858u));
    func_088765D4(game, created, argument_value);
    put(game, out, created);
}

GT_FUNCTION(0x08875088u, func_08875088, Void, (Game &game, u32 self, float f0)) {
    func_08875F1C(game, word(game, self), f0);
}

// load_then_call rows
GT_FUNCTION(0x08875090u, func_08875090, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x00000000u);
    Frame frame(game, 0x10u);
    return func_08875974(game, object);
}

GT_FUNCTION(0x088750ACu, func_088750AC, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, a0 + 0x00000000u);
    Frame frame(game, 0x10u);
    return func_08875D60(game, object, a1);
}

GT_FUNCTION(0x088750C8u, func_088750C8, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, a0 + 0x00000000u);
    Frame frame(game, 0x10u);
    return func_08876850(game, object, a1);
}

// 0x088750E4 (a0 = pointer to the argument): 0x08875CD0(*a0); v0 = its result.
GT_FUNCTION(0x088750E4u, func_088750E4, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    return func_08875CD0(game, word(game, a0));
}

GT_FUNCTION(0x08875100u, func_08875100, Word, (Game &game, u32 self)) {
    return func_08875508(game);
}

GT_FUNCTION(0x08875108u, func_08875108, Void, (Game &game, u32 self, u32 value)) {
    const u32 inner = word(game, self);
    put(game, inner + 4u, value);
}

GT_FUNCTION(0x08875114u, func_08875114, Word, (Game &game, u32 self, u32 value)) {
    const u32 inner = word(game, self);
    put(game, inner + 8u, value);
    return word(game, self);
}

GT_FUNCTION(0x08875120u, func_08875120, Word, (Game &game, u32 self)) {
    return func_08875514(game, word(game, self + 0x00000000u));
}

GT_FUNCTION(0x08875128u, func_08875128, Word, (Game &game, u32 self)) {
    return func_0887551C(game, word(game, self + 0x00000000u));
}

GT_FUNCTION(0x08875130u, func_08875130, Word, (Game &game, u32 self)) {
    return func_08875524(game, word(game, self + 0x00000000u));
}

GT_FUNCTION(0x08875508u, func_08875508, Word, (Game &)) {
    return 0x08C891F0u;
}

GT_FUNCTION(0x08875514u, func_08875514, Word, (Game &, u32 self)) {
    return self + 16u;
}

GT_FUNCTION(0x0887551Cu, func_0887551C, Word, (Game &, u32 self)) {
    return self + 992u;
}

GT_FUNCTION(0x08875524u, func_08875524, Word, (Game &, u32 self)) {
    return self + 2068u;
}

GT_FUNCTION(0x0887552Cu, func_0887552C, Word, (Game &game, u32, u32 text)) {
    Frame frame(game, 0x10u);
    u32 result = 1u;
    if (static_cast<u32>(func_08B7B8C4(game, text, 0x08C9FF84u)) != 0u) result = gt_libc_strcmp(game, text, 0x08C9FF8Cu) == 0u ? 1u : 0u;
    return result;
}

// 0x088755E4 (a1 = out, a2 = argument, a3 = count): for each of the count entries, 0x08AB856C(a2) feeds 0x08B77BF4, whose
// pair goes to 0x08B71EC8, and the f0 it leaves is stored at out[i].
GT_FUNCTION(0x088755E4u, func_088755E4, Void, (Game &game, u32, u32 out, u32 argument_value, u32 count)) {
    Frame frame(game, 0x20u);
    if (static_cast<s32>(count) <= 0) return;
    u32 index = 0u;
    do {
        const u32 value = func_08AB856C(game, argument_value);
        const u64 both = func_08B77BF4(game, value);
        const u32 pair_value = static_cast<u32>(both);
        const float answer = func_08B71EC8(game, pair_value, static_cast<u32>(both >> 32));
        ++index;
        put_float(game, out, answer);
        out += 4u;
    } while (count != index);
}

GT_FUNCTION(0x088756C0u, func_088756C0, Void, (Game &)) {
}

GT_FUNCTION(0x088756C8u, func_088756C8, Word, (Game &game, u32 a0)) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0);
    Frame frame(game, 0x10u);
    low_word_before(game, word(game, kept_v1 + 0x20u)); answer = word(game, kept_v1 + 0x20u);
    {
                                                                                          u32 target = answer;
                                                                                          const GuestResult result = call_pointer(game, target, {a0});
                                                                                          answer_2 = result.v0;
                                                                                      }
    return answer_2 + (1u);
}

// 0x088757B0 (a0 = an object, a1 = a value): examines 0x088756F0(a0, 0x08C9FF90, a1); a nonzero answer goes to
// 0x0886A9A0(answer, 2) as a tail call, zero is returned.
GT_FUNCTION(0x088757B0u, func_088757B0, Word, (Game &game, u32 a0, u32 a1)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    u32 found;
    {
        found = (result = func_088756F0(game, a0, 0x08C9FF90u, a1));
    }
    if (found != 0u) { frame.close(); return func_0886A9A0(game, found, 2u); }
    return result;
}

GT_FUNCTION(0x08875870u, func_08875870, Word, (Game &game, u32 self)) {
    return func_0886AF30(game, word(game, self + 0x00000000u));
}

GT_FUNCTION(0x08875974u, func_08875974, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    u32 result = 1u;
    if (func_0886BAEC(game, word(game, self)) == 0u)
        result = func_0886B120(game, word(game, self)) != 0u ? 1u : 0u;
    return result;
}

// Terminates the text buffer and replaces its line breaks by zeros.
GT_FUNCTION(0x088759BCu, func_088759BC, Void, (Game &game, u32 self)) {
    const u32 buffer = word(game, self + 8u);
    if (buffer == 0u) return;
    put8(game, buffer + word(game, self + 4u), 0u);
    const u32 end = buffer + word(game, self + 4u);
    for (u32 at = buffer; at != end; ++at) {
        const s32 letter = s8_at(game, at);
        if (letter == 10 || letter == 13) put8(game, at, 0u);
    }
}

// 0x08875A18: a0 = the owner, a1 = an input, a2 = an output; a three-word result is copied through 0x0886AFA8; the
// temporary is released through the header word.
GT_FUNCTION(0x08875A18u, func_08875A18, Void, (Game &game, u32 self, u32 input, u32 output)) {
    Frame frame(game, 0x50u);
    const u32 slot = frame.at(4u);
    const u32 record = frame.at(0x14u);
    func_08AB85F0(game, slot, input);
    func_088755E4(game, self, record, slot, 4u);
    if (static_cast<s32>(word(game, frame.at(0xCu))) >= 3) {
        func_0886AFA8(game, word(game, self));
        func_0887C914(game);
    }
    const u32 header = word(game, slot);
    const u32 block = header - 0xCu;
    if (block != 0x08D75298u) {
        const s32 r = static_cast<s32>(func_08B60804(game, header - 4u, 0xFFFFFFFFu));
        if (r <= 0) (void)func_08B93554(game, block);
    }
}

// 0x08875CD0 (a0 = the owner): 0x08B796C4(owner)'s word at +4 is formatted into a 0x400-byte buffer with 0x08B78180,
// its length comes from 0x08B35F60 and, while the cursor stays inside the buffer, the trailing bytes below 0x21 are
// zeroed walking back from the end; 0x08875AD8(owner, buffer) then gets it (v0 = its answer).
GT_FUNCTION(0x08875CD0u, func_08875CD0, Word, (Game &game, u32 owner)) {
    Frame frame(game, 0x410u);
    const u32 source = func_08B796C4(game);
    const u32 base = frame.at(0u);
    func_08B78180(game, base, 0x400u, word(game, source + 0x4u));
    const u32 length = gt_libc_strlen(game, base);
    u32 cursor = base + length;
    if (s8_at(game, cursor) < 0x21) {
        while (base < cursor) {
            put8(game, cursor, 0u);
            cursor -= 1u;
            if (!(s8_at(game, cursor) < 0x21)) break;
        }
    }
    return func_08875AD8(game, owner, base);
}

// 0x08875D60 (a0 = object): v0 = 0x08875AD8(a0); when the object at +4 exists its virtual at +8 (a0 = it) runs.
GT_FUNCTION(0x08875D60u, func_08875D60, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    const u32 answer = func_08875AD8(game, self, a1);
    const u32 object = word(game, self + 4u);
    if (object != 0u) call_pointer(game, word(game, word(game, object) + 8u), {object});
    return answer;
}

// 0x088763E8 (self = a0): clears self +0..+0x28, then five times allocates a 0x38-byte object (links at +0xC/+0x10 =
// 0x08D752A4, flag bit 16 of +0x24 cleared, +0x30 = 0x08D752A4 and 0x08CBFCF8 as its final vtable) and a 0x10-byte counter
// for it, moves both into self + 4 + 8 * i and releases what was there (the words at +4 and +8 count down, a count reaching
// one runs the object's virtual slots 0x8 and 0xC). v0 = 5.
GT_FUNCTION(0x088763E8u, func_088763E8, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x40u);
    put(game, self, 0u);
    for (u32 i = 0u; i < 5u; ++i) {
        put(game, self + 4u + i * 8u, 0u);
        put(game, self + 8u + i * 8u, 0u);
    }
    u32 slot = self + 4u;
    for (u32 step = 0u; step != 5u; ++step, slot += 8u) {
        const u32 object = static_cast<u32>(func_08B62344(game, 0x38u));
        put(game, object, 0x08CBFD38u);
        put(game, object + 4u, 0u);
        put(game, object + 8u, 0u);
        put(game, object + 0xCu, 0x08D752A4u);
        put(game, object + 0x10u, 0x08D752A4u);
        put(game, object + 0x14u, 0u);
        put(game, object + 0x18u, 0u);
        put(game, object + 0x1Cu, 0u);
        put(game, object + 0x20u, 0u);
        put8(game, object + 0x24u, 0u);
        put8(game, object + 0x25u, 0u);
        put(game, object + 0x24u, word(game, object + 0x24u) & ~0x10000u);
        put(game, object, 0x08CBFCF8u);
        put(game, object + 0x30u, 0x08D752A4u);
        put(game, frame.at(0u), object);
        const u32 counter = static_cast<u32>(func_08B62344(game, 0x10u));
        put(game, counter, 0x08CBFD78u);
        put(game, counter + 4u, 1u);
        put(game, counter + 8u, 1u);
        put(game, counter + 0xCu, object);
        put(game, frame.at(4u), counter);
        func_08B8E380(game, frame.at(4u), object, object);
        const u32 held = word(game, slot + 4u);
        const u32 kept = word(game, frame.at(0u));
        const u32 here = word(game, slot);
        const u32 fresh = word(game, frame.at(4u));
        put(game, frame.at(0u), here);
        put(game, slot, kept);
        put(game, slot + 4u, fresh);
        put(game, frame.at(4u), held);
        if (held != 0u) {
            const u32 old = word(game, held + 4u);
            put(game, held + 4u, old - 1u);
            if (old == 1u) {
                call_pointer(game, word(game, word(game, held) + 8u), {held});
                const u32 old2 = word(game, held + 8u);
                put(game, held + 8u, old2 - 1u);
                if (old2 == 1u) call_pointer(game, word(game, word(game, held) + 0xCu), {held});
            }
        }
    }
    return 5u;
}

GT_FUNCTION(0x088765D4u, func_088765D4, Word, (Game &game, u32 self, u32 a1)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, a1);
        put(game, self + 4u, 0u);
        put(game, self + 8u, 0u);
        func_08AD07B8(game, self + 0x10u);
        func_08AD04AC(game, self + 0x3E0u);
        func_0887BE64(game, self + 0x814u);
    }
    return func_088763E8(game, self + 0x82Cu);
}

// 0x08876850 (a0 = owner object whose slot table sits at +0x82C, a1 = text): splits the text at its last ':' and '%', and
// when the head is the marker string at 0x08CA0010 builds the two label buffers and fills the current slot's entry with them.
// v0 = 1 on the filled path, 0 when the slot table is full, the entry is flagged, or the head is another string.
GT_FUNCTION(0x08876850u, func_08876850, Word, (Game &game, u32 self, u32 text)) {
    Frame frame(game, 0x230u);
    const u32 state = self + 0x82Cu;
    const u32 index = word(game, state);
    if (index == 5u) {
        return 0u;
    }
    const u32 object = word(game, state + index * 8u + 4u);
    if (((u16_at(game, (object + 0x26u))) & 1u) != 0u) {
        return 0u;
    }
    const u32 head = frame.at(0x00u);
    const u32 tail = frame.at(0x20u);
    const u32 middle = frame.at(0x40u);
    put8(game, middle, 0u);
    put8(game, tail, 0u);
    put8(game, head, 0u);
    u32 middle_len = 0u;
    u32 after_colon = 0u;
    u32 length = 0u;
    s32 colon = -1;
    s32 percent = -1;
    u32 start = 0u;
    s8 c = static_cast<s8>(static_cast<u8>(u8_at(game, text)));
    if (c != 0) {
        colon = -1;
        percent = -1;
        length = 0u;
        for (;;) {
            if (c == 0x3A) {
                colon = static_cast<s32>(length);
            } else if (c == 0x25) {
                percent = static_cast<s32>(length);
            }
            length += 1u;
            c = static_cast<s8>(static_cast<u8>(u8_at(game, (text + length))));
            if (c == 0) break;
        }
        if (colon >= 0) {
            gt_libc_memcpy(game, head, text, static_cast<u32>(colon));
            after_colon = static_cast<u32>(colon) + 1u;
            put8(game, head + static_cast<u32>(colon), 0u);
            start = after_colon;
        }
        middle_len = length - start;
        if (percent >= 0) {
            const u32 tail_len = length - static_cast<u32>(percent) - 1u;
            gt_libc_memcpy(game, tail, text + static_cast<u32>(percent) + 1u, tail_len);
            put8(game, tail + tail_len, 0u);
            middle_len = static_cast<u32>(percent) - start;
        }
    }
    gt_libc_memcpy(game, middle, text + after_colon, middle_len);
    put8(game, middle + middle_len, 0u);
    u32 second = 0u;
    u32 label = text; // s2: the whole text, unless the head is the one 0x08CA0010 names
    if (gt_libc_strcmp(game, head, 0x08CA0010u) == 0u) {
        const u32 first_buffer = frame.at(0x100u);
        gt_libc_sprintf(game, first_buffer, 0x08CA0018u, middle);
        label = first_buffer;
        if (func_0886AF64(game, word(game, self)) != 0u) {
            const u32 second_buffer = frame.at(0x180u);
            gt_libc_sprintf(game, second_buffer, 0x08CA002Cu, middle);
            second = second_buffer;
        }
    }
    const u32 slot_index = word(game, state);
    const u32 entry = state + slot_index * 8u;
    const u32 first_target = word(game, entry + 4u);  // the entry is read again after each call
    put(game, first_target + 0x24u, word(game, first_target + 0x24u) | 0x10000u);
    const u32 owner = word(game, self);
    const u32 second_target = word(game, entry + 4u);
    put(game, second_target + 0x08u, func_0886B0A4(game, owner));
    const u32 owner_again = word(game, self);
    const u32 third_target = word(game, entry + 4u);
    put(game, third_target + 0x04u, func_0886B0C8(game, owner_again));
    const u32 target = word(game, entry + 4u);
    if (second != 0u) {
        put8(game, target + 0x24u, 2u);
        const u32 second_len = gt_libc_strlen(game, second);
        func_08B945C4(game, target + 0x0Cu, second, second_len);
        const u32 label_len = gt_libc_strlen(game, label);
        func_08B945C4(game, target + 0x10u, label, label_len);
    } else {
        put8(game, target + 0x24u, 1u);
        const u32 label_len = gt_libc_strlen(game, label);
        func_08B945C4(game, target + 0x0Cu, label, label_len);
    }
    put(game, word(game, entry + 4u) + 0x34u, word(game, self + 4u));
    const u32 text_len = gt_libc_strlen(game, label);
    func_08B945C4(game, word(game, entry + 4u) + 0x30u, label, text_len);
    const u32 slash = func_08B99550(game, word(game, entry + 4u) + 0x30u, 0x2Fu, 0xFFFFFFFFu);
    if (slash != 0xFFFFFFFFu) func_08B99E48(game, word(game, entry + 4u) + 0x30u, slash + 1u, 0u);
    func_08B9A258(game, entry + 4u);
    func_0886BC38(game, word(game, self));
    func_0886BC14(game, word(game, self));
    return 1u;
}

// func_08A8DB8C with other constants:
GT_FUNCTION(0x08876B74u, func_08876B74, Void, (Game &game, u32 a0, u32 a1)) {
    func_088762F8(game, a0, a1, 0x1u);
}

// func_08B52550 with other constants:
GT_FUNCTION(0x08876B7Cu, func_08876B7C, Void, (Game &game, u32 a0, u32 a1)) {
    func_088762F8(game, a0, a1, 0u);
}

GT_FUNCTION(0x08876B84u, func_08876B84, Word, (Game &game, u32 self)) {
    return func_0886B1A0(game, word(game, self + 0x00000000u));
}

// Looks up the object for the key at a0 and passes it on.
GT_FUNCTION(0x08876B8Cu, func_08876B8C, Word, (Game &game, u32 a0)) {
    u32 object = 0u;
    {
        const Frame frame(game, 0x10u);
        object = func_0886AFA8(game, word(game, a0));
    }
    return func_0887CFC0(game, object);
}

GT_FUNCTION(0x08877724u, func_08877724, Void, (Game &game, u32 factory, u32 a1)) {
    Frame frame(game, 0x30u);
    const u32 first_slot = frame.at(4u);
    func_08AB85F0(game, first_slot, a1);
    const u32 first_key = func_08AB856C(game, first_slot);
    const u32 attached = func_088755B4(game, factory, first_key);
    const u32 second_key = func_08AB856C(game, first_slot);
    const u32 found = func_088757B0(game, factory, 0x08CA0074u);
    if (found != 0u) func_08873260(game, found, attached, second_key);
    const u32 holder = word(game, first_slot);
    const u32 block = holder - 0xCu;
    if (block != 0x08D75298u) {
        const u32 status = func_08B60804(game, holder - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(status) <= 0) func_08B93554(game, block);
    }
}

// func_088778A4 on its own (the asm differs from the shared key_lookup above): the 0x088755B4 result is kept in s2 by the
// delay slot of the second 0x08AB856C call and is the found-path's a1; the release uses holder - 4 (the beq's delay slot),
// the sentinel path leaves v0 = 0x08D75298 and v1 = holder, and the release calls' v0/v1 are the callees'.
GT_FUNCTION(0x088778A4u, func_088778A4, Void, (Game &game, u32 factory, u32 a1)) {
    Frame frame(game, 0x30u);
    const u32 first_slot = frame.at(4u);
    func_08AB85F0(game, first_slot, a1);
    const u32 first_key = func_08AB856C(game, first_slot);
    const u32 stored = func_088755B4(game, factory, first_key);
    const u32 second_key = func_08AB856C(game, first_slot);
    const u32 found = func_088757B0(game, factory, 0x08CA0074u);
    if (found != 0u) func_08873194(game, found, stored, second_key);
    const u32 holder = word(game, first_slot);
    const u32 block = holder - 0xCu;
    if (block != 0x08D75298u) {
        const u32 status = func_08B60804(game, holder - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(status) <= 0) func_08B93554(game, block);
    }
}

// 0x08877CCC (a0 = an object): builds a value on the frame (0x08AB85F0 / 0x08AB856C), hands it to 0x08875584, hands the answer of 0x08875584
// and the one of 0x0886AFA8 to 0x0887CB3C, then, unless the frame's first word minus 0xC is the sentinel 0x08D75298,
// 0x08B60804 decides whether 0x08B93554 runs; v0 is the sentinel when the check is skipped.
GT_FUNCTION(0x08877CCCu, func_08877CCC, Void, (Game &game, u32 self, u32 entry_a1)) {
    Frame frame(game, 0x30u);
    const u32 scratch = frame.at(4);
    func_08AB85F0(game, scratch, entry_a1);
    const u32 built = func_08AB856C(game, scratch);
    const u32 registered = func_08875584(game, self, built);
    const u32 answer = func_0886AFA8(game, word(game, self));
    func_0887CB3C(game, answer + 4u, registered);
    const u32 node = word(game, scratch) - 0xCu;
    if (node == 0x08D75298u) {
        return;
    }
    const s32 order = static_cast<s32>(func_08B60804(game, word(game, scratch) - 4u, 0xFFFFFFFFu));
    if (order <= 0) func_08B93554(game, node);
}

} // namespace gt::game
