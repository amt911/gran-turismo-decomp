// Functions from 08890000 on, in address order.
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// func_08890478(a0, a1): func_088D57A0(a1, the byte-reversed word at +0xA0 of func_0888F550(a0, a1)).
GT_FUNCTION(0x08890478u, func_08890478, Void, (Game &game, u32 a0, u32 second)) {
    u32 object = 0u;
    {
        Frame frame(game, 0x10u);
        object = func_0888F550(game, a0);
    }
    func_088D57A0(game, second, __builtin_bswap32(word(game, object + 0xA0u)));
}

// Big-endian count scans over the table at a0, with no stores. A zero count at +4 returns 0 at once. Otherwise each entry of the
// table (count at +0xD8, first entry at +0xDC, 0x20 bytes each) is scanned over its count at +0x10, then the count at +0xE8 and
// the count at +0xF0 are scanned. v0 = 0; v1 = where the last scan ended (its count, or 1 when that count is not positive).
GT_FUNCTION(0x088904A8u, func_088904A8, Word, (Game &game, u32 table)) {
    if (__builtin_bswap32(word(game, table + 4u)) == 0u) {
        return 0u;
    }
    const u32 entry_count = __builtin_bswap32(word(game, table + 0xD8u));
    u32 entry = __builtin_bswap32(word(game, table + 0xDCu));
    for (u32 index = 0u; static_cast<s32>(index) < static_cast<s32>(entry_count); ++index, entry += 0x20u) {
        const u32 scan = __builtin_bswap32(word(game, entry + 0x10u));
        u32 position = 0u;
        bool again = true;
        while (again) {
            again = static_cast<s32>(position) < static_cast<s32>(scan);
            position += 1u;
        }
    }
    const u32 tail = __builtin_bswap32(word(game, table + 0xE8u));
    u32 tail_position = 0u;
    while (static_cast<s32>(tail_position) < static_cast<s32>(tail)) tail_position += 1u;
    const u32 last = __builtin_bswap32(word(game, table + 0xF0u));
    u32 end = 0u;
    bool again = true;
    while (again) {
        again = static_cast<s32>(end) < static_cast<s32>(last);
        end += 1u;
    }
    return 0u;
}

GT_FUNCTION(0x0889052Cu, func_0889052C, Void, (Game &game, u32 a0)) {
    func_088904A8(game, a0);
}

GT_FUNCTION(0x08890534u, func_08890534, Word, (Game &game, u32 a0)) {
    u32 made = 0u;
    {
        Frame frame(game, 0x10u);
        made = func_0888F550(game, a0);
    }
    return func_088904A8(game, made);
}

GT_FUNCTION(0x08890B20u, func_08890B20, Word, (Game &game, u32 a0, u32 a1)) {
    u32 value;
    {
        Frame frame(game, 0x10u);
        const u32 address = func_08890AC0(game, a0, a1);
        value = word(game, address);
    }
    return __builtin_bswap32(value);
}

// 0x08874FC4 (a0 = object, a1 = third argument): v0 = func_08874C04(the word at +0xC, the word at +8, a1); the a2 copy
// happens before a1 is overwritten.
// 0x08890BA4: v0 = wsbw(the word at +0 of func_08890B44(a0, 1)) — the byte-reversed word, the wsbw in the jr delay slot.
GT_FUNCTION(0x08890BA4u, func_08890BA4, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 found = func_08890B44(game, a0, 1u);
    return __builtin_bswap32(word(game, found));
}

// 0x08890BC8 / 0x08890FA4: first = 0x08890B44(a0, a1) (a1 = 1, or 0 in 08890FA4); second = 0x0888F548(a0) and s0 = first.
// When bswap(word(second+4)) != 0: v0 = bswap(word(first+8)). Else v0 = bswap(word(first+8)) + word(a0).
GT_FUNCTION(0x08890BC8u, func_08890BC8, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 first = func_08890B44(game, self, 1u);
    const u32 second = func_0888F548(game, self);
    const u32 extra = word(game, first + 8u);
    if (__builtin_bswap32(word(game, second + 4u)) != 0u) {
        return __builtin_bswap32(extra);
    } else {
        return __builtin_bswap32(extra) + word(game, self);
    }
}

// 0x08890C38 (a0 passed on): 0x08890B44(a0, 0) answers a pointer; v0 = the word it points to with its bytes swapped.
GT_FUNCTION(0x08890C38u, func_08890C38, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 pointer = func_08890B44(game, a0, 0u);
    return __builtin_bswap32(word(game, pointer));
}

