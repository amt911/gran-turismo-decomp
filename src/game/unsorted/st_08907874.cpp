// Structured rewrites of functions from 08907874 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08907874 {

using namespace gt::game::structured;

// Binary-searches the table (a0: count word at +0, then count 8-byte entries) for the lowest entry whose +4 float is not
// below the key f12, then interpolates the floats at +8, +0xC of the entry before it and +0x10 around it into f0.
// v0 ends at count - 1 and a0 at count - 2.
void func_08907874(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 0);
    const float key = float_argument(ctx, 0);
    const s32 count = static_cast<s32>(word(rt, table));
    s32 low = 0;
    s32 high = count;
    if (high > 0) {
        do {
            const s32 middle = (high + low) >> 1;
            if (!(key < float_at(rt, table + static_cast<u32>(middle) * 8u + 4u))) low = middle + 1;
            else high = middle;
        } while (low < high);
    }
    s32 nearest = low - 1;
    if (!(nearest < count - 1)) nearest = count - 2;
    give(ctx, static_cast<u32>(count) - 1u);
    const u32 base = table + static_cast<u32>(nearest) * 8u;
    const u32 next = base + 8u;
    const float below = float_at(rt, base + 4u);
    const float first = float_at(rt, next);
    const float above = float_at(rt, next + 4u);
    const float last = float_at(rt, next + 8u);
    give_float(ctx, first + (last - first) * (key - below) / (above - below));
}

// Adds the delta (a1) to the pointer and count fields of the object (a0) at +0x34..+0x58, +0x64, +0x68 and +0x70, and
// adds the delta to the word at +0x6C (which becomes the new delta). v0 / v1 end at the new +0x70 / +0x34 values.
void func_08908098(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 delta = argument(ctx, 1);
    const u32 fields[] = {0x34u, 0x38u, 0x3Cu, 0x40u, 0x44u, 0x48u, 0x4Cu, 0x50u, 0x54u, 0x58u, 0x64u, 0x68u, 0x70u};
    u32 updated[13];
    for (u32 i = 0; i < 13u; ++i) updated[i] = word(rt, self + fields[i]) + delta;
    const u32 next = delta + word(rt, self + 0x6Cu);
    for (u32 i = 0; i < 13u; ++i) put(rt, self + fields[i], updated[i]);
    put(rt, self + 0x6Cu, next);
    give_pair(ctx, updated[12], updated[0]);
}

