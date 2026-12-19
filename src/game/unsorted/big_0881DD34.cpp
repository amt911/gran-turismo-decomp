// Big function 0x0881DD34 (a0 = the result object whose word +0 holds a list holder, a1 = the source object, a2 = a
// flag byte): after 0x08A98A70(a0) has stored a fresh list in the result, the 30 64-bit entries at a1 + 0x354
// (stride 8) are walked; the first entry that reads as the pair (-1, -1) (0x088A5EE0, which looks the entry up in the
// table its first word points to) ends the walk. Each other entry becomes a string and is appended to the vector at
// holder + 0x14 (a null holder reports through 0x08A5BB7C, which only returns):
//   * with the flag, the string is built by 0x0884CD28 from the entry's two halves (0x088A5EE0 / 0x088A6164) and a
//     code that 0x0881A8C0 reads from the source object's table (a byte's low four bits);
//   * without it, 0x08857EE4 makes the string from the entry.
// The string is released with 0x08A5B9EC. v0 = the result object.
// The original leaves $a1 as the last callee left it when it calls the next helper without setting it, so the calls
// below chain GuestResult.a1.

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_0881DD34 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest `jal` with its argument registers set as the original sets them; v0 / v1 / f0 and $a1 are the callee's after.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    ctx.gpr[5] = result.a1;
    return result;
}

// The vector's push_back as the original inlines it: room left constructs the element in place with 0x08A76ABC and
// moves the end word on by 4 (a null end only gets the 4); a full vector goes through 0x08B8A03C.
void push_back(Runtime &rt, AllegrexContext &ctx, u32 vector, u32 element) {
    const u32 end = word(rt, vector + 4u);
    ctx.gpr[5] = end;
    if (end == word(rt, vector + 8u)) {
        (void)call_keep(rt, ctx, 0x08B8A03Cu, {vector, end, element});
        return;
    }
    if (end != 0u) {
        (void)call_keep(rt, ctx, 0x08A76ABCu, {end, element});
        ctx.gpr[5] = word(rt, vector + 4u);
    } else {
        ctx.gpr[5] = end;
    }
    ctx.gpr[5] += 4u;
    put(rt, vector + 4u, ctx.gpr[5]);
}

void func_0881DD34(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = ctx.gpr[4];
    const u32 flag = ctx.gpr[6] & 0xFFu;
    GuestFrame frame(ctx, 0x50u);
    const u32 text = frame.at(4u);
    const u32 plain = frame.at(0u);
    const u32 object_slot = frame.at(0x10u);
    put(rt, object_slot, ctx.gpr[5]);

    (void)call_keep(rt, ctx, 0x08A98A70u, {result});
    u32 entry = word(rt, object_slot) + 0x354u;
    for (u32 done = 0u; done != 0x1Eu; ++done, entry += 8u) {
        const GuestResult key = call_keep(rt, ctx, 0x088A5EE0u, {entry});
        if (key.v0 == 0xFFFFFFFFu && key.v1 == 0xFFFFFFFFu) break;
        if (flag != 0u) {
            const GuestResult again = call_keep(rt, ctx, 0x088A5EE0u, {entry});
            const u32 third = call_keep(rt, ctx, 0x088A6164u, {entry}).v0;
            const u32 code = call_keep(rt, ctx, 0x0881A8C0u, {word(rt, object_slot), ctx.gpr[5], again.v0, again.v1, third}).v0;
            const u32 holder = word(rt, result);
            if (holder == 0u) (void)call_keep(rt, ctx, 0x08A5BB7Cu, {0x08C99264u});
            const GuestResult low = call_keep(rt, ctx, 0x088A5EE0u, {entry});
            const u32 high = call_keep(rt, ctx, 0x088A6164u, {entry}).v0;
            (void)call_keep(rt, ctx, 0x0884CD28u, {text, ctx.gpr[5], low.v0, low.v1, high, code});
            push_back(rt, ctx, holder + 0x14u, text);
            (void)call_keep(rt, ctx, 0x08A5B9ECu, {text});
        } else {
            const u32 holder = word(rt, result);
            if (holder == 0u) (void)call_keep(rt, ctx, 0x08A5BB7Cu, {0x08C99264u});
            (void)call_keep(rt, ctx, 0x08857EE4u, {plain, entry, 0u});
            push_back(rt, ctx, holder + 0x14u, plain);
            (void)call_keep(rt, ctx, 0x08A5B9ECu, {plain});
        }
    }
    ctx.gpr[2] = result;
}

} // namespace
} // namespace big_0881DD34
} // namespace gt::game

GT_DECOMP(0x0881DD34u, gt::game::big_0881DD34::func_0881DD34, gt::ReturnKind::Word);
