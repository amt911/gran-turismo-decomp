// Big function 0x08B00E90 (a0 = the owner whose halfword +0xEC is a head index and whose halfword +0xE2 is a mask,
// a1 = the container: +0 the table of 0xF0-byte records (halfword +0xE2 = their flags), +0x44 the vector of 8-byte
// elements {halfword flags, halfword record, ?, halfword next}).
// Walks the chain of elements that starts at the element the owner's head index names (a negative head is "no chain").
// An element whose flag bit 0 is set, or whose record's flags share bit 2 with the owner's mask, is kept and the walk
// moves on to its next element; any other element is removed from its chain by 0x08C46854 (it fills a replacement
// iterator on the frame and updates the chain block on the frame) and released with 0x08B016F4. At the end the head
// index of the owner is stored back from the chain block's first halfword (the removals may have changed it).
// The two blocks live on the frame because the callees take their addresses: the chain block at +0x60 {halfword head,
// halfword -1, count, vector *} and the iterator at +0x80 {?, vector *, element, flags}; 0x08C46854 writes its answer
// to +0x90 and the original copies it back over the iterator.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08B00E90 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kChainRemove = 0x08C46854u;
constexpr u32 kElementRelease = 0x08B016F4u;

// A guest `jal`: v0 / v1 / f0 afterwards are the callee's; the argument registers hold what the caller set.
void call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
u32 half(Runtime &rt, u32 address) { return rt.memory().load16(address); }

} // namespace

void func_08B00E90(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    const u32 container = ctx.gpr[5];
    GuestFrame frame(ctx, 0xB0u);
    const u32 chain = frame.at(0x60u);
    const u32 iterator = frame.at(0x80u);
    const u32 answer = frame.at(0x90u);

    const s32 head = signed_half(rt, owner + 0xECu);
    if (head < 0) {
        ctx.gpr[2] = static_cast<u32>(head);
        return;
    }

    // The chain block for the head element, and the iterator on it.
    const u32 vector = container + 0x44u;
    const u32 base = word(rt, vector);
    const u32 first = base + (static_cast<u32>(head) << 3);
    s32 first_index = -1;
    if (first != 0u) first_index = static_cast<std::int16_t>(static_cast<s32>(first - base) >> 3);
    rt.memory().store16(chain, static_cast<std::uint16_t>(first_index));
    rt.memory().store16(chain + 2u, 0xFFFFu);
    put(rt, chain + 4u, 0u);
    put(rt, chain + 8u, vector);
    u32 element = 0u;
    if (first_index >= 0) element = word(rt, vector) + (static_cast<u32>(first_index) << 3);
    put(rt, iterator, word(rt, frame.at(0x40u)));
    put(rt, iterator + 4u, vector);
    put(rt, iterator + 8u, element);
    put(rt, iterator + 0xCu, 0u);

    while (element != 0u) {
        bool keep = (half(rt, element) & 1u) != 0u;
        if (!keep) {
            const u32 record = word(rt, container) + static_cast<u32>(signed_half(rt, element + 2u)) * 0xF0u;
            keep = (half(rt, record + 0xE2u) & half(rt, owner + 0xE2u) & 4u) != 0u;
        }
        if (!keep) {
            call_set(rt, ctx, kChainRemove, {answer, chain, iterator});
            put(rt, iterator, word(rt, answer));
            put(rt, iterator + 4u, word(rt, answer + 4u));
            put(rt, iterator + 8u, word(rt, answer + 8u));
            put(rt, iterator + 0xCu, word(rt, answer + 0xCu));
            call_set(rt, ctx, kElementRelease, {container, element});
            element = word(rt, iterator + 8u);
            continue;
        }
        put(rt, iterator + 0xCu, element);
        const s32 next = signed_half(rt, element + 6u);
        put(rt, iterator + 8u, next >= 0 ? word(rt, word(rt, iterator + 4u)) + (static_cast<u32>(next) << 3) : 0u);
        element = word(rt, iterator + 8u);
    }
    ctx.gpr[2] = static_cast<u32>(signed_half(rt, chain));
    rt.memory().store16(owner + 0xECu, static_cast<std::uint16_t>(half(rt, chain)));
}

} // namespace big_08B00E90
} // namespace gt::game

GT_DECOMP(0x08B00E90u, gt::game::big_08B00E90::func_08B00E90, gt::ReturnKind::Word);
