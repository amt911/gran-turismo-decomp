// Structured rewrites of functions from 08AC04B4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AC04B4 {

using namespace gt::game::structured;

// Prepares a request for (kind, key) on this (self) with handler flag and extra x; returns whether it has a handler.
void func_08AC04B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 kind = argument(ctx, 1), key = argument(ctx, 2);
    const u32 flag = argument(ctx, 3) & 0xFFu, x = argument(ctx, 4);
    put8(rt, self + 12u, 0u);
    put8(rt, self + 13u, 0u);
    GuestFrame frame(ctx, 0x20u);
    const u32 request = call(rt, ctx, 0x08B0EA48u, {0u, key});
    if (request == 0u) {
        put(rt, self + 8u, request);
        give(ctx, 0u);
        return;
    }
    put(rt, self + 8u, request);
    const u32 handler = word(rt, request + 84u);
    if (handler == 0u) {
        call(rt, ctx, 0x08B0EA58u, {request});
        put(rt, self + 8u, 0u);
        give(ctx, 0u);
        return;
    }
    put8(rt, handler + 20u, flag);
    put8(rt, word(rt, self + 8u) + 104u, 1u);
    put(rt, word(rt, self + 8u) + 124u, kind);
    call(rt, ctx, 0x08B0DE84u, {word(rt, self + 8u), x});
    call_virtual(rt, ctx, self, 0x8u, {self, 1u});
    put8(rt, self + 14u, 1u);
    give(ctx, 1u);
    return;
}

// Stores the request value from first/flag at this+0x1C (via 08B1554C or 08B0C650) and returns whether it is non-negative.
void func_08AC0584(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 flag = argument(ctx, 2) & 0xFFu;
    GuestFrame frame(ctx, 0x20u);
    const u32 object = word(rt, self + 0x18u);
    const u32 field = word(rt, word(rt, object + 0x14u) + 0xCu);
    if (flag != 0u) {
        put(rt, self + 0x1Cu, call(rt, ctx, 0x08B1554Cu, {word(rt, object), first, field}));
    } else {
        put(rt, frame.at(0u), first);
        put(rt, frame.at(4u), field);
        put(rt, self + 0x1Cu, call(rt, ctx, 0x08B0C650u, {word(rt, object), frame.at(0u)}));
    }
    const u32 result = ~word(rt, self + 0x1Cu) >> 31;
    give(ctx, result);
    return;
}

// Opens a voice for (a, key) on this (self) with handler b, c, d; sets it up or releases it, then tail-calls the stream's +8.
void func_08AC0764(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 a = argument(ctx, 1), key = argument(ctx, 2);
    const u32 b = argument(ctx, 3) & 0xFFu;
    const u32 c = argument(ctx, 4), d = argument(ctx, 5);
    put8(rt, self + 12u, 0u);
    put8(rt, self + 13u, 0u);
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 source = call_virtual(rt, ctx, self, 0x14u, {self, a, key, argument(ctx, 3)});
        const u32 stream = call(rt, ctx, 0x08AC0674u, {key, source, self});
        if (stream == 0u) {
            put(rt, self + 8u, stream);
            return;
        }
        put(rt, self + 8u, stream);
        const u32 voice = word(rt, stream + 84u);
        if (voice == 0u) {
            call(rt, ctx, 0x08B0EA58u, {stream, c});
            put(rt, self + 8u, 0u);
            return;
        }
        put8(rt, voice + 20u, b);
        put(rt, word(rt, self + 8u) + 124u, a);
        call(rt, ctx, 0x08B0DE84u, {word(rt, self + 8u), c});
        call_virtual(rt, ctx, self, 0x8u, {self, 0u});
        put8(rt, self + 14u, 1u);
        call_virtual(rt, ctx, self, 0xCu, {self, d});
    }
    const u32 stream = word(rt, self + 8u);
    tail_call(ctx, word(rt, word(rt, stream) + 8u), {stream});
}

// Builds a 16-byte block at sp from the pair at a3 (at +8/+0xC, zeros at +0/+4) and calls 08AC0A14(a0, a1, a2, block, t0).
void func_08AC0A44(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 flags = argument(ctx, 4) & 0xFFu;
    const u32 pair = argument(ctx, 3);
    put(rt, frame.at(0xCu), word(rt, pair + 4u));
    put(rt, frame.at(8u), word(rt, pair));
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    call(rt, ctx, 0x08AC0A14u,
                {argument(ctx, 0), argument(ctx, 1), argument(ctx, 2), frame.at(0u), flags});
}

// Tail-calls 08AC0A14(a0, 0, a1, a2, a3 & 0xFF).
void func_08AC0AAC(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08AC0A14u, {argument(ctx, 0), 0u, argument(ctx, 1), argument(ctx, 2), argument(ctx, 3) & 0xFFu});
}

// Builds a 16-byte block at sp from the pair at a3 (at +0/+4, zeros at +8/+0xC) and calls 08AC0A14(a0, a1, a2, block, t0).
void func_08AC0BB8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 flags = argument(ctx, 4) & 0xFFu;
    const u32 pair = argument(ctx, 3);
    const u32 block = frame.at(0u);
    put(rt, block + 4u, word(rt, pair + 4u));
    put(rt, block, word(rt, pair));
    put(rt, block + 8u, 0u);
    put(rt, block + 0xCu, 0u);
    call(rt, ctx, 0x08AC0A14u, {argument(ctx, 0), argument(ctx, 1), argument(ctx, 2), block, flags});
}

