// Functions from 08914000 on, in address order.
#include "gt/functions/0890.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x0891570Cu, func_0891570C, Word, (Game &game, u32 self, u32 a1, u32 a2)) {
    return func_08914268(game, word(game, self), a1, a2);
}

// func_08915714(): rebuilds four pairs of lookup records from two byte tables. For i = 0..3: func_0893A814(0x08CDDA08 + 0x28 * i, 1) and func_0893A814(0x08CDD968 + 0x28 * i, 0); the byte at 0x08CDD988 + 0x28 * i is clamped to 0x32 .. 0xC8. Then for i = 0..3, with the table rows t1 = 0x08CDDA24 + 0x28 * i and t2 = 0x08CDD984 + 0x28 * i (three bytes each) and the 0x84-byte records r1 = 0x08CF1E40 + 0x84 * i and r2 = 0x08CF1C30 + 0x84 * i: memset(r1, 0, 0x84), func_0893A854(r1, 0x08CDDA08 + 0x28 * i, 0; f12 = 0x3CC6F2D5, f13 = t1[0] / 2550.0f), func_0893A8D8(r1, that, 0; f12 = 0x3C5BE3F9, f13 = t1[1] / 2550.0f, f14 = t1[2] / 2550.0f), func_0893A9CC(r1, that) and the same for r2 with t2 and 0x08CDD968 + 0x28 * i.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand and by an independent read-only review, branch targets and delay slots included): `if (value < 0x32u) put8(rt, at, 0x32u);`; `else if (!(value < 0xC9u)) put8(rt, at, 0xFFFFFFC8u);`.
GT_FUNCTION(0x08915714u, func_08915714, Void, (Game &game)) {
    Frame frame(game, 0x40u);
    for (u32 i = 0u; i != 4u; ++i) {
        func_0893A814(game, 0x08CDDA08u + 0x28u * i, 1u);
        func_0893A814(game, 0x08CDD968u + 0x28u * i, 0u);
        const u32 at = 0x08CDD988u + 0x28u * i;
        const u32 value = u8_at(game, at);
        if (value < 0x32u) put8(game, at, 0x32u);
        else if (!(value < 0xC9u)) put8(game, at, 0xFFFFFFC8u);
    }
    const float divisor = std::bit_cast<float>(0x451F6000u);
    const auto fill = [&](u32 record, u32 row, u32 pair) {
        gt_libc_memset(game, record, 0u, 0x84u);
        const float f13 = static_cast<float>(static_cast<s32>(u8_at(game, row))) / divisor;
        func_0893A854(game, record, pair, 0u, std::bit_cast<float>(0x3CC6F2D5u), f13);
        const float g13 = static_cast<float>(static_cast<s32>(u8_at(game, row + 1u))) / divisor;
        const float g14 = static_cast<float>(static_cast<s32>(u8_at(game, row + 2u))) / divisor;
        func_0893A8D8(game, record, pair, 0u, std::bit_cast<float>(0x3C5BE3F9u), g13, g14);
        func_0893A9CC(game, record, pair);
    };
    for (u32 i = 0u; i != 4u; ++i) {
        fill(0x08CF1E40u + 0x84u * i, 0x08CDDA24u + 0x28u * i, 0x08CDDA08u + 0x28u * i);
        fill(0x08CF1C30u + 0x84u * i, 0x08CDD984u + 0x28u * i, 0x08CDD968u + 0x28u * i);
    }
}

GT_FUNCTION(0x08915C38u, func_08915C38, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    u32 returned = 0u;
    bool tail = false;
    u32 result = 0;
    {
        Frame frame(game, 0x10u);
        result = (returned = func_08955300(game, a0, a1));
        const u32 bit = 1u << (u8_at(game, result + 0xE9u) & 31u);
        tail = (bit & 0x00200C02u) != 0u;
        if (!tail) {
            put(game, a2, 0u);
            put(game, a3, 0x3F800000u);  // 1.0f
            returned = 0x00200C02u;
        }
    }
    if (tail) return func_0893BCDC(game, result, a2, a3);
    return returned;
}

// Moves the point at a0 by the vector at a1, with z moved by (a1.z - 1.0f): dst += (src.x, src.y, src.z - 1).
GT_FUNCTION(0x08915CB4u, func_08915CB4, Void, (Game &game, u32 dst, u32 src)) {
    const float step_z = float_at(game, src + 8u) - 1.0f;
    const float x = float_at(game, dst) + float_at(game, src);
    const float y = float_at(game, dst + 4u) + float_at(game, src + 4u);
    const float z = float_at(game, dst + 8u) + step_z;
    put(game, dst, bits_of(x));
    put(game, dst + 8u, bits_of(z));
    put(game, dst + 4u, bits_of(y));
}

// Resets seven (0, 0, 1.0) triples.
GT_FUNCTION(0x08915CF4u, func_08915CF4, Word, (Game &game, u32 entry)) {
    for (u32 index = 0u; index < 7u; ++index) {
        put(game, entry, 0u);
        put(game, entry + 0x4u, 0u);
        put(game, entry + 0x8u, 0x3F800000u);
        entry += 0xCu;
    }
    return 7u;
}