GT_FUNCTION(0x08890FA4u, func_08890FA4, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 first = func_08890B44(game, self, 0u);
    const u32 second = func_0888F548(game, self);
    const u32 extra = word(game, first + 8u);
    if (__builtin_bswap32(word(game, second + 4u)) != 0u) {
        return __builtin_bswap32(extra);
    } else {
        return __builtin_bswap32(extra) + word(game, self);
    }
}

GT_FUNCTION(0x08891098u, func_08891098, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    return func_0888FC28(game, word(game, self + 0u));
}

GT_FUNCTION(0x088910B8u, func_088910B8, Void, (Game &game, u32 self)) {
    put8(game, self + 107u, 0u);
}

GT_FUNCTION(0x0889111Cu, func_0889111C, Word, (Game &game, u32 self)) {
    return word(game, self);
}

GT_FUNCTION(0x08891124u, func_08891124, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    return func_0888FC28(game, a0);
}

GT_FUNCTION(0x0889117Cu, func_0889117C, Void, (Game &game, u32 a0)) {
    func_08890788(game, a0 + 8u);
}

GT_FUNCTION(0x08891184u, func_08891184, Word, (Game &game, u32 a0)) {
    return func_08890068(game, a0 + 0x8u);
}

GT_FUNCTION(0x0889118Cu, func_0889118C, Void, (Game &game, u32 a0)) {
    func_08890554(game, a0 + 8u);
}

GT_FUNCTION(0x088912CCu, func_088912CC, Void, (Game &game, u32 a0)) {
    func_0889052C(game, a0);
}

// 0x088913B8 (a0 = object): three words at +0x44, +0x48, +0x4C; each nonzero one gets 0x0888F3E0(item) then 0x08B64654(item).
GT_FUNCTION(0x088913B8u, func_088913B8, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    for (u32 k = 0u; k < 3u; ++k) {
        const u32 item = word(game, self + 0x44u + 4u * k);
        if (item != 0u) {
            func_0888F3E0(game);
            func_08B64654(game, item);
        }
    }
}

GT_FUNCTION(0x0889144Cu, func_0889144C, Void, (Game &game, u32 a0)) {
    put(game, a0 + 0x58u, 0x481907FFu);
    put8(game, a0 + 0x6Au, 0u);
}

GT_FUNCTION(0x088914A0u, func_088914A0, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = (word(game, a0 + 0x74u) << 2) + a0;
    return word(game, kept_v1 + 0x2Cu);
}

// 0x08891534 (a0 = object): stores the byte 1 at +0x11 of the word at +0; v0 = 1.
GT_FUNCTION(0x08891534u, func_08891534, Void, (Game &game, u32 a0)) {
    put8(game, word(game, a0) + 0x11u, 1u);
}

// func_08891544(this) -> func_088910C0(*this).
GT_FUNCTION(0x08891544u, func_08891544, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    return func_088910C0(game, word(game, a0));
}

// 0x088057A0: j 0x08A4D37C; nop
// 0x0885C0D4: j 0x08864A74; lw a0, 0x4(a0)
// 0x0885F428: j 0x0885F3FC; lw a0, 0x0(a0)
// 0x08891560: j 0x088910E4; lw a0, 0x0(a0)
GT_FUNCTION(0x08891560u, func_08891560, Void, (Game &game, u32 a0)) {
    func_088910E4(game, word(game, a0 + 0x0u));
}

GT_FUNCTION(0x08891568u, func_08891568, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0 + 0u);
    return u8_at(game, kept_v1 + 160u);
}

GT_FUNCTION(0x088915A8u, func_088915A8, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    return func_08891290(game, word(game, a0 + 0u) + 0x14u);
}

GT_FUNCTION(0x088915C8u, func_088915C8, Word, (Game &game, u32 self)) {
    return word(game, self) + static_cast<std::uint32_t>(8);
}

GT_FUNCTION(0x088915D4u, func_088915D4, Word, (Game &game, u32 a0)) {
    return func_0888F548(game, word(game, a0) + 8u);
}

// func_088915E0(this): continue in func_0889111C with *this.
GT_FUNCTION(0x088915E0u, func_088915E0, Word, (Game &game, u32 a0)) {
    return func_0889111C(game, word(game, a0));
}

GT_FUNCTION(0x088915E8u, func_088915E8, Void, (Game &game, u32 self)) {
    func_08891140(game, word(game, self + 0x00000000u));
}

