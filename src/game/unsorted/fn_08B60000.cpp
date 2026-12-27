// Functions from 08B60000 on, in address order.
#include "gt/types/08B6.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// Adds 1 to each of twelve 64-bit counters when called with (1, 0xFFFF).
GT_FUNCTION(0x08B601D0u, func_08B601D0, Word, (Game &game, u32 kind, u32 priority)) {
    if (kind != 1u) {
        return 1u;
    }
    if (priority != 0xFFFFu) {
        return 0xFFFFu;
    }
    const auto bump = [&game](Ptr<Object_08B601D0_address_bump> address) {
        const u32 low = address->f0 + 1u;
        const u32 carry = low == 0u ? 1u : 0u;
        const u32 high = address->f4 + carry;
        address->f0 = low;
        address->f4 = high;
        return carry;
    };
    bump(0x08D77460u);
    bump(0x08D77458u);
    bump(0x08D77450u);
    bump(0x08D77448u);
    bump(0x08D77440u);
    bump(0x08D77438u);
    bump(0x08D77430u);
    bump(0x08D77428u);
    bump(0x08D77420u);
    bump(0x08D77418u);
    const u32 carry = bump(0x08D77410u);
    bump(0x08D77408u);
    return 0x08D70000u;
}

// func_08B60804(p*, n) -> the old *p, after *p += n under suspended interrupts.
GT_FUNCTION(0x08B60804u, func_08B60804, Word, (Game &game, Ptr<Object_08B60804> target, u32 amount)) {
    Frame frame(game, 0x10u);
    const u32 state = call_address(game, 0x08C7A888u, {target}).v0;
    const u32 old = target->f0;
    target->f0 += amount;
    (void)call_address(game, 0x08C7A8A8u, {state});
    return old;
}

GT_FUNCTION(0x08B6085Cu, func_08B6085C, Word, (Game &game, Ptr<Object_08B60804> a0, u32 a1)) {
    return func_08B60804(game, a0, a1);
}

// Returns the constant word at 0x08C95FF4 by way of the stack.
GT_FUNCTION(0x08B608CCu, func_08B608CC, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    const u32 value = word(game, 0x08C95FF4u);
    put(game, frame.at(0x0u), value);
    return value;
}

// func_08B610C0(obj): fills the table of 47 code / data addresses of obj[8] (allocated and zeroed first when it is null: p = func_08B62344(0xC8), p[0] = 0x08CDB7E0, the words p[4 .. 0xC0] = 0, the byte p[0xC4] = 0, obj[8] = p). The entries (offset, value) of p are the ones in kEntries (read from the stores the asm makes, the values are the relocated addresses of the lui / addiu pairs). v0 = 0x08CB5A9C and v1 = 0x08CB5AA0 at the return.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand and by an independent read-only review, branch targets and delay slots included): `if (table == 0u) {`; `for (u32 offset = 4u; offset <= 0xC0u; offset += 4u) put(rt, table + offset, 0u);`.
GT_FUNCTION(0x08B610C0u, func_08B610C0, Word, (Game &game, Ptr<Object_08B610C0> obj)) {
    const Frame original_frame(game, 0x10u);
    static constexpr u32 kEntries[][2] = {
        {0x8, 0x08CB5990u},  {0xC, 0x08CB5990u},  {0x10, 0x08CB599Cu}, {0x14, 0x08CB599Cu}, {0x18, 0x08C95E00u}, {0x1C, 0x08C95E00u}, {0x20, 0x08CB59A8u},
        {0x24, 0x08CB59ACu}, {0x28, 0x08C95E00u}, {0x2C, 0x08CB59B0u}, {0x30, 0x08CB59B8u}, {0x34, 0x08CB59C0u}, {0x38, 0x08CB59C8u}, {0x3C, 0x08CB59D4u},
        {0x40, 0x08CB59E0u}, {0x44, 0x08CB59E8u}, {0x48, 0x08CB59F4u}, {0x4C, 0x08CB59F8u}, {0x50, 0x08CB59FCu}, {0x54, 0x08CB5A00u}, {0x58, 0x08CB5A04u},
        {0x5C, 0x08CB5A08u}, {0x60, 0x08CB5A0Cu}, {0x64, 0x08CB5A10u}, {0x68, 0x08CB5A18u}, {0x6C, 0x08CB5A24u}, {0x70, 0x08CB5A2Cu}, {0x74, 0x08CB5A34u},
        {0x78, 0x08CB5A38u}, {0x7C, 0x08CB5A40u}, {0x80, 0x08CB5A48u}, {0x84, 0x08CB5A50u}, {0x88, 0x08CB5A5Cu}, {0x8C, 0x08CB5A64u}, {0x90, 0x08CB5A70u},
        {0x94, 0x08CB5A7Cu}, {0x98, 0x08CB5A80u}, {0x9C, 0x08CB5A84u}, {0xA0, 0x08CB5A88u}, {0xA4, 0x08CB5A34u}, {0xA8, 0x08CB5A8Cu}, {0xAC, 0x08CB5A90u},
        {0xB0, 0x08CB5A94u}, {0xB4, 0x08CB5A98u}, {0xB8, 0x08CB5A9Cu}, {0xBC, 0x08CB5AA0u}, {0xC0, 0x08CB5AA4u},
    };
    Ptr<Object_08C5A260> table = obj->f8;
    if (table == 0u) {
        table = static_cast<u32>(func_08B62344(game, 0xC8u));
        table->f0 = 0x08CDB7E0u;
        for (u32 offset = 4u; offset <= 0xC0u; offset += 4u) put(game, table + offset, 0u);
        obj->f8 = table;
        table->fC4 = 0u;
    }
    for (const auto &entry : kEntries) put(game, table + entry[0], entry[1]);
    return 0x08CB5A9Cu;
}

