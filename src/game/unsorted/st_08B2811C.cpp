// Structured rewrites of functions from 08B2811C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B2811C {

using namespace gt::game::structured;

namespace {

// Sends the first `count` input bytes (at least one) through 0x08B272D4(compressor, byte).
static void copy_bytes_856(Runtime &rt, AllegrexContext &ctx, u32 compressor, u32 input, s32 count) {
    s32 index = 0;
    do {
        const u32 value = u8_at(rt, input + static_cast<u32>(index));
        ++index;
        call(rt, ctx, 0x08B272D4u, {compressor, value});
    } while (count != index);
}

// Emits `first` as a literal symbol and copies that byte. v0 = 1, or -1 when the push was refused.
static void emit_literal_856(Runtime &rt, AllegrexContext &ctx, u32 compressor, u32 input, u32 first) {
    if (call(rt, ctx, 0x08B273A0u, {compressor, first}) == 0u) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    call(rt, ctx, 0x08B2740Cu, {compressor, u8_at(rt, input)});
    copy_bytes_856(rt, ctx, compressor, input, 1);
    give(ctx, 1u);
}

// True when the 64-bit value hi:lo is below the unsigned 64-bit entry at `offset` of the table at 0x08C93940.
static bool below_pair_856(Runtime &rt, u32 hi, u32 lo, u32 offset) {
    const u32 entry = 0x08C93940u + offset;
    const u32 high = word(rt, entry + 4u);
    if (hi < high) return true;
    return high == hi && lo < word(rt, entry);
}

} // namespace

// One LZ77 step of compressor a0 on input a1 with a2 bytes available: emits a literal or a length/distance pair.
// Returns the number of input bytes covered, or -1 when the output refused a push.
void func_08B2811C(Runtime &rt, AllegrexContext &ctx) {
    const u32 compressor = argument(ctx, 0);
    const u32 input = argument(ctx, 1);
    const s32 available = signed_of(argument(ctx, 2));
    GuestFrame frame(ctx, 0x20u);
    const u32 first = u8_at(rt, input);
    if (available < 3) {
        emit_literal_856(rt, ctx, compressor, input, first);
        return;
    }
    const u32 heads = word(rt, compressor + 0x14u);
    u32 budget = word(rt, compressor + 0x30u);
    s32 node = s16_at(rt, heads + first * 2u);
    if (node < 0) {
        emit_literal_856(rt, ctx, compressor, input, first);
        return;
    }
    const s32 limit = available < 0x102 ? available : 0x102;
    const u32 position = u16_at(rt, compressor + 0x1Cu);
    s32 best = 0;
    u32 best_node = 0xFFFFFFFFu;
    do {
        s32 distance = signed_of(position - static_cast<u32>(node));
        if (distance < 0) distance += 0x8000;
        const s32 length = distance + 1 < limit ? distance + 1 : limit;
        s32 remaining = length - 1;
        u32 index = (static_cast<u32>(node) + 1u) & 0x7FFFu;
        if (remaining != 0) {
            const u32 ring = word(rt, compressor + 0x10u);
            u32 cursor = input + 1u;
            if (u8_at(rt, cursor) == u8_at(rt, ring + index)) {
                const u32 end = cursor + static_cast<u32>(remaining);
                do {
                    index = (index + 1u) & 0x7FFFu;
                    ++cursor;
                    --remaining;
                } while (cursor != end && u8_at(rt, ring + index) == u8_at(rt, cursor));
            }
        }
        s32 matched = length - remaining;
        if (remaining == 0) {
            // The whole candidate matched: the run may go on by repeating the input from its start.
            const u32 rest = static_cast<u32>(limit - length);
            const u32 next = input + static_cast<u32>(length);
            if (rest != 0u && u8_at(rt, next) == first) {
                u32 extra = 1u;
                while (extra != rest && u8_at(rt, next + extra) == u8_at(rt, input + extra)) ++extra;
                matched += signed_of(extra);
            }
        }
        budget -= static_cast<u32>(matched);
        if (best < matched) {
            best = matched;
            best_node = static_cast<u32>(node);
            if (matched >= 0x102) break;
        }
        if (signed_of(budget) < 0) break;
        node = s16_at(rt, word(rt, compressor + 0x18u) + static_cast<u32>(node) * 4u);
    } while (node >= 0);

    if (best < 3) {
        emit_literal_856(rt, ctx, compressor, input, first);
        return;
    }

    // The length symbol and its extra bits.
    const u32 length_class = u8_at(rt, 0x08C93800u + static_cast<u32>(best) - 3u);
    const u32 symbol = length_class + 0x101u;
    const u32 length_bits = u8_at(rt, 0x08C937C0u + length_class);
    if (call(rt, ctx, 0x08B273A0u, {compressor, symbol}) == 0u) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    call(rt, ctx, 0x08B2740Cu, {compressor, symbol});
    if (length_bits != 0u) {
        const u32 extra = ((1u << (length_bits & 31u)) - 1u) & (static_cast<u32>(best) - 3u);
        if (call(rt, ctx, 0x08B273A0u, {compressor, extra}) == 0u) {
            give(ctx, 0xFFFFFFFFu);
            return;
        }
    }

    // Binary search of the distance in the table of range starts, then the distance symbol and its extra bits.
    const u32 distance = ((u16_at(rt, compressor + 0x1Cu) - best_node) & 0x7FFFu) + 1u;
    s32 low = 0;
    s32 high = 0x1E;
    s32 middle;
    while (true) {
        middle = static_cast<s8>((low + high) >> 1);
        const u32 range = 0x08C93900u + static_cast<u32>(middle) * 2u;
        if (distance < u16_at(rt, range)) {
            high = middle;
        } else if (distance < u16_at(rt, range + 2u)) {
            break;
        } else {
            low = static_cast<s8>(middle + 1);
        }
    }
    const u32 distance_class = static_cast<u32>(middle) & 0xFFu;
    const u32 distance_bits = u8_at(rt, 0x08C937E0u + distance_class);
    if (call(rt, ctx, 0x08B273A0u, {compressor, distance_class}) == 0u) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    call(rt, ctx, 0x08B27428u, {compressor, distance_class});
    if (distance_bits != 0u) {
        const u32 extra = ((1u << (distance_bits & 31u)) - 1u) & (distance - 1u);
        if (call(rt, ctx, 0x08B273A0u, {compressor, extra}) == 0u) {
            give(ctx, 0xFFFFFFFFu);
            return;
        }
    }
    copy_bytes_856(rt, ctx, compressor, input, best);
    give(ctx, static_cast<u32>(best));
}