// 0x08915D24 (a0, a1 = two arrays of 12-byte records): seven calls 0x08915CB4(a0 + 12i, a1 + 12i), i = 0..6. v0 = the last answer.
GT_FUNCTION(0x08915D24u, func_08915D24, Void, (Game &game, u32 first, u32 second)) {
    Frame frame(game, 0x20u);
    for (u32 i = 0; i < 7u; ++i) func_08915CB4(game, first + 0xCu * i, second + 0xCu * i);
}

GT_FUNCTION(0x08915D8Cu, func_08915D8C, Word, (Game &game, u32 a0)) {
    return word(game, a0 + 0x10u) == 2u ? 1u : 0u;
}

// func_08916098(this, x): func_0891601C(entry, x, 0) for the entries of the word array +0x14 from func_08915D8C(this) up to func_08915D9C(this).
GT_FUNCTION(0x08916098u, func_08916098, Void, (Game &game, u32 self, u32 x)) {
    Frame frame(game, 0x20u);
    const u32 first = func_08915D8C(game, self);
    const u32 last = func_08915D9C(game, self);
    if (!(static_cast<s32>(first) < static_cast<s32>(last))) return;
    const u32 count = last - first;
    for (u32 k = 0u; k != count; ++k)
        (void)func_0891601C(game, word(game, self + 20u + 4u * first + 4u * k), x, 0u);
}

GT_FUNCTION(0x08916124u, func_08916124, Void, (Game &game, u32 self, u32 value)) {
    put(game, self + 4u, value);
}

GT_FUNCTION(0x0891612Cu, func_0891612C, Void, (Game &game, u32 a0)) {
    put(game, a0 + 0u, 0u);
    put(game, a0 + 4u, 0u);
}

GT_FUNCTION(0x08916178u, func_08916178, Void, (Game &)) {
}

GT_FUNCTION(0x08916180u, func_08916180, Void, (Game &)) {
}

// func_08916188 / func_08916194(...): func_08916124 / func_0891612C(0x08CF205C, ...) (tail call).
GT_FUNCTION(0x08916188u, func_08916188, Void, (Game &game, u32, u32 a1)) {
    func_08916124(game, 0x08CF205Cu, a1);
}

GT_FUNCTION(0x08916194u, func_08916194, Void, (Game &game)) {
    func_0891612C(game, 0x08CF205Cu);
}

// func_089161A0(-, -, i, value): the byte table at 0x08CF205C, entry i + 8.
GT_FUNCTION(0x089161A0u, func_089161A0, Void, (Game &game, u32, u32, u32 a2, u32 a3)) {
    constexpr u32 kByteSlots = 0x08CF205Cu;
    put8(game, a2 + kByteSlots + 0x8u, static_cast<u8>(a3));
}

GT_FUNCTION(0x089161C8u, func_089161C8, Void, (Game &)) {
}

GT_FUNCTION(0x089161D0u, func_089161D0, Void, (Game &game, u32, u32 a1)) {
    func_08916138(game, 0x08CF205Cu, a1);
}

GT_FUNCTION(0x089161DCu, func_089161DC, Void, (Game &game, float f0, float f1)) {
    put(game, 0x08CF205Cu + 0x14u, bits_of(f1));
    put(game, 0x08CF205Cu + 0x10u, bits_of(f0));
}

