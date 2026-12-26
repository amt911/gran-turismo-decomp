// Structured rewrites of functions from 088F381C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0890.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088F381C_r2058 {

using namespace gt::game::structured;

// Builds the rotated square of the item `params[3]` around the point in `params`, tests its corners against a plane and
// draws it whole (0x088F3254) or cut into two parts (0x088F2F90). a0 = the object, a1 = the parameters (x, y, z, item index).
void func_088F381C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 params = argument(ctx, 1);
    GuestFrame frame(ctx, 0x160u);
    const u32 sine = frame.at(0x0u), cosine = frame.at(0x4u);
    const u32 plane = frame.at(0x8u);      // four floats: normal and distance
    const u32 corners = frame.at(0x68u);   // four points of three floats
    const u32 cuts = frame.at(0x98u);      // four points of three floats
    const u32 near_side = frame.at(0x18u), far_side = frame.at(0x2Cu);
    const u32 vertices = frame.at(0xC8u), extra = frame.at(0x40u);
    const u32 far_slot = frame.at(0x110u), near_slot = frame.at(0x114u);
    const u32 edges_slot = frame.at(0x118u), material_slot = frame.at(0x11Cu);

    const u32 item_offset = word(rt, params + 0xCu) * 0x40u;
    const u32 item = word(rt, self + 4u) + item_offset;
    give(ctx, item_offset);
    put(rt, material_slot, call(rt, ctx, 0x088F3084u, {self, params}));

    const float angle = float_at(rt, item + 0x14u);
    const float half_size = float_at(rt, item + 8u);
    const float size = half_size + half_size;
    call_full(rt, ctx, 0x08B580F0u, {sine, cosine}, {angle});

    const float first = psp_mul(float_at(rt, item + 8u), float_at(rt, sine));
    const float x = float_at(rt, params);
    const float y = float_at(rt, params + 4u);
    const float z = float_at(rt, params + 8u);
    const float second_factor = float_at(rt, cosine);
    put_float(rt, sine, first);
    const float second = psp_mul(float_at(rt, item + 8u), second_factor);
    const float sum = first + second;
    const float difference = second - first;
    put_float(rt, cosine, second);

    put_float(rt, corners, difference + x);
    put_float(rt, corners + 4u, sum + y);
    put_float(rt, corners + 8u, z);
    put_float(rt, corners + 0xCu, x - sum);
    put_float(rt, corners + 0x10u, difference + y);
    put_float(rt, corners + 0x14u, z);
    put_float(rt, corners + 0x18u, x - difference);
    put_float(rt, corners + 0x1Cu, y - sum);
    put_float(rt, corners + 0x20u, z);
    put_float(rt, corners + 0x24u, sum + x);
    put_float(rt, corners + 0x28u, y - difference);
    put_float(rt, corners + 0x2Cu, z);

    call(rt, ctx, 0x08B569A0u);
    call(rt, ctx, 0x08B568DCu, {word(rt, self + 0x1B0u)});
    call(rt, ctx, 0x08B5A7F0u, {plane, item + 0x30u});
    call(rt, ctx, 0x08B56940u);

    const float distance = float_at(rt, plane + 0xCu);
    const u32 kind = u8_at(rt, item + 2u) >> 6;
    put(rt, self + 0x1ACu, plane);
    put(rt, self + 0x1A4u, 0x08C8A220u + kind * 0x20u);
    put(rt, self + 0x1A8u, corners);

    if (distance < 0.0f) {
        give(ctx, 0x08C8A220u);
        call(rt, ctx, 0x088F3254u, {self, corners, word(rt, material_slot), kind});
        return;
    }
    u32 behind = 0u;  // one bit per corner behind the plane
    for (u32 i = 0u; i != 4u; ++i) {
        const u32 corner = corners + i * 0xCu;
        const float side = psp_mul(float_at(rt, corner), float_at(rt, plane)) +
                           psp_mul(float_at(rt, corner + 4u), float_at(rt, plane + 4u)) +
                           psp_mul(float_at(rt, corner + 8u), float_at(rt, plane + 8u)) + float_at(rt, plane + 0xCu);
        if (side < 0.0f) {
            behind |= 1u << i;
            call(rt, ctx, 0x088F32A4u, {self, cuts + i * 0xCu, corner});
        }
    }
    if (behind == 0u || behind == 0xFu) {
        give(ctx, behind == 0u ? 0xCu : 0xFu);
        call(rt, ctx, 0x088F3254u, {self, corners, word(rt, material_slot), kind});
        return;
    }

    put(rt, edges_slot, behind << 4);
    put(rt, near_slot, 0xFFFFFFFFu);
    put(rt, far_slot, 0xFFFFFFFFu);
    for (u32 i = 0u; i != 4u; ++i) {
        const u32 mask = 0x33u << i;
        const u32 hit = word(rt, edges_slot) & mask;
        if (hit == 0u || hit == (mask & 0xF0u)) continue;
        if (hit == 0x10u << i) {
            const float t = call_float(rt, ctx, 0x088F3304u, {self, far_side, i});
            put(rt, far_slot, i);
            call(rt, ctx, 0x088F3400u, {self, far_side, cuts + i * 0xCu}, {psp_mul(size, t)});
        } else {
            const float t = call_float(rt, ctx, 0x088F3304u, {self, near_side, i});
            put(rt, near_slot, i);
            call(rt, ctx, 0x088F3400u, {self, near_side, cuts + 0xCu + i * 0xCu}, {psp_mul(size, 1.0f - t)});
        }
    }

    give(ctx, 4u);
    const u32 behind_count = call(rt, ctx, 0x088F3484u,
                                  {self, word(rt, near_slot), word(rt, far_slot), vertices, extra, near_side, far_side, cuts});
    call(rt, ctx, 0x088F3564u, {self, behind_count, vertices, extra});
    call(rt, ctx, 0x088F2F90u,
         {self, vertices, extra, word(rt, material_slot), word(rt, item + 4u), behind_count});
    const u32 front_count = call(rt, ctx, 0x088F3484u,
                                 {self, word(rt, far_slot), word(rt, near_slot), vertices, extra, far_side, near_side, corners});
    call(rt, ctx, 0x088F3564u, {self, front_count, vertices, extra});
    const u32 material = word(rt, material_slot);
    call(rt, ctx, 0x088F2F90u, {self, vertices, extra, material, material, front_count});
}

} // namespace st_088F381C_r2058
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088F381C_r2058;

