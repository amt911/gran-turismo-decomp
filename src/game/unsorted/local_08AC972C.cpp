// Functions that share the helpers of this file.
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Searches the objects of the array at word(table+4)+0x30 for the one whose range [running, running + count) holds `index`;
// copies that element to `destination` (size bytes, the last one zeroed) and returns 1, else clears destination and returns 0.
GT_FUNCTION(0x08AC972Cu, func_08AC972C, Word, (Game &game, u32, u32 destination, u32 size, u32 table, u32 index, u32, u32, u32)) {
    Frame frame(game, 0x40u);
    const SavedAndReloaded saved(game, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u},
                                               {21u, 0x24u}, {22u, 0x28u}, {23u, 0x2Cu}, {30u, 0x30u}, {31u, 0x34u}});
    VisibleRegisters visible(game);
    visible.set(8u, frame.at(0u));
    visible.set(6u, size);
    visible.set(5u, destination);
    const u32 begin = word(game, table + 4u) + 0x30u;
    visible.set(1u, begin);
    u32 cursor = word(game, begin);
    u32 end = word(game, begin + 4u);
    visible.set(4u, index);
    VariableFrame block(game, 0u);
    if (cursor != end) {
        const u32 end_byte = destination + size;
        visible.set(7u, end_byte);
        u32 running = 0u;
        visible.set(2u, running);
        while (cursor != end) {
            const u32 element = word(game, cursor);
            cursor += 4u;
            visible.set(0u, cursor);
            if (element != 0u) {
                const u32 inner = word(game, element + 0x10u);
                visible.set(3u, inner);
                const u32 count = func_08ADC988(game, inner, 0u);
                const u32 stop = count + running;
                if (signed_of(index) >= signed_of(running)) {
                    if (signed_of(index) < signed_of(stop)) {
                        visible.set(1u, block.base());
                        const u32 buffer = block.alloca_bytes(count * 4u, 0x1Eu, 4u);
                        func_08ADC988(game, inner, buffer);
                        const u32 chosen = word(game, buffer + (index - running) * 4u);
                        func_08B7C830(game, destination, chosen, size);
                        put8(game, end_byte - 1u, 0u);
                        return 1u;
                    }
                }
                end = word(game, begin + 4u);
                running = stop;
                visible.set(2u, running);
            }
        }
    }
    put8(game, destination, 0u);
    return 0u;
}

// Asks each record of the list func_08ADB39C writes (a stack table sized from word(0x08D40630)) for `key`; the first that answers
// gives its word at +8 to *out (when out is not null) and the result is 1, else 0. extra_a..c go on to func_08ADC4E0.
GT_FUNCTION(0x08ADC764u, func_08ADC764, Word, (Game &game, u32 key, u32 out, u32 extra_a, u32 extra_b, u32 extra_c)) {
    Frame frame(game, 0x50u);
    const SavedAndReloaded saved(game, frame, {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {19u, 0x2Cu}, {20u, 0x30u},
                                               {21u, 0x34u}, {22u, 0x38u}, {23u, 0x3Cu}, {30u, 0x40u}, {31u, 0x44u}});
    VisibleRegisters visible(game);
    visible.set(8u, frame.at(0u));
    visible.set(7u, extra_a);
    visible.set(6u, extra_b);
    visible.set(5u, extra_c);
    visible.set(4u, key);
    visible.set(2u, 0u);
    const u32 out_slot = frame.at(0u);
    put(game, out_slot, out);
    func_08AEB808(game);
    VariableFrame block(game, 0u);
    const u32 table = block.alloca_bytes(word(game, 0x08D40630u) * 4u, 0xFu, 4u);
    const u32 count = func_08ADB39C(game, table);
    visible.set(3u, count);
    func_08AEB82C(game);
    visible.set(0u, table);
    for (s32 index = 0; index < signed_of(count); ++index) {
        const u32 slot = table + static_cast<u32>(index) * 4u;
        const u32 record = word(game, slot);
        visible.set(0u, slot);
        visible.set(1u, record);
        visible.set(2u, static_cast<u32>(index) + 1u);
        if (func_08ADC4E0(game, word(game, record + 8u), key, extra_a, extra_b, extra_c) == 0u) continue;
        if (word(game, out_slot) != 0u) {
            const u32 target = word(game, out_slot);
            put(game, target, word(game, record + 8u));
        }
        return 1u;
    }
    return 0u;
}

// Collects the non-empty records (three words) of the 16 slots at self+0x928 (stride 0x98) into a stack list (count, then 0x10 bytes
// per entry), up to word(self+0x10) of them, under the lock at self+0x8FC; then func_08B308FC takes them.
GT_FUNCTION(0x08B3120Cu, func_08B3120C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    const SavedAndReloaded saved(game, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u},
                                               {21u, 0x24u}, {30u, 0x28u}, {31u, 0x2Cu}});
    VisibleRegisters visible(game);
    const u32 lock = self + 0x8FCu;
    visible.set(8u, frame.at(0u));
    visible.set(4u, lock);
    visible.set(2u, 0u);
    visible.set(1u, self);
    const u32 count = word(game, self + 0x10u);
    const u32 entry_size = count * 0x10u + 4u;
    VariableFrame block(game, 0u);
    const u32 list = block.alloca_bytes(count * 0x10u, 0x20u, 4u);
    visible.set(5u, entry_size);
    gt_libc_memset(game, list, 0u, entry_size);
    const u32 header = word(game, self + 0x10u);
    visible.set(3u, list);
    put(game, list, header);
    u32 cursor = list + 4u;
    visible.set(0u, cursor);
    gt_libc_page_heap_heap_lock(game, lock);
    u32 collected = 0u;
    for (u32 slot = 0u; slot < 16u; ++slot) {
        const u32 record = self + 0x928u + slot * 0x98u;
        const u32 first = word(game, record);
        const u32 second = word(game, record + 4u);
        if ((first | second) == 0u) continue;
        const u32 limit = word(game, self + 0x10u);
        const u32 third = word(game, record + 8u);
        ++collected;
        put(game, cursor, first);
        put(game, cursor + 4u, second);
        put(game, cursor + 8u, third);
        if (collected == limit) {
            cursor += 0x10u;
            break;
        }
        cursor += 0x10u;
    }
    visible.set(0u, cursor);
    visible.set(2u, collected);
    const u32 left = gt_libc_page_heap_heap_unlock(game, lock);
    if (collected == 0u) return left;
    const u32 size = entry_size - (word(game, self + 0x10u) - collected) * 0x10u;
    put(game, list, collected);
    return func_08B308FC(game, self, list, size, 4u, 1u, 1u);
}

} // namespace gt::game