// Sets a three-float vector under the object's lock.
GT_FUNCTION(0x089162F0u, func_089162F0, Word, (Game &game, u32 self, u32 source)) {
    const u32 lock = self + 0x38u;
    {
        Frame frame(game, 0x10u);
        gt_libc_page_heap_heap_lock(game, lock);
        put(game, self + 0x1Cu, word(game, source));
        put(game, self + 0x1Cu + 0x4u, word(game, source + 0x4u));
        put(game, self + 0x1Cu + 0x8u, word(game, source + 0x8u));
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
}

// func_0886B368 with other constants:
GT_FUNCTION(0x08916350u, func_08916350, Word, (Game &game, u32, u32 a1)) {
    return func_089162F0(game, 0x08CF205Cu, a1);
}

GT_FUNCTION(0x08916468u, func_08916468, Void, (Game &game, u32, u32 a1)) {
    func_08916408(game, 0x08CF205Cu, a1);
}

// Function-local statics with inline constructors: func_08916474, func_088CA548, func_088C7F64 (vtable,
// +0x4 = 0) and func_08B200F0, func_08B1F028 (vtable, the byte +0x4 = 1).
GT_FUNCTION(0x08916474u, func_08916474, Word, (Game &game)) {
    u32 kept_v1 = 0u;
    kept_v1 = static_cast<u32>(s8_at(game, 0x08CF2108u));
    if (kept_v1 == 0u) {
        Frame frame(game, 0x10u);
        if (static_cast<u32>(func_08B6441C(game, 0x08CF2108u)) != 0u) {
            if (false) put8(game, 0x08CF2110u + 0x4u, static_cast<u8>(0u));
            else put(game, 0x08CF2110u + 0x4u, 0u);
            put(game, 0x08CF2110u, 0x08CC5840u);
            (void)func_08B64494(game, 0x08CF2108u);
            (void)func_08B77B1C(game, 0x08916A10u);
        }
    }
    return 0x08CF2110u;
}

GT_FUNCTION(0x08916964u, func_08916964, Word, (Game &game)) {
    return func_089167E8(game, 0x08CF205Cu);
}

GT_FUNCTION(0x08916970u, func_08916970, Word, (Game &game)) {
    return func_08916964(game);
}

// Builds the static default object once, then draws the item with it.
GT_FUNCTION(0x08916978u, func_08916978, Void, (Game &game, u32 self, u32 item)) {
    u32 handle = 0u;
    {
        const Frame frame(game, 0x20u);
        if (u8_at(game, 0x08CF2100u) == 0u) {
            if (static_cast<u32>(func_08B6441C(game, 0x08CF2100u)) != 0u) {
                put(game, 0x08CF2118u, 0x08CC5870u);
                func_08B64494(game, 0x08CF2100u);
                func_08B77B1C(game, 0x08916A24u);
            }
        }
        func_089161D0(game, self, word(game, item + 0x1Cu));
        handle = word(game, item + 0x4u);
    }
    func_08AF1DC8(game, handle, 0x08CF2118u, 0x10000u);
}

GT_FUNCTION(0x08916A10u, func_08916A10, Word, (Game &game)) {
    put(game, 0x08CF2110u, 0x08CBF518u);
    return 0x08CBF518u;
}

GT_FUNCTION(0x08916A24u, func_08916A24, Word, (Game &game)) {
    put(game, 0x08CF2118u, 0x08CC1730u);
    return func_08AF20E8(game, 0x08CF2118u);
}

GT_FUNCTION(0x08916A3Cu, func_08916A3C, Word, (Game &game, u32 a0)) {
    u32 result = 0u;
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    answer = word(game, a0 + 0x14u); result = answer;
    kept_v1 = word(game, a0 + 0xCu);
    put(game, a0 + 0x10u, answer);
    put(game, a0 + 0x14u, kept_v1);
    return result;
}

// 0x08916A80 (a0 = object): 0x0890B2F4(a0 + 4), then the byte at +0x14 and the word at +0x10 are cleared; v0 = the call's answer.
GT_FUNCTION(0x08916A80u, func_08916A80, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    result = func_0890B2F4(game, self + 4u);
    put8(game, self + 0x14u, static_cast<u8>(0u));
    put(game, self + 0x10u, 0u);
    return result;
}

GT_FUNCTION(0x08916AB0u, func_08916AB0, Void, (Game &game, u32 a0)) {
    func_0890AFC0(game, a0 + 0x4u);
}

GT_FUNCTION(0x08916AB8u, func_08916AB8, Void, (Game &game, u32 a0)) {
    func_0890AFC0(game, a0 + 4u);
}

// --- 0x08916AC0: the pad status bits of an object written into a flag block -----------------------------------------------
// a0 = this, a1 = object, a2 = a byte. The virtual at +0x5C of the object's vtable answers a status word: bit 0x400 disables and so
// does a zero byte. The virtual at +0x50 answers a flag word whose bits 1, 4, 8, 0x10, 0x20 are written as the five values 2, 7, 3,
// 0xA, 0xB of the block at this + 4 (0x0890B030), then 0x0890AEAC gets (enabled, status & 1) and 0x0890B014's answer for index 2 goes
// to the byte at this + 0x15.
GT_FUNCTION(0x08916AC0u, func_08916AC0, Void, (Game &game, u32 self, u32 object, u32 a2)) {
    const u32 entered = a2 & 0xFFu;
    Frame frame(game, 0x20u);
    const u32 state = self + 4u;
    func_0890AEC4(game);
    const u32 status = call_pointer(game, word(game, word(game, object) + 0x5Cu), {object}).v0;
    const bool enabled = (status & 0x400u) == 0u && entered != 0u;
    const u32 flags = call_pointer(game, word(game, word(game, object) + 0x50u), {object}).v0;
    func_0890B030(game, state, 0u, (flags >> 1) & 1u);
    func_0890B030(game, state, 4u, enabled ? 1u : 0u);
    const auto write_flag = [&](u32 index, u32 mask) {
        func_0890B030(game, state, index, (enabled && (flags & mask) != 0u) ? 1u : 0u);
    };
    write_flag(2u, 1u);
    write_flag(7u, 4u);
    write_flag(3u, 8u);
    write_flag(0xAu, 0x10u);
    write_flag(0xBu, 0x20u);
    func_0890AEAC(game);
    put8(game, self + 0x15u, static_cast<u8>(func_0890B014(game, state, 2u)));
}

// func_08916C58(cache, x) -> the cache node for x's key (virtual +0x24): a hit, else the last node (or the
// tail +0x10) refilled by func_08916AC0(node, x, byte +0x19); the node moves to the front (+0xC), the head /
// tail pointers (+0x10, +0x14) following.
GT_FUNCTION(0x08916C58u, func_08916C58, Word, (Game &game, u32 cache, u32 x)) {
    if (x == 0u) return 0u;
    Frame frame(game, 0x20u);
    const u32 key = call_pointer(game, word(game, word(game, x) + 0x24u), {x}).v0;
    u32 node = word(game, cache + 12u), previous = 0u;
    u32 mark = word(game, cache + 16u);
    while (word(game, node + 12u) != key) {
        if (mark == node || word(game, node) == 0u) {
            (void)func_08916AC0(game, node, x, u8_at(game, cache + 25u));
            mark = word(game, cache + 16u);
            break;
        }
        previous = node;
        node = word(game, node);
    }
    if (mark == node) put(game, cache + 16u, word(game, node));
    if (word(game, cache + 20u) == node) put(game, cache + 20u, word(game, node));
    if (previous != 0u) {
        put(game, previous, word(game, node));
        put(game, node, word(game, cache + 12u));
        put(game, cache + 12u, node);
    }
    put(game, node + 12u, key);
    return node;
}

// func_08917060(this, a, _, d): func_0890AEF0(this + 4, a's +0x1C), then func_0890B00C(this + 4, a's +0x4,
// a's +0x8, &{0x08CC58A8, d}, a's byte +0x28); the local is destroyed with func_08AF484C.
GT_FUNCTION(0x08917060u, func_08917060, Void, (Game &game, u32 self, u32 a, u32, u32 d)) {
    Frame frame(game, 0x20u);
    (void)func_0890AEF0(game);
    put(game, frame.at(0u), 0x08CC58A8u);
    put(game, frame.at(4u), d);
    (void)func_0890B00C(game);
    put(game, frame.at(0u), 0x08CD7310u);
    func_08AF484C(game, frame.at(0u));
}

// func_08917300(container = a0, count = a1 signed): clears +0/+4/+8 and the bytes +0x18/+0x19, then 0x08BDC338
// (container, 0, count, sp + 8) offers a temporary whose second word at sp + 0xC is released (refcount at +4, then
// the virtual 8 and the refcount at +8 with the virtual 0xC) when set; `count` times: a 0x18-byte node
// (0x08B62344, 0x08916A50) and a 0x10-byte reference (0x08B62344) with vtable 0x08CC5890, counts 1/1 and the node at
// +0xC, held at sp+4 by 0x08B8E380(sp + 4, node, node); the pair at container->array + 8*i is swapped for
// (node, reference), the old reference released the same way, the node's word 0 links the previous node, and the
// new node becomes the previous one. +0x14, +0xC and +0x10 end as the last node. v0 is array + 8*(count-1) (the
// temporary's release answer when count <= 0).
GT_FUNCTION(0x08917300u, func_08917300, Void, (Game &game, u32 self, s32 count)) {
    Frame frame(game, 0x40u);
    put8(game, self + 0x19u, 1u);
    put(game, self, 0u);
    put(game, self + 4u, 0u);
    put(game, self + 8u, 0u);
    put8(game, self + 0x18u, 0u);
    put(game, frame.at(8u), 0u);
    put(game, frame.at(0xCu), 0u);
      // 0x08917308; still there after the call when the count is 0 (0x08BDC338 returns at once and leaves v0)
    func_08BDC338(game, self, 0u, static_cast<u32>(count), frame.at(8u));
    const u32 temporary = word(game, frame.at(0xCu));
    if (temporary != 0u) {
        const u32 old = word(game, temporary + 4u);
        put(game, temporary + 4u, old - 1u);
        if (old == 1u) {
            call_pointer(game, word(game, word(game, temporary) + 8u), {temporary});
            const u32 second = word(game, temporary + 8u);
            put(game, temporary + 8u, second - 1u);
            if (second == 1u) (void)call_pointer(game, word(game, word(game, temporary) + 0xCu), {temporary});
        }
    }
    u32 previous = 0u;
    if (count > 0) {
        u32 list = word(game, self);
        for (s32 index = 0; index != count; ++index) {
            const u32 node = static_cast<u32>(func_08B62344(game, 0x18u));
            func_08916A50(game, node);
            put(game, frame.at(0u), node);
            const u32 reference = static_cast<u32>(func_08B62344(game, 0x10u));
            put(game, reference, 0x08CC5890u);
            put(game, reference + 4u, 1u);
            put(game, reference + 8u, 1u);
            put(game, reference + 0xCu, node);
            put(game, frame.at(4u), reference);
            func_08B8E380(game, frame.at(4u), node, node);
            const u32 element = list + static_cast<u32>(index) * 8u;
            const u32 old_element = word(game, element);
            const u32 held_node = word(game, frame.at(0u));
            put(game, frame.at(0u), old_element);
            put(game, element, held_node);
            const u32 held_reference = word(game, frame.at(4u));
            const u32 old_reference = word(game, element + 4u);
            put(game, frame.at(4u), old_reference);
            put(game, element + 4u, held_reference);
            if (old_reference != 0u) {
                const u32 old = word(game, old_reference + 4u);
                put(game, old_reference + 4u, old - 1u);
                if (old == 1u) {
                    call_pointer(game, word(game, word(game, old_reference) + 8u), {old_reference});
                    const u32 second = word(game, old_reference + 8u);
                    put(game, old_reference + 8u, second - 1u);
                    if (second == 1u) {
                        call_pointer(game, word(game, word(game, old_reference) + 0xCu), {old_reference});
                    }
                }
            }
            const u32 base_after = word(game, self);
            put(game, word(game, base_after + static_cast<u32>(index) * 8u), previous);
            list = word(game, self);
            previous = word(game, list + static_cast<u32>(index) * 8u);
        }
    }
    put(game, self + 0x14u, previous);
    put(game, self + 0xCu, previous);
    put(game, self + 0x10u, previous);
}

// func_08917520(out, source) -> out: the matrix from source's +0x4 object (virtuals +0x10 / +0x14 give a
// position and a rotation, func_08B4B114 / func_08B507B8), or identity (func_08B4E648) without it.
GT_FUNCTION(0x08917520u, func_08917520, Word, (Game &game, u32 out, u32 source)) {
    Frame frame(game, 0x30u);
    if (const u32 object = word(game, source + 0x4u); object != 0u) {
        call_pointer(game, word(game, word(game, object) + 0x10u), {object, frame.at(0u)});
        const u32 again = word(game, source + 0x4u);
        call_pointer(game, word(game, word(game, again) + 0x14u), {again, frame.at(12u)});
        (void)func_08B4B114(game, frame.at(12u), out, float_at(game, frame.at(0u)), float_at(game, frame.at(4u)), float_at(game, frame.at(8u)));
        (void)func_08B507B8(game, out);
    } else {
        (void)func_08B4E648(game, out);
    }
    return out;
}

// The inner object's vtable slot 0x54, or 10000.0 without one.
GT_FUNCTION(0x089175C0u, func_089175C0, Float, (Game &game, u32 a0)) {
    const u32 inner = word(game, a0 + 0x4u);
    if (inner == 0u) return 10000.0f;
    const u32 table = word(game, inner);
    const u32 method = word(game, table + 0x54u);
    low_word_before(game, table);
    float_before(game, 10000.0f); return call_address(game, method, {inner}).f0;
}

// Virtual +0x3C of the object at +4; 8.0 when there is none.
GT_FUNCTION(0x089175F4u, func_089175F4, Float, (Game &game, u32 a0)) {
    float result = 0.0f;
    const u32 object = word(game, a0 + 0x4u);
    result = std::bit_cast<float>(0x41000000u);
    if (object == 0u) {
        return result;
    }
    const u32 table = word(game, object);
    const u32 target = word(game, table + 0x3Cu);
    low_word_before(game, table);
    float_before(game, std::bit_cast<float>(0x41000000u)); return call_address(game, target, {object}).f0;
}

// Float property of the member at +4 (virtual slot +0x40), with a constant when there is none.
GT_FUNCTION(0x08917624u, func_08917624, Float, (Game &game, u32 a0)) {
    float result = 0.0f;
    const u32 member = word(game, a0 + 0x4u);
    result = std::bit_cast<float>(0x3A83126Fu);
    if (member == 0u) return result;
    const u32 vtable = word(game, member);
    const u32 method = word(game, vtable + 0x40u);
    low_word_before(game, vtable);
    float_before(game, std::bit_cast<float>(0x3A83126Fu)); return call_address(game, method, {member}).f0;
}

// Float property of the member at +4 (virtual slot +0x44), with a constant when there is none.
GT_FUNCTION(0x08917658u, func_08917658, Float, (Game &game, u32 a0)) {
    float result = 0.0f;
    const u32 member = word(game, a0 + 0x4u);
    result = std::bit_cast<float>(0x3CBF258Cu);
    if (member == 0u) return result;
    const u32 vtable = word(game, member);
    const u32 method = word(game, vtable + 0x44u);
    low_word_before(game, vtable);
    float_before(game, std::bit_cast<float>(0x3CBF258Cu)); return call_address(game, method, {member}).f0;
}

// Float property of the member at +4 (virtual slot +0x4C), with a constant when there is none.
GT_FUNCTION(0x089176B8u, func_089176B8, Float, (Game &game, u32 a0)) {
    float result = 0.0f;
    const u32 member = word(game, a0 + 0x4u);
    result = std::bit_cast<float>(0x45ABE000u);
    if (member == 0u) return result;
    const u32 vtable = word(game, member);
    const u32 method = word(game, vtable + 0x4Cu);
    low_word_before(game, vtable);
    float_before(game, std::bit_cast<float>(0x45ABE000u)); return call_address(game, method, {member}).f0;
}

// func_08917758(out, source) -> out: the matrix of source's +0x4 object — func_08B4E360 from its virtuals
// +0x28, +0x2C, +0x34, +0x38, translation (+0x20, +0x24) from virtual +0x30 — or identity without one.
GT_FUNCTION(0x08917758u, func_08917758, Word, (Game &game, u32 out, u32 source)) {
    Frame frame(game, 0x30u);
    if (word(game, source + 0x4u) == 0u) {
        (void)func_08B4E648(game, out);
        return out;
    }
    auto ask = [&](u32 slot) {
        const u32 object = word(game, source + 0x4u);
        return call_pointer(game, word(game, word(game, object) + slot), {object}).f0;
    };
    const float a = ask(0x28u), b = ask(0x2Cu), c = ask(0x34u), d = ask(0x38u);
    (void)func_08B4E360(game, out, a, b, c, d);
    const u32 object = word(game, source + 0x4u);
    call_pointer(game, word(game, word(game, object) + 0x30u), {object, frame.at(0u)});
    put(game, out + 36u, word(game, frame.at(4u)));
    put(game, out + 32u, word(game, frame.at(0u)));
    return out;
}

GT_FUNCTION(0x08917840u, func_08917840, Word, (Game &game, u32 self)) {
    return word(game, self + 16u);
}

GT_FUNCTION(0x08917848u, func_08917848, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, (a1 << 2) + a0 + 0x8u);
    Frame frame(game, 0x10u);
    return word(game, func_08927E44(game, object) + 0x70u);
}

