// Structured rewrites of functions from 08AE3158 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AE3158 {

using namespace gt::game::structured;

namespace {

// Takes a node out of its ring and leaves it linked to itself; a node that is alone is left as it is.
static void unlink_node_616(Runtime &rt, u32 node) {
    const u32 previous = word(rt, node);
    if (previous == node) return;
    put(rt, previous + 4u, word(rt, node + 4u));
    const u32 next = word(rt, node + 4u);
    put(rt, node + 4u, node);
    put(rt, next, previous);
    put(rt, node, node);
}
// Links a lone node in front of `position`; returns the node's next as read back from memory.
static u32 link_before_616(Runtime &rt, u32 position, u32 node) {
    const u32 previous = word(rt, position);
    put(rt, node + 4u, position);
    put(rt, previous + 4u, node);
    const u32 next = word(rt, node + 4u);
    put(rt, node, previous);
    put(rt, next, node);
    return next;
}

} // namespace

} // namespace st_08AE3158
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AE3158;

// Takes the free node at the head of the list at 0x08D4095C, allocates a slot for it (mode 0 or 1), fills it from the owner,
// user, column and frame count and links it into the owner's list at +0x14. Returns the node, or 0.
GT_FUNCTION(0x08AE3158u, func_08AE3158, Word, (Game &game, u32 owner, u32 user, u32 column, u32 mode, u32 count)) {
    Frame frame(game, 0x40u);
    const u32 free_list = 0x08D4095Cu;
    const u32 head = word(game, free_list + 4u);
    const u32 node = s32_at(game, head + 8u) >= 0 ? head : 0u;
    if (node == 0u) {
        if ((word(game, 0x08CDFB3Cu) & 2u) != 0u) {
            func_08AD83B8(game, word(game, 0x08CDFB44u), 0x08C9145Cu, 0x1B2u, 0x08C914E8u, count);
        }
        return 0u;
    }
    if (mode != 0u && mode != 1u) {
        if ((word(game, 0x08CDFB3Cu) & 1u) != 0u) {
            func_08AD83B8(game, word(game, 0x08CDFB40u), 0x08C9145Cu, 0x1C3u, 0x08C914BCu, mode);
        }
        unlink_node_616(game, node);
        link_before_616(game, free_list, node);
        return 0u;
    }
    const float total = mode == 0u ? float_at(game, 0x08CB6120u) : 500000.0f;
    const float scale = total / static_cast<float>(signed_of(count));
    const u32 slot = func_08AE69F4(game, mode, word(game, owner + 0x10u));
    if (signed_of(slot) < 0) {
        if ((word(game, 0x08CDFB3Cu) & 2u) != 0u) {
            func_08AD83B8(game, word(game, 0x08CDFB44u), 0x08C9145Cu, 0x1C9u, 0x08C914D8u);
        }
        unlink_node_616(game, node);
        link_before_616(game, free_list, node);
        return 0u;
    }
    const u32 mode_entry = 0x08CDFC70u + (column * 2u + mode) * 4u;
    put16(game, node + 0x1Au, slot);
    put(game, node + 8u, user);
    put16(game, node + 0x3Eu, count);
    put(game, node + 0x10u, owner);
    put(game, node + 0x14u, 0u);
    put16(game, node + 0x18u, 0xFFFFFFFFu);
    put16(game, node + 0x1Cu, 0xFFFFFFFFu);
    put16(game, node + 0x1Eu, 0xFFFFFFFFu);
    put16(game, node + 0x20u, 0xFFFFFFFFu);
    put8(game, node + 0x3Du, mode);
    put8(game, node + 0x3Cu, column);
    put(game, node + 0x24u, word(game, owner + 0x10u) + 0xA8u);
    put(game, node + 0x28u, word(game, mode_entry));
    put(game, node + 0x2Cu, word(game, 0x08CDFC80u + column * 4u));
    put(game, node + 0x30u, word(game, 0x08CDFC88u + column * 4u));
    put(game, node + 0x34u, word(game, 0x08CDFC90u + column * 4u));
    const u32 field_38 = word(game, 0x08CDFC98u + column * 4u);
    put_float(game, node + 0x50u, scale);
    put(game, node + 0x38u, field_38);
    put(game, node + 0x40u, 0u);
    put(game, node + 0x44u, 0u);
    put(game, node + 0x48u, 0u);
    put(game, node + 0x4Cu, 0u);
    put8(game, node + 0x54u, 0u);
    put8(game, node + 0x55u, 0u);
    put16(game, node + 0x56u, 0u);
    put16(game, node + 0x58u, 0u);
    put8(game, node + 0x5Au, 0u);
    put(game, node + 0x5Cu, 0u);
    const u32 previous = word(game, node);
    put(game, node + 0x6Cu, 0xFFFFFFFFu);
    put8(game, node + 0x89u, 0xFFFFFFFFu);
    put(game, node + 0x60u, 0u);
    put(game, node + 0x64u, 0u);
    put(game, node + 0x68u, 0u);
    put8(game, node + 0x84u, 0u);
    put8(game, node + 0x85u, 0u);
    put8(game, node + 0x86u, 0u);
    put8(game, node + 0x87u, 0u);
    put8(game, node + 0x88u, 0xFFFFFFFFu);
    if (previous != node) {
        put(game, previous + 4u, word(game, node + 4u));
        const u32 next = word(game, node + 4u);
        put(game, node + 4u, node);
        put(game, next, previous);
        put(game, node, node);
    }
    const u32 owner_list = owner + 0x14u;
    const u32 first = word(game, owner_list);
    put(game, node + 4u, owner_list);
    put(game, first + 4u, node);
    const u32 flags = word(game, owner + 0xCu);
    const u32 next = word(game, node + 4u);
    put(game, node, first);
    put(game, owner + 0xCu, flags | 2u);
    put(game, next, node);
    return node;
}

