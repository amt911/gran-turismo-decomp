// Functions from 08C64000 on, in address order.
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C6.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// Writes an integer to a stream buffer. self is a word handed to the formatters, iterator is {stream, u8 failed},
// format is the format state (+8 width, +0xC flags, +0x6C locale), fill is the fill character, value is the number.
// The locale's cache (created on first use) gives the digits; buffers are carved out of the stack below the frame.
GT_FUNCTION(0x08C67404u, func_08C67404, DoubleWord, (Game &game, u32 self, u32 iterator, u32 format, u32 fill_char, u32 value)) {
    const u32 fill = static_cast<u32>(static_cast<s32>(static_cast<s8>(fill_char)));
    Frame frame(game, 0x70u);
    const u32 base = frame.at(0u);
    auto &[runtime, context] = game;
    const SavedAndReloaded saved(runtime, context, frame, {{16u, 0x40u}, {17u, 0x44u}, {18u, 0x48u}, {19u, 0x4Cu},
                                                         {20u, 0x50u}, {21u, 0x54u}, {22u, 0x58u}, {23u, 0x5Cu},
                                                         {30u, 0x60u}, {31u, 0x64u}});

    const u32 stream = word(game, iterator);
    const u32 failed = u8_at(game, iterator + 4u);
    put(game, base + 0x18u, self);
    put(game, base + 0x20u, value);
    put(game, base + 0x1Cu, fill);
    put(game, base + 0x14u, stream);
    put(game, base + 0x10u, failed);

    const u32 index = func_08B5C2B0(game, 0x08D77484u);
    const u32 slot = word(game, word(game, format + 0x6Cu) + 0x0Cu) + index * 4u;
    u32 cache = word(game, slot);
    if (cache == 0u) {
        const u32 locale = format + 0x6Cu;
        const u32 created = static_cast<u32>(func_08B62344(game, 0x68u));
        put(game, created, 0x08CDBAD8u);
        put(game, created + 4u, 0u);
        put(game, created + 8u, 0u);
        put(game, created + 0x0Cu, 0u);
        put8(game, created + 0x10u, 0u);
        put(game, created + 0x14u, 0u);
        put(game, created + 0x18u, 0u);
        put(game, created + 0x1Cu, 0u);
        put(game, created + 0x20u, 0u);
        put8(game, created + 0x24u, 0u);
        put8(game, created + 0x25u, 0u);
        put8(game, created + 0x64u, 0u);
        func_08C661C4(game, created, locale);
        func_08B5C2F8(game, word(game, locale), created, index);
        cache = word(game, slot);
    }

    const u32 flags = word(game, format + 0x0Cu);
    const u32 number = word(game, base + 0x20u);
    const u32 atoms = cache + 0x26u;

    const auto with_stack = [&](u32 bytes, auto body) -> decltype(body(0u)) {
        Frame inner(game, bytes);
        return body(inner.at(0u));
    };

    return with_stack(0x30u, [&](u32 stack) -> u64 {
        const u32 length = func_08C5B784(game, stack + 0x14u, number, atoms, flags);
        const u32 grouped = u8_at(game, cache + 0x10u);
        u32 text = stack - length + 0x14u;
        put(game, base, length);

        const auto finish = [&](u32 current_stack, u32 current_text) -> u64 {
            u32 output_text = current_text;
            const u32 base_flags = flags & 0x4Au;
            if (base_flags == 0x40u) {
                if ((flags & 0x200u) != 0u && word(game, base + 0x20u) != 0u) {
                    const u32 count = word(game, base);
                    const u32 zero_char = u8_at(game, atoms + 4u);
                    output_text -= 1u;
                    put8(game, output_text, zero_char);
                    put(game, base, count + 1u);
                }
            } else if (base_flags == 8u) {
                if ((flags & 0x200u) != 0u && word(game, base + 0x20u) != 0u) {
                    const u32 x_char = u8_at(game, atoms + ((flags >> 14) & 1u) + 2u);
                    const u32 count = word(game, base);
                    put8(game, output_text - 1u, x_char);
                    output_text -= 2u;
                    const u32 zero_char = u8_at(game, atoms + 4u);
                    put(game, base, count + 2u);
                    put8(game, output_text, zero_char);
                }
            }

            const auto write_result = [&](u32 final_stack, u32 size) -> u64 {
                (void)final_stack;
                const u32 already_failed = word(game, base + 0x10u);
                put(game, format + 8u, 0u);
                bool short_write = false;
                if (already_failed == 0u) {
                    const u32 target = word(game, base + 0x14u);
                    const GuestResult written = call_virtual(game, target, 0x30u, {target, output_text, size});
                    short_write = size != written.v0;
                }
                const u32 state = short_write ? 1u : word(game, base + 0x10u);
                put8(game, base + 8u, state);
                return pair(word(game, base + 0x14u), word(game, base + 8u));
            };

            u32 size = word(game, base);
            const u32 width = word(game, format + 8u);
            if (signed_of(size) < signed_of(width)) {
                const u32 first = word(game, base + 0x18u);
                const u32 pad = word(game, base + 0x1Cu);
                return with_stack((width + 0x1Eu) & ~15u, [&](u32 padded_stack) -> u64 {
                    func_08C5F858(game, first, pad, width, format, padded_stack, output_text, base);
                    const u32 padded_size = word(game, base);
                    output_text = padded_stack;
                    return write_result(padded_stack, padded_size);
                });
            }
            return write_result(current_stack, size);
        };

        if (grouped != 0u) {
            return with_stack((length * 2u + 0x20u) & ~15u, [&](u32 grouped_stack) -> u64 {
                const u32 separator = static_cast<u32>(s8_at(game, cache + 0x25u));
                const u32 groups = word(game, cache + 8u);
                const u32 groups_size = word(game, cache + 0x0Cu);
                const u32 word_self = word(game, base + 0x18u);
                const u32 output = grouped_stack + 2u;
                func_08C59E34(game, word_self, groups, groups_size, separator, format, output, text, base);
                return finish(grouped_stack, output);
            });
        }
        return finish(stack, text);
    });
}

} // namespace gt::game
