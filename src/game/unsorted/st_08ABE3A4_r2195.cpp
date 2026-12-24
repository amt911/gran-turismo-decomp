// Structured rewrites of functions from 08ABE3A4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ABE3A4_r2195 {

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
    // The buffer can reach into this frame, so the saved registers must be where the original keeps them.
    const Saved saved(rt, ctx, frame, {{19u, 0x8Cu}, {18u, 0x88u}, {17u, 0x84u}, {31u, 0x90u}, {16u, 0x80u}});
    call(rt, ctx, 0x08B3767Cu, {buffer, size, 0x08CB467Cu, static_cast<u32>(decimals), low, high});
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

// Takes the first free 0x60B0-byte entry (byte +0x38 clear) from the 0x08D41AD0 table, initialises it from the arguments
// (owner, param_1, mode, param_3, t0-t3, stack_arg) and the mode's flag pair, and answers its +4 word; an unknown mode or
// a full table reports through 0x08AD83B8 and answers -1.
void func_08AED688(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 param_1 = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 param_3 = argument(ctx, 3);
    const u32 value_t0 = argument(ctx, 4);
    const u32 value_t1 = argument(ctx, 5);
    const u32 value_t2 = argument(ctx, 6);
    const u32 value_t3 = argument(ctx, 7);
    GuestFrame frame(ctx, 0x40u);
    const u32 stack_arg = word(rt, frame.at(0x40u));
    // The fifth argument of the report is the mode for an unknown one; a full table leaves the function's own there.
    const auto fail = [&](u32 line, u32 message, u32 detail) {
        if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u) {
            call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C91F50u, line, message, detail, value_t1, value_t2, value_t3});
        }
        give(ctx, 0xFFFFFFFFu);
    };
    u32 flags;
    u32 extra;
    if (mode == 0x34u || mode == 0x42u || mode == 0x69u || mode == 0x84u) {
        flags = 0x1001u;
        extra = 0x2000u;
    } else if (mode == 0x20u || mode == 0x30u || mode == 0x40u || mode == 0x60u || mode == 0x80u || mode == 0xA0u ||
               mode == 0xC0u || mode == 0x100u || mode == 0x140u || mode == 0x160u) {
        flags = 0x1000u;
        extra = 0x4000u;
    } else {
        fail(0x968u, 0x08C92304u, mode);
        return;
    }
    put(rt, frame.at(0u), flags);
    put(rt, frame.at(4u), extra);
    const u32 count = word(rt, 0x08D41AD0u + 0x47Cu);
    if (signed_of(count) <= 0) {
        fail(0x975u, 0x08C92320u, value_t0);
        return;
    }
    u32 entry = word(rt, 0x08D41AD0u + 0x478u);
    u32 found = 0u;
    for (u32 index = 0u; index < count; ++index) {
        const u32 occupied = u8_at(rt, entry + 0x38u);
        found = entry;
        entry += 0x60B0u;
        if (occupied == 0u) break;
        if (index + 1u == count) {
            fail(0x975u, 0x08C92320u, value_t0);
            return;
        }
    }
    put(rt, found + 8u, owner);
    call(rt, ctx, 0x08AE0BACu, {owner, 0u, 0u, 0u, 0u, found + 0xCu});
    put(rt, found + 0x20u, value_t0);
    put(rt, found + 0x24u, value_t1);
    put(rt, found + 0x28u, value_t2);
    put8(rt, found + 0x38u, 0u);
    put16(rt, found + 0x30u, word(rt, frame.at(0u)));
    put16(rt, found + 0x32u, mode);
    put8(rt, found + 0x35u, param_3);
    put8(rt, found + 0x36u, param_1);
    put8(rt, found + 0x3Eu, value_t3);
    put16(rt, found + 0x42u, 0x1000u);
    put(rt, found + 0x2Cu, 0xFFFFFFFFu);
    put8(rt, found + 0x34u, 0xFFu);
    put8(rt, found + 0x37u, 0u);
    put8(rt, found + 0x39u, 0u);
    put8(rt, found + 0x3Au, 0u);
    put8(rt, found + 0x3Bu, 0u);
    put8(rt, found + 0x3Cu, 0u);
    put8(rt, found + 0x3Du, 0u);
    put16(rt, found + 0x40u, 0x1000u);
    if (signed_of(stack_arg) < 0) {
        put(rt, found + 0x2084u, (found + 0x83u) & ~0x3Fu);
        put(rt, found + 0x2088u, 0x2000u);
        put(rt, found + 0x208Cu, 0xFFFFFFFFu);
    } else {
        call(rt, ctx, 0x08ADA4D8u, {stack_arg});
        put(rt, found + 0x208Cu, stack_arg);
        call(rt, ctx, 0x08ADA644u, {stack_arg, 0x40u, 0x40u});
        const u32 first = call(rt, ctx, 0x08ADA6E8u, {stack_arg});
        put(rt, found + 0x2084u, first);
        const u32 second = call(rt, ctx, 0x08ADA718u, {stack_arg});
        put(rt, found + 0x2088u, second);
    }
    put(rt, found + 0x209Cu, 0u);
    put(rt, found + 0x2098u, word(rt, frame.at(4u)));
    put(rt, found + 0x60A8u, 0u);
    put(rt, found + 0x60ACu, 0u);
    put16(rt, found + 0x60A4u, 0x1000u);
    put8(rt, found + 0x38u, 1u);
    put(rt, found + 0x2090u, 0u);
    put(rt, found + 0x2094u, 0u);
    put16(rt, found + 0x60A6u, 0u);
    call(rt, ctx, 0x08C7AA08u, {word(rt, found + 0x18u), 1u});
    give(ctx, word(rt, found + 4u));
}

} // namespace st_08ABE3A4_r2195
} // namespace gt::game

GT_DECOMP(0x08ABE3A4u, gt::game::st_08ABE3A4_r2195::func_08ABE3A4, gt::ReturnKind::Word);
GT_DECOMP(0x08AED688u, gt::game::st_08ABE3A4_r2195::func_08AED688, gt::ReturnKind::Word);
