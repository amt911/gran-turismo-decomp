// Structured rewrites of functions from 0888FE78 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0886.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Word at +0x10 (big-endian) of 32-byte entry a1 in the table (+0xDC) of the object 0x0888F550 returns for a0.
GT_FUNCTION(0x0888FE78u, func_0888FE78, Word, (Game &game, u32 a0, u32 index)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_0888FE78_owner> owner = func_0888F550(game, a0);
    const Ptr<Object_0888FE78_table> table = __builtin_bswap32(owner->fDC);
    return __builtin_bswap32(table[index].f10);
}

// 1 when id a1 is in the table of the object 0x0888F550 returns (count +0xD8, 32-byte entries at +0xDC, big-endian), else 0.
// Entry number a1 is tried first, then the table is searched from the start.
GT_FUNCTION(0x0888FF7Cu, func_0888FF7C, Word, (Game &game, u32 a0, u32 wanted)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_0888FF7C_owner> owner = func_0888F550(game, a0);
    const s32 count = signed_of(__builtin_bswap32(owner->fD8));
    const Ptr<Object_0888FF7C_table> table = __builtin_bswap32(owner->fDC);
    if (signed_of(wanted) < count && __builtin_bswap32(table[wanted].f0) == wanted) {
        return 1u;
    }
    for (s32 index = 0; index < count; ++index) {
        if (__builtin_bswap32(table[index].f0) == wanted) {
            return 1u;
        }
    }
    return 0u;
}

// Calls 0x08893E30 for id a1 with the big-endian value at +0xB4 of the object 0x0888F550 returns for a0.
GT_FUNCTION(0x08890418u, func_08890418, Void, (Game &game, u32 a0, Ptr<Object_08890418_1> id)) {
    u32 value;
    {
        Frame frame(game, 0x10u);
        const Ptr<Object_08890418_owner> owner = func_0888F550(game, a0);
        value = __builtin_bswap32(owner->fB4);
    }
    func_08893E30(game, id, value);
}

// Calls 0x08894264 for id a1 with the big-endian value at +0xAC of the object 0x0888F550 returns for a0.
GT_FUNCTION(0x08890448u, func_08890448, Void, (Game &game, u32 a0, Ptr<Object_08890448_1> id)) {
    u32 value;
    {
        Frame frame(game, 0x10u);
        const Ptr<Object_08890448_owner> owner = func_0888F550(game, a0);
        value = __builtin_bswap32(owner->fAC);
    }
    func_08894264(game, id, value);
}

// Runs 0x08891424 and then 0x0889144C on the object a0.
GT_FUNCTION(0x08891460u, func_08891460, Void, (Game &game, Ptr<Object_08891014> object)) {
    {
        Frame frame(game, 0x10u);
        func_08891424(game, object);
    }
    func_0889144C(game, object);
}

// a0 points to an object pointer: runs 0x08891460 on the object's +0x14 part, then 0x088DA7E8 on its word at +0x8C.
GT_FUNCTION(0x08891574u, func_08891574, Word, (Game &game, Ptr<Object_08891574> holder)) {
    u32 field_8C;
    {
        Frame frame(game, 0x10u);
        func_08891460(game, address_of(holder->f0->f14));
        const Ptr<Object_08891574_object> object = holder->f0;
        field_8C = object->f8C;
    }
    return func_088DA7E8(game, field_8C);
}

// Copies a2 bytes from a1 into the buffer of a0 (pointer +0, size +4) when they fit and 0x08891124 accepts them, then calls
// 0x0888F53C on it. Returns 1 when stored, else 0.
GT_FUNCTION(0x08891710u, func_08891710, Word, (Game &game, Ptr<Object_08891650> self, Ptr<u8> source, u32 count)) {
    Frame frame(game, 0x10u);
    if (self->f4 < count || func_08891124(game, source) == 0u) {
        return 0u;
    }
    const Ptr<Object_0880D054_2> buffer = self->f0;
    self->f4 = count;
    gt_libc_memcpy(game, buffer, source, count);
    const u32 size = self->f4;
    func_0888F53C(game, address_of(self->f8), pointer_cast<Object_0888F53C_1>(self->f0), size);
    return 1u;
}

