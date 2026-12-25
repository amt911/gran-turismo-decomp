// Structured rewrites of functions from 08933A64 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08933A64 {

using namespace gt::game::structured;

namespace {

// These functions hand a record lookup a buffer at the bottom of their frame, and the record can run over the slots at
// +0x10..+0x18 where the caller's saved registers live: the original then gives the caller whatever those slots hold.
static void reload_saved_slots_r506(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame) {
    for (u32 i = 0u; i < 3u; ++i) ctx.gpr[16u + i] = word(rt, frame.at(0x10u + 4u * i));
}

} // namespace

// Looks up the record of the owner's 64-bit id (+0x20/+0x24) and stores what 0x089324EC makes of its bytes 6/3 and 10/7
// at owner+0x127 and +0x128. Answers 0 when the lookup of the id fails, 1 otherwise.
void func_08933A64(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {31u, 0x1Cu}});
    const u32 id_low = word(rt, owner + 0x20u);
    const u32 id_high = word(rt, owner + 0x24u);
    const u32 holder = call(rt, ctx, 0x089363FCu);
    u32 found = 0u;
    if (call(rt, ctx, 0x089368DCu, {holder, 0u, id_low, id_high}) != 0u) {
        const u32 again = call(rt, ctx, 0x089363FCu);
        call(rt, ctx, 0x08936584u, {again, 0u, id_low, id_high, frame.at(0u)});
        const u32 first = call(rt, ctx, 0x089324ECu, {owner, 1u, u8_at(rt, frame.at(6u)), u8_at(rt, frame.at(3u))});
        const u32 selector = u8_at(rt, frame.at(0xAu));
        const u32 value = u8_at(rt, frame.at(7u));
        put8(rt, owner + 0x127u, first);
        const u32 second = call(rt, ctx, 0x089324ECu, {owner, 1u, selector, value});
        put8(rt, owner + 0x128u, second);
        found = 1u;
    }
    reload_saved_slots_r506(rt, ctx, frame);
    give(ctx, found);
}

// Unless the owner's 64-bit id (+0xF0/+0xF4) is all ones, looks it up and copies byte 5 of its record to owner+0x15D.
// Answers 0 when the lookup of the id fails, 1 otherwise.
void func_089341A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {31u, 0x1Cu}});
    const u32 id_low = word(rt, owner + 0xF0u);
    const u32 id_high = word(rt, owner + 0xF4u);
    u32 answer = 1u;
    if (id_low != 0xFFFFFFFFu || id_high != 0xFFFFFFFFu) {
        const u32 holder = call(rt, ctx, 0x089363FCu);
        if (call(rt, ctx, 0x089368DCu, {holder, 0u, id_low, id_high}) == 0u) {
            answer = 0u;
        } else {
            const u32 again = call(rt, ctx, 0x089363FCu);
            call(rt, ctx, 0x08936584u, {again, 0u, id_low, id_high, frame.at(0u)});
            put8(rt, owner + 0x15Du, u8_at(rt, frame.at(5u)));
        }
    }
    reload_saved_slots_r506(rt, ctx, frame);
    give(ctx, answer);
}

// Unless the 64-bit id (first, second) is all ones, looks up its record and, when there is one, hands the target what
// 0x089365F8 gives for the id. v0: -1 for no id, 0 for no record, else the result of 0x08B7BB6C.
void func_08934E38(Runtime &rt, AllegrexContext &ctx) {
    const u32 id_low = argument(ctx, 0);
    const u32 id_high = argument(ctx, 1);
    const u32 target = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {31u, 0x1Cu}});
    give(ctx, 0xFFFFFFFFu);
    if (id_low != 0xFFFFFFFFu || id_high != 0xFFFFFFFFu) {
        const u32 holder = call(rt, ctx, 0x089363FCu);
        if (call(rt, ctx, 0x08936584u, {holder, 0u, id_low, id_high, frame.at(0u)}) != 0u) {
            const u32 again = call(rt, ctx, 0x089363FCu);
            const u32 value = call(rt, ctx, 0x089365F8u, {again, 0u, id_low, id_high});
            call(rt, ctx, 0x08B7BB6Cu, {target, value});
        }
    }
    reload_saved_slots_r506(rt, ctx, frame);
}

// The same code as 0x08934E38 at another address: hands the target what 0x089365F8 gives for the 64-bit id (first,
// second) when its record exists. v0: -1 for no id, 0 for no record, else the result of 0x08B7BB6C.
void func_08934ED8(Runtime &rt, AllegrexContext &ctx) {
    const u32 id_low = argument(ctx, 0);
    const u32 id_high = argument(ctx, 1);
    const u32 target = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {31u, 0x1Cu}});
    give(ctx, 0xFFFFFFFFu);
    if (id_low != 0xFFFFFFFFu || id_high != 0xFFFFFFFFu) {
        const u32 holder = call(rt, ctx, 0x089363FCu);
        if (call(rt, ctx, 0x08936584u, {holder, 0u, id_low, id_high, frame.at(0u)}) != 0u) {
            const u32 again = call(rt, ctx, 0x089363FCu);
            const u32 value = call(rt, ctx, 0x089365F8u, {again, 0u, id_low, id_high});
            call(rt, ctx, 0x08B7BB6Cu, {target, value});
        }
    }
    reload_saved_slots_r506(rt, ctx, frame);
}

} // namespace st_08933A64
} // namespace gt::game

GT_DECOMP(0x08933A64u, gt::game::st_08933A64::func_08933A64, gt::ReturnKind::Word);
GT_DECOMP(0x089341A0u, gt::game::st_08933A64::func_089341A0, gt::ReturnKind::Word);
GT_DECOMP(0x08934E38u, gt::game::st_08933A64::func_08934E38, gt::ReturnKind::Word);
GT_DECOMP(0x08934ED8u, gt::game::st_08933A64::func_08934ED8, gt::ReturnKind::Word);