// Starts a node (mode 1) for the message's key, value and frame count and stamps it with the owner's halfword +0x22; if none
// can be made and that tag is not negative, the tag is given to 0x08ADA528.
GT_FUNCTION(0x08AE3914u, func_08AE3914, Void, (Game &game, u32 self, u32 message, u32, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x20u);
    const u32 owner = word(game, self + 0x10u);
    const u32 key = word(game, message + 4u);
    const u32 frames = word(game, message + 0xCu);
    const s32 tag = s16_at(game, owner + 0x22u);
    const u32 value = word(game, message + 8u);
    func_08AE3604(game, self, key);
    if (func_08ADA4D8(game, static_cast<u32>(tag)) == 0u) return;
    const u32 node = func_08AE3158(game, self, key, 1u, value, frames);
    if (node != 0u) {
        put16(game, node + 0x1Cu, static_cast<u32>(tag));
    } else if (tag >= 0) {
        func_08ADA528(game, static_cast<u32>(tag));
    }
}

// Sets bit 2 of the object's flags (+0xC) from whether source +4 is non-zero and, if that changed them, sends message 0x15
// with that value to 0x08AE85E8 for each live node of the list at +0x18.
GT_FUNCTION(0x08AE3B24u, func_08AE3B24, Word, (Game &game, u32 object, u32 source, u32, u32, u32, u32, u32, u32)) {
    u32 result = 0u;
    Frame frame(game, 0x50u);
    const u32 value = word(game, source + 4u);
    const u32 old_flags = word(game, object + 0xCu);
    const u32 new_flags = value != 0u ? (old_flags | 4u) : (old_flags & ~4u);
    if (old_flags == new_flags) return old_flags;
    u32 next = word(game, object + 0x18u);
    put(game, object + 0xCu, new_flags);
    bool at_end = s32_at(game, next + 8u) < 0;
    result = at_end ? 1u : 0u;
    u32 node = at_end ? 0u : next;
    while (node != 0u) {
        put(game, frame.at(0u), 0x15u);
        put(game, frame.at(4u), value);
        func_08AE85E8(game, static_cast<u32>(s16_at(game, node + 0x1Au)), frame.at(0u));
        next = word(game, node + 4u);
        at_end = s32_at(game, next + 8u) < 0;
        result = at_end ? 1u : 0u;
        node = at_end ? 0u : next;
    }
    return result;
}

// Sends the node's slot (+0x1A) a six-word message built on the stack: {0, a1, the halfword at *(+0x24), a2, a3, t0}.
GT_FUNCTION(0x08AE4488u, func_08AE4488, Void, (Game &game, u32 object, u32 a1, u32 a2, u32 a3, u32 a4)) {
    Frame frame(game, 0x50u);
    put(game, frame.at(4u), a1);
    put(game, frame.at(0u), 0u);
    const u32 half_pointer = word(game, object + 0x24u);
    const s32 slot = s16_at(game, object + 0x1Au);
    const s32 half = s16_at(game, half_pointer);
    put(game, frame.at(0xCu), a2);
    put(game, frame.at(8u), static_cast<u32>(half));
    put(game, frame.at(0x10u), a3);
    put(game, frame.at(0x14u), a4);
    func_08AE85E8(game, static_cast<u32>(slot), frame.at(0u));
}