// func_08917870(this, v, i): func_08927440(this's pointer #i at +0x8, v) (tail call).
GT_FUNCTION(0x08917870u, func_08917870, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    func_08927440(game, word(game, a0 + (a2 << 2) + 8u), a1);
}

GT_FUNCTION(0x08917880u, func_08917880, Word, (Game &)) {
    return 1u;
}

// func_08917888(this) -> the byte at +0x18; func_0895BBA4(this) -> whether the byte at +0x11 is 1;
// func_0895EA44(this) -> whether the byte at +0x69 is set.
GT_FUNCTION(0x08917888u, func_08917888, Word, (Game &game, u32 a0)) {
    return u8_at(game, a0 + 0x18u);
}

GT_FUNCTION(0x08917890u, func_08917890, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 26u);
}

GT_FUNCTION(0x08917898u, func_08917898, Word, (Game &game, u32 a0)) {
    return u8_at(game, a0 + 0x19u);
}

GT_FUNCTION(0x089178A0u, func_089178A0, Void, (Game &game, u32 a0)) {
    u32 answer = 0u;
    answer = word(game, a0 + 0xCu);
    put8(game, answer + 0x204Cu, 0u);
}

// Stores a1 at a0+4 and passes the word at a0+8 on to 08927304.
GT_FUNCTION(0x089178C0u, func_089178C0, Word, (Game &game, u32 object, u32 value, u32 a2)) {
    const u32 next = word(game, object + 0x8u);
    put(game, object + 0x4u, value);
    return func_08927304(game, next, value, a2);
}

