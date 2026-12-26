// Functions that share the helpers of this file.
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// The word with its bytes reversed (`wsbw`): the block is written big-endian.
u32 big_endian(u32 value) {
    return value << 24u | (value & 0xFF00u) << 8u | (value >> 8u & 0xFF00u) | value >> 24u;
}

} // namespace

// Builds a big-endian "RLPY"-tagged data block (header, tables and per-entry records) in the buffer stream {buffer, end} points to.
// The other arguments are source objects, the car count and the selected car (negative: four slots), plus one stack byte.
// The stack slots are the original's: callees may write them, so every value kept there is read back from there.
GT_FUNCTION(0x0888F558u, func_0888F558, Void, (Game &game, u32 stream_in, u32 source_in, u32 replay_in, u32 sizer_in,
                                              u32 buffer_owner_in, u32 holder_in, u32 count_in, u32 selected_in)) {
    Frame frame(game, 0xA0u);
    const auto get = [&](u32 offset) { return word(game, frame.at(offset)); };
    const auto set = [&](u32 offset, u32 value) { put(game, frame.at(offset), value); };

    set(0x44u, stream_in);
    set(0x48u, source_in);
    set(0x4Cu, replay_in);
    set(0x50u, sizer_in);
    set(0x54u, buffer_owner_in);
    set(0x58u, holder_in);
    set(0x5Cu, count_in);
    set(0x60u, selected_in);

    const u32 stack_byte = u8_at(game, frame.at(0xA0u));
    set(0x40u, func_088DA160(game, source_in));
    set(0x3Cu, func_088DAAA4(game, get(0x48u)));
    {
        const s32 selected = s32_at(game, frame.at(0x60u));
        set(0x0u, get(0x40u));
        if (selected >= 0) {
            set(0x40u, 1u);
            set(0x0u, 1u);
        }
    }
    const u32 base_size = func_088D4800(game);
    set(0x38u, func_0888F390(game));
    const u32 size_34 = func_08894020(game);
    {
        const u32 holder = get(0x58u);
        set(0x34u, size_34);
        set(0x30u, func_08893DBC(game, holder));
    }
    set(0x2Cu, func_088A1978(game));
    set(0x28u, func_088A6C78(game));
    set(0x24u, func_088A1954(game));
    const u32 extra_size = func_088D06A4(game);
    const u32 table_size = func_08898874(game);
    const u32 record_size = func_088975C8(game);
    const u32 size_20 = func_08898230(game);
    u32 result;
    {
        const u32 holder = get(0x58u);
        const u32 stream = get(0x44u);
        const u32 source = get(0x48u);
        const u32 count = get(0x5Cu);
        set(0x20u, size_20);
        result = func_0888F3E8(game, stream, source, holder, count);
    }

    // Header.
    const u32 stream = get(0x44u);
    set(0x1Cu, result);
    const u32 out = word(game, stream);
    put(game, out, big_endian(0x52504C59u));
    u32 header_size;
    {
        const u32 cars = get(0x5Cu);
        const u32 count = get(0x0u);
        put(game, out + 8u, big_endian(100u));
        const u32 kind = get(0x3Cu);
        put(game, out + 4u, 0u);
        header_size = (((cars + count) << 1u) + kind) << 4u;
    }
    const u32 data_start = header_size + 0x198u;
    put(game, out + 0xCu, big_endian(word(game, stream + 4u)));
    put(game, out + 0x10u, big_endian(func_088A364C(game)));
    put(game, out + 0x14u, big_endian(func_08936408(game)));
    put(game, out + 0x18u, 0u);
    put(game, out + 0x1Cu, 0u);
    const u32 name = func_08936410(game);
    func_08B7C830(game, out + 0x20u, name, 0x40u);
    {
        const u32 object = get(0x44u);
        const u32 end = big_endian(word(game, object + 4u));
        put(game, out + 0x60u, end);
        put(game, out + 0x68u, big_endian(stack_byte));
        put(game, out + 0x64u, 0u);
        put(game, out + 0x6Cu, 0u);
    }
    for (u32 n = 0u; n < 4u; ++n) {
        put16(game, out + 0x70u + 2u * n, 0xFFFFu);
        put(game, out + 0x78u + 4u * n, 0u);
        put(game, out + 0x88u + 4u * n, 0u);
    }

    // Offset table at out + 0x98.
    u32 fixed_size;
    {
        const u32 size_28 = get(0x28u);
        const u32 size_24 = get(0x24u);
        const u32 cars = get(0x40u);
        const u32 first_count = get(0x0u);
        const u32 size_38 = get(0x38u);
        const u32 size_34_now = get(0x34u);
        const u32 sum = extra_size + size_28 + size_24;
        const u32 end_1 = base_size + size_38;
        const u32 end_2 = size_34_now + end_1;
        const u32 kind = get(0x3Cu);
        fixed_size = cars * sum;
        const u32 records = ((kind + (first_count << 1u)) << 4u) + 0x178u;
        const u32 size_30 = get(0x30u);
        const u32 size_2c = get(0x2Cu);
        put(game, out + 0xECu, big_endian(records));
        const u32 end_3 = size_30 + end_2;
        const u32 size_20_now = get(0x20u);
        const u32 total = data_start + size_2c + end_3 + fixed_size;
        const u32 again_38 = get(0x38u);
        const u32 again_0 = get(0x0u);
        const u32 again_28 = get(0x28u);
        const u32 again_30 = get(0x30u);
        const u32 again_34 = get(0x34u);
        const u32 again_24 = get(0x24u);
        const u32 again_2c = get(0x2Cu);
        const u32 again_5c = get(0x5Cu);
        put(game, out + 0x98u, big_endian(base_size));
        set(0x18u, out + 0x178u);
        put(game, out + 0x9Cu, big_endian(again_38));
        put(game, out + 0xA4u, big_endian(base_size + data_start));
        put(game, out + 0xA8u, big_endian(again_34));
        put(game, out + 0xA0u, big_endian(data_start));
        put(game, out + 0xB0u, big_endian(again_30));
        put(game, out + 0xBCu, big_endian(data_start + end_3));
        put(game, out + 0xACu, big_endian(data_start + end_1));
        put(game, out + 0xB4u, big_endian(data_start + end_2));
        put(game, out + 0xB8u, big_endian(again_2c));
        put(game, out + 0xC0u, big_endian(again_28));
        put(game, out + 0xC4u, big_endian(again_24));
        put(game, out + 0xC8u, big_endian(table_size));
        put(game, out + 0xCCu, big_endian(total));
        put(game, out + 0xD4u, big_endian(size_20_now));
        put(game, out + 0xDCu, big_endian(0x178u));
        put(game, out + 0xE0u, 0u);
        put(game, out + 0xE4u, big_endian(extra_size));
        put(game, out + 0xF0u, big_endian(2u));
        put(game, out + 0xF4u, big_endian(header_size + 0x178u));
        put(game, out + 0xD0u, big_endian(record_size));
        put(game, out + 0xE8u, big_endian(again_5c));
        put(game, out + 0xD8u, big_endian(again_0));
    }
    const u64 stamp = func_08B0E9B0(game, 0x08CA0790u);
    put(game, out + 0xF8u, big_endian(static_cast<u32>(stamp >> 32u)));
    put(game, out + 0xFCu, big_endian(static_cast<u32>(stamp)));
    gt_libc_memset(game, out + 0x100u, 0u, 0x78u);

    // Cursors: 0x18 = index records, 0x14 / 0x10 = trailer entries, entry = entry records.
    u32 entry;
    u32 name_size;
    {
        const u32 first_count = get(0x0u);
        const u32 kind = get(0x3Cu);
        const u32 records = get(0x18u);
        const u32 cars = get(0x5Cu);
        const u32 object = get(0x48u);
        entry = records + (first_count << 5u);
        const u32 trailer = entry + (kind << 4u);
        const u32 second = trailer + (cars << 5u);
        set(0x10u, second);
        set(0x14u, trailer);
        name_size = func_088D53FC(game, object + 4u, second + 0x20u);
    }
    const u32 sized = func_088D9FFC(game, get(0x48u), name_size);
    func_088DA064(game, get(0x48u), sized);
    {
        const u32 size_38 = get(0x38u);
        result = func_088941A0(game, get(0x54u), size_38 + name_size);
    }
    result = func_08893DD0(game, get(0x58u), result);
    result = func_088A1980(game, get(0x4Cu), result);
    u32 data;
    {
        const u32 sizer = get(0x50u);
        const u32 cars = get(0x40u);
        set(0xCu, result);
        data = func_08898D30(game, sizer, fixed_size + result, cars);
    }

    // One selected car (index >= 0) or four slots.
    u32 car = 0u;
    bool any = true;
    if (s32_at(game, frame.at(0x60u)) >= 0) {
        const u32 first = get(0x60u);
        const u32 last = first + 1u;
        any = static_cast<s32>(first) < static_cast<s32>(last);
        if (any) {
            car = first;
            set(0x64u, last - first);
            set(0x8u, first);
        }
    } else {
        set(0x8u, 0u);
        set(0x64u, 4u);
    }
    if (any) {
        while (true) {
            const u32 found = func_088DCD90(game, get(0x48u), car);
            if (found != 0u) {
                const u32 record = get(0x18u);
                const u32 start = get(0xCu);
                put(game, record, big_endian(car));
                const u32 offset = big_endian(start - out);
                const u32 start_again = get(0xCu);
                put(game, record + 4u, offset);
                u32 written = func_088A6F74(game, found + 8u, start_again);
                put(game, record + 8u, big_endian(written - out));
                u32 parts = 0u;
                written = func_088A220C(game, get(0x4Cu), car, written);
                put(game, record + 0xCu, big_endian(written - out));
                set(0xCu, func_088DF1F4(game, get(0x48u), car, written));
                put(game, record + 0x14u, big_endian(entry - out));
                set(0x4u, 0u);
                set(0x18u, record + 0x20u);
                put(game, record + 0x18u, 0u);
                put(game, record + 0x1Cu, 0u);
                for (u32 slot = 0u; slot != 2u;) {
                    const u32 item = func_088984CC(game, get(0x50u), car, slot);
                    const u32 position = big_endian(data - out);
                    const u32 here = entry;
                    ++slot;
                    if (item != 0u) {
                        put(game, entry, position);
                        const u32 stop = func_088975D0(game, item + 0x20u, data);
                        put(game, entry + 4u, big_endian(stop - out));
                        const u32 zero = get(0x4u);
                        ++parts;
                        put(game, entry + 0xCu, zero);
                        put(game, here + 8u, zero);
                        const u32 table = word(game, item);
                        const u32 method = word(game, table + 0x6Cu);
                        entry += 0x10u;
                        data = call_pointer(game, method, {item, car, stop}).v0;
                    }
                }
                put(game, record + 0x10u, big_endian(parts));
            }
            const u32 span = get(0x64u);
            const u32 first = get(0x8u);
            ++car;
            if (span + first == car) break;
        }
    }

    // Trailer entries.
    const u32 object = get(0x44u);
    const s32 count = s32_at(game, frame.at(0x5Cu));
    const u32 start = get(0x1Cu);
    const u32 end = word(game, object + 4u);
    const s32 divisor = static_cast<s32>((static_cast<u32>(count) << 3u) + 4u);  // 4 mod 8: never 0 or -1
    u32 position = data;
    const u32 unit = static_cast<u32>(static_cast<s32>(end - start) / divisor) & ~0xFu;
    const u32 small_size = unit << 1u;
    const u32 large_size = unit << 3u;
    if (count > 0) {
        u32 n = 0u;
        while (true) {
            const u32 at = get(0x14u);
            put(game, at + 8u, big_endian(position - out));
            ++n;
            const u32 next = get(0x14u) + 0x20u;
            set(0x14u, next);
            put(game, at + 0xCu, 0u);
            put(game, at, big_endian(large_size));
            put(game, at + 4u, 0u);
            const u32 limit = get(0x5Cu);
            position = large_size + position;
            if (limit == n) break;
        }
    }
    for (u32 left = 2u; left != 0u;) {
        const u32 at = get(0x10u);
        put(game, at + 8u, big_endian(position - out));
        --left;
        position = small_size + position;
        put(game, at, big_endian(small_size));
        put(game, at + 4u, 0u);
        put(game, at + 0xCu, 0u);
        set(0x10u, at + 0x10u);
    }
}

} // namespace gt::game
