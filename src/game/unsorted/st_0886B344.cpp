// Structured rewrites of functions from 0886B344 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Copies the two words at argument 1 to +0x74 and +0x78 of the object held at argument 0 + 4.
void func_0886B344(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 4u);
    const u32 second = word(rt, argument(ctx, 1) + 4u);
    const u32 first = word(rt, argument(ctx, 1));
    put(rt, object + 0x78u, second);
    put(rt, object + 0x74u, first);
    give(ctx, second);
}

// Clears (flag byte 0) or sets (only for bits 0 to 13) bit `index` of the bit table at +0x32C of the object held at argument 0 + 4.
void func_0886B47C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const s32 index = signed_of(argument(ctx, 1));
    const u32 enable = argument(ctx, 2) & 0xFFu;
    const u32 bit = 1u << (index & 31);
    const u32 offset = static_cast<u32>(index >> 5) * 4u;
    if (enable == 0u) {
        const u32 address = word(rt, self + 4u) + 0x32Cu + offset;
        const u32 bits = word(rt, address) & ~bit;
        give(ctx, bits);
        put(rt, address, bits);
        return;
    }
    const u32 holder = word(rt, self + 4u);
    give(ctx, holder);
    if (index < 0 || index >= 14) return;
    const u32 address = holder + 0x32Cu + offset;
    const u32 bits = word(rt, address) | bit;
    give(ctx, bits);
    put(rt, address, bits);
}

// Forwards to 0x0886B6F0 with (1, 0xFFFF).
void func_0886B7D0(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0886B6F0u, {1u, 0xFFFFu});
}

// Forwards to 0x0886B6F0 with (0, 0xFFFF).
void func_0886B7DC(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0886B6F0u, {0u, 0xFFFFu});
}

// Returns the word that 0x08B1FE38 points at for the object held at argument 0 + 4.
void func_0886BC5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 result = call(rt, ctx, 0x08B1FE38u, {word(rt, self + 4u)});
    give(ctx, word(rt, result));
}

// (target, out, text): splits "before.after:rest" and asks 0x0886B9A4(target, before, after) for an object, whose virtual +0x28
// gets (object, out, rest or 0 when there is no ':'). Returns that answer, or 0 without text or object.
void func_0886CBE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 text = argument(ctx, 2);
    GuestFrame frame(ctx, 0x50u);
    u32 result = 0u;
    if (text == 0u) {
        give(ctx, result);
        return;
    }
    const u32 whole = frame.at(8u);
    call(rt, ctx, 0x08B93CD8u, {whole, text, frame.at(4u)});
    u32 colon = call(rt, ctx, 0x08B93BCCu, {whole, 0x3Au, 0u});
    const u32 dot = call(rt, ctx, 0x08B93BCCu, {whole, 0x2Eu, 0u});
    bool has_colon = true;
    if (colon == 0xFFFFFFFFu) {
        has_colon = false;
        colon = word(rt, word(rt, whole) - 0xCu);
    }
    u32 object;
    if (dot == 0xFFFFFFFFu || dot >= colon) {
        call(rt, ctx, 0x08B9479Cu, {frame.at(0xCu), whole, 0u, colon});
        object = call(rt, ctx, 0x0886B9A4u, {target, word(rt, frame.at(0xCu)), 0u});
        release_string_716(rt, ctx, word(rt, frame.at(0xCu)), frame.at(3u));
    } else {
        call(rt, ctx, 0x08B9479Cu, {frame.at(0xCu), whole, 0u, dot});
        const u32 start = dot + 1u;
        const u32 count = colon - dot - 1u;
        if (word(rt, word(rt, whole) - 0xCu) < start) {
            call(rt, ctx, 0x08B5AEDCu, {0x08C9F728u, 0u, start, count});
        }
        call(rt, ctx, 0x08B9479Cu, {frame.at(0x10u), whole, start, count});
        object = call(rt, ctx, 0x0886B9A4u, {target, word(rt, frame.at(0xCu)), word(rt, frame.at(0x10u))});
        release_string_716(rt, ctx, word(rt, frame.at(0x10u)), frame.at(2u));
        release_string_716(rt, ctx, word(rt, frame.at(0xCu)), frame.at(1u));
    }
    if (object != 0u) {
        const u32 vtable = word(rt, object);
        const u32 method = word(rt, vtable + 0x28u);
        u32 rest = 0u;
        give(ctx, vtable);
        if (has_colon) {
            give(ctx, text + colon);
            rest = text + colon + 1u;
        }
        result = call(rt, ctx, method, {object, out, rest});
    }
    release_string_716(rt, ctx, word(rt, whole), frame.at(0u));
    give(ctx, result);
}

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