GT_FUNCTION(0x088915F0u, func_088915F0, Void, (Game &game, u32 self)) {
    func_0889117C(game, word(game, self));
}

GT_FUNCTION(0x088915F8u, func_088915F8, Word, (Game &game, u32 self)) {
    return func_08891184(game, word(game, self + 0x00000000u));
}

GT_FUNCTION(0x08891600u, func_08891600, Void, (Game &game, u32 self)) {
    func_0889118C(game, word(game, self));
}

// func_08891608(this) -> func_08891098(the object +0x0).
GT_FUNCTION(0x08891608u, func_08891608, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    return func_08891098(game, word(game, a0));
}

GT_FUNCTION(0x08891624u, func_08891624, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    return func_08891290(game, word(game, a0 + 0u) + 0x14u);
}

GT_FUNCTION(0x08891644u, func_08891644, Word, (Game &game, u32 self)) {
    return word(game, self) + static_cast<std::uint32_t>(20);
}

GT_FUNCTION(0x088916C0u, func_088916C0, Void, (Game &game, u32 self)) {
    func_08891650(game, word(game, self + 0x00000000u));
}

// Releases the resource when there is one, then clears its fields.
GT_FUNCTION(0x088916C8u, func_088916C8, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 resource = word(game, self);
    if (resource != 0u) func_08891650(game, self);
    put(game, self + 0x9Cu, 0u);
    put(game, self + 0x8Cu, 0u);
    put(game, self + 0x94u, 0u);
    put(game, self + 0x98u, 0u);
}

GT_FUNCTION(0x08891708u, func_08891708, Void, (Game &game, u32 a0)) {
    func_088916C8(game, word(game, a0));
}

GT_FUNCTION(0x08891798u, func_08891798, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 object = word(game, a0 + 0x00000000u);
    Frame frame(game, 0x10u);
    return func_08891710(game, object, a1, a2);
}

GT_FUNCTION(0x08891838u, func_08891838, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 object = word(game, a0 + 0x00000000u);
    Frame frame(game, 0x10u);
    return func_088917B4(game, object, a1, a2);
}

// Two cases on the bytes at +0x10 / +0x11: when +0x11 is 1 and +0x10 is clear, the count at +4 (divided by 10 as the original does) sets
// the block size at +4 and 0x08891A74 runs on the block at +0x14, then both flags become 1 and 0. Otherwise, when +0x10 is 1, the count
// doubles, 0x08891A74 runs with a1 = a2 = 0, and both flags clear.
GT_FUNCTION(0x08891B40u, func_08891B40, Word, (Game &game, u32 object)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    if (u8_at(game, object + 0x11u) == 1u) {
        const u32 flag = u8_at(game, object + 0x10u);
        if (flag != 0u) {
            return flag;
        }
        const u32 count = word(game, object + 4u);
        const u32 quotient = static_cast<u32>((static_cast<u64>(count) * 0xCCCCCCCDu) >> 32) >> 2;
        const u32 size = (quotient * 2u + 0x7Fu) & ~0x7Fu;
        const u32 base = word(game, object) + size;
        put(game, object + 4u, size);
        result = func_08891A74(game, object + 0x14u, base, quotient * 3u);
        put8(game, object + 0x10u, 1u);
        put8(game, object + 0x11u, 0u);
        return result;
    }
    const u32 mode = u8_at(game, object + 0x10u);
    if (mode != 1u) {
        return mode;
    }
    put(game, object + 4u, word(game, object + 4u) << 1);
    result = func_08891A74(game, object + 0x14u, 0u, 0u);
    put8(game, object + 0x11u, 0u);
    put8(game, object + 0x10u, 0u);
    return result;
}

GT_FUNCTION(0x08891BF0u, func_08891BF0, Word, (Game &game, u32 self)) {
    return func_08891B40(game, word(game, self + 0x00000000u));
}

// Allocates 16 zeroed records of a1 bytes and initialises them.
GT_FUNCTION(0x08891BF8u, func_08891BF8, Void, (Game &game, u32 self, u32 size)) {
    Frame frame(game, 0x10u);
    const u32 block = func_08B2B4D8(game, 0x10u, size);
    put(game, self, block);
    put(game, self + 4u, size);
    gt_libc_memset(game, block, 0u, size);
    func_08891B40(game, self);
    put8(game, self + 0xADu, 1u);
}

