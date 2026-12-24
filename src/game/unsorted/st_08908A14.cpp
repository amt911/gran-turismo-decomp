// Structured rewrites of functions from 08908A14 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08908A14 {

using namespace gt::game::structured;

// Walks the node list at path+0x98 of a path object (a1) with a stack of 24-byte records in the frame, starting from
// the two parameters 0x08908260 writes at sp+0 and sp+4 (path+0x20, the control array a2). Each node (flags at +0, value
// at +4) picks a stencil slot from its low two bits and is tested against the current level's span; an accepted leaf
// asks 0x0890835C, stores its offset at out+0x34 and returns 1; 0 when the list is exhausted.
void func_08908A14(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 path = argument(ctx, 1);
    const u32 control = argument(ctx, 2);
    GuestFrame frame(ctx, 0x4F0u);
    const Saved saved(rt, ctx, frame,
                      {{20u, 0x4E0u}, {31u, 0x4DCu}, {22u, 0x4D8u}, {21u, 0x4D4u}, {19u, 0x4D0u}, {18u, 0x4CCu},
                       {17u, 0x4C8u}, {16u, 0x4C4u}, {23u, 0x4C0u}});
    call(rt, ctx, 0x08908260u, {path + 0x20u, control, frame.at(0u), frame.at(4u)});
    if (given(ctx) == 0u) {
        give(ctx, 0u);
        return;
    }
    const float value0 = float_at(rt, control);
    const float value1 = float_at(rt, control + 4u);
    const float value2 = float_at(rt, control + 8u);
    const float weight0 = float_at(rt, control + 0xCu);
    const float weight1 = float_at(rt, control + 0x10u);
    const float weight2 = float_at(rt, control + 0x14u);
    const float first = float_at(rt, frame.at(0u));
    const float second = float_at(rt, frame.at(4u));
    // Level 0: the control values advanced by the first parameter (or just the values when it is negative).
    if (0.0f <= first) {
        put_float(rt, frame.at(0x10u), first);
        put_float(rt, frame.at(0x14u), value0 + first * weight0);
        put_float(rt, frame.at(0x18u), value1 + first * weight1);
        put_float(rt, frame.at(0x1Cu), value2 + first * weight2);
    } else {
        put_float(rt, frame.at(0x10u), 0.0f);
        put_float(rt, frame.at(0x14u), value0);
        put_float(rt, frame.at(0x18u), value1);
        put_float(rt, frame.at(0x1Cu), value2);
    }
    // Level 1: the values advanced by the second parameter.
    put(rt, frame.at(0x20u), 0u);
    put_float(rt, frame.at(0x28u), second);
    put_float(rt, frame.at(0x2Cu), value0 + second * weight0);
    put_float(rt, frame.at(0x30u), value1 + second * weight1);
    put_float(rt, frame.at(0x34u), value2 + second * weight2);
    u32 node = word(rt, path + 0x98u);
    if (node == 0u) {
        give(ctx, 0u);
        return;
    }
    const float unit = float_of(0x3F800000u);
    u32 parent = 0u;
    u32 level = 1u;
    // Record `level`: +0 the node to resume at, +4 the parent level, +8 the step, +0xC the inverse span, +0x10..+0x14 the
    // three stencil values.
    const auto record = [&](u32 which) { return frame.at(8u) + which * 24u; };
    const auto stencil_value = [&](u32 which, u32 index) { return float_at(rt, record(which) + 0x14u + index * 4u); };
    for (;;) {
        const u32 flags = word(rt, node);
        const u32 count = flags & 3u;
        const u32 index = count - 1u;
        if (count == 0u) {
            call(rt, ctx, 0x0890835Cu, {out, path, control, node + 8u, flags >> 2},
                 {float_at(rt, record(parent) + 0x10u), float_at(rt, record(level) + 0x10u)});
            if (given(ctx) != 0u) {
                put(rt, out + 0x34u, node - path);
                give(ctx, 1u);
                return;
            }
            node = word(rt, record(level));
            parent = level;
            level = word(rt, record(level) + 4u);
            if (node == 0u) {
                give(ctx, 0u);
                return;
            }
            continue;
        }
        const float node_value = float_at(rt, node + 4u);
        const float difference = node_value - stencil_value(parent, index);
        const u32 far_link = flags >> 3;
        u32 resume;
        u32 next;
        if (0.0f <= difference) {
            if (stencil_value(level, index) <= node_value) {
                if ((flags & 4u) == 0u) {
                    node = word(rt, record(level));
                    parent = level;
                    level = word(rt, record(level) + 4u);
                    if (node == 0u) {
                        give(ctx, 0u);
                        return;
                    }
                    continue;
                }
                node += 8u;
                continue;
            }
            if (difference == 0.0f) {
                if (far_link == 0u) {
                    node = word(rt, record(level));
                    parent = level;
                    level = word(rt, record(level) + 4u);
                    if (node == 0u) {
                        give(ctx, 0u);
                        return;
                    }
                    continue;
                }
                node += far_link;
                continue;
            }
            // Past this level's span: resume at the far link, follow the +8 link.
            resume = far_link != 0u ? node + far_link : 0u;
            next = (flags & 4u) != 0u ? node + 8u : 0u;
        } else {
            if (node_value < stencil_value(level, index)) {
                if (far_link == 0u) {
                    node = word(rt, record(level));
                    parent = level;
                    level = word(rt, record(level) + 4u);
                    if (node == 0u) {
                        give(ctx, 0u);
                        return;
                    }
                    continue;
                }
                node += far_link;
                continue;
            }
            // Before this level's span: resume at the +8 link, follow the far link.
            resume = (flags & 4u) != 0u ? node + 8u : 0u;
            next = far_link != 0u ? node + far_link : 0u;
        }
        // Push the node as a new level (skipping the level the parent just used): re-centre the stencil on its value.
        const float span = float_at(rt, control + 0xCu + index * 4u);
        const float delta = node_value - float_at(rt, control + index * 4u);
        const u32 previous_index = count < 3u ? count : count - 3u;
        const u32 following_index = (count + 1u) < 3u ? count + 1u : count - 2u;
        const float previous_value =
            float_at(rt, control + previous_index * 4u) + delta * float_at(rt, control + 0xCu + previous_index * 4u);
        const float following_value =
            float_at(rt, control + following_index * 4u) + delta * float_at(rt, control + 0xCu + following_index * 4u);
        const u32 new_level = parent == level + 1u ? level + 2u : level + 1u;
        const u32 target = record(new_level);
        put(rt, target + 0xCu, level);
        put(rt, target + 8u, resume);
        put_float(rt, target + 0x10u, (unit / span) * delta);
        put_float(rt, target + 0x14u + index * 4u, node_value);
        put_float(rt, target + 0x14u + previous_index * 4u, previous_value);
        put_float(rt, target + 0x14u + following_index * 4u, following_value);
        level = new_level;
        node = next;
        if (node == 0u) {
            node = word(rt, record(level));
            parent = level;
            level = word(rt, record(level) + 4u);
            if (node == 0u) {
                give(ctx, 0u);
                return;
            }
        }
    }
}

