// Structured rewrites of functions from 08B012D8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B012D8 {

using namespace gt::game::structured;

namespace {

// (record index of an address) The original divides an offset by 240 as an exact division: >> 4, then times the inverse of 15.
static u32 record_index_r11(u32 offset) {
    return static_cast<u32>(signed_of(offset) >> 4) * 0xEEEEEEEFu;
}

} // namespace

// Collects the non-empty records of the 16 slots at this+0x928 (stride 0x98; a record is three words) into a stack list
// (first word = count, then 0x10 bytes per entry), up to word(this+0x10) of them, under the lock at this+0x8FC; then
// 0x08B308FC(this, list, size, 4, 1, 1) takes them. v0 is left by that call or by the unlock.
void func_08B3120C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestVarFrame frame(ctx, 0x30u);
    const u32 count = word(rt, self + 0x10u);
    const u32 entry_size = count * 0x10u + 4u;
    const u32 base = frame.alloca_bytes(count * 0x10u, 0x20u, 4u);
    call(rt, ctx, guest::memset, {base, 0u, entry_size});
    put(rt, base, word(rt, self + 0x10u));
    const u32 lock = self + 0x8FCu;
    call(rt, ctx, guest::heap_lock, {lock});
    u32 collected = 0u;
    u32 cursor = base + 4u;
    for (u32 slot = 0u; slot < 16u; ++slot) {
        const u32 record = self + 0x928u + slot * 0x98u;
        const u32 first = word(rt, record);
        const u32 second = word(rt, record + 4u);
        if ((first | second) == 0u) continue;
        const u32 limit = word(rt, self + 0x10u);
        const u32 third = word(rt, record + 8u);
        ++collected;
        put(rt, cursor, first);
        put(rt, cursor + 4u, second);
        put(rt, cursor + 8u, third);
        cursor += 0x10u;
        if (collected == limit) break;
    }
    call(rt, ctx, guest::heap_unlock, {lock});
    if (collected > 0u) {
        const u32 size = entry_size - (word(rt, self + 0x10u) - collected) * 0x10u;
        put(rt, base, collected);
        call(rt, ctx, 0x08B308FCu, {self, base, size, 4u, 1u, 1u});
    }
}

} // namespace st_08B012D8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B012D8;

// Walks the chain of 84-byte nodes that starts at the index in list +4 (the pool is at owner +0x60): a node with byte +0x51 clear
// is handed to 0x08B014BC after 0x08C46CB0 moves the iterator on. The index left in the cursor goes back to list +4.
GT_FUNCTION(0x08B012D8u, func_08B012D8, Void, (Game &game, u32 list, u32 owner)) {
    Frame frame(game, 0xB0u);
    const s32 head = s16_at(game, list + 4u);
    if (head < 0) {
        return;
    }
    const u32 pool = owner + 0x60u;
    u32 node = word(game, pool) + static_cast<u32>(head) * 84u;
    // The cursor {current and previous index halves, 0, pool} and the iterator {unused, pool, node, previous node}.
    const u32 cursor = frame.at(0x60u);
    const u32 iterator = frame.at(0x80u);
    const u32 advanced = frame.at(0x90u);
    put(game, cursor + 8u, pool);
    put(game, cursor + 4u, 0u);
    put16(game, cursor + 2u, 0xFFFFu);
    put16(game, cursor, node != 0u ? static_cast<u32>(head) : 0xFFFFFFFFu);
    put(game, iterator + 4u, pool);
    put(game, iterator, word(game, frame.at(0x40u)));
    put(game, iterator + 8u, node);
    put(game, iterator + 0xCu, 0u);
    node = word(game, iterator + 8u);
    while (node != 0u) {
        if (u8_at(game, node + 0x51u) == 0u) {
            func_08C46CB0(game, advanced, cursor, iterator);
            const u32 unused = word(game, advanced);
            const u32 next_pool = word(game, advanced + 4u);
            put(game, iterator, unused);
            put(game, iterator + 4u, next_pool);
            const u32 next_node = word(game, advanced + 8u);
            const u32 previous = word(game, advanced + 0xCu);
            put(game, iterator + 8u, next_node);
            put(game, iterator + 0xCu, previous);
            func_08B014BC(game, owner, node);
        } else {
            put(game, iterator + 0xCu, node);
            const s32 next = s16_at(game, node + 0x52u);
            u32 next_node = 0u;
            if (next >= 0) next_node = word(game, word(game, iterator + 4u)) + static_cast<u32>(next) * 84u;
            put(game, iterator + 8u, next_node);
        }
        node = word(game, iterator + 8u);
    }
    const s32 last = s16_at(game, cursor);
    put16(game, list + 4u, static_cast<u32>(last));
}

