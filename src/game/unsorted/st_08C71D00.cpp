// Structured rewrites of functions from 08C71D00 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C71D00 {

using namespace gt::game::structured;

// Stream insertion of the value a1 into the stream a0 through the facet at ios+0x80 (virtual +0x24), inside a sentry. Returns the stream.
void func_08C71D00(Runtime &rt, AllegrexContext &ctx) {
    const u32 stream = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    const Saved callers(rt, ctx, frame, {{16u, 0x30u}, {17u, 0x34u}, {18u, 0x38u}, {19u, 0x3Cu}, {20u, 0x40u},
                                          {21u, 0x44u}, {31u, 0x48u}});
    const u32 sentry = frame.at(0x10u);
    call(rt, ctx, 0x08C70314u, {sentry, stream});
    if (u8_at(rt, sentry) != 0u) {
        const u32 ios = stream + word(rt, word(rt, stream) - 0xCu);
        const u32 facet = word(rt, ios + 0x80u);
        if (facet == 0u) {
            // no facet: 0x08B5A9FC raises and 0x08B62198 catches; the badbit at +0x14 is set, then 0x08B62260 ends the
            // catch when bit 0 of the word at +0x10 is clear, else the exception is rethrown.
            call(rt, ctx, 0x08B5A9FCu);
            call(rt, ctx, 0x08B62198u);
            const u32 state_object = stream + word(rt, word(rt, stream) - 0xCu);
            const u32 bad = word(rt, state_object + 0x14u) | 1u;
            const bool already_bad = (word(rt, state_object + 0x10u) & 1u) != 0u;
            put(rt, state_object + 0x14u, bad);
            if (!already_bad) {
                call(rt, ctx, 0x08B62260u);
            } else {
                call(rt, ctx, 0x08B6250Cu);
                // The handler code that follows has no way out: it repeats until one of the calls unwinds.
                for (;;) {
                    if (call(rt, ctx, 0x08B62318u) == 0u) {
                        const u32 base = word(rt, frame.at(0x14u));
                        const u32 head = base + word(rt, word(rt, base) - 0xCu);
                        const u32 slot_object = word(rt, head + 0x78u);
                        if (slot_object != 0u && call_virtual(rt, ctx, slot_object, 0x18u, {slot_object}) == 0xFFFFFFFFu) {
                            const u32 current = word(rt, frame.at(0x14u));
                            const u32 failed = current + word(rt, word(rt, current) - 0xCu);
                            call(rt, ctx, 0x08C54CFCu, {failed, word(rt, failed + 0x14u) | 1u});
                        }
                    }
                    call(rt, ctx, 0x08B75710u, {ios});
                    call(rt, ctx, 0x08B6250Cu);
                }
            }
        } else {
            const u32 position = word(rt, ios + 0x78u);
            if (u8_at(rt, ios + 0x75u) == 0u) {
                put8(rt, ios + 0x74u, call(rt, ctx, 0x08C5477Cu, {ios, 0x20u}));
                put8(rt, ios + 0x75u, 1u);
            }
            const u32 selector = static_cast<u32>(s8_at(rt, ios + 0x74u));
            const u32 scratch = frame.at(0x08u);
            put8(rt, scratch + 4u, position < 1u ? 1u : 0u);
            put(rt, scratch, position);
            const u32 answer = call_virtual(rt, ctx, facet, 0x24u, {facet, scratch, ios, selector, value});
            const u32 flag = given_high(ctx);
            put(rt, frame.at(0x0u), answer);
            put(rt, frame.at(0x20u), answer);
            put(rt, frame.at(0x24u), flag);
            put8(rt, frame.at(4u), flag & 0xFFu);
            if ((flag & 0xFFu) != 0u) {
                const u32 state_object = stream + word(rt, word(rt, stream) - 0xCu);
                call(rt, ctx, 0x08C54CFCu, {state_object, word(rt, state_object + 0x14u) | 1u});
            }
        }
    }
    const u32 handle = word(rt, frame.at(0x14u));
    const u32 head = handle + word(rt, word(rt, handle) - 0xCu);
    if ((word(rt, head + 0xCu) & 0x2000u) != 0u && call(rt, ctx, 0x08B62318u) == 0u) {
        const u32 slot_object = word(rt, head + 0x78u);
        if (slot_object == 0u || call_virtual(rt, ctx, slot_object, 0x18u, {slot_object}) == 0xFFFFFFFFu) {
            const u32 base = word(rt, frame.at(0x14u));
            const u32 state_object = base + word(rt, word(rt, base) - 0xCu);
            call(rt, ctx, 0x08C54CFCu, {state_object, word(rt, state_object + 0x14u) | 1u});
        }
    }
    give(ctx, stream);
}