// Class (0 to 0x12) of the unsigned 64-bit number a1:a0, found by comparing it with tables of thresholds.
void func_08B29070(Runtime &rt, AllegrexContext &ctx) {
    const u32 lo = argument(ctx, 0);
    const u32 hi = argument(ctx, 1);
    u32 result;
    if (hi == 0u) {
        const u32 table = 0x08C93A00u;
        if (lo < word(rt, table + 0x14u)) {
            if (lo < 100u) result = lo >= 10u ? 1u : 0u;
            else if (lo >= 10000u) result = 4u;
            else result = lo >= 1000u ? 3u : 2u;
        } else if (lo < word(rt, table + 0x1Cu)) {
            result = lo >= word(rt, table + 0x18u) ? 6u : 5u;
        } else if (lo >= word(rt, table + 0x24u)) {
            result = 9u;
        } else {
            result = lo >= word(rt, table + 0x20u) ? 8u : 7u;
        }
    } else if (below_pair_856(rt, hi, lo, 0x70u)) {
        if (!below_pair_856(rt, hi, lo, 0x60u)) result = below_pair_856(rt, hi, lo, 0x68u) ? 0xCu : 0xDu;
        else if (!below_pair_856(rt, hi, lo, 0x58u)) result = 0xBu;
        else result = below_pair_856(rt, hi, lo, 0x50u) ? 9u : 0xAu;
    } else if (below_pair_856(rt, hi, lo, 0x90u)) {
        if (below_pair_856(rt, hi, lo, 0x80u)) result = below_pair_856(rt, hi, lo, 0x78u) ? 0xEu : 0xFu;
        else result = below_pair_856(rt, hi, lo, 0x88u) ? 0x10u : 0x11u;
    } else {
        result = 0x12u;
    }
    give(ctx, result);
}