// 0x08B613D8 (a0 = a code; v0 = a rodata address or 0): the code masked with 0x3D and reduced by 8 indexes the 0x35-entry jump table at 0x08C95E04
// (above it the answer is 0); its ten handlers each return one rodata address, the rest of the table pointing at the handler that returns 0.
GT_FUNCTION(0x08B613D8u, func_08B613D8, Word, (Game &, u32 a0)) {
    const u32 index = (a0 & 0x3Du) - 0x8u;
    if (index >= 0x35u) {
        return 0u;
    }
    const u32 results[0x35] = {
        0x08CB5AB4u, 0x0u,        0x0u,        0x0u,        0x08CB5AC8u, 0x0u,        0x0u,        0x0u,        0x08CB5AACu, 0x08CB5AB0u,
        0x0u,        0x0u,        0x08CB5AC0u, 0x08CB5AC4u, 0x0u,        0x0u,        0x08CB5AB8u, 0x0u,        0x0u,        0x0u,
        0x08CB5ACCu, 0x0u,        0x0u,        0x0u,        0x0u,        0x0u,        0x0u,        0x0u,        0x0u,        0x0u,
        0x0u,        0x0u,        0x0u,        0x0u,        0x0u,        0x0u,        0x0u,        0x0u,        0x0u,        0x0u,
        0x08CB5AACu, 0x0u,        0x0u,        0x0u,        0x08CB5AC0u, 0x0u,        0x0u,        0x0u,        0x08CB5ABCu, 0x0u,
        0x0u,        0x0u,        0x08CB5AA8u,
    };
    return results[index];
}

// 0x08B61484(stream, position, remaining): feeds [position, position + remaining) to func_08B7E89C until it consumed
// everything. A -1 answer asks func_08B77D40, whose word at +0 must be 4 to go on, otherwise the loop ends.
// v0 = total - the bytes still unconsumed.
GT_FUNCTION(0x08B61484u, func_08B61484, Word, (Game &game, u32 stream, u32 position, u32 remaining)) {
    const u32 total = remaining;
    Frame frame(game, 0x20u);
    for (;;) {
        const u32 consumed = func_08B7E89C(game, stream, position, remaining);
        if (consumed == 0xFFFFFFFFu) {
            if (*Ptr<u32>{func_08B77D40(game)} != 4u) break;
        } else {
            remaining -= consumed;
            position += consumed;
            if (remaining == 0u) break;
        }
    }
    return total - remaining;
}

GT_FUNCTION(0x08B6151Cu, func_08B6151C, Void, (Game &game, Ptr<Object_08B6151C> a0)) {
    a0->f4 = 0u;
    a0->f0 = 0u;
}

