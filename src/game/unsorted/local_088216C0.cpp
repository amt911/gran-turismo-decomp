// Functions that share the helpers of this file.
#include "gt/functions/0882.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

GuestResult own_call_virtual(Game &game, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(game, object);
    const u32 function = word(game, table + offset);
    low_word_before(game, table);
    return call_address(game, function, arguments);
}

void copy_block(Runtime &rt, u32 to, u32 from) {
    for (u32 i = 0; i < 0xEDu; ++i) put8(rt, to + i, static_cast<u8>(u8_at(rt, from + i)));
}

void release_member(Game &game, u32 member) {
    if (member == 0u) return;
    u32 old = word(game, member + 4u);
    put(game, member + 4u, old - 1u);
    if (old != 1u) return;
    own_call_virtual(game, member, 8u, {member});
    old = word(game, member + 8u);
    put(game, member + 8u, old - 1u);
    if (old != 1u) return;
    own_call_virtual(game, member, 0xCu, {member});
}

s32 signed_square12(s32 value) {
    const s32 square = (static_cast<s32>(static_cast<u32>(value) * static_cast<u32>(value)) >> 12);
    return value < 0 ? -square : square;
}

} // namespace

// 0x088216C0 (a1 = mode, a2 = provider): with a1 > 0, builds the list from 0x08A98A70 / 0x08A98674(a2), walks its entries calling each one's
// virtual +0x84 / +0x50 and appending the result to a second list, then (unless a1 == 1 or the provider's virtual +0x3C is zero) re-reads the
// entries through 0x08821558. v0 = the last call's result (unchanged when a1 <= 0).
GT_FUNCTION(0x088216C0u, adhoc_init_01D3BC_sortCarCodeListByPower, Void, (Game &game, u32, s32 mode, u32 provider)) {
    Frame frame(game, 0x70u);
    put(game, frame.at(0x30u), provider);
    if (mode <= 0) return;
    func_08A98A70(game, frame.at(0x10u));
    func_08A98674(game, frame.at(0x14u), word(game, frame.at(0x30u)));
    for (u32 index = 0;; ++index) {
        u32 list = word(game, frame.at(0x14u));
        if (list == 0u) gt_core_null_object_check(game);
        const u32 begin = word(game, list + 0x14u);
        const u32 end = word(game, list + 0x18u);
        if (!(index < static_cast<u32>(static_cast<s32>(end - begin) >> 2))) break;
        list = word(game, frame.at(0x14u));
        if (list == 0u) gt_core_null_object_check(game);
        own_call_virtual(game, list, 0x84u, {frame.at(0xCu), list, index});
        u32 entry = word(game, frame.at(0xCu));
        if (entry == 0u) gt_core_null_object_check(game);
        const GuestResult size = own_call_virtual(game, entry, 0x50u, {entry});
        const u32 size_low = size.v0;
        const u32 size_high = size.v1;
        gt_core_holder_destroy(game, frame.at(0xCu));
        func_088A79AC(game, frame.at(0x1Cu), 0u);
        func_08857EE4(game, frame.at(0x18u), frame.at(0x1Cu), 0u);
        entry = word(game, frame.at(0x18u));
        if (entry == 0u) gt_core_null_object_check(game);
        const u32 resolved = func_08854678(game, entry);
        func_088A58A4(game, resolved, 0u, size_low, size_high);
        func_088A6FB4(game, resolved);
        u32 results = word(game, frame.at(0x10u));
        if (results == 0u) gt_core_null_object_check(game);
        results += 0x14u;
        const u32 write = word(game, results + 4u);
        const u32 limit = word(game, results + 8u);
        if (write == limit) {
            func_08B8A03C(game, results, write, frame.at(0x18u));
        } else {
            if (write != 0u) {
                func_08A76ABC(game, write, frame.at(0x18u));
                put(game, results + 4u, word(game, results + 4u) + 4u);
            } else {
                put(game, results + 4u, 4u);
            }
        }
        gt_core_holder_destroy(game, frame.at(0x18u));
        func_088A7548(game, frame.at(0x1Cu));
    }
    const u32 view = frame.at(8u);
    func_08A983E8(game, view, frame.at(0x10u));
    u32 flag = 1u;
    if (mode != 1) {
        const u32 queried = word(game, word(game, frame.at(0x30u)) + 4u);
        if (queried == 0u) gt_core_null_object_check(game);
        flag = own_call_virtual(game, queried, 0x3Cu, {queried}).v0 != 0u ? 1u : 0u;
    }
    func_08821558(game, view, 0x088212F8u, flag);
    gt_core_holder_destroy(game, view);
    for (u32 index = 0;; ++index) {
        u32 list = word(game, frame.at(0x10u));
        if (list == 0u) gt_core_null_object_check(game);
        const u32 begin = word(game, list + 0x14u);
        const u32 end = word(game, list + 0x18u);
        if (!(index < static_cast<u32>(static_cast<s32>(end - begin) >> 2))) break;
        list = word(game, frame.at(0x10u));
        if (list == 0u) gt_core_null_object_check(game);
        const u32 slot = index << 2;
        func_088547C4(game, frame.at(4u), word(game, list + 0x14u) + slot);
        const u32 target = word(game, frame.at(4u));
        if (target == 0u) gt_core_null_object_check(game);
        const u32 resolved = func_08854678(game, target);
        const u32 resolved_2 = gt_core_holder_destroy(game, frame.at(4u)); // s1 takes the result of 0x08854678 in the delay slot
        (void)resolved_2;
        const u32 owner = word(game, frame.at(0x14u));
        if (owner == 0u) gt_core_null_object_check(game);
        const u64 pair = CarParameter_car_code(game, resolved);
        adhoc_new_long_object(game, frame.at(0u), 0u, static_cast<u32>(pair), static_cast<u32>(pair >> 32));
        const u32 destination = word(game, owner + 0x14u) + slot;
        if (destination != frame.at(0u)) gt_core_holder_reset(game, destination, word(game, frame.at(0u)));
        gt_core_holder_destroy(game, frame.at(0u));
    }
    gt_core_holder_destroy(game, frame.at(0x14u));
    gt_core_holder_destroy(game, frame.at(0x10u));
}

