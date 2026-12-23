// Structured rewrites of functions from 08B50DD4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B50DD4 {

using namespace gt::game::structured;

// Inverts the 3x3 matrix given by f12-f19 (a..h) and the stack float at sp+4 (w) into the nine floats pointed to by
// a0-a3, t0-t3 and the stack word at sp+0; f0 returns the determinant (0: nothing written).
void func_08B50DD4(Runtime &rt, AllegrexContext &ctx) {
    const float a = float_argument(ctx, 0);
    const float b = float_argument(ctx, 1);
    const float c = float_argument(ctx, 2);
    const float d = float_argument(ctx, 3);
    const float e = float_argument(ctx, 4);
    const float f = float_argument(ctx, 5);
    const float g = float_argument(ctx, 6);
    const float h = float_argument(ctx, 7);
    GuestFrame frame(ctx, 0x10u);
    const float w = float_at(rt, frame.at(0x14u));
    const float minus_c = -c;
    const float bf = psp_mul(b, f);
    const float cd = psp_mul(c, d);
    const float fa = psp_mul(f, a);
    const float minus_ce = psp_mul(minus_c, e);
    const float gbf = psp_mul(g, bf);
    const float cdh = psp_mul(cd, h);
    const float first = psp_mul(minus_ce, g);
    const float bd = psp_mul(b, d);
    const float hfa = psp_mul(h, fa);
    const float ea = psp_mul(e, a);
    float determinant = first + gbf;
    const float eg = psp_mul(e, g);
    const float minus_cg = psp_mul(minus_c, g);
    determinant = determinant + cdh;
    const float bdw = psp_mul(bd, w);
    const float dw = psp_mul(d, w);
    const float ew = psp_mul(e, w);
    determinant = determinant - hfa;
    const float gf = psp_mul(g, f);
    const float bd2 = psp_mul(b, d);
    const float gb = psp_mul(g, b);
    const float bw = psp_mul(b, w);
    const float ha = psp_mul(h, a);
    determinant = determinant - bdw;
    const float aw = psp_mul(a, w);
    const float wea = psp_mul(w, ea);
    const float ch = psp_mul(c, h);
    const float fh = psp_mul(f, h);
    const float dh = psp_mul(d, h);
    determinant = determinant + wea;
    const float m3 = ch - bw;
    const float m2 = ew - fh;
    const float m4 = minus_ce + bf;
    const float m5 = gf - dw;
    const float m6 = minus_cg + aw;
    const float m7 = cd - fa;
    const float m8 = dh - eg;
    const float m1 = gb - ha;
    const float m9 = ea - bd2;
    give_float(ctx, determinant);
    if (determinant == 0.0f) return;
    const float inverse = 1.0f / determinant;
    const u32 last = word(rt, frame.at(0x10u));
    put_float(rt, argument(ctx, 0), psp_mul(inverse, m2));
    put_float(rt, argument(ctx, 1), psp_mul(inverse, m3));
    put_float(rt, argument(ctx, 2), psp_mul(inverse, m4));
    put_float(rt, argument(ctx, 3), psp_mul(inverse, m5));
    put_float(rt, argument(ctx, 4), psp_mul(inverse, m6));
    put_float(rt, argument(ctx, 5), psp_mul(inverse, m7));
    put_float(rt, argument(ctx, 6), psp_mul(inverse, m8));
    put_float(rt, argument(ctx, 7), psp_mul(inverse, m1));
    put_float(rt, last, psp_mul(inverse, m9));
    give(ctx, last);
}

// phase (a0), priority (a1): with priority 0xFFFF, tail-calls 0x08B5BB0C (phase 1) or 0x08B5B714 (phase 0) with 0x08D695B0.
// Otherwise returns 0xFFFF.
void func_08B5209C(Runtime &rt, AllegrexContext &ctx) {
    const u32 phase = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    give(ctx, 0xFFFFu);
    if (priority != 0xFFFFu) return;
    if (phase == 1u) {
        tail_call(ctx, 0x08B5BB0Cu, {0x08D695B0u});
    } else if (phase == 0u) {
        tail_call(ctx, 0x08B5B714u, {0x08D695B0u});
    }
}

