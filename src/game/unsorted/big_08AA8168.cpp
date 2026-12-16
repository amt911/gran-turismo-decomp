// New batch 315 (main session): HAnyData helpers the recompiler emitted that no src/ file defines or
// registers. Written by hand from `tools/disasm` (Ghidra's pseudo-C used only as a reading aid), as
// structured C. Verified by the synthetic gate through config/synth_corpus/08AA8168.txt (hand-built object graphs) and fuzzed against the original.
//
// 0x08AA8168 is drafted below. 0x08C6AC7C (2976 bytes, 744 instructions) is NOT drafted: it is the
// library's number-token reader over its two character streams (a1/a2 each point to a {stream object,
// cached char} pair whose object has a virtual get in slot 0x24 and advance in 0x28; a3 is the number
// object, +0xC its format flags, +0x6C->0xC the per-type table; t0 points at the status word and t1 at
// the u16 result), and its control flow is one large state machine that carries s0-s7/fp and eight
// stack words across ~25 blocks. Transcribing it without being able to run the gate here would have
// meant guessing register lifetimes, so it is left for a session that can iterate against the asm.
//
// Both belong to GT's Adhoc value library (`HAnyData`): 0x08AA8168 parses a text token into the value
// array the caller holds, and 0x08C6AC7C reads a number token out of the library's character streams.
// The std::string patterns are libstdc++'s copy-on-write string inlined (grow through 0x08B864EC,
// release through 0x08B60804 / 0x08B8542C guarded by the shared empty rep 0x08D74FD0), so they go
// through small local helpers (the rep is released inline, as the original does, so sp is the original's).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08AA8168 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u8 = std::uint8_t;

// A guest call; afterwards v0 holds its result (the batch files' convention).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A call through a vtable slot: the function word is loaded into v0 before the `jalr`, so a callee
// that never writes v0 answers its own address, as the original caller sees it (hot_common.hpp).
// `a1` is carried out of the callee too: the original sets it for the first slot call and nothing sets
// it again before the second one, so the second callee reads what the first left there.
u32 call_slot(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 function = word(rt, word(rt, object) + offset);
    ctx.gpr[2] = function;
    const GuestResult result = call_guest(rt, ctx, function, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    ctx.gpr[5] = result.a1;
    return result.v0;
}
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }

// The text scanner's separators, as the compiler inlined them: '\f', ' ', '\n', '\r', '\t', '\v'.
bool is_blank(s32 c) { return c == 0x0C || c == 0x20 || c == 0x0A || c == 0x0D || c == 0x09 || c == 0x0B; }
bool is_digit(s32 c) { return static_cast<u32>(c - 0x30) < 10u; }

// One character read (`lb`) and the blanks after it skipped. The original advances the cursor in the
// delay slots of its branch, so the character and every blank it reads are consumed; the helper is
// the same in all six places. The cursor is left past the returned character.
// The blank tests of some copies leave a boolean in $a1 (the `sltiu a1` chains): `a1_mode` 1 = the copy tests with $a1 only in
// its loop (a1 = 0 once a non-blank ends it), 2 = from its first test on, 0 = it never touches $a1.
s32 read_after_blanks(Runtime &rt, AllegrexContext &ctx, u32 &cursor, int a1_mode = 0) {
    s32 c = signed_byte(rt, cursor);
    if (c == 0) return 0;
    cursor += 1u;
    if (a1_mode == 2) ctx.gpr[5] = 0u;
    while (is_blank(c)) {
        c = signed_byte(rt, cursor);
        cursor += 1u;
        if (a1_mode != 0) ctx.gpr[5] = 0u;
    }
    return c;
}

