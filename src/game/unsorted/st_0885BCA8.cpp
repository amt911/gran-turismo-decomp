// Structured rewrites of functions from 0885BCA8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0885BCA8 {

using namespace gt::game::structured;

// Reads the 8-byte entry `index` (a1) of the table whose base word is at *table (a0), starting at +0x38: v0:v1.
void func_0885BCA8(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 0);
    const u32 entry = word(rt, table) + argument(ctx, 1) * 8u;
    give_pair(ctx, word(rt, entry + 0x38u), word(rt, entry + 0x3Cu));
}

// Clears the +0x78 word of *object (a0) and writes the byte flag (a1 & 0xFF) to +0x16; a nonzero flag clears +0x15 and
// sets +0x17 to 1, a zero flag clears +0x17. Returns the object pointer.
void func_0885BE34(Runtime &rt, AllegrexContext &ctx) {
    const u32 flag = argument(ctx, 1) & 0xFFu;
    const u32 object = word(rt, argument(ctx, 0));
    put(rt, object + 0x78u, 0u);
    put8(rt, object + 0x16u, flag);
    if (flag != 0u) {
        put8(rt, object + 0x17u, 1u);
        put8(rt, object + 0x15u, 0u);
    } else {
        put8(rt, object + 0x17u, 0u);
    }
    give(ctx, object);
}

// Initializes the operator at self (a0): calls 0x088627F4(self->4), 0x08B2E2B8(300000), sets the vtable +0x10 word to -1,
// then scans indices below the limit from 0x0885EC1C(self->4) with 0x0885E4DC(self->4, index) until one answers nonzero, and
// stores that index at vtable +0x10. Returns 1.
void func_0885BF5C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = argument(ctx, 0);
    call(rt, ctx, 0x088627F4u, {word(rt, self + 4u)});
    call(rt, ctx, 0x08B2E2B8u, {0x000493E0u});
    put(rt, word(rt, self) + 0x10u, 0xFFFFFFFFu);
    u32 index = 0u;
    while (static_cast<s32>(index) < static_cast<s32>(call(rt, ctx, 0x0885EC1Cu, {word(rt, self + 4u)}))) {
        const u32 found = call(rt, ctx, 0x0885E4DCu, {word(rt, self + 4u), index});
        if (found != 0u) {
            put(rt, word(rt, self) + 0x10u, index);
            give(ctx, 1u);
            return;
        }
        index += 1u;
    }
    give(ctx, 1u);
}

// Tail call: passes *(*object (a0) + 0) + index (a1) * 0x1B0 to 0x0885D52C (a2 = *object, v0/a1 hold the index arithmetic).
void func_0885C164(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 owner = word(rt, object);
    const u32 record = word(rt, owner) + index * 0x1B0u;
    give(ctx, index * 0x38u);
    tail_call(ctx, 0x0885D52Cu, {record});
}

// Tail call: passes *(*object (a0) + 0) + index (a1) * 0x1B0 to 0x0885D9E4 (a2 = *object, v0/a1 hold the index arithmetic).
void func_0885C290(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 owner = word(rt, object);
    const u32 record = word(rt, owner) + index * 0x1B0u;
    give(ctx, index * 0x38u);
    tail_call(ctx, 0x0885D9E4u, {record});
}

// Walks the records (0x188 bytes each) of the table at *(*owner (a0)); for each with a nonzero byte at +0x16 and a word at
// +0x1C other than -1, calls 0x0885EC98(owner->4, field). Returns 0 when there were records, the count otherwise.
void func_0885C2C8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 owner = argument(ctx, 0);
    const u32 table = word(rt, owner);
    const s32 count = static_cast<s32>(word(rt, table + 4u));
    if (count <= 0) {
        give(ctx, static_cast<u32>(count));
        return;
    }
    u32 offset = 0u;
    for (s32 index = 0; index < static_cast<s32>(word(rt, word(rt, owner) + 4u)); ++index, offset += 0x188u) {
        const u32 record = word(rt, word(rt, owner)) + offset;
        if (u8_at(rt, record + 0x16u) == 0u) continue;
        const u32 field = word(rt, record + 0x1Cu);
        if (field == 0xFFFFFFFFu) continue;
        call(rt, ctx, 0x0885EC98u, {word(rt, owner + 4u), field});
    }
    give(ctx, 0u);
}

// Decrements the +0x30 word of *object (a0) when it is positive; returns the old value.
void func_0885C88C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0));
    const u32 value = word(rt, object + 0x30u);
    if (static_cast<s32>(value) > 0) put(rt, object + 0x30u, value - 1u);
    give(ctx, value);
}

