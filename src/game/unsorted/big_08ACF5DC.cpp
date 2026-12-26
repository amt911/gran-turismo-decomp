// Big function 0x08ACF5DC (a0 = the object, destroyed and freed here): a destructor.
//
// It sets the object's vtable pointer to 0x08CD6B38, destroys the members at +0x5F8 and +0x528 (0x08B1BFAC) and
// +0x44C (0x08AFB0F8), then the two-element arrays of 0xD4-byte members at +0x2A4 and +0xFC, the later one first,
// through the virtual slot 0 of each element. 0x08B28DC4 releases the lock at +0xB8. The two 0x18-byte records at
// +0x94 and +0xA8 hold a cursor (+4 current, +0 limit, -4 end mark): every entry the cursor passes loses a reference
// of its counted object (word +4 of the entry; count at +4 hands the object's virtual 8 at zero, the weak count at
// +8 its virtual 0xC), and the chains hanging off the record's head (-8: the first through +0x80, the head and its
// +0x84 chain) are freed with 0x08B35254. 0x08ABCF2C resets the base state and the object is freed (0x08B64654).
// v0 is the free's.

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08ACF5DC {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

GuestResult call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

constexpr u32 kVtable = 0x08CD6B38u;
constexpr u32 kMemberDestroy = 0x08B1BFACu;
constexpr u32 kBaseMemberDestroy = 0x08AFB0F8u;
constexpr u32 kLockRelease = 0x08B28DC4u;
constexpr u32 kFree = 0x08B35254u;
constexpr u32 kBaseReset = 0x08ABCF2Cu;
constexpr u32 kDelete = 0x08B64654u;
constexpr u32 kElementSize = 0xD4u;
constexpr u32 kRecordSize = 0x18u;

// `lw v1, 0(s0); lw v0, 0(v1); jalr v0`: the element's virtual slot 0.
void destroy_element(Runtime &rt, AllegrexContext &ctx, u32 element) {
    (void)call_indirect(rt, ctx, word(rt, word(rt, element)), {element});
}

// The ll/sc decrement of a word: the value before it.
u32 decrement(Runtime &rt, u32 address) {
    const u32 before = word(rt, address);
    put(rt, address, before - 1u);
    return before;
}

void release_record(Runtime &rt, AllegrexContext &ctx, u32 record) {
    const u32 end_mark = word(rt, record - 4u);
    if (word(rt, record + 4u) != end_mark) {
        do {
            const u32 position = word(rt, record + 4u);
            if (position != word(rt, record)) {
                put(rt, record + 4u, position - 8u);
            } else {
                const u32 next = word(rt, position + 0x80u);
                put(rt, record + 4u, next + 0x78u);
                put(rt, record, next);
            }
            const u32 counted = word(rt, word(rt, record + 4u) + 4u);
            if (counted != 0u && decrement(rt, counted + 4u) == 1u) {
                (void)call_indirect(rt, ctx, word(rt, word(rt, counted) + 8u), {counted});
                if (decrement(rt, counted + 8u) == 1u)
                    (void)call_indirect(rt, ctx, word(rt, word(rt, counted) + 0xCu), {counted});
            }
        } while (word(rt, record + 4u) != end_mark);
    }
    u32 head = word(rt, record - 8u);
    put(rt, record + 8u, 0u);
    if (head == 0u) return;
    u32 chained = word(rt, head + 0x80u);
    while (chained != 0u) {
        const u32 next = word(rt, chained + 0x80u);
        (void)call_set(rt, ctx, kFree, {chained});
        chained = next;
    }
    head = word(rt, record - 8u);
    while (head != 0u) {
        const u32 next = word(rt, head + 0x84u);
        (void)call_set(rt, ctx, kFree, {head});
        head = next;
    }
}

} // namespace

} // namespace big_08ACF5DC
} // namespace gt::game

