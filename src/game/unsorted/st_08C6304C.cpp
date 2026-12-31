// Structured rewrites of functions from 08C6304C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C6304C {

using namespace gt::game::structured;

namespace {

// Drops one use of the reference-counted string whose characters start at `data`; the last use frees it (`scratch`: the
// stack byte handed to the deallocation). The shared empty string is left alone.
static void release_string_zr905(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 header = data - 0xCu;
    if (header == &g_empty_string_rep) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08C74884u, {header, scratch});
}

} // namespace

// Fills the cached number-punctuation data of `self` (argument 0) from the facet of the locale `source` (argument 1):
// grouping, decimal point, thousands separator, fraction digits, the three symbol strings, both formats and the widened digits.
void func_08C6304C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x170u);
    const Saved callers(rt, ctx, frame,
                        {{22u, 0x168u}, {18u, 0x158u}, {31u, 0x16Cu}, {21u, 0x164u}, {20u, 0x160u}, {19u, 0x15Cu},
                         {17u, 0x154u}, {16u, 0x150u}});
    put8(rt, self + 0x43u, 1u);
    const u32 index = call(rt, ctx, 0x08B5C2B0u, {&g_money_format_facet, source});
    const u32 locale = word(rt, source);
    u32 facet = 0u;
    if (index < word(rt, locale + 8u)) facet = word(rt, word(rt, locale + 4u) + index * 4u);
    if (facet == 0u) {
        // Bad cast. The s-registers stay as set (never destroyed, so not restored): the unwinder and the code after the throw read them.
        union Kept {
            Kept() {}
            ~Kept() {}
            VisibleRegisters registers;
        } kept;
        VisibleRegisters &live = *new (&kept.registers) VisibleRegisters(ctx);
        if (index < word(rt, locale + 8u)) live.set(1, 0u);
        live.set(2, self);
        live.set(6, source);
        gt::throw_call(frame, ctx, 0x08B5A9FCu, 0x08C63468u, {});
        return;
    }

    // Asks the facet for a string, stores its length in `self` and returns a fresh copy of its characters.
    const auto copy_string = [&](u32 slot, u32 length_field, u32 first, u32 first_scratch, u32 second, u32 second_scratch) {
        call_virtual(rt, ctx, facet, slot, {frame.at(first), facet});
        const u32 data = word(rt, frame.at(first));
        put(rt, self + length_field, word(rt, data - 0xCu));
        release_string_zr905(rt, ctx, data, frame.at(first_scratch));
        const u32 buffer = call(rt, ctx, 0x08B6461Cu, {word(rt, self + length_field)});
        call_virtual(rt, ctx, facet, slot, {frame.at(second), facet});
        call(rt, ctx, 0x08C742D8u, {frame.at(second), buffer, word(rt, self + length_field), 0u});
        release_string_zr905(rt, ctx, word(rt, frame.at(second)), frame.at(second_scratch));
        return buffer;
    };

    const u32 grouping = copy_string(0x10u, 0xCu, 0x34u, 8u, 0x30u, 7u);
    const u32 grouping_length = word(rt, self + 0xCu);
    put(rt, self + 8u, grouping);
    if (grouping_length != 0u) {
        call_virtual(rt, ctx, facet, 0x10u, {frame.at(0x2Cu), facet});
        u32 data = word(rt, frame.at(0x2Cu));
        if (s32_at(rt, data - 4u) >= 0) {
            call(rt, ctx, 0x08C75524u, {frame.at(0x2Cu)});
            data = word(rt, frame.at(0x2Cu));
        }
        put8(rt, self + 0x10u, s8_at(rt, data) > 0 ? 1u : 0u);
        release_string_zr905(rt, ctx, word(rt, frame.at(0x2Cu)), frame.at(6u));
    } else {
        put8(rt, self + 0x10u, 0u);
    }

    put8(rt, self + 0x11u, call_virtual(rt, ctx, facet, 8u, {facet}));
    put8(rt, self + 0x12u, call_virtual(rt, ctx, facet, 0xCu, {facet}));
    put(rt, self + 0x2Cu, call_virtual(rt, ctx, facet, 0x20u, {facet}));
    const u32 symbol = copy_string(0x14u, 0x18u, 0x28u, 5u, 0x24u, 4u);
    put(rt, self + 0x14u, symbol);
    const u32 positive = copy_string(0x18u, 0x20u, 0x20u, 3u, 0x1Cu, 2u);
    put(rt, self + 0x1Cu, positive);
    const u32 negative = copy_string(0x1Cu, 0x28u, 0x18u, 1u, 0x14u, 0u);
    put(rt, self + 0x24u, negative);

    // Both four-byte formats pass through an unaligned local on their way into `self`.
    const u32 digits_out = self + 0x38u;
    const u32 positive_format = call_virtual(rt, ctx, facet, 0x24u, {facet});
    put(rt, frame.at(0x140u), positive_format);
    put_unaligned(rt, frame.at(0xDu), positive_format);
    const u32 first_format = unaligned_word(rt, frame.at(0xDu));
    put(rt, self + 0x30u, first_format);
    put(rt, frame.at(0x3Cu), first_format);
    const u32 negative_format = call_virtual(rt, ctx, facet, 0x28u, {facet});
    put(rt, frame.at(0x140u), negative_format);
    put_unaligned(rt, frame.at(9u), negative_format);
    const u32 second_format = unaligned_word(rt, frame.at(9u));
    put(rt, self + 0x34u, second_format);
    put(rt, frame.at(0x38u), second_format);

    const u32 ctype = call(rt, ctx, 0x08B64C80u, {source});
    const u32 digits = word(rt, &g_money_punctuation);
    const u32 digits_end = digits + 0xBu;
    const s32 state = s8_at(rt, ctype + 0x1Cu);
    if (state == 1) {
        call(rt, ctx, guest::memcpy, {digits_out, digits, digits_end - digits});
        return;
    }
    if (state == 0) {
        // The widening table of the ctype facet is not built yet.
        const u32 identity = frame.at(0x40u);
        for (u32 i = 0u; i < 0x100u; ++i) put8(rt, identity + i, i);
        const u32 table = ctype + 0x1Du;
        call_virtual(rt, ctx, ctype, 0x1Cu, {ctype, identity, frame.at(0x140u), table});
        put8(rt, ctype + 0x1Cu, 1u);
        if (call(rt, ctx, guest::memcmp, {identity, table, 0x100u}) != 0u) put8(rt, ctype + 0x1Cu, 2u);
    }
    call_virtual(rt, ctx, ctype, 0x1Cu, {ctype, digits, digits_end, digits_out});
}

} // namespace st_08C6304C
} // namespace gt::game

GT_DECOMP(0x08C6304Cu, gt::game::st_08C6304C::func_08C6304C, gt::ReturnKind::Word);
