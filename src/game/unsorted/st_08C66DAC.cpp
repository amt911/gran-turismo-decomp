// Structured rewrites of functions from 08C66DAC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C66DAC {

using namespace gt::game::structured;

namespace {

// Finds (or builds on first use) the 0x68-byte locale cache record for slot `index` of the locale at `locale_slot`.
static u32 locale_cache_677(Runtime &rt, AllegrexContext &ctx, u32 locale_slot, u32 index) {
    const u32 record = word(rt, word(rt, word(rt, locale_slot) + 0xCu) + index * 4u);
    if (record != 0u) return record;
    const u32 made = call(rt, ctx, 0x08B62344u, {0x68u});
    put(rt, made, 0x08CDBAD8u);
    put(rt, made + 4u, 0u);
    put(rt, made + 8u, 0u);
    put(rt, made + 0xCu, 0u);
    put8(rt, made + 0x10u, 0u);
    put(rt, made + 0x14u, 0u);
    put(rt, made + 0x18u, 0u);
    put(rt, made + 0x1Cu, 0u);
    put(rt, made + 0x20u, 0u);
    put8(rt, made + 0x24u, 0u);
    put8(rt, made + 0x25u, 0u);
    put8(rt, made + 0x64u, 0u);
    call(rt, ctx, 0x08C661C4u, {made, locale_slot});
    call(rt, ctx, 0x08B5C2F8u, {word(rt, locale_slot), made, index});
    return word(rt, word(rt, word(rt, locale_slot) + 0xCu) + index * 4u);
}

} // namespace

// Formats the value at `value_slot` through the pair a1 (object, byte +4), the format state `formatter`, fill character `fill`
// and field width `width`, into the digits built by 0x08C5B784 (plus grouping, prefix, padding). Returns the pair in v0 and the
// failure byte in v1.
void func_08C66DAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 value_slot = argument(ctx, 0);
    const u32 pair = argument(ctx, 1);
    const u32 formatter = argument(ctx, 2);
    const u32 fill = static_cast<u32>(static_cast<s8>(argument(ctx, 3)));
    const s32 width = signed_of(argument(ctx, 4));
    const u32 object = word(rt, pair);
    const u32 pair_flag = u8_at(rt, pair + 4u);
    GuestVarFrame frame(ctx, 0x70u);
    put(rt, frame.at(0x14u), value_slot);
    put(rt, frame.at(0x18u), fill);
    put(rt, frame.at(0x10u), pair_flag);
    const u32 index = call(rt, ctx, 0x08B5C2B0u, {0x08D77484u});
    const u32 record = locale_cache_677(rt, ctx, formatter + 0x6Cu, index);
    put(rt, frame.at(0x20u), 0u);
    put(rt, frame.at(0x24u), 0u);

    const u32 flags = word(rt, formatter + 0xCu);
    const u32 atoms = record + 0x26u;
    const u32 magnitude = static_cast<u32>(std::max(width, -width));
    const u32 count = call(rt, ctx, 0x08C5B784u, {frame.at(0x14u), magnitude, atoms, flags, 0u});
    put(rt, frame.at(0u), count);
    u32 text = frame.at(0x14u) - count;
    if (u8_at(rt, record + 0x10u) != 0u) {
        const u32 buffer = frame.alloca_bytes(count * 2u, 0x20u, 4u) + 2u;
        const u32 separator = static_cast<u32>(static_cast<s8>(u8_at(rt, record + 0x25u)));
        call(rt, ctx, 0x08C59E34u,
             {frame.at(0x14u), word(rt, record + 8u), word(rt, record + 0xCu), separator, formatter, buffer, text,
              frame.base()});
        text = buffer;
    }

    const u32 kind = flags & 0x4Au;
    u32 total = word(rt, frame.at(0u));
    if (kind == 0x40u) {
        if ((flags & 0x200u) != 0u && width != 0) {
            text -= 1u;
            put8(rt, text, u8_at(rt, atoms + 4u));
            put(rt, frame.at(0u), ++total);
        }
    } else if (kind == 8u) {
        if ((flags & 0x200u) != 0u && width != 0) {
            const u32 prefix = u8_at(rt, atoms + bit_field(flags, 14u, 1u) + 2u);
            put8(rt, text - 1u, prefix);
            text -= 2u;
            put8(rt, text, u8_at(rt, atoms + 4u));
            total += 2u;
            put(rt, frame.at(0u), total);
        }
    } else if (width > 0) {
        if ((flags & 0x800u) != 0u) {
            text -= 1u;
            put8(rt, text, u8_at(rt, atoms + 1u));
            put(rt, frame.at(0u), ++total);
        }
    } else if (width != 0) {
        text -= 1u;
        put8(rt, text, u8_at(rt, atoms));
        put(rt, frame.at(0u), ++total);
    }

    const u32 limit = word(rt, formatter + 8u);
    if (signed_of(total) < signed_of(limit)) {
        const u32 buffer = frame.alloca_bytes(limit, 0x1Eu, 4u);
        call(rt, ctx, 0x08C5F858u, {frame.at(0x14u), frame.at(0x18u), limit, formatter, buffer, text, frame.base()});
        total = word(rt, frame.at(0u));
        text = buffer;
    }

    const u32 sink = word(rt, frame.at(0x10u));
    put(rt, formatter + 8u, 0u);
    u32 status = sink;
    if (status == 0u) status = call_virtual(rt, ctx, object, 0x30u, {object, text, total}) != total ? 1u : 0u;
    put8(rt, frame.at(8u), status);
    put(rt, frame.at(0x20u), object);
    put(rt, frame.at(0x24u), word(rt, frame.at(8u)));
    give_pair(ctx, object, word(rt, frame.at(8u)));
}

