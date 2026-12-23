// Structured rewrites of functions from 08B44F40 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B44F40 {

using namespace gt::game::structured;

// Clears word(self + 0xBC). With virtual +0xA0 nonzero it looks up the +0xB0 object's +0x3C pair through 0x08B3F098 and marks the entry.
// Otherwise it puts the object's +0x1C pair in a frame block for 0x08B429D0. Returns 1, or 0 with word(self + 0xBC) = -1.
void func_08B44F40(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 lock = self + 0x12Cu;
    put(rt, self + 0xBCu, 0u);
    if (call_virtual(rt, ctx, self, 0xA0u, {self}) != 0u) {
        call(rt, ctx, guest::heap_lock, {lock});
        const u32 object = word(rt, self + 0xB0u);
        call_virtual(rt, ctx, object, 0x3Cu, {object});
        const u32 low = given(ctx), high = given_high(ctx);
        // a1 is not set for this call: it is whatever the virtual left there
        const u32 entry = call(rt, ctx, 0x08B3F098u, {self + 0x8DCu, argument(ctx, 1), low, high});
        if (entry != 0u) {
            put8(rt, entry + 5u, 1u);
            call(rt, ctx, guest::heap_unlock, {lock});
            put8(rt, self + 0xB9u, 1u);
            give(ctx, 1u);
            return;
        }
        call(rt, ctx, guest::heap_unlock, {lock});
        put(rt, self + 0xBCu, 0xFFFFFFFFu);
        give(ctx, 0u);
        return;
    }
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(8u), 0u);
    put(rt, frame.at(0xCu), 0u);
    call(rt, ctx, guest::heap_lock, {lock});
    const u32 object = word(rt, self + 0xB0u);
    call_virtual(rt, ctx, object, 0x1Cu, {object});
    put(rt, frame.at(0xCu), given_high(ctx));
    put(rt, frame.at(8u), given(ctx));
    call(rt, ctx, guest::heap_unlock, {lock});
    if (call(rt, ctx, 0x08B429D0u, {self, 3u, frame.at(0u), 0x10u, 1u}) != 0u) {
        give(ctx, 1u);
    } else {
        put(rt, self + 0xBCu, 0xFFFFFFFFu);
        give(ctx, 0u);
    }
}

