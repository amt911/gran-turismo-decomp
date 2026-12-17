// 0x089865DC (a0 = the source: a character reader whose pushback vector sits at +0x14 and whose stream is at +0x10): scans
// one comment or preprocessor line from the source and returns the last character read in v0.
//   * 0x089EC9C8(source) is "get a character" (the pushback vector first, then the stream; -1 at the end),
//     0x089EC958(source, c) is "push c back".
//   * the first character other than '/' and '#' is returned as it is.
//   * "//" skips to a newline (0x0A) or the end of input (-1).
//   * "/*" scans for the matching "*/" with a nesting counter: a '/' followed by '*' nests, a '*' followed by '/'
//     closes; the end of input inside the first two characters pushes them back (-1, then the last one, then '*')
//     and returns '/'; the end of input later just ends the scan.
//   * a lone '/' pushes the character after it back and returns '/'.
//   * '#' collects the line, up to a newline or the end of input, into a copy-on-write std::string built on the
//     frame (the pointer at sp+4, starting at the empty rep 0x08D74FD0, grown by 0x08B864EC(&string, length + 1) when
//     the capacity is short or the rep is shared), hands it to 0x089861BC(source, &string), and releases the rep unless
//     it is still the empty one (0x08B60804 count check, then 0x08B8542C(rep, sp)).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_089865DC {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kGetChar = 0x089EC9C8u;
constexpr u32 kUngetChar = 0x089EC958u;
constexpr u32 kHandleLine = 0x089861BCu;
constexpr u32 kStringGrow = 0x08B864ECu;
constexpr u32 kExchangeAndAdd = 0x08B60804u;
constexpr u32 kStringRepDestroy = 0x08B8542Cu;
constexpr u32 kEmptyRep = 0x08D74FD0u;
constexpr u32 kEndOfInput = 0xFFFFFFFFu;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

u32 get_char(Runtime &rt, AllegrexContext &ctx, u32 source) { return call(rt, ctx, kGetChar, {source}); }
void unget_char(Runtime &rt, AllegrexContext &ctx, u32 source, u32 character) {
    call(rt, ctx, kUngetChar, {source, character});
}

} // namespace

void func_089865DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = ctx.gpr[4];
    GuestFrame frame(ctx, 0x40u);
    const u32 string_slot = frame.at(4u);

    u32 current = get_char(rt, ctx, source);
    if (current != 0x2Fu) {
        if (current != 0x23u) {
            ctx.gpr[2] = current;
            return;
        }
        // '#': collect the line into a std::string.
        put(rt, string_slot, kEmptyRep + 0xCu);
        for (;;) {
            u32 characters = word(rt, string_slot);
            const u32 next_length = word(rt, characters - 0xCu) + 1u;
            if (word(rt, characters - 8u) < next_length || static_cast<s32>(word(rt, characters - 4u)) > 0) {
                call(rt, ctx, kStringGrow, {string_slot, next_length});
                characters = word(rt, string_slot);
            }
            rt.memory().store8(characters + word(rt, characters - 0xCu), static_cast<std::uint8_t>(current));
            characters = word(rt, string_slot);
            put(rt, characters - 0xCu, next_length);
            put(rt, characters - 4u, 0u);
            rt.memory().store8(characters + next_length, 0u);
            current = get_char(rt, ctx, source);
            if (current == kEndOfInput || current == 0x0Au) break;
        }
        call(rt, ctx, kHandleLine, {source, string_slot});
        const u32 rep = word(rt, string_slot) - 0xCu;
        if (rep != kEmptyRep) {
            const u32 count = call(rt, ctx, kExchangeAndAdd, {rep + 8u, kEndOfInput});
            if (static_cast<s32>(count) <= 0) call(rt, ctx, kStringRepDestroy, {rep, frame.at(0u)});
        }
        ctx.gpr[2] = current;
        return;
    }

    const u32 second = get_char(rt, ctx, source);
    if (second == 0x2Fu) {
        // "//": skip to the end of the line.
        do {
            current = get_char(rt, ctx, source);
        } while (current != kEndOfInput && current != 0x0Au);
        ctx.gpr[2] = current;
        return;
    }
    if (second != 0x2Au) {
        unget_char(rt, ctx, source, second);
        ctx.gpr[2] = 0x2Fu;
        return;
    }

    // "/*": the end of input inside the first two characters gives everything back.
    const u32 first = get_char(rt, ctx, source);
    if (first == kEndOfInput) {
        unget_char(rt, ctx, source, kEndOfInput);
        unget_char(rt, ctx, source, 0x2Au);
        ctx.gpr[2] = 0x2Fu;
        return;
    }
    u32 previous = first;
    current = get_char(rt, ctx, source);
    if (current == kEndOfInput) {
        unget_char(rt, ctx, source, kEndOfInput);
        unget_char(rt, ctx, source, previous);
        unget_char(rt, ctx, source, 0x2Au);
        ctx.gpr[2] = 0x2Fu;
        return;
    }
    s32 depth = 1;
    for (;;) {
        if (previous == 0x2Au && current == 0x2Fu) depth -= 1;
        if (previous == 0x2Fu && current == 0x2Au) depth += 1;
        previous = current;
        current = get_char(rt, ctx, source);
        if (current == kEndOfInput || depth == 0) break;
    }
    ctx.gpr[2] = current;
}

} // namespace big_089865DC
} // namespace gt::game

#define BIG1(address, name, kind) GT_DECOMP(address, gt::game::big_089865DC::name, gt::ReturnKind::kind)
BIG1(0x089865DCu, func_089865DC, Word);
