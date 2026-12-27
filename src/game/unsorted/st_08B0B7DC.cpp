// Structured rewrites of functions from 08B0B7DC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B0.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (): walks the list at 0x08D7734C (node+4 is an object) calling its vtable slots +0x1C, +0x24, +0x28 and +0x2C in passes.
// Answers 0 when a slot answers 0 (a +0x24 failure skips +0x28 but still runs +0x2C), else 1.
GT_FUNCTION(0x08B0DAB8u, func_08B0DAB8, Word, (Game &game)) {
    constexpr u32 kHead = 0x08D7734Cu;
    Frame frame(game, 0x10u);
    for (Ptr<Object_08B0DAB8_node> node = word(game, kHead); node != 0u; node = node->f0) {
        const u32 object = node->f4;
        if (call_virtual(game, object, 0x1Cu, {object}).v0 == 0u) {
            return 0u;
        }
    }
    u32 flag = 1u;
    for (Ptr<Object_08B0DAB8_node_v2> node = word(game, kHead); node != 0u; node = node->f0) {
        const u32 object = node->f4;
        if (call_virtual(game, object, 0x24u, {object}).v0 == 0u) {
            flag = 0u;
            break;
        }
    }
    if (flag != 0u) {
        for (Ptr<Object_08B0DAB8_node_v3> node = word(game, kHead); node != 0u; node = node->f0) {
            const u32 object = node->f4;
            if (call_virtual(game, object, 0x28u, {object}).v0 == 0u) {
                flag = 0u;
                break;
            }
        }
    }
    for (Ptr<Object_08B0DAB8_node_v4> node = word(game, kHead); node != 0u; node = node->f0) {
        const u32 object = node->f4;
        if (call_virtual(game, object, 0x2Cu, {object}).v0 == 0u) {
            return 0u;
        }
    }
    return flag;
}

// Destroys the object in field +0x90 of `self` (0x08B2E28C) and clears the field; v0 keeps the old pointer unless the callee changes it.
GT_FUNCTION(0x08B103ECu, func_08B103EC, Word, (Game &game, Ptr<Object_08B103EC> self)) {
    Ptr<u32> result = 0u;
    Frame frame(game, 0x10u);
    const Ptr<u32> object = self->f64.f2C.f0;
    result = object;
    if (object != 0u) {
        result = func_08B2E28C(game, pointer_cast<Object_08B2E1AC>(object));
        self->f64.f2C.f0 = 0u;
    }
    return result;
}

// (self): when the flag byte at 0x08D47494 is set, runs 0x08B34888 on 0x08D47468, 0x08B1FCD4(0x08D4745C, self + 4)
// and tails 0x08B34B24(0x08D47468); otherwise returns with v0 = 0x08D40000.
GT_FUNCTION(0x08B10F7Cu, func_08B10F7C, Void, (Game &game, Ptr<Object_08B10F7C> self)) {
    if (u8_at(game, 0x08D47494u) == 0u) return;
    {
        Frame frame(game, 0x10u);
        func_08B34888(game, 0x08D47468u);
        func_08B1FCD4(game, 0x08D4745Cu, address_of(self->f4));
    }
    func_08B34B24(game, 0x08D47468u);
}

// (kind, code): with code 0xFFFF, kind 1 runs 0x08B28D34 on 0x08D47468 and tails 0x08C4C85C(0x08D4745C); kind 0 installs
// 0x08CD7D50 at 0x08D4745C (0x08B1FD74) and tails 0x08B28BE0(0x08D47468); other inputs just return.
GT_FUNCTION(0x08B1171Cu, func_08B1171C, Void, (Game &game, u32 kind, u32 code)) {
    if (kind == 1u) {
        if (code != 0xFFFFu) return;
        {
            Frame frame(game, 0x10u);
            func_08B28D34(game, 0x08D47468u);
        }
        func_08C4C85C(game, 0x08D4745Cu);
        return;
    }
    if (kind != 0u) return;
    if (code != 0xFFFFu) return;
    {
        Frame frame(game, 0x10u);
        put(game, 0x08D4745Cu, 0x08CD7D50u);
        func_08B1FD74(game, 0x08D4745Cu);
    }
    func_08B28BE0(game);
}

// Tears down the object at `self`: sets the 0x08CD7CA8 vtable, runs 0x08B10F7C on it and 0x08B28BE0 on +0x64, then for the members
// at +0x58, +0x4C and +0x40 sets the 0x08CD7C98 vtable and runs 0x08B1FD74; tails 0x08B28BE0(self + 0x14).
GT_FUNCTION(0x08B11918u, func_08B11918, Void, (Game &game, Ptr<Object_08B11830> self)) {
    {
        Frame frame(game, 0x10u);
        self->f0 = 0x08CD7CA8u;
        func_08B10F7C(game, pointer_cast<Object_08B10F7C>(self));
        func_08B28BE0(game);
        for (const u32 offset : {0x58u, 0x4Cu, 0x40u}) {
            put(game, self + offset, 0x08CD7C98u);
            func_08B1FD74(game, self + offset);
        }
    }
    func_08B28BE0(game);
}

} // namespace gt::game
