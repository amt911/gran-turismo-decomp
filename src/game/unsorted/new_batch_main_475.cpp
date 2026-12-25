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

} // namespace
} // namespace new_batch_main_475
} // namespace gt::game

#define MAIN475(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_475::name, gt::ReturnKind::kind)