// func_089178D0(this): func_089273F0(the object +0x8), then +0x14 = 1 when func_08917890(this) is non-zero, else +0x10.
GT_FUNCTION(0x089178D0u, func_089178D0, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    (void)func_089273F0(game, word(game, self + 8u));
    const u32 result = func_08917890(game, self);
    put(game, self + 20u, result != 0u ? 1u : word(game, self + 16u));
}

// --- 32 bytes
// A virtual call of slot 0x7C of the object one indirection away: (object, a1, 0, 0, 0, -1).
GT_FUNCTION(0x08917918u, func_08917918, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 result = func_08927E44(game, word(game, a0 + 0xCu));
    return word(game, result + 0x74u);
}

GT_FUNCTION(0x08917938u, func_08917938, Word, (Game &game, u32 self)) {
    return word(game, self + 20u);
}

GT_FUNCTION(0x08917940u, func_08917940, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 next_a1 = (a1 << 2) + a0;
    return word(game, next_a1 + 8u);
}

GT_FUNCTION(0x08917950u, func_08917950, Void, (Game &)) {
}

GT_FUNCTION(0x08917958u, func_08917958, Void, (Game &)) {
}

GT_FUNCTION(0x08917960u, func_08917960, Void, (Game &)) {
}

GT_FUNCTION(0x08917968u, func_08917968, Void, (Game &)) {
}

