// Structured rewrites of functions from 08C1CA2C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C1CA2C {

using namespace gt::game::structured;

namespace {

// The 6-bit value of a Base64 character (signed table; -1 when it is not in the alphabet).
static s32 base64_digit_888(Runtime &rt, s32 character) {
    return s8_at(rt, 0x08CE129Cu + static_cast<u32>(character));
}

} // namespace

// Base64 decode (argument 1 = output, 2 = text, 3 = its length; argument 0 is not read), with '=' padding in the last
// quad. Gives the number of bytes written, or -1.
void func_08C1CA2C(Runtime &rt, AllegrexContext &ctx) {
    u32 output = argument(ctx, 1);
    u32 input = argument(ctx, 2);
    u32 remaining = argument(ctx, 3);
    u32 written = 0u;
    constexpr u32 failed = 0xFFFFFFFFu;
    while (remaining >= 5u) {
        const s32 first = base64_digit_888(rt, s8_at(rt, input));
        if (first == -1) return give(ctx, failed);
        const s32 second = base64_digit_888(rt, s8_at(rt, input + 1u));
        if (second == -1) return give(ctx, failed);
        const s32 third = base64_digit_888(rt, s8_at(rt, input + 2u));
        if (third == -1) return give(ctx, failed);
        const s32 fourth = base64_digit_888(rt, s8_at(rt, input + 3u));
        if (fourth == -1) return give(ctx, failed);
        const u32 bits = static_cast<u32>(first) << 18 | static_cast<u32>(second) << 12 | static_cast<u32>(third) << 6 |
                         static_cast<u32>(fourth);
        put8(rt, output, bits >> 16);
        put8(rt, output + 1u, bits >> 8);
        put8(rt, output + 2u, bits);
        remaining -= 4u;
        input += 4u;
        written += 3u;
        output += 3u;
    }
    if (remaining != 4u) return give(ctx, failed);
    const s32 first = base64_digit_888(rt, s8_at(rt, input));
    if (first == -1) return give(ctx, failed);
    const s32 second = base64_digit_888(rt, s8_at(rt, input + 1u));
    if (second == -1) return give(ctx, failed);
    u32 bits = static_cast<u32>(first) << 18 | static_cast<u32>(second) << 12;
    u32 count = 3u;
    const s32 third_char = s8_at(rt, input + 2u);
    if (third_char == '=') {
        if (s8_at(rt, input + 3u) != '=') return give(ctx, failed);
        count = 1u;
    } else {
        const s32 third = base64_digit_888(rt, third_char);
        if (third == -1) return give(ctx, failed);
        const s32 fourth_char = s8_at(rt, input + 3u);
        bits |= static_cast<u32>(third) << 6;
        if (fourth_char == '=') {
            count = 2u;
        } else {
            const s32 fourth = base64_digit_888(rt, fourth_char);
            if (fourth == -1) return give(ctx, failed);
            bits |= static_cast<u32>(fourth);
        }
    }
    put8(rt, output, bits >> 16);
    if (count != 1u) {
        put8(rt, output + 1u, bits >> 8);
        if (count != 2u) put8(rt, output + 2u, bits);
    }
    give(ctx, written + count);
}

// String compare of the string at argument 0 (length at data - 0xC) with the C string in argument 1: the memcmp of the
// common part, or the difference of the lengths when that is equal.
void func_08C1CDCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 other = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 data = word(rt, string);
    const u32 length = word(rt, data - 0xCu);
    put(rt, frame.at(0u), length);
    const u32 other_length = call(rt, ctx, guest::strlen, {other});
    put(rt, frame.at(4u), other_length);
    const u32 shorter = word(rt, other_length < length ? frame.at(4u) : frame.at(0u));
    const u32 difference = length - other_length;
    if (call(rt, ctx, guest::memcmp, {data, other, shorter}) == 0u) give(ctx, difference);
}

// Destroys the 8-byte entries [first, last): the holder at +4, then the reference-counted string at +0 (the shared empty
// one is left alone).
void func_08C1DA0C(Runtime &rt, AllegrexContext &ctx) {
    u32 entry = argument(ctx, 0);
    const u32 last = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    if (entry == last) return;
    do {
        call(rt, ctx, guest::holder_destroy, {entry + 4u});
        const u32 text = word(rt, entry);
        give(ctx, text);
        entry += 8u;
        const u32 header = text - 0xCu;
        if (header != 0x08D74FD0u) {
            const u32 uses = call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu});
            if (signed_of(uses) <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
        }
    } while (last != entry);
}

