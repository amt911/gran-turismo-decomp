// Main-session batch 475, draft: one function, written by hand as structured C from `tools.disasm 08C5C4B4`.
//
// 0x08C5C4B4 (495 instructions, frame 0x80 plus a variable-size index array cut below sp): a two-cursor name matcher.
// a1 and a2 are reader cursors the caller owns — {object at +0, cached char at +4}; the object holds a dispatch table
// at +0 (slot 0x24 refills, slot 0x28 consumes), a read pointer at +8 and its end at +0xC, and a cached char of -1
// means "not read yet". a3 is the field the matched entry's index is written to, t0 the array of char pointers holding
// the candidates, t1 how many entries it has, t2 a holder whose +0x6C member the first call (0x08B64C80) turns into the
// locale object, and t3 the flags word whose bit 2 this function raises on a mismatch (the caller's loop stops on it).
//
// The candidates are filtered by their first character — directly, else through the locale's class hook, vtable slot
// +8 — then refined one character at a time against whichever cursor carries a pending character, and the function
// succeeds only when exactly one candidate matches through to its last character; *a3 then receives its index and
// v0/v1 the first cursor's updated pair. The asm's gate runs while exactly one of the two cursors has a pending
// character; both or neither sets bit 2 of the flags word and returns (the "out of step" answer).
//
// The index array sits in the variable-size block the original cuts below its frame (`((count * 4) + 0x1E) & ~0xF`,
// one word per accepted candidate); this draft keeps that block and its stores, because only this function reads it.
// The `jal` delay slots run before the call (`a1 = names[i][0]` for the class hook is loaded there), and `seb` / `lb`
// are signed while a `lbu` read char is zero-extended. Role words in the comments describe access shapes; none is a
// game name.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_475 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kLocaleObject = 0x08B64C80u;  // the locale object of a locale holder's +0x6C member
constexpr u32 kStringLength = 0x08B35F60u;
constexpr u32 kNoChar = 0xFFFFFFFFu;        // the cached-char slot's "not read yet", and the refill's end marker
// The index array's size is `((count * 4) + 0x1E)` with the low four bits cleared (`ins $v0, $zero, 0, 4`).
constexpr u32 kArrayRound = 0xFFFFFFFFu & ~0xFu;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The callee-saved registers the body uses (s0-s7 and fp): the original saves them in its frame and reloads them
// before `jr $ra`, so the caller sees its own values back.
struct SavedAll {
    AllegrexContext &ctx;
    u32 gpr[9];
    explicit SavedAll(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0u; i < 8u; ++i) gpr[i] = c.gpr[16u + i];
        gpr[8] = c.gpr[30];
    }
    ~SavedAll() {
        for (unsigned i = 0u; i < 8u; ++i) ctx.gpr[16u + i] = gpr[i];
        ctx.gpr[30] = gpr[8];
    }
};

// A reader cursor: {0: object (0 = none), 4: cached char (0xFFFFFFFF = not read yet)}.
struct Cursor {
    u32 object;
    u32 cached;
};

// Reads the next character through the object's dispatch table slot 0x24 (or from the read pointer while it is below
// the end) when the cache holds none. A refill that answers -1 drops the object. The original repeats this shape
// seven times; each copy only differs in which register keeps the char, which the caller handles.
u32 refresh(Runtime &rt, AllegrexContext &ctx, Cursor &cursor) {
    u32 character;
    const u32 position = word(rt, cursor.object + 8u);
    if (position < word(rt, cursor.object + 0xCu)) {
        character = rt.memory().load8(position);
    } else {
        character = call_indirect(rt, ctx, word(rt, word(rt, cursor.object) + 0x24u), {cursor.object});
    }
    cursor.cached = character;
    if (character == kNoChar) {
        cursor.object = 0u;
        cursor.cached = kNoChar;
    }
    return character;
}

// Drops the cursor's pending character: advances the read pointer, or runs the object's dispatch table slot 0x28 when
// the pointer has reached the end.
void consume(Runtime &rt, AllegrexContext &ctx, const Cursor &cursor) {
    const u32 position = word(rt, cursor.object + 8u);
    if (position < word(rt, cursor.object + 0xCu)) {
        put(rt, cursor.object + 8u, position + 1u);
    } else {
        call_indirect(rt, ctx, word(rt, word(rt, cursor.object) + 0x28u), {cursor.object});
    }
}

// The two exits: bit 2 of the flags word is the "the cursors are out of step" answer, and the returned pair is the
// first cursor as the asm leaves it (its cached-char register in v1).
void return_failure(Runtime &rt, AllegrexContext &ctx, u32 flags, const Cursor &cursor, u32 character) {
    put(rt, flags, word(rt, flags) | 4u);
    ctx.gpr[2] = cursor.object;
    ctx.gpr[3] = character;
}
void return_pair(AllegrexContext &ctx, const Cursor &cursor, u32 character) {
    ctx.gpr[2] = cursor.object;
    ctx.gpr[3] = character;
}

