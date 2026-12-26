// Structured rewrites of functions from 08C1CA2C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_08C1CA2C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C1CA2C;

// String compare of the string at argument 0 (length at data - 0xC) with the C string in argument 1: the memcmp of the
// common part, or the difference of the lengths when that is equal.
GT_FUNCTION(0x08C1CDCCu, func_08C1CDCC, Word, (Game &game, u32 string, u32 other)) {
    u32 result = 0u;
    Frame frame(game, 0x30u);
    const u32 data = word(game, string);
    const u32 length = word(game, data - 0xCu);
    put(game, frame.at(0u), length);
    const u32 other_length = gt_libc_strlen(game, other);
    put(game, frame.at(4u), other_length);
    const u32 shorter = word(game, other_length < length ? frame.at(4u) : frame.at(0u));
    const u32 difference = length - other_length;
    if ((result = gt_libc_memcmp(game, data, other, shorter)) == 0u) return difference;
    return result;
}

// Destructor of an object with holders at +4 and +8: sets its vtable, destroys +8, sets the base vtable, destroys +4.
GT_FUNCTION(0x08C1DD08u, func_08C1DD08, Word, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        put(game, object, 0x08CD1F18u);
        gt_core_holder_destroy(game, object + 8u);
        put(game, object, 0x08CD1F30u);
    }
    return gt_core_holder_destroy(game, object + 4u);
}

// Destructor of an object with holders at +4 and +8: sets its vtable, destroys +8, sets the base vtable, destroys +4.
GT_FUNCTION(0x08C1EB1Cu, func_08C1EB1C, Word, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        put(game, object, 0x08CD22B8u);
        gt_core_holder_destroy(game, object + 8u);
        put(game, object, 0x08CD1F30u);
    }
    return gt_core_holder_destroy(game, object + 4u);
}

// Lower bound of the signed key at argument 1 in the binary tree of argument 0 (root at +8; nodes: left +8, right +0xC,
// key +0x10). Gives the node, or the header (tree + 4) when every key is smaller.
GT_FUNCTION(0x08C1ED14u, func_08C1ED14, Word, (Game &game, u32 tree, u32 a1)) {
    u32 node = word(game, tree + 8u);
    u32 bound = tree + 4u;
    if (node != 0u) {
        const s32 key = s32_at(game, a1);
        do {
            if (s32_at(game, node + 0x10u) < key) {
                node = word(game, node + 0xCu);
            } else {
                bound = node;
                node = word(game, node + 8u);
            }
        } while (node != 0u);
    }
    return bound;
}

// Sets up the stack in argument 1 for the object in argument 0, then releases and pops entries while it holds more than
// object[+8] + stack[+0x48] of them. Gives 0.
GT_FUNCTION(0x08C1FB10u, func_08C1FB10, Word, (Game &game, u32 object, u32 stack)) {
    Frame frame(game, 0x20u);
    func_08A615B4(game, stack, 0u);
    func_08A615BC(game, stack, word(game, object + 0xCu));
    const u32 kept = word(game, object + 8u);
    for (;;) {
        const u32 top = word(game, stack + 0x28u);
        const s32 entries = signed_of(top - word(game, stack + 0x24u)) >> 2;
        const u32 limit = kept + word(game, stack + 0x48u);
        if (!(limit < static_cast<u32>(entries))) break;
        const u32 entry = word(game, top - 4u);
        call_virtual(game, entry, 0x10u, {entry, stack});
        call_virtual(game, entry, 4u, {entry});
        put(game, stack + 0x28u, word(game, stack + 0x28u) - 4u);
    }
    return 0u;
}

