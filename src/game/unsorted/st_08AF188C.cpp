// Structured rewrites of functions from 08AF188C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0888.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/08C4.hpp"
#include "gt/types/shared.hpp"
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
GT_FUNCTION(0x08AF188Cu, func_08AF188C, Void, (Game &game, Ptr<Object_08AF11A0> a0, Ptr<Object_08AF188C_1> a1, u32 a2, u32 a3, u32 a4, u32 a5)) {
    const Ptr<Object_08AF11A0> self = a0;
    const Ptr<Object_08AF188C_1> holder = a1;
    const u32 mask = a2;
    const u32 value = a3;
    const u32 flag_a = a4 & 0xFFu;
    const u32 flag_b = a5 & 0xFFu;
    Frame frame(game, 0x40u);
    const Ptr<Object_08AF12D0_result> pool = self->f4;
    const u32 index = pool->f298;
    put(game, frame.at(0u), value);
    pool->f298 = index + 1u;
    const Ptr<Object_08AF1524_r> record = address_of(pool->f18[index]);
    const Ptr<Object_08AF1524_object> object = holder->f0;
    const u32 shared = holder->f4;
    retain_block(game, shared);
    retain_block(game, shared);
    record->f0 = object;
    const Ptr<Object_08AF188C_slot> slot = address_of(record->f4);
    if (shared != slot->f0) {
        if (shared != 0u) count_up(game, shared + 4u);
        release_block(game, slot->f0);
        slot->f0 = shared;
    }
    record->f11 = flag_b;
    record->f10 = flag_a;
    record->fC = word(game, frame.at(0u));
    record->f8 = mask;
    if (shared != 0u) {
        release_block(game, shared);
        release_block(game, shared);
    }
    const Ptr<Object_08AF12D0_result> pool_now = self->f4;
    pool_now->f29C = mask | pool_now->f29C;
    const Ptr<Object_08AF1524_object> first_target = holder->f0;
    const s32 first_answer = signed_of(call_virtual(game, first_target, 0xCu, {first_target}).v0);
    if (first_answer <= 0) {
        const Ptr<Object_08AF12D0_result> table = self->f4;
        table->f2A0 = mask | table->f2A0;
    }
    const Ptr<Object_08AF1524_object> second_target = holder->f0;
    const s32 second_answer = signed_of(call_virtual(game, second_target, 0xCu, {second_target}).v0);
    if (second_answer < 2) {
        const Ptr<Object_08AF12D0_result> table = self->f4;
        table->f2A4 = mask | table->f2A4;
    }
    const Ptr<Object_08AF1524_object> third_target = holder->f0;
    const s32 third_answer = signed_of(call_virtual(game, third_target, 0xCu, {third_target}).v0);
    if (third_answer < 3) {
        const Ptr<Object_08AF12D0_result> table = self->f4;
        const u32 updated = mask | table->f2A8;
        table->f2A8 = updated;
    }
}

// Fills out[i] (0x20 bytes: quaternion, position, flag) for the object's nodes: the `count` overrides (0x1C bytes: node, pose) first,
// then the node's own pose for every node not overridden. The override bitmap holds 256 nodes.
GT_FUNCTION(0x08AF623Cu, func_08AF623C, Void, (Game &game, Ptr<Object_08AF623C> object, Ptr<Object_08AF5CE4> out, Ptr<Object_08AF623C_2> overrides, u32 count)) {
    Frame frame(game, 0x50u);
    // Past node 255 the bitmap reads run into these saved registers.
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x30u}, {17u, 0x34u}, {18u, 0x38u}, {19u, 0x3Cu}, {20u, 0x40u}, {31u, 0x44u}});
    if (object->f9C == 0u) {
        return;
    }
    func_08C3FBF0(game, frame.at(0x10u), 0u);
    if (overrides != 0u) {
        const Ptr<Object_08AF623C_2> end = overrides + count * 28u;
        for (Ptr<Object_08AF623C_2> entry = overrides; entry != end; ++entry) {
            const u32 id = entry->f0;
            const u32 mask_at = frame.at(0x10u) + static_cast<u32>(signed_of(id) >> 5) * 4u;
            const Ptr<Object_08AF5CE4_1> nodes = object->f9C;
            put(game, mask_at, word(game, mask_at) | 1u << (id & 31u));
            func_08AF5CE4(game, out + id * 32u, nodes + id * 128u, address_of(entry->f4));
        }
    }
    const u32 size = object->f98 * 128u;
    const Ptr<Object_08AF5CE4_1> nodes = object->f9C;
    const u32 end = nodes + size;
    Ptr<Object_08AF5CE4> pose = out;
    s32 index = 0;
    for (Ptr<Object_08AF5CE4_1> node = nodes; node != end; ++node, ++pose, ++index) {
        const u32 mask = word(game, frame.at(0x10u) + static_cast<u32>(index >> 5) * 4u);
        if ((mask >> (index & 31) & 1u) != 0u) {
            continue;
        }
        func_08AF56D8(game, frame.at(0u), address_of(node->f40), address_of(node->f5C), node->fC);
        const u32 x = word(game, frame.at(0u));
        const u32 y = word(game, frame.at(4u));
        const u32 z = word(game, frame.at(8u));
        const u32 w = word(game, frame.at(0xCu));
        bits(pose->f0) = x;
        bits(pose->f4) = y;
        bits(pose->f8) = z;
        bits(pose->fC) = w;
        bits(pose->f10) = node->f50;
        bits(pose->f14) = node->f54;
        const u32 position_z = node->f58;
        pose->f1C = 0u;
        bits(pose->f18) = position_z;
    }
}