// Binary search over the 0x28-byte entries of the table at word(self + 0x58) (keys at +0x24 relative to the first key,
// f12 the key shifted by +0x14 when negative): returns the last index whose key is below f12, or 0 when fewer than two.
GT_FUNCTION(0x08900F94u, func_08900F94, Word, (Game &game, u32 self, float x)) {
    const u32 table = word(game, self + 0x58u);
    const float first_key = float_at(game, table + 0x24u);
    x -= first_key;
    const bool wrapped = x < 0.0f;
    const s32 count = s32_at(game, self + 0x54u);
    if (wrapped) x += float_at(game, self + 0x14u);
    if (count < 2) {
        return 0u;
    }
    s32 high = count;
    s32 low = 1;
    do {
        // The sum wraps as `addu` does.
        const s32 mid = signed_of(static_cast<u32>(high) + static_cast<u32>(low)) / 2;
        float key = float_at(game, table + 40u * static_cast<u32>(mid) + 0x24u) - first_key;
        if (key < 0.0f) key += float_at(game, self + 0x14u);
        if (key < x) {
            low = signed_of(static_cast<u32>(mid) + 1u);
        } else {
            high = mid;
        }
    } while (low < high);
    return static_cast<u32>(low) - 1u;
}

// Adds a1 to the byte-swapped word at object + 4 and stores the byte-swapped sum back; tail-calls 0890815C(sum, a1) with
// the object left in v0.
GT_FUNCTION(0x08907634u, func_08907634, Void, (Game &game, u32 object, u32 amount)) {
    const u32 sum = __builtin_bswap32(word(game, object + 4u)) + amount;
    put(game, object + 4u, __builtin_bswap32(sum));
    func_0890815C(game, sum);
}

