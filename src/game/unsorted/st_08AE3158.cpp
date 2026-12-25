// Structured rewrites of functions from 08AE3158 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Takes the free node at the head of the list at 0x08D4095C, allocates a slot for it (mode 0 or 1), fills it from the owner,
// user, column and frame count and links it into the owner's list at +0x14. Returns the node, or 0.
void func_08AE3158(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 user = argument(ctx, 1);
    const u32 column = argument(ctx, 2);
    const u32 mode = argument(ctx, 3);
    const u32 count = argument(ctx, 4);
    GuestFrame frame(ctx, 0x40u);
    const u32 free_list = 0x08D4095Cu;
    const u32 head = word(rt, free_list + 4u);
    const u32 node = s32_at(rt, head + 8u) >= 0 ? head : 0u;
    if (node == 0u) {
        if ((word(rt, 0x08CDFB3Cu) & 2u) != 0u) {
            call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB44u), 0x08C9145Cu, 0x1B2u, 0x08C914E8u, count});
        }
        give(ctx, 0u);
        return;
    }
    if (mode != 0u && mode != 1u) {
        if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u) {
            call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C9145Cu, 0x1C3u, 0x08C914BCu, mode});
        }
        unlink_node_616(rt, node);
        link_before_616(rt, free_list, node);
        give(ctx, 0u);
        return;
    }
    const float total = mode == 0u ? float_at(rt, 0x08CB6120u) : 500000.0f;
    const float scale = total / static_cast<float>(signed_of(count));
    const u32 slot = call(rt, ctx, 0x08AE69F4u, {mode, word(rt, owner + 0x10u)});
    if (signed_of(slot) < 0) {
        if ((word(rt, 0x08CDFB3Cu) & 2u) != 0u) {
            call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB44u), 0x08C9145Cu, 0x1C9u, 0x08C914D8u});
        }
        unlink_node_616(rt, node);
        link_before_616(rt, free_list, node);
        give(ctx, 0u);
        return;
    }
    const u32 mode_entry = 0x08CDFC70u + (column * 2u + mode) * 4u;
    put16(rt, node + 0x1Au, slot);
    put(rt, node + 8u, user);
    put16(rt, node + 0x3Eu, count);
    put(rt, node + 0x10u, owner);
    put(rt, node + 0x14u, 0u);
    put16(rt, node + 0x18u, 0xFFFFFFFFu);
    put16(rt, node + 0x1Cu, 0xFFFFFFFFu);
    put16(rt, node + 0x1Eu, 0xFFFFFFFFu);
    put16(rt, node + 0x20u, 0xFFFFFFFFu);
    put8(rt, node + 0x3Du, mode);
    put8(rt, node + 0x3Cu, column);
    put(rt, node + 0x24u, word(rt, owner + 0x10u) + 0xA8u);
    put(rt, node + 0x28u, word(rt, mode_entry));
    put(rt, node + 0x2Cu, word(rt, 0x08CDFC80u + column * 4u));
    put(rt, node + 0x30u, word(rt, 0x08CDFC88u + column * 4u));
    put(rt, node + 0x34u, word(rt, 0x08CDFC90u + column * 4u));
    const u32 field_38 = word(rt, 0x08CDFC98u + column * 4u);
    put_float(rt, node + 0x50u, scale);
    put(rt, node + 0x38u, field_38);
    put(rt, node + 0x40u, 0u);
    put(rt, node + 0x44u, 0u);
    put(rt, node + 0x48u, 0u);
    put(rt, node + 0x4Cu, 0u);
    put8(rt, node + 0x54u, 0u);
    put8(rt, node + 0x55u, 0u);
    put16(rt, node + 0x56u, 0u);
    put16(rt, node + 0x58u, 0u);
    put8(rt, node + 0x5Au, 0u);
    put(rt, node + 0x5Cu, 0u);
    const u32 previous = word(rt, node);
    put(rt, node + 0x6Cu, 0xFFFFFFFFu);
    put8(rt, node + 0x89u, 0xFFFFFFFFu);
    put(rt, node + 0x60u, 0u);
    put(rt, node + 0x64u, 0u);
    put(rt, node + 0x68u, 0u);
    put8(rt, node + 0x84u, 0u);
    put8(rt, node + 0x85u, 0u);
    put8(rt, node + 0x86u, 0u);
    put8(rt, node + 0x87u, 0u);
    put8(rt, node + 0x88u, 0xFFFFFFFFu);
    if (previous != node) {
        put(rt, previous + 4u, word(rt, node + 4u));
        const u32 next = word(rt, node + 4u);
        put(rt, node + 4u, node);
        put(rt, next, previous);
        put(rt, node, node);
    }
    const u32 owner_list = owner + 0x14u;
    const u32 first = word(rt, owner_list);
    put(rt, node + 4u, owner_list);
    put(rt, first + 4u, node);
    const u32 flags = word(rt, owner + 0xCu);
    const u32 next = word(rt, node + 4u);
    put(rt, node, first);
    put(rt, owner + 0xCu, flags | 2u);
    put(rt, next, node);
    give(ctx, node);
}