// Releases the object a0: when its word at +8 is set, calls 0x08AF8AB0(word, 0); releases the shared block at +0xC;
// releases the shared block at +4, then tail-calls its slot 0xC when the weak count reaches zero.
void func_08909D98(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 block;
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved saved(rt, ctx, frame, {{17u, 0x4u}, {31u, 0x8u}, {16u, 0x0u}});
        const u32 word_8 = word(rt, self + 8u);
        if (word_8 != 0u) call(rt, ctx, 0x08AF8AB0u, {word_8, 0u});
        block = word(rt, self + 0xCu);
        if (block != 0u) release_block(rt, ctx, block);
        block = word(rt, self + 4u);
        if (block == 0u) return;
        if (!count_down(rt, ctx, block + 4u)) return;
        call_virtual(rt, ctx, block, 8u, {block});
        if (!count_down(rt, ctx, block + 8u)) return;
        target = word(rt, word(rt, block) + 0xCu);
    }
    tail_call(ctx, target, {block});
}

// (a0-a3 passed through, f12 and f13 = two floats): 0x08927120(a0-a3, f12, f13) answers an object; its vtable slot +0x38
// is tail-called with the object and the same two floats (f20/f21 kept them over the lookup).
void func_08927B84(Runtime &rt, AllegrexContext &ctx) {
    const u32 arg0 = argument(ctx, 0);
    const u32 arg1 = argument(ctx, 1);
    const u32 arg2 = argument(ctx, 2);
    const u32 arg3 = argument(ctx, 3);
    const float first = float_argument(ctx, 0);
    const float second = float_argument(ctx, 1);
    u32 object;
    u32 target;
    {
        GuestFrame frame(ctx, 0x20u);
        const Saved saved(rt, ctx, frame, {{31u, 0x0u}});
        put_float(rt, frame.at(0x10u), float_argument(ctx, 8));
        put_float(rt, frame.at(0x14u), float_argument(ctx, 9));
        object = call(rt, ctx, 0x08927120u, {arg0, arg1, arg2, arg3}, {first, second});
        const u32 table = word(rt, object);
        target = word(rt, table + 0x38u);
    }
    give(ctx, object);
    tail_call(ctx, target, {object, arg1});
}

