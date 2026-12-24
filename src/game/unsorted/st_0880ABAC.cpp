// Structured rewrites of functions from 0880ABAC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0880ABAC {

using namespace gt::game::structured;

// Looks up the key of *arg for `self`, checks the held object with guest::isInstanceOf, then swaps the holder to the
// object's own pointer; returns 1 when done, 0 when the holder was empty or the type did not match.
void func_0880ABAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arg = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 handle = word(rt, arg);
    if (handle == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 key = call(rt, ctx, 0x0880AA4Cu, {self, arg});
    const u32 found = call(rt, ctx, guest::isInstanceOf, {handle, key});
    if (found == 0u) {
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, guest::holder_reset, {self, word(rt, arg)});
    give(ctx, 1u);
}

// Registers five natives of a script class: 0x08B86FB0(this[0], name, function) for each of the five name/function pairs,
// re-reading this[0] each time and running the null check 0x08A5BB7C on it; the fifth registration is the tail call.
void func_088213BC(Runtime &rt, AllegrexContext &ctx) {
    static constexpr u32 kName[5] = {0x08C995FCu, 0x08C9960Cu, 0x08C99620u, 0x08C99638u, 0x08C99650u};
    static constexpr u32 kFunction[5] = {0x088214CCu, 0x08821514u, 0x088216C0u, 0x08821C4Cu, 0x0882160Cu};
    const u32 self = argument(ctx, 0);
    u32 object = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        for (unsigned i = 0u; i < 5u; ++i) {
            object = word(rt, self);
            if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C995F4u});
            if (i == 4u) break;
            call(rt, ctx, 0x08B86FB0u, {object, kName[i], kFunction[i]});
        }
    }
    tail_call(ctx, 0x08B86FB0u, {object, kName[4], kFunction[4]});
}

// Walks the records (0x188 bytes each) of the list at *(*holder (a0)); for each with a nonzero byte at +0x16 and an id
// (+0x1C) other than -1: 0x0885EC80(holder->4, id, 0x0885D54C(record)) and for k = 0, 1 when 0x0885D56C(record, k) is nonzero,
// 0x0885ED58(holder->4, id, k, answer). Returns the count when it is <= 0, else the last loop test (0).
void func_0885D110(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 holder = argument(ctx, 0);
    u32 list = word(rt, holder);
    const s32 count = s32_at(rt, list + 4u);
    if (count <= 0) {
        give(ctx, static_cast<u32>(count));
        return;
    }
    u32 offset = 0u;
    s32 index = 0;
    do {
        const u32 record = word(rt, list) + offset;
        if (u8_at(rt, record + 0x16u) != 0u) {
            const u32 id = word(rt, record + 0x1Cu);
            if (id != 0xFFFFFFFFu) {
                const u32 target = word(rt, holder + 4u);
                const u32 value = call(rt, ctx, 0x0885D54Cu, {record});
                call(rt, ctx, 0x0885EC80u, {target, id, value});
                for (u32 k = 0u; k != 2u; ++k) {
                    const u32 answer = call(rt, ctx, 0x0885D56Cu, {record, k});
                    if (answer != 0u) call(rt, ctx, 0x0885ED58u, {word(rt, holder + 4u), id, k, answer});
                }
                list = word(rt, holder);
            }
        }
        ++index;
        offset += 0x188u;
    } while (index < s32_at(rt, list + 4u));
    give(ctx, 0u);
}

// Copies the string at source (a1) into self+4 (a0) with 0x08B7C830(self+4, source, 0x10) and clears the byte self+0x13; a
// null source instead tail-calls guest::memset(self+4, 0, 0x11).
void func_0885D480(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    if (source != 0u) {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B7C830u, {self + 4u, source, 0x10u});
        put8(rt, self + 0x13u, 0u);
        return;
    }
    tail_call(ctx, guest::memset, {self + 4u, 0u, 0x11u});
}