// put_money: writes the currency text (flag a3 set) or number text of the locale cache of `ios` into the stream buffer `out`,
// padding to the width of `ios`; updates the iterator's failure byte. Returns the iterator (buffer, failed).
void func_08C67154(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 iterator = argument(ctx, 1);
    const u32 ios = argument(ctx, 2);
    const u32 fill = static_cast<u32>(static_cast<s8>(argument(ctx, 3)));
    const u32 flag = argument(ctx, 4) & 0xFFu;
    GuestVarFrame frame(ctx, 0x90u);
    const u32 sink = word(rt, iterator);
    const u32 failed_in = u8_at(rt, iterator + 4u);
    put(rt, frame.at(0x1Cu), sink);
    put8(rt, frame.at(0x20u), failed_in);
    put(rt, frame.at(0x48u), out);

    if ((word(rt, ios + 0xCu) & 1u) == 0u) {
        const GuestResult result = call_full(rt, ctx, 0x08C66DACu, {out, frame.at(0x1Cu), ios, fill, flag});
        put(rt, frame.at(0x1Cu), result.v0);
        put8(rt, frame.at(0x20u), result.v1);
        give_pair(ctx, word(rt, frame.at(0x1Cu)), word(rt, frame.at(0x20u)) & 0xFFu);
        return;
    }

    const u32 index = call(rt, ctx, 0x08B5C2B0u, {0x08D77484u});
    const u32 cache = locale_cache_677(rt, ctx, ios + 0x6Cu, index);
    const u32 length = flag != 0u ? word(rt, cache + 0x18u) : word(rt, cache + 0x20u);
    u32 text = flag != 0u ? word(rt, cache + 0x14u) : word(rt, cache + 0x1Cu);
    const u32 width = word(rt, ios + 8u);
    put(rt, frame.at(0u), length);
    if (signed_of(length) < signed_of(width)) {
        const u32 buffer = frame.alloca_bytes(width, 0x1Eu, 4u);
        call(rt, ctx, 0x08C5F858u, {frame.at(0x48u), fill, width, ios, buffer, text, frame.base()});
        text = buffer;
    }

    const u32 failed = u8_at(rt, frame.at(0x20u));
    put(rt, ios + 8u, 0u);
    const u32 target = word(rt, frame.at(0x1Cu));
    const u32 count = word(rt, frame.at(0u));
    u32 status = failed;
    if (status == 0u) status = call_virtual(rt, ctx, target, 0x30u, {target, text, count}) != count ? 1u : 0u;
    put8(rt, frame.at(0x20u), status);
    put(rt, frame.at(0x1Cu), target);
    give_pair(ctx, target, status);
}