// Updates the range block at argument 0 + 0x24 for the step in float argument 0. While lower (+0x14) <= upper (+0x1C) the value
// takes +0x10; otherwise it is interpolated from +8 to +0x10 by the (optionally cosine-eased) ratio raised through 0x08B67720.
void func_08872054(Runtime &rt, AllegrexContext &ctx) {
    const u32 block = argument(ctx, 0) + 0x24u;
    const float step = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const float upper = float_at(rt, block + 0x1Cu);
    const float lower = float_at(rt, block + 0x14u);
    if (lower <= upper) {
        const u32 flags = word(rt, block + 0x20u);
        const float target = float_at(rt, block + 0x10u);
        put_float(rt, block + 0x18u, target);
        put(rt, block + 0x20u, with_bit_field(with_bit_field(flags, flags, 1u, 1u), 0u, 0u, 1u));
        give(ctx, flags);
        return;
    }
    const u32 flags = word(rt, block + 0x20u);
    float ratio = upper / lower;
    if (bit_field(flags, 2u, 1u) != 0u) {
        const float angle = (ratio - 0.5f) * float_of(0x40490FDBu);
        const float wave = call_float(rt, ctx, 0x08B66524u, {}, {angle});
        ratio = (wave + 1.0f) * 0.5f;
    }
    const float exponent = float_at(rt, block + 4u);
    const float start = float_at(rt, block + 8u);
    const float weight = call_float(rt, ctx, 0x08B67720u, {}, {ratio, exponent});
    const float span = float_at(rt, block + 0x10u) - start;
    const u32 marked = flags | 2u;
    put(rt, block + 0x20u, marked);
    const float next_upper = step + upper;
    put_float(rt, block + 0x18u, start + psp_mul(weight, span));
    if ((marked & 1u) != 0u) put(rt, block + 0x20u, marked & ~1u);
    else put_float(rt, block + 0x1Cu, next_upper);
    give(ctx, marked & 1u);
}

// Destructor (vtable 0x08CBFA98): 0x088740A8 on the block at +0x0C, the owner at +0x10 releases it, then 0x08B64654(object).
void func_088741E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 held = word(rt, object + 0xCu);
        put(rt, object, 0x08CBFA98u);
        call(rt, ctx, 0x088740A8u, {held});
        const u32 owner = word(rt, object + 0x10u);
        if (owner != 0u) {
            call_virtual(rt, ctx, owner, 0u, {owner, word(rt, object + 0xCu)});
            put(rt, object + 0x10u, 0u);
            put(rt, object + 0xCu, 0u);
        }
        put(rt, object, 0x08CBF428u);
        give(ctx, 0x08CBF428u);
    }
    tail_call(ctx, 0x08B64654u, {object});
}

} // namespace st_0886B344
} // namespace gt::game

GT_DECOMP(0x0886B344u, gt::game::st_0886B344::func_0886B344, gt::ReturnKind::Word);
GT_DECOMP(0x0886B47Cu, gt::game::st_0886B344::func_0886B47C, gt::ReturnKind::Word);
GT_DECOMP(0x0886B7D0u, gt::game::st_0886B344::func_0886B7D0, gt::ReturnKind::Word);
GT_DECOMP(0x0886B7DCu, gt::game::st_0886B344::func_0886B7DC, gt::ReturnKind::Word);
GT_DECOMP(0x0886BC5Cu, gt::game::st_0886B344::func_0886BC5C, gt::ReturnKind::Word);
GT_DECOMP(0x0886CBE8u, gt::game::st_0886B344::func_0886CBE8, gt::ReturnKind::Word);
GT_DECOMP(0x0886FAF8u, gt::game::st_0886B344::func_0886FAF8, gt::ReturnKind::Word);
GT_DECOMP(0x0886FE50u, gt::game::st_0886B344::func_0886FE50, gt::ReturnKind::Word);
GT_DECOMP(0x0886FFFCu, gt::game::st_0886B344::func_0886FFFC, gt::ReturnKind::Word);
GT_DECOMP(0x088701A8u, gt::game::st_0886B344::func_088701A8, gt::ReturnKind::Word);
GT_DECOMP(0x08872054u, gt::game::st_0886B344::func_08872054, gt::ReturnKind::Word);
GT_DECOMP(0x088741E4u, gt::game::st_0886B344::func_088741E4, gt::ReturnKind::Word);