GT_FUNCTION(0x08B61528u, func_08B61528, Void, (Game &game, Ptr<Object_08B61528> a0)) {
    a0->f4 = 0u;
    a0->f0 = 0u;
}

GT_FUNCTION(0x08B61534u, func_08B61534, Word, (Game &game, Ptr<u32> a0)) {
    return *a0 != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08B61540u, func_08B61540, Word, (Game &game, Ptr<Object_08B61540> self, u32 name, u32 mode)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_08B77F84_2> handle = func_08B613D8(game, mode);
    Ptr<Object_08B61540> result = 0u;
    if (handle != 0u && func_08B61534(game, pointer_cast<u32>(self)) == 0u) {
        const Ptr<Object_08B6197C_1> file = func_08B78040(game, name, handle);
        self->f0 = file;
        if (file != 0u) {
            self->f4 = 1u;
            if (name == 0u) func_08B7B3C0(game, file, 0u, 2u, 0u);
            result = self;
        }
    }
    return result;
}

GT_FUNCTION(0x08B61664u, func_08B61664, Word, (Game &game, Ptr<Object_08B61664> self)) {
    return func_08B7831C(game, self->f0);
}

GT_FUNCTION(0x08B6166Cu, func_08B6166C, Word, (Game &game, Ptr<Object_08B6166C> self)) {
    return self->f0;
}

GT_FUNCTION(0x08B61708u, func_08B61708, Void, (Game &game, Ptr<Object_08B61528> a0)) {
    func_08B61674(game, pointer_cast<Object_08B61674>(a0));
}

GT_FUNCTION(0x08B61710u, func_08B61710, Word, (Game &game, u32 a0)) {
    return func_08B61674(game, a0);
}

GT_FUNCTION(0x08B61974u, func_08B61974, Word, (Game &game, Ptr<Object_08B61974> self)) {
    return func_08B7807C(game, self->f0);
}

GT_FUNCTION(0x08B61BC8u, func_08B61BC8, Void, (Game &game, Ptr<u32> self)) {
    *self = 0u;
}

GT_FUNCTION(0x08B61BD0u, func_08B61BD0, Word, (Game &)) {
    return 0u;
}

// 0x08B61E98 (a0 = a size): an allocation of size + 0x50 bytes (0x08B35DA0); when it fails the interrupts are suspended (0x08C7A888, the state
// kept at 0x08D6E198) and, for sizes up to 0x200 + 0x50, the first clear bit of the pool mask at 0x08D6E194 gives a 0x200-byte pool block at
// 0x08D6E1A0 + 512 * bit (the bit is set); the interrupts are restored (0x08C7A8A8) and without a block 0x08B6459C runs. A block is counted
// (the word +4 of 0x08B62100()), cleared (0x08B36018(block, 0, 0x50)) and block + 0x50 is returned.
GT_FUNCTION(0x08B61E98u, func_08B61E98, Word, (Game &game, u32 size)) {
    Frame frame(game, 0x10u);
    const u32 total = size + 0x50u;
    Ptr<Object_08B61E98_block> block = static_cast<u32>(gt_libc_malloc(game, total));
    if (block == 0u) {
        const u32 state = call_address(game, 0x08C7A888u, {}).v0;
        put(game, 0x08D6E198u, state);
        if (total < 0x201u) {
            const u32 mask = word(game, 0x08D6E194u);
            u32 remaining = mask;
            u32 bit = 0u;
            while ((remaining & 1u) != 0u) {
                ++bit;
                if (bit == 0x20u) break;
                remaining >>= 1;
            }
            if (bit != 0x20u) {
                put(game, 0x08D6E194u, mask | (1u << bit));
                block = 0x08D6E1A0u + (bit << 9);
            }
        }
        call_address(game, 0x08C7A8A8u, {state});
        if (block == 0u) {
            return static_cast<u32>(func_08B6459C(game));
        }
    }
    const Ptr<Object_08B61E98_counters> counters = func_08B62100(game);
    counters->f4 += 1u;
    gt_libc_memset(game, address_of(block->f0), 0u, 0x50u);
    return block + 0x50u;
}

