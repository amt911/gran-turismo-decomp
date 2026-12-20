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

void func_08ACF5DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    (void)frame;

    put(rt, self, kVtable);
    (void)call_set(rt, ctx, kMemberDestroy, {self + 0x5F8u});
    (void)call_set(rt, ctx, kMemberDestroy, {self + 0x528u});
    (void)call_set(rt, ctx, kBaseMemberDestroy, {self + 0x44Cu});

    const u32 first_array = self + 0x2A4u;
    const u32 first_end = self + 0x44Cu;
    if (first_array != 0u && first_array != first_end) {
        u32 element = first_end;
        do {
            element -= kElementSize;
            destroy_element(rt, ctx, element);
        } while (element != first_array);
    }
    const u32 second_array = self + 0xFCu;
    const u32 second_end = second_array + 0x1A8u;
    if (second_array != 0u && second_end != second_array) {
        u32 element = second_end;
        do {
            element -= kElementSize;
            destroy_element(rt, ctx, element);
        } while (element != second_array);
    }

    const u32 lock = self + 0xB8u;
    const u32 records_end = self + 0x88u;
    (void)call_set(rt, ctx, kLockRelease, {lock});
    if (records_end != 0u && records_end != lock) {
        u32 cursor = lock;
        u32 record = self + 0xC4u - kRecordSize;
        do {
            cursor -= kRecordSize;
            release_record(rt, ctx, record);
            record -= kRecordSize;
        } while (cursor != records_end);
    }
    (void)call_set(rt, ctx, kBaseReset, {self});
    (void)call_set(rt, ctx, kDelete, {self});
}

} // namespace big_08ACF5DC
} // namespace gt::game

GT_DECOMP(0x08ACF5DCu, gt::game::big_08ACF5DC::func_08ACF5DC, gt::ReturnKind::Word);