// Dispatches the record at word(object + 0x10) for self: unless the entry from 0x08B47B28 belongs to another owner (virtual +0x90),
// calls the handler for the record's id +0x14. Then, with virtual +0xA0 nonzero and the entry live, finishes through 0x08B42A90 or 0x08B411D4.
void func_08B456D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    u32 record = 0u, entry = 0u, next = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        record = word(rt, object + 0x10u);
        entry = call(rt, ctx, 0x08B47B28u, {record, 0u});
        bool dispatch = true;
        if (u8_at(rt, entry) != 0u) {
            const u32 handle = word(rt, entry + 4u);
            if (handle != 0xFFFFFFFFu) dispatch = handle == call_virtual(rt, ctx, self, 0x90u, {self});
        }
        if (dispatch) {
            u32 handler = 0u;
            bool lookup_only = false;
            switch (word(rt, record + 0x14u)) {
            case 1u: handler = 0x08B4135Cu; break;
            case 2u: handler = 0x08B42850u; break;
            case 3u: handler = 0x08B43FC8u; break;
            case 4u: handler = 0x08B40D30u; break;
            case 5u: handler = 0x08B4257Cu; break;
            case 6u: lookup_only = true; break;
            case 7u: handler = 0x08B4173Cu; break;
            case 8u: handler = 0x08B44E64u; break;
            case 9u: handler = 0x08B434D0u; break;
            case 0x0Au: handler = 0x08B4341Cu; break;
            case 0x2711u: lookup_only = true; break;
            case 0x2712u: handler = 0x08B413F0u; break;
            case 0x2713u: handler = 0x08B40C48u; break;
            case 0x2714u: handler = 0x08B40B7Cu; break;
            case 0x2715u: handler = 0x08B436DCu; break;
            case 0x4E21u: handler = 0x08B441C4u; break;
            case 0x4E22u: handler = 0x08B40C18u; break;
            case 0x4E23u: handler = 0x08B40D54u; break;
            case 0x4E24u: handler = 0x08B44C10u; break;
            case 0x4E25u: handler = 0x08B42060u; break;
            case 0x4E26u: handler = 0x08B41320u; break;
            case 0x4E27u: handler = 0x08B452ECu; break;
            case 0x4E28u: handler = 0x08B42100u; break;
            case 0x4E29u: handler = 0x08B41834u; break;
            case 0x4E2Au: handler = 0x08B416B0u; break;
            case 0x4E2Bu: handler = 0x08B40BE0u; break;
            case 0x4E2Cu: handler = 0x08B40BA8u; break;
            default: break;
            }
            if (handler != 0u) {
                const u32 context = word(rt, object + 0xCu);
                const u32 found = call(rt, ctx, 0x08B47B28u, {record, 0u});
                // t1 is not set: it is passed on as it stands
                call(rt, ctx, handler,
                     {self, object, context, found, u16_at(rt, record), argument(ctx, 5), word(rt, record + 8u), word(rt, record + 0xCu)});
            } else if (lookup_only) {
                call(rt, ctx, 0x08B47B28u, {record, 0u});
            }
        }
        if (call_virtual(rt, ctx, self, 0xA0u, {self}) == 0u) return;
        give(ctx, 0xFFFFFFFFu);
        if (u8_at(rt, entry) == 0u) return;
        next = word(rt, entry + 4u);
        put8(rt, entry, 0u);
    }
    if (next != 0xFFFFFFFFu) {
        tail_call(ctx, 0x08B411D4u, {self, next, word(rt, record + 0x14u), entry, u16_at(rt, record), 1u});
        return;
    }
    tail_call(ctx, 0x08B42A90u,
              {self, word(rt, record + 0x14u), entry, u16_at(rt, record), 0u, 1u, word(rt, record + 8u), word(rt, record + 0xCu)});
}

// owner holds a function at +4 and its value at +8; a1/a2/a3 fill a block in the frame (a3 as a halfword at +8). With a function and a
// non-zero halfword: builds a buffer (0x08B47AB8, 0x08B47C00), calls the function with the block and the value, then 0x08B47ACC.
void func_08B47F3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 argument1 = argument(ctx, 1);
    const u32 argument2 = argument(ctx, 2);
    const u32 argument3 = argument(ctx, 3);
    GuestFrame frame(ctx, 0x560u);
    const u32 function = word(rt, owner + 4u);
    give(ctx, function);
    if (function == 0u) return;
    const u32 buffer = frame.at(0x18u);
    put(rt, frame.at(0xCu), argument1);
    put(rt, frame.at(4u), argument2);
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(0x10u), 0u);
    put16(rt, frame.at(8u), argument3);
    if ((argument3 & 0xFFFFu) == 0u) return;
    call(rt, ctx, 0x08B47AB8u, {buffer});
    const u32 length = u16_at(rt, frame.at(8u));
    if (call(rt, ctx, 0x08B47C00u, {buffer, word(rt, frame.at(4u)), length}) != 0u) {
        const u32 value = word(rt, owner + 8u);
        const u32 target = word(rt, owner + 4u);
        put(rt, frame.at(0x10u), buffer);
        call_pointer(rt, ctx, target, {frame.at(0u), value});
    }
    call(rt, ctx, 0x08B47ACCu, {buffer});
}

} // namespace st_08B44F40
} // namespace gt::game

GT_DECOMP(0x08B44F40u, gt::game::st_08B44F40::func_08B44F40, gt::ReturnKind::Word);
GT_DECOMP(0x08B456D0u, gt::game::st_08B44F40::func_08B456D0, gt::ReturnKind::Word);
GT_DECOMP(0x08B47F3Cu, gt::game::st_08B44F40::func_08B47F3C, gt::ReturnKind::Word);