// Sends message 0xF {0xF, a1, a2, a3}: to the object through 0x08AE4568 when t0 is non-zero, else to its slot (+0x1A).
GT_FUNCTION(0x08AE47C4u, func_08AE47C4, Void, (Game &game, u32 object, u32 a1, u32 a2, u32 a3, u32 a4)) {
    Frame frame(game, 0x50u);
    put(game, frame.at(0u), 0xFu);
    put(game, frame.at(4u), a1);
    put(game, frame.at(8u), a2);
    put(game, frame.at(0xCu), a3);
    if (a4 != 0u) {
        func_08AE4568(game, object, frame.at(0u));
    } else {
        func_08AE85E8(game, static_cast<u32>(s16_at(game, object + 0x1Au)), frame.at(0u));
    }
}

// Passes 0x08AE3828 a five-word message {0, 0x08AE4A7C's answer, the halfword at a1 +0x18, a3, t0} for the object in a0.
GT_FUNCTION(0x08AE4A90u, func_08AE4A90, Void, (Game &game, u32 self, u32 source, u32 a2, u32 field_0c, u32 field_10)) {
    Frame frame(game, 0x40u);
    const u32 answer = func_08AE4A7C(game, self, source, a2);
    const s32 half = s16_at(game, source + 0x18u);
    put(game, frame.at(0xCu), field_0c);
    put(game, frame.at(0x10u), field_10);
    put(game, frame.at(4u), answer);
    put(game, frame.at(8u), static_cast<u32>(half));
    put(game, frame.at(0u), 0u);
    func_08AE3828(game, self, frame.at(0u));
}

// Returns 3 when 0x08AE35BC accepts what 0x08AE4A7C gives for the object, else 0.
GT_FUNCTION(0x08AE4B68u, func_08AE4B68, Word, (Game &game, u32 self, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    const u32 item = func_08AE4A7C(game, self, a1, a2);
    const u32 found = func_08AE35BC(game, self, item);
    return found != 0u ? 3u : 0u;
}

// If the block at 0x08D40978 is in use, releases its three handles (+0x24, +0x3C, +0x54) and clears its 0xC0 bytes.
GT_FUNCTION(0x08AE687Cu, func_08AE687C, Void, (Game &game)) {
    Frame frame(game, 0x10u);
    const u32 table = 0x08D40978u;
    if (word(game, table) == 0u) return;
    func_08AD85C8(game, word(game, table + 0x24u));
    func_08AD85C8(game, word(game, table + 0x3Cu));
    func_08AD85C8(game, word(game, table + 0x54u));
    gt_libc_memset(game, table, 0u, 0xC0u);
}

// Moves a parameter (kind) of object a1 to a target (a3, added to the current value when t1 is set), clamped to the kind's
// range: at once when the frame count t0 is not positive, else by a fade node linked into list a0. Returns the node or 0.
GT_FUNCTION(0x08AE6BCCu, func_08AE6BCC, Void, (Game &game, u32 list, u32 object, u32 kind, u32 amount, u32 frames, u32 relative)) {
    Frame frame(game, 0x20u);
    func_08AE6E94(game, list, kind);
    const u32 current = func_08AE69A0(game, object, kind);
    const s32 wanted = signed_of(relative != 0u ? current + amount : amount);
    s32 target = wanted;
    switch (kind) {
    case 2u:
    case 3u:
    case 8u:
    case 12u:
        if (target < -0x1000) target = -0x1000;
        else if (target > 0x1000) target = 0x1000;
        break;
    case 4u:
    case 6u:
    case 7u:
        if (wanted < 0) target = 0;
        else if (target > 0x1000) target = 0x1000;
        break;
    case 5u:
        target = signed_of((static_cast<u32>(target) + 0x1000u) & 0x1FFFu) - 0x1000;
        break;
    case 9u:
    case 10u:
        if (wanted <= 0) target = 1;
        else if (target > 0x4000) target = 0x4000;
        break;
    case 11u:
        if (target < -0x1800) target = -0x1800;
        else if (target > 0x1800) target = 0x1800;
        break;
    default:
        break;
    }
    const u32 limit = static_cast<u32>(target);
    if (current == limit) {
        return;
    }
    if (signed_of(frames) <= 0) {
        func_08AE6920(game, object, kind, limit);
        return;
    }
    const u32 head = word(game, 0x08D409C0u);
    const u32 node = s32_at(game, head + 8u) < 0 ? 0u : head;
    if (node == 0u) {
        if ((word(game, 0x08CDFB3Cu) & 2u) != 0u) {
            func_08AD83B8(game, word(game, 0x08CDFB44u), 0x08C91908u, 0x2EAu, 0x08C91994u);
        }
        return;
    }
    const float duration = static_cast<float>(signed_of(frames)) * float_at(game, 0x08CB6138u);
    put(game, node + 0x10u, object);
    const float rate = float_at(game, 0x08CB613Cu) / duration;
    put16(game, node + 0x14u, kind);
    put16(game, node + 0x16u, limit);
    put16(game, node + 0x18u, current);
    put(game, node + 0x1Cu, 0u);
    put_float(game, node + 0x20u, duration);
    put_float(game, node + 0x24u, rate);
    unlink_node_616(game, node);
    link_before_616(game, list, node);
}

// Releases a fade node: when it has an object (+0x10) first applies its kind (+0x14) and target (+0x16) through
// 0x08AE6920, then moves the node to the free list at 0x08D409BC.
GT_FUNCTION(0x08AE6DCCu, func_08AE6DCC, Void, (Game &game, u32 node)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, node + 0x10u);
    if (object != 0u) {
        const s32 kind = s16_at(game, node + 0x14u);
        const s32 target = s16_at(game, node + 0x16u);
        func_08AE6920(game, object, static_cast<u32>(kind), static_cast<u32>(target));
    }
    unlink_node_616(game, node);
    (void)(link_before_616(game, 0x08D409BCu, node));
}