// CRC a0 updated over the a2 bytes at a1, most significant byte first (table at 0x08CD9E88).
void func_08B29E00(Runtime &rt, AllegrexContext &ctx) {
    u32 crc = argument(ctx, 0);
    const u32 end = argument(ctx, 1) + argument(ctx, 2);
    for (u32 cursor = argument(ctx, 1); cursor != end; ++cursor) {
        crc = word(rt, 0x08CD9E88u + (u8_at(rt, cursor) ^ (crc >> 24)) * 4u) ^ (crc << 8);
    }
    give(ctx, crc);
}

// Forwards its second and third arguments to the allocator core (memalign).
void func_08B2B06C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, guest::memalign, {argument(ctx, 1), argument(ctx, 2)});
}

// Sets the vtable of object a0 and pushes its link at +4 onto the list headed at 0x08D773F4.
void func_08B2B3F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    put(rt, object, 0x08CDA6C0u);
    const u32 link = object + 4u;
    const u32 head = word(rt, 0x08D773F4u);
    put(rt, link + 4u, object);
    put(rt, object + 4u, head);
    put(rt, 0x08D773F4u, link);
    give(ctx, head);
}

// Calls 0x08B2B434(1, 0xFFFF).
void func_08B2B478(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B2B434u, {1u, 0xFFFFu});
}

// Calls 0x08B2B434(0, 0xFFFF).
void func_08B2B484(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B2B434u, {0u, 0xFFFFu});
}

// Pops the head of the free list of pool a0 (head +0x10, used count +0x14, free count +0x18) and returns it.
void func_08B2B7D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 list = argument(ctx, 0);
    const u32 head = word(rt, list + 0x10u);
    const u32 free_count = word(rt, list + 0x18u);
    const u32 used_count = word(rt, list + 0x14u);
    const u32 next = word(rt, head);
    put(rt, list + 0x14u, used_count + 1u);
    put(rt, list + 0x10u, next);
    put(rt, list + 0x18u, free_count - 1u);
    give(ctx, head);
}

// Clears the byte map a1 of pool a0 (+0x14 plus +0x18 entries), then sets the byte of each node in the list at +0x10,
// at the index the pool's virtual +0x10 gives for the node.
void func_08B2B828(Runtime &rt, AllegrexContext &ctx) {
    const u32 pool = argument(ctx, 0);
    const u32 map = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 total = word(rt, pool + 0x18u) + word(rt, pool + 0x14u);
    give(ctx, total);
    if (total != 0u) {
        u32 index = 0u;
        do {
            put8(rt, map + index, 0u);
            ++index;
        } while (index < word(rt, pool + 0x14u) + word(rt, pool + 0x18u));
        give(ctx, map + index);
    }
    u32 node = word(rt, pool + 0x10u);
    while (node != 0u) {
        const u32 slot = call_virtual(rt, ctx, pool, 0x10u, {pool, node});
        put8(rt, slot + map, 1u);
        node = word(rt, node);
        give(ctx, node);
    }
}

// If the block that follows header a1 (at a1 + 4 + size, size = word(a1) without its low two bits) is a2, a1 takes it
// in: the size grows and word +4 is taken from it. Returns a1 then, else 0.
void func_08B2BEE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 block = argument(ctx, 1);
    const u32 size = word(rt, block);
    const u32 next = block + 4u + (size & ~3u);
    if (next != argument(ctx, 2)) {
        give(ctx, 0u);
        return;
    }
    const u32 next_size = word(rt, next);
    const u32 next_link = word(rt, next + 4u);
    put(rt, block, size + next_size + 4u);
    put(rt, block + 4u, next_link);
    give(ctx, block);
}

// Inserts free block a1 into the address-ordered list of heap a0 (head +0x38, next at +4), then merges it with its
// neighbours through 0x08B2BEE0.
void func_08B2BF20(Runtime &rt, AllegrexContext &ctx) {
    const u32 heap = argument(ctx, 0);
    const u32 block = argument(ctx, 1);
    u32 following;
    u32 merged;
    {
        GuestFrame frame(ctx, 0x10u);
        u32 previous = 0u;
        following = word(rt, heap + 0x38u);
        if (following != 0u && block >= following) {
            u32 next = word(rt, following + 4u);
            while (next != 0u && block >= next) {
                following = next;
                next = word(rt, next + 4u);
            }
            previous = following;
            following = next;
        }
        put(rt, block + 4u, following);
        if (previous == 0u) {
            put(rt, heap + 0x38u, block);
            give(ctx, block);
            merged = block;
        } else {
            put(rt, previous + 4u, block);
            merged = call(rt, ctx, 0x08B2BEE0u, {heap, previous, block});
        }
        if (merged == 0u) return;
    }
    tail_call(ctx, 0x08B2BEE0u, {heap, merged, following});
}

