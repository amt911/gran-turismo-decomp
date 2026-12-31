// Structured rewrites of functions from 08B62A04 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B6.hpp"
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
GT_FUNCTION(0x08B62A04u, VmiClassTypeInfo_do_upcast_result, Word, (Game &game, Ptr<Object_08B62724> owner, u32 key, Ptr<Object_08B62A04_2> base, Ptr<Object_08B62884_3> out)) {
    GT_FRAME(0x50u);
    put(game, frame.at(0x10u), owner);
    put(game, frame.at(0x14u), key);
    if (ClassTypeInfo_do_upcast_result(game, pointer_cast<Object_08B6259C>(owner), key, base, out) != 0u) {
        return 1u;
    }
    // The owner and the key are read back from the frame: a callee that writes past its record changes them.
    u32 flags = out->f8;
    if ((flags & 0x10u) != 0u) flags = word(game, word(game, frame.at(0x10u)) + 8u);
    const Ptr<Object_08B62A04_first_owner> first_owner = word(game, frame.at(0x10u));
    const u32 count = first_owner->count;
    for (u32 done = 0u; done != count; ++done) {
        const u32 index = count - 1u - done;
        const Ptr<Object_08B62A04_entry> entry = address_of(first_owner->entries[index]);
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
            if (bit0 != 0u) adjusted = base + word(game, base->offset + delta);
        }
        const u32 object = entry->f0;
        if (call_virtual(game, object, 0x18u, {object, word(game, frame.at(0x14u)), adjusted, frame.at(0u)}).v0 == 0u) continue;
        if (word(game, frame.at(0xCu)) == 8u && bit0 != 0u) {
            put(game, frame.at(0xCu), entry->f0);
        }
        u32 record_flags = word(game, frame.at(4u));
        if (static_cast<s32>(record_flags) >= 4 && bit1 == 0u) {
            record_flags &= ~2u;
            put(game, frame.at(4u), record_flags);
        }
        const Ptr<Object_08B62A04_merged_object> previous = out->previous;
        if (previous == 0u) {
            const u32 kind = word(game, frame.at(0u));
            const u32 merged_flags = word(game, frame.at(4u));
            const Ptr<Object_08B62A04_merged_object> merged_object = word(game, frame.at(0xCu));
            out->f8 = word(game, frame.at(8u));
            out->base = kind;
            out->previous = merged_object;
            out->f4 = merged_flags;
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
        const u32 current_kind = out->base;
        const u32 record_kind = word(game, frame.at(0u));
        if (current_kind != record_kind) {
            out->f4 = 2u;
            out->base = 0u;
            return 1u;
        }
        if (current_kind == 0u) {
            const Ptr<Object_08B62A04_record_object> record_object = word(game, frame.at(0xCu));
            if (record_object == 8u || previous == 8u || record_object->f4 != previous->key) {
                out->f4 = 2u;
                return 1u;
            }
        }
        out->f4 |= word(game, frame.at(4u));
    }
    return out->f4 != 0u ? 1u : 0u;
}