// put_num: formats the integer at t0 through the pair a0 (object, byte +4) and the format state a2 into the stream buffer of
// iterator a1, with fill character a3: digits, grouping, prefix, padding, then the sink's virtual +0x30. Returns the iterator.
void func_08C67404(Runtime &rt, AllegrexContext &ctx) {
    const u32 value_slot = argument(ctx, 0);
    const u32 iterator = argument(ctx, 1);
    const u32 format = argument(ctx, 2);
    const u32 fill = static_cast<u32>(static_cast<s8>(argument(ctx, 3)));
    const u32 value = argument(ctx, 4);
    GuestVarFrame frame(ctx, 0x70u);
    const u32 sink = word(rt, iterator);
    const u32 failed_in = u8_at(rt, iterator + 4u);
    put(rt, frame.at(0x18u), value_slot);
    put(rt, frame.at(0x20u), value);
    put(rt, frame.at(0x1Cu), fill);
    put(rt, frame.at(0x14u), sink);
    put(rt, frame.at(0x10u), failed_in);

    const u32 index = call(rt, ctx, 0x08B5C2B0u, {0x08D77484u});
    const u32 record = locale_cache_677(rt, ctx, format + 0x6Cu, index);
    const u32 flags = word(rt, format + 0xCu);
    const u32 atoms = record + 0x26u;
    const u32 digits = frame.alloca_bytes(0x30u, 0u, 0u);
    const u32 count = call(rt, ctx, 0x08C5B784u, {digits + 0x14u, word(rt, frame.at(0x20u)), atoms, flags, 0u});
    put(rt, frame.at(0u), count);
    u32 text = digits + 0x14u - count;
    if (u8_at(rt, record + 0x10u) != 0u) {
        const u32 buffer = frame.alloca_bytes(count * 2u, 0x20u, 4u) + 2u;
        const u32 separator = static_cast<u32>(static_cast<s8>(u8_at(rt, record + 0x25u)));
        call(rt, ctx, 0x08C59E34u,
             {word(rt, frame.at(0x18u)), word(rt, record + 8u), word(rt, record + 0xCu), separator, format, buffer, text,
              frame.base()});
        text = buffer;
    }

    const u32 kind = flags & 0x4Au;
    u32 total = word(rt, frame.at(0u));
    if (kind == 0x40u) {
        if ((flags & 0x200u) != 0u && word(rt, frame.at(0x20u)) != 0u) {
            text -= 1u;
            put8(rt, text, u8_at(rt, atoms + 4u));
            put(rt, frame.at(0u), ++total);
        }
    } else if (kind == 8u) {
        if ((flags & 0x200u) != 0u && word(rt, frame.at(0x20u)) != 0u) {
            const u32 prefix = u8_at(rt, atoms + bit_field(flags, 14u, 1u) + 2u);
            put8(rt, text - 1u, prefix);
            text -= 2u;
            put8(rt, text, u8_at(rt, atoms + 4u));
            total += 2u;
            put(rt, frame.at(0u), total);
        }
    }

    const u32 width = word(rt, format + 8u);
    if (signed_of(total) < signed_of(width)) {
        const u32 buffer = frame.alloca_bytes(width, 0x1Eu, 4u);
        call(rt, ctx, 0x08C5F858u, {word(rt, frame.at(0x18u)), word(rt, frame.at(0x1Cu)), width, format, buffer, text,
                                    frame.base()});
        total = word(rt, frame.at(0u));
        text = buffer;
    }

    const u32 failed = word(rt, frame.at(0x10u));
    put(rt, format + 8u, 0u);
    const u32 target = word(rt, frame.at(0x14u));
    u32 status = failed;
    if (status == 0u) status = call_virtual(rt, ctx, target, 0x30u, {target, text, total}) != total ? 1u : 0u;
    put8(rt, frame.at(8u), status);
    give_pair(ctx, target, word(rt, frame.at(8u)));
}

// Formats the value in t0 with the format word's bits 0x5A/0x405A forced to 0x208 (base 8 and its flags) through
// 0x08C67404 on the pair {word a1, byte a1+4}, then restores the format word. Returns 0x08C67404's result and the byte.
void func_08C676F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 value_slot = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 format = argument(ctx, 2);
    const u32 fill = static_cast<u32>(static_cast<s8>(argument(ctx, 3)));
    const u32 value = argument(ctx, 4);
    GuestFrame frame(ctx, 0x50u);
    const u32 old = word(rt, format + 0xCu);
    const u32 first = word(rt, source);
    put(rt, format + 0xCu, (old & 0xFFFFBFA5u) | 0x208u);
    put(rt, frame.at(0x10u), first);
    put8(rt, frame.at(0x14u), u8_at(rt, source + 4u));
    const u32 result = call(rt, ctx, 0x08C67404u, {value_slot, frame.at(0x10u), format, fill, value});
    put(rt, frame.at(0x24u), first);
    put8(rt, frame.at(4u), u8_at(rt, frame.at(0x24u)));
    put(rt, format + 0xCu, old);
    give_pair(ctx, result, word(rt, frame.at(4u)) & 0xFFu);
}

} // namespace st_08C66DAC
} // namespace gt::game

GT_DECOMP(0x08C66DACu, gt::game::st_08C66DAC::func_08C66DAC, gt::ReturnKind::Word);
GT_DECOMP(0x08C67154u, gt::game::st_08C66DAC::func_08C67154, gt::ReturnKind::Word);
GT_DECOMP(0x08C67404u, gt::game::st_08C66DAC::func_08C67404, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08C676F0u, gt::game::st_08C66DAC::func_08C676F0, gt::ReturnKind::Word);