// Destructor of an object with holders at +4 and +8: sets its vtable, destroys +8, sets the base vtable, destroys +4.
void func_08C1DD08(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, object, 0x08CD1F18u);
        give(ctx, 0x08CD1F18u);
        call(rt, ctx, guest::holder_destroy, {object + 8u});
        put(rt, object, 0x08CD1F30u);
        give(ctx, 0x08CD1F30u);
    }
    tail_call(ctx, guest::holder_destroy, {object + 4u});
}

// Destructor of an object with holders at +4 and +8: sets its vtable, destroys +8, sets the base vtable, destroys +4.
void func_08C1EB1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, object, 0x08CD22B8u);
        give(ctx, 0x08CD22B8u);
        call(rt, ctx, guest::holder_destroy, {object + 8u});
        put(rt, object, 0x08CD1F30u);
        give(ctx, 0x08CD1F30u);
    }
    tail_call(ctx, guest::holder_destroy, {object + 4u});
}

// Lower bound of the signed key at argument 1 in the binary tree of argument 0 (root at +8; nodes: left +8, right +0xC,
// key +0x10). Gives the node, or the header (tree + 4) when every key is smaller.
void func_08C1ED14(Runtime &rt, AllegrexContext &ctx) {
    const u32 tree = argument(ctx, 0);
    u32 node = word(rt, tree + 8u);
    u32 bound = tree + 4u;
    if (node != 0u) {
        const s32 key = s32_at(rt, argument(ctx, 1));
        do {
            if (s32_at(rt, node + 0x10u) < key) {
                node = word(rt, node + 0xCu);
            } else {
                bound = node;
                node = word(rt, node + 8u);
            }
        } while (node != 0u);
    }
    give(ctx, bound);
}

// Sets up the stack in argument 1 for the object in argument 0, then releases and pops entries while it holds more than
// object[+8] + stack[+0x48] of them. Gives 0.
void func_08C1FB10(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 stack = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08A615B4u, {stack, 0u});
    call(rt, ctx, 0x08A615BCu, {stack, word(rt, object + 0xCu)});
    const u32 kept = word(rt, object + 8u);
    for (;;) {
        const u32 top = word(rt, stack + 0x28u);
        const s32 entries = signed_of(top - word(rt, stack + 0x24u)) >> 2;
        const u32 limit = kept + word(rt, stack + 0x48u);
        if (!(limit < static_cast<u32>(entries))) break;
        const u32 entry = word(rt, top - 4u);
        call_virtual(rt, ctx, entry, 0x10u, {entry, stack});
        call_virtual(rt, ctx, entry, 4u, {entry});
        put(rt, stack + 0x28u, word(rt, stack + 0x28u) - 4u);
    }
    give(ctx, 0u);
}

// Builds two temporary holders from argument 1 and object + 8 (argument 0), hands them to the virtual slots 0xC0 / 0xC4
// of the first one's object, stores the second through 0x08A61584 and destroys both.
void func_08C20224(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 context = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 source = frame.at(0u), result = frame.at(4u);
    const u32 found = call(rt, ctx, 0x08A6159Cu, {context, 2u});
    call(rt, ctx, 0x08A76ABCu, {source, found});
    u32 target = word(rt, source);
    if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CB0284u});
    call_virtual(rt, ctx, target, 0xC0u, {target, found});
    call(rt, ctx, 0x08A76AA0u, {result});
    call(rt, ctx, 0x08A7858Cu, {result, object + 8u, 2u, found});
    target = word(rt, source);
    if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CB0284u});
    call_virtual(rt, ctx, target, 0xC4u, {target, result});
    call(rt, ctx, 0x08A61584u, {context, result});
    call(rt, ctx, guest::holder_destroy, {result});
    call(rt, ctx, guest::holder_destroy, {source});
}

