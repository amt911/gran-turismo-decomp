// Structured rewrites of functions from 0888FE78 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0888FE78 {

using namespace gt::game::structured;

// Word at +0x10 (big-endian) of 32-byte entry a1 in the table (+0xDC) of the object 0x0888F550 returns for a0.
void func_0888FE78(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 owner = call(rt, ctx, 0x0888F550u, {argument(ctx, 0), index});
    const u32 table = __builtin_bswap32(word(rt, owner + 0xDCu));
    give(ctx, __builtin_bswap32(word(rt, table + index * 32u + 0x10u)));
}

// 1 when id a1 is in the table of the object 0x0888F550 returns (count +0xD8, 32-byte entries at +0xDC, big-endian), else 0.
// Entry number a1 is tried first, then the table is searched from the start.
void func_0888FF7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 wanted = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 owner = call(rt, ctx, 0x0888F550u, {argument(ctx, 0), wanted});
    const s32 count = signed_of(__builtin_bswap32(word(rt, owner + 0xD8u)));
    const u32 table = __builtin_bswap32(word(rt, owner + 0xDCu));
    if (signed_of(wanted) < count && __builtin_bswap32(word(rt, table + wanted * 32u)) == wanted) {
        give(ctx, 1u);
        return;
    }
    for (s32 index = 0; index < count; ++index) {
        if (__builtin_bswap32(word(rt, table + static_cast<u32>(index) * 32u)) == wanted) {
            give(ctx, 1u);
            return;
        }
    }
    give(ctx, 0u);
}

// Calls 0x08893E30 for id a1 with the big-endian value at +0xB4 of the object 0x0888F550 returns for a0.
void func_08890418(Runtime &rt, AllegrexContext &ctx) {
    const u32 id = argument(ctx, 1);
    u32 value;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 owner = call(rt, ctx, 0x0888F550u, {argument(ctx, 0), id});
        value = __builtin_bswap32(word(rt, owner + 0xB4u));
    }
    tail_call(ctx, 0x08893E30u, {id, value});
}

// Calls 0x08894264 for id a1 with the big-endian value at +0xAC of the object 0x0888F550 returns for a0.
void func_08890448(Runtime &rt, AllegrexContext &ctx) {
    const u32 id = argument(ctx, 1);
    u32 value;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 owner = call(rt, ctx, 0x0888F550u, {argument(ctx, 0), id});
        value = __builtin_bswap32(word(rt, owner + 0xACu));
    }
    tail_call(ctx, 0x08894264u, {id, value});
}

// Runs 0x08891424 and then 0x0889144C on the object a0.
void func_08891460(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08891424u, {object});
    }
    tail_call(ctx, 0x0889144Cu, {object});
}

// a0 points to an object pointer: runs 0x08891460 on the object's +0x14 part, then 0x088DA7E8 on its word at +0x8C.
void func_08891574(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    u32 field_8C;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08891460u, {word(rt, holder) + 0x14u});
        const u32 object = word(rt, holder);
        give(ctx, object);
        field_8C = word(rt, object + 0x8Cu);
    }
    tail_call(ctx, 0x088DA7E8u, {field_8C});
}

// Copies a2 bytes from a1 into the buffer of a0 (pointer +0, size +4) when they fit and 0x08891124 accepts them, then calls
// 0x0888F53C on it. Returns 1 when stored, else 0.
void func_08891710(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    if (word(rt, self + 4u) < count || call(rt, ctx, 0x08891124u, {source, count, count}) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 buffer = word(rt, self);
    put(rt, self + 4u, count);
    call(rt, ctx, guest::memcpy, {buffer, source, count});
    const u32 size = word(rt, self + 4u);
    call(rt, ctx, 0x0888F53Cu, {self + 8u, word(rt, self), size});
    give(ctx, 1u);
}

// a0 = self. When the owner (+4) has a list at +0x628 and the value 0x088CEF70 gives for it reaches the limit of the current
// slot (+0x74), the two slot indices (+0x70, +0x74) swap and 0x088DF160 fills the other slot (+0x5C, +0x50). Returns 0.
void func_088918F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 list = word(rt, word(rt, self + 4u) + 0x628u);
    if (list != 0u) {
        const u32 value = call(rt, ctx, 0x088CEF70u, {list});
        const u32 index = word(rt, self + 0x74u);
        if (signed_of(value) >= s32_at(rt, self + index * 4u + 0x5Cu)) {
            const u32 previous = word(rt, self + 0x70u);
            const u32 field_18 = word(rt, self + 0x18u);
            const u32 owner = word(rt, self + 4u);
            const u32 slot = self + previous * 4u;
            put(rt, self + 0x70u, index);
            put(rt, self + 0x74u, previous);
            put(rt, slot + 0x5Cu, value);
            const u32 handle = call(rt, ctx, 0x088DF160u, {owner, field_18, index, value});
            put(rt, slot + 0x50u, handle);
        }
    }
    give(ctx, 0u);
}

