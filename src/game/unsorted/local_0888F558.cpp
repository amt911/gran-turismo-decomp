// Functions that share the helpers of this file.
#include "gt/globals/08CA0.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/0889.hpp"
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
GT_FUNCTION(0x0888F558u, write_replay_data, Void, (Game &game, u32 stream_in, Ptr<Object_08865F04_2> source_in, u32 replay_in, Ptr<Object_08865F04_2> sizer_in,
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
    set(0x3Cu, count_unmasked_cars(game, get(0x48u)));
    {
        const s32 selected = s32_at(game, frame.at(0x60u));
        set(0x0u, get(0x40u));
        if (selected >= 0) {
            set(0x40u, 1u);
            set(0x0u, 1u);
        }
    }
    const u32 base_size = func_088D4800(game);
    set(0x38u, get_total_size(game));
    const u32 size_34 = func_08894020(game);
    {
        const u32 holder = get(0x58u);
        set(0x34u, size_34);
        set(0x30u, func_08893DBC(game, holder));
    }
    set(0x2Cu, func_088A1978(game));
    set(0x28u, func_088A6C78(game));
    set(0x24u, get_size_aligned_to_sixteen(game));
    const u32 extra_size = func_088D06A4(game);
    const u32 table_size = compute_aligned_total_size(game);
    const u32 record_size = func_088975C8(game);
    const u32 size_20 = get_aligned_size(game);
    u32 result;
    {
        const u32 holder = get(0x58u);
        const u32 stream = get(0x44u);
        const Ptr<Object_08865F04_2> source = get(0x48u);
        const u32 count = get(0x5Cu);
        set(0x20u, size_20);
        result = compute_required_buffer_size(game, stream, source, holder, count);
    }

    // Header.
    const Ptr<Object_0888F558_stream> stream = get(0x44u);
    set(0x1Cu, result);
    const Ptr<Object_0888F558_out> out = stream->f0;
    out->f0 = big_endian(0x52504C59u);
    u32 header_size;
    {
        const u32 cars = get(0x5Cu);
        const u32 count = get(0x0u);
        out->f8 = big_endian(100u);
        const u32 kind = get(0x3Cu);
        out->f4 = 0u;
        header_size = (((cars + count) << 1u) + kind) << 4u;
    }
    const u32 data_start = header_size + 0x198u;
    out->fC = big_endian(stream->f4);
    out->f10 = big_endian(func_088A364C(game));
    out->f14 = big_endian(func_08936408(game));
    out->f18 = 0u;
    out->f1C = 0u;
    const Ptr<u8> name = func_08936410(game);
    libc_strncpy(game, address_of(out->f20), name, 0x40u);
    {
        const Ptr<Object_0888F558_object> object = get(0x44u);
        const u32 end = big_endian(object->f4);
        out->f60 = end;
        out->f68 = big_endian(stack_byte);
        out->f64 = 0u;
        out->f6C = 0u;
    }
    for (u32 n = 0u; n < 4u; ++n) {
        out->f70[n] = 0xFFFFu;
        out->f78[n] = 0u;
        out->f88[n] = 0u;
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
        out->fEC = big_endian(records);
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
        out->f98 = big_endian(base_size);
        set(0x18u, out + 0x178u);
        out->f9C = big_endian(again_38);
        out->fA4 = big_endian(base_size + data_start);
        out->fA8 = big_endian(again_34);
        out->fA0 = big_endian(data_start);
        out->fB0 = big_endian(again_30);
        out->fBC = big_endian(data_start + end_3);
        out->fAC = big_endian(data_start + end_1);
        out->fB4 = big_endian(data_start + end_2);
        out->fB8 = big_endian(again_2c);
        out->fC0 = big_endian(again_28);
        out->fC4 = big_endian(again_24);
        out->fC8 = big_endian(table_size);
        out->fCC = big_endian(total);
        out->fD4 = big_endian(size_20_now);
        out->fDC = big_endian(0x178u);
        out->fE0 = 0u;
        out->fE4 = big_endian(extra_size);
        out->fF0 = big_endian(2u);
        out->fF4 = big_endian(header_size + 0x178u);
        out->fD0 = big_endian(record_size);
        out->fE8 = big_endian(again_5c);
        out->fD8 = big_endian(again_0);
    }
    const u64 stamp = func_08B0E9B0(game, data_08CA0790);
    out->fF8 = big_endian(static_cast<u32>(stamp >> 32u));
    out->fFC = big_endian(static_cast<u32>(stamp));
    gt_libc_memset(game, address_of(out->f100), 0u, 0x78u);

    // Cursors: 0x18 = index records, 0x14 / 0x10 = trailer entries, entry = entry records.
    u32 entry;
    u32 name_size;
    {
        const u32 first_count = get(0x0u);
        const u32 kind = get(0x3Cu);
        const Ptr<Object_0888F558_entry> records = get(0x18u);
        const u32 cars = get(0x5Cu);
        const Ptr<Object_0888F558_object_v2> object = get(0x48u);
        entry = records + (first_count << 5u);
        const Ptr<Object_0888F558_entry> trailer = entry + (kind << 4u);
        const u32 second = trailer + (cars << 5u);
        set(0x10u, second);
        set(0x14u, trailer);
        name_size = write_front_part_to_buffer(game, address_of(object->f4), second + 0x20u);
    }
    const u32 sized = pack_record_and_advance(game, get(0x48u), name_size);
    call_member_virtual_with_argument(game, get(0x48u), sized);
    {
        const u32 size_38 = get(0x38u);
        result = write_block_to_buffer(game, get(0x54u), size_38 + name_size);
    }
    result = write_array_to_buffer(game, get(0x58u), result);
    result = fill_with_filler_bytes(game, get(0x4Cu), address_of(Ptr<Object_08893DD0_result>(result)->f0));
    u32 data;
    {
        const Ptr<Object_08865F04_2> sizer = get(0x50u);
        const u32 cars = get(0x40u);
        set(0xCu, result);
        data = save_selection_to_buffer(game, sizer, fixed_size + result, cars);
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
            const Ptr<Object_0888F558_found> found = get_entry_vehicle_2(game, get(0x48u), car);
            if (found != 0u) {
                const Ptr<Object_0888F558_record> record = get(0x18u);
                const u32 start = get(0xCu);
                record->f0 = big_endian(car);
                const u32 offset = big_endian(start - out);
                const Ptr<Object_088A6DEC_1> start_again = get(0xCu);
                record->f4 = offset;
                Ptr<Object_088A220C_2> written = func_088A6F74(game, address_of(found->f8), start_again);
                record->f8 = big_endian(written - out);
                u32 parts = 0u;
                written = snapshot_car_state_and_advance(game, get(0x4Cu), car, written);
                record->fC = big_endian(written - out);
                set(0xCu, copy_entry_data_to_buffer(game, get(0x48u), car, written));
                record->f14 = big_endian(entry - out);
                set(0x4u, 0u);
                set(0x18u, record + 0x20u);
                record->f18 = 0u;
                record->f1C = 0u;
                for (u32 slot = 0u; slot != 2u;) {
                    const Ptr<Object_088984CC_result> item = func_088984CC(game, get(0x50u), car, slot);
                    const u32 position = big_endian(data - out);
                    const Ptr<Object_0888F558_entry> here = entry;
                    ++slot;
                    if (item != 0u) {
                        Ptr<Object_0888F558_entry>(entry)->f0 = position;
                        const u32 stop = copy_record_out(game, address_of(item->f20), data);
                        Ptr<Object_0888F558_entry>(entry)->f4 = big_endian(stop - out);
                        const u32 zero = get(0x4u);
                        ++parts;
                        Ptr<Object_0888F558_entry>(entry)->fC = zero;
                        here->f8 = zero;
                        const Ptr<Object_0888F558_table> table = item->f0;
                        const u32 method = table->f6C;
                        entry += 0x10u;
                        data = call_pointer(game, method, {item, car, stop}).v0;
                    }
                }
                record->f10 = big_endian(parts);
            }
            const u32 span = get(0x64u);
            const u32 first = get(0x8u);
            ++car;
            if (span + first == car) break;
        }
    }

    // Trailer entries.
    const Ptr<Object_0888F558_object_v3> object = get(0x44u);
    const s32 count = s32_at(game, frame.at(0x5Cu));
    const u32 start = get(0x1Cu);
    const u32 end = object->f4;
    const s32 divisor = static_cast<s32>((static_cast<u32>(count) << 3u) + 4u);  // 4 mod 8: never 0 or -1
    Ptr<Object_088975D0_1> position = data;
    const u32 unit = static_cast<u32>(static_cast<s32>(end - start) / divisor) & ~0xFu;
    const u32 small_size = unit << 1u;
    const u32 large_size = unit << 3u;
    if (count > 0) {
        u32 n = 0u;
        while (true) {
            const Ptr<Object_0888F558_at_> at = get(0x14u);
            at->f8 = big_endian(position - out);
            ++n;
            const u32 next = get(0x14u) + 0x20u;
            set(0x14u, next);
            at->fC = 0u;
            at->f0 = big_endian(large_size);
            at->f4 = 0u;
            const u32 limit = get(0x5Cu);
            position = large_size + position;
            if (limit == n) break;
        }
    }
    for (u32 left = 2u; left != 0u;) {
        const Ptr<Object_0888F558_at__v2> at = get(0x10u);
        at->f8 = big_endian(position - out);
        --left;
        position = small_size + position;
        at->f0 = big_endian(small_size);
        at->f4 = 0u;
        at->fC = 0u;
        set(0x10u, at + 0x10u);
    }
}

} // namespace gt::game
