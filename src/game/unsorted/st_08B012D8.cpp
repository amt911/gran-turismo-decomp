// Structured rewrites of functions from 08B012D8 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Walks the chain of 84-byte nodes that starts at the index in list +4 (the pool is at owner +0x60): a node with byte +0x51 clear
// is handed to 0x08B014BC after 0x08C46CB0 moves the iterator on. The index left in the cursor goes back to list +4.
void func_08B012D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 list = argument(ctx, 0);
    const u32 owner = argument(ctx, 1);
    GuestFrame frame(ctx, 0xB0u);
    const s32 head = s16_at(rt, list + 4u);
    if (head < 0) {
        give(ctx, static_cast<u32>(head));
        return;
    }
    const u32 pool = owner + 0x60u;
    u32 node = word(rt, pool) + static_cast<u32>(head) * 84u;
    // The cursor {current and previous index halves, 0, pool} and the iterator {unused, pool, node, previous node}.
    const u32 cursor = frame.at(0x60u);
    const u32 iterator = frame.at(0x80u);
    const u32 advanced = frame.at(0x90u);
    put(rt, cursor + 8u, pool);
    put(rt, cursor + 4u, 0u);
    put16(rt, cursor + 2u, 0xFFFFu);
    put16(rt, cursor, node != 0u ? static_cast<u32>(head) : 0xFFFFFFFFu);
    put(rt, iterator + 4u, pool);
    put(rt, iterator, word(rt, frame.at(0x40u)));
    put(rt, iterator + 8u, node);
    put(rt, iterator + 0xCu, 0u);
    node = word(rt, iterator + 8u);
    while (node != 0u) {
        if (u8_at(rt, node + 0x51u) == 0u) {
            call(rt, ctx, 0x08C46CB0u, {advanced, cursor, iterator, 0u});
            const u32 unused = word(rt, advanced);
            const u32 next_pool = word(rt, advanced + 4u);
            put(rt, iterator, unused);
            put(rt, iterator + 4u, next_pool);
            const u32 next_node = word(rt, advanced + 8u);
            const u32 previous = word(rt, advanced + 0xCu);
            put(rt, iterator + 8u, next_node);
            put(rt, iterator + 0xCu, previous);
            call(rt, ctx, 0x08B014BCu, {owner, node});
        } else {
            put(rt, iterator + 0xCu, node);
            const s32 next = s16_at(rt, node + 0x52u);
            u32 next_node = 0u;
            if (next >= 0) next_node = word(rt, word(rt, iterator + 4u)) + static_cast<u32>(next) * 84u;
            put(rt, iterator + 8u, next_node);
        }
        node = word(rt, iterator + 8u);
    }
    const s32 last = s16_at(rt, cursor);
    put16(rt, list + 4u, static_cast<u32>(last));
    give(ctx, static_cast<u32>(last));
}

// Inserts a copy of a 0xF0-byte record into the container (appended when its slot half is -1, else written at that slot),
// makes it the newest index, counts it and, if record bit 0x80 of +0xE2 is clear, lists its index. Returns the element.
void func_08B02938(Runtime &rt, AllegrexContext &ctx) {
    const u32 container = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    GuestFrame frame(ctx, 0x90u);
    const u32 slot_address = container + 0xCu;
    const s32 slot = s16_at(rt, slot_address);
    u32 element;
    if (slot == -1) {
        u32 end = word(rt, container + 4u);
        if (end == word(rt, container + 8u)) {
            call(rt, ctx, 0x08C48488u, {container, end, record});
            end = word(rt, container + 4u);
        } else {
            if (end != 0u) {
                for (u32 offset = 0u; offset < 0xF0u; offset += 4u) put(rt, end + offset, word(rt, record + offset));
                end = word(rt, container + 4u);
            }
            end += 0xF0u;
            put(rt, container + 4u, end);
        }
        element = end - 0xF0u;
        if (element == 0u) {
            give(ctx, 0u);
            return;
        }
    } else {
        element = 0u;
        if (slot >= 0) element = word(rt, word(rt, container + 0x14u)) + static_cast<u32>(slot) * 0xF0u;
        const u32 table = word(rt, slot_address + 8u);
        u32 at = 0u;
        if (slot >= 0) at = word(rt, table) + static_cast<u32>(slot) * 0xF0u;
        // The iterator {unused, table, position, 0} that 0x08C48120 takes.
        put(rt, frame.at(0x14u), word(rt, frame.at(0x34u)));
        put(rt, frame.at(0x18u), table);
        put(rt, frame.at(0x1Cu), at);
        put(rt, frame.at(0x20u), 0u);
        call(rt, ctx, 0x08C48120u, {frame.at(0x60u), slot_address, frame.at(0x14u), table, slot_address});
        for (u32 offset = 0u; offset < 0xF0u; offset += 0x10u) {
            const u32 first = word(rt, record + offset);
            const u32 second = word(rt, record + offset + 4u);
            const u32 third = word(rt, record + offset + 8u);
            const u32 fourth = word(rt, record + offset + 0xCu);
            put(rt, element + offset, first);
            put(rt, element + offset + 4u, second);
            put(rt, element + offset + 8u, third);
            put(rt, element + offset + 0xCu, fourth);
        }
    }
    const u32 index = record_index_r11(element - word(rt, container));
    put16(rt, element + 0xE8u, u16_at(rt, container + 0x1Cu));
    s32 newest = -1;
    if (element != 0u) newest = static_cast<s16>(record_index_r11(element - word(rt, word(rt, container + 0x24u))));
    const u32 indices = container + 0x1Cu;
    if (s16_at(rt, indices) == -1) put16(rt, indices + 2u, static_cast<u32>(newest));
    const u32 count = word(rt, indices + 4u);
    put16(rt, indices, static_cast<u32>(newest));
    put(rt, indices + 4u, count + 1u);
    if ((u16_at(rt, record + 0xE2u) & 0x80u) == 0u) {
        const u32 list = container + 0x2Cu;
        const u32 list_end = word(rt, list + 4u);
        const u32 capacity_end = word(rt, list + 8u);
        const u32 half_index = static_cast<u32>(static_cast<s16>(index));
        put16(rt, frame.at(0u), half_index);
        if (list_end == capacity_end) {
            call(rt, ctx, 0x08C47EA4u, {list, list_end, frame.at(0u), index});
        } else if (list_end == 0u) {
            put(rt, list + 4u, 2u);
        } else {
            put16(rt, list_end, half_index);
            put(rt, list + 4u, word(rt, list + 4u) + 2u);
        }
    }
    give(ctx, element);
}