// a0 = self, a1 = buffer (may be 0), a2 = its size. Splits the buffer into three parts of a third of the size rounded down to
// 16 (pointers +0x2C, sizes +0x38), calls 0x0888F53C on each, then resets the state and calls 0x08891460. Returns 0.
void func_08891A74(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 buffer = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    if (buffer != 0u) {
        const u32 part = (argument(ctx, 2) / 3u) & ~0xFu;
        put(rt, self + 0x2Cu, buffer);
        const u32 second = buffer + part;
        put(rt, self + 0x34u, part + second);
        put(rt, self + 0x40u, part);
        put(rt, self + 0x3Cu, part);
        put(rt, self + 0x38u, part);
        put(rt, self + 0x30u, second);
        for (u32 i = 0u; i < 3u; ++i) {
            const u32 target = word(rt, self + 0x44u + i * 4u);
            const u32 start = word(rt, self + 0x2Cu + i * 4u);
            const u32 size = word(rt, self + 0x38u + i * 4u);
            call(rt, ctx, 0x0888F53Cu, {target, start, size});
        }
    }
    put(rt, self + 0x74u, 1u);
    put(rt, self + 0x70u, 0u);
    put8(rt, self + 0x6Bu, 0u);
    put8(rt, self + 0x6Cu, 0u);
    call(rt, ctx, 0x08891460u, {self});
    give(ctx, 0u);  // left by the delay loop that follows the call
}

// a0 = self. Gets a handle from 0x088DF160 (0x481907FF = none) and, if the info of 0x088DA788 is free (+0x199) and the handle
// is not above the current slot's (+0x50), swaps slots and registers it (0x08891488). Returns 1 once registered, else 0.
void func_08891C5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 handle = call(rt, ctx, 0x088DF160u, {word(rt, self + 4u), word(rt, self + 0x18u)});
    if (handle == 0x481907FFu) {
        give(ctx, 0u);
        return;
    }
    const u32 field_18 = word(rt, self + 0x18u);
    const u32 info = call(rt, ctx, 0x088DA788u, {word(rt, self + 4u), field_18});
    if (u8_at(rt, info + 0x199u) != 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 index = word(rt, self + 0x74u);
    if (word(rt, self + index * 4u + 0x50u) < handle) {
        give(ctx, 0u);
        return;
    }
    const u32 pending = word(rt, self + 0x70u);
    put(rt, self + 0x70u, index);
    put(rt, self + 0x74u, pending);
    put(rt, self + pending * 4u + 0x50u, handle);
    if (call(rt, ctx, 0x08891488u, {self, index}) != 0u && word(rt, self + 0x58u) >= handle) {
        call(rt, ctx, 0x0889144Cu, {self});
    }
    give(ctx, 1u);
}