// Builds two temporary holders from argument 1 and object + 8 (argument 0), hands them to the virtual slots 0xC0 / 0xC4
// of the first one's object, stores the second through 0x08A61584 and destroys both.
GT_FUNCTION(0x08C20224u, func_08C20224, Word, (Game &game, u32 object, u32 context)) {
    Frame frame(game, 0x30u);
    const u32 source = frame.at(0u), result = frame.at(4u);
    const u32 found = func_08A6159C(game, context, 2u);
    func_08A76ABC(game, source, found);
    u32 target = word(game, source);
    if (target == 0u) gt_core_null_object_check(game);
    call_virtual(game, target, 0xC0u, {target, found});
    func_08A76AA0(game, result);
    func_08A7858C(game, result, object + 8u, 2u, found);
    target = word(game, source);
    if (target == 0u) gt_core_null_object_check(game);
    call_virtual(game, target, 0xC4u, {target, result});
    func_08A61584(game, context, result);
    gt_core_holder_destroy(game, result);
    return gt_core_holder_destroy(game, source);
}

// Builds temporaries from the key at object + 8 (argument 0) and the table of argument 1, stores the last one through
// 0x08A61584 and destroys them.
GT_FUNCTION(0x08C20838u, func_08C20838, Word, (Game &game, u32 a0, u32 context)) {
    const u32 key = a0 + 8u;
    Frame frame(game, 0x30u);
    const u32 lookup = frame.at(0u), result = frame.at(4u), holder = frame.at(8u);
    const u32 table = func_08A6158C(game, context);
    func_08A5D438(game, holder);
    const u32 owner = word(game, table);
    if (owner == 0u) gt_core_null_object_check(game);
    func_08A77148(game, owner, holder, key);
    func_08A759E0(game, lookup, key, 0u);
    func_08A7B0E8(game, result, lookup, table, holder);
    func_08A61584(game, context, result);
    gt_core_holder_destroy(game, result);
    func_08A69D68(game, lookup);
    return gt_core_holder_destroy(game, holder);
}

// When the owner's virtual slot 0xC (table offset 0x30) answers non-zero for argument 1, tail-calls 0x08A61DD4 with
// object[+8] (argument 0); otherwise gives 0.
GT_FUNCTION(0x08C217F4u, func_08C217F4, Word, (Game &game, u32 object, u32 context)) {
    u32 result = 0u;
    u32 value;
    {
        Frame frame(game, 0x10u);
        const u32 owner = word(game, func_08A6158C(game, context));
        if (owner == 0u) gt_core_null_object_check(game);
        if ((result = call_virtual(game, owner, 0x30u, {owner}).v0) == 0u) return result;
        value = word(game, object + 8u);
    }
    return func_08A61DD4(game, context, value);
}

// Fills a temporary holder (refreshed from the table of argument 1 when the owner's state +0x34 is 7 or more) and hands a
// copy of it, with object + 8 (argument 0), to 0x08C203C8.
GT_FUNCTION(0x08C21C84u, func_08C21C84, Word, (Game &game, u32 object, u32 context)) {
    Frame frame(game, 0x30u);
    const u32 copy = frame.at(0u), holder = frame.at(4u);
    func_08A76AA0(game, holder);
    const u32 owner = word(game, word(game, context + 0x34u) + 0x30u);
    if (owner == 0u) gt_core_null_object_check(game);
    if (s32_at(game, owner + 0x34u) >= 7) {
        const u32 table = func_08A6158C(game, context);
        if (table != holder) gt_core_holder_reset(game, holder, word(game, table));
    }
    const u32 target = func_08A61624(game, context);
    func_08A76ABC(game, copy, holder);
    func_08C203C8(game, target, object + 8u, copy);
    gt_core_holder_destroy(game, copy);
    return gt_core_holder_destroy(game, holder);
}

// Destructor of an object with holders at +4 and +8: sets its vtable, destroys +8, sets the base vtable, destroys +4.
GT_FUNCTION(0x08C28558u, func_08C28558, Word, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        put(game, object, 0x08CD4168u);
        gt_core_holder_destroy(game, object + 8u);
        put(game, object, 0x08CD1F30u);
    }
    return gt_core_holder_destroy(game, object + 4u);
}

} // namespace gt::game

GT_DECOMP(0x08C1CA2Cu, gt::game::st_08C1CA2C::func_08C1CA2C, gt::ReturnKind::Word);
