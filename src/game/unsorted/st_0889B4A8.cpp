// Structured rewrites of functions from 0889B4A8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0889B4A8 {

using namespace gt::game::structured;

namespace {

// Four predicates on the pair (first, second), packed as one byte: bit 0 comes from the first result itself, bits 1-3 say which others answered.
static u32 pair_flags_031(Runtime &rt, AllegrexContext &ctx, u32 first, u32 second) {
    const u32 base = call(rt, ctx, 0x088A4570u, {first, second});
    const u32 bit_1 = call(rt, ctx, 0x088A45B0u, {first, second}) != 0u ? 2u : 0u;
    const u32 bit_2 = call(rt, ctx, 0x088A45F0u, {first, second}) != 0u ? 4u : 0u;
    const u32 bit_3 = call(rt, ctx, 0x088A36C0u, {first, second}) != 0u ? 8u : 0u;
    return base | bit_1 | bit_2 | bit_3;
}

// Copies two shared pointers ({object, control block} each) from `from` to `to`, retaining both blocks.
static void copy_shared_pair_031(Runtime &rt, AllegrexContext &ctx, u32 to, u32 from) {
    for (u32 offset = 0u; offset < 0x10u; offset += 8u) {
        put(rt, to + offset, word(rt, from + offset));
        const u32 block = word(rt, from + offset + 4u);
        put(rt, to + offset + 4u, block);
        retain_block(rt, ctx, block);
    }
}

} // namespace

// Sets the owner's selector (+0x4C) from the source, blends the two selected slots at the source's weight into a temporary,
// copies the temporary into the owner's block at +0x3698 and destroys its entries, last first.
void func_0889E534(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0), source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x100u);
    const u32 selector = owner + 0x4Cu;
    call(rt, ctx, 0x08B1C218u, {selector, word(rt, source + 0x10u)});
    const s32 first_index = s32_at(rt, selector + 8u);
    const s32 second_index = s32_at(rt, selector + 0xCu);
    const u32 first_slot = first_index < 0 ? 0u : owner + static_cast<u32>(first_index) * 0xAD8u + 0x60u;
    const u32 second_slot = second_index < 0 ? 0u : owner + static_cast<u32>(second_index) * 0xAD8u + 0x60u;
    const u32 block = owner + 0x3698u;
    const float weight = float_at(rt, source + 0x20u);
    const u32 blended = frame.at(0u);
    call(rt, ctx, 0x088A0BD8u, {blended, first_slot, second_slot}, {weight});

    const u32 field_8 = word(rt, blended + 8u);
    const u32 field_10 = word(rt, blended + 0x10u);
    const u32 field_14 = word(rt, blended + 0x14u);
    put(rt, block + 8u, field_8);
    put(rt, block + 0xCu, word(rt, blended + 0xCu));
    put(rt, block + 0x10u, field_10);
    put(rt, block + 0x14u, field_14);

    for (u32 i = 0u; i < 4u; ++i) {
        const u32 from = blended + 0x18u + i * 0x1Cu, to = block + 0x18u + i * 0x1Cu;
        const u32 value_18 = word(rt, from + 0x18u);
        const u32 value_4 = word(rt, from + 4u), value_8 = word(rt, from + 8u);
        const u32 value_c = word(rt, from + 0xCu), value_10 = word(rt, from + 0x10u);
        put(rt, to + 4u, value_4);
        put(rt, to + 8u, value_8);
        put(rt, to + 0xCu, value_c);
        put(rt, to + 0x10u, value_10);
        put(rt, to + 0x18u, value_18);
    }
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 from = blended + 0x88u + i * 0x14u, to = block + 0x88u + i * 0x14u;
        const u32 value_10 = word(rt, from + 0x10u);
        const u32 value_4 = word(rt, from + 4u), value_8 = word(rt, from + 8u);
        const u32 value_c = word(rt, from + 0xCu);
        put(rt, to + 4u, value_4);
        put(rt, to + 8u, value_8);
        put(rt, to + 0xCu, value_c);
        put(rt, to + 0x10u, value_10);
    }

    put(rt, blended, 0x08CC2590u);
    put(rt, blended + 4u, 0x08CC26B4u);
    // Virtual slot 0 of each entry; v0 holds the table when the callee starts.
    const auto destroy = [&](u32 entry) {
        const u32 table = word(rt, entry);
        give(ctx, table);
        call(rt, ctx, word(rt, table), {entry});
    };
    for (u32 i = 4u; i != 0u; --i) destroy(blended + 0x88u + (i - 1u) * 0x14u);
    for (u32 i = 4u; i != 0u; --i) destroy(blended + 0x18u + (i - 1u) * 0x1Cu);
}

} // namespace st_0889B4A8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0889B4A8;