GT_FUNCTION(0x08917970u, func_08917970, Void, (Game &)) {
}

GT_FUNCTION(0x08917978u, func_08917978, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08917980u, func_08917980, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    {
        const u32 entry = a1 * 4u + a0;
        const u32 found = func_08927E44(game, word(game, entry + 8u));
        return word(game, found + 0x6Cu);
    }
}

GT_FUNCTION(0x089179A8u, func_089179A8, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    {
        const u32 entry = a1 * 4u + a0;
        const u32 found = func_08927E44(game, word(game, entry + 8u));
        return word(game, found + 0x78u);
    }
}

GT_FUNCTION(0x089179D0u, func_089179D0, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    {
        const u32 entry = a1 * 4u + a0;
        const u32 found = func_08927E44(game, word(game, entry + 8u));
        return word(game, found + 0x84u);
    }
}

// 0x088FDD40: the callee answers an object; v1 = wsbw(its word at +0xC) and f0 = that word as a float (mtc1 in the
// jr delay slot); v0 keeps the callee's answer.
// 0x089179F8 (a0 = table, a1 = index): the callee takes the word at 4 * a1 + 8; f0 = the float at +0x7C of its answer.
GT_FUNCTION(0x089179F8u, func_089179F8, Float, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    const u32 entry = a0 + (a1 << 2);
    const u32 found = func_08927E44(game, word(game, entry + 8u));
    return float_at(game, found + 0x7Cu);
}

// Forwards to 08927AC0 with the a1-th pointer at +8.
GT_FUNCTION(0x08917A20u, func_08917A20, Word, (Game &game, u32 a0, u32 a1, float f0)) {
    const u32 slot = (a1 << 2) + a0;
    return func_08927AC0(game, word(game, slot + 0x8u), f0);
}

// func_089179F8 with other constants:
GT_FUNCTION(0x08917A30u, func_08917A30, Float, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    const u32 entry = a0 + (a1 << 2);
    const u32 found = func_08927E44(game, word(game, entry + 8u));
    return float_at(game, found + 0x80u);
}

// Byte +0x1FC4 of the object in entry a1 of the array at +8.
GT_FUNCTION(0x08917A68u, func_08917A68, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, (a1 << 2) + a0 + 0x8u);
    return u8_at(game, object + 0x1FC4u);
}

// func_08917A68 with other constants:
GT_FUNCTION(0x08917A7Cu, func_08917A7C, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, (a1 << 2) + a0 + 0x8u);
    return u8_at(game, object + 0x1FCEu);
}

GT_FUNCTION(0x08917A90u, func_08917A90, Word, (Game &game, u32 self)) {
    return func_089273D8(game, word(game, self + 0x0000000Cu));
}

GT_FUNCTION(0x08917A98u, func_08917A98, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0 + 12u);
    return word(game, kept_v1 + 8128u);
}

GT_FUNCTION(0x08917AA4u, func_08917AA4, Word, (Game &game, u32 self)) {
    return word(game, self + 12u) + static_cast<std::uint32_t>(8148);
}

