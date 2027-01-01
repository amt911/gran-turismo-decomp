// Functions that share the helpers of this file.
#include "gt/types/08C5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Returns the current character of a stream iterator {buffer, cached}, reading the next one when needed.
static u32 look_r2208(Game &game, u32 &buffer, u32 &cached) {
    if (buffer == 0u) return 0xFFFFFFFFu;
    if (cached == 0xFFFFFFFFu) {
        const u32 next = word(game, buffer + 8u);
        cached = next < word(game, buffer + 0xCu) ? u8_at(game, next) : call_virtual(game, buffer, 0x24u, {buffer}).v0;
        if (cached == 0xFFFFFFFFu) buffer = 0u;
    }
    return cached;
}

// The end iterator's look, whose buffer lives in a frame slot and is cleared when it reaches the end.
static u32 look_end(Game &game, u32 slot, u32 &cached) {
    const u32 buffer = word(game, slot);
    if (buffer == 0u) return 0xFFFFFFFFu;
    if (cached == 0xFFFFFFFFu) {
        const u32 next = word(game, buffer + 8u);
        cached = next < word(game, buffer + 0xCu) ? u8_at(game, next) : call_virtual(game, buffer, 0x24u, {buffer}).v0;
        if (cached == 0xFFFFFFFFu) put(game, slot, 0u);
    }
    return cached;
}

// Advances a stream iterator by one character.
static void advance_r2208(Game &game, u32 buffer) {
    const u32 next = word(game, buffer + 8u);
    if (next < word(game, buffer + 0xCu)) {
        put(game, buffer + 8u, next + 1u);
    } else {
        call_virtual(game, buffer, 0x28u, {buffer});
    }
}

} // namespace