// ---------------------------------------------------------------------------------------------------
// 0x08AA8168 (a0 = the result holder, a1 = &text, a2 = &counts object, a3 = the type table object):
// parse one text token of the Adhoc value format into the value array at *a0. v0 = a0.
//
// The format, from the asm: blanks separate tokens; a token is either one of the type letters
// "bBsSiIlLfFdD" (optionally prefixed with 'u'/'U'), which parses one value, or 'u'/'U' followed by a
// byte width and an optional '*'-repeat count ("u4", "u4*", "u4*3"), which appends values of that
// width. '*' after a type letter repeats the value until the counter reaches the limit ("i*") or a
// decimal count follows ("i*3"). Any other character is skipped.
//
// The counter is the word at sp+0x10: the callees (0x08AA6E38 parses one value, 0x08AA6CBC reads one
// byte width into a value) take its address and advance it; the limit is the sum of the two counts
// the counts object's vtable answers through slots 0xDC and 0xD8. The Adhoc array at *a0 keeps its
// element vector at +0x14 (start +0x18, finish +0x1C, as 0x08B8A03C's insert takes it).
constexpr u32 kMakeHolder = 0x08A98A70u;       // make_instance(out): a new holder object in *out
constexpr u32 kThrowObject = 0x08A5BB7Cu;      // the library's throw/check helper, with the message
constexpr u32 kMessageObject = 0x08CB2F34u;    // "HObject"
constexpr u32 kMessageArray = 0x08CB2F98u;     // "HArray"
constexpr u32 kStrchr = 0x08B7BA50u;
constexpr u32 kTypeCharacters = 0x08CB2FFCu;   // "bBsSiIlLfFdD"
constexpr u32 kParseOne = 0x08AA6E38u;         // (unsigned flag, type letter, &counter, holder)
constexpr u32 kReadWidth = 0x08AA6CBCu;        // (&value, byte order flag, &counter, limit, width)
constexpr u32 kStringReserve = 0x08B864ECu;    // std::string::_M_mutate/reserve(&data, size)
constexpr u32 kAtoi = 0x08B77BFCu;
constexpr u32 kExchangeAndAdd = 0x08B60804u;   // __exchange_and_add(int *, int)
constexpr u32 kStringRepDestroy = 0x08B8542Cu; // std::string::_Rep::_M_destroy(rep *, const allocator &)
constexpr u32 kVectorInsert = 0x08B8A03Cu;     // std::vector::_M_insert_aux(start, finish, value)
constexpr u32 kValueCopy = 0x08A76ABCu;        // a value's copy constructor
constexpr u32 kValueDestroy = 0x08A5B9ECu;     // a value's destructor
constexpr u32 kEmptyStringData = 0x08D74FDCu;  // the shared empty rep's characters (0x08D74FD0 + 0xC)

// push_back(c) on the std::string whose data pointer is at `text_slot`: grow when the rep's capacity
// is short or the rep is shared, store the character and the terminator, reset the share count.
void push_character(Runtime &rt, AllegrexContext &ctx, u32 text_slot, s32 character) {
    const u32 before = word(rt, text_slot);
    ctx.gpr[6] = before - 0xCu;  // addiu a2,a0,-0xC (0x08AA8484)
    const u32 length = word(rt, before - 0xCu);
    const u32 wanted = length + 1u;
    if (word(rt, before - 8u) < wanted || static_cast<s32>(word(rt, before - 4u)) > 0) {
        call(rt, ctx, kStringReserve, {text_slot, wanted});
    }
    const u32 chars = word(rt, text_slot);
    rt.memory().store8(chars + word(rt, chars - 0xCu), static_cast<u8>(character));
    put(rt, chars - 4u, 0u);
    put(rt, chars - 0xCu, wanted);
    rt.memory().store8(chars + wanted, 0u);
}

// The accumulated digit string is converted with atoi and its rep released (the shared empty rep is
// never counted, so `string_release` is a no-op after a parse that never grew it).
u32 take_number(Runtime &rt, AllegrexContext &ctx, u32 text_slot) {
    ctx.gpr[4] = word(rt, text_slot);  // lw a0,0x14(sp) in the delay slot of the jal (0x08AA859C)
    const u32 number = call(rt, ctx, kAtoi, {word(rt, text_slot)});
    // The string's rep is released inline (0x08AA85A4..0x08AA85C8): not through the shared helper, whose own frame
    // would move sp. The allocator argument is sp+2 here (a stack address the callee never reads through).
    const u32 data = word(rt, text_slot);
    const u32 rep = data - 0xCu;
    if (rep != kEmptyStringData - 0xCu) {
        if (static_cast<s32>(call(rt, ctx, kExchangeAndAdd, {data - 4u, 0xFFFFFFFFu})) <= 0)
            call(rt, ctx, kStringRepDestroy, {rep, ctx.gpr[29] + 2u});
    }
    ctx.gpr[2] = number;  // fp holds the atoi result; v0 is not read again before the next call sets it
    return number;
}

