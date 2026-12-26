// Functions from 08C5C000 on, in address order.
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08C5D020u, func_08C5D020, Void, (Game &game, u32 self, u32 name, u32 a2)) {
    Frame frame(game, 0x20u);
    put(game, self + 4u, a2 != 0u ? 1u : 0u);
    put(game, self, 0x08CDB798u);
    put(game, self + 8u, 0u);
    func_08B60DB8(game, self);
    put(game, self, 0x08CDB930u);
    if (gt_libc_strcmp(game, name, 0x08CB57E4u) == 0u) return;
    if (gt_libc_strcmp(game, name, 0x08CB57E8u) == 0u) return;
    func_08B61B90(game, frame.at(0u), name);
    func_08B60DB8(game, self);
    func_08B61BC8(game, frame.at(0u));
}

GT_FUNCTION(0x08C5D104u, func_08C5D104, Void, (Game &game, u32 self, u32 name, u32 a2)) {
    Frame frame(game, 0x20u);
    put(game, self + 4u, a2 != 0u ? 1u : 0u);
    put(game, self, 0x08CDB798u);
    put(game, self + 8u, 0u);
    func_08B60DB8(game, self);
    put(game, self, 0x08CDB930u);
    if (gt_libc_strcmp(game, name, 0x08CB57E4u) == 0u) return;
    if (gt_libc_strcmp(game, name, 0x08CB57E8u) == 0u) return;
    func_08B61B90(game, frame.at(0u), name);
    func_08B60DB8(game, self);
    func_08B61BC8(game, frame.at(0u));
}

// Sets the vtable at +0 to 0x08CDB9E0 and the word at +4 to (a1 != 0); returns nothing.
GT_FUNCTION(0x08C5D1E8u, func_08C5D1E8, Void, (Game &game, u32 self, u32, u32 a2)) {
    const u32 flag = a2 != 0u ? 1u : 0u;
    put(game, self + 0x0u, 0x08CDB9E0u);
    put(game, self + 0x4u, flag);
}

// Constructs a boolean value object.
GT_FUNCTION(0x08C5D200u, func_08C5D200, Word, (Game &game, u32 self, u32, u32 a2)) {
    const u32 value = a2 != 0u ? 1u : 0u;
    put(game, self, 0x08CDB9E0u);
    put(game, self + 0x4u, value);
    return 0x08CDB9E0u;
}

// Sets the vtable pointer to 0x08CDBA20 and stores a flag (argument is nonzero) at +4.
GT_FUNCTION(0x08C5D218u, func_08C5D218, Word, (Game &game, u32 self, u32, u32 a2)) {
    const u32 flag = a2 != 0u ? 1u : 0u;
    put(game, self, 0x08CDBA20u);
    put(game, self + 0x4u, flag);
    return 0x08CDBA20u;
}

// Sets the vtable pointer to 0x08CDBA20 and stores a flag (argument is nonzero) at +4.
GT_FUNCTION(0x08C5D230u, func_08C5D230, Word, (Game &game, u32 self, u32, u32 a2)) {
    const u32 flag = a2 != 0u ? 1u : 0u;
    put(game, self, 0x08CDBA20u);
    put(game, self + 0x4u, flag);
    return 0x08CDBA20u;
}

GT_FUNCTION(0x08C5D248u, func_08C5D248, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    {
        u32 value_at_4 = a1 != 0u ? 1u : 0u;
        const u32 self = a0;
        put(game, self + 4u, value_at_4);
        put(game, self, 0x08CDB838u);
        put(game, self + 8u, 0u);
        return func_08B60910(game, self);
    }
}

GT_FUNCTION(0x08C5D2A8u, func_08C5D2A8, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    {
        u32 value_at_4 = a1 != 0u ? 1u : 0u;
        const u32 self = a0;
        put(game, self + 4u, value_at_4);
        put(game, self, 0x08CDB838u);
        put(game, self + 8u, 0u);
        return func_08B60910(game, self);
    }
}

GT_FUNCTION(0x08C5D308u, func_08C5D308, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    {
        u32 value_at_4 = a2 != 0u ? 1u : 0u;
        u32 value_at_8 = a1;
        const u32 self = a0;
        put(game, self + 4u, value_at_4);
        put(game, self, 0x08CDB838u);
        put(game, self + 8u, value_at_8);
        return func_08B60910(game, self);
    }
}

GT_FUNCTION(0x08C5D368u, func_08C5D368, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    {
        u32 value_at_4 = a2 != 0u ? 1u : 0u;
        u32 value_at_8 = a1;
        const u32 self = a0;
        put(game, self + 4u, value_at_4);
        put(game, self, 0x08CDB838u);
        put(game, self + 8u, value_at_8);
        return func_08B60910(game, self);
    }
}

