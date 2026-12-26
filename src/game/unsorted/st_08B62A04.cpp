// Structured rewrites of functions from 08B62A04 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// a0 owner, a1 key, a2 optional base object, a3 result block {+0 kind, +4 status, +8 flags, +0xC object}.
// Asks 0x08B62884 first (non-zero: done, v0 = 1); otherwise walks the owner's entries from the last one down,
// asking each entry's object (virtual +0x18) to fill a stack record and merging it into a3.
// v0 = 1 on every early exit, otherwise (status word at a3 + 4) != 0.
GT_FUNCTION(0x08B62A04u, func_08B62A04, Word, (Game &game, u32 owner, u32 key, u32 base, u32 out)) {
    Frame frame(game, 0x50u);
    put(game, frame.at(0x10u), owner);
    put(game, frame.at(0x14u), key);
    if (func_08B62884(game, owner, key, base, out) != 0u) {
        return 1u;
    }
    // The owner and the key are read back from the frame: a callee that writes past its record changes them.
    u32 flags = word(game, out + 8u);
    if ((flags & 0x10u) != 0u) flags = word(game, word(game, frame.at(0x10u)) + 8u);
    const u32 first_owner = word(game, frame.at(0x10u));
    const u32 count = word(game, first_owner + 0xCu);
    for (u32 done = 0u; done != count; ++done) {
        const u32 index = count - 1u - done;
        const u32 entry = first_owner + 0x10u + 8u * index;
        const u32 info = word(game, word(game, frame.at(0x10u)) + 8u * index + 0x14u);
        const u32 delta = static_cast<u32>(static_cast<s32>(info) >> 8);
        const u32 bit1 = (info >> 1) & 1u;
        const u32 bit0 = info & 1u;
        put(game, frame.at(0u), 0u);
        put(game, frame.at(4u), 0u);
        put(game, frame.at(8u), flags);
        put(game, frame.at(0xCu), 0u);
        if (bit1 == 0u && (flags & 1u) == 0u) continue;
        u32 adjusted = 0u;
        if (base != 0u) {
            adjusted = base + delta;
            if (bit0 != 0u) adjusted = base + word(game, word(game, base) + delta);
        }
        const u32 object = word(game, entry);
        if (call_virtual(game, object, 0x18u, {object, word(game, frame.at(0x14u)), adjusted, frame.at(0u)}).v0 == 0u) continue;
        if (word(game, frame.at(0xCu)) == 8u && bit0 != 0u) {
            put(game, frame.at(0xCu), word(game, entry));
        }
        u32 record_flags = word(game, frame.at(4u));
        if (static_cast<s32>(record_flags) >= 4 && bit1 == 0u) {
            record_flags &= ~2u;
            put(game, frame.at(4u), record_flags);
        }
        const u32 previous = word(game, out + 0xCu);
        if (previous == 0u) {
            const u32 kind = word(game, frame.at(0u));
            const u32 merged_flags = word(game, frame.at(4u));
            const u32 merged_object = word(game, frame.at(0xCu));
            put(game, out + 8u, word(game, frame.at(8u)));
            put(game, out, kind);
            put(game, out + 0xCu, merged_object);
            put(game, out + 4u, merged_flags);
            if (static_cast<s32>(merged_flags) < 4) {
                return 1u;
            }
            if ((merged_flags & 2u) != 0u) {
                if ((word(game, word(game, frame.at(0x10u)) + 8u) & 1u) == 0u) {
                    return 1u;
                }
            } else {
                if ((merged_flags & 1u) == 0u || (word(game, word(game, frame.at(0x10u)) + 8u) & 2u) == 0u) {
                    return 1u;
                }
            }
            continue;
        }
        const u32 current_kind = word(game, out);
        const u32 record_kind = word(game, frame.at(0u));
        if (current_kind != record_kind) {
            put(game, out + 4u, 2u);
            put(game, out, 0u);
            return 1u;
        }
        if (current_kind == 0u) {
            const u32 record_object = word(game, frame.at(0xCu));
            if (record_object == 8u || previous == 8u || word(game, record_object + 4u) != word(game, previous + 4u)) {
                put(game, out + 4u, 2u);
                return 1u;
            }
        }
        put(game, out + 4u, word(game, out + 4u) | word(game, frame.at(4u)));
    }
    return word(game, out + 4u) != 0u ? 1u : 0u;
}