// Walks the records (0x188 bytes each) of the list at *(*holder (a0)); for each with a nonzero byte at +0x16 and an id
// (+0x1C) other than -1: 0x0885EC80(holder->4, id, 0x0885D54C(record)) and for k = 0, 1 when 0x0885D56C(record, k) is nonzero,
// 0x0885ED58(holder->4, id, k, answer). Returns the count when it is <= 0, else the last loop test (0).
void func_0885D110(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 holder = argument(ctx, 0);
    const s32 count = static_cast<s32>(word(rt, word(rt, holder) + 4u));
    if (count <= 0) {
        give(ctx, static_cast<u32>(count));
        return;
    }
    u32 offset = 0u;
    for (s32 index = 0; index < static_cast<s32>(word(rt, word(rt, holder) + 4u)); ++index, offset += 0x188u) {
        const u32 record = word(rt, word(rt, holder)) + offset;
        if (u8_at(rt, record + 0x16u) == 0u) continue;
        const u32 id = word(rt, record + 0x1Cu);
        if (id == 0xFFFFFFFFu) continue;
        const u32 value = call(rt, ctx, 0x0885D54Cu, {record});
        call(rt, ctx, 0x0885EC80u, {word(rt, holder + 4u), id, value});
        for (u32 k = 0u; k != 2u; ++k) {
            const u32 answer = call(rt, ctx, 0x0885D56Cu, {record, k});
            if (answer != 0u) call(rt, ctx, 0x0885ED58u, {word(rt, holder + 4u), id, k, answer});
        }
    }
    give(ctx, 0u);
}

// Copies the string at source (a1) into self+4 (a0) with 0x08B7C830(self+4, source, 0x10) and clears the byte self+0x13; a
// null source instead tail-calls guest::memset(self+4, 0, 0x11).
void func_0885D480(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    if (source != 0u) {
        call(rt, ctx, 0x08B7C830u, {self + 4u, source, 0x10u});
        put8(rt, self + 0x13u, 0u);
        return;
    }
    tail_call(ctx, guest::memset, {self + 4u, 0u, 0x11u});
}

// Returns guest::target(self + 0x50) when the byte at +0x16 is set and the one at +0x17 is clear, else 0.
void func_0885D4CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    if (u8_at(rt, self + 0x16u) == 0u) {
        give(ctx, 0u);
        return;
    }
    if (u8_at(rt, self + 0x17u) != 0u) {
        give(ctx, 0u);
        return;
    }
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, guest::target, {self + 0x50u});
}

// When the byte at +0x16 of self (a0) is set, tail-calls guest::deep_copy(self + 0x120, self + 0x50); returns the byte
// (+0x16, a1 = self + 0x50) when it is clear.
void func_0885D52C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flag = u8_at(rt, self + 0x16u);
    if (flag == 0u) {
        give(ctx, flag);
        return;
    }
    tail_call(ctx, guest::deep_copy, {self + 0x120u, self + 0x50u});
}

} // namespace st_0885BCA8
} // namespace gt::game

GT_DECOMP(0x0885BCA8u, gt::game::st_0885BCA8::func_0885BCA8, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x0885BE34u, gt::game::st_0885BCA8::func_0885BE34, gt::ReturnKind::Word);
GT_DECOMP(0x0885BF5Cu, gt::game::st_0885BCA8::func_0885BF5C, gt::ReturnKind::Word);
GT_DECOMP(0x0885C164u, gt::game::st_0885BCA8::func_0885C164, gt::ReturnKind::Word);
GT_DECOMP(0x0885C290u, gt::game::st_0885BCA8::func_0885C290, gt::ReturnKind::Word);
GT_DECOMP(0x0885C2C8u, gt::game::st_0885BCA8::func_0885C2C8, gt::ReturnKind::Word);
GT_DECOMP(0x0885C88Cu, gt::game::st_0885BCA8::func_0885C88C, gt::ReturnKind::Word);
GT_DECOMP(0x0885D110u, gt::game::st_0885BCA8::func_0885D110, gt::ReturnKind::Word);
GT_DECOMP(0x0885D480u, gt::game::st_0885BCA8::func_0885D480, gt::ReturnKind::Word);
GT_DECOMP_NESTED(0x0885D4CCu, gt::game::st_0885BCA8::func_0885D4CC, gt::ReturnKind::Word);
GT_DECOMP(0x0885D52Cu, gt::game::st_0885BCA8::func_0885D52C, gt::ReturnKind::Word);
