// Structured rewrites of functions from 08C111CC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C111CC {

using namespace gt::game::structured;

// Erases the 0x60-byte element at a1 from the vector a0: the later ones move down, the last is destroyed. Gives back a1.
void func_08C111CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    u32 end = word(rt, vector + 4u);
    u32 source = position + 0x60u;
    if (source == end) {
        put(rt, frame.at(0u), position);
    } else {
        put(rt, frame.at(0u), position);
        // The exact division by 0x60 as compiled (shift, then the inverse of 3): a rest gives another count.
        const s32 count = signed_of(static_cast<u32>(signed_of(end - source) >> 5) * 0xAAAAAAABu);
        if (count > 0) {
            u32 destination = position;
            for (s32 index = 0; index != count; ++index) {
                const u32 field_4 = word(rt, source + 4u);
                const u32 field_8 = word(rt, source + 8u);
                const float x = float_at(rt, source + 0xCu);
                const float y = float_at(rt, source + 0x10u);
                const float z = float_at(rt, source + 0x14u);
                const float w = float_at(rt, source + 0x18u);
                const float extra = float_at(rt, source + 0x1Cu);
                put(rt, destination + 4u, field_4);
                put(rt, destination + 8u, field_8);
                put_float(rt, destination + 0xCu, x);
                put_float(rt, destination + 0x10u, y);
                put_float(rt, destination + 0x14u, z);
                put_float(rt, destination + 0x18u, w);
                put_float(rt, destination + 0x1Cu, extra);
                for (u32 offset = 0x20u; offset <= 0x40u; offset += 0x20u) {
                    const u32 to = destination + offset;
                    const u32 from = source + offset;
                    if (to != from) {
                        call(rt, ctx, 0x089641C4u, {to, from});
                        put(rt, to + 0x10u, word(rt, from + 0x10u));
                    }
                }
                source += 0x60u;
                destination += 0x60u;
            }
            end = word(rt, vector + 4u);
        }
    }
    const u32 last = end - 0x60u;
    put(rt, vector + 4u, last);
    call_virtual(rt, ctx, last, 0u, {last});
    give(ctx, position);
}

// Inserts into the string-keyed tree of a0 a node for the name at a3 next to node a2 (the side flag is set by a1 or the name order);
// returns the new 0x18-byte node.
void func_08C1C0A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 force = argument(ctx, 1);
    const u32 neighbour = argument(ctx, 2);
    const u32 key = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 header = owner + 4u;
    u32 left = 1u;
    if (force == 0u && neighbour != header) {
        const u32 text = word(rt, key);
        const u32 other_text = word(rt, neighbour + 0x10u);
        const u32 length = word(rt, text - 0xCu);
        const u32 other_length = word(rt, other_text - 0xCu);
        put(rt, frame.at(0u), length);
        put(rt, frame.at(4u), other_length);
        const u32 shorter = other_length < length ? other_length : length;
        u32 order = length - other_length;
        const u32 compared = call(rt, ctx, guest::memcmp, {text, other_text, shorter});
        if (compared != 0u) order = compared;
        if (signed_of(order) >= 0) left = 0u;
    }
    const u32 node = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    const u32 entry = node + 0x10u;
    if (entry != 0u) {
        call(rt, ctx, 0x08B88F44u, {entry, key});
        call(rt, ctx, 0x08A40C24u, {node + 0x14u, key + 4u});
    }
    call(rt, ctx, 0x08B5F2B8u, {left, node, neighbour, header});
    put(rt, owner + 0x14u, word(rt, owner + 0x14u) + 1u);
    give(ctx, node);
}