GT_FUNCTION(0x08B61FC0u, func_08B61FC0, Void, (Game &game, u32 a0)) {
    func_08B64654(game, a0);
}

GT_FUNCTION(0x08B6202Cu, func_08B6202C, Void, (Game &game)) {
    put(game, 0x08CE0E04u, 0u);
}

GT_FUNCTION(0x08B62178u, func_08B62178, Word, (Game &game)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, 0x08CE0E04u);
    return kept_v1 == 0u ? 0x08D721A8u : 0u;
}

// 0x08B62198 (a0 = a block pointer): func_08B62100(a0) answers the list, and the block is a0 - 0x30. Its magic word
// at +0x30 is 0x432B2B00 with 0x474E5543 at +0x34 for a counted block: its count at +0x14 steps away from zero
// (count + 1, or 1 - count when negative), the list's word at +4 drops by one, and unless the block is already the
// list's head it is linked in (+0x10 = the old head, the head becomes the block). v0 = the block's word at +0x28.
// A block that is not the head and whose list is null links itself in and answers 0; anything else calls
// func_08B6459C.
GT_FUNCTION(0x08B62198u, func_08B62198, Word, (Game &game, u32 argument_value)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_08B62198_list> list = func_08B62100(game);
    const Ptr<Object_08B62198_block> block = argument_value - 0x30u;
    const Ptr<Object_08B62198_block> head = list->f0;
    if (block->f30 == 0x432B2B00u && block->f34 == 0x474E5543u) {
        const s32 count = signed_of(block->f14);
        block->f14 = count < 0 ? 1u - static_cast<u32>(count) : static_cast<u32>(count) + 1u;
        list->f4 -= 1u;
        if (head != block) {
            block->f10 = head;
            list->f0 = block;
        }
        return block->f28;
    }
    if (head == 0u) {
        list->f0 = block;
        return 0u;
    }
    return static_cast<u32>(func_08B6459C(game));
}

GT_FUNCTION(0x08B62260u, func_08B62260, Void, (Game &game)) {
    constexpr u32 kClassLow = 0x432B2B00u;
    constexpr u32 kClassHigh = 0x474E5543u;
    Ptr<Object_08B733F0> exception = 0u;
    {
        Frame frame(game, 0x10u);
        const Ptr<Object_08B62178_result> top = func_08B62178(game);
        const Ptr<Object_08B62260_header> header = top->f0;
        if (header == 0u) return;

        if (word(game, header + 0x30u) != kClassLow || word(game, header + 0x34u) != kClassHigh) {
            // Another language's exception: it cannot be stacked, so the stack is empty now.
            top->f0 = 0u;
        } else {
            const s32 handlers = static_cast<s32>(header->f14);
            if (handlers < 0) {
                // It was rethrown: count towards zero, and only leave the stack; the new throw owns the object.
                const s32 left = handlers + 1;
                header->f14 = static_cast<u32>(left);
                if (left == 0) {
                    const Ptr<Object_08B62260_header> next = header->f10;
                    top->f0 = next;
                }
                return;
            }
            const s32 left = handlers - 1;
            if (left < 0) {
                (void)func_08B6459C(game);
                return;
            }
            if (left > 0) {
                header->f14 = static_cast<u32>(left);
                return;
            }
            top->f0 = header->f10;
        }
        exception = address_of(header->f30);
    }
    func_08B733F0(game, exception);
}

GT_FUNCTION(0x08B62318u, func_08B62318, Word, (Game &game)) {
    Ptr<Object_08B62318_answer> answer = 0u;
    {
      Frame frame(game, 0x10u);
      {
          const Ptr<Object_08B62318_answer> result = func_08B62100(game);
          answer = result;
      }
  }
    return answer->f4 != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08B6233Cu, func_08B6233C, Word, (Game &game, u32 self)) {
    return word(game, self + 0xFFFFFFF8u);
}

// func_08AD9738 with other constants:
GT_FUNCTION(0x08B623ECu, func_08B623EC, Word, (Game &game, u32 a0)) {
    u32 result = 0u;
    result = word(game, 0x08D721B4u);
    put(game, 0x08D721B4u, a0);
    return result;
}

GT_FUNCTION(0x08B623FCu, func_08B623FC, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CDBE58u;
    return func_08B640F4(game, self);
}