// Pending flush of the object at a0. When the byte at +0x6B is set it is cleared, 0x088963F0 runs on word(+0x24), then
// 0x08890D80 runs on the slot at self + 4 * word(+0x70) (its +0x44 word, the owner's +0xF4 word, +4, +0x18 and a1 & 0xFF),
// then 0x088DA788 on +4 and +0x18. If that result's byte at +0x199 is 0 and a1 & 0xFF is set, +0x6C becomes 1 (v0 = 1);
// otherwise the slot's +0x50 word becomes 0x481907FF (v0 = 0x481907FF). With the byte clear, v0 = 0.
GT_FUNCTION(0x08891D60u, func_08891D60, Void, (Game &game, u32 self, u32 a1)) {
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    const u32 flag = a1 & 0xFFu;
    Frame frame(game, 0x10u);
    answer = u8_at(game, self + 0x6Bu);
    if (answer != 0u) {
        put8(game, self + 0x6Bu, 0u);
        func_088963F0(game, word(game, self + 0x24u));
        const u32 owner = word(game, self + 0x24u);
        const u32 index = word(game, self + 0x70u);
        func_08890D80(game, word(game, self + 4u * index + 0x44u), word(game, owner + 0xF4u), word(game, self + 4u), word(game, self + 0x18u), flag);
        const u32 link = func_088DA788(game, word(game, self + 4u), word(game, self + 0x18u));
        kept_v1 = u8_at(game, link + 0x199u);
        if (kept_v1 == 0u && flag != 0u) {
            put8(game, self + 0x6Cu, 1u);
        } else {
            const u32 at = self + 4u * word(game, self + 0x70u);
            kept_v1 = at;
            put(game, at + 0x50u, 0x481907FFu);
        }
    }
}

// func_08891EF8(holder, byte) -> tail jump to func_08891E78(holder->+0, byte & 0xFF).
GT_FUNCTION(0x08891EF8u, func_08891EF8, Void, (Game &game, u32 a0, u32 a1)) {
    func_08891E78(game, word(game, a0), a1 & 0xFFu);
}

// 0x08892084 (a0 = pointer to the object): 0x08891F04(*a0); v0 = its result.
GT_FUNCTION(0x08892084u, func_08892084, Void, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    func_08891F04(game, word(game, a0));
}

// 0x088920A0 (a0 = object): when 0x08891290(object) reports 0 nothing else happens and v0 = 0; otherwise the word at
// object + word(+0x74)*4 + 0x44 goes through 0x08890788 and 0x08890554 and into 0x0888F548, whose result's +0xC word
// comes back byte-swapped.
GT_FUNCTION(0x088920A0u, func_088920A0, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    u32 result = 0u;
    if (func_08891290(game, self) != 0u) {
        const u32 first = (word(game, self + 0x74u) << 2) + self;
        func_08890788(game, word(game, first + 0x44u));
        const u32 second = (word(game, self + 0x74u) << 2) + self;
        func_08890554(game, word(game, second + 0x44u));
        const u32 third = (word(game, self + 0x74u) << 2) + self;
        const u32 object = func_0888F548(game, word(game, third + 0x44u));
        result = __builtin_bswap32(word(game, object + 0xCu));
    }
    return result;
}

GT_FUNCTION(0x08892114u, func_08892114, Word, (Game &game, u32 a0)) {
    u32 answer = 0u;
    const u32 next_a0 = a0 + (8u);
    {
                  Frame frame(game, 0x10u);
                  {
                      const u32 result = func_0888F550(game, next_a0);
                      answer = result;
                  }
              }
    return __builtin_bswap32(word(game, answer + 0xCu));
}

GT_FUNCTION(0x08892138u, func_08892138, Word, (Game &game, u32 self)) {
    return func_08892114(game, word(game, self));
}

GT_FUNCTION(0x08892140u, func_08892140, Void, (Game &game, u32 self)) {
    // Rebuilds the object's entries from its byte-swapped table.
    {
        Frame frame(game, 0x20u);
        func_08890068(game, self + 8u);
        const u32 table = func_0888F548(game, self + 8u);
        for (u32 index = 0u; static_cast<s32>(index) < static_cast<s32>(__builtin_bswap32(word(game, table + 0xD8u))); ++index) {
            const u32 offset = __builtin_bswap32(word(game, table + 0xDCu));
            const u32 target = word(game, self + 0x90u);
            const u32 entry = (index << 5) + offset;
            const u32 second = __builtin_bswap32(word(game, entry + 8u));
            const u32 first = __builtin_bswap32(word(game, entry));
            func_088A13F4(game, target, first, second);
        }
    }
    func_08890554(game, self + 8u);
}