// Builds temporaries from the key at object + 8 (argument 0) and the table of argument 1, stores the last one through
// 0x08A61584 and destroys them.
void func_08C20838(Runtime &rt, AllegrexContext &ctx) {
    const u32 key = argument(ctx, 0) + 8u;
    const u32 context = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 lookup = frame.at(0u), result = frame.at(4u), holder = frame.at(8u);
    const u32 table = call(rt, ctx, 0x08A6158Cu, {context});
    call(rt, ctx, 0x08A5D438u, {holder});
    const u32 owner = word(rt, table);
    if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08CB0284u});
    call(rt, ctx, 0x08A77148u, {owner, holder, key});
    call(rt, ctx, 0x08A759E0u, {lookup, key, 0u});
    call(rt, ctx, 0x08A7B0E8u, {result, lookup, table, holder});
    call(rt, ctx, 0x08A61584u, {context, result});
    call(rt, ctx, guest::holder_destroy, {result});
    call(rt, ctx, 0x08A69D68u, {lookup});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// When the owner's virtual slot 0xC (table offset 0x30) answers non-zero for argument 1, tail-calls 0x08A61DD4 with
// object[+8] (argument 0); otherwise gives 0.
void func_08C217F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 context = argument(ctx, 1);
    u32 value;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 owner = word(rt, call(rt, ctx, 0x08A6158Cu, {context}));
        if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08CB0284u});
        if (call_virtual(rt, ctx, owner, 0x30u, {owner}) == 0u) return;
        value = word(rt, object + 8u);
    }
    tail_call(ctx, 0x08A61DD4u, {context, value});
}

// Fills a temporary holder (refreshed from the table of argument 1 when the owner's state +0x34 is 7 or more) and hands a
// copy of it, with object + 8 (argument 0), to 0x08C203C8.
void func_08C21C84(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 context = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 copy = frame.at(0u), holder = frame.at(4u);
    call(rt, ctx, 0x08A76AA0u, {holder});
    const u32 owner = word(rt, word(rt, context + 0x34u) + 0x30u);
    if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08CB02A4u});
    if (s32_at(rt, owner + 0x34u) >= 7) {
        const u32 table = call(rt, ctx, 0x08A6158Cu, {context});
        if (table != holder) call(rt, ctx, guest::holder_reset, {holder, word(rt, table)});
    }
    const u32 target = call(rt, ctx, 0x08A61624u, {context});
    call(rt, ctx, 0x08A76ABCu, {copy, holder});
    call(rt, ctx, 0x08C203C8u, {target, object + 8u, copy});
    call(rt, ctx, guest::holder_destroy, {copy});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Destructor of an object with holders at +4 and +8: sets its vtable, destroys +8, sets the base vtable, destroys +4.
void func_08C28558(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, object, 0x08CD4168u);
        give(ctx, 0x08CD4168u);
        call(rt, ctx, guest::holder_destroy, {object + 8u});
        put(rt, object, 0x08CD1F30u);
        give(ctx, 0x08CD1F30u);
    }
    tail_call(ctx, guest::holder_destroy, {object + 4u});
}

} // namespace st_08C1CA2C
} // namespace gt::game

GT_DECOMP(0x08C1CA2Cu, gt::game::st_08C1CA2C::func_08C1CA2C, gt::ReturnKind::Word);
GT_DECOMP(0x08C1CDCCu, gt::game::st_08C1CA2C::func_08C1CDCC, gt::ReturnKind::Word);
GT_DECOMP(0x08C1DA0Cu, gt::game::st_08C1CA2C::func_08C1DA0C, gt::ReturnKind::Word);
GT_DECOMP(0x08C1DD08u, gt::game::st_08C1CA2C::func_08C1DD08, gt::ReturnKind::Word);
GT_DECOMP(0x08C1EB1Cu, gt::game::st_08C1CA2C::func_08C1EB1C, gt::ReturnKind::Word);
GT_DECOMP(0x08C1ED14u, gt::game::st_08C1CA2C::func_08C1ED14, gt::ReturnKind::Word);
GT_DECOMP(0x08C1FB10u, gt::game::st_08C1CA2C::func_08C1FB10, gt::ReturnKind::Word);
GT_DECOMP(0x08C20224u, gt::game::st_08C1CA2C::func_08C20224, gt::ReturnKind::Word);
GT_DECOMP(0x08C20838u, gt::game::st_08C1CA2C::func_08C20838, gt::ReturnKind::Word);
GT_DECOMP(0x08C217F4u, gt::game::st_08C1CA2C::func_08C217F4, gt::ReturnKind::Word);
GT_DECOMP(0x08C21C84u, gt::game::st_08C1CA2C::func_08C21C84, gt::ReturnKind::Word);
GT_DECOMP(0x08C28558u, gt::game::st_08C1CA2C::func_08C28558, gt::ReturnKind::Word);
