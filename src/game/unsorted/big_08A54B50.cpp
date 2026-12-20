// 0x08A54B50 (a0 = result holder, a1 = object, a2 = description): builds the Ref answered in a0. When the flag byte
// +0x58 of the object is set, a Buffer object (0x08A950D0) is made from the bytes at the description's data pointer
// (+0x1C, or ((+0x18)+0xC) when that is zero) and the length of the virtual method +0x120 of the description's object
// (+0x14); its virtual methods +0xDC and +0xD8 give the pieces of a new record (0x08A56018) that goes with the
// object into a wrapper (0x08A57B54) whose 0x08A56974 call runs. When the flag is clear, a new Dictionary
// (0x08A813F4) receives one entry per node of the tree at object+0x3C: a key Ref made from the node's first word,
// and a wrapper built from the node's member object, answered through the wrapper's virtual method +0xF0 and stored
// through the Dictionary's +0xA0. The 0x08A5BB7C error stub is a `jr ra` that leaves v0/v1/f0 alone, so every call
// goes through call_keep. Returns the result holder (a0).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A54B50 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

void func_08A54B50(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x70u);
    const u32 result = ctx.gpr[4];
    const u32 object = ctx.gpr[5];
    const u32 description = ctx.gpr[6];
    if (rt.memory().load8(object + 0x58u) != 0u) {
        u32 data = word(rt, description + 0x1Cu);
        if (data == 0u) {
            const u32 source = word(rt, description + 0x18u);
            if (source == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08CAF540u});
            data = word(rt, source + 0x0Cu);
        }
        u32 owner = word(rt, description + 0x14u);
        if (owner == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08CAF548u});
        u32 table = word(rt, owner);
        const u32 length_method = word(rt, table + 0x120u);
        ctx.gpr[3] = table;
        const u32 length = call_keep(rt, ctx, length_method, {owner, object, description}).v0;
        const u32 buffer = frame.at(0x20u);
        call_keep(rt, ctx, 0x08A950D0u, {buffer, data, length, 0x10u});

        u32 held = word(rt, buffer);
        if (held == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08CAF5F8u});
        table = word(rt, held);
        const u32 head_method = word(rt, table + 0xDCu);
        ctx.gpr[3] = table;
        const u32 head = call_keep(rt, ctx, head_method, {held, 0u}).v0;

        held = word(rt, buffer);
        if (held == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08CAF5F8u});
        table = word(rt, held);
        const u32 size_method = word(rt, table + 0xD8u);
        ctx.gpr[3] = table;
        const u32 size = call_keep(rt, ctx, size_method, {held}).v0;

        const u32 record = call_keep(rt, ctx, 0x08A5BC20u, {0x18u, 4u}).v0;
        call_keep(rt, ctx, 0x08A56018u, {record, head, size, 0u, 0u});
        rt.memory().store32(frame.at(4u), record);
        call_keep(rt, ctx, 0x08A5BAB8u, {frame.at(0x1Cu), frame.at(4u)});
        rt.memory().store32(frame.at(0x14u), object);
        call_keep(rt, ctx, 0x08A52AA8u, {frame.at(0x18u), frame.at(0x14u)});
        call_keep(rt, ctx, 0x08A57B54u, {frame.at(0x10u), frame.at(0x18u), frame.at(0x1Cu), head});
        const u32 wrapper = word(rt, frame.at(0x10u));
        if (wrapper == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08CAF5E0u});
        call_keep(rt, ctx, 0x08A56974u, {wrapper});
        call_keep(rt, ctx, 0x08A5B9ECu, {frame.at(0x10u)});
        call_keep(rt, ctx, 0x08A76ABCu, {result, buffer});
        call_keep(rt, ctx, 0x08A5B9ECu, {frame.at(0x18u)});
        call_keep(rt, ctx, 0x08A5B9ECu, {frame.at(0x1Cu)});
        call_keep(rt, ctx, 0x08A5B9ECu, {buffer});
        ctx.gpr[2] = result;
        return;
    }

    const u32 dictionary = frame.at(0x18u);
    call_keep(rt, ctx, 0x08A813F4u, {dictionary});
    const u32 header = object + 0x3Cu;
    u32 node = word(rt, object + 0x44u);
    rt.memory().store32(frame.at(0x30u), header);
    if (header != node) {
        const u32 description_tail = description + 0x18u;
        rt.memory().store32(frame.at(0x34u), description_tail);
        const u32 key_ref = frame.at(0x1Cu);
        const u32 value_ref = frame.at(0x20u);
        do {
            const u32 entry = call_keep(rt, ctx, 0x08A5BC20u, {0x18u, 4u}).v0;
            call_keep(rt, ctx, 0x08A76ACCu, {entry});
            rt.memory().store32(entry, 0x08CB6B88u);
            call_keep(rt, ctx, 0x08A6972Cu, {entry + 0x14u, node + 0x10u});
            rt.memory().store32(frame.at(0u), entry);
            call_keep(rt, ctx, 0x08A76AB4u, {frame.at(0x0Cu), frame.at(0u)});
            call_keep(rt, ctx, 0x08A76ABCu, {key_ref, frame.at(0x0Cu)});
            call_keep(rt, ctx, 0x08A5B9ECu, {frame.at(0x0Cu)});

            u32 member = word(rt, node + 0x14u);
            if (member == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08CAF594u});
            const u32 offset = word(rt, member + 0x10u);
            u32 base = word(rt, description + 0x1Cu);
            if (base == 0u) {
                const u32 source = word(rt, description + 0x18u);
                if (source == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08CAF540u});
                base = word(rt, source + 0x0Cu);
            }
            const u32 address = base + offset;
            member = word(rt, node + 0x14u);
            if (member == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08CAF594u});
            call_keep(rt, ctx, 0x08A57B54u, {frame.at(8u), member + 0x0Cu, word(rt, frame.at(0x34u)), address});

            const u32 wrapper = word(rt, frame.at(8u));
            if (wrapper == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08CAF5E0u});
            const u32 wrapper_table = word(rt, wrapper);
            ctx.gpr[3] = wrapper_table;
            const u32 emit = word(rt, wrapper_table + 0xF0u);
            ctx.gpr[2] = emit;
            call_keep(rt, ctx, emit, {value_ref, wrapper});
            call_keep(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});

            const u32 target = word(rt, dictionary);
            if (target == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08CAF604u});
            const u32 target_table = word(rt, target);
            ctx.gpr[3] = target_table;
            const u32 store = word(rt, target_table + 0xA0u);
            ctx.gpr[2] = store;
            call_keep(rt, ctx, store, {target, key_ref, value_ref});

            node = call_keep(rt, ctx, 0x08B5F16Cu, {node}).v0;
            call_keep(rt, ctx, 0x08A5B9ECu, {value_ref});
            call_keep(rt, ctx, 0x08A5B9ECu, {key_ref});
        } while (word(rt, frame.at(0x30u)) != node);
    }
    call_keep(rt, ctx, 0x08A76ABCu, {result, dictionary});
    call_keep(rt, ctx, 0x08A5B9ECu, {dictionary});
    ctx.gpr[2] = result;
}

} // namespace
} // namespace big_08A54B50
} // namespace gt::game

GT_DECOMP(0x08A54B50u, gt::game::big_08A54B50::func_08A54B50, gt::ReturnKind::Word);
