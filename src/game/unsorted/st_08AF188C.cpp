// Structured rewrites of functions from 08AF188C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AF.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Appends a 20-byte record to the pool this[1] (+0x18, index at +0x298): holder[0], the counted pointer holder[4] (old one
// released), mask, value, bytes flag_a and flag_b; then asks holder[0]->vtable[0xC]() three times and ORs mask into the
// pool's +0x29C/+0x2A0/+0x2A4/+0x2A8 depending on the answers (always, <=0, <2, <3). v0 = updated +0x2A8 or the last test.
GT_FUNCTION(0x08AF188Cu, func_08AF188C, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5)) {
    const u32 self = a0, holder = a1, mask = a2, value = a3;
    const u32 flag_a = a4 & 0xFFu, flag_b = a5 & 0xFFu;
    Frame frame(game, 0x40u);
    const u32 pool = word(game, self + 4u);
    const u32 index = word(game, pool + 0x298u);
    put(game, frame.at(0u), value);
    put(game, pool + 0x298u, index + 1u);
    const u32 record = pool + 0x18u + index * 20u;
    const u32 object = word(game, holder);
    const u32 shared = word(game, holder + 4u);
    retain_block(game, shared);
    retain_block(game, shared);
    put(game, record, object);
    const u32 slot = record + 4u;
    if (shared != word(game, slot)) {
        if (shared != 0u) count_up(game, shared + 4u);
        release_block(game, word(game, slot));
        put(game, slot, shared);
    }
    put8(game, record + 0x11u, flag_b);
    put8(game, record + 0x10u, flag_a);
    put(game, record + 0xCu, word(game, frame.at(0u)));
    put(game, record + 8u, mask);
    if (shared != 0u) {
        release_block(game, shared);
        release_block(game, shared);
    }
    const u32 pool_now = word(game, self + 4u);
    put(game, pool_now + 0x29Cu, mask | word(game, pool_now + 0x29Cu));
    const u32 first_target = word(game, holder);
    const s32 first_answer = signed_of(call_virtual(game, first_target, 0xCu, {first_target}).v0);
    if (first_answer <= 0) {
        const u32 table = word(game, self + 4u);
        put(game, table + 0x2A0u, mask | word(game, table + 0x2A0u));
    }
    const u32 second_target = word(game, holder);
    const s32 second_answer = signed_of(call_virtual(game, second_target, 0xCu, {second_target}).v0);
    if (second_answer < 2) {
        const u32 table = word(game, self + 4u);
        put(game, table + 0x2A4u, mask | word(game, table + 0x2A4u));
    }
    const u32 third_target = word(game, holder);
    const s32 third_answer = signed_of(call_virtual(game, third_target, 0xCu, {third_target}).v0);
    if (third_answer < 3) {
        const u32 table = word(game, self + 4u);
        const u32 updated = mask | word(game, table + 0x2A8u);
        put(game, table + 0x2A8u, updated);
    }
}

// Fills out[i] (0x20 bytes: quaternion, position, flag) for the object's nodes: the `count` overrides (0x1C bytes: node, pose) first,
// then the node's own pose for every node not overridden. The override bitmap holds 256 nodes.
GT_FUNCTION(0x08AF623Cu, func_08AF623C, Void, (Game &game, u32 object, u32 out, u32 overrides, u32 count)) {
    Frame frame(game, 0x50u);
    // Past node 255 the bitmap reads run into these saved registers.
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x30u}, {17u, 0x34u}, {18u, 0x38u}, {19u, 0x3Cu}, {20u, 0x40u}, {31u, 0x44u}});
    if (word(game, object + 0x9Cu) == 0u) {
        return;
    }
    func_08C3FBF0(game, frame.at(0x10u), 0u);
    if (overrides != 0u) {
        const u32 end = overrides + count * 28u;
        for (u32 entry = overrides; entry != end; entry += 0x1Cu) {
            const u32 id = word(game, entry);
            const u32 mask_at = frame.at(0x10u) + static_cast<u32>(signed_of(id) >> 5) * 4u;
            const u32 nodes = word(game, object + 0x9Cu);
            put(game, mask_at, word(game, mask_at) | 1u << (id & 31u));
            func_08AF5CE4(game, out + id * 32u, nodes + id * 128u, entry + 4u);
        }
    }
    const u32 size = u16_at(game, object + 0x98u) * 128u;
    const u32 nodes = word(game, object + 0x9Cu);
    const u32 end = nodes + size;
    u32 pose = out;
    s32 index = 0;
    for (u32 node = nodes; node != end; node += 0x80u, pose += 0x20u, ++index) {
        const u32 mask = word(game, frame.at(0x10u) + static_cast<u32>(index >> 5) * 4u);
        if ((mask >> (index & 31) & 1u) != 0u) {
            continue;
        }
        func_08AF56D8(game, frame.at(0u), node + 0x40u, node + 0x5Cu, u8_at(game, node + 0xCu));
        const u32 x = word(game, frame.at(0u)), y = word(game, frame.at(4u)), z = word(game, frame.at(8u)), w = word(game, frame.at(0xCu));
        put(game, pose, x);
        put(game, pose + 4u, y);
        put(game, pose + 8u, z);
        put(game, pose + 0xCu, w);
        put(game, pose + 0x10u, word(game, node + 0x50u));
        put(game, pose + 0x14u, word(game, node + 0x54u));
        const u32 position_z = word(game, node + 0x58u);
        put8(game, pose + 0x1Cu, 0u);
        put(game, pose + 0x18u, position_z);
    }
}

