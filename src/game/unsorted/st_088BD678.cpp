// Structured rewrites of functions from 088BD678 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088BD678 {

using namespace gt::game::structured;

// Float-returning leaf: when 088BBC40(x) holds it tail-calls 088BD574(x), otherwise returns 0.0.
void func_088BD678(Runtime &rt, AllegrexContext &ctx) {
    const u32 x = argument(ctx, 1);
    u32 held;
    {
        GuestFrame frame(ctx, 0x10u);
        held = call(rt, ctx, 0x088BBC40u, {x});
    }
    if (held != 0u) {
        tail_call(ctx, 0x088BD574u, {x});
        return;
    }
    give_float(ctx, 0.0f);
}

// Tail-calls 088C35F0(1, 0xFFFF).
void func_088C36D8(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x088C35F0u, {1u, 0xFFFFu});
}

// Tail-calls 088C4910(1, 0xFFFF).
void func_088C49E4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x088C4910u, {1u, 0xFFFFu});
}

// Tail-calls 088C4BA4(self, 50) when the byte at +3 of the object at self->+8 is 2 and the byte at +0x96 of self->+0x18
// is set, else 088C4BA4(self, 0).
void func_088C4D28(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const s32 kind = s8_at(rt, word(rt, self + 0x8u) + 0x3u);
    give(ctx, 2u);
    u32 amount = 0u;
    if (kind == 2) {
        if (u8_at(rt, word(rt, self + 0x18u) + 0x96u) != 0u) amount = 50u;
    }
    tail_call(ctx, 0x088C4BA4u, {self, amount});
}

// Returns the word at the object stored at *(self+0x10)+4*index, i.e. *(*(self+0x10)+4*index).
void func_088C547C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 entry = word(rt, word(rt, self + 0x10u) + index * 4u);
    give(ctx, word(rt, entry));
}

// Returns the word at *(self+0x10)+4*index plus 0x40.
void func_088C5494(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    give(ctx, word(rt, word(rt, self + 0x10u) + index * 4u) + 0x40u);
}

// Calls 088C541C(self, 4); returns 0 when it returns null, else the word it points to minus 6 when that word is 7 or more.
void func_088C55C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 result = call(rt, ctx, 0x088C541Cu, {self, 4u});
    if (result == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 value = word(rt, result);
    if (static_cast<s32>(value) < 7) {
        give(ctx, 0u);
        return;
    }
    give(ctx, value - 6u);
}

// Tail-calls 088C7C40(0, 0xFFFF).
void func_088C7D38(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x088C7C40u, {0u, 0xFFFFu});
}

// Tail-calls 088C7C40(1, 0xFFFF).
void func_088C7D44(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x088C7C40u, {1u, 0xFFFFu});
}

// Tail-calls 088C97DC(0, 0xFFFF).
void func_088C98D8(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x088C97DCu, {0u, 0xFFFFu});
}

} // namespace st_088BD678
} // namespace gt::game

GT_DECOMP(0x088BD678u, gt::game::st_088BD678::func_088BD678, gt::ReturnKind::Float);
GT_DECOMP(0x088C36D8u, gt::game::st_088BD678::func_088C36D8, gt::ReturnKind::Word);
GT_DECOMP(0x088C49E4u, gt::game::st_088BD678::func_088C49E4, gt::ReturnKind::Word);
GT_DECOMP(0x088C4D28u, gt::game::st_088BD678::func_088C4D28, gt::ReturnKind::Word);
GT_DECOMP(0x088C547Cu, gt::game::st_088BD678::func_088C547C, gt::ReturnKind::Word);
GT_DECOMP(0x088C5494u, gt::game::st_088BD678::func_088C5494, gt::ReturnKind::Word);
GT_DECOMP(0x088C55C4u, gt::game::st_088BD678::func_088C55C4, gt::ReturnKind::Word);
GT_DECOMP(0x088C7D38u, gt::game::st_088BD678::func_088C7D38, gt::ReturnKind::Word);
GT_DECOMP(0x088C7D44u, gt::game::st_088BD678::func_088C7D44, gt::ReturnKind::Word);
GT_DECOMP(0x088C98D8u, gt::game::st_088BD678::func_088C98D8, gt::ReturnKind::Word);