// For the keys 0x19 and 0x1A of `source`: unless 0x0892F95C answers -1 (64 bits), expands the value into a record, keeps its
// two 24-byte halves and fills three 0xC0-byte entries at index * 0x240 of the owner's table (+4 for 0x19, +8 for 0x1A).
void func_0892C4B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 index = argument(ctx, 2);
    const u32 option = argument(ctx, 3);
    GuestFrame frame(ctx, 0x190u);
    const Saved saved(rt, ctx, frame,
                      {{23u, 0x17Cu}, {19u, 0x16Cu}, {30u, 0x180u}, {17u, 0x164u}, {16u, 0x160u}, {31u, 0x184u},
                       {22u, 0x178u}, {21u, 0x174u}, {20u, 0x170u}, {18u, 0x168u}});
    const u32 first_buffer = frame.at(0xC8u);
    const u32 second_buffer = frame.at(0u);

    const u64 first = call_wide(rt, ctx, 0x0892F95Cu, {source, 0x19u, option});
    if (first != ~u64{0}) {
        const u32 context = call(rt, ctx, 0x089363FCu);
        call(rt, ctx, 0x08936584u,
             {context, 0u, static_cast<u32>(first), static_cast<u32>(first >> 32), frame.at(0x48u)});
        const u32 entries = word(rt, owner + 4u) + index * 0x240u;
        for (u32 offset = 0u; offset != 24u; offset += 4u) {
            put(rt, frame.at(0x30u) + offset, word(rt, frame.at(0x50u) + offset));
            put(rt, frame.at(0x18u) + offset, word(rt, frame.at(0x68u) + offset));
        }
        for (u32 offset = 0u; offset != 24u; offset += 8u) {
            const u32 context = call(rt, ctx, 0x089363FCu);
            call(rt, ctx, 0x08936584u,
                 {context, 0u, word(rt, frame.at(0x30u) + offset), word(rt, frame.at(0x30u) + offset + 4u), first_buffer});
            const u32 context2 = call(rt, ctx, 0x089363FCu);
            call(rt, ctx, 0x08936584u,
                 {context2, 0u, word(rt, frame.at(0x18u) + offset), word(rt, frame.at(0x18u) + offset + 4u),
                  second_buffer});
            call(rt, ctx, 0x0892C0C8u, {entries + offset * 0x18u, first_buffer, second_buffer});
        }
    }

    const u64 second = call_wide(rt, ctx, 0x0892F95Cu, {source, 0x1Au, option});
    if (second == ~u64{0}) return;
    const u32 context = call(rt, ctx, 0x089363FCu);
    call(rt, ctx, 0x08936584u,
         {context, 0u, static_cast<u32>(second), static_cast<u32>(second >> 32), frame.at(0x88u)});
    const u32 entries = word(rt, owner + 8u) + index * 0x240u;
    for (u32 offset = 0u; offset != 24u; offset += 4u) {
        put(rt, frame.at(0x30u) + offset, word(rt, frame.at(0x98u) + offset));
        put(rt, frame.at(0x18u) + offset, word(rt, frame.at(0xB0u) + offset));
    }
    for (u32 offset = 0u; offset != 24u; offset += 8u) {
        const u32 context = call(rt, ctx, 0x089363FCu);
        call(rt, ctx, 0x08936584u,
             {context, 0u, word(rt, frame.at(0x18u) + offset), word(rt, frame.at(0x18u) + offset + 4u), first_buffer});
        const u32 context2 = call(rt, ctx, 0x089363FCu);
        call(rt, ctx, 0x08936584u,
             {context2, 0u, word(rt, frame.at(0x30u) + offset), word(rt, frame.at(0x30u) + offset + 4u), second_buffer});
        call(rt, ctx, 0x0892C0C8u, {entries + offset * 0x18u, first_buffer, second_buffer});
    }
}