// Picks a record of the {first, last} index range a0 in group a2 and returns its word +0: kind (a3) 0 / 1 the highest
// level (ties: rank) with level >= / > key a1, kind 2 a random one with level >= key. Under t0 records in the group, 0x08AE9798.
GT_FUNCTION(0x08AE991Cu, func_08AE991C, Word, (Game &game, u32 range, s32 key, u32 group, s32 kind, s32 requested, u32, u32, u32)) {
    const s32 wanted = requested < 1 ? 1 : requested;
    Frame frame(game, 0x20u);
    const s32 first = s32_at(game, range);
    const s32 last = s32_at(game, range + 4u);
    if (kind == 0 || kind == 1) {
        u32 best = 0xFFFFFFFFu;
        s32 best_level = -1;
        s32 best_rank = -1;
        s32 total = 0;
        if (last >= first) {
            u32 record = word(game, 0x08D40A3Cu) + static_cast<u32>(first) * 0x38u;
            for (s32 index = first; index <= last; ++index, record += 0x38u) {
                if ((u8_at(game, record + 4u) & 1u) == 0u || word(game, record + 8u) != group) continue;
                ++total;
                const s32 level = s16_at(game, record + 6u);
                if (kind == 0 ? level < key : level <= key) continue;
                if (signed_of(best) >= 0 && best_level >= level) {
                    if (best_level != level || s32_at(game, record + 0xCu) < best_rank) continue;
                }
                const s32 rank = s32_at(game, record + 0xCu);
                best = word(game, record);
                best_level = level;
                best_rank = rank;
            }
        }
        if (total < wanted) {
            return func_08AE9798(game, range, static_cast<u32>(key));
        }
        return best;
    }
    if (kind == 2) {
        s32 total = 0;
        s32 eligible = 0;
        if (last >= first) {
            u32 record = word(game, 0x08D40A3Cu) + static_cast<u32>(first) * 0x38u;
            for (s32 index = first; index <= last; ++index, record += 0x38u) {
                if ((u8_at(game, record + 4u) & 1u) == 0u || word(game, record + 8u) != group) continue;
                ++total;
                if (s16_at(game, record + 6u) >= key) ++eligible;
            }
        }
        if (total < wanted) {
            return func_08AE9798(game, range, static_cast<u32>(key));
        }
        if (eligible <= 0) {
            return 0xFFFFFFFFu;
        }
        const s32 chosen = remainder(signed_of(func_08AD9E2C(game)), eligible);
        s32 seen = 0;
        if (last >= first) {
            u32 record = word(game, 0x08D40A3Cu) + static_cast<u32>(first) * 0x38u;
            for (s32 index = first; index <= last; ++index, record += 0x38u) {
                if ((u8_at(game, record + 4u) & 1u) == 0u || word(game, record + 8u) != group) continue;
                if (s16_at(game, record + 6u) < key) continue;
                if (chosen == seen++) {
                    return word(game, record);
                }
            }
        }
        if ((word(game, 0x08CDFB3Cu) & 1u) != 0u) {
            func_08AD83B8(game, word(game, 0x08CDFB40u), 0x08C91AB4u, 0x1BFu, 0x08C91B00u, static_cast<u32>(total), static_cast<u32>(seen), static_cast<u32>(chosen));
        }
        return 0xFFFFFFFFu;
    }
    if ((word(game, 0x08CDFB3Cu) & 1u) != 0u) {
        func_08AD83B8(game, word(game, 0x08CDFB40u), 0x08C91AB4u, 0x1CBu, 0x08C91AE4u, static_cast<u32>(kind), static_cast<u32>(wanted), range);
    }
    return 0xFFFFFFFFu;
}

} // namespace gt::game