GT_FUNCTION(0x08C5D478u, func_08C5D478, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    {
        u32 value_at_4 = a1 != 0u ? 1u : 0u;
        const u32 self = a0;
        put(game, self + 4u, value_at_4);
        put(game, self, 0x08CDB800u);
        put(game, self + 8u, 0u);
        return func_08B60C98(game, self);
    }
}

GT_FUNCTION(0x08C5D4D8u, func_08C5D4D8, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    {
        u32 value_at_4 = a1 != 0u ? 1u : 0u;
        const u32 self = a0;
        put(game, self + 4u, value_at_4);
        put(game, self, 0x08CDB800u);
        put(game, self + 8u, 0u);
        return func_08B60C98(game, self);
    }
}

// Sets the vtable at +0 to 0x08CDBAB8, the word at +4 to (a1 != 0), and zeroes the rest of the object.
GT_FUNCTION(0x08C5D6A8u, func_08C5D6A8, Void, (Game &game, u32 self, u32 a1)) {
    const u32 flag = a1 != 0u ? 1u : 0u;
    put(game, self + 0x4u, flag);
    put(game, self + 0x0u, 0x08CDBAB8u);
    put8(game, self + 0x43u, 0u);
    put(game, self + 0x8u, 0u);
    put(game, self + 0xCu, 0u);
    put8(game, self + 0x10u, 0u);
    put8(game, self + 0x11u, 0u);
    put8(game, self + 0x12u, 0u);
    put(game, self + 0x14u, 0u);
    put(game, self + 0x18u, 0u);
    put(game, self + 0x1Cu, 0u);
    put(game, self + 0x20u, 0u);
    put(game, self + 0x24u, 0u);
    put(game, self + 0x28u, 0u);
    put(game, self + 0x2Cu, 0u);
    put(game, self + 0x30u, 0u);
    put(game, self + 0x34u, 0u);
}

// Constructor: vtable, the flag a1 != 0, everything else zero.
GT_FUNCTION(0x08C5D6FCu, func_08C5D6FC, Void, (Game &game, u32 self, u32 a1)) {
    put(game, self + 4u, a1 != 0u ? 1u : 0u);
    put(game, self, 0x08CDBAB8u);
    put8(game, self + 0x43u, 0u);
    put(game, self + 8u, 0u);
    put(game, self + 0xCu, 0u);
    put8(game, self + 0x10u, 0u);
    put8(game, self + 0x11u, 0u);
    put8(game, self + 0x12u, 0u);
    for (u32 offset = 0x14u; offset <= 0x34u; offset += 4u) put(game, self + offset, 0u);
}

// func_08C5D6FC with other constants:
GT_FUNCTION(0x08C5D750u, func_08C5D750, Void, (Game &game, u32 self, u32 a1)) {
    put(game, self + 4u, a1 != 0u ? 1u : 0u);
    put(game, self, 0x08CDBAC8u);
    put8(game, self + 0x43u, 0u);
    put(game, self + 8u, 0u);
    put(game, self + 0xCu, 0u);
    put8(game, self + 0x10u, 0u);
    put8(game, self + 0x11u, 0u);
    put8(game, self + 0x12u, 0u);
    for (u32 offset = 0x14u; offset <= 0x34u; offset += 4u) put(game, self + offset, 0u);
}

GT_FUNCTION(0x08C5D7A4u, func_08C5D7A4, Void, (Game &game, u32 self, u32 a1)) {
    put(game, self + 4u, a1 != 0u ? 1u : 0u);
    put(game, self, 0x08CDBAC8u);
    put8(game, self + 0x43u, 0u);
    put(game, self + 8u, 0u);
    put(game, self + 0xCu, 0u);
    put8(game, self + 0x10u, 0u);
    put8(game, self + 0x11u, 0u);
    put8(game, self + 0x12u, 0u);
    for (u32 offset = 0x14u; offset <= 0x34u; offset += 4u) put(game, self + offset, 0u);
}

// Constructs a boolean value object.
GT_FUNCTION(0x08C5D7F8u, func_08C5D7F8, Word, (Game &game, u32 self, u32 a1)) {
    const u32 value = a1 != 0u ? 1u : 0u;
    put(game, self, 0x08CDB900u);
    put(game, self + 0x4u, value);
    return 0x08CDB900u;
}