// Builds a 16-byte block at sp from the pair at t0 (at +8/+0xC, zeros at +0/+4) and calls 08AC0F08(a0..a3, block, t1).
void func_08AC1028(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 source = argument(ctx, 4);
    const u32 block = frame.at(0u);
    put(rt, block + 0xCu, word(rt, source + 4u));
    put(rt, block + 8u, word(rt, source));
    put(rt, block, 0u);
    put(rt, block + 4u, 0u);
    call(rt, ctx, 0x08AC0F08u,
                {argument(ctx, 0), argument(ctx, 1), argument(ctx, 2), argument(ctx, 3), block,
                 argument(ctx, 5) & 0xFFu});
}

// Tail-calls 08AC0F08(a0, a1, 0, a2, a3, t0 & 0xFF).
void func_08AC1060(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08AC0F08u,
              {argument(ctx, 0), argument(ctx, 1), 0u, argument(ctx, 2), argument(ctx, 3), argument(ctx, 4) & 0xFFu});
}

// Builds a zero 16-byte block at sp and calls 08AC0F08(a0, a1, a2, a3, block, t0).
void func_08AC10FC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 flag = argument(ctx, 4) & 0xFFu;
    const u32 block = frame.at(0u);
    put(rt, block, 0u);
    put(rt, block + 4u, 0u);
    put(rt, block + 8u, 0u);
    put(rt, block + 0xCu, 0u);
    call(rt, ctx, 0x08AC0F08u,
                {argument(ctx, 0), argument(ctx, 1), argument(ctx, 2), argument(ctx, 3), block, flag});
}

// Builds a 16-byte block at sp from the pair at t0 (at +0/+4, zeros at +8/+0xC) and calls 08AC0F08(a0..a3, block, t1).
void func_08AC1164(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 source = argument(ctx, 4);
    const u32 flag = argument(ctx, 5) & 0xFFu;
    const u32 block = frame.at(0u);
    put(rt, block + 4u, word(rt, source + 4u));
    put(rt, block, word(rt, source));
    put(rt, block + 8u, 0u);
    put(rt, block + 0xCu, 0u);
    call(rt, ctx, 0x08AC0F08u,
                {argument(ctx, 0), argument(ctx, 1), argument(ctx, 2), argument(ctx, 3), block, flag});
}

// Builds a 16-byte block at sp from the pair at a3 (at +8/+0xC, zeros at +0/+4) and calls 08AC1060(a0, a1, a2, block, t0).
void func_08AC11E4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 flags = argument(ctx, 4) & 0xFFu;
    const u32 pair = argument(ctx, 3);
    const u32 block = frame.at(0u);
    put(rt, block + 0xCu, word(rt, pair + 4u));
    put(rt, block + 8u, word(rt, pair));
    put(rt, block, 0u);
    put(rt, block + 4u, 0u);
    call(rt, ctx, 0x08AC1060u, {argument(ctx, 0), argument(ctx, 1), argument(ctx, 2), block, flags});
}

// Builds a zero block at sp and the pair at a3 at sp+0x10, then calls 08AC0F08(a0, a1, a2, sp, sp+8, t0).
void func_08AC121C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 flag = argument(ctx, 4) & 0xFFu;
    const u32 pair = argument(ctx, 3);
    put(rt, frame.at(0x10u), word(rt, pair));
    put(rt, frame.at(0x14u), word(rt, pair + 4u));
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(8u), 0u);
    put(rt, frame.at(0xCu), 0u);
    call(rt, ctx, 0x08AC0F08u,
                {argument(ctx, 0), argument(ctx, 1), argument(ctx, 2), frame.at(0u), frame.at(8u), flag});
}

} // namespace st_08AC04B4
} // namespace gt::game

GT_DECOMP(0x08AC04B4u, gt::game::st_08AC04B4::func_08AC04B4, gt::ReturnKind::Word);
GT_DECOMP(0x08AC0584u, gt::game::st_08AC04B4::func_08AC0584, gt::ReturnKind::Word);
GT_DECOMP(0x08AC0764u, gt::game::st_08AC04B4::func_08AC0764, gt::ReturnKind::Void);
GT_DECOMP(0x08AC0A44u, gt::game::st_08AC04B4::func_08AC0A44, gt::ReturnKind::Word);
GT_DECOMP(0x08AC0AACu, gt::game::st_08AC04B4::func_08AC0AAC, gt::ReturnKind::Word);
GT_DECOMP(0x08AC0BB8u, gt::game::st_08AC04B4::func_08AC0BB8, gt::ReturnKind::Word);
GT_DECOMP(0x08AC1028u, gt::game::st_08AC04B4::func_08AC1028, gt::ReturnKind::Word);
GT_DECOMP(0x08AC1060u, gt::game::st_08AC04B4::func_08AC1060, gt::ReturnKind::Word);
GT_DECOMP(0x08AC10FCu, gt::game::st_08AC04B4::func_08AC10FC, gt::ReturnKind::Word);
GT_DECOMP(0x08AC1164u, gt::game::st_08AC04B4::func_08AC1164, gt::ReturnKind::Word);
GT_DECOMP(0x08AC11E4u, gt::game::st_08AC04B4::func_08AC11E4, gt::ReturnKind::Word);
GT_DECOMP(0x08AC121Cu, gt::game::st_08AC04B4::func_08AC121C, gt::ReturnKind::Word);