GT_FUNCTION(0x08892678u, func_08892678, Void, (Game &game, u32 a0)) {
    func_08892544(game, word(game, a0 + 0u) + 0x14u);
}

GT_FUNCTION(0x088928FCu, func_088928FC, Word, (Game &game, u32 self)) {
    // Hands each entry of a byte-swapped table to the object's handler.
    Frame frame(game, 0x10u);
    const u32 table = func_0888F548(game, self + 8u);
    for (u32 index = 0u; static_cast<s32>(index) < static_cast<s32>(__builtin_bswap32(word(game, table + 0xD8u))); ++index) {
        const u32 offset = __builtin_bswap32(word(game, table + 0xDCu));
        const u32 first = word(game, self + 0x8Cu);
        const u32 second = word(game, self + 0x94u);
        const u32 entry = (index << 5) + offset;
        func_088921E0(game, self, table, index, __builtin_bswap32(word(game, entry)), first, second, 1u);
    }
    return 0u;
}

GT_FUNCTION(0x08892988u, func_08892988, Word, (Game &game, u32 self)) {
    return func_088928FC(game, word(game, self + 0x00000000u));
}

GT_FUNCTION(0x08892BA4u, func_08892BA4, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    gt_libc_memset(game, self, 0u, 0x26D0u);
    put(game, self + 0x22A8u, 0xFFFFFFFFu);
    put(game, self + 0x22ACu, 0xFFFFFFFFu);
}

// func_08892BE0(this, i, src) / func_08892BF8: copies 0x80 bytes into the name slot i at +0x588 /
// 4 bytes into the word i at +0x578.
GT_FUNCTION(0x08892BE0u, func_08892BE0, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    func_08B7C830(game, (a1 << 7) + a0 + 0x588u, a2, 0x80u);
}

GT_FUNCTION(0x08892BF8u, func_08892BF8, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    func_08B7C830(game, (a1 << 2) + a0 + 0x578u, a2, 0x4u);
}

// Stores a global byte flag.
GT_FUNCTION(0x08892C10u, func_08892C10, Void, (Game &game, u32 a0)) {
    put8(game, 0x08CE2FA4u, static_cast<u8>(a0));
}

// func_08892C1C() -> the byte at 0x08CE2FA4.
GT_FUNCTION(0x08892C1Cu, func_08892C1C, Word, (Game &game)) {
    constexpr u32 kFlagByte = 0x08CE2FA4u;
    return u8_at(game, kFlagByte);
}

GT_FUNCTION(0x08893198u, func_08893198, Void, (Game &)) {
}

GT_FUNCTION(0x08893230u, func_08893230, Void, (Game &game, u32 a0)) {
    const u32 next_a0 = a0 + (0x10000u);
    put(game, next_a0 - 0x7BB4u, 0u);
    put8(game, next_a0 - 0x7BB8u, 0u);
}

GT_FUNCTION(0x08893244u, func_08893244, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    put(game, a0 + 0x30u, a1);
    put(game, a0 + 0x34u, a2);
}

GT_FUNCTION(0x08893258u, func_08893258, Void, (Game &game, u32 self, u32 value)) {
    put8(game, self + 3u, value);
}

GT_FUNCTION(0x08893260u, func_08893260, Word, (Game &game, u32 a0, u32 a1)) {
    u32 kept_v1 = 0u;
    kept_v1 = (((a1 << 7) - (a1 << 2) + a1) << 3) + a0;
    return word(game, kept_v1 + 0x41Cu);
}

GT_FUNCTION(0x08893280u, func_08893280, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    kept_v1 = a1 << 2;
    answer = (((a1 << 7) - kept_v1 + a1) << 3) + a0;
    put(game, answer + 0x41Cu, a2);
}