// Records 0x08C7A888's answer at 0x08D6E12C and handles slot a2 of the list at owner (a0) + 0xC: an empty slot calls
// 0x08B6085C(a1 + 4, 1) and stores a1, a filled slot with a non-null a1 calls the vtable slot +4 of a1; then
// 0x08C7A8A8(stored answer).
void func_08B5C2F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0), handle = argument(ctx, 1);
    const u32 index = argument(ctx, 2) * 4u;
    GuestFrame frame(ctx, 0x20u);
    const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    put(rt, 0x08D6E12Cu, call(rt, ctx, 0x08C7A888u));
    const u32 slot = word(rt, owner + 0xCu) + index;
    if (word(rt, slot) == 0u) {
        call(rt, ctx, 0x08B6085Cu, {handle + 4u, 1u});
        const u32 target = word(rt, owner + 0xCu) + index;
        put(rt, target, handle);
        give(ctx, target);
    } else if (handle != 0u) {
        call_virtual(rt, ctx, handle, 4u, {handle});
    }
    call(rt, ctx, 0x08C7A8A8u, {word(rt, 0x08D6E12Cu)});
}

// Inserts element a2 into the container a0 at the slot index 0x08B5C2B0(a1) gives: grows the two arrays when the index is
// past count, retains element, releases the old slot entry, stores element and releases and clears the second array.
void func_08B5D3DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 container = argument(ctx, 0), temporary = argument(ctx, 1), element = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {21u, 0x14u}, {22u, 0x18u}, {31u, 0x1Cu}});
    if (element == 0u) return;
    const u32 index = call(rt, ctx, 0x08B5C2B0u, {temporary});
    if (word(rt, container + 8u) - 1u < index) {
        const u32 new_count = index + 4u;
        const u32 old_first = word(rt, container + 4u);
        const u32 first = call(rt, ctx, 0x08B6461Cu, {new_count * 4u});
        u32 old_count = word(rt, container + 8u);
        if (old_count != 0u) {
            const u32 source = word(rt, container + 4u);
            for (u32 i = 0u; i < old_count; ++i) put(rt, first + i * 4u, word(rt, source + i * 4u));
        }
        for (u32 i = old_count; i < new_count; ++i) put(rt, first + i * 4u, 0u);
        const u32 old_second = word(rt, container + 0xCu);
        const u32 second = call(rt, ctx, 0x08B6461Cu, {new_count * 4u});
        old_count = word(rt, container + 8u);
        if (old_count != 0u) {
            const u32 source = word(rt, container + 0xCu);
            for (u32 i = 0u; i < old_count; ++i) put(rt, second + i * 4u, word(rt, source + i * 4u));
        }
        for (u32 i = old_count; i < new_count; ++i) put(rt, second + i * 4u, 0u);
        put(rt, container + 8u, new_count);
        put(rt, container + 4u, first);
        put(rt, container + 0xCu, second);
        if (old_first != 0u) call(rt, ctx, 0x08B61FC0u, {old_first});
        if (old_second != 0u) call(rt, ctx, 0x08B61FC0u, {old_second});
    }
    call(rt, ctx, 0x08B6085Cu, {element + 4u, 1u});
    const u32 slot = word(rt, container + 4u) + index * 4u;
    const u32 previous = word(rt, slot);
    give(ctx, index * 4u);
    if (previous != 0u && call(rt, ctx, 0x08B60804u, {previous + 4u, 0xFFFFFFFFu}) == 1u) {
        call_virtual(rt, ctx, previous, 4u, {previous});
    }
    u32 count = word(rt, container + 8u);
    put(rt, slot, element);
    if (count == 0u) return;
    u32 items = word(rt, container + 0xCu);
    u32 position = 0u;
    do {
        const u32 item = word(rt, items + position * 4u);
        if (item == 0u) continue;
        give(ctx, items + position * 4u);
        if (call(rt, ctx, 0x08B60804u, {item + 4u, 0xFFFFFFFFu}) == 1u) {
            call_virtual(rt, ctx, item, 4u, {item});
        }
        items = word(rt, container + 0xCu);
        count = word(rt, container + 8u);
        put(rt, items + position * 4u, 0u);
    } while (++position < count);
    give(ctx, 0u);
}