// Under the lock at object+4: the integer at +0x108 plus the float each node of the list at +0xFC reports (virtual +0x14 of
// its item), divided by the count at +0x104; 1.0 when the count is 0.
void func_08B0E4B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08B34888u, {object + 4u});
    const float raw = float_at(rt, object + 0x108u);
    give_float(ctx, raw);  // f0 holds the unconverted integer when the first item is asked: an empty method hands it back
    float total = static_cast<float>(signed_of(bits_of(raw)));
    for (u32 node = word(rt, object + 0xFCu); node != 0u; node = word(rt, node + 8u)) {
        const u32 item = word(rt, node);
        const u32 table = word(rt, item);
        total += call_float(rt, ctx, word(rt, table + 0x14u), {item});
    }
    float ratio = 1.0f;
    const s32 count = s32_at(rt, object + 0x104u);
    if (count != 0) ratio = total / static_cast<float>(count);
    call(rt, ctx, 0x08B34B24u, {object + 4u});
    give_float(ctx, ratio);
}

// Copies 0x1A8 bytes from source into the piece that 0x08B2F948 finds (key = first word of source), under the lock at
// object+0x8FC. v0 = 0 when no piece was found, and then nothing is locked.
void func_08B2F950(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 piece = call(rt, ctx, 0x08B2F948u, {object, word(rt, source)});
    if (piece == 0u) return;
    const u32 lock = object + 0x8FCu;
    call(rt, ctx, guest::heap_lock, {lock});
    for (u32 offset = 0u; offset < 0x1A0u; offset += 0x10u) {
        const u32 first = word(rt, source + offset);
        const u32 second = word(rt, source + offset + 4u);
        const u32 third = word(rt, source + offset + 8u);
        const u32 fourth = word(rt, source + offset + 0xCu);
        put(rt, piece + offset, first);
        put(rt, piece + offset + 4u, second);
        put(rt, piece + offset + 8u, third);
        put(rt, piece + offset + 0xCu, fourth);
    }
    const u32 tail_high = word(rt, source + 0x1A4u);
    const u32 tail_low = word(rt, source + 0x1A0u);
    put(rt, piece + 0x1A4u, tail_high);
    put(rt, piece + 0x1A0u, tail_low);
    give(ctx, tail_high);
    tail_call(ctx, guest::heap_unlock, {lock});
}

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

// Selector 1 with value 0xFFFF: calls 0x08B32A98 and 0x08B218D4, relinks the list head at 0x08D773F0 to the block at
// 0x08D691A4, then tail-calls 0x08B20BE0. Selector 0 with value 0xFFFF: calls 0x08B20BF8 and 0x08B218E8, then tail-calls
// the virtual +0 of the block at 0x08D69198. Selectors 0 and 1 with another value return 0xFFFF, other selectors 1.
void func_08B32DA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 selector = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    if (selector > 1u) {
        give(ctx, 1u);
        return;
    }
    if (value != 0xFFFFu) {
        give(ctx, 0xFFFFu);
        return;
    }
    if (selector == 1u) {
        call(rt, ctx, 0x08B32A98u, {0x08D69198u, 0x08D691B4u});
        call(rt, ctx, 0x08B218D4u, {0x08D691ACu, word(rt, 0x08CE0C8Cu), 0x08D69198u});
        const u32 old = word(rt, 0x08D773F0u);
        put(rt, 0x08D773F0u, 0x08D691A4u);
        put(rt, 0x08D691A4u, old);
        put(rt, 0x08D691A8u, 0x08D691ACu);
        give(ctx, 0x08D70000u);
        tail_call(ctx, 0x08B20BE0u, {0x08D6918Cu, 0x08B32A3Cu, 0x08B32A54u, 0x08B32A6Cu});
    } else {
        call(rt, ctx, 0x08B20BF8u, {0x08D6918Cu});
        call(rt, ctx, 0x08B218E8u, {0x08D691ACu});
        const u32 block = word(rt, 0x08D69198u);
        give(ctx, block);
        tail_call(ctx, word(rt, block), {0x08D69198u});
    }
}

} // namespace st_08B012D8
} // namespace gt::game

GT_DECOMP(0x08B012D8u, gt::game::st_08B012D8::func_08B012D8, gt::ReturnKind::Word);
GT_DECOMP(0x08B02938u, gt::game::st_08B012D8::func_08B02938, gt::ReturnKind::Word);
GT_DECOMP(0x08B0E4B8u, gt::game::st_08B012D8::func_08B0E4B8, gt::ReturnKind::Float);
GT_DECOMP(0x08B2F950u, gt::game::st_08B012D8::func_08B2F950, gt::ReturnKind::Word);
GT_DECOMP(0x08B3120Cu, gt::game::st_08B012D8::func_08B3120C, gt::ReturnKind::Word);
GT_DECOMP(0x08B32DA0u, gt::game::st_08B012D8::func_08B32DA0, gt::ReturnKind::Word);