// Sets the vtable pointer to 0x08CDB900 and stores a flag (argument is nonzero) at +4.
GT_FUNCTION(0x08C5D810u, func_08C5D810, Word, (Game &game, u32 self, u32 a1)) {
    const u32 flag = a1 != 0u ? 1u : 0u;
    put(game, self, 0x08CDB900u);
    put(game, self + 0x4u, flag);
    return 0x08CDB900u;
}

// Sets the vtable pointer to 0x08CDB918 and stores a flag (argument is nonzero) at +4.
GT_FUNCTION(0x08C5D828u, func_08C5D828, Word, (Game &game, u32 self, u32 a1)) {
    const u32 flag = a1 != 0u ? 1u : 0u;
    put(game, self, 0x08CDB918u);
    put(game, self + 0x4u, flag);
    return 0x08CDB918u;
}

// Sets the vtable pointer to 0x08CDB918 and stores a flag (argument is nonzero) at +4.
GT_FUNCTION(0x08C5D840u, func_08C5D840, Word, (Game &game, u32 self, u32 a1)) {
    const u32 flag = a1 != 0u ? 1u : 0u;
    put(game, self, 0x08CDB918u);
    put(game, self + 0x4u, flag);
    return 0x08CDB918u;
}

GT_FUNCTION(0x08C5D858u, func_08C5D858, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    {
        u32 value_at_4 = a1 != 0u ? 1u : 0u;
        const u32 self = a0;
        put(game, self + 4u, value_at_4);
        put(game, self, 0x08CDB798u);
        put(game, self + 8u, 0u);
        return func_08B60DB8(game, self);
    }
}

GT_FUNCTION(0x08C5D8B4u, func_08C5D8B4, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    {
        u32 value_at_4 = a1 != 0u ? 1u : 0u;
        const u32 self = a0;
        put(game, self + 4u, value_at_4);
        put(game, self, 0x08CDB798u);
        put(game, self + 8u, 0u);
        return func_08B60DB8(game, self);
    }
}

GT_FUNCTION(0x08C5D910u, func_08C5D910, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    {
        u32 value_at_4 = a2 != 0u ? 1u : 0u;
        u32 value_at_8 = a1;
        const u32 self = a0;
        put(game, self + 4u, value_at_4);
        put(game, self, 0x08CDB798u);
        put(game, self + 8u, value_at_8);
        return func_08B60DB8(game, self);
    }
}

GT_FUNCTION(0x08C5D96Cu, func_08C5D96C, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    {
        u32 value_at_4 = a2 != 0u ? 1u : 0u;
        u32 value_at_8 = a1;
        const u32 self = a0;
        put(game, self + 4u, value_at_4);
        put(game, self, 0x08CDB798u);
        put(game, self + 8u, value_at_8);
        return func_08B60DB8(game, self);
    }
}

// Sets the vtable at +0 to 0x08CDBAD8, the word at +4 to (a1 != 0), and zeroes a series of fields.
GT_FUNCTION(0x08C5DA78u, func_08C5DA78, Void, (Game &game, u32 self, u32 a1)) {
    const u32 flag = a1 != 0u ? 1u : 0u;
    put(game, self + 0x4u, flag);
    put(game, self + 0x0u, 0x08CDBAD8u);
    put8(game, self + 0x64u, 0u);
    put(game, self + 0x8u, 0u);
    put(game, self + 0xCu, 0u);
    put8(game, self + 0x10u, 0u);
    put(game, self + 0x14u, 0u);
    put(game, self + 0x18u, 0u);
    put(game, self + 0x1Cu, 0u);
    put(game, self + 0x20u, 0u);
    put8(game, self + 0x24u, 0u);
    put8(game, self + 0x25u, 0u);
}

// Constructor: vtable, a flag and cleared fields.
GT_FUNCTION(0x08C5DAB8u, func_08C5DAB8, Void, (Game &game, u32 self, u32 a1)) {
    const u32 flag = a1 != 0u ? 1u : 0u;
    put(game, self + 0x4u, flag);
    put(game, self, 0x08CDBAD8u);
    put8(game, self + 0x64u, 0u);
    put(game, self + 0x8u, 0u);
    put(game, self + 0xCu, 0u);
    put8(game, self + 0x10u, 0u);
    put(game, self + 0x14u, 0u);
    put(game, self + 0x18u, 0u);
    put(game, self + 0x1Cu, 0u);
    put(game, self + 0x20u, 0u);
    put8(game, self + 0x24u, 0u);
    put8(game, self + 0x25u, 0u);
}

// Sets the vtable pointer to 0x08CDB958 and stores a flag (argument is nonzero) at +4.
GT_FUNCTION(0x08C5DAF8u, func_08C5DAF8, Word, (Game &game, u32 self, u32 a1)) {
    const u32 flag = a1 != 0u ? 1u : 0u;
    put(game, self, 0x08CDB958u);
    put(game, self + 0x4u, flag);
    return 0x08CDB958u;
}