// The body shared by 0x0889F010 and 0x0889F1DC.
static void construct_holder_031(Game &game, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    const u32 self = a0, first = a1;
    const u32 source_a = a2, source_b = a3;
    const u32 option = a4 & 0xFFu;
    const u32 skip_last_step = a5 & 0xFFu;
    {
        Frame frame(game, 0x30u);
        put(game, self, 0x08CC2420u);
        copy_shared_pair_031(game.rt, game.ctx, self + 4u, source_a);
        copy_shared_pair_031(game.rt, game.ctx, self + 0x14u, source_b);
        const u32 item = static_cast<u32>(func_08B62344(game, 0x3Cu));
        func_08B28D34(game, item);
        put(game, item + 0x2Cu, 0u);
        put8(game, item + 0x30u, 0u);
        put(game, item + 0x34u, 0u);
        put(game, item + 0x38u, 0u);
        put(game, self + 0x24u, item);
        func_0889C2C0(game, self + 0x28u, first, source_a, source_b, option, self + 0x24u);
        func_08912E08(game, self + 0x30u);
        if (skip_last_step != 0u) return;
    }
    func_08911D80(game, self + 0x30u, self + 0x24u, source_a, first);
}

// Resizes the list at self+0x8E0 to the length the link at self+0x20 asks for, then rebinds the +0x68 objects of the link and of
// the holders at self+0x30, +0x40 and +0x50. Returns 1.
GT_FUNCTION(0x0889B4A8u, func_0889B4A8, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    u32 link = word(game, self + 0x20u);
    if (link != 0u) {
        const u32 owner = word(game, link + 8u);
        if (owner != 0u) {
            const u32 list = self + 0x8E0u;
            const u32 end = word(game, list + 4u);
            const u32 begin = word(game, self + 0x8E0u);
            const u32 wanted = u16_at(game, owner + 0x98u);
            const u32 count = static_cast<u32>(signed_of(end - begin) >> 5);
            put8(game, frame.at(0x1Cu), 0u);
            if (wanted < count) {
                func_08BAC46C(game, list, begin + wanted * 32u, end);
            } else {
                func_08BAC714(game, list, end, wanted - count, frame.at(0u));
            }
        }
    }

    link = word(game, self + 0x20u);
    if (link != 0u) {
        const u32 owner = word(game, link + 8u);
        if (owner != 0u) {
            const u32 child = word(game, owner + 0x68u);
            if (child != 0u) {
                func_08AF93DC(game, word(game, child), child, 0x08C89A88u, 0xEu);
                put(game, child + 4u, self + 0xB0Cu);
            }
        }
    }

    const u32 holder = word(game, self + 0x30u);
    if (holder != 0u) {
        const u32 child = word(game, holder + 0x68u);
        if (child != 0u) {
            func_08AF93DC(game, word(game, child), child, 0u, 0u);
            put(game, child + 4u, self + 0xB14u);
        }
    }

    for (u32 index = 0u; index < 2u; ++index) {
        const u32 entry = word(game, self + 0x40u + index * 0x10u);
        if (entry == 0u) continue;
        const u32 child = word(game, entry + 0x68u);
        if (child != 0u) func_08AF93DC(game, word(game, child), child, 0u, 0u);
    }
}

// Builds a record on the stack from (first, second, x, y, the float) plus the flag bytes of (x, y) and of (y, x), and hands it
// to 0x0889D6B8 together with target (argument 4). Does nothing when target or x is null.
GT_FUNCTION(0x0889D738u, func_0889D738, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3, u32 target, float amount)) {
    const u32 first = a0, second = a1;
    const u32 x = a2, y = a3;
    Frame frame(game, 0x50u);
    if (target == 0u) return first;
    put(game, frame.at(0u), first);
    put(game, frame.at(4u), second);
    put_float(game, frame.at(0x10u), amount);
    put(game, frame.at(8u), x);
    put(game, frame.at(0xCu), y);
    put8(game, frame.at(0x14u), 0u);
    put8(game, frame.at(0x15u), 0u);
    if (x == 0u) return first;
    put8(game, frame.at(0x14u), pair_flags_031(game.rt, game.ctx, x, y));
    if (y != 0u) put8(game, frame.at(0x15u), pair_flags_031(game.rt, game.ctx, y, x));
    return func_0889D6B8(game, target, frame.at(0u));
}

// Creates a locked-heap object with room for `count` 8-byte slots and stores it in out[0]; out[1] gets the address of a
// lazily initialised static at 0x08D75F00.
GT_FUNCTION(0x0889DA58u, func_0889DA58, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 out = a0, count = a1;
    constexpr u32 guard = 0x08D75EF8u, holder = 0x08D75F00u;
    Frame frame(game, 0x10u);
    const u32 object = static_cast<u32>(func_08B62344(game, 0x34u));
    func_08B28DCC(game, object);
    put(game, object + 0x2Cu, count);
    put(game, object + 0x28u, 0u);
    put(game, object + 0x30u, 0u);
    gt_libc_page_heap_heap_lock(game, object);
    const u32 slots = word(game, object + 0x2Cu);
    if (slots != 0u) {
        const u32 table = static_cast<u32>(func_08B6461C(game, slots * 8u));
        put(game, object + 0x28u, table);
    }
    gt_libc_page_heap_heap_unlock(game, object);
    put(game, out, object);
    if (s8_at(game, guard) == 0 && static_cast<u32>(func_08B6441C(game, guard)) != 0u) {
        put(game, holder, 0x08CC23F0u);
        func_08B64494(game, guard);
    }
    put(game, out + 4u, holder);
}