// Allocates a1 bytes (rounded up to 4, plus 0xC of header) from heap a0 under its lock. Returns the address placed,
// or 0 when there is no room; +0x34 is the count of free bytes.
void func_08B2BFDC(Runtime &rt, AllegrexContext &ctx) {
    const u32 heap = argument(ctx, 0);
    const u32 request = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    u32 result = 0u;
    const u32 rounded = (request + 3u) & ~3u;
    call(rt, ctx, guest::heap_lock, {heap});
    const u32 need = rounded + 0xCu;
    const u32 free_bytes = word(rt, heap + 0x34u);
    if (free_bytes >= need) {
        put(rt, heap + 0x34u, free_bytes - need);
        if (signed_of(call(rt, ctx, 0x08B2BA24u, {heap})) < 8) {
            call(rt, ctx, 0x08B2BC5Cu, {heap});
            if (signed_of(call(rt, ctx, 0x08B2BA24u, {heap})) < 8) {
                put(rt, heap + 0x34u, need + word(rt, heap + 0x34u));
                call(rt, ctx, guest::heap_unlock, {heap});
                give(ctx, 0u);
                return;
            }
        }
        u32 entry = call(rt, ctx, 0x08B2BA7Cu, {heap});
        result = word(rt, entry);
        u32 placed = call(rt, ctx, 0x08B2BE68u, {heap, rounded});
        if (placed == 0u) {
            call(rt, ctx, 0x08B2BC5Cu, {heap});
            const u32 table = word(rt, heap + 0x44u);
            const u32 index = call(rt, ctx, 0x08B2B9BCu, {heap, result});
            entry = table + index * 8u;
            placed = call(rt, ctx, 0x08B2BE68u, {heap, rounded});
            if (placed == 0u) {
                call(rt, ctx, 0x08B2BA34u, {heap, entry});
                put(rt, heap + 0x34u, need + word(rt, heap + 0x34u));
                call(rt, ctx, guest::heap_unlock, {heap});
                give(ctx, 0u);
                return;
            }
        }
        put(rt, entry + 4u, placed);
    }
    call(rt, ctx, guest::heap_unlock, {heap});
    give(ctx, result);
}

} // namespace st_08B2811C
} // namespace gt::game

GT_DECOMP(0x08B2811Cu, gt::game::st_08B2811C::func_08B2811C, gt::ReturnKind::Word);
GT_DECOMP(0x08B29070u, gt::game::st_08B2811C::func_08B29070, gt::ReturnKind::Word);
GT_DECOMP(0x08B29E00u, gt::game::st_08B2811C::func_08B29E00, gt::ReturnKind::Word);
GT_DECOMP(0x08B2B06Cu, gt::game::st_08B2811C::func_08B2B06C, gt::ReturnKind::Word);
GT_DECOMP(0x08B2B3F8u, gt::game::st_08B2811C::func_08B2B3F8, gt::ReturnKind::Word);
GT_DECOMP(0x08B2B478u, gt::game::st_08B2811C::func_08B2B478, gt::ReturnKind::Word);
GT_DECOMP(0x08B2B484u, gt::game::st_08B2811C::func_08B2B484, gt::ReturnKind::Word);
GT_DECOMP(0x08B2B7D8u, gt::game::st_08B2811C::func_08B2B7D8, gt::ReturnKind::Word);
GT_DECOMP(0x08B2B828u, gt::game::st_08B2811C::func_08B2B828, gt::ReturnKind::Word);
GT_DECOMP(0x08B2BEE0u, gt::game::st_08B2811C::func_08B2BEE0, gt::ReturnKind::Word);
GT_DECOMP(0x08B2BF20u, gt::game::st_08B2811C::func_08B2BF20, gt::ReturnKind::Word);
GT_DECOMP(0x08B2BFDCu, gt::game::st_08B2811C::func_08B2BFDC, gt::ReturnKind::Word);
