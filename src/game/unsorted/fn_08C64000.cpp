// Functions from 08C64000 on, in address order.
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CDB.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08B6.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/08C6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C6.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/stream_failure.hpp"

namespace gt::game {

using namespace structured;

// Has 0x08C637BC (flag set) or 0x08C61C54 (clear) build a text from the word pairs at first and second, converts it through the
// character cache of the context's locale into a stack block, appends that to the string `target` and releases the text.
// Returns the builder's pair.
GT_FUNCTION(0x08C64D48u, MoneyGet_do_get_text, DoubleWord, (Game &game, Ptr<Object_08C592D4> self, Ptr<Object_08C64D48_1> first, Ptr<Object_08C64D48_2> second, u32 flag, Ptr<Object_08C61C54_3> context, u32 scratch, u32 target)) {
    GT_FRAME(0x190u);
    const SavedAndReloaded saved(game, frame, {{16u, 0x160u}, {17u, 0x164u}, {18u, 0x168u}, {19u, 0x16Cu}, {20u, 0x170u}, {21u, 0x174u}, {22u, 0x178u}, {23u, 0x17Cu},
                       {30u, 0x180u}, {31u, 0x184u}});
    VariableFrame stack(game, 0u);  // the alloca below the frame; its at() stays put when sp is lowered
    const u32 text_slot = stack.at(4u);
    const u32 first_copy = stack.at(0x18u);
    const u32 second_copy = stack.at(0x10u);

    const u32 first_high = first->high;
    const u32 first_low = first->low;
    const u32 second_low = second->low;
    const u32 second_high = second->high;
    put(game, stack.at(0x144u), target);
    put(game, first_copy + 4u, first_high);
    put(game, first_copy, first_low);
    put(game, second_copy + 4u, second_high);
    put(game, second_copy, second_low);

    const Ptr<Object_08C64D48_cache> cache = get_entry_for_locale_id(game, address_of(context->locale));
    constexpr u32 empty_header = &g_empty_string_rep;
    put(game, text_slot, empty_header + 0xCu);
    const OnException leave([&] { leave_characters(game, text_slot); });
    const u64 answer = (flag & 0xFFu) != 0u ? extract_money_amount_2(game, self, first_copy, second_copy, context, scratch, text_slot)
                                            : extract_money_amount(game, self, first_copy, second_copy, context, scratch, text_slot);
    put(game, stack.at(0x20u), static_cast<u32>(answer));
    put(game, stack.at(0x24u), static_cast<u32>(answer >> 32));
    put(game, stack.at(0x130u), static_cast<u32>(answer));
    put(game, stack.at(0x134u), static_cast<u32>(answer >> 32));
    Ptr<u8> text = word(game, text_slot);

    const u32 length = word(game, text - 0xCu);
    if (length != 0u) {
        const s32 state = cache->state;
        const Ptr<Object_0880D054_2> block = stack.alloca_bytes(length, 0x1Eu, 4u);
        const u32 text_end = text + length;
        put(game, stack.at(0x140u), text_end);
        if (state == 1) {
            gt_libc_memcpy(game, block, text, word(game, stack.at(0x140u)) - text);
        } else {
            if (state == 0) {
                const u32 identity = stack.at(0x28u);
                const Ptr<Object_08838DA8_1> table = cache + 0x1Du;
                for (u32 index = 0u; index < 0x100u; ++index) put8(game, identity + index, index);
                call_virtual(game, cache, 0x1Cu, {cache, identity, identity + 0x100u, table});
                cache->state = 1u;
                if (gt_libc_memcmp(game, identity, table, 0x100u) != 0u) cache->state = 2u;
            }
            call_virtual(game, cache, 0x1Cu, {cache, text, word(game, stack.at(0x140u)), block});
        }
        assign_characters(game, word(game, stack.at(0x144u)), address_of(block->buffer[0u]), length);
        text = word(game, text_slot);
    }

    const u32 low = word(game, stack.at(0x20u));
    const u32 high = word(game, stack.at(0x24u));
    const u32 header = text - 0xCu;
    put(game, stack.at(8u), low);
    put(game, stack.at(0xCu), high);
    if (header != empty_header && signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0) func_08C74884(game, header);
    const u32 result_low = word(game, stack.at(8u));
    return pair(result_low, word(game, stack.at(0xCu)));
}

// Money put of a floating value: formats t2:t3 with the format at 0x08CB5810, widens the text, makes a string of it and formats it
// through 0x08C6500C (international, a2) or 0x08C65724. a0 = result iterator, a1 = {buffer, failed}, a3 = ios_base, t0 = fill.
GT_FUNCTION(0x08C65F04u, MoneyPut_do_put_long_double, DoubleWord, (Game &game, Ptr<Object_08C593D8> result, Ptr<Object_08C65F04_1> iterator, u32 international, Ptr<Object_08C65F04_3> ios, u32 fill,
                                                      u32 unused, u32 value_low, u32 value_high)) {
    const u32 international_byte = international & 0xFFu;
    const u32 fill_byte = static_cast<u32>(static_cast<s32>(static_cast<s8>(fill)));
    GT_FRAME(0x190u);
    const SavedAndReloaded saved(game, frame, {{16u, 0x160u}, {17u, 0x164u}, {18u, 0x168u}, {19u, 0x16Cu}, {20u, 0x170u},
                                  {21u, 0x174u}, {22u, 0x178u}, {23u, 0x17Cu}, {30u, 0x180u}, {31u, 0x184u}});
    const u32 base = frame.at(0u);
    const u32 iterator_failed = iterator->f4;
    const u32 iterator_buffer = iterator->f0;
    put(game, base + 0x138u, result);
    put8(game, base + 0x1Cu, iterator_failed);
    put(game, base + 0x13Cu, international_byte);
    put(game, base + 0x18u, iterator_buffer);
    put(game, base + 0x140u, fill_byte);
    const Ptr<Object_08B5C450> locale = base + 8u;
    copy_shared_reference(game, locale, address_of(ios->f6C));
    const OnException leave_locale([&] { release_reference_3(game, locale); });
    const Ptr<Object_08C65F04_ctype> ctype = get_entry_for_locale_id(game, pointer_cast<Object_08B64C80>(locale));
    {
        Frame printed_frame(game, 0x150u);
        const u32 printed = printed_frame.at(0u);
        const u32 c_locale = get_or_init_global_word(game);
        put(game, base + 4u, c_locale);
        // a3 is not set for this call: it goes as the previous callee left it.
        const u32 leftover_argument = later_argument(game, 3u);
        const u32 length = format_in_c_locale_2(game, printed, 0u, text_08CB5810, leftover_argument, value_low, value_high, base + 4u, 0u);
        put(game, base + 0x134u, length);
        put(game, base + 0x130u, printed + length);
        Frame wide_frame(game, 0x150u);
        const u32 wide = wide_frame.at(0u);
        // The ctype cache: state at +0x1C (1 copies), table at +0x1D. State 0 builds the identity table and marks the state 1
        // (2 if the tables differ), then converts through the facet's virtual +0x1C.
        const s32 state = ctype->f1C;
        if (state == 1) {
            gt_libc_memcpy(game, wide, printed, word(game, base + 0x130u) - printed);
        } else {
            if (state == 0) {
                for (u32 value = 0u; value != 0x100u; ++value) put8(game, base + 0x20u + value, value);
                const Ptr<Object_08838DA8_1> table = ctype + 0x1Du;
                call_virtual(game, ctype, 0x1Cu, {ctype, base + 0x20u, base + 0x120u, table});
                ctype->f1C = 1u;
                if (gt_libc_memcmp(game, base + 0x20u, table, 0x100u) != 0u) ctype->f1C = 2u;
            }
            call_virtual(game, ctype, 0x1Cu, {ctype, printed, word(game, base + 0x130u), wide});
        }
        const Ptr<Object_08C65F04_digits_string> digits_string = base + 0xCu;
        construct_string_from_buffer_2(game, address_of(digits_string->f0), wide, word(game, base + 0x134u), base + 1u);
        const OnException leave_digits([&] { leave_characters(game, digits_string); });
        const u32 put_money = word(game, base + 0x13Cu) != 0u ? 0x08C6500Cu : 0x08C65724u;
        const GuestResult written = call_address(game, put_money, {word(game, base + 0x138u), base + 0x18u, ios,
                                                  word(game, base + 0x140u), digits_string});
        put(game, base + 0x124u, written.v1);
        const u32 data = digits_string->f0;
        const u32 failed = u8_at(game, base + 0x124u);
        put(game, base + 0x10u, written.v0);
        put(game, base + 0x120u, written.v0);
        put8(game, base + 0x14u, failed);
        // Drop the counted string: the shared empty representation 0x08D77498 is left alone, otherwise 0x08B60804 drops a
        // reference on data-4 and, when it was the last, 0x08C74884 frees the representation.
        const u32 header = data - 0xCu;
        low_word_before(game, &g_empty_string_rep);
        if (header != &g_empty_string_rep) {
            if (signed_of(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0) {
                func_08C74884(game, header);
            }
        }
        release_reference_3(game, locale);
        return pair(word(game, base + 0x10u), word(game, base + 0x14u));
    }
}

// Writes an integer to a stream buffer. self is a word handed to the formatters, iterator is {stream, u8 failed},
// format is the format state (+8 width, +0xC flags, +0x6C locale), fill is the fill character, value is the number.
// The locale's cache (created on first use) gives the digits; buffers are carved out of the stack below the frame.
GT_FUNCTION(0x08C67404u, put_formatted_unsigned_integer, DoubleWord, (Game &game, Ptr<Object_08C59E90> self, Ptr<Object_08C67404_1> iterator, Ptr<Object_08B659B4> format, u32 fill_char, u32 value)) {
    const u32 fill = static_cast<u32>(static_cast<s32>(static_cast<s8>(fill_char)));
    Frame frame(game, 0x70u);
    const u32 base = frame.at(0u);
    auto &[runtime, context] = game;
    const SavedAndReloaded saved(runtime, context, frame, {{16u, 0x40u}, {17u, 0x44u}, {18u, 0x48u}, {19u, 0x4Cu},
                                                         {20u, 0x50u}, {21u, 0x54u}, {22u, 0x58u}, {23u, 0x5Cu},
                                                         {30u, 0x60u}, {31u, 0x64u}});

    const u32 stream = iterator->f0;
    const u32 failed = iterator->failed;
    put(game, base + 0x18u, self);
    put(game, base + 0x20u, value);
    put(game, base + 0x1Cu, fill);
    put(game, base + 0x14u, stream);
    put(game, base + 0x10u, failed);

    const u32 index = LocaleId_index_of(game, &g_number_format_facet);
    const Ptr<Object_08C67404_slot> slot = format->locale.descriptor->fC + index * 4u;
    Ptr<Object_08C67404_cache> cache = slot->f0;
    if (cache == 0u) {
        const Ptr<Object_08B64C80> locale = address_of(format->locale);
        const Ptr<Object_08C595BC> created = static_cast<u32>(operator_new(game, 0x68u));
        created->method_table = methods_08CDBAD8;
        created->f4 = 0u;
        created->f8 = 0u;
        created->fC = 0u;
        created->f10 = 0u;
        created->f14 = 0u;
        created->f18 = 0u;
        created->f1C = 0u;
        created->f20 = 0u;
        created->f24 = 0u;
        created->f25 = 0u;
        created->owns_buffers = 0u;
        {
            const OnException unfinished([&] { delete_unfinished(game, created); });
            func_08C661C4(game, created, locale);
        }
        install_slot_entry(game, pointer_cast<Object_08B5C2F8>(locale->descriptor), pointer_cast<Object_08B5C2F8_1>(created), index);
        cache = slot->f0;
    }

    const u32 flags = format->flags;
    const u32 number = word(game, base + 0x20u);
    const Ptr<u8> atoms = address_of(cache->atoms);

    const auto with_stack = [&](u32 bytes, auto body) -> decltype(body(0u)) {
        Frame inner(game, bytes);
        return body(inner.at(0u));
    };

    return with_stack(0x30u, [&](u32 stack) -> u64 {
        const u32 length = format_integer_backwards(game, stack + 0x14u, number, pointer_cast<Object_08C5B784_2>(atoms), flags);
        const u32 grouped = cache->grouped;
        Ptr<u8> text = stack - length + 0x14u;
        put(game, base, length);

        const auto finish = [&](u32 current_stack, Ptr<u8> current_text) -> u64 {
            u32 output_text = current_text;
            const u32 base_flags = flags & 0x4Au;
            if (base_flags == 0x40u) {
                if ((flags & 0x200u) != 0u && word(game, base + 0x20u) != 0u) {
                    const u32 count = word(game, base);
                    const u32 zero_char = atoms[4u];
                    output_text -= 1u;
                    *Ptr<u8>{output_text} = zero_char;
                    put(game, base, count + 1u);
                }
            } else if (base_flags == 8u) {
                if ((flags & 0x200u) != 0u && word(game, base + 0x20u) != 0u) {
                    const u32 x_char = u8_at(game, atoms + ((flags >> 14) & 1u) + 2u);
                    const u32 count = word(game, base);
                    put8(game, output_text - 1u, x_char);
                    output_text -= 2u;
                    const u32 zero_char = atoms[4u];
                    put(game, base, count + 2u);
                    *Ptr<u8>{output_text} = zero_char;
                }
            }

            const auto write_result = [&](u32 final_stack, u32 size) -> u64 {
                (void)final_stack;
                const u32 already_failed = word(game, base + 0x10u);
                format->width = 0u;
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
            const u32 width = format->width;
            if (signed_of(size) < signed_of(width)) {
                const u32 first = word(game, base + 0x18u);
                const u32 pad = word(game, base + 0x1Cu);
                return with_stack((width + 0x1Eu) & ~15u, [&](u32 padded_stack) -> u64 {
                    write_padded_number_set_length(game, first, pad, width, format, padded_stack, output_text, base);
                    const u32 padded_size = word(game, base);
                    output_text = padded_stack;
                    return write_result(padded_stack, padded_size);
                });
            }
            return write_result(current_stack, size);
        };

        if (grouped != 0u) {
            return with_stack((length * 2u + 0x20u) & ~15u, [&](u32 grouped_stack) -> u64 {
                const u32 separator = static_cast<u32>(cache->separator);
                const u32 groups = cache->groups;
                const u32 groups_size = cache->groups_size;
                const Ptr<Object_08B659B4> word_self = word(game, base + 0x18u);
                const Ptr<u8> output = grouped_stack + 2u;
                group_digits_and_get_length(game, word_self, groups, groups_size, separator, format, output, text, base);
                return finish(grouped_stack, output);
            });
        }
        return finish(stack, text);
    });
}

} // namespace gt::game