// func_08917AB0(this): the byte +0x204C of the object +0xC = 1.
GT_FUNCTION(0x08917AB0u, func_08917AB0, Void, (Game &game, u32 a0)) {
    put8(game, word(game, a0 + 12u) + 8268u, 1u);
}

GT_FUNCTION(0x08917AC0u, func_08917AC0, Void, (Game &game, u32 a0, u32 a1)) {
    func_0891A854(game, word(game, a0 + 12u) + 0x1B20u, a1);
}

GT_FUNCTION(0x08917ACCu, func_08917ACC, Void, (Game &game, u32 a0, u32 a1)) {
    u32 answer = 0u;
    answer = word(game, a0 + 12u);
    put8(game, answer + 8135u, static_cast<u8>(a1));
}

// Stores the value and marks the object as changed.
GT_FUNCTION(0x08917AD8u, func_08917AD8, Word, (Game &game, u32 self, u32 a1)) {
    put8(game, word(game, self + 0xCu) + 0x2106u, static_cast<u8>(a1));
    const u32 target = word(game, self + 0xCu);
    put8(game, target + 0x1FC5u, 1u);
    return 1u;
}

GT_FUNCTION(0x08917AF0u, func_08917AF0, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0 + 12u);
    return u8_at(game, kept_v1 + 8454u);
}

GT_FUNCTION(0x08917AFCu, func_08917AFC, Word, (Game &game, u32 self)) {
    const u32 inner = word(game, self + 12u);
    return u8_at(game, inner + 8455u);
}

// flag = a1 & 0xFF; if flag, call 0x08917AF0 (this, flag); if it answered nonzero, store 1 at owner+0x2107 and return 1.
// Otherwise store 0 at owner+0x2107 and return the owner (owner = *(this+0xC)).
GT_FUNCTION(0x08917B08u, func_08917B08, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    const u32 flag = a1 & 0xFFu;
    if (flag != 0u) {
        const u32 answer = func_08917AF0(game, self);
        if (answer != 0u) {
            put8(game, word(game, self + 0xCu) + 0x2107u, 1u);
            return 1u;
        }
    }
    const u32 owner = word(game, self + 0xCu);
    put8(game, owner + 0x2107u, 0u);
    return owner;
}

GT_FUNCTION(0x08917B58u, func_08917B58, Void, (Game &)) {
}

GT_FUNCTION(0x08917C2Cu, func_08917C2C, Word, (Game &game, u32, u32 table, u32 key_low, u32 key_high)) {
    const s32 count = static_cast<s32>(word(game, table + 4u));
    u32 found = 0u;
    bool hit = false;
    if (count > 0) {
        u32 entry = word(game, table);
        for (s32 index = 0; index != count; ++index, entry += 8u) {
            if (word(game, entry) == key_low && word(game, entry + 4u) == key_high) {
                found = static_cast<u32>(index);
                hit = true;
                break;
            }
        }
    }
    return hit ? found : word(game, table + 8u);
}

// 0x08917C70 (a0 = object): with 0x089277BC(word(this+0xC)) == 3, 0x08927BC8(word(this+0xC), 0x1A) probes the motion
// counter at +0x1FC8 of word(this+0xC) (increment while the flag at +0x1FCD is clear, reset with the flag set at 0x709),
// then the same for the byte at +0x1FCC == 1. v0 = 1 except the final reset path, which answers word(this+0xC).
GT_FUNCTION(0x08917C70u, func_08917C70, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 first = func_089277BC(game, word(game, self + 0xCu));
    u32 a0;
    if (first != 3u) {
        const u32 object = word(game, self + 0xCu);
        a0 = u8_at(game, object + 0x1FCCu);
    } else {
        const u32 probe = func_08927BC8(game, word(game, self + 0xCu), 0x1Au);
        u32 object = word(game, self + 0xCu);
        u32 counter;
        if (probe == 0u || u8_at(game, object + 0x1FCDu) != 0u) {
            counter = word(game, object + 0x1FC8u);
        } else {
            counter = word(game, object + 0x1FC8u) + 1u;
            put(game, object + 0x1FC8u, counter);
            object = word(game, self + 0xCu);
        }
        if (static_cast<s32>(counter) < 0x709) {
            a0 = u8_at(game, object + 0x1FCCu);
        } else {
            put8(game, object + 0x1FCDu, 1u);
            object = word(game, self + 0xCu);
            put(game, object + 0x1FC8u, 0u);
            object = word(game, self + 0xCu);
            a0 = u8_at(game, object + 0x1FCCu);
        }
    }
    u32 result = 1u;
    if (a0 == 1u) {
        u32 object = word(game, self + 0xCu);
        u32 counter;
        if (u8_at(game, object + 0x1FCDu) == 0u) {
            counter = word(game, object + 0x1FC8u) + 1u;
            put(game, object + 0x1FC8u, counter);
            object = word(game, self + 0xCu);
            counter = word(game, object + 0x1FC8u);
        } else {
            counter = word(game, object + 0x1FC8u);
        }
        if (static_cast<s32>(counter) >= 0x709) {
            put8(game, object + 0x1FCDu, 1u);
            const u32 reset = word(game, self + 0xCu);
            put(game, reset + 0x1FC8u, 0u);
            result = word(game, self + 0xCu);
        }
    }
    return result;
}