// Looks up the 64-bit id at self (a0); returns 1 when it is not (-1,-1), found, kind (a1) is 20 and record words +0xB8/+0xBC are -1, else 0.
void func_089343A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 kind = argument(ctx, 1);
    GuestFrame frame(ctx, 0x100u);
    const Saved saved(rt, ctx, frame, {{16u, 0xF0u}, {31u, 0xF8u}, {17u, 0xF4u}});
    const u32 manager = call(rt, ctx, 0x089363FCu);
    call(rt, ctx, 0x08936584u, {manager, kind, word(rt, self), word(rt, self + 4u), frame.at(0u)});
    const u32 id_low = word(rt, frame.at(0u));
    const u32 id_high = word(rt, frame.at(4u));
    if (id_low == 0xFFFFFFFFu && id_high == id_low) {
        give(ctx, 0u);
        return;
    }
    const u32 owner = call(rt, ctx, 0x089363FCu);
    if (call(rt, ctx, 0x089368DCu, {owner, kind, id_low, id_high}) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 owner2 = call(rt, ctx, 0x089363FCu);
    call(rt, ctx, 0x08936584u, {owner2, kind, id_low, id_high, frame.at(0x20u)});
    if (kind != 20u) {
        give(ctx, 0u);
        return;
    }
    give(ctx, word(rt, frame.at(0xB8u)) == 0xFFFFFFFFu && word(rt, frame.at(0xBCu)) == 0xFFFFFFFFu ? 1u : 0u);
}

// Computes 0x0893656C(this, a, b) and 0x08936578(this, a, b) and tail-calls 0x08936544(this, second, first, c).
void func_08936584(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 a = argument(ctx, 2);
    const u32 b = argument(ctx, 3);
    const u32 c = argument(ctx, 4);
    u32 first;
    u32 second;
    {
        GuestFrame frame(ctx, 0x20u);
        const Saved saved(rt, ctx, frame,
                          {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0x14u}, {20u, 0x10u}, {19u, 0xCu}});
        first = call(rt, ctx, 0x0893656Cu, {self, 0u, a, b});
        second = call(rt, ctx, 0x08936578u, {self, 0u, a, b});
    }
    tail_call(ctx, 0x08936544u, {self, second, first, c});
}

} // namespace st_08908A14
} // namespace gt::game

GT_DECOMP(0x08908A14u, gt::game::st_08908A14::func_08908A14, gt::ReturnKind::Word);
GT_DECOMP(0x08909D98u, gt::game::st_08908A14::func_08909D98, gt::ReturnKind::Word);
GT_DECOMP(0x08927B84u, gt::game::st_08908A14::func_08927B84, gt::ReturnKind::Word);
GT_DECOMP(0x0892C4B8u, gt::game::st_08908A14::func_0892C4B8, gt::ReturnKind::Word);
GT_DECOMP(0x089343A8u, gt::game::st_08908A14::func_089343A8, gt::ReturnKind::Word);
GT_DECOMP(0x08936584u, gt::game::st_08908A14::func_08936584, gt::ReturnKind::Word);
