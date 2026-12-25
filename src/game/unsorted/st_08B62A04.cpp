// Structured rewrites of functions from 08B62A04 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B62A04 {

using namespace gt::game::structured;

// a0 owner, a1 key, a2 optional base object, a3 result block {+0 kind, +4 status, +8 flags, +0xC object}.
// Asks 0x08B62884 first (non-zero: done, v0 = 1); otherwise walks the owner's entries from the last one down,
// asking each entry's object (virtual +0x18) to fill a stack record and merging it into a3.
// v0 = 1 on every early exit, otherwise (status word at a3 + 4) != 0.
void func_08B62A04(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 base = argument(ctx, 2);
    const u32 out = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    put(rt, frame.at(0x10u), owner);
    put(rt, frame.at(0x14u), key);
    if (call(rt, ctx, 0x08B62884u, {owner, key, base, out}) != 0u) {
        give(ctx, 1u);
        return;
    }
    // The owner and the key are read back from the frame: a callee that writes past its record changes them.
    u32 flags = word(rt, out + 8u);
    if ((flags & 0x10u) != 0u) flags = word(rt, word(rt, frame.at(0x10u)) + 8u);
    const u32 first_owner = word(rt, frame.at(0x10u));
    const u32 count = word(rt, first_owner + 0xCu);
    for (u32 done = 0u; done != count; ++done) {
        const u32 index = count - 1u - done;
        const u32 entry = first_owner + 0x10u + 8u * index;
        const u32 info = word(rt, word(rt, frame.at(0x10u)) + 8u * index + 0x14u);
        const u32 delta = static_cast<u32>(static_cast<s32>(info) >> 8);
        const u32 bit1 = (info >> 1) & 1u;
        const u32 bit0 = info & 1u;
        put(rt, frame.at(0u), 0u);
        put(rt, frame.at(4u), 0u);
        put(rt, frame.at(8u), flags);
        put(rt, frame.at(0xCu), 0u);
        if (bit1 == 0u && (flags & 1u) == 0u) continue;
        u32 adjusted = 0u;
        if (base != 0u) {
            adjusted = base + delta;
            if (bit0 != 0u) adjusted = base + word(rt, word(rt, base) + delta);
        }
        const u32 object = word(rt, entry);
        if (call_virtual(rt, ctx, object, 0x18u, {object, word(rt, frame.at(0x14u)), adjusted, frame.at(0u)}) == 0u) continue;
        if (word(rt, frame.at(0xCu)) == 8u && bit0 != 0u) {
            put(rt, frame.at(0xCu), word(rt, entry));
        }
        u32 record_flags = word(rt, frame.at(4u));
        if (static_cast<s32>(record_flags) >= 4 && bit1 == 0u) {
            record_flags &= ~2u;
            put(rt, frame.at(4u), record_flags);
        }
        const u32 previous = word(rt, out + 0xCu);
        if (previous == 0u) {
            const u32 kind = word(rt, frame.at(0u));
            const u32 merged_flags = word(rt, frame.at(4u));
            const u32 merged_object = word(rt, frame.at(0xCu));
            put(rt, out + 8u, word(rt, frame.at(8u)));
            put(rt, out, kind);
            put(rt, out + 0xCu, merged_object);
            put(rt, out + 4u, merged_flags);
            if (static_cast<s32>(merged_flags) < 4) {
                give(ctx, 1u);
                return;
            }
            if ((merged_flags & 2u) != 0u) {
                if ((word(rt, word(rt, frame.at(0x10u)) + 8u) & 1u) == 0u) {
                    give(ctx, 1u);
                    return;
                }
            } else {
                if ((merged_flags & 1u) == 0u || (word(rt, word(rt, frame.at(0x10u)) + 8u) & 2u) == 0u) {
                    give(ctx, 1u);
                    return;
                }
            }
            continue;
        }
        const u32 current_kind = word(rt, out);
        const u32 record_kind = word(rt, frame.at(0u));
        if (current_kind != record_kind) {
            put(rt, out + 4u, 2u);
            put(rt, out, 0u);
            give(ctx, 1u);
            return;
        }
        if (current_kind == 0u) {
            const u32 record_object = word(rt, frame.at(0xCu));
            if (record_object == 8u || previous == 8u || word(rt, record_object + 4u) != word(rt, previous + 4u)) {
                put(rt, out + 4u, 2u);
                give(ctx, 1u);
                return;
            }
        }
        put(rt, out + 4u, word(rt, out + 4u) | word(rt, frame.at(4u)));
    }
    give(ctx, word(rt, out + 4u) != 0u ? 1u : 0u);
}