// The digits that start with `first` (already consumed) go into the string `text_slot`; returns the
// character that ended the run (0 at the end of the text).
// `a1_after_first`: the copy of the 'u'<width> path loads the character after the first digit into $a1 (0x08AA86F8), whose
// boolean chain leaves 0 there; the other copies leave $a1 alone.
s32 read_digits(Runtime &rt, AllegrexContext &ctx, u32 &cursor, u32 text_slot, s32 first, bool a1_after_first = false) {
    put(rt, text_slot, kEmptyStringData);
    s32 c = first;
    bool first_pass = true;
    for (;;) {
        push_character(rt, ctx, text_slot, c);
        c = signed_byte(rt, cursor);
        if (first_pass && a1_after_first) ctx.gpr[5] = 0u;
        first_pass = false;
        if (c == 0) return 0;
        cursor += 1u;
        while (is_blank(c)) c = signed_byte(rt, cursor), cursor += 1u;
        if (c == 0 || !is_digit(c)) return c;
    }
}

// One value of `type` from the text into *out; the counter at `counter_address` advances.
void parse_one(Runtime &rt, AllegrexContext &ctx, u32 flag, s32 type, u32 counter_address, u32 out) {
    call(rt, ctx, kParseOne, {flag != 0u ? 1u : 0u, static_cast<u32>(type), counter_address, out});
}
void parse_until_limit(Runtime &rt, AllegrexContext &ctx, u32 flag, s32 type, u32 counter_address, u32 limit,
                       u32 out) {
    do {
        parse_one(rt, ctx, flag, type, counter_address, out);
    } while (word(rt, counter_address) < limit);
}

// One more value of `width` bytes: built in the guest-stack slot `element` (0x08AA6CBC fills it),
// copied onto the holder's element vector, then destroyed. `little_endian` is the a1 the callee reads
// (1 = reverse the bytes, the 'u' form).
void append_value(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 counter_address, u32 limit, u32 element,
                  u32 little_endian, u32 width) {
    const u32 array = word(rt, holder);
    if (array == 0u) call(rt, ctx, kThrowObject, {kMessageArray});
    call(rt, ctx, kReadWidth, {element, little_endian, counter_address, limit, width});
    const u32 element_vector = array + 0x14u;
    const u32 start = word(rt, element_vector + 4u);
    if (start == word(rt, element_vector + 8u)) {
        call(rt, ctx, kVectorInsert, {element_vector, word(rt, array + 0x18u), element});
    } else {
        u32 next = start;
        if (start != 0u) {
            call(rt, ctx, kValueCopy, {start, element});
            next = word(rt, element_vector + 4u);
        }
        put(rt, element_vector + 4u, next + 4u);
    }
    call(rt, ctx, kValueDestroy, {element});
}