// Inserts a copy of the 0xC-byte value at position in the vector {begin, end, capacity end}, doubling the storage when full.
void func_08C1FC90(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    u32 end = word(rt, vector + 4u);
    if (end != word(rt, vector + 8u)) {
        if (end != 0u) {
            const u32 third = word(rt, end - 4u);
            const u32 second = word(rt, end - 8u);
            const u32 first = word(rt, end - 0xCu);
            put(rt, end + 8u, third);
            put(rt, end, first);
            put(rt, end + 4u, second);
            end = word(rt, vector + 4u);
        }
        const u32 last = end - 0xCu;
        const s32 moves = signed_of(last - position) / 12;
        put(rt, vector + 4u, end + 0xCu);
        const u32 third = word(rt, value + 8u);
        const u32 first = word(rt, value);
        const u32 second = word(rt, value + 4u);
        u32 destination = last;
        for (s32 i = 0; i < moves; ++i) {
            const u32 source = destination - 0xCu;
            const u32 moved_first = word(rt, source);
            const u32 moved_second = word(rt, source + 4u);
            const u32 moved_third = word(rt, source + 8u);
            put(rt, destination, moved_first);
            put(rt, destination + 4u, moved_second);
            put(rt, destination + 8u, moved_third);
            destination = source;
        }
        put(rt, position + 4u, second);
        put(rt, position, first);
        put(rt, position + 8u, third);
        give(ctx, first);
        return;
    }

    u32 size = static_cast<u32>(signed_of(end - word(rt, vector)) / 12);
    give(ctx, size);
    if (size == 0x15555555u) {
        call(rt, ctx, 0x08B5ADDCu, {0x08CB026Cu});
        size = given(ctx);
    }
    const u32 capacity = size == 0u ? 1u : size * 2u;
    const u32 bytes = size != 0u && capacity < size ? 0xFFFFFFFCu : capacity * 12u;
    const u32 storage = call(rt, ctx, 0x08A5BC20u, {bytes, 4u});
    const u32 slot = call(rt, ctx, 0x08C1FC50u, {word(rt, vector), position, storage, frame.at(2u)});
    if (slot != 0u) {
        const u32 third = word(rt, value + 8u);
        const u32 first = word(rt, value);
        const u32 second = word(rt, value + 4u);
        put(rt, slot + 8u, third);
        put(rt, slot, first);
        put(rt, slot + 4u, second);
    }
    const u32 new_end = call(rt, ctx, 0x08C1FC50u, {position, word(rt, vector + 4u), slot + 0xCu, frame.at(1u)});
    call(rt, ctx, 0x08C1FC40u, {word(rt, vector), word(rt, vector + 4u), frame.at(0u)});
    const u32 begin = word(rt, vector);
    const s32 words = signed_of(word(rt, vector + 8u) - begin) >> 2;
    if (begin != 0u) call(rt, ctx, 0x08A5BC54u, {begin, static_cast<u32>(words) * 4u, 4u});
    put(rt, vector + 8u, storage + bytes);
    put(rt, vector + 4u, new_end);
    put(rt, vector, storage);
    give(ctx, storage + bytes);
}

// Inserts a new node with the text of `holder` next to `node` in the list of `owner` and returns it. `left` is forced by
// `force`, by the end node, or by the text comparing lower. Arguments: owner, force, node, holder.
void func_08C2FC7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 force = argument(ctx, 1);
    const u32 node = argument(ctx, 2);
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 end = owner + 4u;
    u32 left = 1u;
    if (force == 0u && node != end) {
        const u32 text = word(rt, holder);
        const u32 other = word(rt, node + 0x10u);
        const u32 length = word(rt, text - 0xCu);
        const u32 other_length = word(rt, other - 0xCu);
        put(rt, frame.at(0u), length);
        put(rt, frame.at(4u), other_length);
        const u32 shorter = other_length < length ? other_length : length;
        u32 order = call(rt, ctx, guest::memcmp, {text, other, shorter});
        if (order == 0u) order = length - other_length;
        if (signed_of(order) >= 0) left = 0u;
    }
    const u32 made = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    const u32 value = made + 0x10u;
    if (value != 0u) {
        call(rt, ctx, 0x08B88F44u, {value, holder});
        put(rt, value + 4u, word(rt, holder + 4u));
    }
    call(rt, ctx, 0x08B5F2B8u, {left, made, node, end});
    put(rt, owner + 0x14u, word(rt, owner + 0x14u) + 1u);
    give(ctx, made);
}