// Starts a node (mode 1) for the message's key, value and frame count and stamps it with the owner's halfword +0x22; if none
// can be made and that tag is not negative, the tag is given to 0x08ADA528.
void func_08AE3914(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 message = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 owner = word(rt, self + 0x10u);
    const u32 key = word(rt, message + 4u);
    const u32 frames = word(rt, message + 0xCu);
    const s32 tag = s16_at(rt, owner + 0x22u);
    const u32 value = word(rt, message + 8u);
    call(rt, ctx, 0x08AE3604u, {self, key});
    if (call(rt, ctx, 0x08ADA4D8u, {static_cast<u32>(tag)}) == 0u) return;
    const u32 node = call(rt, ctx, 0x08AE3158u, {self, key, 1u, value, frames});
    if (node != 0u) {
        put16(rt, node + 0x1Cu, static_cast<u32>(tag));
    } else if (tag >= 0) {
        call(rt, ctx, 0x08ADA528u, {static_cast<u32>(tag)});
    }
}

// Sets bit 2 of the object's flags (+0xC) from whether source +4 is non-zero and, if that changed them, sends message 0x15
// with that value to 0x08AE85E8 for each live node of the list at +0x18.
void func_08AE3B24(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    const u32 value = word(rt, source + 4u);
    const u32 old_flags = word(rt, object + 0xCu);
    const u32 new_flags = value != 0u ? (old_flags | 4u) : (old_flags & ~4u);
    give(ctx, old_flags);
    if (old_flags == new_flags) return;
    u32 next = word(rt, object + 0x18u);
    put(rt, object + 0xCu, new_flags);
    bool at_end = s32_at(rt, next + 8u) < 0;
    give(ctx, at_end ? 1u : 0u);
    u32 node = at_end ? 0u : next;
    while (node != 0u) {
        put(rt, frame.at(0u), 0x15u);
        put(rt, frame.at(4u), value);
        call(rt, ctx, 0x08AE85E8u, {static_cast<u32>(s16_at(rt, node + 0x1Au)), frame.at(0u)});
        next = word(rt, node + 4u);
        at_end = s32_at(rt, next + 8u) < 0;
        give(ctx, at_end ? 1u : 0u);
        node = at_end ? 0u : next;
    }
}

// Sends the node's slot (+0x1A) a six-word message built on the stack: {0, a1, the halfword at *(+0x24), a2, a3, t0}.
void func_08AE4488(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x50u);
    put(rt, frame.at(4u), argument(ctx, 1));
    put(rt, frame.at(0u), 0u);
    const u32 half_pointer = word(rt, object + 0x24u);
    const s32 slot = s16_at(rt, object + 0x1Au);
    const s32 half = s16_at(rt, half_pointer);
    put(rt, frame.at(0xCu), argument(ctx, 2));
    put(rt, frame.at(8u), static_cast<u32>(half));
    put(rt, frame.at(0x10u), argument(ctx, 3));
    put(rt, frame.at(0x14u), argument(ctx, 4));
    give(ctx, half_pointer);
    call(rt, ctx, 0x08AE85E8u, {static_cast<u32>(slot), frame.at(0u)});
}

// Sends message 0xF {0xF, a1, a2, a3}: to the object through 0x08AE4568 when t0 is non-zero, else to its slot (+0x1A).
void func_08AE47C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x50u);
    put(rt, frame.at(0u), 0xFu);
    put(rt, frame.at(4u), argument(ctx, 1));
    put(rt, frame.at(8u), argument(ctx, 2));
    put(rt, frame.at(0xCu), argument(ctx, 3));
    give(ctx, 0xFu);
    if (argument(ctx, 4) != 0u) {
        call(rt, ctx, 0x08AE4568u, {object, frame.at(0u)});
    } else {
        call(rt, ctx, 0x08AE85E8u, {static_cast<u32>(s16_at(rt, object + 0x1Au)), frame.at(0u)});
    }
}

// Passes 0x08AE3828 a five-word message {0, 0x08AE4A7C's answer, the halfword at a1 +0x18, a3, t0} for the object in a0.
void func_08AE4A90(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 field_0c = argument(ctx, 3);
    const u32 field_10 = argument(ctx, 4);
    GuestFrame frame(ctx, 0x40u);
    const u32 answer = call(rt, ctx, 0x08AE4A7Cu, {self, source, argument(ctx, 2)});
    const s32 half = s16_at(rt, source + 0x18u);
    put(rt, frame.at(0xCu), field_0c);
    put(rt, frame.at(0x10u), field_10);
    put(rt, frame.at(4u), answer);
    put(rt, frame.at(8u), static_cast<u32>(half));
    put(rt, frame.at(0u), 0u);
    call(rt, ctx, 0x08AE3828u, {self, frame.at(0u)});
}