// Advances the timer object (a0) to the 64-bit tick count a2:a3, converted to seconds (ticks * 0.001). Keeps the start (+0x8458) or elapsed
// time (+0x8450), calls the callback (+0x30) with {8 or 7, whole seconds} when a countdown second changes, and updates the time left (+0x844C).
GT_FUNCTION(0x088932A0u, func_088932A0, Void, (Game &game, u32 object, u32, u32 tick_lo, u32 tick_hi)) {
    Frame frame(game, 0x150u);
    float ticks;
    if (signed_of(func_08B6EE4C(game, tick_lo, tick_hi, 0u, 0u)) > 0) {
        ticks = func_08B6EF68(game, tick_lo, tick_hi);
    } else {
        const float half = func_08B6EF68(game, (tick_lo & 1u) | ((tick_hi << 31) | (tick_lo >> 1)), tick_hi >> 1);
        ticks = half + half;
    }
    const u32 at_time = object + 0x8454u;
    const u32 at_start = object + 0x8458u;
    const u32 at_elapsed = object + 0x8450u;
    const u32 at_active = object + 0x8448u;
    const u32 at_end = object + 0x845Cu;
    const u32 at_left = object + 0x844Cu;
    const u32 at_count = object + 0x8460u;
    const float now = psp_mul(ticks, float_of(0x3A83126Fu));
    if (float_at(game, at_time) == 0.0f) put_float(game, at_start, now);
    else put_float(game, at_elapsed, now - float_at(game, at_start));
    const u32 callback = word(game, object + 0x30u);
    put_float(game, at_time, now);
    if (callback == 0u) return;
    const u32 active = u8_at(game, at_active);
    if (active == 0u) return;
    const u32 count = word(game, at_count);
    if (count != 0u) {
        const float step = psp_mul(static_cast<float>(signed_of(count)), float_of(0x3A83126Fu));
        const u32 left = static_cast<u32>(gt::trunc_word(float_at(game, at_left) - step));
        const u32 remaining = static_cast<u32>(gt::trunc_word((float_at(game, at_end) - now) - step));
        if (left != remaining && signed_of(left) < 4 && signed_of(left) > 0) {
            put(game, frame.at(0u), 8u);
            put(game, frame.at(8u), left);
            low_word_before(game, 8u);
            call_address(game, callback, {word(game, object + 0x34u), frame.at(0u), callback});
        }
    }
    const float remaining_time = float_at(game, at_end) - now;
    const u32 whole_left = static_cast<u32>(gt::trunc_word(float_at(game, at_left)));
    const u32 whole_remaining = static_cast<u32>(gt::trunc_word(remaining_time));
    if (whole_left != whole_remaining && signed_of(whole_left) < 4 && signed_of(whole_left) > 0) {
        const u32 handler = word(game, object + 0x30u);
        const u32 target = word(game, object + 0x34u);
        put(game, frame.at(0x98u), 7u);
        put(game, frame.at(0xA0u), whole_left);
        call_pointer(game, handler, {target, frame.at(0x98u), whole_left});
    }
    put_float(game, at_left, remaining_time);
    if (remaining_time <= 0.0f) {
        put_float(game, at_left, 0.0f);
        put8(game, at_active, 0u);
    }
}

GT_FUNCTION(0x0889347Cu, func_0889347C, Void, (Game &game, u32 a0, float f0, float f1)) {
    const float next_f1 = f0 - f1;
    const u32 next_a0 = a0 + (0x10000u);
    put(game, next_a0 - 0x7BA4u, bits_of(f0));
    put8(game, next_a0 - 0x7BB8u, 1u);
    put(game, next_a0 - 0x7BB4u, bits_of(next_f1));
}

GT_FUNCTION(0x0889362Cu, func_0889362C, Word, (Game &game, u32 a0)) {
    put(game, a0 + 0x2Cu, 1u);
    return 1u;
}

// func_08893638(this, v): the word at (the object +0x0) + 0x8460 = v.
GT_FUNCTION(0x08893638u, func_08893638, Void, (Game &game, u32 a0, u32 a1)) {
    put(game, word(game, a0) + 0x10000u - 31648u, a1);
}

GT_FUNCTION(0x0889364Cu, func_0889364C, Void, (Game &game, u32 self)) {
    func_08893160(game, word(game, self));
}

GT_FUNCTION(0x08893654u, func_08893654, Void, (Game &)) {
}

GT_FUNCTION(0x0889365Cu, func_0889365C, Void, (Game &game, u32 self)) {
    func_088931A0(game, word(game, self));
}

GT_FUNCTION(0x08893664u, func_08893664, Void, (Game &game, u32 self)) {
    func_08893230(game, word(game, self));
}

GT_FUNCTION(0x0889366Cu, func_0889366C, Void, (Game &game, u32 self, u32 a1, u32 a2)) {
    func_08893244(game, word(game, self), a1, a2);
}

GT_FUNCTION(0x08893674u, func_08893674, Word, (Game &game, u32 a0)) {
    return func_08893250(game, word(game, a0));
}

GT_FUNCTION(0x08893684u, func_08893684, Word, (Game &game, u32 self, u32 a1)) {
    return func_08893260(game, word(game, self), a1);
}

GT_FUNCTION(0x0889368Cu, func_0889368C, Void, (Game &game, u32 self, u32 a1, u32 a2)) {
    func_08893280(game, word(game, self), a1, a2);
}