// a0 = string object (data pointer at +0), a1 = position, a2 = count, a3 = helper argument: returns 0 when
// 0x3FFFFFFC - (length - position) is not below count, else calls the length-error helper 0x08B5ADDC(a3) (v0 = a3).
void func_08C73EFC(Runtime &rt, AllegrexContext &ctx) {
    const u32 data = word(rt, argument(ctx, 0));
    const u32 length = word(rt, data - 0xCu);
    const u32 remaining = length - argument(ctx, 1);
    const bool too_long = 0x3FFFFFFCu - remaining < argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    Saved(rt, ctx, frame, {{31u, 0x0u}});
    give(ctx, 0u);
    if (too_long) {
        give(ctx, 1u);
        call(rt, ctx, 0x08B5ADDCu, {argument(ctx, 3)});
        call(rt, ctx, 0x08C73F3Cu);  // no epilogue: falls into the next function
    }
}

// Compares a substring of the string a0 points to (offset a1, at most a2 bytes) with one of the string a3 points to
// (offset t0, at most t1 bytes): memcmp (0x08B36170) of the common part, else the difference of the two lengths.
// An offset past the end calls 0x08B5AEDC with the text at 0x08CB5830.
void func_08C74068(Runtime &rt, AllegrexContext &ctx) {
    const u32 left_offset = argument(ctx, 1);
    const u32 left_limit = argument(ctx, 2);
    const u32 right_offset = argument(ctx, 4);
    const u32 right_limit = argument(ctx, 5);
    const u32 left = word(rt, argument(ctx, 0));
    GuestFrame frame(ctx, 0x20u);
    Saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    put(rt, frame.at(0x0u), left_limit);
    put(rt, frame.at(0x4u), right_limit);
    const u32 left_length = word(rt, left - 0xCu);
    if (left_length < left_offset) {
        give(ctx, 1u);
        call(rt, ctx, 0x08B5AEDCu, {0x08CB5830u});
        call(rt, ctx, 0x08C74110u);  // no epilogue: falls into the next function
        return;
    }
    const u32 right = word(rt, argument(ctx, 3));
    const u32 right_length = word(rt, right - 0xCu);
    if (right_length < right_offset) {
        give(ctx, 1u);
        call(rt, ctx, 0x08B5AEDCu, {0x08CB5830u});
        call(rt, ctx, 0x08C74110u);  // no epilogue: falls into the next function
        return;
    }
    const u32 left_room = left_length - left_offset;
    const u32 right_room = right_length - right_offset;
    const u32 left_count = left_limit < left_room ? left_limit : left_room;
    const u32 right_count = right_limit < right_room ? right_limit : right_room;
    put(rt, frame.at(0x0u), left_count);
    put(rt, frame.at(0x4u), right_count);
    const u32 common = right_count < left_count ? right_count : left_count;
    const u32 order = call(rt, ctx, 0x08B36170u, {left + left_offset, right + right_offset, common});
    give(ctx, order != 0u ? order : left_count - right_count);
}

// String member (a0 = string, a1 = pointer to the string data, a2 = position, a3 = count): cuts count to what the
// string has past position and tail-calls 0x08C74DD8(a0, data + position, min(count, rest), count); a position past
// the length throws (0x08B5AEDC with the text at 0x08CB58A0).
void func_08C74F24(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 data = word(rt, argument(ctx, 1));
    const u32 position = argument(ctx, 2);
    const u32 count = argument(ctx, 3);
    GuestFrame frame(ctx, 0x10u);
    Saved(rt, ctx, frame, {{31u, 0x0u}});
    const u32 length = word(rt, data - 0xCu);
    if (length < position) {
        give(ctx, 1u);
        call(rt, ctx, 0x08B5AEDCu, {0x08CB58A0u});
        call(rt, ctx, 0x08C74F6Cu);  // no epilogue: falls into the next function
        return;
    }
    const u32 rest = length - position;
    const u32 taken = count < rest ? count : rest;
    give(ctx, count < rest ? 1u : 0u);
    tail_call(ctx, 0x08C74DD8u, {string, data + position, taken, count});
}