// Unless bit 2 of the control word (a2) is set: sets up the per-thread search state, calls 0x08B7DC58(object, frame) and
// either marks the control word (same object, or the probe's node is 0x22) or writes the float result to destination (a1).
void func_08B61BD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    const u32 control = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    const u32 done = word(rt, control) & 0x4u;
    give(ctx, done);
    if (done != 0u) return;
    const u32 handle = call(rt, ctx, 0x08B79794u, {0u, 0u});
    const u32 list = call(rt, ctx, 0x08B7BBF4u, {handle});
    call(rt, ctx, 0x08B79794u, {0u, 0x08CB5B14u});
    const u32 probe = call(rt, ctx, 0x08B77D40u);
    put(rt, probe, 0u);
    const float previous = call_float(rt, ctx, 0x08B7DC58u, {object, frame.at(0u)});
    const u32 stored = word(rt, frame.at(0u));
    give(ctx, stored);
    bool mark = object == stored;
    if (!mark) {
        const u32 node = call(rt, ctx, 0x08B77D40u);
        mark = word(rt, node) == 0x22u;
        give(ctx, 0x22u);
    }
    if (mark) {
        const u32 flags = word(rt, control) | 0x4u;
        put(rt, control, flags);
        give(ctx, flags);
    } else {
        put_float(rt, destination, previous);
    }
    call(rt, ctx, 0x08B79794u, {0u, list});
    call(rt, ctx, 0x08B35254u, {list});
}

// Allocates a string block for capacity (a0) and length (a1): a shorter length doubles into the capacity when that is
// larger, big requests are page-rounded and capped at 0x3FFFFFFC; returns 0x08B62344's block with the capacity at +4.
void func_08C74398(Runtime &rt, AllegrexContext &ctx) {
    const u32 capacity = argument(ctx, 0);
    const u32 length = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    if (capacity > 0x3FFFFFFCu) {
        call(rt, ctx, 0x08B5ADDCu, {0x08CB585Cu});
        call(rt, ctx, 0x08B75710u);
        return;
    }
    u32 size = capacity;
    if (length < capacity && capacity < length * 2u) size = length * 2u;
    u32 request = size + 0xDu;
    if (size + 0x1Du >= 0x1001u && length < size) {
        size += 0x1000u - ((size + 0x1Du) & 0xFFFu);
        request = size + 0xDu;
        if (size > 0x3FFFFFFCu) {
            size = 0x3FFFFFFCu;
            request = 0x40000009u;
        }
    }
    const u32 block = call(rt, ctx, 0x08B62344u, {request});
    put(rt, block + 4u, size);
    give(ctx, block);
}

} // namespace st_08B50DD4
} // namespace gt::game

GT_DECOMP(0x08B50DD4u, gt::game::st_08B50DD4::func_08B50DD4, gt::ReturnKind::Float);
GT_DECOMP(0x08B5209Cu, gt::game::st_08B50DD4::func_08B5209C, gt::ReturnKind::Word);
GT_DECOMP(0x08B5C2F8u, gt::game::st_08B50DD4::func_08B5C2F8, gt::ReturnKind::Word);
GT_DECOMP(0x08B5D3DCu, gt::game::st_08B50DD4::func_08B5D3DC, gt::ReturnKind::Word);
GT_DECOMP(0x08B61BD8u, gt::game::st_08B50DD4::func_08B61BD8, gt::ReturnKind::Word);
GT_DECOMP(0x08C74398u, gt::game::st_08B50DD4::func_08C74398, gt::ReturnKind::Word);