// Returns 3 when 0x08AE35BC accepts what 0x08AE4A7C gives for the object, else 0.
void func_08AE4B68(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 item = call(rt, ctx, 0x08AE4A7Cu, {self});
    const u32 found = call(rt, ctx, 0x08AE35BCu, {self, item});
    give(ctx, found != 0u ? 3u : 0u);
}

// If the block at 0x08D40978 is in use, releases its three handles (+0x24, +0x3C, +0x54) and clears its 0xC0 bytes.
void func_08AE687C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 table = 0x08D40978u;
    give(ctx, 0x08D40000u);
    if (word(rt, table) == 0u) return;
    call(rt, ctx, 0x08AD85C8u, {word(rt, table + 0x24u)});
    call(rt, ctx, 0x08AD85C8u, {word(rt, table + 0x3Cu)});
    call(rt, ctx, 0x08AD85C8u, {word(rt, table + 0x54u)});
    call(rt, ctx, guest::memset, {table, 0u, 0xC0u});
}

// Moves a parameter (kind) of object a1 to a target (a3, added to the current value when t1 is set), clamped to the kind's
// range: at once when the frame count t0 is not positive, else by a fade node linked into list a0. Returns the node or 0.
void func_08AE6BCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 list = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    const u32 kind = argument(ctx, 2);
    const u32 amount = argument(ctx, 3);
    const u32 frames = argument(ctx, 4);
    const u32 relative = argument(ctx, 5);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08AE6E94u, {list, kind, kind, amount});
    const u32 current = call(rt, ctx, 0x08AE69A0u, {object, kind});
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
        give(ctx, 0u);
        return;
    }
    if (signed_of(frames) <= 0) {
        call(rt, ctx, 0x08AE6920u, {object, kind, limit, current});
        give(ctx, 0u);
        return;
    }
    const u32 head = word(rt, 0x08D409C0u);
    const u32 node = s32_at(rt, head + 8u) < 0 ? 0u : head;
    if (node == 0u) {
        if ((word(rt, 0x08CDFB3Cu) & 2u) != 0u) {
            call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB44u), 0x08C91908u, 0x2EAu, 0x08C91994u});
        }
        give(ctx, 0u);
        return;
    }
    const float duration = static_cast<float>(signed_of(frames)) * float_at(rt, 0x08CB6138u);
    put(rt, node + 0x10u, object);
    const float rate = float_at(rt, 0x08CB613Cu) / duration;
    put16(rt, node + 0x14u, kind);
    put16(rt, node + 0x16u, limit);
    put16(rt, node + 0x18u, current);
    put(rt, node + 0x1Cu, 0u);
    put_float(rt, node + 0x20u, duration);
    put_float(rt, node + 0x24u, rate);
    unlink_node_616(rt, node);
    link_before_616(rt, list, node);
    give(ctx, node);
}

// Releases a fade node: when it has an object (+0x10) first applies its kind (+0x14) and target (+0x16) through
// 0x08AE6920, then moves the node to the free list at 0x08D409BC.
void func_08AE6DCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 node = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = word(rt, node + 0x10u);
    if (object != 0u) {
        const s32 kind = s16_at(rt, node + 0x14u);
        const s32 target = s16_at(rt, node + 0x16u);
        call(rt, ctx, 0x08AE6920u, {object, static_cast<u32>(kind), static_cast<u32>(target)});
    }
    unlink_node_616(rt, node);
    give(ctx, link_before_616(rt, 0x08D409BCu, node));
}