// Walks the node list at path+0x98 of a path object (a1) with a stack of 24-byte records in the frame, starting from
// the two parameters 0x08908260 writes at sp+0 and sp+4 (path+0x20, the control array a2). Each node (flags at +0, value
// at +4) picks a stencil slot from its low two bits and is tested against the current level's span; an accepted leaf
// asks 0x0890835C, stores its offset at out+0x34 and returns 1; 0 when the list is exhausted.
void func_08908A14(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 path = argument(ctx, 1);
    const u32 control = argument(ctx, 2);
    GuestFrame frame(ctx, 0x4F0u);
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
    // Record `level`: +0 the node to resume at, +4 the parent level, +8 the step, +0xC..+0x14 the three stencil values.
    const auto record = [&](u32 which) { return frame.at(8u) + which * 24u; };
    const auto stencil_value = [&](u32 which, u32 index) { return float_at(rt, record(which) + 0x14u + index * 4u); };
    for (;;) {
        const u32 flags = word(rt, node);
        const u32 count = flags & 3u;
        const u32 index = count - 1u;
        if (count == 0u) {
            call(rt, ctx, 0x0890835Cu, {out, path, control, node + 8u, flags >> 2},
                 {float_at(rt, record(parent) + 8u), float_at(rt, record(level) + 8u)});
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
        put_float(rt, target + 0xCu, level);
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

// Smallest squared distance from the point a1 (three floats) to the `count` points of 12 bytes each (count = halfword +2
// of a0, points pointer at a0+0xC). f0 and f6 = that distance, the largest float when there are none; v0 = the pointer
// past the last point.
void func_08908DD0(Runtime &rt, AllegrexContext &ctx) {
    const u32 count = u16_at(rt, argument(ctx, 0) + 2u);
    const u32 point = argument(ctx, 1);
    const u32 points = word(rt, argument(ctx, 0) + 0xCu);
    float best = float_of(0x7F7FFFFFu);
    u32 cursor = points;
    if (static_cast<s32>(count) > 0) {
        const float x = float_at(rt, point);
        const float y = float_at(rt, point + 4u);
        const float z = float_at(rt, point + 8u);
        u32 index = 0u;
        do {
            const float dx = x - float_at(rt, cursor);
            const float dy = y - float_at(rt, cursor + 4u);
            const float dz = z - float_at(rt, cursor + 8u);
            const float distance = dx * dx + dy * dy + dz * dz;
            ++index;
            if (distance < best) best = distance;
            cursor += 0xCu;
        } while (index != count);
    }
    give(ctx, cursor);
    give_float(ctx, best);
}

// Resets the record at a0: unless its key (word at a0) already equals a1, stores key = a1, zeroes +0x10 and puts the
// largest float (0x7F7FFFFF) at +4, +8 and +0xC. f0 = that float on every path; v0 = the old key.
void func_089099B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = word(rt, self);
    const float largest = float_of(0x7F7FFFFFu);
    give(ctx, key);
    give_float(ctx, largest);
    if (key == argument(ctx, 1)) return;
    put_float(rt, self + 4u, largest);
    put(rt, self, argument(ctx, 1));
    put(rt, self + 0x10u, 0u);
    put_float(rt, self + 0xCu, largest);
    put_float(rt, self + 8u, largest);
}

// Looks up index a1 in the table at word(a0+0x10) (halfword count at +0, halfword entries from +2); returns the entry
// (0 when the table is null or the index is not below the count).
void func_089099FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = word(rt, argument(ctx, 0) + 0x10u);
    const u32 index = argument(ctx, 1);
    u32 entry = 0u;
    if (table != 0u && index < u16_at(rt, table)) entry = u16_at(rt, table + index * 2u + 2u);
    give(ctx, entry);
}

// Releases the object a0: when its word at +8 is set, calls 0x08AF8AB0(word, 0); releases the shared block at +0xC;
// releases the shared block at +4, then tail-calls its slot 0xC when the weak count reaches zero.
void func_08909D98(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 block;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 target = word(rt, self + 8u);
        if (target != 0u) call(rt, ctx, 0x08AF8AB0u, {target, 0u});
        release_block(rt, ctx, word(rt, self + 0xCu));
        block = word(rt, self + 4u);
        if (block == 0u) return;
        release_block(rt, ctx, block);
        if (word(rt, block + 8u) != 1u) return;
    }
    tail_call(ctx, word(rt, word(rt, block) + 0xCu), {block});
}

// Whether bit `bit` (a1) of the word at *a0 is set.
void func_0890B014(Runtime &rt, AllegrexContext &ctx) {
    const u32 mask = 1u << (argument(ctx, 1) & 31u);
    const u32 word_address = word(rt, argument(ctx, 0));
    give(ctx, (word(rt, word_address) & mask) != 0u ? 1u : 0u);
}

// Sets (a2 low byte nonzero) or clears bit `bit` (a1) of the word at *a0; returns the new word in v0.
void func_0890B030(Runtime &rt, AllegrexContext &ctx) {
    const u32 mask = 1u << (argument(ctx, 1) & 31u);
    const bool on = (argument(ctx, 2) & 0xFFu) != 0u;
    const u32 target = word(rt, argument(ctx, 0));
    const u32 current = word(rt, target);
    const u32 value = on ? current | mask : current & ~mask;
    put(rt, target, value);
    give(ctx, value);
}

// Calls 0x0890B19C with 1 and 0xFFFF; takes no arguments of its own.
void func_0890B20C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0890B19Cu, {1u, 0xFFFFu});
}

} // namespace st_08907874
} // namespace gt::game

GT_DECOMP(0x08907874u, gt::game::st_08907874::func_08907874, gt::ReturnKind::Float);
GT_DECOMP(0x08908098u, gt::game::st_08907874::func_08908098, gt::ReturnKind::Word);
GT_DECOMP(0x08908A14u, gt::game::st_08907874::func_08908A14, gt::ReturnKind::Word);
GT_DECOMP(0x08908DD0u, gt::game::st_08907874::func_08908DD0, gt::ReturnKind::Float);
GT_DECOMP(0x089099B8u, gt::game::st_08907874::func_089099B8, gt::ReturnKind::Word);
GT_DECOMP(0x089099FCu, gt::game::st_08907874::func_089099FC, gt::ReturnKind::Word);
GT_DECOMP(0x08909D98u, gt::game::st_08907874::func_08909D98, gt::ReturnKind::Word);
GT_DECOMP(0x0890B014u, gt::game::st_08907874::func_0890B014, gt::ReturnKind::Word);
GT_DECOMP(0x0890B030u, gt::game::st_08907874::func_0890B030, gt::ReturnKind::Word);
GT_DECOMP(0x0890B20Cu, gt::game::st_08907874::func_0890B20C, gt::ReturnKind::Word);