// String member (a0 = string, a1 = position, a2 = count, a3 unused, t0 = a signed byte): cuts count to what the string has
// past position and tail-calls 0x08C74FAC(a0, position, min(count, rest), a3, (s32)(s8)t0); a position past the length throws.
void func_08C75080(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 unused = argument(ctx, 3);
    const u32 filler = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 4))));
    GuestFrame frame(ctx, 0x10u);
    const u32 length = word(rt, word(rt, string) - 0xCu);
    if (length < position) {
        give(ctx, 1u);  // the failed `length < position` test
        call(rt, ctx, 0x08B5AEDCu, {0x08CB58D8u});
        call(rt, ctx, 0x08C750C0u);  // no epilogue: falls into the next function
        return;
    }
    const u32 rest = length - position;
    const u32 taken = count < rest ? count : rest;
    give(ctx, count < rest ? 1u : 0u);  // the failed `count < rest` test
    tail_call(ctx, 0x08C74FACu, {string, position, taken, unused, filler});
}

// Appends count (a3) characters from position a2 of the string a1 onto the string a0: a position past the other length throws
// 0x08B5AEDC; the count is cut to what is left; zero returns the string; a shared or too-small buffer grows through
// 0x08C75840 (the other's data is read again after it); then a byte or guest::memcpy, the length, flag and terminator.
void func_08C75C94(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 other = argument(ctx, 1);
    const u32 position = argument(ctx, 2);
    const u32 count = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {31u, 0x14u}});
    u32 source = word(rt, other);
    const u32 other_length = word(rt, source - 0xCu);
    if (other_length < position) {
        give(ctx, 1u);
        call(rt, ctx, 0x08B5AEDCu, {0x08CB591Cu});
        call(rt, ctx, 0x08C75D90u);  // no epilogue: falls into the next function
        return;
    }
    const u32 rest = other_length - position;
    const u32 copied = count < rest ? count : rest;
    if (copied == 0u) {
        give(ctx, string);
        return;
    }
    u32 data = word(rt, string);
    const u32 length = word(rt, data - 0xCu);
    const u32 new_length = copied + length;
    bool grow = word(rt, data - 8u) < new_length;
    if (!grow) grow = signed_of(word(rt, data - 4u)) > 0;
    if (grow) {
        call(rt, ctx, 0x08C75840u, {string, new_length});
        source = word(rt, other);
        data = word(rt, string);
    }
    u32 start = data + word(rt, data - 0xCu);
    if (copied == 1u) {
        put8(rt, start, u8_at(rt, source + position));
    } else {
        call(rt, ctx, 0x08B79A88u, {start, source + position, copied});
    }
    data = word(rt, string);
    start = data + new_length;
    put(rt, data - 4u, 0u);
    put(rt, data - 0xCu, new_length);
    put8(rt, start, u8_at(rt, 0x08CDBE28u));
    give(ctx, string);
}

} // namespace st_08C71D00
} // namespace gt::game

GT_DECOMP(0x08C71D00u, gt::game::st_08C71D00::func_08C71D00, gt::ReturnKind::Word);
GT_DECOMP(0x08C73EFCu, gt::game::st_08C71D00::func_08C73EFC, gt::ReturnKind::Word);
GT_DECOMP(0x08C74068u, gt::game::st_08C71D00::func_08C74068, gt::ReturnKind::Word);
GT_DECOMP(0x08C74F24u, gt::game::st_08C71D00::func_08C74F24, gt::ReturnKind::Word);
GT_DECOMP(0x08C75080u, gt::game::st_08C71D00::func_08C75080, gt::ReturnKind::Word);
GT_DECOMP(0x08C75C94u, gt::game::st_08C71D00::func_08C75C94, gt::ReturnKind::Word);