// Constructor: (self, first, source_a, source_b, option, skip_last_step). Keeps two shared pointers from each source and a
// new 0x3C-byte object at self+0x24, then starts self+0x30.
GT_FUNCTION(0x0889F010u, func_0889F010, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5)) {
    construct_holder_031(game, a0, a1, a2, a3, a4, a5);
}

// Constructor: (self, first, source_a, source_b, option, skip_last_step). Same code as 0x0889F010.
GT_FUNCTION(0x0889F1DCu, func_0889F1DC, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5)) {
    construct_holder_031(game, a0, a1, a2, a3, a4, a5);
}

// Interpolates entry `index` of the two tables of self (+8 and +0xC) with the weights self+0x10 / +0x14 into the two outputs;
// when the entries' type bytes differ, the second table's values are copied instead. Returns that type byte.
GT_FUNCTION(0x088A045Cu, func_088A045C, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 self = a0, index = a1;
    const u32 out_vector = a2, out_triple = a3;
    Frame frame(game, 0x60u);
    const u32 offset = index * 32u + 0x4F0u;
    const u32 entry_b = word(game, self + 0xCu) + offset;
    const u32 table_a = word(game, self + 8u);
    put(game, frame.at(0x30u), out_vector);
    const u32 entry_a = table_a + offset;
    put(game, frame.at(0x34u), out_triple);
    const u32 key_b = entry_b + 8u, key_a = entry_a + 8u;
    if (u8_at(game, key_a + 0x1Cu) != u8_at(game, key_b + 0x1Cu)) {
        func_08BAD978(game, frame.at(0x30u), key_b);
        func_08BAD950(game, frame.at(0x34u), entry_b + 0x18u);
    } else {
        for (u32 i = 0u; i < 4u; ++i) put(game, frame.at(i * 4u), word(game, key_a + i * 4u));
        for (u32 i = 0u; i < 4u; ++i) put(game, frame.at(0x10u + i * 4u), word(game, key_b + i * 4u));
        const float blend = float_at(game, self + 0x14u);
        func_08B4FBBC(game, frame.at(0x20u), frame.at(0u), frame.at(0x10u), blend);
        for (u32 i = 0u; i < 4u; ++i) {
            const u32 value = word(game, frame.at(0x20u + i * 4u));
            put(game, word(game, frame.at(0x30u)) + i * 4u, value);
        }
        const float weight_b = float_at(game, self + 0x14u);
        const float weight_a = float_at(game, self + 0x10u);
        for (u32 i = 0u; i < 3u; ++i) {
            const float from_a = float_at(game, entry_a + 0x18u + i * 4u);
            const float from_b = float_at(game, entry_b + 0x18u + i * 4u);
            const u32 out = word(game, frame.at(0x34u));
            put_float(game, out + i * 4u, psp_mul(weight_a, from_a) + psp_mul(weight_b, from_b));
        }
    }
    return u8_at(game, key_b + 0x1Cu);
}

// Restarts the object that entry `index` of the s16 table (self+0x10) names, if its enable byte is set and its virtual
// +0x7C agrees; the list at self+0x54 is told before and after.
GT_FUNCTION(0x088A1BC8u, func_088A1BC8, Word, (Game &game, u32 a0, u32 a1)) {
    u32 result = 0u;
    const u32 self = a0, index = a1;
    u32 list;
    {
        Frame frame(game, 0x10u);
        const u32 observer = word(game, self + 0x50u);
        if (observer != 0u) call_virtual(game, observer, 0x14u, {observer, index});
        const u32 entry_address = word(game, self + 0x10u) + index * 2u;
        const s32 slot = s16_at(game, entry_address);
        if (slot < 0) return entry_address;
        const u32 enabled = u8_at(game, word(game, self + 0xCu) + static_cast<u32>(slot));
        if (enabled == 0u) return enabled;
        const u32 object = word(game, self + 8u) + static_cast<u32>(slot) * 1072u;
        if ((result = call_virtual(game, object, 0x7Cu, {object, static_cast<u32>(slot)}).v0) == 0u) return result;
        func_0894D5F0(game, word(game, self + 0x54u), index);
        call_virtual(game, object, 0xE0u, {object, 0u});
        put(game, object + 0x1E0u, 0u);
        put(game, object + 0x1E4u, 0u);
        list = word(game, self + 0x54u);
    }
    return func_0894D63C(game, list, index);
}

} // namespace gt::game

GT_DECOMP(0x0889E534u, gt::game::st_0889B4A8::func_0889E534, gt::ReturnKind::Word);