// 0x08917D38 (a0 = self, a1 = out): when the object at self+0xC has its +0x1FC7 flag and its +0x1FCD byte is 1, the
// 0x089277A4(object, 3) answer's +0xC0 byte decides: non-zero queues through 0x08917C2C(self, out, 0, 0x1A) into
// out+8 and sets the object's +0x1FCC to 1, else 0x089277BC's answer 0 goes the 0x08917C2C(self, out, 3, 0) way and
// +0x1FCC clears. Then 0x089274C8(object, out) runs and +0x1FCD clears.
GT_FUNCTION(0x08917D38u, func_08917D38, Word, (Game &game, u32 self, u32 out)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, self + 0xCu);
    u32 answer = 0u;
    if (u8_at(game, object + 0x1FC7u) != 0u) {
        const u32 flag = u8_at(game, object + 0x1FCDu);
        if (flag != 1u) {
            return 1u;
        }
        const u32 queued = func_089277A4(game, object, 3u);
        if (u8_at(game, queued + 0xC0u) == 0u) {
            return queued;
        }
        if (func_089277BC(game, word(game, self + 0xCu)) == 3u) {
            put(game, out + 8u, func_08917C2C(game, self, out, 0u, 0x1Au));
            put8(game, word(game, self + 0xCu) + 0x1FCCu, flag);
        } else {
            if (func_089277BC(game, word(game, self + 0xCu)) == 0u) {
                put(game, out + 8u, func_08917C2C(game, self, out, 3u, 0u));
                put8(game, word(game, self + 0xCu) + 0x1FCCu, 0u);
            }
        }
        func_089274C8(game, word(game, self + 0xCu), out);
        put8(game, word(game, self + 0xCu) + 0x1FCDu, 0u);
        answer = word(game, self + 0xCu);
    }
    return answer;
}

GT_FUNCTION(0x08917E1Cu, func_08917E1C, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, (a1 << 2) + a0 + 0x8u);
    return u8_at(game, object + 0x2105u);
}

// func_08917E44(this, x): func_089272EC(the object +0x8, 0, x) (tail call).
GT_FUNCTION(0x08917E44u, func_08917E44, Void, (Game &game, u32 a0, u32 a1)) {
    func_089272EC(game, word(game, a0 + 8u), 0u, a1);
}

GT_FUNCTION(0x08917E54u, func_08917E54, Void, (Game &game, u32 self)) {
    func_089272F4(game, word(game, self + 0x00000008u));
}

// 0x08917E80 (a0 = base, a3 = index): tail call func_08927550(word(base + (a3 << 2) + 8), a1, a2, base + (a3 << 2)).
GT_FUNCTION(0x08917E80u, func_08917E80, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 element = a0 + (a3 << 2);
    return func_08927550(game, word(game, element + 8u), a1, a2);
}

GT_FUNCTION(0x08917E90u, func_08917E90, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    func_089271E8(game, word(game, self + 8u), self);
    answer = word(game, self + 0xCu); result = answer;
    put8(game, answer + 0x1FCFu, 0u);
    return result;
}

GT_FUNCTION(0x08917EC4u, func_08917EC4, Word, (Game &game, u32 self, float f0, float f1)) {
    return func_08927B84(game, word(game, self + 0x00000008u), f0, f1);
}

// func_08917EE4(this): func_089271E8(the object +0x8, this), func_08927350(object, 0, 0x08CDDAD0), func_08927350(object, 1,
// 0x08CDDAF8), then the byte +0x2180 of the object = 1.
GT_FUNCTION(0x08917EE4u, func_08917EE4, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    (void)func_089271E8(game, word(game, self + 8u), self);
    (void)func_08927350(game, word(game, self + 8u), 0u, 0x08CDDAD0u);
    (void)func_08927350(game, word(game, self + 8u), 1u, 0x08CDDAF8u);
    put8(game, word(game, self + 8u) + 8576u, 1u);
}

// func_08917F54(this, v): +0x10 = v; the byte +0x2180 of the object +0x8 = whether v is positive.
GT_FUNCTION(0x08917F54u, func_08917F54, Void, (Game &game, u32 a0, u32 a1)) {
    put(game, a0 + 16u, a1);
    put8(game, word(game, a0 + 8u) + 8576u, static_cast<s32>(a1) > 0 ? 1u : 0u);
}

GT_FUNCTION(0x08917FACu, func_08917FAC, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    {
        const u32 self = a0;
        const u32 entry = a1 + (a2 << 2);
        func_089281B8(game, self, word(game, entry + 8u));
    }
}

GT_FUNCTION(0x08917FE0u, func_08917FE0, Float, (Game &game, u32 a0)) {
    return func_08918EA8(game, word(game, a0 + 8u) + 0x4E0u);
}

// Copies the four floats at +0x5C of the object for slot a2 to a1.
GT_FUNCTION(0x08917FECu, func_08917FEC, Word, (Game &game, u32 self, u32 out, u32 a2)) {
    const u32 slot = a2 * 4u + self;
    Frame frame(game, 0x10u);
    const u32 source = func_08927E44(game, word(game, slot + 8u)) + 0x5Cu;
    put(game, out, word(game, source));
    put(game, out + 4u, word(game, source + 4u));
    put(game, out + 8u, word(game, source + 8u));
    put(game, out + 0xCu, word(game, source + 0xCu));
    return source;
}

} // namespace gt::game