// (object, argument, second, third): when second is set, counts its null-terminated 8-byte entries when third is zero, then for
// each index below u16_at(object + 0x1E) looks the entry (from word(object + 0x58) + index*8) up through 0x08C40B9C and stores
// the found node's +4 word at word(argument + 0x14) + index*4. Answers 0.
GT_FUNCTION(0x08AF92E8u, func_08AF92E8, Void, (Game &game, Ptr<Object_088853F0_1> object, Ptr<Object_08AF7FF8_1> argument1, Ptr<Object_08AF92E8_2> second, u32 third)) {
    Frame frame(game, 0x20u);
    if (second == 0u) return;
    u32 count = third;
    if (third == 0u) {
        count = 0u;
        if (second->f0 != 0u) {
            Ptr<Object_08AF92E8_cursor> cursor = address_of(second->f8);
            while (cursor->f0 != 0u) ++cursor;
            count = static_cast<u32>(signed_of(cursor - second) >> 3);
        }
    }
    for (u32 index = 0u; index < u32(object->f1E); ++index) {
        const u32 entry = object->f58[index].f0;
        const Ptr<Object_08C40B9C_result> node = func_08C40B9C(game, second, count, entry);
        if (node != 0u) {
            const Ptr<Object_08AF92E8_table> table = argument1->f14;
            table->f0[index] = node->f4;
        }
    }
}

// Runs 0x08AF9E88 on every entry of the range 0x08AF9DF0 gives for self (a0), passing a2 and a3; v0 = whether any
// answered non-zero.
GT_FUNCTION(0x08AF9FB0u, func_08AF9FB0, Void, (Game &game, Ptr<Object_088853F0_1> self, u32 a1, Ptr<Object_08AF7FF8_1> first, u32 second)) {
    Frame frame(game, 0x40u);
    u32 any = 0u;
    if (self->f34 != 0u) {
        const u64 range = func_08AF9DF0(game, self, a1, 0u, second);
        const Ptr<Object_08AF9FB0_begin> begin = static_cast<u32>(range);
        const u32 end = static_cast<u32>(range >> 32);
        put(game, frame.at(0x10u), begin);
        put(game, frame.at(0x14u), end);
        put(game, frame.at(0u), begin);
        put(game, frame.at(4u), end);
        for (Ptr<Object_08AF9FB0_begin> entry = begin; entry != end; ++entry) {
            const u32 answer = func_08AF9E88(game, self, entry->f4, first, second);
            any = (any | answer) != 0u ? 1u : 0u;
        }
    }
}

// Copies self's (a0) 16 bytes to a2, then writes to a1 what 0x08BAC428 makes from the vector at self[0xD8] + 0x24 and the
// object at self + 0x20.
GT_FUNCTION(0x08AFD67Cu, func_08AFD67C, Void, (Game &game, Ptr<Object_08AFD67C> self, Ptr<float> out, Ptr<Object_08AFD67C_2> copy)) {
    Frame frame(game, 0x50u);
    const u32 position = frame.at(0x10u);
    const u32 result = frame.at(0x1Cu);
    const u32 field_4 = self->f4;
    const u32 field_8 = self->f8;
    const u32 field_0 = self->f0;
    const u32 field_c = self->fC;
    copy->f4 = field_4;
    copy->f8 = field_8;
    copy->f0 = field_0;
    copy->fC = field_c;
    const Ptr<Object_08AFD67C_vector> vector = address_of(self->fD8->f24);
    put(game, position, vector->f0);
    put(game, position + 4u, vector->f4);
    put(game, position + 8u, vector->f8);
    const u64 pair = func_08BAE278(game, self, position);
    put(game, frame.at(0u), static_cast<u32>(pair));
    put(game, frame.at(4u), static_cast<u32>(pair >> 32));
    put(game, frame.at(0x30u), static_cast<u32>(pair));
    put(game, frame.at(0x34u), static_cast<u32>(pair >> 32));
    const u64 found = func_08C45F80(game, address_of(self->f20), frame.at(0u));
    const Ptr<Object_08AFD67C_entry> entry = static_cast<u32>(found >> 32);
    put(game, frame.at(8u), static_cast<u32>(found));
    put(game, frame.at(0x30u), static_cast<u32>(found));
    put(game, frame.at(0x34u), entry);
    put(game, frame.at(0xCu), entry);
    const Ptr<Vector3> high = entry->f4;
    const Ptr<Vector4> low = entry->f0;
    func_08BAC284(game, result, low, high);
    func_08BAC428(game, out, word(game, frame.at(8u)), result);
}

} // namespace gt::game