void parse_text(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 out) {
    const u32 cursor_slot = ctx.gpr[5];
    const u32 counts_slot = ctx.gpr[6];
    const u32 type_object = ctx.gpr[7];
    const u32 counter_address = frame.at(0x10u);
    const u32 text_slot = frame.at(0x14u);

    // A new value array in *a0; the extra argument registers are the ones the original left there.
    call(rt, ctx, kMakeHolder, {out, cursor_slot, counts_slot, type_object});

    // 0x08AA81AC: the text pointer is read right after the holder call, before the counts' virtual calls.
    u32 cursor = word(rt, cursor_slot);

    // The two counts: the counter starts at the first, the limit is their sum (the second call's
    // result was stored after the first in the original, before the second null check).
    u32 counts = word(rt, counts_slot);
    if (counts == 0u) call(rt, ctx, kThrowObject, {kMessageObject});
    const u32 head = call_slot(rt, ctx, counts, 0xDCu, {counts, 0u});
    put(rt, counter_address, head);
    counts = word(rt, counts_slot);
    if (counts == 0u) call(rt, ctx, kThrowObject, {kMessageObject});
    const u32 tail = call_slot(rt, ctx, counts, 0xD8u, {counts});
    u32 s3 = word(rt, counter_address);  // lw s3,0x10(sp) (0x08AA81F8): read after the second slot call, which may have written it
    const u32 limit = tail + s3;         // s7 = v0 + s3 (0x08AA8200)
    // $s3 holds the counter as last loaded from sp+0x10; the non-token exits compare this stale copy.

    for (;;) {
        s32 c = read_after_blanks(rt, ctx, cursor, 1);
        if (c == 0) return;
        for (;;) {
            // The 'u'/'U' prefix: the flag character, then the letter (or number) after it. Without the
            // prefix the character is the letter itself.
            u32 flag = 0u;
            s32 letter = c;
            if (c == 0x75 || c == 0x55) {
                flag = static_cast<u32>(c);
                letter = read_after_blanks(rt, ctx, cursor);
            }

            ctx.gpr[6] = static_cast<u32>(c);  // $a2 still holds the token's first character (0x08AA8C3C / 0x08AA8CAC)
            if (call(rt, ctx, kStrchr, {kTypeCharacters, static_cast<u32>(letter)}) != 0u) {
                // A type letter. The character after it says whether the value repeats.
                s32 following = read_after_blanks(rt, ctx, cursor, 1);
                u32 next = static_cast<u32>(following);
                if (following != 0x2A) {
                    parse_one(rt, ctx, flag, letter, counter_address, out);
                } else {
                    const s32 first = read_after_blanks(rt, ctx, cursor, 2);
                    if (!is_digit(first)) {
                        parse_until_limit(rt, ctx, flag, letter, counter_address, limit, out);
                        return;
                    }
                    next = static_cast<u32>(read_digits(rt, ctx, cursor, text_slot, first));
                    const u32 count = take_number(rt, ctx, text_slot);
                    if (count != 0u) {
                        u32 done = 0u;
                        do {
                            parse_one(rt, ctx, flag, letter, counter_address, out);
                            done += 1u;
                            s3 = word(rt, counter_address);
                            if (s3 >= limit) return;
                        } while (done < count);
                    }
                }
                s3 = word(rt, counter_address);
                if (s3 >= limit) return;
                if (next == 0u) break;
                c = static_cast<s32>(next);
                continue;
            }

            if (flag == 0u || !is_digit(letter)) {
                // Not a type letter and no 'u' width: the character is skipped and the next token read.
                if (s3 >= limit) return;  // the stale $s3 (0x08AA8C1C), not the counter in memory
                break;
            }

            // 'u'<width>: append values of that byte width (0x08AA6CBC reverses the bytes for 'u').
            const s32 first = read_digits(rt, ctx, cursor, text_slot, letter, true);
            u32 next = static_cast<u32>(first);
            const u32 width = take_number(rt, ctx, text_slot);
            if (width == 0xFFFFFFFFu) {
                s3 = word(rt, counter_address);
                if (s3 >= limit) return;
                break;
            }
            const u32 element = frame.at(0x04u);
            if (next != 0x2Au) {
                append_value(rt, ctx, out, counter_address, limit, element, flag == 0x75u ? 1u : 0u, width);
            } else {
                s32 repeat = signed_byte(rt, cursor);
                if (repeat == 0) {
                    // End of the text right after '*': the original's delay slot XORed the flag once,
                    // so here a1 really is 1 for 'u' (elsewhere it is 0, see below).
                    do {
                        append_value(rt, ctx, out, counter_address, limit, frame.at(0x08u),
                                     flag == 0x75u ? 1u : 0u, width);
                    } while (word(rt, counter_address) < limit);
                    return;
                }
                cursor += 1u;
                while (is_blank(repeat)) repeat = signed_byte(rt, cursor), cursor += 1u;
                if (!is_digit(repeat)) {
                    // The original XORs the flag twice on this path (once in each delay slot), so a1 is
                    // 0 whatever the prefix was: a quirk of the generated code, kept faithfully.
                    do {
                        append_value(rt, ctx, out, counter_address, limit, frame.at(0x08u), 0u, width);
                    } while (word(rt, counter_address) < limit);
                    return;
                }
                next = static_cast<u32>(read_digits(rt, ctx, cursor, text_slot, repeat));
                const u32 count = take_number(rt, ctx, text_slot);
                if (count != 0u) {
                    u32 done = 0u;
                    do {
                        append_value(rt, ctx, out, counter_address, limit, frame.at(0x0Cu),
                                     flag == 0x75u ? 1u : 0u, width);
                        done += 1u;
                        s3 = word(rt, counter_address);
                if (s3 >= limit) return;
                    } while (done < count);
                }
            }
            s3 = word(rt, counter_address);
                if (s3 >= limit) return;
            if (next == 0u) break;
            c = static_cast<s32>(next);
        }
    }
}

void func_08AA8168(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x60u);
    parse_text(rt, ctx, frame, out);
    ctx.gpr[2] = out;
}

} // namespace
} // namespace big_08AA8168
} // namespace gt::game

#define BIG315(address, name, kind) GT_DECOMP(address, gt::game::big_08AA8168::name, gt::ReturnKind::kind)
BIG315(0x08AA8168u, func_08AA8168, Word);
