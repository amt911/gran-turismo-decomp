// Structured rewrites of functions from 0886B344 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0886B344 {

using namespace gt::game::structured;

namespace {

// Drops one use of the reference-counted string whose characters start at `text` (length at -0xC, count at -4).
// The empty string is shared and never counted; `allocator` is the stack byte handed to the deallocation.
static void release_string_716(Runtime &rt, AllegrexContext &ctx, u32 text, u32 allocator) {
    const u32 header = text - 0xCu;
    if (header == 0x08D75298u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B93554u, {header, allocator});
}

// Shared destructor body: the owner at +0x10 releases the block at +0x0C through its first virtual, then the base vtable is set.
static void destroy_owned_716(Runtime &rt, AllegrexContext &ctx, u32 object, u32 vtable) {
    GuestFrame frame(ctx, 0x10u);
    put(rt, object, vtable);
    const u32 owner = word(rt, object + 0x10u);
    if (owner != 0u) {
        call_virtual(rt, ctx, owner, 0u, {owner, word(rt, object + 0xCu)});
        put(rt, object + 0xCu, 0u);
        put(rt, object + 0x10u, 0u);
    }
    put(rt, object, 0x08CBF428u);
    give(ctx, 0x08CBF428u);
}

} // namespace

// Destructor (vtable 0x08CBF840) of the object in argument 0.
void func_0886FAF8(Runtime &rt, AllegrexContext &ctx) {
    destroy_owned_716(rt, ctx, argument(ctx, 0), 0x08CBF840u);
}

// Destructor (vtable 0x08CBF890) of the object in argument 0.
void func_0886FE50(Runtime &rt, AllegrexContext &ctx) {
    destroy_owned_716(rt, ctx, argument(ctx, 0), 0x08CBF890u);
}

// Destructor (vtable 0x08CBF8B8) of the object in argument 0.
void func_0886FFFC(Runtime &rt, AllegrexContext &ctx) {
    destroy_owned_716(rt, ctx, argument(ctx, 0), 0x08CBF8B8u);
}

// Destructor (vtable 0x08CBF8E0) of the object in argument 0.
void func_088701A8(Runtime &rt, AllegrexContext &ctx) {
    destroy_owned_716(rt, ctx, argument(ctx, 0), 0x08CBF8E0u);
}

} // namespace st_0886B344
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0886B344;

// Copies the two words at argument 1 to +0x74 and +0x78 of the object held at argument 0 + 4.
GT_FUNCTION(0x0886B344u, func_0886B344, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, a0 + 4u);
    const u32 second = word(game, a1 + 4u);
    const u32 first = word(game, a1);
    put(game, object + 0x78u, second);
    put(game, object + 0x74u, first);
}

// Clears (flag byte 0) or sets (only for bits 0 to 13) bit `index` of the bit table at +0x32C of the object held at argument 0 + 4.
GT_FUNCTION(0x0886B47Cu, func_0886B47C, Word, (Game &game, u32 self, s32 index, u32 a2)) {
    u32 result = 0u;
    const u32 enable = a2 & 0xFFu;
    const u32 bit = 1u << (index & 31);
    const u32 offset = static_cast<u32>(index >> 5) * 4u;
    if (enable == 0u) {
        const u32 address = word(game, self + 4u) + 0x32Cu + offset;
        const u32 bits = word(game, address) & ~bit;
        result = bits;
        put(game, address, bits);
        return result;
    }
    const u32 holder = word(game, self + 4u);
    if (index < 0 || index >= 14) return holder;
    const u32 address = holder + 0x32Cu + offset;
    const u32 bits = word(game, address) | bit;
    result = bits;
    put(game, address, bits);
    return result;
}

// Forwards to 0x0886B6F0 with (1, 0xFFFF).
GT_FUNCTION(0x0886B7D0u, func_0886B7D0, Word, (Game &game)) {
    return func_0886B6F0(game, 1u, 0xFFFFu);
}

// Forwards to 0x0886B6F0 with (0, 0xFFFF).
GT_FUNCTION(0x0886B7DCu, func_0886B7DC, Word, (Game &game)) {
    return func_0886B6F0(game, 0u, 0xFFFFu);
}

// Returns the word that 0x08B1FE38 points at for the object held at argument 0 + 4.
GT_FUNCTION(0x0886BC5Cu, func_0886BC5C, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    const u32 result = func_08B1FE38(game, word(game, self + 4u), a1);
    return word(game, result);
}

