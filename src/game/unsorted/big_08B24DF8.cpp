// 0x08B24DF8: the table builder of a Huffman-style decoder (zlib's huft_build shape): code lengths in, a table of
// 4-byte entries {u16 value; u8 extra; u8 bits} out. Written from tools.disasm as structured C.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>

namespace gt::game {
namespace big_08B24DF8 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
inline s32 signed_of(u32 value) { return static_cast<std::int32_t>(value); }
inline u32 sign_byte(u32 value) { return static_cast<u32>(static_cast<std::int32_t>(static_cast<std::int8_t>(value))); }

// The bit-reversal step of the code tables: the block at 0x08B25130 and the one at 0x08B25288 differ only in the
// registers they use. `code ^= bit` first, then shift `bit` right, xoring it into `code` again while the new bit is set.
inline u32 reverse_code(u32 code, u32 &bit) {
    code ^= bit;
    for (;;) {
        bit >>= 1;
        if ((code & bit) == 0u) break;
        code ^= bit;
    }
    return code;
}

// 0x08B24DF8 (a0 = the table it fills, a1 = a size limit, a2 = the code lengths, a3 = how many, t0 = a bit ceiling,
// t1 = an optional u32 per position, t2 = the index of position 0 in that array) -> the code count, -1 when the
// limit is too small.
//
// The 17 entries at fp+0 group the positions by code length: [0] A = head, [2] B = tail, [4] C = previous position,
// [6] D = base index, [8] E = level bit, [A] F = next index, [C] G = count left, [E] H = first position of the run.
// A length above 16 indexes past the 17 entries into the frame's own words (0x110..0x12C), as the original does: those
// words are read and written through guest memory here, so the aliasing is reproduced rather than modelled.
u32 build_table(Runtime &rt, AllegrexContext &ctx, u32 fp, u32 records) {
    const u32 out = ctx.gpr[4];
    const u32 data = ctx.gpr[6];
    const s32 count = signed_of(ctx.gpr[7]);
    const u32 max_bits = ctx.gpr[8];
    // The arguments the original keeps (and re-reads) in its frame; a table entry above 16 can alias them.
    put(rt, fp + 0x128u, ctx.gpr[9]);
    put(rt, fp + 0x124u, ctx.gpr[5]);
    u32 group_base = ctx.gpr[10];
    if (ctx.gpr[9] == 0u) group_base = 0x7FFFFFFFu;  // no per-position array: every index is "below" the base
    const auto ld16 = [&](u32 address) { return static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(address))); };
    const auto st16 = [&](u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); };
    const auto nodes = [&]() { return word(rt, fp + 0x12Cu); };
    for (u32 length = 0u; length != 17u; ++length) {
        const u32 entry = fp + length * 16u;
        st16(entry + 0u, 0xFFFFu);
        st16(entry + 2u, 0xFFFFu);
        st16(entry + 4u, 0xFFFFu);
        st16(entry + 6u, 0u);
        st16(entry + 8u, 0u);
        st16(entry + 0xAu, 0u);
        st16(entry + 0xCu, 0u);
        st16(entry + 0xEu, 0u);
    }
    // The position records: 4 bytes each, in a run-time block below the 0x170 frame.
    put(rt, fp + 0x12Cu, records);
    if (count > 0) {
        for (s32 i = 0; i != count; ++i) {
            const u32 length = byte_u(rt, data + static_cast<u32>(i));
            const u32 record = nodes() + static_cast<u32>(i) * 4u;
            const u32 entry = fp + length * 16u;
            if (length == 0u) continue;
            const s32 tail = ld16(entry + 2u);
            st16(record + 0u, 0xFFFFu);
            st16(record + 2u, 0u);
            st16(entry + 2u, static_cast<u32>(i));
            if (tail < 0) {
                st16(entry + 4u, static_cast<u32>(i));
                st16(entry + 0u, static_cast<u32>(i));
            } else {
                st16(nodes() + static_cast<u32>(tail) * 4u + 0u, static_cast<u32>(i));
                if (static_cast<u32>(i) != static_cast<u32>(tail) + 1u) {
                    const s32 previous = ld16(entry + 4u);
                    st16(entry + 4u, static_cast<u32>(i));
                    st16(nodes() + static_cast<u32>(previous) * 4u + 2u, static_cast<u32>(tail - previous + 1));
                }
            }
        }
    }
    // The first code length that appears; 17 when none does.
    u32 unused = 17u;
    for (u32 length = 0u; length != 17u; ++length) {
        if (ld16(fp + length * 16u + 4u) >= 0) {
            unused = length;
            break;
        }
    }
    put(rt, fp + 0x120u, unused);
    const u32 seen = word(rt, fp + 0x120u);
    const u32 bits = (signed_of(seen) < signed_of(max_bits)) ? max_bits : seen;
    const u32 codes = 1u << (bits & 31u);
    const u32 limit_value = word(rt, fp + 0x124u);  // read before a high `bits` can alias it
    put(rt, fp + 0x11Cu, codes + 1u);
    put16(rt, out + 0u, 1u);
    st16(fp + bits * 16u + 8u, 1u << ((bits - 1u) & 31u));
    st16(fp + bits * 16u + 0xCu, codes);
    put8(rt, out + 2u, bits);
    put8(rt, out + 3u, 0u);
    st16(fp + bits * 16u + 6u, 1u);
    st16(fp + bits * 16u + 0xAu, 0u);
    if (limit_value < codes + 1u) {
        return 0xFFFFFFFFu;
    }
    const u32 unused_again = word(rt, fp + 0x120u);
    if (signed_of(unused_again) >= 17) {
        // No length appears: the original fills one bogus entry (from the frame words the index aliases) and answers
        // the remaining count.
        for (u32 index = unused_again;; ++index) {
            const u32 entry = fp + index * 16u;
            const u32 count_left = static_cast<u32>(ld16(entry + 0xCu));
            const u32 base = static_cast<u32>(ld16(entry + 6u));
            const u32 level_bit = static_cast<u32>(ld16(entry + 8u));
            u32 code = static_cast<u32>(ld16(entry + 0xAu));
            if (count_left != 0u) {
                for (u32 i = 0u; i != count_left; ++i) {
                    const u32 at = out + ((code + base) << 2);
                    put8(rt, at + 3u, 0u);
                    put16(rt, at + 0u, 0xFFFFu);
                    put8(rt, at + 2u, 0u);
                    u32 step = level_bit;
                    if ((code & level_bit) != 0u) code = reverse_code(code, step);
                    code ^= step;
                }
            }
            if (!(unused_again < index + 1u)) continue;
            return word(rt, fp + 0x11Cu);
        }
    }
    // Second pass: every length that appears gets its codes, walking the position runs of that length.
    u32 length_index = unused_again;  // s3
    u32 parent = bits;                // t5
    put(rt, fp + 0x110u, bits - unused_again);
    u32 last_bound = unused_again;    // the original's t4: kept across the loop and compared after it
    for (; length_index != 17u;) {
        const u32 here = fp + length_index * 16u;  // s5
        const s32 previous = ld16(here + 4u);
        if (previous < 0) {
            put(rt, fp + 0x110u, word(rt, fp + 0x110u) - 1u);
            ++length_index;
            continue;
        }
        const s32 tail = ld16(here + 2u);
        u32 base_length = length_index;            // the table entry the codes come from
        u32 next_count = 0u;
        if (signed_of(length_index) < signed_of(bits)) {
            next_count = word(rt, fp + 0x110u);
            base_length = bits;
        }
        const u32 base_entry = fp + base_length * 16u;
        put(rt, fp + 0x118u, base_entry);
        st16(nodes() + static_cast<u32>(previous) * 4u + 2u, static_cast<u32>(tail - previous + 1));
        const u32 start = static_cast<u32>(ld16(base_entry + 0xEu));
        put(rt, fp + 0x114u, start);
        u32 base_index = static_cast<u32>(ld16(base_entry + 6u));    // t2: where this length's codes start
        u32 level_bit = static_cast<u32>(ld16(base_entry + 8u));     // t6
        u32 next_index = static_cast<u32>(ld16(base_entry + 0xAu));  // a3: the code being built
        u32 count_left = static_cast<u32>(ld16(base_entry + 0xCu));  // t0: codes left at this level
        u32 position = static_cast<u32>(ld16(here + 0u));            // t8
        const u32 run_codes = 1u << (next_count & 31u);              // t7
        u32 produced = length_index - start;                         // s7: the code's length in bits
        // Every position run of this length: `runs` consecutive positions at `position`.
        for (;;) {
            u32 runs = static_cast<u32>(ld16(nodes() + position * 4u + 2u));  // s4
            u32 source = word(rt, fp + 0x128u) + ((position - group_base) << 2) + 2u;  // s0
            u32 run = 0u;
            do {
            if (count_left == 0u) {
                // A new level: the code block of this length starts at the parent's next index.
                const u32 parent_entry = fp + parent * 16u;
                const u32 parent_next = static_cast<u32>(ld16(parent_entry + 0xAu));
                const u32 parent_base = static_cast<u32>(ld16(parent_entry + 6u));
                const u32 old_remaining = word(rt, fp + 0x11Cu);
                const u32 spread = length_index - parent;
                const u32 entry = out + ((parent_base + parent_next) << 2);
                put16(rt, entry + 0u, old_remaining);
                const u32 step = 1u << (spread & 31u);
                const u32 new_remaining = old_remaining + step;
                const u32 limit = word(rt, fp + 0x124u);
                put(rt, fp + 0x11Cu, new_remaining);
                put8(rt, entry + 3u, 0u);
                put8(rt, entry + 2u, spread);
                if (limit < new_remaining) {
                    return 0xFFFFFFFFu;
                }
                put(rt, fp + 0x114u, parent);
                produced = spread;
                parent = length_index;
                next_index = 0u;
                base_index = old_remaining;
                level_bit = 1u << ((spread - 1u) & 31u);
                count_left = step;
            }
                u32 value = position;  // v1: the word's high half, or the position when there is no array
                u32 extra = 0u;        // a0: ~low half
                if (!(signed_of(position) < signed_of(group_base))) {
                    const u32 packed = word(rt, source - 2u);
                    extra = ~(packed & 0xFFFFu);
                    value = packed >> 16;
                }
                if (signed_of(run_codes) > 0) {
                    const u32 low = value & 0xFFFFu;
                    const u32 sign = sign_byte(extra);
                    u32 code = next_index;
                    for (u32 i = 0u; i != run_codes; ++i) {
                        const u32 at = out + ((base_index + code) << 2);
                        put8(rt, at + 3u, produced);
                        put16(rt, at + 0u, low);
                        put8(rt, at + 2u, sign);
                        u32 step = level_bit;
                        if ((code & level_bit) != 0u) code = reverse_code(code, step);
                        code ^= step;
                    }
                    next_index = code;
                }
                count_left -= run_codes;
                if (count_left == 0u) {
                    // The level is full: the code is recomputed backwards from the table entries below it.
                    u32 bound = length_index;  // t4
                    u32 at = here - 4u;
                    for (;;) {
                        --bound;
                        if (signed_of(bound) < signed_of(bits)) break;
                        const u32 decrement = static_cast<u32>(ld16(at)) - 1u;
                        if (decrement == 0xFFFFFFFFu) {
                            at -= 0x10u;
                            continue;
                        }
                        const u32 low = static_cast<u32>(ld16(at - 4u));
                        u32 high = static_cast<u32>(ld16(at - 2u));
                        st16(at, decrement);
                        const u32 slot = at - 2u;
                        u32 shift = low;
                        if ((high & low) != 0u) {
                            high ^= shift;
                            shift >>= 1;
                            while ((high & shift) != 0u) {
                                high ^= shift;
                                shift >>= 1;
                            }
                        }
                        st16(slot, high ^ shift);
                        if (decrement != 0u) break;
                        at -= 0x10u;
                    }
                    parent = bound;       // L_51C8: t5 = t4, then the run counter
                    last_bound = bound;   // the original's t4 survives into the next block
                }
                ++run;
                source += 4u;
                ++position;
            } while (run != runs);
            // The record's first field links the runs of this length.
            position = static_cast<u32>(ld16(nodes() + (position << 2) - 4u));
            if (signed_of(position) < 0) break;
        }
        const u32 written = word(rt, fp + 0x118u);
        st16(written + 0xEu, word(rt, fp + 0x114u));
        st16(written + 6u, base_index);
        st16(written + 8u, level_bit);
        st16(written + 0xAu, next_index);
        st16(written + 0xCu, count_left);
        last_bound = length_index;
        put(rt, fp + 0x110u, word(rt, fp + 0x110u) - 1u);
        ++length_index;
    }
    // Entries for the lengths that never appeared (the original compares its stale t4 with the remaining count).
    const u32 remaining = word(rt, fp + 0x120u);
    if (signed_of(last_bound) < signed_of(remaining)) {
        return word(rt, fp + 0x11Cu);
    }
    for (u32 index = remaining;; ++index) {
        const u32 entry = fp + index * 16u;
        const u32 count_left = static_cast<u32>(ld16(entry + 0xCu));
        const u32 base = static_cast<u32>(ld16(entry + 6u));
        const u32 level_bit = static_cast<u32>(ld16(entry + 8u));
        u32 code = static_cast<u32>(ld16(entry + 0xAu));
        if (count_left != 0u) {
            for (u32 i = 0u; i != count_left; ++i) {
                const u32 at = out + ((code + base) << 2);
                put8(rt, at + 3u, 0u);
                put16(rt, at + 0u, 0xFFFFu);
                put8(rt, at + 2u, 0u);
                u32 step = level_bit;
                if ((code & level_bit) != 0u) code = reverse_code(code, step);
                code ^= step;
            }
        }
        if (!(signed_of(last_bound) < signed_of(index + 1u))) continue;
        return word(rt, fp + 0x11Cu);
    }
}

// The frame also holds the saved s0-s7 and fp (0x140..0x160): a code length above 16 indexes past the 17 entries and
// overwrites them, so the registers the original restores come back from the frame, not from the caller.
void func_08B24DF8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x170u);
    const u32 fp = frame.at(0u);
    for (u32 i = 0u; i < 8u; ++i) put(rt, fp + 0x140u + 4u * i, ctx.gpr[16u + i]);
    put(rt, fp + 0x160u, ctx.gpr[30]);
    ctx.gpr[30] = fp;
    GuestFrame records(ctx, (ctx.gpr[7] * 4u + 0x1Eu) & ~15u);  // 4 bytes per position (a3 = how many)
    const u32 result = build_table(rt, ctx, fp, records.at(0u));
    for (u32 i = 0u; i < 8u; ++i) ctx.gpr[16u + i] = word(rt, fp + 0x140u + 4u * i);
    ctx.gpr[30] = word(rt, fp + 0x160u);
    ctx.gpr[2] = result;
}

} // namespace
} // namespace big_08B24DF8
} // namespace gt::game

GT_DECOMP(0x08B24DF8u, gt::game::big_08B24DF8::func_08B24DF8, gt::ReturnKind::Word);