void func_08C5C4B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x80u);
    SavedAll saved(ctx);
    const u32 names = ctx.gpr[8];     // t0: the candidates, one char pointer each
    const u32 count = ctx.gpr[9];     // t1
    const u32 locale_holder = ctx.gpr[10];  // t2: the locale table is its +0x6C member
    const u32 field = ctx.gpr[7];     // a3: receives the matched entry's index
    const u32 flags = ctx.gpr[11];    // t3: bit 2 = mismatch
    Cursor a{word(rt, ctx.gpr[5]), word(rt, ctx.gpr[5] + 4u)};
    Cursor b{word(rt, ctx.gpr[6]), word(rt, ctx.gpr[6] + 4u)};

    const u32 locale = call(rt, ctx, kLocaleObject, {locale_holder + 0x6Cu});
    // The one-word-per-accepted-candidate index array, a run-time block under the frame: sp moves, or the calls below would write over it.
    GuestFrame array_frame(ctx, ((count << 2) + 0x1Eu) & kArrayRound);
    const u32 array = array_frame.at(0u);

    // --- the first peek of each cursor (0x08C5C538 / 0x08C5C550) ---
    u32 a_char = kNoChar;
    if (a.object != 0u) {
        if (a.cached != kNoChar) {
            a_char = a.cached;
        } else {
            a_char = refresh(rt, ctx, a);
        }
    }
    u32 b_char = kNoChar;
    if (b.object != 0u) {
        if (b.cached != kNoChar) {
            b_char = b.cached;
        } else {
            b_char = refresh(rt, ctx, b);
        }
    }

    // --- the gate at 0x08C5C578: exactly one cursor must carry a character ---
    if ((a_char == kNoChar) == (b_char == kNoChar)) {
        a_char = a.cached;  // the branch's delay slot moves the cached char into the returned register
        return_failure(rt, ctx, flags, a, a_char);
        return;
    }

    // --- the character the candidates' first byte is compared against (0x08C5C5E4) ---
    s32 matching = -1;
    if (a.object != 0u) {
        if (a.cached == kNoChar) refresh(rt, ctx, a);
        matching = static_cast<s32>(static_cast<std::int8_t>(a.cached));
    }

    // --- the first-character filter (0x08C5C600) ---
    u32 matched = 0u;
    for (u32 i = 0u; i < count; ++i) {
        const u32 name = word(rt, names + 4u * i);
        const s32 first = static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(name)));
        if (matching != first) {
            // The locale's class hook: vtable slot +8 takes (locale, the signed first byte) and its low byte answers.
            const u32 class_byte = call_indirect(rt, ctx, word(rt, word(rt, locale) + 8u), {locale, static_cast<u32>(first)});
            if (matching != static_cast<s32>(static_cast<std::int8_t>(class_byte))) continue;
        }
        put(rt, array + 4u * matched, i);
        ++matched;
    }

    // --- refine the candidates, one more character per round ---
    u32 best = 0u;  // the offset inside the candidate names that the next round compares
    if (matched >= 2u) {
        for (;;) {
            // The shortest candidate bounds how many characters can still match (0x08C5C690).
            u32 shortest = call(rt, ctx, kStringLength, {word(rt, names + 4u * word(rt, array))});
            for (u32 j = 1u; j < matched; ++j) {
                const u32 length = call(rt, ctx, kStringLength, {word(rt, names + 4u * word(rt, array + 4u * j))});
                if (length < shortest) shortest = length;
            }
            // One character matched for every remaining candidate: consume it from the first cursor (0x08C5C6FC).
            a_char = a.cached;  // the `beqz` delay slot
            if (a.object != 0u) {
                consume(rt, ctx, a);
                a_char = kNoChar;
            }
            ++best;
            if (!(best < shortest)) {
                return_failure(rt, ctx, flags, a, a_char);
                return;
            }

            // --- the gate at 0x08C5C738: one character, from exactly one cursor ---
            u32 a_now;  // s1
            if (a.object == 0u) {
                a_now = kNoChar;
            } else if (a_char != kNoChar) {
                a_now = a_char;
            } else {
                u32 character;
                const u32 position = word(rt, a.object + 8u);
                if (position < word(rt, a.object + 0xCu)) {
                    character = rt.memory().load8(position);
                } else {
                    character = call_indirect(rt, ctx, word(rt, word(rt, a.object) + 0x24u), {a.object});
                }
                a_char = character;
                if (character == kNoChar) {
                    a.object = 0u;
                    a_now = kNoChar;
                } else {
                    a_now = character;
                }
            }
            u32 b_now;  // v1
            if (b.object == 0u) {
                b_now = kNoChar;
            } else if (b.cached != kNoChar) {
                b_now = b.cached;
            } else {
                b_now = refresh(rt, ctx, b);
            }
            if ((a_now == kNoChar) == (b_now == kNoChar)) {
                return_failure(rt, ctx, flags, a, a_char);
                return;
            }

            // --- keep the candidates whose next character is the cursor's (0x08C5C784) ---
            u32 current = a_char;  // s0/a0: the character the loop compares with
            u32 slot = 0u;
            while (slot < matched) {
                const u32 entry = word(rt, array + 4u * slot);
                const u32 name = word(rt, names + 4u * entry);
                const s32 name_char = static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(name + best)));
                a.cached = current;  // the asm keeps the char in the cached-char register across the compare
                s32 compare;
                if (a.object == 0u) {
                    compare = -1;
                } else if (current != kNoChar) {
                    compare = static_cast<s32>(static_cast<std::int8_t>(current));
                } else {
                    u32 character;
                    const u32 position = word(rt, a.object + 8u);
                    if (position < word(rt, a.object + 0xCu)) {
                        character = rt.memory().load8(position);
                    } else {
                        character = call_indirect(rt, ctx, word(rt, word(rt, a.object) + 0x24u), {a.object});
                    }
                    compare = static_cast<s32>(static_cast<std::int8_t>(character));
                    if (character == kNoChar) {
                        a.object = 0u;
                        a.cached = kNoChar;
                        current = kNoChar;
                    } else {
                        a.cached = character;
                        current = character;
                    }
                }
                if (name_char != compare) {
                    // Swap the dropped candidate with the last one and shrink the list (0x08C5C7A4).
                    const u32 last = word(rt, array + 4u * (matched - 1u));
                    --matched;
                    put(rt, array + 4u * slot, last);
                    if (slot >= matched) break;
                    current = a.cached;
                    continue;
                }
                ++slot;
                current = a.cached;
            }
            if (matched < 2u) break;
        }
    }

    // --- exactly one candidate must be left (0x08C5C840) ---
    a_char = a.cached;  // the `bne` delay slot
    if (matched != 1u) {
        return_failure(rt, ctx, flags, a, a_char);
        return;
    }

    // The candidate matched through `best` characters, which the rounds above consumed from the first cursor.
    if (a.object != 0u) {
        consume(rt, ctx, a);
        a.cached = kNoChar;
    }
    a_char = a.cached;
    const u32 candidate = word(rt, array);
    const u32 name = word(rt, names + 4u * candidate);
    u32 compared = best + 1u;  // s2/s4: how many characters of this name are accounted for
    const u32 name_length = call(rt, ctx, kStringLength, {name});
    u32 cursor = name + compared;  // s1: the rest of the matched name

    // --- the rest of the name against whichever cursor carries a character (0x08C5C8B8) ---
    while (compared < name_length) {  // entered only below the length (`sltu`), left when it is reached
        // The first cursor's carried character (s1), refreshed when the cache holds none (0x08C5C8BC).
        u32 a_now;
        if (a.object == 0u) {
            a_now = a_char;
            a_char = kNoChar;
        } else if (a_char != kNoChar) {
            a_now = a_char;
        } else {
            u32 character;
            const u32 position = word(rt, a.object + 8u);
            if (position < word(rt, a.object + 0xCu)) {
                character = rt.memory().load8(position);
            } else {
                character = call_indirect(rt, ctx, word(rt, word(rt, a.object) + 0x24u), {a.object});
            }
            a_char = character;
            if (character == kNoChar) {
                a.object = 0u;
                a_now = kNoChar;
            } else {
                a_now = character;
            }
        }
        u32 b_now;
        if (b.object == 0u) {
            b_now = kNoChar;
        } else if (b.cached != kNoChar) {
            b_now = b.cached;
        } else {
            b_now = refresh(rt, ctx, b);
        }
        // The gate (0x08C5C8F0) tests the carried char against "no character"; either arm ends the loop when both
        // cursors hold one or neither does, and the length check below turns that into the answer.
        if (a_char != kNoChar) {
            if (b_now != kNoChar) break;  // both carry one: the length check answers
        } else if (b_now == kNoChar) {
            a_char = a_now;
            break;  // neither carries one: the length check answers
        }
        a_char = a_now;  // the delay slot every "keep going" arm shares
        // The name's character (lb: signed) against the cursor's; a mismatch ends the loop (0x08C5C91C).
        const s32 name_char = static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(cursor)));
        s32 compare = -1;
        if (a.object != 0u) {
            if (a_now != kNoChar) {
                compare = static_cast<s32>(static_cast<std::int8_t>(a_now));
            } else {
                u32 character;
                const u32 position = word(rt, a.object + 8u);
                if (position < word(rt, a.object + 0xCu)) {
                    character = rt.memory().load8(position);
                } else {
                    character = call_indirect(rt, ctx, word(rt, word(rt, a.object) + 0x24u), {a.object});
                }
                a_char = character;
                if (character == kNoChar) a.object = 0u;
                compare = static_cast<s32>(static_cast<std::int8_t>(character));
            }
        }
        if (name_char != compare) break;
        if (a.object != 0u) {
            consume(rt, ctx, a);
            a_char = kNoChar;
        }
        ++compared;
        ++cursor;
    }

    // --- the whole name must have matched (0x08C5C95C) ---
    if (compared != name_length) {
        return_failure(rt, ctx, flags, a, a_char);
        return;
    }
    put(rt, field, word(rt, array));
    return_pair(ctx, a, a_char);
}

} // namespace
} // namespace new_batch_main_475
} // namespace gt::game

#define MAIN475(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_475::name, gt::ReturnKind::kind)
MAIN475(0x08C5C4B4u, func_08C5C4B4, DoubleWord);
