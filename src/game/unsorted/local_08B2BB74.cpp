// Functions that share the helpers of this file.
#include "gt/types/08B2.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 own_call(Game &game, u32 target, std::initializer_list<u32> arguments = {}) {
    const u32 result = call_address(game, target, arguments, {}).v0;
    return result;
}

// a0 = vector (its +4 word is the end), a1 = destination begin, a2 = source begin: moves the elements of 0x14 (0x1C)
// bytes from a2 up to the vector's end into a1, leaving a default element at the destination (0x08BBF3A8 / 0x08BDDCC8)
// and shrinking the vector by the moved bytes. v0 = a1.
void move_elements(Game &game, u32 vector, u32 destination, u32 source, u32 element_size, s32 divisor, u32 remove_call) {
    GT_FRAME(0x40u);
    const u32 end = word(game, vector + 4u);
    const s32 steps = static_cast<s32>(end - source) >> 2;
    const s32 count = static_cast<s32>(static_cast<u32>(static_cast<s64>(steps) * divisor));
    u32 out = destination;
    if (count > 0) {
        u32 in = source;
        s32 index = 0;
        do {
            if (element_size == 0x14u) {
                own_call(game, 0x08B957D8u, {out, in});
                own_call(game, 0x08BBECF0u, {out + 4u, in + 4u});
                put(game, out + 0x10u, word(game, in + 0x10u));
            } else {
                put(game, out, word(game, in));
                own_call(game, 0x08BDDFDCu, {out + 4u, in + 4u});
                own_call(game, 0x08BDEC3Cu, {out + 0x10u, in + 0x10u});
            }
            ++index;
            in += element_size;
            out += element_size;
        } while (index != count);
    }
    own_call(game, remove_call, {out, word(game, vector + 4u), frame.at(0u)});
    put(game, vector + 4u, word(game, vector + 4u) - ((source - destination) & ~3u));
}

} // namespace

// ---- 0x08B2BB74 ----
// a0 = an allocator: rebuilds the free list from its bucket array (+0x44, count at +0x48, eight bytes per bucket),
// coalescing adjacent blocks whose payload word has bit 0 set, and leaves the tail at +0x38 and the break at +0x3C.
// v0 keeps the last (block size & ~3) the walk computed, or (count << 3) when no bucket had an entry.
GT_FUNCTION(0x08B2BB74u, rebuild_free_list, Void, (Game &game, Ptr<Object_08B2B918> self)) {
    GT_FRAME(0x20u);
    own_call(game, 0x08B2BB10u, {self});
    const u32 count = self->allocator.channel.depth;
    u32 bucket = self->allocator.channel.id;
    Ptr<Object_08B2BEE0_1> cursor = pointer_cast<Object_08B2BEE0_1>(self->allocator.channel.f4);
    const Ptr<Object_08B2BA34_1> end = bucket + (count << 3);
    Ptr<Object_08B2BEE0_1> previous = 0u;
    u32 result = count << 3;
    self->allocator.channel.first_node = 0u;
    Ptr<Object_08B2BEE0_1> entry = word(game, bucket + 4u);
    for (;;) {
        if (entry != 0u) {
            if (cursor != entry) {
                const u32 payload = entry->block_size;
                if ((payload & 1u) != 0u) {
                    cursor->block_size = entry - cursor - 4u;
                    cursor->next = 0u;
                    if (previous == 0u) self->allocator.channel.first_node = pointer_cast<Object_08B34748_answer>(cursor);
                    else previous->next = cursor;
                    previous = cursor;
                    cursor = entry;
                } else {
                    own_call(game, 0x08B79BACu, {cursor, entry, payload + 4u, entry - cursor - 4u});
                    put(game, bucket + 4u, cursor);
                }
            }
            result = cursor->block_size & ~3u;
            cursor = cursor + 4u + result;
        }
        bucket += 8u;
        if (bucket == end) break;
        entry = word(game, bucket + 4u);
    }
    self->allocator.channel.last_node = pointer_cast<Object_08B34748_answer>(cursor);
}

GT_FUNCTION(0x08BDEE7Cu, erase_records, Void, (Game &game, Ptr<Object_0892A454> vector, Ptr<Object_08BDE18C_2> destination, u32 source)) {
    move_elements(game, vector, destination, source, 0x1Cu, -1227133513, 0x08BDDCC8u);
}

} // namespace gt::game