// Inserts a copy of a 0xF0-byte record into the container (appended when its slot half is -1, else written at that slot),
// makes it the newest index, counts it and, if record bit 0x80 of +0xE2 is clear, lists its index. Returns the element.
GT_FUNCTION(0x08B02938u, func_08B02938, Word, (Game &game, u32 container, u32 record)) {
    Frame frame(game, 0x90u);
    const u32 slot_address = container + 0xCu;
    const s32 slot = s16_at(game, slot_address);
    u32 element;
    if (slot == -1) {
        u32 end = word(game, container + 4u);
        if (end == word(game, container + 8u)) {
            func_08C48488(game, container, end, record);
            end = word(game, container + 4u);
        } else {
            if (end != 0u) {
                for (u32 offset = 0u; offset < 0xF0u; offset += 4u) put(game, end + offset, word(game, record + offset));
                end = word(game, container + 4u);
            }
            end += 0xF0u;
            put(game, container + 4u, end);
        }
        element = end - 0xF0u;
        if (element == 0u) {
            return 0u;
        }
    } else {
        element = 0u;
        if (slot >= 0) element = word(game, word(game, container + 0x14u)) + static_cast<u32>(slot) * 0xF0u;
        const u32 table = word(game, slot_address + 8u);
        u32 at = 0u;
        if (slot >= 0) at = word(game, table) + static_cast<u32>(slot) * 0xF0u;
        // The iterator {unused, table, position, 0} that 0x08C48120 takes.
        put(game, frame.at(0x14u), word(game, frame.at(0x34u)));
        put(game, frame.at(0x18u), table);
        put(game, frame.at(0x1Cu), at);
        put(game, frame.at(0x20u), 0u);
        func_08C48120(game, frame.at(0x60u), slot_address, frame.at(0x14u));
        for (u32 offset = 0u; offset < 0xF0u; offset += 0x10u) {
            const u32 first = word(game, record + offset);
            const u32 second = word(game, record + offset + 4u);
            const u32 third = word(game, record + offset + 8u);
            const u32 fourth = word(game, record + offset + 0xCu);
            put(game, element + offset, first);
            put(game, element + offset + 4u, second);
            put(game, element + offset + 8u, third);
            put(game, element + offset + 0xCu, fourth);
        }
    }
    const u32 index = record_index_r11(element - word(game, container));
    put16(game, element + 0xE8u, u16_at(game, container + 0x1Cu));
    s32 newest = -1;
    if (element != 0u) newest = static_cast<s16>(record_index_r11(element - word(game, word(game, container + 0x24u))));
    const u32 indices = container + 0x1Cu;
    if (s16_at(game, indices) == -1) put16(game, indices + 2u, static_cast<u32>(newest));
    const u32 count = word(game, indices + 4u);
    put16(game, indices, static_cast<u32>(newest));
    put(game, indices + 4u, count + 1u);
    if ((u16_at(game, record + 0xE2u) & 0x80u) == 0u) {
        const u32 list = container + 0x2Cu;
        const u32 list_end = word(game, list + 4u);
        const u32 capacity_end = word(game, list + 8u);
        const u32 half_index = static_cast<u32>(static_cast<s16>(index));
        put16(game, frame.at(0u), half_index);
        if (list_end == capacity_end) {
            func_08C47EA4(game, list, list_end, frame.at(0u));
        } else if (list_end == 0u) {
            put(game, list + 4u, 2u);
        } else {
            put16(game, list_end, half_index);
            put(game, list + 4u, word(game, list + 4u) + 2u);
        }
    }
    return element;
}