GT_FUNCTION(0x08893694u, func_08893694, Void, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    func_088932A0(game, word(game, self), a1, a2, a3);
}

GT_FUNCTION(0x0889369Cu, func_0889369C, Void, (Game &game, u32 self, float f0, float f1)) {
    func_0889347C(game, word(game, self), f0, f1);
}

GT_FUNCTION(0x088936A4u, func_088936A4, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, a0 + 0x0u);
    Frame frame(game, 0x10u);
    return func_0889349C(game, object, a1);
}

// func_088936C0(holder) -> the float at +0x844C of the object it points to.
GT_FUNCTION(0x088936C0u, func_088936C0, Float, (Game &game, u32 a0)) {
    const u32 base = word(game, a0) + 0x10000u;
    return float_at(game, base - 0x7BB4u);
}

// func_088936D4(holder) -> tail jump to func_088934C4(holder->+0).
GT_FUNCTION(0x088936D4u, func_088936D4, Word, (Game &game, u32 a0)) {
    return func_088934C4(game, word(game, a0));
}

GT_FUNCTION(0x088936DCu, func_088936DC, Word, (Game &game, u32 self)) {
    return func_0889362C(game, word(game, self + 0x00000000u));
}

// The float at +0x8450 of the inner object.
GT_FUNCTION(0x088936E4u, func_088936E4, Float, (Game &game, u32 a0)) {
    const u32 address = word(game, a0) + 0x10000u;
    return float_at(game, address - 0x7BB0u);
}

// func_08893730(holder, i) -> *holder + 1000 * i + 332 * (signed byte at +0x1 of *holder) + 0x38.
GT_FUNCTION(0x08893730u, func_08893730, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 base = word(game, a0);
    const auto row = static_cast<u32>(s8_at(game, base + 0x1u));
    return a1 * 1000u + row * 332u + base + 0x38u;
}

GT_FUNCTION(0x0889387Cu, func_0889387C, Void, (Game &game, u32 self)) {
    func_088937E0(game, word(game, self));
}

// Own body, not guarded_singleton: the asm leaves v0 = the high half of the slot address (lui v0 at 088939C4,
// read by the addiu at 088939D0), not a constant; v1 = the high half of the guard address (lui v1 at 088939C0).
GT_FUNCTION(0x08893990u, func_08893990, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    const u32 guard = 0x08D75EA8u;
    const u32 slot = 0x08D75EB0u;
    const u32 vtable = 0x08CC1D78u;
    const u32 obj = static_cast<u32>(func_08B62344(game, 0x8468u));
    func_08893054(game, obj);
    put(game, self, obj);
    result = (slot + 0x8000u) & 0xFFFF0000u;
    if (s8_at(game, guard) == 0) {
        const u32 first = static_cast<u32>(func_08B6441C(game, guard));
        result = first;
        if (first != 0u) {
            put(game, slot, vtable);
            const u32 release = static_cast<u32>(func_08B64494(game, guard));
            result = release;
        }
    }
    put(game, self + 4u, slot);
    return result;
}

GT_FUNCTION(0x08893AC8u, func_08893AC8, Void, (Game &game, u32 self)) {
    put(game, self + 0x120u, 0u);
    put16(game, self, 0u);
    put8(game, self + 2u, 0u);
    put(game, self + 8u, 0u);
    put16(game, self + 0xCu, 0u);
    put16(game, self + 0xEu, 0u);
    put(game, self + 0x10u, 0u);
    put16(game, self + 0x14u, 0u);
    put8(game, self + 0x138u, 0u);
    put8(game, self + 0x139u, 0u);
    put8(game, self + 0x124u, 0u);
    for (const u32 offset : {0x143u, 0x144u, 0x145u, 0x146u, 0x147u}) put8(game, self + offset, 0u);
}

// func_08893B0C(text) -> the index of the first of the 10 strings listed at 0x08CDD054 that func_08B35FD8(text, string)
// calls equal (0), or -1.
GT_FUNCTION(0x08893B0Cu, func_08893B0C, Word, (Game &game, u32, u32 text)) {
    constexpr u32 kStrings = 0x08CDD054u;
    Frame frame(game, 0x20u);
    for (u32 index = 0u; index < 10u; ++index) {
        if (gt_libc_strcmp(game, text, word(game, kStrings + index * 4u)) == 0u) {
            return index;
        }
    }
    return 0xFFFFFFFFu;
}

