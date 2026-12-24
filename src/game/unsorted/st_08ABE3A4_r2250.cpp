// Structured rewrites of functions from 08ABE3A4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ABE3A4_r2250 {

using namespace gt::game::structured;

// Formats a number (a0, a1 = its two words; a3 = decimals) into the buffer (t0, size t1), then rewrites it with a '.' before the
// decimals and, when a group size (a2) is given, a ',' between groups; the text is built backwards on the stack and copied back.
void func_08ABE3A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 low = argument(ctx, 0);
    const u32 high = argument(ctx, 1);
    const s32 group = signed_of(argument(ctx, 2));
    const s32 decimals = signed_of(argument(ctx, 3));
    const u32 buffer = argument(ctx, 4);
    const u32 size = argument(ctx, 5);
    GuestFrame frame(ctx, 0xA0u);
    // The caller's registers stay in the frame: a text buffer that reaches up here reads them.
    const Saved saved(rt, ctx, frame, {{19u, 0x8Cu}, {18u, 0x88u}, {17u, 0x84u}, {31u, 0x90u}, {16u, 0x80u}});
    call(rt, ctx, 0x08B3767Cu, {buffer, size, 0x08CB467Cu, static_cast<u32>(decimals), low, high});
    const s32 length = signed_of(call(rt, ctx, 0x08B35F60u, {buffer}));
    put8(rt, frame.at(0x7Fu), 0u);
    s32 position = 0x7E;
    if (length > 0) {
        u32 source = buffer + static_cast<u32>(length) - 1u;
        u32 index = 1u - static_cast<u32>(decimals);  // wraps like the original's
        s32 copied = 0;
        do {
            put8(rt, frame.at(static_cast<u32>(position)), u8_at(rt, source));
            ++copied;
            s32 next = position - 1;
            if (copied < length && s8_at(rt, source - 1u) != '-') {
                if (decimals != 0 && decimals == copied) {
                    put8(rt, frame.at(static_cast<u32>(next)), '.');
                    next = position - 2;
                } else if (group != 0 && remainder(signed_of(index), group) == 0) {
                    put8(rt, frame.at(static_cast<u32>(next)), ',');
                    next = position - 2;
                }
            }
            position = next;
            --source;
            ++index;
        } while (length != copied);
    }
    // Not more digits than decimals: pad with zeros and put "0." in front.
    if (decimals >= length) {
        for (s32 zeros = decimals - length; zeros > 0; --zeros) {
            put8(rt, frame.at(static_cast<u32>(position)), '0');
            --position;
        }
        put8(rt, frame.at(static_cast<u32>(position - 1)), '0');
        put8(rt, frame.at(static_cast<u32>(position)), '.');
        position -= 2;
    }
    call(rt, ctx, 0x08B7C830u, {buffer, frame.at(static_cast<u32>(position + 1)), size});
    // v0 stays as the last call left it.
}

// Relocates the embedded tables of `object` (a0) by delta = object - old word at +4: +0x14 entries (count +0x10,
// 0x30 bytes each) through 0x08AD3CFC, +0x1C pointers (count +0x18) through 0x08AD3CDC. Stores object at +4 first.
void func_08AD3D7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 old = word(rt, object + 0x4u);
    const u32 delta = object - old;
    put(rt, object + 0x4u, object);
    if (delta == 0u) {
        give(ctx, old);
        return;
    }
    const u32 list = word(rt, object + 0x14u);
    if (list != 0u) put(rt, object + 0x14u, list + delta);
    if (word(rt, object + 0x10u) != 0u) {
        u32 index = 0u;
        do {
            call(rt, ctx, 0x08AD3CFCu, {word(rt, object + 0x14u) + index * 0x30u, delta});
            ++index;
        } while (index < word(rt, object + 0x10u));  // the count is read again after each call
    }
    const u32 table = word(rt, object + 0x1Cu);
    if (table != 0u) put(rt, object + 0x1Cu, table + delta);
    if (word(rt, object + 0x18u) == 0u) {
        give(ctx, 0u);
        return;
    }
    u32 index = 0u;
    do {
        const u32 slot = word(rt, object + 0x1Cu) + index * 4u;
        const u32 pointer = word(rt, slot);
        if (pointer != 0u) put(rt, slot, pointer + delta);
        const u32 relocated = word(rt, object + 0x1Cu) + index * 4u;
        call(rt, ctx, 0x08AD3CDCu, {word(rt, relocated), delta});
        ++index;
    } while (index < word(rt, object + 0x18u));
    give(ctx, 0u);
}

// Gets an object from 0x08B0A5F0(self, mode ^ 2) and returns its virtual +0xF0(object, mode == 2 ? a2 : -1, a3),
// or 0 when there is no object; the result is also left in v1.
void func_08B0A6E0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = argument(ctx, 0);
    const u32 mode = argument(ctx, 1) ^ 2u;
    const u32 middle = mode == 0u ? argument(ctx, 2) : 0xFFFFFFFFu;
    const u32 third = argument(ctx, 3);
    // s0, s1 and ra: the stack is live during the calls.
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 object = call(rt, ctx, 0x08B0A5F0u, {self, mode});
    u32 answer = 0u;
    if (object != 0u) answer = call_virtual(rt, ctx, object, 0xF0u, {object, middle, third});
    give_pair(ctx, answer, answer);
}

} // namespace st_08ABE3A4_r2250
} // namespace gt::game

GT_DECOMP(0x08ABE3A4u, gt::game::st_08ABE3A4_r2250::func_08ABE3A4, gt::ReturnKind::Word);
GT_DECOMP(0x08AD3D7Cu, gt::game::st_08ABE3A4_r2250::func_08AD3D7C, gt::ReturnKind::Word);
GT_DECOMP(0x08B0A6E0u, gt::game::st_08ABE3A4_r2250::func_08B0A6E0, gt::ReturnKind::Word);