// __vmi_class_type_info::__do_dyncast (libstdc++): a0 type, a1 src2dst, a2 access path, a3 dst type, t0 object, t1 src type,
// t2 src pointer, t3 result {+0 dst_ptr, +4 whole2dst, +8 whole2src, +0xC dst2src, +0x10 details}. Walks the bases, last
// first; returns "ambiguous".
GT_FUNCTION(0x08B6300Cu, VmiClassTypeInfo_do_dyncast, Word,
            (Game &game, Ptr<Object_08B62724> self, u32 src2dst, u32 access_path, Ptr<Object_08B6300C_3> dst_type, u32 object, Ptr<Object_08B6300C_5> src_type, u32 src_ptr, Ptr<Object_08B6300C_7> result)) {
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

    if ((result->f10 & 0x10u) != 0u) result->f10 = self->f8;

    if (object == src_ptr && self->f4 == src_type->f4) {
        result->f8 = access_path;
        return 0u;
    }
    if (self->f4 == dst_type->f4) {
        result->f4 = access_path;
        result->f0 = object;
        if (signed_of(src2dst) >= 0) {
            result->fC = src_ptr != object + src2dst ? 1u : 6u;
        } else if (src2dst == 0xFFFFFFFEu) {
            result->fC = 1u;
        }
        return 0u;
    }

    // What kind of path leads from `candidate` to src_ptr, when the other side's kind is `other`.
    const auto settle = [&](u32 other, u32 candidate) -> u32 {
        if (signed_of(other) >= 4 && !((other & 1u) != 0u && (self->f8 & 2u) != 0u)) return 1u;
        if (signed_of(src2dst) >= 0) return src_ptr == candidate + src2dst ? 6u : 1u;
        if (src2dst == 0xFFFFFFFEu) return 1u;
        const u32 target_type = word(game, frame.at(0x34u));
        return call_virtual(game, target_type, 0x20u, {target_type, src2dst, candidate, word(game, frame.at(0x3Cu)), src_ptr}).v0;
    };

    const u32 base_count = self->fC;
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
        const u32 offset_flags = self->f14[index].f0;  // the base is {+0 type, +4 offset and flags}
        const u32 details = result->f10;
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
        const u32 whole2src = result->f8 | word(game, frame.at(8u));
        u32 new_kind = word(game, frame.at(0xCu));
        result->f8 = whole2src;
        if (new_kind == 6u || new_kind == 2u) {
            const u32 found = word(game, frame.at(0u));
            const u32 whole2dst = word(game, frame.at(4u));
            result->fC = new_kind;
            result->f0 = found;
            result->f4 = whole2dst;
            return base_ambiguous;
        }

        const u32 dst = result->f0;
        const u32 found = word(game, frame.at(0u));
        if (word(game, ambiguous_slot) == 0u && dst == 0u) {  // the first candidate
            const u32 whole2dst = word(game, frame.at(4u));
            result->f0 = found;
            result->f4 = whole2dst;
            if (found != 0u && whole2src != 0u && (self->f8 & 1u) == 0u) {
                return base_ambiguous;
            }
            put(game, ambiguous_slot, base_ambiguous);
            if (whole2src == 4u) {
                return base_ambiguous;
            }
            continue;
        }
        if (dst != 0u && found == dst) {  // the same destination again
            const u32 previous = result->f4;
            result->f4 = previous | word(game, frame.at(4u));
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

        u32 old_kind = result->fC;
        if (signed_of(whole2src) < 4 || ((whole2src & 1u) != 0u && (result->f10 & 2u) != 0u)) {
            if (signed_of(old_kind) <= 0) old_kind = settle(new_kind, dst);
            if (signed_of(new_kind) <= 0) new_kind = settle(old_kind, word(game, frame.at(0u)));
        } else {
            if (old_kind == 0u) old_kind = 1u;
            if (new_kind == 0u) new_kind = 1u;
        }

        if (signed_of(old_kind ^ new_kind) < 4) {
            if (signed_of(old_kind & new_kind) >= 4) {
                result->fC = 2u;
                result->f0 = 0u;
                return 1u;
            }
            const u32 current = result->f8;
            put(game, ambiguous_slot, 1u);
            result->fC = 1u;
            result->f0 = 0u;
            if (current == 4u) {
                return word(game, ambiguous_slot);
            }
            continue;
        }
        if (signed_of(new_kind) >= 4) {
            old_kind = new_kind;
            result->f0 = word(game, frame.at(0u));
            put(game, ambiguous_slot, 0u);
            result->f4 = word(game, frame.at(4u));
        }
        result->fC = old_kind;
        if ((old_kind & 2u) != 0u || (old_kind & 1u) == 0u) {
            return 0u;
        }
        if (result->f8 == 4u) {
            return word(game, ambiguous_slot);
        }
    }
    return word(game, ambiguous_slot);
}

} // namespace gt::game