// Sets the vtable pointer to 0x08CDB958 and stores a flag (argument is nonzero) at +4.
GT_FUNCTION(0x08C5DB10u, func_08C5DB10, Word, (Game &game, u32 self, u32 a1)) {
    const u32 flag = a1 != 0u ? 1u : 0u;
    put(game, self, 0x08CDB958u);
    put(game, self + 0x4u, flag);
    return 0x08CDB958u;
}

// Sets the vtable pointer to 0x08CDB998 and stores a flag (argument is nonzero) at +4.
GT_FUNCTION(0x08C5DB28u, func_08C5DB28, Word, (Game &game, u32 self, u32 a1)) {
    const u32 flag = a1 != 0u ? 1u : 0u;
    put(game, self, 0x08CDB998u);
    put(game, self + 0x4u, flag);
    return 0x08CDB998u;
}

// Sets the vtable pointer to 0x08CDB998 and stores a flag (argument is nonzero) at +4.
GT_FUNCTION(0x08C5DB40u, func_08C5DB40, Word, (Game &game, u32 self, u32 a1)) {
    const u32 flag = a1 != 0u ? 1u : 0u;
    put(game, self, 0x08CDB998u);
    put(game, self + 0x4u, flag);
    return 0x08CDB998u;
}

// 0x08C5DB58: makes a0 a 0x08CDB7F0 object with the flag (a1 != 0) at +4 and 0 at +8; 0x08B5C274(a0, flag) sets +0x10 and
// 0x08B610C0(a0, 0) is the result (v0 and v1 from that call).
GT_FUNCTION(0x08C5DB58u, func_08C5DB58, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    const u32 flag = a1 != 0u ? 1u : 0u;
    put(game, self + 4u, flag);
    put(game, self, 0x08CDB7F0u);
    put(game, self + 8u, 0u);
    const u32 answer = func_08B5C274(game);
    put(game, self + 0x10u, answer);
    return func_08B610C0(game, self);
}

// 0x08C5DBC0: the same as 0x08C5DB58.
GT_FUNCTION(0x08C5DBC0u, func_08C5DBC0, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    const u32 flag = a1 != 0u ? 1u : 0u;
    put(game, self + 4u, flag);
    put(game, self, 0x08CDB7F0u);
    put(game, self + 8u, 0u);
    const u32 answer = func_08B5C274(game);
    put(game, self + 0x10u, answer);
    return func_08B610C0(game, self);
}

// 0x08C5DC28: makes a0 a 0x08CDB7F0 object with the flag (a2 != 0) at +4 and a1 at +8; 0x08B5C274(a0, a1, flag) sets +0x10 and
// 0x08B610C0(a0, 0) is the result (v0 and v1 from that call).
GT_FUNCTION(0x08C5DC28u, func_08C5DC28, Word, (Game &game, u32 self, u32 value, u32 a2)) {
    Frame frame(game, 0x10u);
    const u32 flag = a2 != 0u ? 1u : 0u;
    put(game, self + 4u, flag);
    put(game, self, 0x08CDB7F0u);
    put(game, self + 8u, value);
    const u32 answer = func_08B5C274(game);
    put(game, self + 0x10u, answer);
    return func_08B610C0(game, self);
}

// Constructor: vtable, one flag and everything else zero.
GT_FUNCTION(0x08C5DEB8u, func_08C5DEB8, Void, (Game &game, u32 self, u32 a1)) {
    put(game, self + 0x4u, a1 != 0 ? 1u : 0u);
    put(game, self + 0x0u, 0x08CDB7E0u);
    for (u32 offset = 0x8u; offset <= 0x84u; offset += 4u) put(game, self + offset, 0u);
    put8(game, self + 0xC4u, 0u);
    for (u32 offset = 0x88u; offset <= 0xC0u; offset += 4u) put(game, self + offset, 0u);
}

// func_08C5DEB8 with other constants:
GT_FUNCTION(0x08C5DF90u, func_08C5DF90, Void, (Game &game, u32 self, u32 a1)) {
    put(game, self + 0x4u, a1 != 0 ? 1u : 0u);
    put(game, self + 0x0u, 0x08CDB7E0u);
    for (u32 offset = 0x8u; offset <= 0x84u; offset += 4u) put(game, self + offset, 0u);
    put8(game, self + 0xC4u, 0u);
    for (u32 offset = 0x88u; offset <= 0xC0u; offset += 4u) put(game, self + offset, 0u);
}