GT_FUNCTION(0x08AE8A1Cu, func_08AE8A1C, Void, (Game &game, u32 object, u32 params)) {
    Frame frame(game, 0x50u);
    s32 t2 = 0;
    const s32 flags = s16_at(game, params + 2u);
    const u32 table = word(game, object + 0x10u); // t0
    s32 scale = s16_at(game, object + 0x40u); // a3
    const u32 extra = word(game, table + 0x10u);   // t1
    if ((flags & 0x10) != 0) scale = (static_cast<s32>(static_cast<u32>(scale) * static_cast<u32>(s16_at(game, params + 8u))) >> 12);
    if (word(game, table + 0x14u) == 1u) {
        t2 = s8_at(game, object + 0xBu);
        const u32 row = table + static_cast<u32>(t2) * 6u;
        scale = (static_cast<s32>(static_cast<u32>(scale) * static_cast<u32>((static_cast<s32>(u8_at(game, row + 0x3Au))))) >> 7);
        scale = (static_cast<s32>(static_cast<u32>(scale) * static_cast<u32>((static_cast<s32>(u8_at(game, row + 0x3Bu))))) >> 7);
        scale = (static_cast<s32>(static_cast<u32>(scale) * static_cast<u32>((static_cast<s32>(u8_at(game, extra + static_cast<u32>(t2) + 0xD4u))))) >> 7);
    }
    s32 x = scale;
    if ((flags & 4) != 0) x = (static_cast<s32>(static_cast<u32>(scale) * static_cast<u32>(s16_at(game, params + 4u))) >> 12);
    s32 y = scale;
    if ((flags & 8) != 0) y = (static_cast<s32>(static_cast<u32>(scale) * static_cast<u32>(s16_at(game, params + 6u))) >> 12);
    const s32 half_x = s16_at(game, object + 0x48u);
    const s32 half_y = s16_at(game, object + 0x4Au);
    const s32 mode = s8_at(game, object + 0x50u);
    x = (static_cast<s32>(static_cast<u32>(x) * static_cast<u32>(half_x)) >> 12);
    y = (static_cast<s32>(static_cast<u32>(y) * static_cast<u32>(half_y)) >> 12);
    s32 first = x;
    if (mode == 1) first = signed_square12(x);
    put(game, frame.at(4u), static_cast<u32>(first));
    s32 second = y;
    if (mode == 1) second = signed_square12(y);
    put(game, frame.at(8u), static_cast<u32>(second));
    s32 position = s16_at(game, object + 0x42u); // s0
    if ((flags & 0x20) != 0) position += s16_at(game, params + 0xAu);
    if (word(game, table + 0x14u) == 1u) {
        const u32 row = table + static_cast<u32>(t2) * 6u;
        position += (static_cast<s32>(u8_at(game, row + 0x3Cu)) - 0x40) << 4;
    }
    const u32 byte_flags = u8_at(game, extra + 0x11u); // s4 / s1
    if ((byte_flags & 0xCu) != 0u) {
        const s32 base = static_cast<s32>(func_08AE69A0(game, extra + 0x70u, 5u));
        position -= base;
        if ((byte_flags & 4u) != 0u) position = 0x2000 - position;
        if ((byte_flags & 8u) != 0u) position = 0;
        position += base;
    }
    put(game, frame.at(0u), byte_flags);
    put(game, frame.at(0xCu), static_cast<u32>(position));
    s32 limit = 0x1000;
    if ((flags & 0x1000) != 0) limit = s16_at(game, params + 0x18u);
    const u32 count_byte = u8_at(game, object + 0x36u); // t0 / a3
    put(game, frame.at(0x10u), static_cast<u32>(limit));
    put(game, frame.at(0x24u), static_cast<u32>(static_cast<s32>(static_cast<s8>(count_byte))));
    put(game, frame.at(0x20u), 0u);
    s32 a0 = s16_at(game, object + 0x44u);
    s32 a1 = s16_at(game, object + 0x46u);
    if ((flags & 0x40) != 0) a0 = (static_cast<s32>(static_cast<u32>(a0) * static_cast<u32>(s16_at(game, params + 0xCu))) >> 12);
    if ((flags & 0x80) != 0) a1 = (static_cast<s32>(static_cast<u32>(a1) * static_cast<u32>(s16_at(game, params + 0xEu))) >> 12);
    s32 a2 = a0;
    if (mode == 1) a2 = signed_square12(a0);
    put(game, frame.at(0x14u), static_cast<u32>(a2));
    a2 = a1;
    if (mode == 1) a2 = signed_square12(a1);
    put(game, frame.at(0x18u), static_cast<u32>(a2));
    s32 count = static_cast<s8>(count_byte);
    if (count <= 0) return;
    u32 cell = object + 0x30u; // s0
    for (s32 i = 0; i < count; ) {
        const s32 id = s16_at(game, cell + 8u);
        cell += 2u;
        if (id >= 0) {
            put(game, frame.at(0x1Cu), static_cast<u32>(i));
            func_08AEF874(game, static_cast<u32>(id), 4u, frame.at(0u), 0u);
            count = static_cast<s8>(u8_at(game, object + 0x36u));
        }
        ++i;
        if (!(i < count)) break;
    }
}