// (target, out, text): splits "before.after:rest" and asks 0x0886B9A4(target, before, after) for an object, whose virtual +0x28
// gets (object, out, rest or 0 when there is no ':'). Returns that answer, or 0 without text or object.
GT_FUNCTION(0x0886CBE8u, func_0886CBE8, Word, (Game &game, u32 target, u32 out, u32 text)) {
    Frame frame(game, 0x50u);
    u32 result = 0u;
    if (text == 0u) {
        return result;
    }
    const u32 whole = frame.at(8u);
    func_08B93CD8(game, whole, text, frame.at(4u));
    u32 colon = func_08B93BCC(game, whole, 0x3Au, 0u);
    const u32 dot = func_08B93BCC(game, whole, 0x2Eu, 0u);
    bool has_colon = true;
    if (colon == 0xFFFFFFFFu) {
        has_colon = false;
        colon = word(game, word(game, whole) - 0xCu);
    }
    u32 object;
    if (dot == 0xFFFFFFFFu || dot >= colon) {
        func_08B9479C(game, frame.at(0xCu), whole, 0u, colon);
        object = func_0886B9A4(game, target, word(game, frame.at(0xCu)), 0u);
        release_string_716(game.rt, game.ctx, word(game, frame.at(0xCu)), frame.at(3u));
    } else {
        func_08B9479C(game, frame.at(0xCu), whole, 0u, dot);
        const u32 start = dot + 1u;
        const u32 count = colon - dot - 1u;
        if (word(game, word(game, whole) - 0xCu) < start) {
            func_08B5AEDC(game, 0x08C9F728u);
        }
        func_08B9479C(game, frame.at(0x10u), whole, start, count);
        object = func_0886B9A4(game, target, word(game, frame.at(0xCu)), word(game, frame.at(0x10u)));
        release_string_716(game.rt, game.ctx, word(game, frame.at(0x10u)), frame.at(2u));
        release_string_716(game.rt, game.ctx, word(game, frame.at(0xCu)), frame.at(1u));
    }
    if (object != 0u) {
        const u32 vtable = word(game, object);
        const u32 method = word(game, vtable + 0x28u);
        u32 rest = 0u;
        if (has_colon) {
            rest = text + colon + 1u;
        }
        result = call_address(game, method, {object, out, rest}).v0;
    }
    release_string_716(game.rt, game.ctx, word(game, whole), frame.at(0u));
    return result;
}

// Updates the range block at argument 0 + 0x24 for the step in float argument 0. While lower (+0x14) <= upper (+0x1C) the value
// takes +0x10; otherwise it is interpolated from +8 to +0x10 by the (optionally cosine-eased) ratio raised through 0x08B67720.
GT_FUNCTION(0x08872054u, func_08872054, Void, (Game &game, u32 a0, float step)) {
    const u32 block = a0 + 0x24u;
    Frame frame(game, 0x20u);
    const float upper = float_at(game, block + 0x1Cu);
    const float lower = float_at(game, block + 0x14u);
    if (lower <= upper) {
        const u32 flags = word(game, block + 0x20u);
        const float target = float_at(game, block + 0x10u);
        put_float(game, block + 0x18u, target);
        put(game, block + 0x20u, with_bit_field(with_bit_field(flags, flags, 1u, 1u), 0u, 0u, 1u));
        return;
    }
    const u32 flags = word(game, block + 0x20u);
    float ratio = upper / lower;
    if (bit_field(flags, 2u, 1u) != 0u) {
        const float angle = (ratio - 0.5f) * float_of(0x40490FDBu);
        const float wave = func_08B66524(game, angle);
        ratio = (wave + 1.0f) * 0.5f;
    }
    const float exponent = float_at(game, block + 4u);
    const float start = float_at(game, block + 8u);
    const float weight = func_08B67720(game, ratio, exponent);
    const float span = float_at(game, block + 0x10u) - start;
    const u32 marked = flags | 2u;
    put(game, block + 0x20u, marked);
    const float next_upper = step + upper;
    put_float(game, block + 0x18u, start + psp_mul(weight, span));
    if ((marked & 1u) != 0u) put(game, block + 0x20u, marked & ~1u);
    else put_float(game, block + 0x1Cu, next_upper);
}

// Destructor (vtable 0x08CBFA98): 0x088740A8 on the block at +0x0C, the owner at +0x10 releases it, then 0x08B64654(object).
GT_FUNCTION(0x088741E4u, func_088741E4, Void, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        const u32 held = word(game, object + 0xCu);
        put(game, object, 0x08CBFA98u);
        func_088740A8(game, held);
        const u32 owner = word(game, object + 0x10u);
        if (owner != 0u) {
            call_virtual(game, owner, 0u, {owner, word(game, object + 0xCu)});
            put(game, object + 0x10u, 0u);
            put(game, object + 0xCu, 0u);
        }
        put(game, object, 0x08CBF428u);
    }
    func_08B64654(game, object);
}

} // namespace gt::game

GT_DECOMP(0x0886FAF8u, gt::game::st_0886B344::func_0886FAF8, gt::ReturnKind::Word);
GT_DECOMP(0x0886FE50u, gt::game::st_0886B344::func_0886FE50, gt::ReturnKind::Word);
GT_DECOMP(0x0886FFFCu, gt::game::st_0886B344::func_0886FFFC, gt::ReturnKind::Word);
GT_DECOMP(0x088701A8u, gt::game::st_0886B344::func_088701A8, gt::ReturnKind::Word);
