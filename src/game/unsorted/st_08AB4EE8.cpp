// Structured rewrites of functions from 08AB4EE8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AB4EE8 {

using namespace gt::game::structured;

// Initialiser for the object at self: formats 0x08CB3E70 into a text, passes it to the object's virtual +0x108, releases the
// text, stores a fresh handle at +0x38 (retaining it, releasing the old one), then registers two callbacks (0x08B87108).
// Returns what the last 0x08B87108 call returns.
void func_08AB4EE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 text = frame.at(4u);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CB3E70u, frame.at(1u)});
    const u32 vtable = word(rt, self);
    const u32 method = word(rt, vtable + 0x108u);
    call_pointer(rt, ctx, method, {self, text});
    const u32 data = word(rt, frame.at(4u));
    if (data - 0xCu != 0x08D74FD0u && static_cast<s32>(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {data - 0xCu, frame.at(0u)});
    }
    const u32 handle = call(rt, ctx, 0x08A76A94u);
    if (handle != 0u) call(rt, ctx, 0x08A5BA08u, {handle});
    const u32 old = word(rt, self + 0x38u);
    if (old != 0u) call(rt, ctx, 0x08A5B930u, {old});
    put(rt, self + 0x38u, handle);
    call(rt, ctx, 0x08B87108u, {self, 0x08CB3E78u, 0x08AB4E18u});
    call(rt, ctx, 0x08B87108u, {self, 0x08CB3E80u, 0x08AB4CECu});
}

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
    call(rt, ctx, 0x08B3767Cu, {frame.at(0x80u), size, 0x08CB467Cu, static_cast<u32>(decimals), low, high});
    const s32 length = signed_of(call(rt, ctx, 0x08B35F60u, {buffer}));
    put8(rt, frame.at(0x7Fu), 0u);
    s32 position = 0x7E;
    if (length > 0) {
        u32 source = buffer + static_cast<u32>(length) - 1u;
        s32 index = 1 - decimals;
        s32 copied = 0;
        do {
            put8(rt, frame.at(static_cast<u32>(position)), u8_at(rt, source));
            ++copied;
            s32 next = position - 1;
            if (copied < length && s8_at(rt, source - 1u) != '-') {
                if (decimals != 0 && decimals == copied) {
                    put8(rt, frame.at(static_cast<u32>(next)), '.');
                    next = position - 2;
                } else if (group != 0 && remainder(index, group) == 0) {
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
}

// Takes the first free one of six 0x1C-byte slots at 0x08CFFD90, fills it from request (a0) and extra (a1), starts
// it through 0x08B28C74 and returns its first word; when all are busy, calls 0x08B1B92C(request, &{0, 0x3000}, extra, 0).
void func_08AC79B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 request = argument(ctx, 0);
    const u32 extra = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    for (u32 index = 0u; index != 6u; ++index) {
        const u32 slot = 0x08CFFD90u + index * 0x1Cu;
        const u32 lock = word(rt, slot + 8u);
        call(rt, ctx, 0x08B34888u, {lock});
        if (u8_at(rt, slot + 0x0Du) != 0u) {
            call(rt, ctx, 0x08B34B24u, {lock});
            continue;
        }
        put8(rt, slot + 0x0Du, 1u);
        const u32 first = word(rt, request);
        const u32 second = word(rt, request + 4u);
        const u32 target = word(rt, slot + 4u);
        put(rt, slot + 0x10u, first);
        put(rt, slot + 0x14u, second);
        put(rt, slot + 0x18u, extra);
        call(rt, ctx, 0x08B28C74u, {target});
        call(rt, ctx, 0x08B34B24u, {lock});
        give(ctx, word(rt, slot));
        return;
    }
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0x3000u);
    call(rt, ctx, 0x08B1B92Cu, {request, frame.at(0u), extra, 0u});
}

// a0 = holder of an object pointer, a1 = buffer, a2 = length: with a null object returns 0x80001002 (v0 = 0, v1 = a0),
// otherwise tail-calls 0x08ACA378(object, [holder+4], buffer, length).
void func_08ACA438(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 object = word(rt, holder);
    if (object == 0u) {
        give_pair(ctx, 0x80001002u, holder);
        return;
    }
    const u32 extra = word(rt, holder + 4u);
    give(ctx, object);  // v0 still holds the object the tail call jumps through
    tail_call(ctx, 0x08ACA378u, {object, extra, argument(ctx, 1), argument(ctx, 2)});
}

// Initialises the object self (a0): takes the global lock at 0x08D69170, reads the record through 0x08ACB910(self, frame),
// and on success sets frame+0x30 = 1 and calls 0x08ACBC78(self, frame). Returns 1, or 0 when the record is not ready.
void func_08ACBFF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x60u);
    if (call(rt, ctx, 0x08B319A4u, {0x08D69170u}) != 0u) {
        call(rt, ctx, 0x08ACB910u, {self, frame.at(0u)});
        if (given(ctx) != 0u) {
            put(rt, frame.at(0x30u), 1u);
            call(rt, ctx, 0x08ACBC78u, {self, frame.at(0u)});
            return;  // v0 is the result of the call
        }
        give(ctx, 0u);
        return;
    }
    if (call(rt, ctx, 0x08B327ACu, {0x08D69170u, 1u}) == 0u) give(ctx, 0u);
}

} // namespace st_08AB4EE8
} // namespace gt::game

GT_DECOMP(0x08AB4EE8u, gt::game::st_08AB4EE8::func_08AB4EE8, gt::ReturnKind::Word);
GT_DECOMP(0x08ABE3A4u, gt::game::st_08AB4EE8::func_08ABE3A4, gt::ReturnKind::Word);
GT_DECOMP(0x08AC79B0u, gt::game::st_08AB4EE8::func_08AC79B0, gt::ReturnKind::Word);
GT_DECOMP(0x08ACA438u, gt::game::st_08AB4EE8::func_08ACA438, gt::ReturnKind::Word);
GT_DECOMP(0x08ACBFF0u, gt::game::st_08AB4EE8::func_08ACBFF0, gt::ReturnKind::Word);