// (object, argument, second, third): when second is set, counts its null-terminated 8-byte entries when third is zero, then for
// each index below u16_at(object + 0x1E) looks the entry (from word(object + 0x58) + index*8) up through 0x08C40B9C and stores
// the found node's +4 word at word(argument + 0x14) + index*4. Answers 0.
GT_FUNCTION(0x08AF92E8u, func_08AF92E8, Void, (Game &game, u32 object, u32 argument1, u32 second, u32 third)) {
    Frame frame(game, 0x20u);
    if (second == 0u) return;
    u32 count = third;
    if (third == 0u) {
        count = 0u;
        if (word(game, second) != 0u) {
            u32 cursor = second + 8u;
            while (word(game, cursor) != 0u) cursor += 8u;
            count = static_cast<u32>(signed_of(cursor - second) >> 3);
        }
    }
    for (u32 index = 0u; index < u16_at(game, object + 0x1Eu); ++index) {
        const u32 entry = word(game, word(game, object + 0x58u) + index * 8u);
        const u32 node = func_08C40B9C(game, second, count, entry);
        if (node != 0u) {
            const u32 table = word(game, argument1 + 0x14u);
            put(game, table + index * 4u, word(game, node + 4u));
        }
    }
}

// Runs 0x08AF9E88 on every entry of the range 0x08AF9DF0 gives for self (a0), passing a2 and a3; v0 = whether any
// answered non-zero.
GT_FUNCTION(0x08AF9FB0u, func_08AF9FB0, Void, (Game &game, u32 self, u32 a1, u32 first, u32 second)) {
    Frame frame(game, 0x40u);
    u32 any = 0u;
    if (word(game, self + 0x34u) != 0u) {
        const u64 range = func_08AF9DF0(game, self, a1, 0u, second);
        const u32 begin = static_cast<u32>(range);
        const u32 end = static_cast<u32>(range >> 32);
        put(game, frame.at(0x10u), begin);
        put(game, frame.at(0x14u), end);
        put(game, frame.at(0u), begin);
        put(game, frame.at(4u), end);
        for (u32 entry = begin; entry != end; entry += 8u) {
            const u32 answer = func_08AF9E88(game, self, word(game, entry + 4u), first, second);
            any = (any | answer) != 0u ? 1u : 0u;
        }
    }
}

// Copies self's (a0) 16 bytes to a2, then writes to a1 what 0x08BAC428 makes from the vector at self[0xD8] + 0x24 and the
// object at self + 0x20.
GT_FUNCTION(0x08AFD67Cu, func_08AFD67C, Void, (Game &game, u32 self, u32 out, u32 copy)) {
    Frame frame(game, 0x50u);
    const u32 position = frame.at(0x10u);
    const u32 result = frame.at(0x1Cu);
    const u32 field_4 = word(game, self + 4u);
    const u32 field_8 = word(game, self + 8u);
    const u32 field_0 = word(game, self);
    const u32 field_c = word(game, self + 0xCu);
    put(game, copy + 4u, field_4);
    put(game, copy + 8u, field_8);
    put(game, copy, field_0);
    put(game, copy + 0xCu, field_c);
    const u32 vector = word(game, self + 0xD8u) + 0x24u;
    put(game, position, word(game, vector));
    put(game, position + 4u, word(game, vector + 4u));
    put(game, position + 8u, word(game, vector + 8u));
    const u64 pair = func_08BAE278(game, self, position);
    put(game, frame.at(0u), static_cast<u32>(pair));
    put(game, frame.at(4u), static_cast<u32>(pair >> 32));
    put(game, frame.at(0x30u), static_cast<u32>(pair));
    put(game, frame.at(0x34u), static_cast<u32>(pair >> 32));
    const u64 found = func_08C45F80(game, self + 0x20u, frame.at(0u));
    const u32 entry = static_cast<u32>(found >> 32);
    put(game, frame.at(8u), static_cast<u32>(found));
    put(game, frame.at(0x30u), static_cast<u32>(found));
    put(game, frame.at(0x34u), entry);
    put(game, frame.at(0xCu), entry);
    const u32 high = word(game, entry + 4u);
    const u32 low = word(game, entry);
    func_08BAC284(game, result, low, high);
    func_08BAC428(game, out, word(game, frame.at(8u)), result);
}

} // namespace gt::game
