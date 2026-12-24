// Structured rewrites of functions from 08AC8A40 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AC8A40 {

using namespace gt::game::structured;

// Tail-calls 0x08AC899C with (1, 0xFFFF).
void func_08AC8A40(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08AC899Cu, {1u, 0xFFFFu});
}

// Tail-calls 0x08AC899C with (0, 0xFFFF).
void func_08AC8A4C(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08AC899Cu, {0u, 0xFFFFu});
}

// Calls 0x08AD343C with 0x08D00000 and returns its result.
void func_08AC8D84(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08AD343Cu, {0x08D00000u});
}

// Tail-calls 0x08AC8E2C with (1, 0xFFFF).
void func_08AC8F5C(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08AC8E2Cu, {1u, 0xFFFFu});
}

// Tail-calls 0x08AC8E2C with (0, 0xFFFF).
void func_08AC8F68(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08AC8E2Cu, {0u, 0xFFFFu});
}

// a2 is a name: 0x08AD337C(0x08D00000) gives an object (0 ends with 0); 0x08B10204(frame + 0x40, name, 1) builds a 0x3C-byte
// block that is copied to the bottom of the frame; when its first word is zero 0x08AD35C8(the word at +0x20) runs and the object gets
// bytes +0xC / +0xD = 1, +4 = that word, +8 = the word at +0x10; v0 = 1 then, else 0.
void func_08AC8FDC(Runtime &rt, AllegrexContext &ctx) {
    const u32 name = argument(ctx, 2);
    GuestFrame frame(ctx, 0x90u);
    const u32 object = call(rt, ctx, 0x08AD337Cu, {0x08D00000u});
    if (object == 0u) {
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, 0x08B10204u, {frame.at(0x40), name, 1u});
    for (u32 offset = 0u; offset < 0x30u; offset += 4u) put(rt, frame.at(offset), word(rt, frame.at(0x40u + offset)));
    const u32 tail = frame.at(0x70);
    put(rt, frame.at(0x30), word(rt, tail));
    put(rt, frame.at(0x34), word(rt, tail + 4u));
    put(rt, frame.at(0x38), word(rt, tail + 8u));
    if (word(rt, frame.at(0)) != 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 member = word(rt, frame.at(0x20));
    call(rt, ctx, 0x08AD35C8u, {member});
    put8(rt, object + 0xDu, 1u);
    put(rt, object + 4u, member);
    put(rt, object + 8u, word(rt, frame.at(0x10)));
    put8(rt, object + 0xCu, 1u);
    give(ctx, 1u);
}

// Frees 0x08B2B6F4(0x08D00178) with guest::free.
void func_08AC939C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 block = call(rt, ctx, 0x08B2B6F4u, {0x08D00178u});
    give(ctx, block);
    tail_call(ctx, guest::free, {block});
}

// Calls 0x08AD52AC(a1, a2) and returns its result.
void func_08AC9498(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08AD52ACu, {argument(ctx, 1), argument(ctx, 2)});
}

// Tail-calls 0x08AD5098(a1, a2).
void func_08AC94B8(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08AD5098u, {argument(ctx, 1), argument(ctx, 2)});
}

// Tail-calls 0x08AD5658 with the word at a1+4 and a2 & 0xFF.
void func_08AC9630(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 1) + 4u);
    tail_call(ctx, 0x08AD5658u, {object, argument(ctx, 2) & 0xFFu});
}

// Calls 0x08AC99A4(a0, a1); when it returns 0, allocates a 0x40-byte record (0x08B62344, initialised by 0x08AD38E4), stores
// a0 at +0x10 and a1 at +0x14, and registers it with 0x08B1FBEC(0x08D00114, record). Returns the record, or 0 when the check fails.
void func_08AC99F4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    u32 record = 0u;
    const u32 absent = call(rt, ctx, 0x08AC99A4u, {self, value});
    if (absent == 0u) {
        record = call(rt, ctx, 0x08B62344u, {0x40u});
        call(rt, ctx, 0x08AD38E4u, {record});
        put(rt, record + 0x10u, self);
        put(rt, record + 0x14u, value);
        call(rt, ctx, 0x08B1FBECu, {0x08D00114u, record});
    }
    give(ctx, record);
}

// Calls 0x08B1CE38, then tail-calls 0x08AC99F4(v0, v1) with the returned pair.
void func_08AC9A68(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u64 pair = call_wide(rt, ctx, 0x08B1CE38u);
    const u32 low = static_cast<u32>(pair);
    const u32 high = static_cast<u32>(pair >> 32);
    tail_call(ctx, 0x08AC99F4u, {low, high});
}

} // namespace st_08AC8A40
} // namespace gt::game

GT_DECOMP(0x08AC8A40u, gt::game::st_08AC8A40::func_08AC8A40, gt::ReturnKind::Word);
GT_DECOMP(0x08AC8A4Cu, gt::game::st_08AC8A40::func_08AC8A4C, gt::ReturnKind::Word);
GT_DECOMP(0x08AC8D84u, gt::game::st_08AC8A40::func_08AC8D84, gt::ReturnKind::Word);
GT_DECOMP(0x08AC8F5Cu, gt::game::st_08AC8A40::func_08AC8F5C, gt::ReturnKind::Word);
GT_DECOMP(0x08AC8F68u, gt::game::st_08AC8A40::func_08AC8F68, gt::ReturnKind::Word);
GT_DECOMP(0x08AC8FDCu, gt::game::st_08AC8A40::func_08AC8FDC, gt::ReturnKind::Word);
GT_DECOMP(0x08AC939Cu, gt::game::st_08AC8A40::func_08AC939C, gt::ReturnKind::Word);
GT_DECOMP(0x08AC9498u, gt::game::st_08AC8A40::func_08AC9498, gt::ReturnKind::Word);
GT_DECOMP(0x08AC94B8u, gt::game::st_08AC8A40::func_08AC94B8, gt::ReturnKind::Word);
GT_DECOMP(0x08AC9630u, gt::game::st_08AC8A40::func_08AC9630, gt::ReturnKind::Word);
GT_DECOMP(0x08AC99F4u, gt::game::st_08AC8A40::func_08AC99F4, gt::ReturnKind::Word);
GT_DECOMP(0x08AC9A68u, gt::game::st_08AC8A40::func_08AC9A68, gt::ReturnKind::Word);
