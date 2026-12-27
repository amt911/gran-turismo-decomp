// Functions that share the helpers of this file.
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C6.hpp"
#include "gt/game/typed.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

namespace {

// Looks up the locale record at `index` in the cache at `locale_slot`; on a miss builds one with the 0x08CDBAD8 vtable.
u32 locale_cache_677(Game &game, u32 locale_slot, u32 index, u32 caller_frame, u32 zero_frame) {
    const u32 record_address = word(game, word(game, locale_slot) + 0xCu) + index * 4u;
    const u32 record = word(game, record_address);
    if (zero_frame != 0u) {
        put(game, zero_frame + 0x20u, 0u);
        put(game, zero_frame + 0x24u, 0u);
    }
    if (record != 0u) return record;
    if (caller_frame != 0u) put(game, caller_frame + 0x40u, 0u);
    const u32 made = func_08B62344(game, 0x68u);
    if (caller_frame != 0u) put(game, caller_frame + 0x40u, made);
    put(game, made, 0x08CDBAD8u);
    put(game, made + 4u, 0u);
    put(game, made + 8u, 0u);
    put(game, made + 0xCu, 0u);
    put8(game, made + 0x10u, 0u);
    put(game, made + 0x14u, 0u);
    put(game, made + 0x18u, 0u);
    put(game, made + 0x1Cu, 0u);
    put(game, made + 0x20u, 0u);
    put8(game, made + 0x24u, 0u);
    put8(game, made + 0x25u, 0u);
    put8(game, made + 0x64u, 0u);
    const u32 slot = caller_frame != 0u ? word(game, caller_frame + 0x44u) : locale_slot;
    func_08C661C4(game, made, slot);
    const u32 slot_after = caller_frame != 0u ? word(game, caller_frame + 0x44u) : locale_slot;
    func_08B5C2F8(game, word(game, slot_after), made, index);
    return word(game, record_address);
}

} // namespace

// Formats the value at `value_slot` through the pair at `pair_address` (object, byte +4), the format state `formatter`, fill
// character `fill_arg` and field width `width_arg`, into the digits built by 0x08C5B784 (plus grouping, prefix, padding).
// Returns the pair in v0 and the failure byte in v1.
GT_FUNCTION(0x08C66DACu, func_08C66DAC, DoubleWord, (Game &game, u32 value_slot, u32 pair_address, u32 formatter, u32 fill_arg, u32 width_arg)) {
    const u32 fill = static_cast<u32>(static_cast<s8>(fill_arg));
    const s32 width = signed_of(width_arg);
    const u32 object = word(game, pair_address);
    const u32 pair_flag = u8_at(game, pair_address + 4u);
    const Frame fixed(game, 0x70u);
    const SavedAndReloaded saved(game, fixed,
        {{30u, 0x60u}, {22u, 0x58u}, {21u, 0x54u}, {20u, 0x50u}, {19u, 0x4Cu},
         {18u, 0x48u}, {17u, 0x44u}, {31u, 0x64u}, {23u, 0x5Cu}, {16u, 0x40u}});
    VariableFrame frame(game, 0u);  // the same base: only for the alloca below
    put(game, frame.at(0x14u), value_slot);
    put(game, frame.at(0x18u), fill);
    put(game, frame.at(0x10u), pair_flag);
    const u32 index = func_08B5C2B0(game, 0x08D77484u);
    const u32 record = locale_cache_677(game, formatter + 0x6Cu, index, 0u, frame.base());

    const u32 flags = word(game, formatter + 0xCu);
    const u32 atoms = record + 0x26u;
    const u32 magnitude = static_cast<u32>(std::max(width, -width));
    const Frame scratch(game, 0x30u);
    const u32 count = func_08C5B784(game, scratch.at(0x14u), magnitude, atoms, flags);
    put(game, frame.at(0u), count);
    u32 text = scratch.at(0x14u) - count;
    if (u8_at(game, record + 0x10u) != 0u) {
        const u32 buffer = frame.alloca_bytes(count * 2u, 0x20u, 4u) + 2u;
        const u32 separator = static_cast<u32>(static_cast<s8>(u8_at(game, record + 0x25u)));
        func_08C59E34(game, word(game, frame.at(0x14u)), word(game, record + 8u), word(game, record + 0xCu), separator,
                       formatter, buffer, text, frame.base());
        text = buffer;
    }

    const u32 kind = flags & 0x4Au;
    u32 total = word(game, frame.at(0u));
    if (kind == 0x40u) {
        if ((flags & 0x200u) != 0u && width != 0) {
            text -= 1u;
            put8(game, text, u8_at(game, atoms + 4u));
            put(game, frame.at(0u), ++total);
        }
    } else if (kind == 8u) {
        if ((flags & 0x200u) != 0u && width != 0) {
            const u32 prefix = u8_at(game, atoms + bit_field(flags, 14u, 1u) + 2u);
            put8(game, text - 1u, prefix);
            text -= 2u;
            put8(game, text, u8_at(game, atoms + 4u));
            total += 2u;
            put(game, frame.at(0u), total);
        }
    } else if (width > 0) {
        if ((flags & 0x800u) != 0u) {
            text -= 1u;
            put8(game, text, u8_at(game, atoms + 1u));
            put(game, frame.at(0u), ++total);
        }
    } else if (width != 0) {
        text -= 1u;
        put8(game, text, u8_at(game, atoms));
        put(game, frame.at(0u), ++total);
    }

    const u32 limit = word(game, formatter + 8u);
    if (signed_of(total) < signed_of(limit)) {
        const u32 buffer = frame.alloca_bytes(limit, 0x1Eu, 4u);
        func_08C5F858(game, word(game, frame.at(0x14u)), word(game, frame.at(0x18u)), limit, formatter, buffer, text,
                      frame.base());
        total = word(game, frame.at(0u));
        text = buffer;
    }

    const u32 sink = word(game, frame.at(0x10u));
    put(game, formatter + 8u, 0u);
    u32 status = sink;
    if (status == 0u) {
        const u32 written = call_virtual(game, object, 0x30u, {object, text, total}).v0;
        status = written != total ? 1u : word(game, frame.at(0x10u));
    }
    put8(game, frame.at(8u), status);
    put(game, frame.at(0x20u), object);
    put(game, frame.at(0x24u), word(game, frame.at(8u)));
    return pair(object, word(game, frame.at(8u)));
}