// Matches the stream iterators at a1 (begin) and a2 (end) against the name strings at t0 (t1 of them), writes the index of
// the one that fits to *a3 (else raises bit 2 of *t3), and returns the updated begin iterator {buffer, cached char}.
GT_FUNCTION(0x08C5C4B4u, match_input_name, DoubleWord, (Game &game, u32, Ptr<Object_08C5C4B4_1> begin, Ptr<Object_08C5C4B4_2> end, u32 result, u32 names, u32 count, Ptr<Object_08C5C4B4_6> locale, Ptr<Object_08C5C4B4_7> errors)) {
    constexpr u32 kEnd = 0xFFFFFFFFu;
    VariableFrame frame(game, 0x80u);
    const auto rd = [&](u32 offset) { return word(game, frame.at(offset)); };
    const auto wr = [&](u32 offset, u32 value) { put(game, frame.at(offset), value); };
    const Frame slot_frame(game, 0u);
    const SavedAndReloaded saved(game, slot_frame, {{16u, 0x50u}, {17u, 0x54u}, {18u, 0x58u}, {19u, 0x5Cu},
                                                    {20u, 0x60u}, {21u, 0x64u}, {22u, 0x68u}, {23u, 0x6Cu},
                                                    {30u, 0x70u}, {31u, 0x74u}});
    wr(0x24u, result);
    wr(0x28u, names);
    wr(0x2Cu, errors);
    u32 buffer = begin->f0;
    u32 cached = begin->cached;
    u32 end_buffer = end->buffer;
    u32 end_cached = end->f4;
    const u32 facet = get_entry_for_locale_id(game, address_of(locale->locale));
    wr(0x20u, facet);
    // Indices of the candidates still possible, in a block of run-time size below the frame.
    const u32 candidates = frame.alloca_bytes(count * 4u, 0x1Eu, 4u);
    wr(0x38u, 0u);
    wr(0x3Cu, 0u);
    wr(0x30u, candidates);

    const u32 head = look_r2208(game, buffer, cached);
    wr(0x18u, 0u);
    const u32 tail = look_r2208(game, end_buffer, end_cached);
    wr(0x18u, end_buffer);
    const auto fail = [&]() {
        const Ptr<u32> target = rd(0x2Cu);
        *target |= 4u;
        wr(0x38u, buffer);
        wr(0x3Cu, cached);
        return pair(buffer, cached);
    };
    if ((head == kEnd) == (tail == kEnd)) return fail();

    // Names whose first character fits, directly or after the facet converts it (virtual +8).
    const s32 initial = static_cast<s8>(head);
    bool single = false;
    if (count == 0u) {
        wr(0x1Cu, 0u);
        wr(0x10u, 0u);
        if (rd(0x1Cu) != 1u) return fail();
        single = true;
    } else {
        wr(0x1Cu, 0u);
        u32 index = 0u;
        Ptr<u32> name_slot = rd(0x28u);
        Ptr<u32> candidate_slot = rd(0x30u);
        while (index < count) {
            const Ptr<s8> name = *name_slot;
            ++name_slot;
            const s32 first = *name;
            bool fits = false;
            if (initial == first) {
                fits = true;
            } else {
                const u32 facet_now = rd(0x20u);
                const s32 converted = static_cast<s8>(call_virtual(game, facet_now, 8u, {facet_now, static_cast<u32>(first)}).v0);
                fits = (initial == converted);
            }
            if (fits) {
                *candidate_slot = index;
                ++index;
                wr(0x1Cu, rd(0x1Cu) + 1u);
                ++candidate_slot;
            } else {
                ++index;
            }
        }
        const u32 matched_after = rd(0x1Cu);
        wr(0x10u, 0u);
        if (matched_after < 2u) {
            if (rd(0x1Cu) != 1u) return fail();
            single = true;
        } else {
            wr(0x10u, 0u);
            while (true) {
                const Ptr<u32> cand_ptr = rd(0x30u);
                const Ptr<u32> names_ptr = rd(0x28u);
                u32 shortest = gt_libc_strlen(game, names_ptr[*cand_ptr]);
                wr(0x04u, shortest);
                u32 inner = 1u;
                Ptr<u32> scan = cand_ptr;
                while (true) {
                    const u32 cand_index = scan[1u];
                    const Ptr<u32> names_now = rd(0x28u);
                    ++inner;
                    const u32 name = names_now[cand_index];
                    const u32 length = gt_libc_strlen(game, name);
                    ++scan;
                    const u32 prev = rd(0x04u);
                    wr(0x00u, length);
                    const u32 best = length < prev ? length : prev;
                    const u32 bound = rd(0x1Cu);
                    wr(0x04u, best);
                    if (!(inner < bound)) break;
                }
                if (buffer != 0u) {
                    advance_r2208(game, buffer);
                    cached = kEnd;
                }
                const u32 next_position = rd(0x10u) + 1u;
                if (next_position >= rd(0x04u)) return fail();
                wr(0x10u, next_position);
                const u32 next = look_r2208(game, buffer, cached);
                const u32 limit = look_end(game, frame.at(0x18u), end_cached);
                if ((next == kEnd) == (limit == kEnd)) return fail();
                // Drop the candidates whose next character differs; the last candidate takes the rejected one's place.
                const Ptr<u32> cand_base = rd(0x30u);
                u32 end_ptr = cand_base + rd(0x1Cu) * 4u;
                Ptr<u32> scan_ptr = cand_base;
                u32 kept = 0u;
                while (true) {
                    const u32 cand_index = *scan_ptr;
                    const Ptr<u32> names_now = rd(0x28u);
                    const u32 name = names_now[cand_index];
                    const u32 pos = rd(0x10u);
                    const s32 expected = s8_at(game, name + pos);
                    const s32 actual = static_cast<s8>(look_r2208(game, buffer, cached));
                    if (expected == actual) {
                        const u32 bound = rd(0x1Cu);
                        ++kept;
                        ++scan_ptr;
                        if (!(kept < bound)) break;
                    } else {
                        end_ptr -= 4u;
                        const u32 last = *Ptr<u32>{end_ptr};
                        wr(0x1Cu, rd(0x1Cu) - 1u);
                        const u32 bound = rd(0x1Cu);
                        *scan_ptr = last;
                        if (!(kept < bound)) break;
                    }
                }
                if (rd(0x1Cu) < 2u) break;
            }
            if (rd(0x1Cu) != 1u) return fail();
            single = true;
        }
    }
    if (!single) return pair(buffer, cached);
    if (buffer != 0u) {
        advance_r2208(game, buffer);
        cached = kEnd;
    }
    // The rest of the only name left has to follow in the input.
    const Ptr<u32> cand_ptr = rd(0x30u);
    const u32 position = rd(0x10u);
    const u32 name = word(game, rd(0x28u) + *cand_ptr * 4u);
    const u32 length = gt_libc_strlen(game, name);
    u32 compared = position + 1u;
    if (compared < length) {
        wr(0x14u, name + compared);
        while (compared < length) {
            const u32 next = look_r2208(game, buffer, cached);
            const u32 limit = look_end(game, frame.at(0x18u), end_cached);
            if ((next == kEnd) == (limit == kEnd)) break;
            const s32 expected = s8_at(game, rd(0x14u));
            const s32 actual = static_cast<s8>(look_r2208(game, buffer, cached));
            if (expected != actual) break;
            if (buffer != 0u) {
                advance_r2208(game, buffer);
                cached = kEnd;
            }
            ++compared;
            wr(0x14u, rd(0x14u) + 1u);
        }
    }
    if (compared != length) return fail();
    const Ptr<Object_08C5C4B4_final_candidates> final_candidates = rd(0x30u);
    const Ptr<Object_08C5C4B4_result_target> result_target = rd(0x24u);
    result_target->f0 = final_candidates->f0;
    wr(0x38u, buffer);
    wr(0x3Cu, cached);
    return pair(buffer, cached);
}

} // namespace gt::game
