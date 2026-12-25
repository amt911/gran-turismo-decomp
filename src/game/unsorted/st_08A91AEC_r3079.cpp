// Structured rewrites of functions from 08A91AEC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A91AEC_r3079 {

using namespace gt::game::structured;

// Copies self's name into `out`, collects a list for self's class (+0x14) and walks it: members owned by that class are
// applied to `out` (virtual +0x28); others with a live owner are looked up by name, applied if missing, and registered.
void func_08A91AEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    VisibleRegisters registers(ctx);
    GuestFrame frame(ctx, 0x80u);
    const Saved callers(rt, ctx, frame, {{16u, 0x50u}, {17u, 0x54u}, {18u, 0x58u}, {19u, 0x5Cu}, {20u, 0x60u},
                                          {21u, 0x64u}, {22u, 0x68u}, {23u, 0x6Cu}, {30u, 0x70u}, {31u, 0x74u}});
    registers.set(7, self);
    registers.set(4, out);
    const u32 header = frame.at(0x34u);
    const u32 tree = frame.at(0x30u);
    const u32 owner_ref = frame.at(8u);
    const u32 owner_slot = frame.at(4u);
    const u32 text = frame.at(0xCu);
    const u32 found = frame.at(0x10u);
    const u32 wrapper = frame.at(0x14u);
    const u32 entry_name = frame.at(0x18u);
    const u32 lookup_name = frame.at(0x24u);

    const u32 name = call(rt, ctx, 0x08A5D444u, {self});
    call(rt, ctx, 0x08A8DB4Cu, {out, name});
    const u32 klass = word(rt, self + 0x14u);
    put(rt, frame.at(0x44u), 0u);
    put(rt, header, 0u);
    put(rt, frame.at(0x38u), 0u);
    put(rt, frame.at(0x3Cu), header);
    put(rt, frame.at(0x40u), header);
    registers.set(0, klass);
    if (klass == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB1EA8u});
    call(rt, ctx, 0x08A7D1F8u, {klass, tree});

    u32 node = word(rt, frame.at(0x3Cu));
    for (;;) {
        registers.set(1, node);
        if (node == header) break;
        u32 member = word(rt, node + 0x14u);
        registers.set(0, member);
        u32 owner_pointer;
        if (member == 0u) {
            call(rt, ctx, 0x08A5BB7Cu, {0x08CB1ED0u});
            owner_pointer = word(rt, member + 0x10u);
        } else {
            owner_pointer = word(rt, member + 0x10u);
        }
        u32 owner_class = 0u;
        if (owner_pointer != 0u) {
            const u32 live = word(rt, owner_pointer + 4u);
            if (live != 0u) owner_class = owner_pointer;
        }
        const u32 own_class = word(rt, self + 0x14u);
        member = word(rt, node + 0x14u);
        if (owner_class == own_class) {
            if (member == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB1ED0u});
            call_virtual(rt, ctx, member, 0x28u, {member, out});
        } else {
            if (member == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB1ED0u});
            const u32 owner = word(rt, member + 0x10u);
            if (owner == 0u || word(rt, owner + 4u) == 0u) {
                // fall through to the next node
            } else {
                const u32 current = word(rt, node + 0x14u);
                if (current == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB1ED0u});
                const u32 owner_now = word(rt, current + 0x10u);
                u32 owner_value = 0u;
                if (owner_now != 0u) {
                    const u32 live = word(rt, owner_now + 4u);
                    if (live != 0u) owner_value = owner_now;
                }
                put(rt, owner_slot, owner_value);
                call(rt, ctx, 0x08A7C0E0u, {owner_ref, owner_slot});
                const u32 resolved = word(rt, owner_ref);
                if (resolved == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB1ED8u});
                call(rt, ctx, 0x08A7F8E8u, {text, resolved, 0u, 0x08CB1EE0u});
                call(rt, ctx, 0x08A76724u, {lookup_name, text});
                call(rt, ctx, 0x08A8CE2Cu, {found, out, lookup_name});
                call(rt, ctx, 0x08A75A88u, {lookup_name});
                if (word(rt, found) == 0u) {
                    const u32 registered = word(rt, owner_ref);
                    if (registered == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB1ED8u});
                    const u32 owner_name = call(rt, ctx, 0x08A7BCC0u, {registered});
                    call(rt, ctx, 0x08A7B544u, {wrapper, owner_name, owner_ref});
                    const u32 object = word(rt, wrapper);
                    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB1EE4u});
                    call_virtual(rt, ctx, object, 0x28u, {object, out});
                    call(rt, ctx, 0x08A5B9ECu, {wrapper});
                }
                call(rt, ctx, 0x08A76724u, {entry_name, text});
                const u32 member_now = word(rt, node + 0x14u);
                if (member_now == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB1ED0u});
                const u32 member_name = call(rt, ctx, 0x08A5D444u, {member_now});
                call(rt, ctx, 0x08A9032Cu, {out, entry_name, member_name, node + 0x10u});
                call(rt, ctx, 0x08A75A88u, {entry_name});
                call(rt, ctx, 0x08A5B9ECu, {found});
                const u32 data = word(rt, text);
                const u32 rep = data - 0xCu;
                if (rep != 0x08D74FD0u &&
                    signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) {
                    call(rt, ctx, 0x08B8542Cu, {rep, frame.at(0u)});
                }
                call(rt, ctx, 0x08A5B9ECu, {owner_ref});
            }
        }
        node = call(rt, ctx, 0x08B5F100u, {node});
    }

    call(rt, ctx, 0x08A8C1BCu, {out});
    call(rt, ctx, 0x08C00860u, {tree, word(rt, frame.at(0x38u))});
}

} // namespace st_08A91AEC_r3079
} // namespace gt::game

GT_DECOMP(0x08A91AECu, gt::game::st_08A91AEC_r3079::func_08A91AEC, gt::ReturnKind::Word);
