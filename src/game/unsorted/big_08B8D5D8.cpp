// Big function 0x08B8D5D8: std::search over [first, last) for [needle, needle_end) with a predicate (t0), structured C
// written from tools/disasm and repaired against the asm (equiv drafts, 2026-12-16).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08B8D5D8 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// 0x08B8D5D8 (a0 = first, a1 = last, a2 = a needle, a3 = the needle's end, t0 = a predicate(position, needle)): the first
// position in [first, last) where the needle matches under the predicate (it returns non-zero on a match). A one-character
// needle is a plain scan; a longer one scans for the first character and, when the rest fails, retries from the position
// after that match. v0 = the position found, or last.
void func_08B8D5D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 last = ctx.gpr[5];
    const u32 needle = ctx.gpr[6];
    const u32 needle_end = ctx.gpr[7];
    const u32 predicate = ctx.gpr[8];
    GuestFrame frame(ctx, 0x40u);
    if (first == last || needle == needle_end) {
        ctx.gpr[2] = first;
        return;
    }
    if (needle_end == needle + 1u) {
        u32 position = first;
        do {
            if (call_indirect(rt, ctx, predicate, {position, needle}) != 0u) break;
            ++position;
        } while (position != last);
        ctx.gpr[2] = position;
        return;
    }
    u32 candidate = first;
    for (;;) {
        // 08B8D658: scan for the first character.
        for (;;) {
            if (call_indirect(rt, ctx, predicate, {candidate, needle}) != 0u) break;
            ++candidate;
            if (candidate == last) {
                ctx.gpr[2] = candidate;
                return;
            }
        }
        // 08B8D680: the first character is tested again; a failure walks on, a pass checks the rest.
        for (;;) {
            if (call_indirect(rt, ctx, predicate, {candidate, needle}) != 0u) break;
            ++candidate;
            if (candidate == last) {
                ctx.gpr[2] = candidate;
                return;
            }
        }
        if (candidate == last) {
            ctx.gpr[2] = candidate;
            return;
        }
        const u32 after = candidate + 1u;
        if (after == last) {
            ctx.gpr[2] = last;
            return;
        }
        put(rt, frame.at(0u), after);
        const u32 stop = (needle_end - (needle + 1u)) + after - 1u;  // s5 - s7 + s1 - 1
        put(rt, frame.at(4u), stop);
        u32 position = after;
        u32 character = needle + 1u;
        bool matched = true;
        for (;;) {
            if (call_indirect(rt, ctx, predicate, {position, character}) == 0u) {
                matched = false;
                break;
            }
            ++character;
            if (position == word(rt, frame.at(4u))) break;
            ++position;
            if (position == last) {
                ctx.gpr[2] = last;
                return;
            }
        }
        if (!matched) {
            candidate = word(rt, frame.at(0u));
            continue;
        }
        ctx.gpr[2] = candidate;
        return;
    }
}

} // namespace
} // namespace big_08B8D5D8
} // namespace gt::game

GT_DECOMP(0x08B8D5D8u, gt::game::big_08B8D5D8::func_08B8D5D8, gt::ReturnKind::Word);