// For two 0x30-byte records from a2: applies the count from 0x088D698C, and for a used record sets it up (bytes t1, sign of
// t0) and passes it to 0x0885DF24 with a3 and a flag (t2 or from the table). Tail-calls 0x088F8A84(a0->[0x5B4], a1, t0 >= 0).
void func_0885F938(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    u32 record = argument(ctx, 2);
    const u32 value = argument(ctx, 3);
    const s32 count_input = signed_of(argument(ctx, 4));
    const u32 first_flag = argument(ctx, 5) & 0xFFu;
    const u32 second_flag = argument(ctx, 6) & 0xFFu;
    const u32 negative = count_input < 0 ? 1u : 0u;
    const u32 count = negative != 0u ? 0u : static_cast<u32>(count_input);
    u32 final_count = 0u;
    {
        GuestFrame frame(ctx, 0x40u);
        put(rt, frame.at(4u), value);
        put(rt, frame.at(0u), count);
        u32 entry = self + index * 0x50u + 0x4120u;
        for (u32 i = 0u; i != 2u; ++i) {
            const u32 found = call(rt, ctx, 0x088D698Cu, {word(rt, self + 0x5ACu)});
            const bool positive = signed_of(found) > 0;
            if (positive) call(rt, ctx, 0x08897130u, {record, found});
            // a1 still holds the count when the call above was skipped.
            const u32 state = positive ? call(rt, ctx, 0x088977D4u, {record}) : call(rt, ctx, 0x088977D4u, {record, found});
            if (state != 0xFFFFFFFFu) {
                call(rt, ctx, 0x0889715Cu, {record, first_flag});
                call(rt, ctx, 0x088975B4u, {record, negative});
                if (call(rt, ctx, 0x088D4D9Cu, {word(rt, self + 0x5ACu) + 4u}) == 1u) {
                    if (index == 2u) call(rt, ctx, 0x088975B4u, {record, 1u});
                }
                const s32 selection = s8_at(rt, entry + 4u);
                u32 flag = second_flag;
                if (selection != -1) flag = u8_at(rt, self + static_cast<u32>(selection) * 0x50u + 0x4138u);
                call(rt, ctx, 0x0885DF24u, {self, index, word(rt, frame.at(4u)), record, i, flag});
            }
            ++entry;
            record += 0x30u;
        }
        final_count = word(rt, frame.at(0u));
    }
    tail_call(ctx, 0x088F8A84u, {word(rt, self + 0x5B4u), index, final_count});
}

// (self): when 0x0886A9A0(self, 5) is non-zero, resets member(+0x70)+0x14 through 0x0886F884 and 0x0886AA0C(self, 5);
// then ends with 0x08871568(member(+0x70), 0.0, 0.0, 0.0).
void func_0886E088(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        if (call(rt, ctx, 0x0886A9A0u, {self, 5u}) != 0u) {
            call(rt, ctx, 0x0886F884u, {word(rt, self + 0x70u) + 0x14u});
            call(rt, ctx, 0x0886AA0Cu, {self, 5u});
        }
    }
    // A call, not tail_call: the three float arguments have to be set too.
    call(rt, ctx, 0x08871568u, {word(rt, self + 0x70u)}, {0.0f, 0.0f, 0.0f});
}

} // namespace st_0880ABAC
} // namespace gt::game

GT_DECOMP(0x0880ABACu, gt::game::st_0880ABAC::func_0880ABAC, gt::ReturnKind::Word);
GT_DECOMP(0x088213BCu, gt::game::st_0880ABAC::func_088213BC, gt::ReturnKind::Word);
GT_DECOMP(0x0885D110u, gt::game::st_0880ABAC::func_0885D110, gt::ReturnKind::Word);
GT_DECOMP(0x0885D480u, gt::game::st_0880ABAC::func_0885D480, gt::ReturnKind::Word);
GT_DECOMP(0x0885F938u, gt::game::st_0880ABAC::func_0885F938, gt::ReturnKind::Word);
GT_DECOMP(0x0886E088u, gt::game::st_0880ABAC::func_0886E088, gt::ReturnKind::Word);