// Sets the vtable pointer to 0x08CDB9C8 and stores a flag (argument is nonzero) at +4.
GT_FUNCTION(0x08C5E068u, func_08C5E068, Word, (Game &game, u32 self, u32 a1)) {
    const u32 flag = a1 != 0u ? 1u : 0u;
    put(game, self, 0x08CDB9C8u);
    put(game, self + 0x4u, flag);
    return 0x08CDB9C8u;
}

// Sets the vtable pointer to 0x08CDB9C8 and stores a flag (argument is nonzero) at +4.
GT_FUNCTION(0x08C5E080u, func_08C5E080, Word, (Game &game, u32 self, u32 a1)) {
    const u32 flag = a1 != 0u ? 1u : 0u;
    put(game, self, 0x08CDB9C8u);
    put(game, self + 0x4u, flag);
    return 0x08CDB9C8u;
}

// Sets the vtable pointer to 0x08CDB9F8 and stores a flag (argument is nonzero) at +4.
GT_FUNCTION(0x08C5E098u, func_08C5E098, Word, (Game &game, u32 self, u32 a1)) {
    const u32 flag = a1 != 0u ? 1u : 0u;
    put(game, self, 0x08CDB9F8u);
    put(game, self + 0x4u, flag);
    return 0x08CDB9F8u;
}

// Sets the vtable pointer to 0x08CDB9F8 and stores a flag (argument is nonzero) at +4.
GT_FUNCTION(0x08C5E0B0u, func_08C5E0B0, Word, (Game &game, u32 self, u32 a1)) {
    const u32 flag = a1 != 0u ? 1u : 0u;
    put(game, self, 0x08CDB9F8u);
    put(game, self + 0x4u, flag);
    return 0x08CDB9F8u;
}

GT_FUNCTION(0x08C5E120u, func_08C5E120, Word, (Game &game, u32 self, u32 flag, u32 name)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    func_08C5E0C8(game, self, name);
    put(game, self, 0x08CDBA48u);
    if ((result = gt_libc_strcmp(game, flag, 0x08CB57E4u)) != 0u) {
        if ((result = gt_libc_strcmp(game, flag, 0x08CB57E8u)) != 0u) {
            func_08B61BC8(game, self + 8u);
            return func_08B61B90(game, self + 8u, flag);
        }
    }
    return result;
}

GT_FUNCTION(0x08C5E1DCu, func_08C5E1DC, Word, (Game &game, u32 self, u32 flag, u32 name)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    func_08C5E0C8(game, self, name);
    put(game, self, 0x08CDBA48u);
    if ((result = gt_libc_strcmp(game, flag, 0x08CB57E4u)) != 0u) {
        if ((result = gt_libc_strcmp(game, flag, 0x08CB57E8u)) != 0u) {
            func_08B61BC8(game, self + 8u);
            return func_08B61B90(game, self + 8u, flag);
        }
    }
    return result;
}

GT_FUNCTION(0x08C5E298u, func_08C5E298, Word, (Game &game, u32 self, u32 a1)) {
    const u32 flag = a1 != 0u ? 1u : 0u;
    Frame frame(game, 0x10u);
    put(game, self + 4u, flag);
    put(game, self, 0x08CDB870u);
    const u32 result = func_08B5C230(game);
    put(game, self + 8u, result);
    return result;
}

GT_FUNCTION(0x08C5E450u, func_08C5E450, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    u32 result = 0u;
    Frame frame(game, 0x20u);
    {
        u32 slot = frame.at(0x0u);
        const u32 self = a0;
        put(game, self + 4u, a2 != 0u ? 1u : 0u);
        put(game, self, 0x08CDB7C0u);
        put(game, slot, a1);
        put(game, self + 8u, (result = func_08B61BD0(game)));
    }
    return result;
}

GT_FUNCTION(0x08C5FAA8u, func_08C5FAA8, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDB7C0u);
    {
        Frame frame(game, 0x10u);
        func_08B61BC8(game, self + 8u);
    }
    return func_08B5C280(game, self);
}

GT_FUNCTION(0x08C5FAFCu, func_08C5FAFC, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CDB7C0u);
    {
        Frame frame(game, 0x10u);
        func_08B61BC8(game, self + 8u);
    }
    return func_08B5C280(game, self);
}

GT_FUNCTION(0x08C5FB50u, func_08C5FB50, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        {
            put(game, self, 0x08CDB7C0u);
            func_08B61BC8(game, self + 8u);
            func_08B5C280(game, self);
        }
    }
    func_08B64654(game, self);
}

} // namespace gt::game