// Picks a record of the {first, last} index range a0 in group a2 and returns its word +0: kind (a3) 0 / 1 the highest
// level (ties: rank) with level >= / > key a1, kind 2 a random one with level >= key. Under t0 records in the group, 0x08AE9798.
void func_08AE991C(Runtime &rt, AllegrexContext &ctx) {
    const u32 range = argument(ctx, 0);
    const s32 key = signed_of(argument(ctx, 1));
    const u32 group = argument(ctx, 2);
    const s32 kind = signed_of(argument(ctx, 3));
    const s32 requested = signed_of(argument(ctx, 4));
    const s32 wanted = requested < 1 ? 1 : requested;
    GuestFrame frame(ctx, 0x20u);
    const s32 first = s32_at(rt, range);
    const s32 last = s32_at(rt, range + 4u);
    if (kind == 0 || kind == 1) {
        u32 best = 0xFFFFFFFFu;
        s32 best_level = -1;
        s32 best_rank = -1;
        s32 total = 0;
        if (last >= first) {
            u32 record = word(rt, 0x08D40A3Cu) + static_cast<u32>(first) * 0x38u;
            for (s32 index = first; index <= last; ++index, record += 0x38u) {
                if ((u8_at(rt, record + 4u) & 1u) == 0u || word(rt, record + 8u) != group) continue;
                ++total;
                const s32 level = s16_at(rt, record + 6u);
                if (kind == 0 ? level < key : level <= key) continue;
                if (signed_of(best) >= 0 && best_level >= level) {
                    if (best_level != level || s32_at(rt, record + 0xCu) < best_rank) continue;
                }
                const s32 rank = s32_at(rt, record + 0xCu);
                best = word(rt, record);
                best_level = level;
                best_rank = rank;
            }
        }
        if (total < wanted) {
            give(ctx, 1u);
            call(rt, ctx, 0x08AE9798u, {range, static_cast<u32>(key)});
            return;
        }
        give(ctx, best);
        return;
    }
    if (kind == 2) {
        s32 total = 0;
        s32 eligible = 0;
        if (last >= first) {
            u32 record = word(rt, 0x08D40A3Cu) + static_cast<u32>(first) * 0x38u;
            for (s32 index = first; index <= last; ++index, record += 0x38u) {
                if ((u8_at(rt, record + 4u) & 1u) == 0u || word(rt, record + 8u) != group) continue;
                ++total;
                if (s16_at(rt, record + 6u) >= key) ++eligible;
            }
        }
        if (total < wanted) {
            give(ctx, 1u);
            call(rt, ctx, 0x08AE9798u, {range, static_cast<u32>(key)});
            return;
        }
        if (eligible <= 0) {
            give(ctx, 0xFFFFFFFFu);
            return;
        }
        const s32 chosen = remainder(signed_of(call(rt, ctx, 0x08AD9E2Cu)), eligible);
        s32 seen = 0;
        if (last >= first) {
            u32 record = word(rt, 0x08D40A3Cu) + static_cast<u32>(first) * 0x38u;
            for (s32 index = first; index <= last; ++index, record += 0x38u) {
                if ((u8_at(rt, record + 4u) & 1u) == 0u || word(rt, record + 8u) != group) continue;
                if (s16_at(rt, record + 6u) < key) continue;
                if (chosen == seen++) {
                    give(ctx, word(rt, record));
                    return;
                }
            }
        }
        if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u) {
            call(rt, ctx, 0x08AD83B8u,
                 {word(rt, 0x08CDFB40u), 0x08C91AB4u, 0x1BFu, 0x08C91B00u, static_cast<u32>(total), static_cast<u32>(seen),
                  static_cast<u32>(chosen)});
        }
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u) {
        call(rt, ctx, 0x08AD83B8u,
             {word(rt, 0x08CDFB40u), 0x08C91AB4u, 0x1CBu, 0x08C91AE4u, static_cast<u32>(kind), static_cast<u32>(wanted), range});
    }
    give(ctx, 0xFFFFFFFFu);
}

} // namespace st_08AE3158
} // namespace gt::game

GT_DECOMP(0x08AE3158u, gt::game::st_08AE3158::func_08AE3158, gt::ReturnKind::Word);
GT_DECOMP(0x08AE3914u, gt::game::st_08AE3158::func_08AE3914, gt::ReturnKind::Word);
GT_DECOMP(0x08AE3B24u, gt::game::st_08AE3158::func_08AE3B24, gt::ReturnKind::Word);
GT_DECOMP(0x08AE4488u, gt::game::st_08AE3158::func_08AE4488, gt::ReturnKind::Word);
GT_DECOMP(0x08AE47C4u, gt::game::st_08AE3158::func_08AE47C4, gt::ReturnKind::Word);
GT_DECOMP(0x08AE4A90u, gt::game::st_08AE3158::func_08AE4A90, gt::ReturnKind::Word);
GT_DECOMP(0x08AE4B68u, gt::game::st_08AE3158::func_08AE4B68, gt::ReturnKind::Word);
GT_DECOMP(0x08AE687Cu, gt::game::st_08AE3158::func_08AE687C, gt::ReturnKind::Word);
GT_DECOMP(0x08AE6BCCu, gt::game::st_08AE3158::func_08AE6BCC, gt::ReturnKind::Word);
GT_DECOMP(0x08AE6DCCu, gt::game::st_08AE3158::func_08AE6DCC, gt::ReturnKind::Word);
GT_DECOMP(0x08AE991Cu, gt::game::st_08AE3158::func_08AE991C, gt::ReturnKind::Word);