GT_FUNCTION(0x08B6240Cu, func_08B6240C, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CDBE58u;
    return func_08B640F4(game, self);
}

GT_FUNCTION(0x08B6241Cu, func_08B6241C, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CDBE58u;
    {
        Frame frame(game, 0x10u);
        func_08B640F4(game, self);
    }
    func_08B64654(game, self);
}

// 0x08B62450 (a0 = index, a1 = a record whose block starts at a1 - 0x30): index >= 2 hands the record's +0xC word to
// 0x08B64564 (which reports and does not return); otherwise the handler at +4 gets a1 + 0x20, and that same pointer is
// the tail call's a0.
GT_FUNCTION(0x08B62450u, func_08B62450, Void, (Game &game, u32 index, u32 base)) {
    const u32 self = base + 0x20u;
    Frame frame(game, 0x10u);
    if (index >= 2u) {
        func_08B64564(game, word(game, base - 0x30u + 0xCu));
        return;
    }
    const u32 handler = word(game, base - 0x30u + 4u);
    if (handler != 0u) call_pointer(game, handler, {self});
    frame.close();
    func_08B61DF4(game, self);
}

// 0x08B6258C: stores the vtable 0x08CDBF58 at *this; v0 = it.
GT_FUNCTION(0x08B6258Cu, func_08B6258C, Word, (Game &game, Ptr<Object_08B6258C> a0)) {
    a0->f0 = 0x08CDBF58u;
    return 0x08CDBF58u;
}

GT_FUNCTION(0x08B6259Cu, func_08B6259C, Word, (Game &game, Ptr<Object_08B6259C> self)) {
    self->f0 = 0x08CDBFA8u;
    return func_08B6258C(game, pointer_cast<Object_08B6258C>(self));
}

GT_FUNCTION(0x08B625ACu, func_08B625AC, Word, (Game &game, Ptr<Object_08B6258C> a0)) {
    a0->f0 = 0x08CDBF58u;
    return 0x08CDBF58u;
}

GT_FUNCTION(0x08B625BCu, func_08B625BC, Void, (Game &game, Ptr<Object_08B6258C> self)) {
    self->f0 = 0x08CDBF58u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B625CCu, func_08B625CC, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CDBF78u;
    return func_08B640F4(game, self);
}

GT_FUNCTION(0x08B625DCu, func_08B625DC, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CDBF78u;
    return func_08B640F4(game, self);
}