// Under the lock at object+4: the integer at +0x108 plus the float each node of the list at +0xFC reports (virtual +0x14 of
// its item), divided by the count at +0x104; 1.0 when the count is 0.
GT_FUNCTION(0x08B0E4B8u, func_08B0E4B8, Float, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    func_08B34888(game, object + 4u);
    const float raw = float_at(game, object + 0x108u);
      // f0 holds the unconverted integer when the first item is asked: an empty method hands it back
    float total = static_cast<float>(signed_of(bits_of(raw)));
    for (u32 node = word(game, object + 0xFCu); node != 0u; node = word(game, node + 8u)) {
        const u32 item = word(game, node);
        const u32 table = word(game, item);
        total += call_pointer(game, word(game, table + 0x14u), {item}).f0;
    }
    float ratio = 1.0f;
    const s32 count = s32_at(game, object + 0x104u);
    if (count != 0) ratio = total / static_cast<float>(count);
    func_08B34B24(game, object + 4u);
    return ratio;
}

// Copies 0x1A8 bytes from source into the piece that 0x08B2F948 finds (key = first word of source), under the lock at
// object+0x8FC. v0 = 0 when no piece was found, and then nothing is locked.
GT_FUNCTION(0x08B2F950u, func_08B2F950, Void, (Game &game, u32 object, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 piece = func_08B2F948(game, object, word(game, source));
    if (piece == 0u) return;
    const u32 lock = object + 0x8FCu;
    gt_libc_page_heap_heap_lock(game, lock);
    for (u32 offset = 0u; offset < 0x1A0u; offset += 0x10u) {
        const u32 first = word(game, source + offset);
        const u32 second = word(game, source + offset + 4u);
        const u32 third = word(game, source + offset + 8u);
        const u32 fourth = word(game, source + offset + 0xCu);
        put(game, piece + offset, first);
        put(game, piece + offset + 4u, second);
        put(game, piece + offset + 8u, third);
        put(game, piece + offset + 0xCu, fourth);
    }
    const u32 tail_high = word(game, source + 0x1A4u);
    const u32 tail_low = word(game, source + 0x1A0u);
    put(game, piece + 0x1A4u, tail_high);
    put(game, piece + 0x1A0u, tail_low);
    frame.close();
    gt_libc_page_heap_heap_unlock(game, lock);
}

// Selector 1 with value 0xFFFF: calls 0x08B32A98 and 0x08B218D4, relinks the list head at 0x08D773F0 to the block at
// 0x08D691A4, then tail-calls 0x08B20BE0. Selector 0 with value 0xFFFF: calls 0x08B20BF8 and 0x08B218E8, then tail-calls
// the virtual +0 of the block at 0x08D69198. Selectors 0 and 1 with another value return 0xFFFF, other selectors 1.
GT_FUNCTION(0x08B32DA0u, func_08B32DA0, Void, (Game &game, u32 selector, u32 value)) {
    Frame frame(game, 0x10u);
    if (selector > 1u) {
        return;
    }
    if (value != 0xFFFFu) {
        return;
    }
    if (selector == 1u) {
        func_08B32A98(game, 0x08D69198u, 0x08D691B4u);
        func_08B218D4(game, 0x08D691ACu, word(game, 0x08CE0C8Cu), 0x08D69198u);
        const u32 old = word(game, 0x08D773F0u);
        put(game, 0x08D773F0u, 0x08D691A4u);
        put(game, 0x08D691A4u, old);
        put(game, 0x08D691A8u, 0x08D691ACu);
        frame.close();
        func_08B20BE0(game, 0x08D6918Cu, 0x08B32A3Cu, 0x08B32A54u, 0x08B32A6Cu);
    } else {
        func_08B20BF8(game);
        func_08B218E8(game);
        const u32 block = word(game, 0x08D69198u);
        frame.close();
        call_address(game, word(game, block), {0x08D69198u});
    }
}

} // namespace gt::game

GT_DECOMP(0x08B3120Cu, gt::game::st_08B012D8::func_08B3120C, gt::ReturnKind::Word);
