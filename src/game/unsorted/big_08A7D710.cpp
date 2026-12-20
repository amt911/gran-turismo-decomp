// 0x08A7D710 (a0 = result slot, a1 = list object, a2 = out holder, a3 = source vector of Refs): turns the elements of
// `source` into objects chained through `out`. The element count is 0x08A759BC (size - 1, or 1 for a short vector).
// Element 0 decides the kind: its object is compared with the two singletons at 0x08CF6F04 / 0x08CF6F18, and either a
// new value object is built from the next element (0x08A7B544, out takes it) or the list object's virtual method
// +0x10C(list, out, element 0) fills `out`. Then, when `out` holds an object, every further element goes through
// that object's virtual method +0x1C and the list's +0x10C; an emptied `out` gives the result the null Ref
// (0x08CF6ED8), otherwise the result takes the list Ref. The 0x08A5BB7C error stub is a `jr ra` that leaves
// v0/v1/f0 alone, so every call goes through call_keep. Returns the result slot (a0).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A7D710 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

constexpr u32 kNullRef = 0x08CF6ED8u;

// Stores `value` in a stack slot and builds a Ref from it (0x08A7C0E0 takes a pointer to the pointer).
void make_ref(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 slot, u32 object) {
    rt.memory().store32(slot, object);
    call_keep(rt, ctx, 0x08A7C0E0u, {destination, slot});
}

// Stores the pointer (the value of the Ref at `node`) of a new value object in `out`: out = new, then releases.
void assign_out(Runtime &rt, AllegrexContext &ctx, u32 out, u32 holder) {
    if (out != holder) call_keep(rt, ctx, 0x08A5BAD8u, {out, word(rt, holder)});
}

void func_08A7D710(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x80u);
    const u32 result = ctx.gpr[4];
    const u32 list = ctx.gpr[5];
    const u32 out = ctx.gpr[6];
    const u32 source = ctx.gpr[7];
    rt.memory().store32(frame.at(0x40u), result);  // the asm reloads a0 from this slot before 0x08A7C0E0 / 0x08A7C0F0
    const s32 count = static_cast<s32>(call_keep(rt, ctx, 0x08A759BCu, {source}).v0);
    if (count <= 0) {
        call_keep(rt, ctx, 0x08A7C0E0u, {word(rt, frame.at(0x40u)), kNullRef});
        ctx.gpr[2] = word(rt, frame.at(0x40u));
        return;
    }
    call_keep(rt, ctx, 0x08A759E0u, {frame.at(0x30u), source, 0u});
    u32 tag = word(rt, 0x08CF6F04u);
    u32 value = word(rt, frame.at(0x30u));
    call_keep(rt, ctx, 0x08A69D68u, {frame.at(0x30u)});
    if (value == tag) {
        const u32 key = frame.at(0x28u);
        const u32 holder = frame.at(0x24u);
        call_keep(rt, ctx, 0x08A759E0u, {key, source, 0u});
        call_keep(rt, ctx, 0x08A9DD14u, {holder});
        const u32 object = word(rt, holder);
        if (object == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08CB1348u});
        const u32 name = call_keep(rt, ctx, 0x08A9BC30u, {object}).v0;
        call_keep(rt, ctx, 0x08A7B544u, {frame.at(0x2Cu), key, name});
        assign_out(rt, ctx, out, frame.at(0x2Cu));
        call_keep(rt, ctx, 0x08A5B9ECu, {frame.at(0x2Cu)});
        call_keep(rt, ctx, 0x08A5B9ECu, {holder});
        call_keep(rt, ctx, 0x08A69D68u, {key});
    } else {
        call_keep(rt, ctx, 0x08A759E0u, {frame.at(0x20u), source, 0u});
        tag = word(rt, 0x08CF6F18u);
        value = word(rt, frame.at(0x20u));
        call_keep(rt, ctx, 0x08A69D68u, {frame.at(0x20u)});
        if (value == tag) {
            const u32 key = frame.at(0x18u);
            call_keep(rt, ctx, 0x08A759E0u, {key, source, 0u});
            make_ref(rt, ctx, frame.at(0x14u), frame.at(0x10u), list);
            call_keep(rt, ctx, 0x08A7B544u, {frame.at(0x1Cu), key, frame.at(0x14u)});
            assign_out(rt, ctx, out, frame.at(0x1Cu));
            call_keep(rt, ctx, 0x08A5B9ECu, {frame.at(0x1Cu)});
            call_keep(rt, ctx, 0x08A5B9ECu, {frame.at(0x14u)});
            call_keep(rt, ctx, 0x08A69D68u, {key});
        } else {
            const u32 table = word(rt, list);
            const u32 method = word(rt, table + 0x10Cu);
            call_keep(rt, ctx, 0x08A759E0u, {frame.at(0xCu), source, 0u});
            ctx.gpr[3] = table;
            call_keep(rt, ctx, method, {list, out, frame.at(0xCu)});
            call_keep(rt, ctx, 0x08A69D68u, {frame.at(0xCu)});
        }
    }

    if (word(rt, out) == 0u) {
        call_keep(rt, ctx, 0x08A7C0E0u, {word(rt, frame.at(0x40u)), kNullRef});
        ctx.gpr[2] = word(rt, frame.at(0x40u));
        return;
    }
    const u32 chain = frame.at(0x34u);
    const u32 scratch = frame.at(0x38u);
    make_ref(rt, ctx, chain, frame.at(8u), list);
    call_keep(rt, ctx, 0x08A76AA0u, {scratch});
    bool emptied = false;
    if (count >= 2) {
        u32 item = word(rt, out);
        for (s32 index = 1;;) {
            if (item == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08CB1358u});
            const u32 table = word(rt, item);
            const u32 method = word(rt, table + 0x1Cu);
            call_keep(rt, ctx, 0x08A76AA0u, {frame.at(4u)});
            call_keep(rt, ctx, method, {item, scratch, frame.at(4u)});
            call_keep(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
            call_keep(rt, ctx, 0x08A7C28Cu, {chain, scratch});
            const u32 next = word(rt, chain);
            if (next == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08CB1360u});
            const u32 next_table = word(rt, next);
            const u32 append = word(rt, next_table + 0x10Cu);
            call_keep(rt, ctx, 0x08A759E0u, {frame.at(0u), source, static_cast<u32>(index)});
            ctx.gpr[3] = next_table;
            call_keep(rt, ctx, append, {next, out, frame.at(0u)});
            call_keep(rt, ctx, 0x08A69D68u, {frame.at(0u)});
            item = word(rt, out);
            if (item == 0u) {
                emptied = true;
                break;
            }
            ++index;
            if (index == count) break;
        }
    }
    if (emptied) {
        call_keep(rt, ctx, 0x08A7C0E0u, {word(rt, frame.at(0x40u)), kNullRef});
    } else {
        call_keep(rt, ctx, 0x08A7C0F0u, {word(rt, frame.at(0x40u)), chain});
    }
    call_keep(rt, ctx, 0x08A5B9ECu, {scratch});
    call_keep(rt, ctx, 0x08A5B9ECu, {chain});
    ctx.gpr[2] = word(rt, frame.at(0x40u));
}

} // namespace
} // namespace big_08A7D710
} // namespace gt::game

GT_DECOMP(0x08A7D710u, gt::game::big_08A7D710::func_08A7D710, gt::ReturnKind::Word);