// Same insert as 0x08C333A0 for the owner a0, flag a1, node a2 and text holder a3; returns the new node.
void func_08C339E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0), flag = argument(ctx, 1), node = argument(ctx, 2), holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 link = owner + 4u;
    bool mark = true;
    if (flag == 0u && node != link) {
        const u32 holder_head = word(rt, holder);
        const u32 node_head = word(rt, node + 0x10u);
        const u32 holder_length = word(rt, holder_head - 0xCu);
        const u32 node_length = word(rt, node_head - 0xCu);
        put(rt, frame.at(0u), holder_length);
        put(rt, frame.at(4u), node_length);
        const u32 shorter = node_length < holder_length ? node_length : holder_length;
        const u32 compared = call(rt, ctx, 0x08B36170u, {holder_head, node_head, shorter});
        const s32 verdict = signed_of(compared != 0u ? compared : holder_length - node_length);
        if (verdict >= 0) mark = false;
    }
    const u32 made = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    const u32 part = made + 0x10u;
    if (part != 0u) {
        call(rt, ctx, 0x08B88F44u, {part, holder});
        put(rt, part + 4u, word(rt, holder + 4u));
    }
    call(rt, ctx, 0x08B5F2B8u, {mark ? 1u : 0u, made, node, link});
    put(rt, owner + 0x14u, word(rt, owner + 0x14u) + 1u);
    give(ctx, made);
}

// Inserts the text holder a3 into the list of the owner a0 as a 0x1C-byte node (ordered by the keys at +4 and the texts),
// flags it when the flag a1 is clear and the node a2 is not the head, links it through 0x08B5F2B8 and returns the node.
void func_08C34990(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0), flag = argument(ctx, 1), node = argument(ctx, 2), holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 link = owner + 4u;
    bool mark = true;
    if (flag == 0u && node != link) {
        const u32 holder_key = word(rt, holder + 4u);
        const u32 node_key = word(rt, node + 0x14u);
        if (holder_key >= node_key) {
            if (node_key < holder_key) {
                mark = false;
            } else {
                const u32 holder_head = word(rt, holder);
                const u32 node_head = word(rt, node + 0x10u);
                const u32 holder_length = word(rt, holder_head - 0xCu);
                const u32 node_length = word(rt, node_head - 0xCu);
                put(rt, frame.at(0u), holder_length);
                put(rt, frame.at(4u), node_length);
                const u32 shorter = node_length < holder_length ? node_length : holder_length;
                const u32 compared = call(rt, ctx, 0x08B36170u, {holder_head, node_head, shorter});
                if (signed_of(compared != 0u ? compared : holder_length - node_length) >= 0) mark = false;
            }
        }
    }
    const u32 made = call(rt, ctx, 0x08A5BC20u, {0x1Cu, 4u});
    const u32 part = made + 0x10u;
    if (part != 0u) {
        call(rt, ctx, 0x08B88F44u, {part, holder});
        put(rt, part + 4u, word(rt, holder + 4u));
        put(rt, part + 8u, word(rt, holder + 8u));
    }
    call(rt, ctx, 0x08B5F2B8u, {mark ? 1u : 0u, made, node, link});
    put(rt, owner + 0x14u, word(rt, owner + 0x14u) + 1u);
    give(ctx, made);
}

} // namespace st_08C111CC
} // namespace gt::game

GT_DECOMP(0x08C111CCu, gt::game::st_08C111CC::func_08C111CC, gt::ReturnKind::Word);
GT_DECOMP(0x08C1C0A4u, gt::game::st_08C111CC::func_08C1C0A4, gt::ReturnKind::Word);
GT_DECOMP(0x08C1FC90u, gt::game::st_08C111CC::func_08C1FC90, gt::ReturnKind::Word);
GT_DECOMP(0x08C2FC7Cu, gt::game::st_08C111CC::func_08C2FC7C, gt::ReturnKind::Word);
GT_DECOMP(0x08C339E8u, gt::game::st_08C111CC::func_08C339E8, gt::ReturnKind::Word);
GT_DECOMP(0x08C34990u, gt::game::st_08C111CC::func_08C34990, gt::ReturnKind::Word);