// __vmi_class_type_info::__do_dyncast (libstdc++): a0 type, a1 src2dst, a2 access path, a3 dst type, t0 object, t1 src type,
// t2 src pointer, t3 result {+0 dst_ptr, +4 whole2dst, +8 whole2src, +0xC dst2src, +0x10 details}. Walks the bases, last
// first; returns "ambiguous".
GT_FUNCTION(0x08B6300Cu, func_08B6300C, Word,
            (Game &game, u32 self, u32 src2dst, u32 access_path, u32 dst_type, u32 object, u32 src_type, u32 src_ptr, u32 result)) {
    Frame frame(game, 0x70u);
    put(game, frame.at(0x30u), access_path);
    put(game, frame.at(0x34u), dst_type);
    put(game, frame.at(0x38u), object);
    put(game, frame.at(0x3Cu), src_type);
    // The loop state lives in the frame too, and is read back from there after the calls.
    const u32 ambiguous_slot = frame.at(0x2Cu);
    const u32 count_slot = frame.at(0x20u);
    const u32 done_slot = frame.at(0x28u);
    const u32 cursor_slot = frame.at(0x24u);

    if ((word(game, result + 0x10u) & 0x10u) != 0u) put(game, result + 0x10u, word(game, self + 8u));

    if (object == src_ptr && word(game, self + 4u) == word(game, src_type + 4u)) {
        put(game, result + 8u, access_path);
        return 0u;
    }
    if (word(game, self + 4u) == word(game, dst_type + 4u)) {
        put(game, result + 4u, access_path);
        put(game, result, object);
        if (signed_of(src2dst) >= 0) {
            put(game, result + 0xCu, src_ptr != object + src2dst ? 1u : 6u);
        } else if (src2dst == 0xFFFFFFFEu) {
            put(game, result + 0xCu, 1u);
        }
        return 0u;
    }

    // What kind of path leads from `candidate` to src_ptr, when the other side's kind is `other`.
    const auto settle = [&](u32 other, u32 candidate) -> u32 {
        if (signed_of(other) >= 4 && !((other & 1u) != 0u && (word(game, self + 8u) & 2u) != 0u)) return 1u;
        if (signed_of(src2dst) >= 0) return src_ptr == candidate + src2dst ? 6u : 1u;
        if (src2dst == 0xFFFFFFFEu) return 1u;
        const u32 target_type = word(game, frame.at(0x34u));
        return call_virtual(game, target_type, 0x20u, {target_type, src2dst, candidate, word(game, frame.at(0x3Cu)), src_ptr}).v0;
    };

    const u32 base_count = word(game, self + 0xCu);
    put(game, ambiguous_slot, 0u);
    put(game, count_slot, base_count);
    put(game, done_slot, 0u);
    put(game, cursor_slot, self + base_count * 8u + 8u);
    const auto next_base = [&] {
        const u32 done = word(game, done_slot) + 1u;
        const u32 cursor = word(game, cursor_slot) - 8u;
        put(game, done_slot, done);
        put(game, cursor_slot, cursor);
    };
    for (u32 index = base_count - 1u; word(game, count_slot) != word(game, done_slot); --index, next_base()) {
        const u32 offset_flags = word(game, self + index * 8u + 0x14u);  // the base is {+0 type, +4 offset and flags}
        const u32 details = word(game, result + 0x10u);
        put(game, frame.at(0u), 0u);
        put(game, frame.at(4u), 0u);
        put(game, frame.at(8u), 0u);
        put(game, frame.at(0xCu), 0u);
        put(game, frame.at(0x10u), details);
        u32 path = word(game, frame.at(0x30u));
        u32 offset = static_cast<u32>(signed_of(offset_flags) >> 8);
        if ((offset_flags & 1u) != 0u) {  // virtual base: the offset is in the vtable
            path |= 1u;
            offset = word(game, word(game, word(game, frame.at(0x38u))) + offset);
        }
        const u32 base_ptr = word(game, frame.at(0x38u)) + offset;
        if ((offset_flags & 2u) == 0u) {  // not a public base
            if (src2dst == 0xFFFFFFFEu && (details & 3u) == 0u) continue;
            path &= ~2u;
        }

        const u32 base_type = word(game, word(game, cursor_slot));
        const u32 base_ambiguous = call_virtual(game, base_type, 0x1Cu, {base_type, src2dst, path, word(game, frame.at(0x34u)), base_ptr, word(game, frame.at(0x3Cu)), src_ptr, frame.at(0u)}).v0;
        const u32 whole2src = word(game, result + 8u) | word(game, frame.at(8u));
        u32 new_kind = word(game, frame.at(0xCu));
        put(game, result + 8u, whole2src);
        if (new_kind == 6u || new_kind == 2u) {
            const u32 found = word(game, frame.at(0u));
            const u32 whole2dst = word(game, frame.at(4u));
            put(game, result + 0xCu, new_kind);
            put(game, result, found);
            put(game, result + 4u, whole2dst);
            return base_ambiguous;
        }

        const u32 dst = word(game, result);
        const u32 found = word(game, frame.at(0u));
        if (word(game, ambiguous_slot) == 0u && dst == 0u) {  // the first candidate
            const u32 whole2dst = word(game, frame.at(4u));
            put(game, result, found);
            put(game, result + 4u, whole2dst);
            if (found != 0u && whole2src != 0u && (word(game, self + 8u) & 1u) == 0u) {
                return base_ambiguous;
            }
            put(game, ambiguous_slot, base_ambiguous);
            if (whole2src == 4u) {
                return base_ambiguous;
            }
            continue;
        }
        if (dst != 0u && found == dst) {  // the same destination again
            const u32 previous = word(game, result + 4u);
            put(game, result + 4u, previous | word(game, frame.at(4u)));
            if (whole2src == 4u) {
                return word(game, ambiguous_slot);
            }
            continue;
        }
        const bool conflict = dst != 0u ? found != 0u || (base_ambiguous & 1u) != 0u : found != 0u && (word(game, ambiguous_slot) & 1u) != 0u;
        if (!conflict) {
            if (whole2src == 4u) {
                return word(game, ambiguous_slot);
            }
            continue;
        }

        u32 old_kind = word(game, result + 0xCu);
        if (signed_of(whole2src) < 4 || ((whole2src & 1u) != 0u && (word(game, result + 0x10u) & 2u) != 0u)) {
            if (signed_of(old_kind) <= 0) old_kind = settle(new_kind, dst);
            if (signed_of(new_kind) <= 0) new_kind = settle(old_kind, word(game, frame.at(0u)));
        } else {
            if (old_kind == 0u) old_kind = 1u;
            if (new_kind == 0u) new_kind = 1u;
        }

        if (signed_of(old_kind ^ new_kind) < 4) {
            if (signed_of(old_kind & new_kind) >= 4) {
                put(game, result + 0xCu, 2u);
                put(game, result, 0u);
                return 1u;
            }
            const u32 current = word(game, result + 8u);
            put(game, ambiguous_slot, 1u);
            put(game, result + 0xCu, 1u);
            put(game, result, 0u);
            if (current == 4u) {
                return word(game, ambiguous_slot);
            }
            continue;
        }
        if (signed_of(new_kind) >= 4) {
            old_kind = new_kind;
            put(game, result, word(game, frame.at(0u)));
            put(game, ambiguous_slot, 0u);
            put(game, result + 4u, word(game, frame.at(4u)));
        }
        put(game, result + 0xCu, old_kind);
        if ((old_kind & 2u) != 0u || (old_kind & 1u) == 0u) {
            return 0u;
        }
        if (word(game, result + 8u) == 4u) {
            return word(game, ambiguous_slot);
        }
    }
    return word(game, ambiguous_slot);
}

} // namespace gt::game
