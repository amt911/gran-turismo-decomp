// Structured rewrites of functions from 08A724A8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A724A8 {

using namespace gt::game::structured;

// Tail-jumps to 0x08A72364 with the global object at 0x08CFF3B4 (v0 left as 0x08D00000, the base of that global).
void func_08A724A8(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08D00000u);
    tail_call(ctx, 0x08A72364u, {word(rt, 0x08CFF3B4u)});
}

// Tail-jumps to 0x08A72FF0 with the two arguments (1, 0xFFFF).
void func_08A73040(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A72FF0u, {0x1u, 0xFFFFu});
}

// Stores into the smart pointer `target` a new integer object made from the holder's (a0) halfword at +0x14 scaled by
// the object at *a3 (virtual slot 0x38) through 0x08B67720; f20 (the number) is spilled at sp+0x20 and restored into f0 at the end.
void func_08A738A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    const u32 other = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const float number = static_cast<float>(s16_at(rt, holder + 0x14u));
    put_float(rt, frame.at(0x20u), number);
    const u32 object = word(rt, other);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB0BA8u});
    const u32 method = call_virtual(rt, ctx, object, 0x38u, {object});
    const float scaled = static_cast<float>(signed_of(method));
    const float answer = call_float(rt, ctx, 0x08B67720u, {}, {number, scaled});
    call(rt, ctx, 0x08A85B1Cu, {frame.at(0u), static_cast<u32>(gt::trunc_word(answer))});
    if (target != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {target, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    give_float(ctx, float_at(rt, frame.at(0x20u)));
}

// Tail-jumps to 0x08A7414C with the global object at 0x08CFF3D8 (v0 left as 0x08D00000).
void func_08A742EC(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08D00000u);
    tail_call(ctx, 0x08A7414Cu, {word(rt, 0x08CFF3D8u)});
}

// Tail-jumps to 0x08A76F94 with the two arguments (1, 0xFFFF).
void func_08A76FE4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A76F94u, {0x1u, 0xFFFFu});
}

// Fills a result (a0, a1, output at a2) with 0x08A77148 into sp+4; when it holds an object, 0x08A76AAC copies it to sp+8,
// its virtual slot 0x20 is called with (a2, sp+8), and both temporaries are destroyed. Returns 1 when the body ran, else 0.
void func_08A772E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 input = argument(ctx, 1);
    const u32 output = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 first = frame.at(4u);
    const u32 second = frame.at(8u);
    call(rt, ctx, 0x08A5D438u, {first});
    call(rt, ctx, 0x08A77148u, {self, first, input});
    u32 result = 0u;
    if (word(rt, first) != 0u) {
        call(rt, ctx, 0x08A76AACu, {second, frame.at(0u)});
        const u32 object = word(rt, first);
        result = 1u;
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB0E6Cu});
        call_virtual(rt, ctx, object, 0x20u, {object, second, output});
        call(rt, ctx, 0x08A5B9ECu, {second});
    }
    call(rt, ctx, 0x08A5B9ECu, {first});
    give(ctx, result);
}

// Like 0x08A772E4 but the output is a1 and the object's virtual slot 0x1C is called with (a1, sp+8).
void func_08A776F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 output = argument(ctx, 1);
    const u32 input = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 first = frame.at(4u);
    const u32 second = frame.at(8u);
    call(rt, ctx, 0x08A5D438u, {first});
    call(rt, ctx, 0x08A77148u, {self, first, input});
    u32 result = 0u;
    if (word(rt, first) != 0u) {
        call(rt, ctx, 0x08A76AACu, {second, frame.at(0u)});
        const u32 object = word(rt, first);
        result = 1u;
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB0E6Cu});
        call_virtual(rt, ctx, object, 0x1Cu, {object, output, second});
        call(rt, ctx, 0x08A5B9ECu, {second});
    }
    call(rt, ctx, 0x08A5B9ECu, {first});
    give(ctx, result);
}

// Tail-jumps to 0x08A7A614 with the global object at 0x08CFF40C (v0 left as 0x08D00000).
void func_08A7AD80(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08D00000u);
    tail_call(ctx, 0x08A7A614u, {word(rt, 0x08CFF40Cu)});
}

// Tail-jumps to 0x08A7ADEC with the two arguments (1, 0xFFFF).
void func_08A7AE3C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A7ADECu, {0x1u, 0xFFFFu});
}

// Tail-jumps to 0x08A7B358 with the global object at 0x08CFF428 (v0 left as 0x08D00000).
void func_08A7B420(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08D00000u);
    tail_call(ctx, 0x08A7B358u, {word(rt, 0x08CFF428u)});
}

} // namespace st_08A724A8
} // namespace gt::game

GT_DECOMP(0x08A724A8u, gt::game::st_08A724A8::func_08A724A8, gt::ReturnKind::Word);
GT_DECOMP(0x08A73040u, gt::game::st_08A724A8::func_08A73040, gt::ReturnKind::Word);
GT_DECOMP(0x08A738A8u, gt::game::st_08A724A8::func_08A738A8, gt::ReturnKind::Word);
GT_DECOMP(0x08A742ECu, gt::game::st_08A724A8::func_08A742EC, gt::ReturnKind::Word);
GT_DECOMP(0x08A76FE4u, gt::game::st_08A724A8::func_08A76FE4, gt::ReturnKind::Word);
GT_DECOMP(0x08A772E4u, gt::game::st_08A724A8::func_08A772E4, gt::ReturnKind::Word);
GT_DECOMP(0x08A776F8u, gt::game::st_08A724A8::func_08A776F8, gt::ReturnKind::Word);
GT_DECOMP(0x08A7AD80u, gt::game::st_08A724A8::func_08A7AD80, gt::ReturnKind::Word);
GT_DECOMP(0x08A7AE3Cu, gt::game::st_08A724A8::func_08A7AE3C, gt::ReturnKind::Word);
GT_DECOMP(0x08A7B420u, gt::game::st_08A724A8::func_08A7B420, gt::ReturnKind::Word);
