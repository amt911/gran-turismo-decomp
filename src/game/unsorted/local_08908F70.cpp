// Functions that share the helpers of this file.
#include "gt/types/0890.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/08C6.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C6.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// 0x08908F70: over the count (half at +4) of 0x10-byte entries at this->field_24, keeps the entry whose
// 0x08908DD0(entry, a1) float beats the running best (starting at 0x7F7FFFFF); v0 = best entry, v1 = the
// best float's bits, f0 = the last callee's float.
GT_FUNCTION(0x08908F70u, find_nearest_entry, DoubleWord, (Game &game, Ptr<Object_08908F70> self, Ptr<Vector3> other)) {
    GT_FRAME(0x40u);
    float best = float_of(0x7F7FFFFFu);
    u32 best_entry = 0u;
    const u32 count = self->entry_count;
    if (static_cast<s32>(count) > 0) {
        for (u32 i = 0u; static_cast<s32>(i) < static_cast<s32>(self->entry_count); ++i) {
            const u32 entry = self->entry_base + (i << 4);
            const float score = get_min_squared_distance(game, entry, other);
            if (score < best) {
                best = score;
                best_entry = entry;
            }
        }
    }
    return pair(best_entry, bits_of(best));
}

// Looks up the first path segment (up to the first '/') in the list at scope+0xC via 0x08B7B8C4; returns the entry,
// recurses on the rest after a '/', or returns 0. High result word is the last callee's.
GT_FUNCTION(0x08B1DEB4u, find_node_by_path, DoubleWord, (Game &game, Ptr<Object_08B1DEB4> scope, Ptr<u8> path)) {
    GT_FRAME(0x60u);
    Ptr<Object_08B1DEB4> result = 0u;
    const u64 slash_result = gt_libc_strchrnul(game, path, 0x2Fu);
    const Ptr<s8> slash = static_cast<u32>(slash_result);
    u32 high = static_cast<u32>(slash_result >> 32);
    const u32 length = slash - path;
    if (length < 0x40u) {
        const u64 copy_result = libc_strncpy(game, frame.at(0u), path, length);
        high = static_cast<u32>(copy_result >> 32);
        Ptr<Object_08B1DEB4> entry = scope->fC;
        put8(game, frame.at(0u) + length, 0u);
        while (entry != 0u) {
            const u64 compare_result = libc_strcasecmp(game, frame.at(0u), entry->f4);
            high = static_cast<u32>(compare_result >> 32);
            const s32 order = signed_of(static_cast<u32>(compare_result));
            if (order > 0) {
                entry = entry->f14;
                continue;
            }
            if (order != 0) {
                entry = 0u;
                break;
            }
            const s32 slash_character = *slash;
            if (slash_character == 0x2Fu) {
                const u64 nested = find_node_by_path(game, entry, slash + 1u);
                entry = static_cast<u32>(nested);
                high = static_cast<u32>(nested >> 32);
            } else {
                high = static_cast<u32>(slash_character);
            }
            break;
        }
        result = entry;
    }
    return pair(result, high);
}

// money_put::put for a digit string: copies the iterator at a1 and calls the international (flag byte a2 set, 0x08C6500C) or
// local (0x08C65724) formatter with ios a3, fill character t0 and digits t1. Returns the iterator it gives back.
GT_FUNCTION(0x08C65E3Cu, MoneyPut_do_put_text, DoubleWord, (Game &game, Ptr<Object_08C593D8> self, Ptr<Object_08C65E3C_1> source, u32 flag, Ptr<Object_08C6500C_2> ios, u32 fill, Ptr<Object_08C6500C_4> digits)) {
    GT_FRAME(0x30u);
    const u32 result = frame.at(0u);
    const u32 iterator = frame.at(8u);
    const u32 failed = source->f4;
    const u32 buffer = source->f0;
    put8(game, iterator + 4u, failed);
    put(game, iterator, buffer);
    const u32 fill_character = static_cast<u32>(static_cast<s8>(fill));
    const u64 written = (flag & 0xFFu) != 0u
        ? put_money_digits(game, self, iterator, ios, fill_character, digits)
        : format_money_value(game, self, iterator, ios, fill_character, digits);
    put(game, result, static_cast<u32>(written));
    put8(game, result + 4u, static_cast<u32>(written >> 32));
    put(game, frame.at(0x10u), static_cast<u32>(written));
    return pair(word(game, result), word(game, result + 4u));
}

} // namespace gt::game
