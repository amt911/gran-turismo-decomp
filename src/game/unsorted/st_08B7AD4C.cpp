// Structured rewrites of functions from 08B7AD4C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D74.hpp"
#include "gt/types/shared.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08B8.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/sound.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Allocates a record (0x08B82260(object, 1, count, packed)) at `base` and stores its packed field (bits 20..30 give e, low
// 20 bits plus bit 20 when e != 0), shifted per the count via 0x08B815E4. Writes two out pointers (t0 / t1): out_a gets
// e != 0 ? offset + e - 0x433 : offset - 0x432; out_b gets e != 0 ? 0x35 - offset : level * 32 - 0x08B815DC(entry[level-1], offset).
// `object` is the allocator. Returns base.
GT_FUNCTION(0x08B81F40u, func_08B81F40, Word, (Game &game, Ptr<Object_08B35E30> object, u32, u32 count, u32 packed, Ptr<u32> out_a, Ptr<u32> out_b)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08B815E4, local_0, 0u);
    GT_LOCAL(Object_08B815E4, local_4, 4u);
    const Saved saved(game.rt, game.ctx, frame, {{17u, 0x14u}, {22u, 0x28u}, {21u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {16u, 0x10u},
                                    {31u, 0x2Cu}});
    const Ptr<Object_08B81630_1> base = func_08B82260(game, object, 1u);
    const Ptr<Object_08B81630_at_> entry = base + 0x14u;
    const u32 e = (packed & 0x7FFFFFFFu) >> 20;
    u32 word4 = packed & 0x000FFFFFu;
    if (e != 0u) word4 |= 0x00100000u;
    local_4.f0 = word4;
    u32 level;
    u32 offset;
    if (count != 0u) {
        local_0.f0 = count;
        offset = func_08B815E4(game, &local_0);
        if (offset == 0u) {
            entry->f0[0u].f0 = local_0.f0;
            const u32 w4 = local_4.f0;
            level = w4 == 0u ? 1u : 2u;
            entry->f4 = w4;
            base->f10 = level;
        } else {
            const u32 shifted_low = (local_4.f0 << ((0u - offset) & 31u)) | local_0.f0;
            entry->f0[0u].f0 = shifted_low;
            const u32 shifted = local_4.f0 >> (offset & 31u);
            level = shifted == 0u ? 1u : 2u;
            local_4.f0 = shifted;
            base->f10 = level;
            entry->f4 = shifted;
        }
    } else {
        offset = func_08B815E4(game, &local_4) + 0x20u;
        base->f10 = 1u;
        level = 1u;
        entry->f0[0u].f0 = local_4.f0;
    }
    if (e != 0u) {
        *out_a = offset + e - 0x433u;
        *out_b = 0x35u - offset;
        return base;
    }
    const u32 high_entry = word(game, entry + level * 4u - 4u);
    *out_a = offset - 0x432u;
    const u32 adjusted = func_08B815DC(game, high_entry);
    *out_b = level * 32u - adjusted;
    return base;
}

// Copies `count` (a2) bytes from source (a1) to destination (a0); does nothing when count is zero.
GT_FUNCTION(0x08B83B24u, func_08B83B24, Void, (Game &game, Ptr<u8> destination, Ptr<u8> source, u32 count)) {
    if (count == 0u) return;
    u32 index = 0u;
    do {
        const u32 value = *source;
        index += 1u;
        const u32 more = index < count ? 1u : 0u;
        *destination = value;
        ++source;
        ++destination;
        if (more == 0u) break;
    } while (true);
}

// Calls platform::sas_set_volume(0x08D74100, a, b, c, d, e) when the word at 0x08D740F8 is nonzero, else returns 0x80420100.
GT_FUNCTION(0x08B83F40u, func_08B83F40, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4)) {
    const u32 a = a0;
    const u32 b = a1;
    const u32 c = a2;
    const u32 d = a3;
    const u32 e = a4;
    GT_FRAME(0x10u);
    if (g_08D740F8 == 0u) {
        return;
    }
    platform::sas_set_volume(game, data_08D74100, a, b, c, d, e);
}

// Asks the object's vtable slots +0x78, then +0x90 and +0xAC (each only while the earlier ones answered 0) and returns 1
// when one of them answered non-zero, else 0.
GT_FUNCTION(0x08B8509Cu, func_08B8509C, Word, (Game &game, u32 self)) {
    GT_FRAME(0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    if (call_virtual(game, self, 0x78u, {self}).v0 != 0u) {
        return 1u;
    }
    if (call_virtual(game, self, 0x90u, {self}).v0 != 0u) {
        return 1u;
    }
    if (call_virtual(game, self, 0xACu, {self}).v0 != 0u) {
        return 1u;
    }
    return 0u;
}

// Tail-calls the object's virtual function at vtable slot +0xA0 with the same arguments (the object in a0).
GT_FUNCTION(0x08B85200u, func_08B85200, Word, (Game &game, Ptr<Object_08B85200> self)) {
    const u32 target = self->f0->fA0;
    low_word_before(game, self->f0);
    return call_address(game, target, {self}).v0;
}

// this (a0) has a member at +0x14; holder (a1) holds the object (its word), which must exist (0x08C97BA4 checks otherwise).
// The object's virtual at vtable +0x5C fills a stack record with (record, object); the member takes it (0x08A6A23C) and
// the record is released (0x08A69D68, whose v0 is returned).
GT_FUNCTION(0x08B85860u, func_08B85860, Void, (Game &game, Ptr<Object_08A695FC> a0, Ptr<Object_08B85860_1> holder)) {
    const Ptr<u32> member = address_of(a0->f14);
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A6A23C_1, local_0, 0u);
    const Saved saved(game.rt, game.ctx, frame, {{17u, 0x14u}, {31u, 0x18u}, {16u, 0x10u}});
    const u32 object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0x5Cu, {address_of(local_0), object});
    func_08A6A23C(game, member, &local_0);
    func_08A69D68(game, pointer_cast<u32>(&local_0));
}

} // namespace gt::game