// put_money: writes the currency text (flag `flag_arg` set) or number text of the locale cache of `ios` into the stream
// buffer `out`, padding to the width of `ios`; updates the iterator's failure byte. Returns the iterator (buffer, failed).
GT_FUNCTION(0x08C67154u, func_08C67154, DoubleWord, (Game &game, u32 out, u32 iterator, u32 ios, u32 fill_arg, u32 flag_arg)) {
    const u32 fill = static_cast<u32>(static_cast<s8>(fill_arg));
    const u32 flag = flag_arg & 0xFFu;
    const Frame fixed(game, 0x90u);
    const SavedAndReloaded saved(game, fixed,
        {{16u, 0x60u}, {17u, 0x64u}, {18u, 0x68u}, {19u, 0x6Cu}, {20u, 0x70u},
         {21u, 0x74u}, {22u, 0x78u}, {23u, 0x7Cu}, {30u, 0x80u}, {31u, 0x84u}});
    VariableFrame frame(game, 0u);  // the same base: only for the alloca below
    const u32 sink = word(game, iterator);
    const u32 failed_in = u8_at(game, iterator + 4u);
    put(game, frame.at(0x1Cu), sink);
    put8(game, frame.at(0x20u), failed_in);
    put(game, frame.at(0x48u), out);

    if ((word(game, ios + 0xCu) & 1u) == 0u) {
        const u64 result = func_08C66DAC(game, out, frame.at(0x1Cu), ios, fill, flag);
        const u32 status = static_cast<u32>(result >> 32) & 0xFFu;
        put(game, frame.at(0x1Cu), static_cast<u32>(result));
        put8(game, frame.at(0x20u), status);
        put8(game, frame.at(8u), status);
        return pair(word(game, frame.at(0x1Cu)), word(game, frame.at(8u)));
    }

    const u32 index = func_08B5C2B0(game, 0x08D77484u);
    put(game, frame.at(0x44u), ios + 0x6Cu);
    const u32 cache = locale_cache_677(game, ios + 0x6Cu, index, frame.base(), 0u);
    const u32 length = flag != 0u ? word(game, cache + 0x18u) : word(game, cache + 0x20u);
    u32 text = flag != 0u ? word(game, cache + 0x14u) : word(game, cache + 0x1Cu);
    const u32 width = word(game, ios + 8u);
    put(game, frame.at(0u), length);
    if (signed_of(length) < signed_of(width)) {
        const u32 buffer = frame.alloca_bytes(width, 0x1Eu, 4u);
        func_08C5F858(game, word(game, frame.at(0x48u)), fill, width, ios, buffer, text, frame.base());
        text = buffer;
    }

    const u32 failed = u8_at(game, frame.at(0x20u));
    put(game, ios + 8u, 0u);
    const u32 target = word(game, frame.at(0x1Cu));
    const u32 count = word(game, frame.at(0u));
    u32 status = failed;
    if (status == 0u) status = call_virtual(game, target, 0x30u, {target, text, count}).v0 != count ? 1u : 0u;
    put8(game, frame.at(0x20u), status);
    put8(game, frame.at(8u), status);
    put(game, frame.at(0x1Cu), target);
    return pair(target, word(game, frame.at(8u)));
}

} // namespace gt::game
