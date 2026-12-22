// Big function 0x08A9A704 (a0 = output string, a1 = the list object): builds a description text in a local string
// stream and assigns it to the output.
//
// The text is: a literal, the list object's virtual 0x24 result's name (0x08A7BDB0), a literal, the element count
// (0x08AAB8F0, (end - begin) / 4 of the pointer vector at +0x14/+0x18), two literals, then for each element pointer a
// separator (not before the first) followed by a literal when the pointer is null or else the string the element's
// virtual 0xC writes (0x08AAB710 appends it, the temporary is released), stopping early with one more literal when the
// text grows past 0x80 bytes; it ends with two literals and 0x08B88F44 assigns the text to the output.
// A string's data pointer points 0xC bytes into its representation (length at -0xC, reference count at -4); the
// shared empty representation is at 0x08D74FD0. v0 is the output pointer.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A9A704 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

constexpr u32 kInit = 0x08AAB5DCu;      // (string) sets it to the empty text
constexpr u32 kAppend = 0x08AABA8Cu;    // (stream, literal) -> stream
constexpr u32 kAppendCount = 0x08AAB8F0u;  // (stream, number) -> stream
constexpr u32 kAppendString = 0x08AAB710u;  // (stream, string) -> stream
constexpr u32 kNameOf = 0x08A7BDB0u;
constexpr u32 kSelf = 0x08AAB540u;      // returns its argument
constexpr u32 kAssign = 0x08B88F44u;    // (output, text)
constexpr u32 kCountDown = 0x08B60804u;
constexpr u32 kFree = 0x08B8542Cu;
constexpr u32 kEmptyRep = 0x08D74FD0u;
constexpr u32 kLiteralHead = 0x08CB23D4u;
constexpr u32 kLiteralCount = 0x08CB23D8u;
constexpr u32 kLiteralOpen = 0x08CB23DCu;
constexpr u32 kLiteralSeparator = 0x08CB23E0u;
constexpr u32 kLiteralNull = 0x08CB23E4u;
constexpr u32 kLiteralLong = 0x08CB23E8u;
constexpr u32 kLiteralClose = 0x08CB23F0u;
constexpr u32 kLiteralEnd = 0x08CB23F4u;

u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// Drops the reference a string's data pointer holds on its representation, freeing it when it was the last one.
void release(Runtime &rt, AllegrexContext &ctx, u32 string, u32 scratch) {
    const u32 data = word(rt, string);
    const u32 rep = data - 0xCu;
    if (rep == kEmptyRep) return;
    if (static_cast<int32_t>(call_set(rt, ctx, kCountDown, {data - 4u, 0xFFFFFFFFu})) > 0) return;
    call_set(rt, ctx, kFree, {rep, scratch});
}

void func_08A9A704(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = ctx.gpr[4];
    const u32 list = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    const u32 text = frame.at(8u);
    const u32 temporary = frame.at(4u);
    const u32 scratch = frame.at(0u);

    call_set(rt, ctx, kInit, {text});
    const u32 first = call_set(rt, ctx, kAppend, {text, kLiteralHead});
    const u32 target = word(rt, word(rt, list) + 0x24u);
    const u32 named = call_indirect(rt, ctx, target, {list});
    const u32 name = call_set(rt, ctx, kNameOf, {named});
    call_set(rt, ctx, kAppend, {first, name});
    const u32 stream = call_set(rt, ctx, kAppend, {text, kLiteralHead});
    const u32 begin = word(rt, list + 0x14u);
    const u32 end = word(rt, list + 0x18u);
    const u32 counted = call_set(rt, ctx, kAppendCount, {stream, static_cast<u32>(static_cast<int32_t>(end - begin) >> 2)});
    call_set(rt, ctx, kAppend, {counted, kLiteralCount});
    call_set(rt, ctx, kAppend, {text, kLiteralOpen});

    u32 cursor = word(rt, list + 0x14u);
    if (cursor != word(rt, list + 0x18u)) {
        for (;;) {
            if (word(rt, list + 0x14u) != cursor) call_set(rt, ctx, kAppend, {text, kLiteralSeparator});
            const u32 element = word(rt, cursor);
            if (element == 0u) {
                call_set(rt, ctx, kAppend, {text, kLiteralNull});
            } else {
                call_indirect(rt, ctx, word(rt, word(rt, element) + 0xCu), {temporary, element});
                call_set(rt, ctx, kAppendString, {text, temporary});
                release(rt, ctx, temporary, frame.at(1u));
            }
            const u32 so_far = call_set(rt, ctx, kSelf, {text});
            const u32 length = word(rt, word(rt, so_far) - 0xCu);
            if (length >= 0x81u) {
                call_set(rt, ctx, kAppend, {text, kLiteralLong});
                break;
            }
            cursor += 4u;
            if (cursor == word(rt, list + 0x18u)) break;
        }
    }
    call_set(rt, ctx, kAppend, {text, kLiteralClose});
    call_set(rt, ctx, kAppend, {text, kLiteralEnd});
    const u32 whole = call_set(rt, ctx, kSelf, {text});
    call_set(rt, ctx, kAssign, {output, whole});
    release(rt, ctx, text, scratch);
    ctx.gpr[2] = output;
}

} // namespace
} // namespace big_08A9A704
} // namespace gt::game

#define BIG08A9A704(address, name, kind) GT_DECOMP(address, gt::game::big_08A9A704::name, gt::ReturnKind::kind)
BIG08A9A704(0x08A9A704u, func_08A9A704, Word);