// a0 = self, a1 = a byte flag. If the byte at +0xA0 and the word at +0 are set: clears the byte, runs 0x08891D60 on +0x14 and the
// virtual +0x20 of the object at +0x94, then 0x08890E8C(self + 8, word +0x8C, flag).
void func_08891E78(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flag = argument(ctx, 1) & 0xFFu;
    u32 field_8C;
    {
        GuestFrame frame(ctx, 0x10u);
        if (u8_at(rt, self + 0xA0u) == 0u || word(rt, self) == 0u) {
            give(ctx, 0u);
            return;
        }
        put8(rt, self + 0xA0u, 0u);
        call(rt, ctx, 0x08891D60u, {self + 0x14u, 0u});
        const u32 object = word(rt, self + 0x94u);
        call_virtual(rt, ctx, object, 0x20u, {object});
        field_8C = word(rt, self + 0x8Cu);
    }
    tail_call(ctx, 0x08890E8Cu, {self + 8u, field_8C, flag});
}

// a0 = self. If word +0 is set: reads the entries of the object at +0x94 into a stack array, hands each with its two companions
// to 0x08896040, notifies the object (virtual +0x1C), sets byte +0xA0 and returns 1; else returns 0.
void func_08891F04(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    if (word(rt, self) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 count = call(rt, ctx, 0x088F8BACu, {word(rt, self + 0x94u), 0u, 0u});
    const u32 stream = self + 8u;
    call(rt, ctx, 0x0888F53Cu, {stream, word(rt, self), word(rt, self + 4u)});
    const u32 last = u8_at(rt, self + 0x10u) != 0u ? 0u : 0xFFFFFFFFu;
    call(rt, ctx, 0x0888FBF8u,
         {stream, word(rt, self + 0x8Cu), word(rt, self + 0x90u), word(rt, self + 0x94u), word(rt, self + 0x98u),
          word(rt, self + 0x9Cu), count, last});
    GuestFrame array(ctx, (count * 4u + 0x1Eu) & ~0xFu);  // variable-size stack array, released on return
    const u32 entries = array.at(0u);
    call(rt, ctx, 0x088F8BACu, {word(rt, self + 0x94u), entries, count});
    if (signed_of(count) > 0) {
        u32 index = 0u;
        do {
            const u32 entry = word(rt, entries + index * 4u);
            const u32 first = call(rt, ctx, 0x08890C5Cu, {stream, index});
            const u32 second = call(rt, ctx, 0x08890B20u, {stream, index});
            call(rt, ctx, 0x08896040u, {entry, first, second});
            ++index;
        } while (index != count);
    }
    const u32 object = word(rt, self + 0x94u);
    call_virtual(rt, ctx, object, 0x1Cu, {object});
    put8(rt, self + 0xA0u, 1u);
    call(rt, ctx, 0x088910B8u, {self + 0x14u});
    give(ctx, 1u);
}

} // namespace st_0888FE78
} // namespace gt::game

GT_DECOMP(0x0888FE78u, gt::game::st_0888FE78::func_0888FE78, gt::ReturnKind::Word);
GT_DECOMP(0x0888FF7Cu, gt::game::st_0888FE78::func_0888FF7C, gt::ReturnKind::Word);
GT_DECOMP(0x08890418u, gt::game::st_0888FE78::func_08890418, gt::ReturnKind::Word);
GT_DECOMP(0x08890448u, gt::game::st_0888FE78::func_08890448, gt::ReturnKind::Word);
GT_DECOMP(0x08891460u, gt::game::st_0888FE78::func_08891460, gt::ReturnKind::Word);
GT_DECOMP(0x08891574u, gt::game::st_0888FE78::func_08891574, gt::ReturnKind::Word);
GT_DECOMP(0x08891710u, gt::game::st_0888FE78::func_08891710, gt::ReturnKind::Word);
GT_DECOMP(0x088918F8u, gt::game::st_0888FE78::func_088918F8, gt::ReturnKind::Word);
GT_DECOMP(0x08891A74u, gt::game::st_0888FE78::func_08891A74, gt::ReturnKind::Word);
GT_DECOMP(0x08891C5Cu, gt::game::st_0888FE78::func_08891C5C, gt::ReturnKind::Word);
GT_DECOMP(0x08891E78u, gt::game::st_0888FE78::func_08891E78, gt::ReturnKind::Word);
GT_DECOMP(0x08891F04u, gt::game::st_0888FE78::func_08891F04, gt::ReturnKind::Word);
