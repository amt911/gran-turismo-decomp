// Structured rewrites of functions from 08AD07B8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AD07B8 {

using namespace gt::game::structured;

// Resets the object's transform at this+0x248, zeroes the two words at this+0x360, then tail-calls the rebuild at this+0x368.
void func_08AD07B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B0CC04u, {self + 0x248u});
        put(rt, self + 0x360u, 0u);
        put(rt, self + 0x364u, 0u);
    }
    tail_call(ctx, 0x08B1A5B4u, {self + 0x368u});
}

// Tail-calls 0x08AD3558 with a0 = 1, a1 = 0xFFFF.
void func_08AD35B0(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08AD3558u, {1u, 0xFFFFu});
}

// Tail-calls 0x08AD3558 with a0 = 0, a1 = 0xFFFF.
void func_08AD35BC(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08AD3558u, {0u, 0xFFFFu});
}

// Looks up the table at self+0x1C (count at self+0x18) for index a1; returns the entry word or 0 when out of range.
void func_08AD39E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    if (signed_of(index) < 0) {
        give(ctx, 0u);
        return;
    }
    if (index >= word(rt, self + 0x18u)) {
        give(ctx, 0u);
        return;
    }
    const u32 table = word(rt, self + 0x1Cu);
    give(ctx, word(rt, table + index * 4u));
}

// Finds the first entry in self's list (count +0x18, entries +0x1C) whose string equals a1 per guest::strcmp; its index or -1.
void func_08AD3A14(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 text = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 count = word(rt, self + 0x18u);
    if (count != 0u) {
        u32 cursor = word(rt, self + 0x1Cu);
        u32 index = 0u;
        for (;;) {
            const u32 entry = word(rt, cursor);
            cursor += 4u;
            const u32 entry_text = word(rt, entry);
            if (call(rt, ctx, guest::strcmp, {entry_text, text}) == 0u) {
                give(ctx, index);
                return;
            }
            index += 1u;
            if (index == count) break;
        }
    }
    give(ctx, 0xFFFFFFFFu);
}

// Decrements the global counter at 0x08D404D0; when it reaches zero, frees the pointer at 0x08D404CC and clears it.
void func_08AD3B00(Runtime &rt, AllegrexContext &ctx) {
    const u32 count = word(rt, 0x08D404D0u) - 1u;
    put(rt, 0x08D404D0u, count);
    if (count == 0u) {
        GuestFrame frame(ctx, 0x10u);
        const u32 pointer = word(rt, 0x08D404CCu);
        call(rt, ctx, guest::free, {pointer});
        put(rt, 0x08D404CCu, 0u);
        give(ctx, count);
        return;
    }
    give(ctx, count);
}

// With the global context at 0x08D404CC loaded, tail-calls 0x08AD393C(context, a0); returns 0 without a context.
void func_08AD3B5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 0);
    const u32 context = word(rt, 0x08D404CCu);
    if (context == 0u) {
        give(ctx, 0u);
        return;
    }
    tail_call(ctx, 0x08AD393Cu, {context, value});
}

// With the global context at 0x08D404CC loaded, tail-calls 0x08AD3970(context, a0); returns -1 without a context.
void func_08AD3B80(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 0);
    const u32 context = word(rt, 0x08D404CCu);
    if (context == 0u) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    tail_call(ctx, 0x08AD3970u, {context, value});
}

// With the global context at 0x08D404CC loaded, tail-calls 0x08AD39E4(context, a0); returns 0 without a context.
void func_08AD3C14(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 0);
    const u32 context = word(rt, 0x08D404CCu);
    if (context == 0u) {
        give(ctx, 0u);
        return;
    }
    tail_call(ctx, 0x08AD39E4u, {context, value});
}

} // namespace st_08AD07B8
} // namespace gt::game

GT_DECOMP(0x08AD07B8u, gt::game::st_08AD07B8::func_08AD07B8, gt::ReturnKind::Word);
GT_DECOMP(0x08AD35B0u, gt::game::st_08AD07B8::func_08AD35B0, gt::ReturnKind::Word);
GT_DECOMP(0x08AD35BCu, gt::game::st_08AD07B8::func_08AD35BC, gt::ReturnKind::Word);
GT_DECOMP(0x08AD39E4u, gt::game::st_08AD07B8::func_08AD39E4, gt::ReturnKind::Word);
GT_DECOMP(0x08AD3A14u, gt::game::st_08AD07B8::func_08AD3A14, gt::ReturnKind::Word);
GT_DECOMP(0x08AD3B00u, gt::game::st_08AD07B8::func_08AD3B00, gt::ReturnKind::Word);
GT_DECOMP(0x08AD3B5Cu, gt::game::st_08AD07B8::func_08AD3B5C, gt::ReturnKind::Word);
GT_DECOMP(0x08AD3B80u, gt::game::st_08AD07B8::func_08AD3B80, gt::ReturnKind::Word);
GT_DECOMP(0x08AD3C14u, gt::game::st_08AD07B8::func_08AD3C14, gt::ReturnKind::Word);