// Walks the node list at path+0x98 of a path object (a1) with a stack of 24-byte records in the frame, starting from
// the two parameters 0x08908260 writes at sp+0 and sp+4 (path+0x20, the control array a2). Each leaf asks 0x0890835C;
// an accepted one stores its offset at out+0x34 (a0) and returns 1; 0 when the list is exhausted.
GT_FUNCTION(0x08908A14u, func_08908A14, Word, (Game &game, u32 out, u32 path, u32 control)) {
    Frame frame(game, 0x4F0u);
    const Saved saved(game.rt, game.ctx, frame,
                      {{21u, 0x4D4u}, {22u, 0x4D8u}, {20u, 0x4D0u}, {31u, 0x4DCu}, {19u, 0x4CCu}, {18u, 0x4C8u},
                       {17u, 0x4C4u}, {16u, 0x4C0u}});
    const u32 answer = func_08908260(game, path + 0x20u, control, frame.at(0u), frame.at(4u));
    if (answer == 0u) {
        return 0u;
    }
    // Record `which`: +8 the node to resume at, +0xC the parent level, +0x10 the parameter, +0x14..+0x1C the three
    // stencil values.
    const auto record = [&](u32 which) { return frame.at(0u) + which * 24u; };
    const auto stencil_value = [&](u32 which, u32 index) { return float_at(game, record(which) + 0x14u + index * 4u); };

    const float first = float_at(game, frame.at(0u));
    u32 node = word(game, path + 0x98u);
    // Level 0: the control values advanced by the first parameter (or just the values when it is negative).
    const bool advance = 0.0f <= first;
    const float value0 = float_at(game, control);
    const float value1 = float_at(game, control + 4u);
    const float value2 = float_at(game, control + 8u);
    const float weight0 = float_at(game, control + 0xCu);
    const float weight1 = float_at(game, control + 0x10u);
    const float weight2 = float_at(game, control + 0x14u);
    if (advance) {
        put_float(game, record(0u) + 0x10u, first);
        put_float(game, record(0u) + 0x14u, value0 + psp_mul(first, weight0));
        put_float(game, record(0u) + 0x18u, value1 + psp_mul(first, weight1));
        put_float(game, record(0u) + 0x1Cu, value2 + psp_mul(first, weight2));
    } else {
        put_float(game, record(0u) + 0x10u, 0.0f);
        put_float(game, record(0u) + 0x14u, value0);
        put_float(game, record(0u) + 0x18u, value1);
        put_float(game, record(0u) + 0x1Cu, value2);
    }
    // Level 1: the values advanced by the second parameter.
    const float second = float_at(game, frame.at(4u));
    put(game, record(1u) + 8u, 0u);
    put_float(game, record(1u) + 0x10u, second);
    put_float(game, record(1u) + 0x14u, value0 + psp_mul(second, weight0));
    put_float(game, record(1u) + 0x18u, value1 + psp_mul(second, weight1));
    put_float(game, record(1u) + 0x1Cu, value2 + psp_mul(second, weight2));
    if (node == 0u) {
        return 0u;
    }
    u32 parent = 0u;
    u32 level = 1u;
    for (;;) {
        const u32 flags = word(game, node);
        const u32 count = flags & 3u;
        if (count == 0u) {
            (void)(record(parent));
            const u32 answer_2 = func_0890835C(game, out, path, control, node + 8u, flags >> 2, float_at(game, record(parent) + 0x10u), float_at(game, record(level) + 0x10u));
            if (answer_2 != 0u) {
                put(game, out + 0x34u, node - path);
                return 1u;
            }
            node = 0u;
        } else {
            const u32 index = count - 1u;
            const float node_value = float_at(game, node + 4u);
            const float difference = node_value - stencil_value(parent, index);
            const u32 far_link = flags >> 3;
            const u32 inner = (flags & 4u) != 0u ? node + 8u : 0u;
            const u32 far_node = far_link != 0u ? node + far_link : 0u;
            bool push = false;
            u32 resume = 0u;
            u32 next = 0u;
            if (0.0f <= difference) {
                if (stencil_value(level, index) <= node_value) {
                    node = inner;
                } else if (difference == 0.0f) {
                    node = far_node;
                } else {
                    // Past this level's span: resume at the far link, follow the +8 link.
                    push = true;
                    resume = far_node;
                    next = inner;
                }
            } else if (node_value < stencil_value(level, index)) {
                node = far_node;
            } else {
                // Before this level's span: resume at the +8 link, follow the far link.
                push = true;
                resume = inner;
                next = far_node;
            }
            if (push) {
                // Push a new level (skipping the one the parent uses): re-centre the stencil on the node's value.
                const float inverse_span = 1.0f / float_at(game, control + 0xCu + index * 4u);
                const float delta = node_value - float_at(game, control + index * 4u);
                const u32 previous_index = count < 3u ? count : count - 3u;
                const u32 following_index = count + 1u < 3u ? count + 1u : count - 2u;
                const float previous_value =
                    float_at(game, control + previous_index * 4u) +
                    psp_mul(inverse_span, psp_mul(delta, float_at(game, control + 0xCu + previous_index * 4u)));
                const float following_value =
                    float_at(game, control + following_index * 4u) +
                    psp_mul(inverse_span, psp_mul(delta, float_at(game, control + 0xCu + following_index * 4u)));
                const u32 new_level = parent == level + 1u ? level + 2u : level + 1u;
                const u32 target = record(new_level);
                put_float(game, target + 0x14u + index * 4u, node_value);
                put_float(game, target + 0x14u + previous_index * 4u, previous_value);
                put(game, target + 0xCu, level);
                put(game, target + 8u, resume);
                put_float(game, target + 0x14u + following_index * 4u, following_value);
                put_float(game, target + 0x10u, psp_mul(inverse_span, delta));
                level = new_level;
                node = next;
            }
        }
        if (node == 0u) {
            // Back to the level below.
            const u32 top = record(level);
            node = word(game, top + 8u);
            parent = level;
            level = word(game, top + 0xCu);
            if (node == 0u) {
                return 0u;
            }
        }
    }
}

} // namespace gt::game

GT_DECOMP(0x088F381Cu, gt::game::st_088F381C_r2058::func_088F381C, gt::ReturnKind::Word);