// a0 = self. When the owner (+4) has a list at +0x628 and the value 0x088CEF70 gives for it reaches the limit of the current
// slot (+0x74), the two slot indices (+0x70, +0x74) swap and 0x088DF160 fills the other slot (+0x5C, +0x50). Returns 0.
GT_FUNCTION(0x088918F8u, func_088918F8, Void, (Game &game, Ptr<Object_08891014> self)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_088CEA34> list = pointer_cast<Object_088CEA34>(self->f4->f5E8.f28.f18);
    if (list != 0u) {
        const u32 value = func_088CEF70(game, list);
        const u32 index = self->f74;
        if (signed_of(value) >= signed_of(self->f5C[index])) {
            const u32 previous = self->f70;
            const u32 field_18 = self->f18;
            const Ptr<Object_08865F04_2> owner = self->f4;
            self->f70 = index;
            self->f74 = previous;
            self->f5C[previous] = value;
            const u32 handle = func_088DF160(game, owner, field_18);
            self->f50[previous] = handle;
        }
    }
}

// a0 = self, a1 = buffer (may be 0), a2 = its size. Splits the buffer into three parts of a third of the size rounded down to
// 16 (pointers +0x2C, sizes +0x38), calls 0x0888F53C on each, then resets the state and calls 0x08891460. Returns 0.
GT_FUNCTION(0x08891A74u, func_08891A74, Word, (Game &game, Ptr<Object_08891014> self, u32 buffer, u32 a2)) {
    Frame frame(game, 0x20u);
    if (buffer != 0u) {
        const u32 part = (a2 / 3u) & ~0xFu;
        self->f2C[0u] = buffer;
        const u32 second = buffer + part;
        self->f2C[2u] = part + second;
        self->f38[2u] = part;
        self->f38[1u] = part;
        self->f38[0u] = part;
        self->f2C[1u] = second;
        for (u32 i = 0u; i < 3u; ++i) {
            const Ptr<Object_0888F53C> target = self->f44[i];
            const u32 start = self->f2C[i];
            const u32 size = self->f38[i];
            func_0888F53C(game, target, start, size);
        }
    }
    self->f74 = 1u;
    self->f70 = 0u;
    self->f6B = 0u;
    self->f6C = 0u;
    func_08891460(game, self);
    return 0u;  // left by the delay loop that follows the call
}

// a0 = self. Gets a handle from 0x088DF160 (0x481907FF = none) and, if the info of 0x088DA788 is free (+0x199) and the handle
// is not above the current slot's (+0x50), swaps slots and registers it (0x08891488). Returns 1 once registered, else 0.
GT_FUNCTION(0x08891C5Cu, func_08891C5C, Void, (Game &game, Ptr<Object_08891014> self)) {
    Frame frame(game, 0x10u);
    const u32 handle = func_088DF160(game, self->f4, self->f18);
    if (handle == 0x481907FFu) {
        return;
    }
    const u32 field_18 = self->f18;
    const Ptr<Object_08891C5C_info> info = func_088DA788(game, self->f4, field_18);
    if (info->f199 != 0u) {
        return;
    }
    const u32 index = self->f74;
    if (self->f50[index] < handle) {
        return;
    }
    const u32 pending = self->f70;
    self->f70 = index;
    self->f74 = pending;
    self->f50[pending] = handle;
    if (func_08891488(game, self) != 0u && self->f58 >= handle) {
        func_0889144C(game, self);
    }
}

// a0 = self, a1 = a byte flag. If the byte at +0xA0 and the word at +0 are set: clears the byte, runs 0x08891D60 on +0x14 and the
// virtual +0x20 of the object at +0x94, then 0x08890E8C(self + 8, word +0x8C, flag).
GT_FUNCTION(0x08891E78u, func_08891E78, Void, (Game &game, Ptr<Object_088910E4> self, u32 a1)) {
    const u32 flag = a1 & 0xFFu;
    u32 field_8C;
    {
        Frame frame(game, 0x10u);
        if (self->fA0 == 0u || self->f0 == 0u) {
            return;
        }
        self->fA0 = 0u;
        func_08891D60(game, address_of(self->f14), 0u);
        const Ptr<Object_08865F04_2> object = self->f94;
        call_virtual(game, object, 0x20u, {object});
        field_8C = self->f8C;
    }
    func_08890E8C(game, self + 8u, field_8C, flag);
}

} // namespace gt::game