// func_08893C40(dst, src): the object *dst takes src's +0x4, and its smaller 32-byte-element count's worth of
// the data +0x8 is copied (func_08B79A88, tail call).
GT_FUNCTION(0x08893C40u, func_08893C40, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 from = word(game, a1);
    const u32 to = word(game, a0);
    put(game, to + 4u, word(game, from + 4u));
    const u32 target = word(game, a0);
    const u32 source = word(game, a1);
    const u32 mine = word(game, target), theirs = word(game, source + 4u);
    return gt_libc_memcpy(game, word(game, target + 8u), word(game, source + 8u), (mine < theirs ? mine : theirs) << 5);
}

GT_FUNCTION(0x08893C78u, func_08893C78, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    const u32 object = word(game, self);
    const u32 payload = word(game, object + 8u);
    result = object;
    if (payload != 0u) {
        gt_libc_free(game, payload);
        const u32 current = word(game, self);
        result = current;
        put(game, current + 8u, 0u);
        put(game, word(game, self) + 4u, 0u);
    }
    return result;
}

// func_08893CC0(this): func_08893C78(this), then the virtual +0x0 of the object +0x4 (with the word +0x0) when set, and
// both members cleared.
GT_FUNCTION(0x08893CC0u, func_08893CC0, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    (void)func_08893C78(game, self);
    const u32 object = word(game, self + 4u);
    if (object == 0u) return;
    call_pointer(game, word(game, word(game, object) + 0u), {object, word(game, self)});
    put(game, self, 0u);
    put(game, self + 4u, 0u);
}

// func_08893D08(this): the object's (+0x0) +0x4 = 0.
GT_FUNCTION(0x08893D08u, func_08893D08, Void, (Game &game, u32 a0)) {
    put(game, word(game, a0) + 4u, 0u);
}

GT_FUNCTION(0x08893D14u, func_08893D14, Word, (Game &game, u32 self)) {
    return word(game, word(game, self) + 4u);
}

GT_FUNCTION(0x08893D20u, func_08893D20, Word, (Game &game, u32 self)) {
    return word(game, word(game, self) + 8u);
}

GT_FUNCTION(0x08893D2Cu, func_08893D2C, Word, (Game &game, u32 self)) {
    return word(game, word(game, self) + 8u);
}

GT_FUNCTION(0x08893D38u, func_08893D38, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 inner = word(game, a0);
    return word(game, inner + 8u) + a1 * 32u;
}

// func_08893D4C(this, i, record): copies the 32-byte record to entry i of (*this)->+8 (all eight words are read before
// any is written) and raises (*this)->+4 to i when it was below.
GT_FUNCTION(0x08893D4Cu, func_08893D4C, Void, (Game &game, u32 self, u32 i, u32 record)) {
    u32 answer = 0u;
    u32 words[8];
    for (u32 k = 0u; k < 8u; ++k) words[k] = word(game, record + 4u * k);
    const u32 entry = (i << 5) + word(game, word(game, self) + 8u);
    put(game, entry + 0x1Cu, words[7]);
    for (u32 k = 0u; k < 7u; ++k) put(game, entry + 4u * k, words[k]);
    const u32 owner = word(game, self);
    answer = word(game, owner + 4u) < i ? 1u : 0u;
    if (answer != 0u) put(game, owner + 4u, i);
}

GT_FUNCTION(0x08893DBCu, func_08893DBC, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0);
    return (word(game, kept_v1 + 4u) << 5) + 4u;
}

// 0x08893ED8 (a0 = self): a 12-byte block from 0x08B62344 is stored at self+0; self+4 gets the object at 0x08D75EC0,
// which is created (vtable 0x08CC1DA8, 0x08B6441C / 0x08B64494 guard) when the guard byte at 0x08D75EB8 is clear.
// Tail call 0x08893BAC(self, 0x40).
GT_FUNCTION(0x08893ED8u, func_08893ED8, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 block = static_cast<u32>(func_08B62344(game, 0x0Cu));
    put(game, block, 0u);
    put(game, block + 4u, 0u);
    put(game, block + 8u, 0u);
    put(game, self, block);
    const u32 guard = 0x08D75EB8u;
    const u32 object = 0x08D75EC0u;
    if (static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, guard)))) == 0u) {
        if (static_cast<u32>(func_08B6441C(game, guard)) != 0u) {
            put(game, object, 0x08CC1DA8u);
            func_08B64494(game, guard);
        }
    }
    put(game, self + 4u, object);
    frame.close();
    return func_08893BAC(game, self, 0x40u);
}

} // namespace gt::game