// __vmi_class_type_info::__do_dyncast (libstdc++): a0 type, a1 src2dst, a2 access path, a3 dst type, t0 object, t1 src type,
// t2 src pointer, t3 result {+0 dst_ptr, +4 whole2dst, +8 whole2src, +0xC dst2src, +0x10 details}. Walks the bases, last
// first; returns "ambiguous".
void func_08B6300C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 src2dst = argument(ctx, 1);
    const u32 access_path = argument(ctx, 2);
    const u32 dst_type = argument(ctx, 3);
    const u32 object = argument(ctx, 4);
    const u32 src_type = argument(ctx, 5);
    const u32 src_ptr = argument(ctx, 6);
    const u32 result = argument(ctx, 7);
    GuestFrame frame(ctx, 0x70u);
    put(rt, frame.at(0x30u), access_path);
    put(rt, frame.at(0x34u), dst_type);
    put(rt, frame.at(0x38u), object);
    put(rt, frame.at(0x3Cu), src_type);
    // The loop state lives in the frame too, and is read back from there after the calls.
    const u32 ambiguous_slot = frame.at(0x2Cu);
    const u32 count_slot = frame.at(0x20u);
    const u32 done_slot = frame.at(0x28u);
    const u32 cursor_slot = frame.at(0x24u);

    if ((word(rt, result + 0x10u) & 0x10u) != 0u) put(rt, result + 0x10u, word(rt, self + 8u));

    if (object == src_ptr && word(rt, self + 4u) == word(rt, src_type + 4u)) {
        put(rt, result + 8u, access_path);
        give(ctx, 0u);
        return;
    }
    if (word(rt, self + 4u) == word(rt, dst_type + 4u)) {
        put(rt, result + 4u, access_path);
        put(rt, result, object);
        if (signed_of(src2dst) >= 0) {
            put(rt, result + 0xCu, src_ptr != object + src2dst ? 1u : 6u);
        } else if (src2dst == 0xFFFFFFFEu) {
            put(rt, result + 0xCu, 1u);
        }
        give(ctx, 0u);
        return;
    }

    // What kind of path leads from `candidate` to src_ptr, when the other side's kind is `other`.
    const auto settle = [&](u32 other, u32 candidate) -> u32 {
        if (signed_of(other) >= 4 && !((other & 1u) != 0u && (word(rt, self + 8u) & 2u) != 0u)) return 1u;
        if (signed_of(src2dst) >= 0) return src_ptr == candidate + src2dst ? 6u : 1u;
        if (src2dst == 0xFFFFFFFEu) return 1u;
        const u32 target_type = word(rt, frame.at(0x34u));
        return call_virtual(rt, ctx, target_type, 0x20u, {target_type, src2dst, candidate, word(rt, frame.at(0x3Cu)), src_ptr});
    };

    const u32 base_count = word(rt, self + 0xCu);
    put(rt, ambiguous_slot, 0u);
    put(rt, count_slot, base_count);
    put(rt, done_slot, 0u);
    put(rt, cursor_slot, self + base_count * 8u + 8u);
    const auto next_base = [&] {
        const u32 done = word(rt, done_slot) + 1u;
        const u32 cursor = word(rt, cursor_slot) - 8u;
        put(rt, done_slot, done);
        put(rt, cursor_slot, cursor);
    };
    for (u32 index = base_count - 1u; word(rt, count_slot) != word(rt, done_slot); --index, next_base()) {
        const u32 offset_flags = word(rt, self + index * 8u + 0x14u);  // the base is {+0 type, +4 offset and flags}
        const u32 details = word(rt, result + 0x10u);
        put(rt, frame.at(0u), 0u);
        put(rt, frame.at(4u), 0u);
        put(rt, frame.at(8u), 0u);
        put(rt, frame.at(0xCu), 0u);
        put(rt, frame.at(0x10u), details);
        u32 path = word(rt, frame.at(0x30u));
        u32 offset = static_cast<u32>(signed_of(offset_flags) >> 8);
        if ((offset_flags & 1u) != 0u) {  // virtual base: the offset is in the vtable
            path |= 1u;
            offset = word(rt, word(rt, word(rt, frame.at(0x38u))) + offset);
        }
        const u32 base_ptr = word(rt, frame.at(0x38u)) + offset;
        if ((offset_flags & 2u) == 0u) {  // not a public base
            if (src2dst == 0xFFFFFFFEu && (details & 3u) == 0u) continue;
            path &= ~2u;
        }

        const u32 base_type = word(rt, word(rt, cursor_slot));
        const u32 base_ambiguous = call_virtual(rt, ctx, base_type, 0x1Cu,
                                                {base_type, src2dst, path, word(rt, frame.at(0x34u)), base_ptr,
                                                 word(rt, frame.at(0x3Cu)), src_ptr, frame.at(0u)});
        const u32 whole2src = word(rt, result + 8u) | word(rt, frame.at(8u));
        u32 new_kind = word(rt, frame.at(0xCu));
        put(rt, result + 8u, whole2src);
        if (new_kind == 6u || new_kind == 2u) {
            const u32 found = word(rt, frame.at(0u));
            const u32 whole2dst = word(rt, frame.at(4u));
            put(rt, result + 0xCu, new_kind);
            put(rt, result, found);
            put(rt, result + 4u, whole2dst);
            give(ctx, base_ambiguous);
            return;
        }

        const u32 dst = word(rt, result);
        const u32 found = word(rt, frame.at(0u));
        if (word(rt, ambiguous_slot) == 0u && dst == 0u) {  // the first candidate
            const u32 whole2dst = word(rt, frame.at(4u));
            put(rt, result, found);
            put(rt, result + 4u, whole2dst);
            if (found != 0u && whole2src != 0u && (word(rt, self + 8u) & 1u) == 0u) {
                give(ctx, base_ambiguous);
                return;
            }
            put(rt, ambiguous_slot, base_ambiguous);
            if (whole2src == 4u) {
                give(ctx, base_ambiguous);
                return;
            }
            continue;
        }
        if (dst != 0u && found == dst) {  // the same destination again
            const u32 previous = word(rt, result + 4u);
            put(rt, result + 4u, previous | word(rt, frame.at(4u)));
            if (whole2src == 4u) {
                give(ctx, word(rt, ambiguous_slot));
                return;
            }
            continue;
        }
        const bool conflict = dst != 0u ? found != 0u || (base_ambiguous & 1u) != 0u : found != 0u && (word(rt, ambiguous_slot) & 1u) != 0u;
        if (!conflict) {
            if (whole2src == 4u) {
                give(ctx, word(rt, ambiguous_slot));
                return;
            }
            continue;
        }

        u32 old_kind = word(rt, result + 0xCu);
        if (signed_of(whole2src) < 4 || ((whole2src & 1u) != 0u && (word(rt, result + 0x10u) & 2u) != 0u)) {
            if (signed_of(old_kind) <= 0) old_kind = settle(new_kind, dst);
            if (signed_of(new_kind) <= 0) new_kind = settle(old_kind, word(rt, frame.at(0u)));
        } else {
            if (old_kind == 0u) old_kind = 1u;
            if (new_kind == 0u) new_kind = 1u;
        }

        if (signed_of(old_kind ^ new_kind) < 4) {
            if (signed_of(old_kind & new_kind) >= 4) {
                put(rt, result + 0xCu, 2u);
                put(rt, result, 0u);
                give(ctx, 1u);
                return;
            }
            const u32 current = word(rt, result + 8u);
            put(rt, ambiguous_slot, 1u);
            put(rt, result + 0xCu, 1u);
            put(rt, result, 0u);
            if (current == 4u) {
                give(ctx, word(rt, ambiguous_slot));
                return;
            }
            continue;
        }
        if (signed_of(new_kind) >= 4) {
            old_kind = new_kind;
            put(rt, result, word(rt, frame.at(0u)));
            put(rt, ambiguous_slot, 0u);
            put(rt, result + 4u, word(rt, frame.at(4u)));
        }
        put(rt, result + 0xCu, old_kind);
        if ((old_kind & 2u) != 0u || (old_kind & 1u) == 0u) {
            give(ctx, 0u);
            return;
        }
        if (word(rt, result + 8u) == 4u) {
            give(ctx, word(rt, ambiguous_slot));
            return;
        }
    }
    give(ctx, word(rt, ambiguous_slot));
}

} // namespace st_08B62A04
} // namespace gt::game

GT_DECOMP(0x08B62A04u, gt::game::st_08B62A04::func_08B62A04, gt::ReturnKind::Word);
GT_DECOMP(0x08B6300Cu, gt::game::st_08B62A04::func_08B6300C, gt::ReturnKind::Word);
