// Structured rewrites of functions from 08AEC8C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D41.hpp"
#include "gt/types/08AE.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// a0 = object, a1 = case 0..7, a2/a3 = values: updates the 0x6C-byte entry selected by the word at object + 0x1C in the
// table whose pointer is at 0x08D41AD0 + 0x4B0, setting flag bits at entry + 4 (the jump table is at 0x08C92554).
GT_FUNCTION(0x08AEF484u, set_channel_parameter, Void, (Game &game, Ptr<Object_08AEF1D0> object, u32 which, Ptr<Object_08AEDBF8_1> first, u32 second)) {
    GT_FRAME(0x10u);
    if (which >= 8u) {
        return;
    }
    const u32 index = object->handle;
    const u32 offset = index * 0x6Cu;
    auto entry = [&]() { return static_cast<u32>(g_records_address->f0) + offset; };
    switch (which) {
    case 0: {
        if (first->f18 == 2u) {
            const u32 member = first->member;
            Ptr<Object_08AEF484_at_> at = entry();
            const u32 flags = at->f4;
            at->f14 = member;
            at->f4 = flags | 0x10u;
            at = entry();
            at->f8 = 1u;
            at->f4 |= 2u;
        } else {
            const Ptr<Object_08AEF484_holder> holder = first->holder;
            const u32 member_offset = first->member_offset;
            const u32 sum = holder->f8 + member_offset;
            Ptr<Object_08AEF484_at__v2> at = entry();
            at->f4 |= 4u;
            at->fC = sum;
            at = entry();
            at->f10 = first->f44;
            at->f4 |= 8u;
            at = entry();
            at->f30 = 0u;
            at->f4 |= 0x800u;
            at = entry();
            at->f34 = 0u;
            at->f4 |= 0x1000u;
            at = entry();
            at->f8 = 0u;
            at->f4 |= 2u;
        }
        const u32 state = with_bit_field(object->flags | 2u, 0u, 4u, 1u);
        object->f5 = 1u;
        object->flags = state;
        return;
    }
    case 2: {
        const Ptr<Object_08AEF484_at__v3> at = entry();
        at->f8 = 2u;
        at->f4 |= 2u;
        return;
    }
    case 3: {
        const Ptr<Object_08AEF484_at__v4> at = entry();
        at->f8 = 3u;
        at->f4 |= 2u;
        const u32 state = with_bit_field(object->flags, 0u, 1u, 1u);
        object->f5 = 1u;
        object->flags = state;
        return;
    }
    case 4:
        apply_panned_volumes(game, object, first);
        return;
    case 5: {
        const Ptr<Object_08AEF484_at__v5> at = entry();
        put16(game, &g_08D41AD0 + index * 2u + 0x3E4u, first);
        const u32 flags = at->f4;
        at->f2C = first;
        at->f4 = flags | 0x400u;
        return;
    }
    case 6: {
        const Ptr<Object_08AEF484_at__v6> at = entry();
        const u32 flags = at->f4;
        at->f18 = first;
        at->f4 = flags | 0x20u;
        object->f5 = 1u;
        return;
    }
    case 7: {
        Ptr<Object_08AEF484_at__v7> at = entry();
        u32 flags = at->f4;
        at->f30 = first;
        at->f4 = flags | 0x800u;
        at = entry();
        flags = at->f4;
        at->f34 = second;
        at->f4 = flags | 0x1000u;
        return;
    }
    default:  // case 1 does nothing: v0 is still the address of its jump table slot
        return;
    }
}

} // namespace gt::game