// 0x08B23454 (a0 = destination block of 0xED bytes, a1 = source {+4 = provider, +8 = flag}): asks the provider (virtual +8) for a block
// (a null provider: the empty block 0x08B215B8), passes it through 0x08B22E94 when the flag is set, and copies the result to a0.
// v0 = a0.
GT_FUNCTION(0x08B23454u, func_08B23454, Word, (Game &game, u32 destination, u32 source)) {
    Frame frame(game, 0x4C0u);
    const u32 provider = word(game, source + 4u);
    const u32 shaped = frame.at(0xEEu); // s1
    if (provider != 0u) {
        own_call_virtual(game, provider, 8u, {frame.at(0x2D0u), provider});
        copy_block(game, frame.at(0x1DCu), frame.at(0x2D0u));
        const u32 flag = word(game, source + 8u);
        if (flag == 0u) {
            copy_block(game, destination, frame.at(0x1DCu));
            return destination;
        }
        func_08B22E94(game, frame.at(0x3C0u), frame.at(0x1DCu), flag);
        copy_block(game, frame.at(0u), frame.at(0x3C0u));
        copy_block(game, shaped, frame.at(0u));
    } else {
        func_08B215B8(game, shaped, 0u, 0u, 0u, 0u);
    }
    copy_block(game, destination, shaped);
    return destination;
}

// 0x08BCFAC0 (a1 = object): releases the seven shared members at +0x40, +0x38, +0x2C, +0x24, +0x1C, +0x14, +0xC (in that order), then a tail
// call of 0x08B64654(a1). A null a1 returns at once.
GT_FUNCTION(0x08BCFAC0u, func_08BCFAC0, Void, (Game &game, u32, u32 object)) {
    if (object == 0u) return;
    {
        Frame frame(game, 0x10u);
        static constexpr u32 offsets[] = {0x40u, 0x38u, 0x2Cu, 0x24u, 0x1Cu, 0x10u + 4u, 0xCu};
        for (const u32 offset : offsets) release_member(game, word(game, object + offset));
    }
    func_08B64654(game, object);
}

} // namespace gt::game
