// Structured rewrites of functions from 08ABCBEC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ABCBEC {

using namespace gt::game::structured;

// Tail-calls the virtual +0x24 of *holder with (object, holder, low byte of flag) when both holder and *holder are set.
void func_08ABCBEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 flag = argument(ctx, 1) & 0xFFu;
    if (holder == 0u) return;
    const u32 object = word(rt, holder);
    give(ctx, object);
    if (object == 0u) return;
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + 0x24u);
    give(ctx, table);
    tail_call(ctx, method, {object, holder, flag});
}

// Tail-calls the virtual +0x40 of the global object at 0x08CFFAAC with the low byte of the argument.
void func_08ABCE94(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 0) & 0xFFu;
    const u32 object = word(rt, 0x08CFFAACu);
    const u32 table = word(rt, object);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0x40u), {object, value});
}

// Tail-calls the virtual +0x28 of the object (a0).
void func_08ABCFA8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 table = word(rt, object);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0x28u), {object});
}

// Calls the function of every node of the list (a0) with its argument; a node is {function, argument, next}.
void func_08ABD144(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    for (u32 node = argument(ctx, 0); node != 0u; node = word(rt, node + 8u)) {
        const u32 function = word(rt, node);
        call_pointer(rt, ctx, function, {word(rt, node + 4u)});
    }
}

// Passes on to 0x08ABE53C with the first argument (a0) sign-extended to 64 bits; a1 and a2 move up one place.
void func_08ABE38C(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    const u32 third = argument(ctx, 2);
    const u32 sign = static_cast<u32>(signed_of(value) >> 31);
    tail_call(ctx, 0x08ABE53Cu, {value, sign, second, third, second});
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
    call(rt, ctx, guest::snprintf, {buffer, size, 0x08CB467Cu, static_cast<u32>(decimals), low, high});
    const s32 length = signed_of(call(rt, ctx, guest::strlen, {buffer}));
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

// func_08ABE3A4 for a 32-bit number: sign-extends a0 to 64 bits and moves the other four arguments up one place.
void func_08ABE514(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 0);
    const u32 group = argument(ctx, 1);
    const u32 decimals = argument(ctx, 2);
    const u32 buffer = argument(ctx, 3);
    const u32 size = argument(ctx, 4);
    const u32 sign = static_cast<u32>(signed_of(value) >> 31);
    tail_call(ctx, 0x08ABE3A4u, {value, sign, group, decimals, buffer, size});
}

// Passes on to 0x08ABE53C with the first argument (a0) sign-extended to 64 bits; a1 and a2 move up one place.
void func_08ABE760(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    const u32 third = argument(ctx, 2);
    const u32 sign = static_cast<u32>(signed_of(value) >> 31);
    tail_call(ctx, 0x08ABE53Cu, {value, sign, second, third, second});
}

// Tail-calls the virtual +8 of the member object at +0x58, if there is one.
void func_08ABFA18(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0x58u);
    give(ctx, object);
    if (object == 0u) return;
    const u32 table = word(rt, object);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 8u), {object});
}

// Tail-calls the virtual +0xC of the member object at +0x58, if there is one.
void func_08ABFA3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0x58u);
    give(ctx, object);
    if (object == 0u) return;
    const u32 table = word(rt, object);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0xCu), {object});
}

// Calls the virtuals +0x48 and +0x44 of the object (a0), then ends in its virtual +0x28 with the float argument (f12).
void func_08ABFA60(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const float value = float_argument(ctx, 0);
    u32 method = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        call_virtual(rt, ctx, object, 0x48u, {object});
        call_virtual(rt, ctx, object, 0x44u, {object});
        method = word(rt, word(rt, object) + 0x28u);
    }
    call(rt, ctx, method, {object}, {value});
}

// Tail-calls the virtual +0xC of the object (a0).
void func_08ABFBD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 table = word(rt, object);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0xCu), {object});
}

} // namespace st_08ABCBEC
} // namespace gt::game

GT_DECOMP(0x08ABCBECu, gt::game::st_08ABCBEC::func_08ABCBEC, gt::ReturnKind::Word);
GT_DECOMP(0x08ABCE94u, gt::game::st_08ABCBEC::func_08ABCE94, gt::ReturnKind::Word);
GT_DECOMP(0x08ABCFA8u, gt::game::st_08ABCBEC::func_08ABCFA8, gt::ReturnKind::Word);
GT_DECOMP(0x08ABD144u, gt::game::st_08ABCBEC::func_08ABD144, gt::ReturnKind::Word);
GT_DECOMP(0x08ABE38Cu, gt::game::st_08ABCBEC::func_08ABE38C, gt::ReturnKind::Word);
GT_DECOMP(0x08ABE3A4u, gt::game::st_08ABCBEC::func_08ABE3A4, gt::ReturnKind::Word);
GT_DECOMP(0x08ABE514u, gt::game::st_08ABCBEC::func_08ABE514, gt::ReturnKind::Void);
GT_DECOMP(0x08ABE760u, gt::game::st_08ABCBEC::func_08ABE760, gt::ReturnKind::Word);
GT_DECOMP(0x08ABFA18u, gt::game::st_08ABCBEC::func_08ABFA18, gt::ReturnKind::Word);
GT_DECOMP(0x08ABFA3Cu, gt::game::st_08ABCBEC::func_08ABFA3C, gt::ReturnKind::Word);
GT_DECOMP(0x08ABFA60u, gt::game::st_08ABCBEC::func_08ABFA60, gt::ReturnKind::Word);
GT_DECOMP(0x08ABFBD8u, gt::game::st_08ABCBEC::func_08ABFBD8, gt::ReturnKind::Word);