GT_FUNCTION(0x08B625ECu, func_08B625EC, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CDBF78u;
    {
        Frame frame(game, 0x10u);
        func_08B640F4(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B62620u, func_08B62620, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CDBF90u;
    return func_08B640F4(game, self);
}

GT_FUNCTION(0x08B62630u, func_08B62630, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CDBF90u;
    return func_08B640F4(game, self);
}

GT_FUNCTION(0x08B62640u, func_08B62640, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CDBF90u;
    {
        Frame frame(game, 0x10u);
        func_08B640F4(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B62674u, func_08B62674, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B6267Cu, func_08B6267C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B62684u, func_08B62684, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B6268Cu, func_08B6268C, Word, (Game &game, Ptr<Object_08B6259C> self)) {
    self->f0 = 0x08CDBFA8u;
    return func_08B6258C(game, pointer_cast<Object_08B6258C>(self));
}

GT_FUNCTION(0x08B6269Cu, func_08B6269C, Void, (Game &game, Ptr<Object_08B6259C> self)) {
    self->f0 = 0x08CDBFA8u;
    {
        Frame frame(game, 0x10u);
        func_08B6258C(game, pointer_cast<Object_08B6258C>(self));
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B626D0u, func_08B626D0, Word, (Game &game, Ptr<Object_08B626D0> self)) {
    self->f0 = 0x08CDBFD8u;
    return func_08B6259C(game, pointer_cast<Object_08B6259C>(self));
}

GT_FUNCTION(0x08B626E0u, func_08B626E0, Word, (Game &game, Ptr<Object_08B626D0> self)) {
    self->f0 = 0x08CDBFD8u;
    return func_08B6259C(game, pointer_cast<Object_08B6259C>(self));
}

GT_FUNCTION(0x08B626F0u, func_08B626F0, Void, (Game &game, Ptr<Object_08B626D0> self)) {
    self->f0 = 0x08CDBFD8u;
    {
        Frame frame(game, 0x10u);
        func_08B6259C(game, pointer_cast<Object_08B6259C>(self));
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B62724u, func_08B62724, Word, (Game &game, Ptr<Object_08B62724> self)) {
    self->f0 = 0x08CDC008u;
    return func_08B6259C(game, pointer_cast<Object_08B6259C>(self));
}

GT_FUNCTION(0x08B62734u, func_08B62734, Word, (Game &game, Ptr<Object_08B62724> self)) {
    self->f0 = 0x08CDC008u;
    return func_08B6259C(game, pointer_cast<Object_08B6259C>(self));
}

GT_FUNCTION(0x08B62744u, func_08B62744, Void, (Game &game, Ptr<Object_08B62724> self)) {
    self->f0 = 0x08CDC008u;
    {
        Frame frame(game, 0x10u);
        func_08B6259C(game, pointer_cast<Object_08B6259C>(self));
    }
    func_08B64654(game, self);
}

// Whether the words at +4 of both objects are equal.
GT_FUNCTION(0x08B6278Cu, func_08B6278C, Word, (Game &game, Ptr<Object_08B6258C> a0, Ptr<Object_08B6278C_1> a1)) {
    const u32 left = a0->f4;
    const u32 right = a1->f4;
    return left == right ? 1u : 0u;
}

// 0x08B627A0: compares the words at +4 of a0 and a1 — equal returns 1; different returns 0 unless a3 is below 4, in
// which case a1's vtable entry at +0x14 is called (a0 = a1, a1 = the original a0) and its result returned.
GT_FUNCTION(0x08B627A0u, func_08B627A0, Word, (Game &game, Ptr<Object_08B627A0> left, Ptr<Object_08B627A0_1> right, u32 a2, u32 a3)) {
    Frame frame(game, 0x10u);
    const bool small = a3 < 4u;
    if (left->f4 == right->f4) {
        return 1u;
    }
    if (!small) {
        low_word_before(game, 0u); return 0u;
    }
    return call_pointer(game, right->f0->f14, {right, left, a2}).v0;
}

// 0x08B63574 (a0 = a format byte, a1 = the object): 0x20 / 0x30 / 0x40 hand a1 to a reader; 0xFF, 0x00, 0x10 and 0x50
// answer 0. For 0x60 / 0x70 the format is reported once, and only if the report's answer differs is it reported again
// and the 0x40 reader tail-called (the comparison is against that answer, not the 0x10 the call overwrote).
GT_FUNCTION(0x08B63574u, func_08B63574, Word, (Game &game, u32 a0, Ptr<Object_08B63574_1> a1)) {
    const u32 type = a0 & 0xFFu;
    if (type == 0xFFu) {
        return 0u;
    }
    Frame frame(game, 0x10u);
    const u32 kind = type & 0x70u;
    switch (kind) {
    case 0x20u: frame.close();
                return func_08B726EC(game, a1);
    case 0x30u: frame.close();
                return func_08B726F4(game, a1);
    case 0x40u: frame.close();
                return func_08B726FC(game, a1);
    case 0x00u:
    case 0x10u:
    case 0x50u: return 0u;
    default: break;
    }
    const u32 reported = static_cast<u32>(func_08B77B04(game));
    if (kind == reported) {
        return 0u;
    }
    func_08B77B04(game);
    frame.close();
    return func_08B726FC(game, a1);
}

GT_FUNCTION(0x08B63648u, func_08B63648, Word, (Game &game, u32 source, Ptr<Object_08B63648_1> a1)) {
    u32 result = 0u;
    u32 value = 0u;
    u32 shift = 0u;
    u32 byte;
    do {
        byte = *Ptr<u8>{source};
        ++source;
        value |= (byte & 0x7Fu) << (shift & 31u);
        shift += 7u;
    } while (static_cast<s32>(static_cast<s8>(byte)) < 0);
    if (shift < 0x20u && (byte & 0x40u) != 0u) value |= 0xFFFFFFFFu << (shift & 31u);
    result = source;
    a1->f0 = value;
    return result;
}

// 0x08B637DC (a0 = a text, a1 = the source bytes, a2 = the output record): writes the record's pointer (+0) from a0 through
// 0x08B726FC, reads the first byte of the source through 0x08B63574 and 0x08B636A0 (unless it is 0xFF), then stores the
// bytes at +0x14 and +0x15 and the pointers at +0xC and +0x10 through 0x08B63614 (the length goes to its out slot).
GT_FUNCTION(0x08B637DCu, func_08B637DC, Word, (Game &game, Ptr<Object_08B63574_1> text, Ptr<Object_08B637DC_1> src, Ptr<Object_08B637DC_2> dest)) {
    Frame frame(game, 0x30u);
    const Ptr<Object_08B636A0_result> src_next = address_of(src->f1);
    u32 first = 0u;
    if (text != 0u) first = func_08B726FC(game, text);
    dest->f0 = first;
    const u32 lead = static_cast<u32>(src->f0);
    Ptr<Object_08B636A0_result> pos = src_next;
    if (lead != 0xFFu) {
        const u32 mid = func_08B63574(game, lead, text);
        pos = func_08B636A0(game, lead, mid, address_of(src_next->f0), dest + 4u);
    } else {
        dest->f4 = first;
    }
    const u32 nb = static_cast<u32>(pos->f0);
    const Ptr<Object_08B637DC_cursor> pos1 = pos + 1u;
    dest->f14 = nb;
    Ptr<Object_08B637DC_cursor> cursor = pos1;
    if (nb == 0xFFu) {
        dest->fC = 0u;
    } else {
        const Ptr<Object_08B637DC_cursor> end = func_08B63614(game, address_of(pos1->f0), frame.at(0u));
        cursor = end;
        dest->fC = end + word(game, frame.at(0u));
    }
    dest->f15 = static_cast<u32>(cursor->f0);
    const u32 last = func_08B63614(game, address_of(cursor->f1), frame.at(0u));
    dest->f10 = last + word(game, frame.at(0u));
    return last;
}

// 0x08B63924 (a0 = object with a word at +8, a length at +0xC and a kind byte at +0x14, a1 = a count): the kind (0xFF
// means no scaling) selects the scale of the count (kind & 7: 0 and 3 by 4, 2 by 2, 4 by 8; 1 and 5..7 report through
// 0x08B77B04, which the original loops on — this returns after the call) and 0x08B636A0(kind, word +8, word +0xC - scale,
// sp) fills the frame word that answers.
GT_FUNCTION(0x08B63924u, func_08B63924, Word, (Game &game, Ptr<Object_08B63924> self, u32 count)) {
    Frame frame(game, 0x20u);
    const u32 kind = self->f14;
    u32 scale = 0u;
    if (kind != 0xFFu) {
        switch (kind & 7u) {
        case 0u:
        case 3u: scale = count << 2; break;
        case 2u: scale = count << 1; break;
        case 4u: scale = count << 3; break;
        default:
            return static_cast<u32>(func_08B77B04(game));
              // the original loops on the report; it never returns
        }
    }
    func_08B636A0(game, kind, self->f8, self->fC - scale, frame.at(0u));
    return word(game, frame.at(0u));
}

// 0x08B63A70(self, key, value, bias) → 1 when a record matched, 0 when the walk ran out: func_08B63614 decodes the
// handle at self->+0xC - bias - 1 into frame+0, func_08B63924(class, handle) makes the object, func_08B639D8(object,
// key, &value) tests it, and the decode restarts from the answer until one fails.
GT_FUNCTION(0x08B63A70u, func_08B63A70, Word, (Game &game, Ptr<Object_08B63924> self, u32 key, u32 a2, u32 a3)) {
    Frame frame(game, 0x30u);
    put(game, frame.at(0x10u), a2);
    Ptr<u8> current = self->fC - a3 - 1u;
    for (;;) {
        current = func_08B63614(game, current, frame.at(0u));
        const u32 handle = word(game, frame.at(0u));
        if (handle == 0u) {
            return 0u;
        }
        const u32 object = func_08B63924(game, self, handle);
        if (func_08B639D8(game, object, key, frame.at(0x10u)) != 0u) {
            return 1u;
        }
    }
}

} // namespace gt::game
