// ---- from main-session batch 266 (draft abb130b3a4906b94f8792db8269d07d7abb9954c) ----
// New batch, main session 266: three long functions the gate never could run (each ~382 instructions and every one of
// them driven by objects the synthetic arena cannot invent on its own), written by hand as structured C from
// `tools.disasm`. Draft: not verified by the differential gate yet.
//
// Shapes the batch repeats (the helpers below hold them):
//  - a shared holder: `lock(h); *count += 1; unlock(h)` around every copy of a reference (the lock/unlock pair at
//    0x08B34888 / 0x08B34B24, the count at holder + 0x2C), and the release side, which decrements under the lock and,
//    when the count reaches zero, empties the holder's +0x34/+0x38 pair (two virtual destructors), calls 0x08B34C1C
//    when the byte at +0x30 is set, unlocks, runs the two objects' destructors and then 0x08B28BE0 / 0x08B64654
//    (the delete) on the holder;
//  - the reference-counted 0x10/0x14 sized records whose two kernel counters sit at +4 and +8 (ll/sc decrements, the
//    old value compared with 1) and whose vtable slots 2 / 3 (offsets 8 / 0xC) are the two destructor halves;
//  - a copy-on-write string: the data pointer's length at data-0xC and its count at data-4, an "empty" singleton record
//    compared with 0x08D77498, the release guard 0x08B60804(count-4, -1) (a positive old count keeps the record) and
//    0x08C74884(record, frame slot) as the delete;
//  - a table looked up by name: 0x08B5C2B0(key) answers the slot, the container's word 0 holds {?, entries, count}, an
//    out-of-range or empty slot throws through 0x08B5A9FC (which does not return);
//  - a virtual call: `lw v1, 0(rt); lw v0, slot(v1); jalr v0`, the callee starting with v0 = its own address
//    (call_indirect), and a plain `jal` whose v0 is left to the callee (call_set).
// No names: none of the three has evidence (no string, no import, no decompiled caller names them).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_266 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest `jal` with its argument registers set as the original sets them before the `jal` (a0 in order): what the
// call does not pass keeps the value the context holds, as the original's unused argument registers do. Afterwards
// v0 / v1 / f0 are the callee's (a callee that never writes v0 hands the caller's previous value on).
GuestResult call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// A guest `lw v1, 0(object); lw v0, slot(v1); jalr v0`: v0 starts as the target (an empty virtual returns its own
// address) and afterwards holds the callee's result.
u32 virtual_call(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    return call_indirect(rt, ctx, word(rt, word(rt, object) + slot), arguments);
}

// The ll/sc decrement of a kernel word: the value before the decrement (the sc loop always succeeds on one core).
u32 decrement_word(Runtime &rt, u32 address) {
    const u32 before = word(rt, address);
    put(rt, address, before - 1u);
    return before;
}
void increment_word(Runtime &rt, u32 address) { put(rt, address, word(rt, address) + 1u); }

} // namespace

// 0x08906A44 (a0 = an output block of two words, a1 = a value handed to the first constructor call, a3 = a pointer to
// the word holding the shared holder; a2 is never read). Builds the record at a0: the 0x15C-byte primary object with
// its 0x10-byte counted wrapper at +4, a 0x88-byte object of class 0x08CC5530 (its +0x3C receives 13 bytes of
// 0x08CA16CC), a 0x14-byte counted watch record of class 0x08CC5570 over the primary and the holder, then runs
// 0x0890A78C(primary + 0x144, a1, 0x08CA16DC, 0, a3, {primary, wrapper}) and drops the wrapper's count again.

namespace {

// 0x08C6304C / 0x08C614E4 (a0 = the object, a1 = a pointer to the container whose word 0 holds {?, entries, count};
// the two members differ only in the name key, 0x08D77490 / 0x08D77494). The byte at +0x43 is set, the entry for the
// key is taken (an out-of-range or empty slot throws through 0x08B5A9FC) and the object is filled from it: the entry's
// vtable slot 0x10 answers a counted string, copied into a fresh 0x08B6461C buffer (length at +0x, buffer four bytes
// below it) for the members at +0xC/+8, +0x18/+0x14, +0x20/+0x1C and +0x28/+0x24, its bytes at +0x11 / +0x12 from
// slots 8 / 0xC, its word at +0x2C from slot 0x20, the words at +0x30 / +0x34 from slots 0x24 / 0x28; +0x10 is set
// from the first character of the string when there is one. Then the entry for the key 0x08D721D4 in the container is
// taken (0x08B64C80) and its cache at +0x1C / +0x1D drives one of three paths: a filled cache (byte 1) copies the
// 11-byte table 0x08CE0E18 holds into the object's +0x38; any other non-zero state calls the entry's virtual at
// 0x1C with (object, table, table + 0xB, object + 0x38); state 0 first builds the 0..0xFF identity table on the frame,
// hands it to that virtual, marks the state and memcmpares the table with the cache, marking a mismatch as state 2.
void locale_fill(Runtime &rt, AllegrexContext &ctx, u32 key) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x170u);
    const auto sp = [&](u32 offset) { return frame.at(offset); };

    rt.memory().store8(self + 0x43u, 1u);
    const u32 index = call_set(rt, ctx, 0x08B5C2B0u, {key}).v0;
    const u32 table = word(rt, source);
    u32 entry = 0u;
    if (index < word(rt, table + 8u)) entry = word(rt, word(rt, table + 4u) + index * 4u);
    if (entry == 0u) {
        (void)call_set(rt, ctx, 0x08B5A9FCu, {index});
        return;
    }

    // The counted string's release: an "empty" record (0x08D77498) and one whose count the decrement keeps positive
    // are left alone; otherwise 0x08C74884 deletes the record (its second argument is the frame slot, unused).
    const auto release = [&](u32 slot, u32 frame_base) {
        const u32 data = word(rt, slot);
        const u32 record = data - 0xCu;
        if (record == 0x08D77498u) return;
        if (static_cast<s32>(call_set(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu}).v0) > 0) return;
        (void)call_set(rt, ctx, 0x08C74884u, {record, frame_base});
    };
    const auto ask = [&](u32 slot, u32 destination) {
        return virtual_call(rt, ctx, entry, slot, {destination, entry});
    };
    // One counted string: the length at data-0xC goes to `length_field` (before the temporary's release), the bytes
    // into a fresh buffer of that length, and the buffer to `buffer_field` once the second temporary is released.
    const auto import_string = [&](u32 slot, u32 length_field, u32 buffer_field, u32 first, u32 second,
                                   u32 first_frame, u32 second_frame) {
        (void)ask(slot, sp(first));
        put(rt, self + length_field, word(rt, word(rt, sp(first)) - 0xCu));
        release(sp(first), sp(first_frame));
        const u32 buffer = call_set(rt, ctx, 0x08B6461Cu, {word(rt, self + length_field)}).v0;
        (void)ask(slot, sp(second));
        (void)call_set(rt, ctx, 0x08C742D8u, {sp(second), buffer, word(rt, self + length_field), 0u});
        release(sp(second), sp(second_frame));
        put(rt, self + buffer_field, buffer);
    };

    import_string(0x10u, 0xCu, 8u, 0x34u, 0x30u, 8u, 7u);
    if (word(rt, self + 0xCu) != 0u) {
        // With a string present, its first character (a signed byte) decides the flag byte at +0x10.
        (void)ask(0x10u, sp(0x2Cu));
        u32 data = word(rt, sp(0x2Cu));
        if (static_cast<s32>(word(rt, data - 4u)) >= 0) {
            (void)call_set(rt, ctx, 0x08C75524u, {sp(0x2Cu)});
            data = word(rt, sp(0x2Cu));
        }
        const bool positive = static_cast<std::int8_t>(rt.memory().load8(data)) > 0;
        rt.memory().store8(self + 0x10u, positive ? 1u : 0u);
        release(sp(0x2Cu), sp(6u));
    } else {
        rt.memory().store8(self + 0x10u, 0u);
    }

    rt.memory().store8(self + 0x11u, static_cast<std::uint8_t>(virtual_call(rt, ctx, entry, 8u, {entry})));
    rt.memory().store8(self + 0x12u, static_cast<std::uint8_t>(virtual_call(rt, ctx, entry, 0xCu, {entry})));
    put(rt, self + 0x2Cu, virtual_call(rt, ctx, entry, 0x20u, {entry}));
    import_string(0x14u, 0x18u, 0x14u, 0x28u, 0x24u, 5u, 4u);
    import_string(0x18u, 0x20u, 0x1Cu, 0x20u, 0x1Cu, 3u, 2u);
    import_string(0x1Cu, 0x28u, 0x24u, 0x18u, 0x14u, 1u, 0u);
    const u32 upper = virtual_call(rt, ctx, entry, 0x24u, {entry});
    put(rt, sp(0x140u), upper);
    put(rt, self + 0x30u, upper);
    put(rt, sp(0x3Cu), upper);
    const u32 lower = virtual_call(rt, ctx, entry, 0x28u, {entry});
    put(rt, sp(0x140u), lower);
    put(rt, self + 0x34u, lower);
    put(rt, sp(0x38u), lower);

    // The second facet (key 0x08D721D4) and its cache state at +0x1C; the table its global at 0x08CE0E18 points to.
    const u32 global = word(rt, 0x08CE0E18u);
    const u32 cache = call_set(rt, ctx, 0x08B64C80u, {source}).v0;
    const u32 state = static_cast<u32>(static_cast<std::int8_t>(rt.memory().load8(cache + 0x1Cu)));
    if (state == 1u) {
        (void)call_set(rt, ctx, 0x08B79A88u, {self + 0x38u, global, 0xBu});
        return;
    }
    if (state != 0u) {
        (void)virtual_call(rt, ctx, cache, 0x1Cu, {cache, global, global + 0xBu, self + 0x38u});
        return;
    }
    // State 0: the identity table on the frame starts at the cache's word 0 and ends at 0xFF.
    u32 value = word(rt, cache);
    while (value != 0x100u) {
        rt.memory().store8(sp(0x40u) + value, static_cast<std::uint8_t>(value));
        ++value;
    }
    const u32 cached = cache + 0x1Du;
    (void)virtual_call(rt, ctx, cache, 0x1Cu, {cache, sp(0x40u), sp(0x140u), cached});
    rt.memory().store8(cache + 0x1Cu, 1u);
    // 0x08B36170 (the memcmp): the tool arg_reads lists t3, but the callee's first instruction copies t3 to t2 only to
    // compare the two with each other, so no value of t3 reaches its result (the batch-95 case of the workflow).
    if (call_set(rt, ctx, 0x08B36170u, {sp(0x40u), cached, 0x100u}).v0 != 0u) rt.memory().store8(cache + 0x1Cu, 2u);
    (void)virtual_call(rt, ctx, cache, 0x1Cu, {cache, global, global + 0xBu, self + 0x38u});
}

} // namespace


} // namespace new_batch_main_266
} // namespace gt::game

#define MAIN266(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_266::name, gt::ReturnKind::kind)

// ---- from main-session batch 267 (draft d28a28ec7d1010f73aaebd15d4b6520165293707) ----
// Main-session batch 267, drafted from `tools.disasm` (no gate run by the writer: these are unverified drafts).
//
// 0x08B24DF8 builds a code table from an array of code lengths (one byte per position, 0..16): the 17 entries at fp+0
// group the positions by length and `out` receives 4-byte entries {u16 value; u8 extra; u8 bits}. 0x08ACDEF0 opens
// a PSMF movie (a player object, its file and its Sony decoder/ring buffer), 0x0890A188 is the constructor of a
// reference-counted holder around a frame and a stream, and 0x08C6500C renders a table entry (the four code bytes at
// entry+0x30 or +0x34 select appends) into two temporary strings and the output object.
//
// Input shapes for the synthetic generator live in /tmp/claude-1000/shapes_main267.txt (config/synth_shapes.txt is the
// pinned copy a verdict run would use).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_267 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    // The argument registers the original sets before the `jal` (a0-a3, t0-t3 in order) also stay in the context, so a
    // later call that leaves one alone hands the callee the same leftover the original does.
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A `lw v1, 0(object); lw v0, slot(v1); jalr v0` call: v1 holds the vtable and v0 the target, as the original leaves
// them for the callee (a callee that never writes v0 answers its own address).
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_set(rt, ctx, ctx.gpr[2], arguments);
}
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
void func_08B24DF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 data = ctx.gpr[6];
    const s32 count = signed_of(ctx.gpr[7]);
    const u32 max_bits = ctx.gpr[8];
    GuestFrame frame(ctx, 0x170u);
    const u32 fp = frame.at(0u);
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
    // The position records: 4 bytes each, below the 0x170 frame (the original's dynamic alloca).
    put(rt, fp + 0x12Cu, fp - ((static_cast<u32>(count) * 4u + 0x1Eu) & ~15u));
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
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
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
            ctx.gpr[2] = word(rt, fp + 0x11Cu);
            return;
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
        if (signed_of(length_index) < signed_of(parent)) {
            next_count = word(rt, fp + 0x110u);
            base_length = parent;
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
                    ctx.gpr[2] = 0xFFFFFFFFu;
                    return;
                }
                put(rt, fp + 0x114u, parent);
                produced = spread;
                parent = length_index;
                next_index = 0u;
                base_index = old_remaining;
                level_bit = 1u << ((spread - 1u) & 31u);
                count_left = step;
            }
            for (u32 run = 0u; run != runs; ++run, source += 4u, ++position) {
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
            }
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
        ctx.gpr[2] = word(rt, fp + 0x11Cu);
        return;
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
        ctx.gpr[2] = word(rt, fp + 0x11Cu);
        return;
    }
}

// 0x08ACDEF0 (player = a0, path = a1, mode = a2) -> 1 when the PSMF movie was opened (also when its file does not
// open), else the result of 0x08ACDD14(player) after the teardown. Opens player+0x40, reads the 0x800-byte PSMF header
// and hands it to the Sony PSMF decoder stubs; the decoder memory (0x310 / 0x314), the ring buffer (0x240 / 0x244 /
// 0x308 / 0x30C) and the parsed stream table (0x2C8, sizes at 0x320 / 0x324) are set up, then one video stream (type 0,
// at most one) and one audio stream (type 1 or 2, at most one) get their 0x40-byte slot at 0x248 + 0x40 n and their
// record (video at 0x3E4, 0xEC bytes; audio at 0x4CC, 0xF0 bytes). 0x328 / 0x32C = the stream counts, 0x161 / 0x162
// the "opened" flags.

// 0x0890A188 builds a reference-counted holder: a new 0x16C-byte object (vtable 0x08CC5588 at +0, a state object at
// +4 with vtable 0x08BD8780 at +0x30), the frame pointer t1's object at +0x38, t2's refcounted object at +0x3C, a0 at
// +0x40, the four words of a1 (two of them refcounted, at +0x44..0x50), 0x08B93CD8(dest = +0x54, a2, sp) and a3 at
// +0x58; with t0 & 0xFF set, 0x0890AD68(+0x5C, +0x6C, +0x54) fills +0x68. Then it makes a 0x14-byte reference object
// {vtable 0x08CC55C8, 1, 1, holder, frame} and ties it into the frame's smart pointers (0x08BD6600 / 0x08BD8780) before
// releasing the two temporary counts it took.

// 0x08C6500C (a0 unused, a1 = {u32 string; u8 flag}, a2 = the output object, a3 = a separator byte, t0 = a read
// cursor object) -> the string at fp+8 or the table entry, per the flag. Looks the entry for 0x08B5C2B0(0x08D77490) up
// in the table of word(a2+0x6C), creates it (0x44 bytes, vtable 0x08CDBAC8, 0x08C6304C / 0x08B5C2F8) when missing,
// then renders it: the four code bytes at entry+0x30 or entry+0x34 select appends through the table at 0x08CDBCB0, the
// temporary strings at fp+8 / fp+0xC are filled and released, and the result is padded to word(a2+8).

} // namespace
} // namespace new_batch_main_267
} // namespace gt::game

#define NEW267(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_267::name, gt::ReturnKind::kind)
NEW267(0x08B24DF8u, func_08B24DF8, Word);
// ---- from main-session batch 269 (draft 526dd884d71c94c4f9ca8feaf621e343a8dc8087) ----
// New batch, main session 269: three long functions no file defines or registers, written by hand as structured C from
// `tools.disasm`. This is a draft batch, not yet verified by the differential gate: the synthetic gate could not run
// these before (their inputs must be real objects).
//
//   0x0890E900  the three-slice drawing routine of a scene object: three 0xD4-byte slices get their setup calls
//               (0x08AFB4B4), the count pair at source +0x18/+0x1C is halved, quartered and eighthed into the three
//               levels, an sret matrix is copied down from the frame, every slice is drawn twice (the virtual slot 0x3C
//               gets the clip values the frame holds) and the slices are destroyed through their vtables.
//   0x08924DB8  the constructor of a 0x2E8-byte object: the base at 0x08926D60, the fields up to +0x284, then 36
//               sub-object pairs (0x08B62344 allocates, a 0x0891Fxxx / 0x0892xxxx constructor fills) wired into
//               +0x250..+0x280.
//   0x08997034  the pair sequence of a scene object: the mode word at +0x12C picks one of the two section vectors at
//               +0x150; the two branches of the sequence are read forward (a2 byte zero) or backward through
//               vtable slots 0x84 / 0x54 into a temporary vector of float pairs, the tail is filled, the section is
//               rebuilt from groups of three pairs (0x089961E4 per pair, 0x08996CBC / 0x08995CB0 per group) and the
//               accumulator at +0x170 is summed.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace new_batch_main_269 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call the way the compiler issues it: a0-a3 and t0-t3 are set from `arguments`, f12-f19 from `floats`, and
// afterwards v0 / v1 / f0 hold the callee's values (a callee that never writes v0 hands the caller's value on).
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                      std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : floats) {
        if (freg <= 19u) ctx.fpr[freg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_keep(rt, ctx, target, arguments).v0;
}
GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> floats) {
    return call_keep(rt, ctx, target, arguments, floats);
}
// `lw v1, 0(object); lw v0, slot(v1); jalr v0`: at the call v1 holds the table and v0 the target.
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + slot);
    ctx.gpr[3] = table;
    ctx.gpr[2] = target;
    return call_keep(rt, ctx, target, arguments);
}
// `lw v0, 0(object); lw v1, slot(v0); jalr v1`: at the call v0 holds the table and v1 the target.
GuestResult call_virtual_table_in_v0(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot,
                                     std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + slot);
    ctx.gpr[2] = table;
    ctx.gpr[3] = target;
    return call_keep(rt, ctx, target, arguments);
}
// The null check the compiler puts before a guarded dereference: it reports and does not return, so the path keeps the
// null and faults right where the original faults.
void check_pointer(Runtime &rt, AllegrexContext &ctx, u32 pointer) {
    if (pointer == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA42E0u});
}
// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
s32 trunc_w_s(float value) {
    if (!(value >= -2327483648.0f && value < 2327483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}
// `(value + (value >>> 31)) >> 1`: the arithmetic halving the original does with srl/addu/sra.
s32 halve(s32 value) {
    return static_cast<s32>(static_cast<u32>(value) + (static_cast<u32>(value) >> 31u)) >> 1;
}
// `(value < 0 ? value : value + bias) >> shift` (addiu / movz / sra): the rounding toward zero the original uses.
s32 div_rounded(s32 value, s32 bias, unsigned shift) { return (value < 0 ? value : value + bias) >> shift; }

// s0-s7, fp and ra are callee-saved: the body sets them where the asm sets them (a callee may read them) and the
// caller's values come back.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        fp_ = ctx.gpr[30];
        ra_ = ctx.gpr[31];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = fp_;
        ctx_.gpr[31] = ra_;
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8];
    u32 fp_;
    u32 ra_;
};

// f20-f31 are callee-saved too: 0x0890E900 keeps its eight scratch floats there.
class SavedFpr {
public:
    explicit SavedFpr(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 12u; ++i) saved_[i] = ctx.fpr[20u + i];
    }
    ~SavedFpr() {
        for (unsigned i = 0u; i < 12u; ++i) ctx_.fpr[20u + i] = saved_[i];
    }
    SavedFpr(const SavedFpr &) = delete;
    SavedFpr &operator=(const SavedFpr &) = delete;

private:
    AllegrexContext &ctx_;
    float saved_[12];
};

// The graphics library's colour / light table and the view record the drawing routine reads (0x08CDD7F4: a pointer,
// its +4 and +0xC words are copied into the library's input block; +0x08C8A5E4: one float per slice).
constexpr u32 kViewRecord = 0x08CDD7F4u;
constexpr u32 kSliceTable = 0x08C8A5E4u;

// 0x0890E900 (a0 = the block whose floats at +4 / +8 / +0xC are read, a1 = the object the setup and teardown calls
// take): the three-slice drawing routine. The slices live in the frame at +0xF0, +0x1C4 and +0x298 (0xD4 bytes each);
// the halves / quarters / eighths of the count pair are passed to their setup calls; a 0x88-byte matrix the virtual
// slot 0x24 fills is copied to +0x68 and handed to 0x08B52578; each slice is set up (slot 0x18), given the clip values
// 0x0890E7DC draws with, closed (slot 0x3C) and drawn twice per slice (the virtual slot 0x3C and the library calls);
// finally 0x08AF2864 releases the source and every slice is destroyed through its vtable (slot 0). v0 = the last
// destructor's answer.

// The allocator the constructor below fills its sub-objects with.
constexpr u32 kAllocate = 0x08B62344u;
// The shared vtable of the small (8-byte) sub-objects, and the two other small ones.
constexpr u32 kSmallVtable = 0x08CC5E20u;
constexpr u32 kSmallVtable2 = 0x08CC5E40u;
constexpr u32 kSmallVtable3 = 0x08CC5E60u;

// 0x08924DB8 (a0 = the object): the constructor of a 0x2E8-byte scene sub-object. 0x08926D60 builds the base, then the
// vtable (0x08CC5DC8) and every field up to +0x284 are written (the two float defaults 50.0f at +0x218 / +0x238 and
// 33.0f at +0x1F8, the 13 zeroed words +0x250..+0x280), and 36 sub-objects are allocated (0x08B62344) and built by
// their constructors; the ones at +0x250..+0x280 are the 13 wired here. v0 = the last constructor's answer.
void func_08924DB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    const u32 tail = self + 0x200u;
    const u32 second_tail = self + 0x220u;
    const u32 first_quad = self + 0x20Cu;
    const u32 second_quad = self + 0x22Cu;

    (void)call_set(rt, ctx, 0x08926D60u, {self});
    put(rt, self, 0x08CC5DC8u);
    put(rt, self + 0x248u, 0xFFFFFFFFu);
    put(rt, self + 0x244u, 0u);
    rt.memory().store8(self + 0x24Cu, 0u);
    rt.memory().store8(self + 0x24Du, 0u);
    rt.memory().store8(self + 0x24Eu, 0u);
    rt.memory().store8(self + 0x24Fu, 0u);
    put(rt, self + 0x1FCu, 0u);
    put(rt, tail, 0u);
    put(rt, tail + 4u, 0u);
    put(rt, tail + 8u, 0u);
    put(rt, first_quad, 0u);
    put(rt, first_quad + 4u, 0u);
    put(rt, first_quad + 8u, 0u);
    put_float(rt, tail + 0x18u, 50.0f);
    put(rt, tail + 0x1Cu, 0u);
    put(rt, self + 0x240u, 0u);
    put(rt, second_tail, 0u);
    put(rt, second_tail + 4u, 0u);
    put(rt, second_tail + 8u, 0u);
    put(rt, second_quad, 0u);
    put(rt, second_quad + 4u, 0u);
    put(rt, second_quad + 8u, 0u);
    put_float(rt, second_tail + 0x18u, 50.0f);
    put(rt, second_tail + 0x1Cu, 0u);
    put_float(rt, self + 0x1F8u, 33.0f);
    for (u32 i = 0u; i < 13u; ++i) put(rt, self + 0x250u + 4u * i, 0u);
    put(rt, self + 0x284u, 0u);

    // The sub-object sequence, in the constructor's order. The original keeps three scratch pointers: s0 = the object
    // just allocated (`built`), s1 = the one the next step takes (`holder`), s2 = the holder the +0x25C pair keeps
    // (`pair`). Each small object gets its vtable word and a zero at +4 straight after its allocation.
    u32 built = 0u;
    u32 holder = 0u;
    u32 pair = 0u;

    // +0x250: 0x0891FC34 pair (1) under a 0x08922B98 / 0x08924B30 / 0x08920E78 / 0x0891FC94 chain.
    built = call_set(rt, ctx, kAllocate, {8u});
    put(rt, built, kSmallVtable);
    put(rt, built + 4u, 0u);
    holder = call_set(rt, ctx, kAllocate, {0x14u});
    (void)call_set(rt, ctx, 0x0891FC34u, {holder, built, tail, self, 1u});
    built = call_set(rt, ctx, kAllocate, {0x38u});
    (void)call_set(rt, ctx, 0x08922B98u, {built, holder, self});
    holder = call_set(rt, ctx, kAllocate, {0x2E8u});
    (void)call_set(rt, ctx, 0x08924B30u, {holder, built, self, 0u});
    built = call_set(rt, ctx, kAllocate, {0x1D4u});
    (void)call_set(rt, ctx, 0x08920E78u, {built, holder, self, 0u});
    holder = call_set(rt, ctx, kAllocate, {0x10u});
    (void)call_set(rt, ctx, 0x0891FC94u, {holder, built, self});
    built = call_set(rt, ctx, kAllocate, {0x14u});
    (void)call_set(rt, ctx, 0x08920218u, {built, holder, self});
    put(rt, self + 0x250u, built);

    // +0x254: the same chain with the 0x0891FC34 index 7 and 0x08922CF8 / 0x08924B30 / 0x08920E78 at 1.
    built = call_set(rt, ctx, kAllocate, {8u});
    put(rt, built, kSmallVtable);
    put(rt, built + 4u, 0u);
    holder = call_set(rt, ctx, kAllocate, {0x14u});
    (void)call_set(rt, ctx, 0x0891FC34u, {holder, built, tail, self, 7u});
    built = call_set(rt, ctx, kAllocate, {0xF8u});
    (void)call_set(rt, ctx, 0x08922CF8u, {built, holder, self});
    holder = call_set(rt, ctx, kAllocate, {0x2E8u});
    (void)call_set(rt, ctx, 0x08924B30u, {holder, built, self, 1u});
    built = call_set(rt, ctx, kAllocate, {0x1D4u});
    (void)call_set(rt, ctx, 0x08920E78u, {built, holder, self, 1u});
    holder = call_set(rt, ctx, kAllocate, {0x10u});
    (void)call_set(rt, ctx, 0x0891FC94u, {holder, built, self});
    built = call_set(rt, ctx, kAllocate, {0x14u});
    (void)call_set(rt, ctx, 0x08922B04u, {built, holder, self});
    put(rt, self + 0x254u, built);

    // +0x25C: 0x089211D4 against a null first argument, then 0x0891FCD8 over the 0x0891FC34 holder of index 9.
    built = call_set(rt, ctx, kAllocate, {0x30u});
    (void)call_set(rt, ctx, 0x089211D4u, {built, 0u, self});
    holder = call_set(rt, ctx, kAllocate, {0x10u});
    (void)call_set(rt, ctx, 0x0891FC94u, {holder, built, self});
    pair = call_set(rt, ctx, kAllocate, {0x14u});
    (void)call_set(rt, ctx, 0x0891FC34u, {pair, holder, tail, self, 9u});
    built = call_set(rt, ctx, kAllocate, {0x10u});
    (void)call_set(rt, ctx, 0x0891FCD8u, {built, pair, tail, self});
    put(rt, self + 0x25Cu, built);

    // +0x260 and +0x264: two 0x0891FC34 holders of index 0x25.
    built = call_set(rt, ctx, kAllocate, {8u});
    put(rt, built, kSmallVtable);
    put(rt, built + 4u, 0u);
    holder = call_set(rt, ctx, kAllocate, {0x10u});
    (void)call_set(rt, ctx, 0x0891FC94u, {holder, built, self});
    built = call_set(rt, ctx, kAllocate, {0x14u});
    (void)call_set(rt, ctx, 0x0891FC34u, {built, holder, tail, self, 0x25u});
    put(rt, self + 0x260u, built);

    built = call_set(rt, ctx, kAllocate, {8u});
    put(rt, built, kSmallVtable);
    put(rt, built + 4u, 0u);
    holder = call_set(rt, ctx, kAllocate, {0x10u});
    (void)call_set(rt, ctx, 0x0891FC94u, {holder, built, self});
    built = call_set(rt, ctx, kAllocate, {0x14u});
    (void)call_set(rt, ctx, 0x0891FC34u, {built, holder, tail, self, 0x25u});
    put(rt, self + 0x264u, built);

    // +0x268: the 0x0891FC34 holder of index 0x25 and its 0x08920218 wrapper.
    built = call_set(rt, ctx, kAllocate, {8u});
    put(rt, built, kSmallVtable);
    put(rt, built + 4u, 0u);
    holder = call_set(rt, ctx, kAllocate, {0x10u});
    (void)call_set(rt, ctx, 0x0891FC94u, {holder, built, self});
    pair = call_set(rt, ctx, kAllocate, {0x14u});
    (void)call_set(rt, ctx, 0x0891FC34u, {pair, holder, tail, self, 0x25u});
    built = call_set(rt, ctx, kAllocate, {0x14u});
    (void)call_set(rt, ctx, 0x08920218u, {built, pair, self});
    put(rt, self + 0x268u, built);

    // +0x26C: the 0x0891FC34 holder of index 0x27; its 0x2E8 body is the one at +0x258.
    built = call_set(rt, ctx, kAllocate, {8u});
    put(rt, built, kSmallVtable);
    put(rt, built + 4u, 0u);
    holder = call_set(rt, ctx, kAllocate, {0x14u});
    (void)call_set(rt, ctx, 0x0891FC34u, {holder, built, tail, self, 0x27u});
    put(rt, self + 0x26Cu, holder);

    built = call_set(rt, ctx, kAllocate, {8u});
    put(rt, built, kSmallVtable);
    put(rt, built + 4u, 0u);
    holder = call_set(rt, ctx, kAllocate, {0x14u});
    (void)call_set(rt, ctx, 0x0891FC34u, {holder, built, tail, self, 7u});
    built = call_set(rt, ctx, kAllocate, {0x2E8u});
    (void)call_set(rt, ctx, 0x08924B30u, {built, holder, self, 2u});
    put(rt, self + 0x258u, built);

    // +0x278: the 0x0891FD28 pair under a 0x0891FC34 holder of index 0x27 against the second tail.
    built = call_set(rt, ctx, kAllocate, {8u});
    put(rt, built, kSmallVtable);
    put(rt, built + 4u, 0u);
    holder = call_set(rt, ctx, kAllocate, {0xCu});
    (void)call_set(rt, ctx, 0x0891FD28u, {holder, built, self});
    built = call_set(rt, ctx, kAllocate, {0x14u});
    (void)call_set(rt, ctx, 0x0891FC34u, {built, holder, second_tail, self, 0x27u});
    put(rt, self + 0x278u, built);

    // +0x270: 0x08CC5E40 object under 0x0891FC94, then the 0x08925FE4 object with vtable 0x08CC5E60.
    built = call_set(rt, ctx, kAllocate, {8u});
    put(rt, built, kSmallVtable2);
    put(rt, built + 4u, 0u);
    holder = call_set(rt, ctx, kAllocate, {0x10u});
    (void)call_set(rt, ctx, 0x0891FC94u, {holder, built, self});
    built = call_set(rt, ctx, kAllocate, {8u});
    (void)call_set(rt, ctx, 0x08925FE4u, {built, holder});
    put(rt, built, kSmallVtable3);
    put(rt, self + 0x270u, built);

    // +0x280 / 0x274 / 0x27C: the 0x089214F0 holder (0) over the 0x2E8 body of index 2, then two more holders (0, 1).
    built = call_set(rt, ctx, kAllocate, {8u});
    put(rt, built, kSmallVtable);
    put(rt, built + 4u, 0u);
    holder = call_set(rt, ctx, kAllocate, {0x38u});
    (void)call_set(rt, ctx, 0x089214F0u, {holder, built, self, 0u});
    built = call_set(rt, ctx, kAllocate, {0x2E8u});
    (void)call_set(rt, ctx, 0x08924B30u, {built, holder, self, 2u});
    put(rt, self + 0x280u, built);

    built = call_set(rt, ctx, kAllocate, {8u});
    put(rt, built, kSmallVtable);
    put(rt, built + 4u, 0u);
    holder = call_set(rt, ctx, kAllocate, {0x38u});
    (void)call_set(rt, ctx, 0x089214F0u, {holder, built, self, 0u});
    put(rt, self + 0x274u, holder);

    built = call_set(rt, ctx, kAllocate, {8u});
    put(rt, built, kSmallVtable);
    put(rt, built + 4u, 0u);
    holder = call_set(rt, ctx, kAllocate, {0x38u});
    (void)call_set(rt, ctx, 0x089214F0u, {holder, built, self, 1u});
    put(rt, self + 0x27Cu, holder);
}

// 0x08997034 (a0 = the scene object, a1 = a pointer to the sequence object, a2 = the direction byte): reads the pair
// sequence behind *(a1) into a temporary vector of float pairs and rebuilds the section the mode word at +0x12C picks.
// *(a1) is asked for its length (vtable slot 0x7C); the direction byte 0 reads the pairs forward, anything else
// backward; the remaining pairs repeat the last (forward) or the first (backward) pair; the section vector at
// +0x150 + 12 * ((+0x12C ^ 4) >> 2 & 1) is grown to length / 9 groups of 36 bytes, every group takes four pairs
// (0x089961E4), is closed (0x08996CBC) and its measured value (0x08995CB0) is summed into the float at
// +0x170 + 4 * the same bit. An empty sequence only clears the section. v0 = 0x08996200's answer.

} // namespace
} // namespace new_batch_main_269
} // namespace gt::game

#define NEW269(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_269::name, gt::ReturnKind::kind)
NEW269(0x08924DB8u, func_08924DB8, Word);

// ---- from main-session batch 270 (draft c74f6da2f2bf3154f5903820b71d8b9bf6301b5a) ----
// Main-session batch 270: three long functions (415 / 415 / 416 instructions) that earlier batches left alone because the
// gate could not run them on usable inputs; their input shapes are in the batch's shape file so the synthetic generator can.
// Written from `tools.disasm` one function at a time, structured C: named locals, `G[n]` only where a helper hands the
// argument registers to a callee, v0 (and v1 / f0 where the asm leaves them) as the original leaves it on every exit.
// The `ll`/`sc` reference-count steps are single-threaded here (the host never preempts inside one case), so a count is a
// plain read-modify-write that leaves the same registers the original's loop leaves (a0 = the old count, v1 = the address,
// v0 = 1, the successful `sc`). All three spill their callee-saved registers into the frame and reload them from it (the
// `tools.sp_loads` lines of this file): they are C++ locals here, except 0x08BD4A8C's sp+4 / sp+0xC, which are guest memory
// a callee writes (`word(rt, frame.at(..))`).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_270 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A direct `jal`: v0 / v1 / f0 of the callee stay in the context, as the instruction after the delay slot sees them.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
// A `lw v1, 0(object); lw v0, offset(v1); jalr v0` call: v0 starts as the target, which an empty virtual returns.
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments = {}) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + offset);
    ctx.gpr[3] = table;
    ctx.gpr[2] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// One `ll/sc` count down of the word at `address`: true when the old value was 1 (the count reached zero). Leaves
// a0 = the old value, v1 = the address and v0 = 1, like the loop's last pass.
bool count_down(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    ctx.gpr[4] = old;
    ctx.gpr[3] = address;
    ctx.gpr[2] = 1u;
    return old == 1u;
}
// The same as a count up; a0 is not written (every increment loop here takes its `ll` into v0).
u32 count_up(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old + 1u);
    ctx.gpr[3] = address;
    ctx.gpr[2] = 1u;
    return old;
}
// The shared-object release the destructors repeat: the use count (+4) goes down and, when that was the last use, the
// virtual slot 8 runs; then the weak count (+8) goes down and, when that was the last one, slot 0xC runs (a0 = object).
void release_shared(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) return;
    if (!count_down(rt, ctx, object + 4u)) return;
    (void)call_virtual(rt, ctx, object, 8u, {object});
    if (!count_down(rt, ctx, object + 8u)) return;
    (void)call_virtual(rt, ctx, object, 0xCu, {object});
}

// 0x08913570 (a0 = object): the object's destructor. 0x0891352C runs first (the sub-object vtables and the base tear-down),
// then the four shared-object members at +0x34, +0x2C, +0x1C and +0xC of every 0x40-byte element from +0x8C0 down to
// +0x800 (the loop stops when its cursor reaches object + 0x800; a null element pointer skips that member), then the
// members at +0x110, +0x108, +0x100, +0xF8 and +0xF0 of the object, then the two descending 8-byte ranges +0xEC..+0xE4 and
// +0xE4..+0xDC (each entry's +4), then +0xD8, then the four sub-objects at +0xB0, +0x8C, +0x68 and +0x44 through
// 0x08AB9194, then +0x40 and +0x38; it ends with the tail call 0x08B28DC4(object) after the frame is gone (a0 = object).
// The first `beql` skips the element loop entirely when object + 0x800 is zero, which is the compiler's guard on the
// element range's end pointer and is kept as the asm has it.

// 0x08BD4A8C (a0 = object): one step of a task object. A scoped reference to the object's member at +0x20 / +0x24 is built
// in the frame (0x08BD3C3C), the object's virtual slot 0xC runs with (object, 0) (a `jalr $v1`, so an empty override answers
// the vtable), and the word at +4 picks the step: 0 (start: 0x08AC04B4(object, 0, object + 0x3C, 1, 0), the state becomes
// 0xFA, slot 0xC(object, &reference), then the virtual slot 8 of the word at +8), 0xFA (the worker path: the holder at +8's
// member at +0xA8 is looked at, a copy of the record member at +0xB8 goes to +0x7C, then under the lock at +0x6C of the
// object 0x089624EC(word(+0x38) + 4) answers a record whose members at +0 and +4 are copied (0x08B2CB18, 0x80 bytes) into
// the object's +8, a 0x18-byte holder {0x08CC2F90, 1, 1, the copy's answer, the record's +0, the record's +4} is allocated
// (0x08B62344), and the new reference is put at +0x84 after releasing the old one; 0x08B8E380(&holder, value, value) runs
// and stores the holder at +0x80, then the state becomes 0x107 and 0x08AC0448(object, +0x80, +0x7C, &reference) ends the
// step) and 0x107 (0x08AF771C(+0x80, 0), 0x08AF7B0C(+0x80, -1), then word(+0x38)'s +0x13C takes the word at +0x80 and its
// +0x140 takes the shared object at +0x84, releasing the old one). Every arm ends in the epilogue, which releases the
// reference's +4 with the two-count release; the arm that is not one of the three states does nothing else.
void func_08BD4A8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x40u);
    (void)call(rt, ctx, 0x08BD3C3Cu, {frame.at(8u), self});
    {   // the virtual slot 0xC(object, 0) is `jalr $v1`: v0 still holds the vtable, and an empty override answers it
        const u32 table = word(rt, self);
        const u32 slot = word(rt, table + 0xCu);
        ctx.gpr[2] = table;
        ctx.gpr[3] = slot;
        const GuestResult result = call_guest(rt, ctx, slot, {self, 0u}, {});
        ctx.gpr[2] = result.v0;
        ctx.gpr[3] = result.v1;
        ctx.fpr[0] = result.f0;
    }
    const u32 state = word(rt, self + 4u);

    // The tail the 0xFA arm shares: `holder` is the word at sp + 4 (the new 0x18-byte holder, or zero).
    const auto finish = [&](u32 holder) {
        if (holder != 0u) (void)count_up(rt, ctx, holder + 4u);
        const u32 previous = word(rt, self + 0x84u);
        put(rt, self + 0x80u, word(rt, frame.at(0u)));
        if (holder != previous) {
            if (holder != 0u) (void)count_up(rt, ctx, holder + 4u);
            release_shared(rt, ctx, previous);
            put(rt, self + 0x84u, holder);
        }
        release_shared(rt, ctx, holder);
        release_shared(rt, ctx, word(rt, frame.at(4u)));
        put(rt, self + 4u, 0x107u);
        (void)call(rt, ctx, 0x08AC0448u, {self, word(rt, self + 0x80u), word(rt, self + 0x7Cu), frame.at(8u)});
    };

    if (state == 0xFAu) {
        const u32 worker = word(rt, self + 8u);
        if (word(rt, worker + 0xA8u) == 0u) {
            put(rt, self + 0x7Cu, word(rt, worker + 0xA8u + 0x10u));
            const u32 found = call(rt, ctx, 0x089624ECu, {word(rt, self + 0x38u) + 4u});
            const u32 record = word(rt, found);
            u32 copied = word(rt, self + 0x7Cu);
            if (record == 0u) {
                put(rt, frame.at(0u), 0u);
                put(rt, frame.at(4u), 0u);
                finish(0u);
            } else {
                const u32 lock = record + 0x6Cu;
                (void)call(rt, ctx, 0x08B34888u, {lock});
                copied = call(rt, ctx, 0x08B2CB18u, {record + 8u, copied, 0x80u});
                (void)call(rt, ctx, 0x08B34B24u, {lock});
                u32 member = word(rt, word(rt, found) + 4u);
                const u32 inner = word(rt, word(rt, found));
                put(rt, frame.at(0u), copied);
                if (member != 0u) {   // three references to the record's member, then one handed to the holder
                    (void)count_up(rt, ctx, member + 4u);
                    (void)count_up(rt, ctx, member + 4u);
                    (void)count_up(rt, ctx, member + 4u);
                }
                const u32 holder = call(rt, ctx, 0x08B62344u, {0x18u});
                put(rt, holder + 4u, 1u);
                put(rt, holder + 0u, 0x08CC2F90u);
                put(rt, holder + 8u, 1u);
                put(rt, holder + 0xCu, copied);
                put(rt, holder + 0x10u, inner);
                put(rt, holder + 0x14u, member);
                if (member != 0u) (void)count_up(rt, ctx, member + 4u);
                put(rt, frame.at(4u), holder);
                release_shared(rt, ctx, member);
                if (word(rt, frame.at(4u)) == 0u) {   // the allocation failed: the record is looked at again under its lock
                    const u32 record_lock = inner + 0x6Cu;
                    (void)call(rt, ctx, 0x08B34888u, {record_lock});
                    (void)call(rt, ctx, 0x08B2CE7Cu, {inner + 8u, copied});
                    if (call(rt, ctx, 0x08B2D1A8u, {inner + 8u}) == word(rt, inner + 0x68u))
                        (void)call(rt, ctx, 0x08B34CA0u, {record_lock});
                    (void)call(rt, ctx, 0x08B34B24u, {record_lock});
                }
                release_shared(rt, ctx, member);
                (void)call(rt, ctx, 0x08B8E380u, {frame.at(4u), copied, copied});
                release_shared(rt, ctx, member);
                finish(word(rt, frame.at(4u)));
            }
        }
    } else if (state == 0x107u) {
        const u32 worker = word(rt, self + 8u);
        if (word(rt, worker + 0xA8u) == 0u) {
            (void)call(rt, ctx, 0x08AF771Cu, {word(rt, self + 0x80u), 0u});
            (void)call(rt, ctx, 0x08AF7B0Cu, {word(rt, self + 0x80u), 0xFFFFFFFFu});
            const u32 owner = word(rt, self + 0x38u);
            const u32 previous = word(rt, owner + 0x140u);
            put(rt, owner + 0x13Cu, word(rt, self + 0x80u));
            const u32 source = word(rt, self + 0x84u);
            if (source != previous) {
                if (source != 0u) (void)count_up(rt, ctx, source + 4u);
                release_shared(rt, ctx, previous);
                put(rt, owner + 0x140u, source);
            }
        }
    } else if (state == 0u) {
        (void)call(rt, ctx, 0x08AC04B4u, {self, 0u, self + 0x3Cu, 1u, 0u});
        put(rt, self + 4u, 0xFAu);
        const u32 table = word(rt, self);
        const u32 slot = word(rt, table + 0xCu);
        ctx.gpr[3] = table;   // `lw v0, 0xC(v1); jalr v0`: v0 starts as the target, v1 as the vtable
        ctx.gpr[2] = slot;
        const GuestResult result = call_guest(rt, ctx, slot, {self, frame.at(8u)}, {});
        ctx.gpr[2] = result.v0;
        ctx.gpr[3] = result.v1;
        ctx.fpr[0] = result.f0;
        const u32 worker = word(rt, self + 8u);
        (void)call_virtual(rt, ctx, worker, 8u, {worker});
    }
    release_shared(rt, ctx, word(rt, frame.at(0xCu)));
}

// `wsbw` / `wsbh`: the bytes of the word reversed / the bytes of each halfword swapped. These records are big-endian.
u32 swapped(u32 value) { return __builtin_bswap32(value); }
u32 swapped_halves(u32 value) { return ((value & 0x00FF00FFu) << 8) | ((value >> 8) & 0x00FF00FFu); }

// 0x0888F558 (a0 = a parameter record {+0: the output block, +4: a word compared against +0x1C}, a1 = the object the
// lookups are made on, a2..t3 = further frame values, and a ninth argument on the stack: a byte). It writes a graphics
// block into a0's +0: the 0xFC-byte header (the "PRLY" tag and the two version words, the lookups' answers byte-reversed,
// a 0x40-byte copy of the table the constant getter 0x08936410 answers, four 0xFFFF halfwords and the 0x78-byte zero block
// at +0x100), then one
// 0x20-byte element per index in the range t3 (four when t3 is negative) with the three lookups' addresses relative to
// the block, each element carrying up to two 0x10-byte entries made by 0x088984CC / 0x088975D0 / the object's virtual slot
// 0x6C, then `t2` elements of 0x20 bytes and two of 0x10 bytes. v0 is the byte-reversed address the last of those two
// elements took, which is the last thing the original leaves in v0.

} // namespace
} // namespace new_batch_main_270
} // namespace gt::game

#define NEW270(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_270::name, gt::ReturnKind::kind)
NEW270(0x08BD4A8Cu, func_08BD4A8C, Word);

// ---- from main-session batch 271 (draft 2e08b30419a4d45440c887f75acb748a6709ff63) ----
// New batch 271 (main session): three functions the recompiler emits and no src/ file registered, written by hand
// from `tools/disasm` as structured C. Draft batch — not verified by the differential gate, which could not reach
// them with useful inputs (they all start by following a pointer to a game object and dispatching through its
// vtable, so the synthetic cases need the shapes in /tmp/claude-1000/shapes_main271.txt to stand a chance).
//
// The caller-saved argument registers are set like the original sets them before each `jal`; guest memory goes
// through the batch helpers (word/put/float_at/put_float), and v0 holds the last call's result on every exit, as
// the asm leaves it.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_271 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// Leave v0/v1/f0 as the callee left them: the next instruction sees them, and a callee that never writes v0 hands
// the caller's previous v0 on.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// A guest call whose argument registers are set as the original sets them (a0-a3, t0-t3 in order); v0 is the result.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments)
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    return call_keep(rt, ctx, target, arguments).v0;
}
// `lw v1, 0(object); lw v0, slot(v1); jalr v0`: both registers are left as the original leaves them.
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_keep(rt, ctx, ctx.gpr[2], arguments);
}
// A guest call with float arguments (f12-f15) and a float result kept in f0.
GuestResult call_keepf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                       std::initializer_list<float> float_arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The same virtual dispatch with float arguments.
GuestResult call_virtual_f(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments,
                           std::initializer_list<float> float_arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_keepf(rt, ctx, ctx.gpr[2], arguments, float_arguments);
}
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
s32 signed_of(u32 value) { return static_cast<s32>(value); }
u32 sext16(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(value))); }

// The message the null checks pass to 0x08A5BB7C (an empty function in this build: the check only survives as the
// argument load).
constexpr u32 kNullMessage = 0x08CA74F8u;

// The +0x54 float of child `index` (built through the vtable's +0x84 into the frame slot at `slot_offset`): the
// float is stored at `destination` before the child is released (the asm's store sits in the release call's delay
// slot, so it lands before the call). v0 is the release's result.
void child_float(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 owner, u32 slot_offset, u32 index,
                 u32 destination) {
    const u32 slot = frame.at(slot_offset);
    call_virtual(rt, ctx, owner, 0x84u, {slot, owner, index});
    const u32 child = word(rt, slot);
    if (child == 0u) call(rt, ctx, 0x08A5BB7Cu, {kNullMessage});
    const GuestResult value = call_virtual(rt, ctx, child, 0x54u, {child});
    put_float(rt, frame.at(destination), value.f0);
    call(rt, ctx, 0x08A5B9ECu, {slot});
}

// std::vector<16-byte element>::resize `count` through the two guest helpers the original calls: the tail past
// `count` is erased when the vector is longer (0x08C06570(vector, first, last)), otherwise `count - size` copies of
// the 16 bytes at `fill` are inserted at the end (0x08C0729C(vector, position, n, value)).
void vector_resize(Runtime &rt, AllegrexContext &ctx, u32 vector, u32 count, u32 fill) {
    const u32 begin = word(rt, vector + 0xCu);
    const u32 end = word(rt, vector + 0x10u);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 4);
    if (count < size) call(rt, ctx, 0x08C06570u, {vector, begin + (count << 4), end});
    else call(rt, ctx, 0x08C0729Cu, {vector, end, count - size, fill});
}
// The same three-field teardown as the vector's destructor: read the fields, zero them, then hand the old storage
// back (the element loop 0x08C06684 — empty for this trivial type — and the heap free 0x08B35254).
void vector_destroy(Runtime &rt, AllegrexContext &ctx, u32 vector) {
    const u32 begin = word(rt, vector + 0xCu);
    const u32 end = word(rt, vector + 0x10u);
    put(rt, vector + 0xCu, 0u);
    put(rt, vector + 0x10u, 0u);
    put(rt, vector + 0x14u, 0u);
    ctx.gpr[2] = vector;  // the asm's v0 is still the vector at this call
    call(rt, ctx, 0x08C06684u, {begin, end});
    if (begin != 0u) call(rt, ctx, 0x08B35254u, {begin});
}

// 0x089DCE68 (a0 = sequence object, a1 = pointer to its current holder): the object owns two vectors of 16-byte
// values at +0x110 and +0x11C; bit 9 of (a0+0x140 ^ 0x200) selects one. The holder object's vtable +0x7C gives the
// element count, its vtable +0x78 (of element 0) decides how the values are built:
//  - count 0: the vector is destroyed;
//  - +0x78 count 0: one element, holding the +0x54 float of up to four children (vtable +0x84), the rest 1.0f;
//  - otherwise: `count` elements, each holding three (child kind 3) or four (kind 4) +0x54 floats of its children,
//    the missing one 1.0f. A kind that is neither leaves the value as it was (1.0f from the fill on the first pass).

// ---- 0x08AED0AC: the ATRAC3+ decode loop of a sound channel ----

// The Sony stubs this loop calls (the library and NID are from recomp/generated/generated_registry.cpp, the
// semantics from host/gt_kernel.cpp's HLE):
constexpr u32 kWaitSema = 0x08C7AA20u;        // ThreadManForUser 0x4E3A1105 sceKernelWaitSema(sema, count, timeout)
constexpr u32 kSignalSema = 0x08C7AA08u;      // ThreadManForUser 0x3F53E640 sceKernelSignalSema(sema, count)
constexpr u32 kDelayThread = 0x08C7A988u;     // ThreadManForUser 0xCEADEB47 sceKernelDelayThread(us)
constexpr u32 kCacheMaintenance = 0x08C7AAE0u;  // UtilsForUser 0xB435DEC5 (the HLE ignores its arguments)
constexpr u32 kUnimplemented = 0x08C7AA28u;   // ThreadManForUser 0x52089CA1
constexpr u32 kAtracSetData = 0x08C7AB18u;    // sceAtracSetData(id, buffer, size)
constexpr u32 kAtracNextSample = 0x08C7AB28u; // sceAtracGetNextSample(id, &samples)
constexpr u32 kAtracStreamInfo = 0x08C7AB30u; // sceAtracGetStreamDataInfo(id, &write, &writable, &offset)
constexpr u32 kAtracSoundSample = 0x08C7AB40u;  // sceAtracGetSoundSample(id, out, &samples, &finished, &remain)
constexpr u32 kAtracAddStream = 0x08C7AB58u;  // sceAtracAddStreamData(id, bytes)
constexpr u32 kAtracSetLoop = 0x08C7AB60u;    // sceAtracSetLoopNumIterations(id, loops)
constexpr u32 kAtracRemainFrame = 0x08C7AB68u;  // sceAtracGetRemainFrame(id, &frames)
// The two globals the loop reads: bit 0 gates the per-failure report, bit 2 the closing one; 0x08CDFB40 is the
// handle that report gets in a0.
constexpr u32 kReportFlags = 0x08CDFB3Cu;
constexpr u32 kReportHandle = 0x08CDFB40u;
constexpr u32 kReportLog = 0x08D41F40u;
// The file/line/message literals 0x08AD83B8 takes after the handle.
constexpr u32 kReportFile = 0x08C91F50u;

u32 min_signed(u32 left, u32 right) { return signed_of(left) < signed_of(right) ? left : right; }

// The channel record's decoder handle: `lb`/`lbu`+`seb` of the +0x34 byte, which 08AEC6F8 and 08AEC800 rewrite, so
// every import call re-reads it as the original does.
u32 atrac_id(Runtime &rt, u32 record) {
    return static_cast<u32>(static_cast<std::int8_t>(rt.memory().load8(record + 0x34u)));
}

// 08AED420/08AED438: a failure tail of the state machine — with bit 0 of the global flag word set the file, line and
// message go to 0x08AD83B8 with the global handle; either way the record's +0x3C byte is set, which ends the pass in
// the 10 ms sleep.
void report_failure(Runtime &rt, AllegrexContext &ctx, u32 record, u32 line, u32 message) {
    if ((word(rt, kReportFlags) & 1u) != 0u)
        call(rt, ctx, 0x08AD83B8u, {word(rt, kReportHandle), kReportFile, line, message});
    put_byte(rt, record + 0x3Cu, 1u);
}
// 08AED18C: sleep 10 ms between probes of the channel's worker until it answers non-zero; true when the record's
// +0x3A byte sent the state machine back to its dispatch instead.
bool wait_for_worker(Runtime &rt, AllegrexContext &ctx, u32 record) {
    for (;;) {
        if (call(rt, ctx, 0x08ADB138u, {word(rt, record + 0x208Cu)}) != 0u) return false;
        if (rt.memory().load8(record + 0x3Au) != 0u) return true;
        call(rt, ctx, kDelayThread, {10000u});
    }
}
// 08AED1E8/08AED240: sleep 10 ms between probes of the ring writer until it answers zero; true on the +0x3A restart.
bool wait_for_writer(Runtime &rt, AllegrexContext &ctx, u32 record) {
    for (;;) {
        if (call(rt, ctx, 0x08AEEFD4u, {word(rt, record + 4u), 0u}) == 0u) return false;
        if (rt.memory().load8(record + 0x3Au) != 0u) return true;
        call(rt, ctx, kDelayThread, {10000u});
    }
}

// 0x08AED0AC (a0 unused, a1 = pointer to the channel record): the decode pass of one ATRAC3+ channel. Under the
// channel's semaphore (+0x18) it checks the record is still open (+0x10), and while it is: closes the channel down
// when +0x3A says so, otherwise (when +0x3C and +0x37 are clear) it makes sure the ATRAC decoder exists (+0x34,
// through 0x08AEC6F8 / 0x08ADB138), writes the pending frame into the ring (+0x2C frames of shape 0 through
// 0x08AEEE1C, or of shape 2 through 0x08AEEEB8, or a raw copy through 0x08B79A88), feeds the stream with
// sceAtracSetData / sceAtracSetLoopNumIterations, then decodes one frame: sceAtracGetNextSample, the +0x3D variant
// asking sceAtracGetRemainFrame first, a completed frame (0x08AECECC into the 0x2000-byte buffer at sp+0x40) going
// to sceAtracGetSoundSample and, when the stream says it finished, to 0x08AEC800 / 0x08AEEEF4 / 0x08AEEE50. Feeds
// through sceAtracAddStreamData either the buffered bytes (+0x60A0, shape 1) or the raw stream (shape 0). A failed
// import reports through 0x08AD83B8 and sets +0x3C. Every pass ends in a 10 ms sleep or straight back to the
// semaphore, and the loop ends with the channel closed. v0 = 0, or whatever the closing report returned.

// ---- 0x08B00770: the contact pass of one body against the world's collision shapes ----

// NOTE: an earlier draft of this same address lives in src/game/unsorted/hot_batch_131.cpp (written before the
// synthetic shapes existed, registration commented out: "compared 0 in the fast gate"). This is the batch's version;
// only one of the two may ever be registered (the harness refuses two registrations of one address).
//
// 0x08B00770 (a0 = body, a1 = world, a2 = context, a3 = byte `all`) -> 1 when a contact was made:
//  - the body's flags (+0xE2 bit 0x2000) gate the whole pass; the shape vector is world+0x38 (pointers, count from
//    its end-begin) and the first index is 1 when flags bit 0 or 0x200 is set;
//  - `all` clear means every shape with group -1, else the group at the body's +0xD0 (negative leaves the pass);
//  - each shape asks its vtable slot 0x10 (shape, body+0x20, group; f12 = (body->+0xD8)->+0x20) whether it applies,
//    the answering ones go into a bit mask and get a contact set from 0x08B01804(world, context, -index-1), whose
//    flag bit 0 is cleared before 0x08B01154(set, world);
//  - per part of (body->+0xD8)->+0x7E: 0x08B0066C / 0x08B00764 fill two tables of 16-byte points (sp+0x120,
//    sp+0x200); per shape and point, the shape's slot 0xC(shape, sp+0x60, a, b, group) says whether it hit, and
//    0x08B01D1C (11 arguments, the rest on the stack) builds a contact whose depth (+0x30, negated
//    0x08C46364), midpoint (+0x24/+0x28: the part's +0x68/+0x64 plus the hit, halved) and radius (+0x2C) are
//    written, and the set is marked (+0 bit 0);
//  - the set's existing 0x54-byte contacts (a chain at world->+0x60, linked through the signed half at +0x52) whose
//    part matches and whose point was not hit this time are tested again the same way and refreshed (+0x51 = 1);
//  - last, 0x08B012D8(set, world) for every marked set.

} // namespace
} // namespace new_batch_main_271
} // namespace gt::game

#define MAIN271(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_271::name, gt::ReturnKind::kind)

// ---- from main-session batch 272 (draft 76bc398f6c5560fa69491b74030e9c9efe7db4fe) ----
// New batch main 272: three large functions no gate verified before, written as structured C from `tools.disasm`.
//  0x088C0738 — the start-light / countdown state machine of a driving task.
//  0x088CC114 — a trail/ribbon builder: 34 steps of a 36-entry ring buffer of three vec3s, each step turned into four
//               coloured 16-byte records through 0x088CC058.
//  0x0890171C — the segment-vs-triangle test of a collision cell (the 20-byte-record sibling of 0x08903B30).
// No names: none of them has evidence. Before registering: the four audits (frame_audit, literal_check, sp_loads,
// arg_reads) and the synthetic gate.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_272 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call with a0-a3 / t0-t3 written from the list, as the original sets them before its `jal`; every register the
// callee leaves is copied back, so a caller that reads f0 or v1 sees the callee's answer.
GuestResult call_result(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                        std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    return call_result(rt, ctx, target, arguments).v0;
}

// 0x088C0738 (self, target): the start light of a driving task. state = word(self+0x24) holds the countdown bytes
// (+0x6D the phase, +0x6E the seconds, +0x6F a tick), word(self+8) is the car (its byte +3 selects the mode, four
// wheels' byte at +0x15D + 0x118*i count as raised), self+0x2C is the parameters and self+0x1C the input object whose
// virtual at +0x24 builds the light. `target` points at {x, y} with the "passed" word at +0x18 that gets 1 when the car
// crosses it. The light (-1 none, 1, 2, 6, 8, 9) and a flag go as (handler, flag, self) to 0x088BF978; v0 = -1 when the
// state machine ends without a light.

// 0x0890171C (mesh, out, from, to, cell) -> 1 when the segment from->to crosses a triangle of the collision cell
// word(mesh+0x90) + cell*12 ({count, then a word list at +4}), else 0. Triangles: word(mesh+0x88), 20-byte {vertex
// indices +0/+4/+8, attribute bytes +0xC/+0xD, colors +0xE/+0xF}; vertices: word(mesh+0x80), 16-byte {x, y, z, ...}.
// Same algorithm as 0x08903B30 (hot_batch_122): a triangle counts when the three triple products of the segment with
// its edges seen from `from` are all <= 0 and the plane fraction lies in [0, 1]; the nearest one wins. The record gets
// the point (kept in the triangle's bounding box), the attributes (+0xC & 0x1F, +0xD), the vertices' bytes +0xE (/255)
// and +0xF & 0x7F (/127) interpolated by the three products and clamped to [0, 1], the unit normal +0x1C, the plane
// offset +0x28, the fraction +0x2C, the triangle +0x30 and the cell +0x34.

// 0x088CC114 (self, position): 34 steps of a three-vec3 ring buffer (36 entries of 0x24 bytes at self+0x640, its head
// word(self+0xB50) advancing by the step) turned into four 16-byte records each ({colour, x, y, z} at the buffer that
// 0x08B550E0(0x880) hands out), the colour from 0x088CB53C and the geometry from 0x088CC058. v0 = 0 when the flag byte
// self+0x28 is clear, -1 when the s32 self+0x2C is negative or self+0x30 is -1, else the last draw call's v0.
void func_088CC114(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0x210u);
    const u32 self = ctx.gpr[4];
    // 0x08AF26F0(a1) answers the start point; its three floats go into the first vec4 (w = 1).
    const u32 place = call_result(rt, ctx, 0x08AF26F0u, {ctx.gpr[5]}).v0;
    put_float(rt, frame.at(0x40u), float_at(rt, place));
    put_float(rt, frame.at(0x44u), float_at(rt, place + 4u));
    put_float(rt, frame.at(0x48u), float_at(rt, place + 8u));
    put_float(rt, frame.at(0x4Cu), 1.0f);
    if (rt.memory().load8(self + 0x28u) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    if (static_cast<s32>(word(rt, self + 0x2Cu)) < 0) {
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    if (word(rt, self + 0x30u) == 0xFFFFFFFFu) {
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    // The graphics library's state, as the original sets it up.
    call_result(rt, ctx, 0x08AFBEF4u, {ctx.gpr[5]});
    call(rt, ctx, 0x08B5711Cu, {0x481u});
    call(rt, ctx, 0x08B54FB8u, {0x64u});
    call(rt, ctx, 0x08B54FB8u, {0x78u});
    call(rt, ctx, 0x08B54FB8u, {0x6Cu});
    call(rt, ctx, 0x08B58874u, {0x70u});
    call(rt, ctx, 0x08B587A8u, {5u});
    call(rt, ctx, 0x08B58A74u, {0u});
    call(rt, ctx, 0x08B58AD0u, {1u, 1u, 1u, 1u});
    call(rt, ctx, 0x08B54FB8u, {0x6Du});
    call(rt, ctx, 0x08B58874u, {0x8002u});
    call(rt, ctx, 0x08B58874u, {0x6Fu});
    call_result(rt, ctx, 0x08B5877Cu, {6u}, {0.0f});
    call(rt, ctx, 0x08B584D0u, {0x400u, 0x302u, 0x303u});
    call_result(rt, ctx, 0x08B57104u, {}, {1.0f, 1.0f, 1.0f, 1.0f});
    const u32 head = self + 0xB50u;
    call_result(rt, ctx, 0x08B570FCu, {}, {0.0f, 0.0f, 0.0f, 0.0f});
    call(rt, ctx, 0x08B54FB8u, {2u});
    const u32 buffer = call(rt, ctx, 0x08B550E0u, {0x880u});
    call(rt, ctx, 0x08B56A00u, {0u});
    const float colour_end = std::bit_cast<float>(0x3E000000u);   // 0.125, f24
    const float colour_mid = std::bit_cast<float>(0x3EBC0000u);   // 0.3671875, f25
    const float colour_high = std::bit_cast<float>(0x3F7F0000u);  // 0.99609375, f26
    const auto copy_vec3 = [&](u32 destination, u32 source) {
        put(rt, destination, word(rt, source));
        put(rt, destination + 4u, word(rt, source + 4u));
        put(rt, destination + 8u, word(rt, source + 8u));
    };
    // The stroke: each step lerps the two entries' colours by their high floats and appends four records.
    u32 written = 0u;  // s6
    for (u32 step = 0u; step < 0x22u; ++step) {
        const u32 base = word(rt, head) + step;
        const u32 index = static_cast<s32>(base) < 0x24 ? base : base - 0x24u;
        const u32 after = index + 1u;
        const u32 next = static_cast<s32>(after) < 0x24 ? after : after - 0x24u;
        const u32 current = self + 0x640u + index * 36u;
        const u32 following = self + 0x640u + next * 36u;
        copy_vec3(frame.at(0x148u), current);
        copy_vec3(frame.at(0x148u) + 0xCu, current + 0xCu);
        const float current_mid = float_at(rt, current + 0x1Cu);  // f21
        put_float(rt, frame.at(0x160u), float_at(rt, current + 0x18u));
        put_float(rt, frame.at(0x164u), current_mid);
        put_float(rt, frame.at(0x168u), float_at(rt, current + 0x20u));
        copy_vec3(frame.at(0x124u), following);
        copy_vec3(frame.at(0x124u) + 0xCu, following + 0xCu);
        const float following_mid = float_at(rt, following + 0x1Cu);  // f22
        put_float(rt, frame.at(0x13Cu), float_at(rt, following + 0x18u));
        put_float(rt, frame.at(0x140u), following_mid);
        put_float(rt, frame.at(0x144u), float_at(rt, following + 0x20u));
        copy_vec3(frame.at(0x100u), current);
        copy_vec3(frame.at(0x100u) + 0xCu, current + 0xCu);
        put_float(rt, frame.at(0x118u), float_at(rt, current + 0x18u));
        put_float(rt, frame.at(0x11Cu), current_mid);
        put_float(rt, frame.at(0x120u), float_at(rt, current + 0x20u));
        const float current_high = float_at(rt, current + 0x20u);  // f20
        // The first colour: (0.125, 0.3671875, 0.99609375) scaled by the entry's high float, added to (1, 0, 0) scaled
        // by one minus its middle float.
        put_float(rt, frame.at(0x30u), 1.0f);
        put_float(rt, frame.at(0x34u), 0.0f);
        put_float(rt, frame.at(0x38u), 0.0f);
        put_float(rt, frame.at(0x3Cu), current_high);
        call_result(rt, ctx, 0x08B4A6A0u, {frame.at(0x30u)}, {1.0f - current_mid});
        put_float(rt, frame.at(0x20u), colour_end);
        put_float(rt, frame.at(0x24u), colour_mid);
        put_float(rt, frame.at(0x28u), colour_high);
        put_float(rt, frame.at(0x2Cu), current_high);
        call_result(rt, ctx, 0x08B4A6A0u, {frame.at(0x20u)}, {current_mid});
        for (u32 part = 0u; part < 4u; ++part) {
            put(rt, frame.at(0x50u) + part * 4u, word(rt, frame.at(0x30u) + part * 4u));
        }
        call(rt, ctx, 0x08B4A890u, {frame.at(0x50u), frame.at(0x50u), frame.at(0x20u)});
        // The second colour, from the following entry.
        put_float(rt, frame.at(0x10u), 1.0f);
        put_float(rt, frame.at(0x14u), 0.0f);
        put_float(rt, frame.at(0x18u), 0.0f);
        put_float(rt, frame.at(0x1Cu), current_high);
        call_result(rt, ctx, 0x08B4A6A0u, {frame.at(0x10u)}, {1.0f - following_mid});
        put_float(rt, frame.at(0x00u), colour_end);
        put_float(rt, frame.at(0x04u), colour_mid);
        put_float(rt, frame.at(0x08u), colour_high);
        put_float(rt, frame.at(0x0Cu), current_high);
        call_result(rt, ctx, 0x08B4A6A0u, {frame.at(0x00u)}, {following_mid});
        for (u32 part = 0u; part < 4u; ++part) {
            put(rt, frame.at(0x60u) + part * 4u, word(rt, frame.at(0x10u) + part * 4u));
        }
        call(rt, ctx, 0x08B4A890u, {frame.at(0x60u), frame.at(0x60u), frame.at(0x00u)});
        // Both colours, with the alpha words the second call reads set first (0x6C before the first call, 0x5C in its
        // delay slot).
        put_float(rt, frame.at(0x6Cu), current_high);
        put_float(rt, frame.at(0x5Cu), current_high);
        const u32 first_colour = call(rt, ctx, 0x088CB53Cu, {frame.at(0x50u)});  // s7
        const u32 second_colour = call(rt, ctx, 0x088CB53Cu, {frame.at(0x60u)});  // s5
        // Three spare cycles before the four picks (the original's own wait loop).
        for (u32 wait = 0u; wait < 3u; ++wait) {
        }
        // The four picks: the current entry's two vec3s and the following entry's two, each widened to a vec4.
        copy_vec3(frame.at(0xDCu), current);
        copy_vec3(frame.at(0xDCu) + 0xCu, current + 0xCu);
        put_float(rt, frame.at(0xF4u), float_at(rt, current + 0x18u));
        put_float(rt, frame.at(0xF8u), current_mid);
        put_float(rt, frame.at(0xFCu), current_high);
        call(rt, ctx, 0x088CB910u, {self, frame.at(0xDCu), frame.at(0x16Cu)});
        copy_vec3(frame.at(0xB8u), current);
        copy_vec3(frame.at(0xB8u) + 0xCu, current + 0xCu);
        put_float(rt, frame.at(0xD0u), float_at(rt, current + 0x18u));
        put_float(rt, frame.at(0xD4u), current_mid);
        put_float(rt, frame.at(0xD8u), current_high);
        call(rt, ctx, 0x088CB910u, {self, frame.at(0xC4u), frame.at(0x17Cu)});
        copy_vec3(frame.at(0x94u), following);
        copy_vec3(frame.at(0x94u) + 0xCu, following + 0xCu);
        put_float(rt, frame.at(0xACu), float_at(rt, following + 0x18u));
        put_float(rt, frame.at(0xB0u), following_mid);
        put_float(rt, frame.at(0xB4u), float_at(rt, following + 0x20u));
        call(rt, ctx, 0x088CB910u, {self, frame.at(0x94u), frame.at(0x18Cu)});
        copy_vec3(frame.at(0x70u), following);
        copy_vec3(frame.at(0x70u) + 0xCu, following + 0xCu);
        put_float(rt, frame.at(0x88u), float_at(rt, following + 0x18u));
        put_float(rt, frame.at(0x8Cu), following_mid);
        put_float(rt, frame.at(0x90u), float_at(rt, following + 0x20u));
        call(rt, ctx, 0x088CB910u, {self, frame.at(0x7Cu), frame.at(0x19Cu)});
        // 0x088CC058 extends each pick along the stroke and 0x08B5A7F0 normalises it; the first two records take the
        // current colour, the last two the following one.
        u32 quad = frame.at(0x16Cu);
        for (u32 part = 0u; part < 4u; ++part, quad += 0x10u) {
            call(rt, ctx, 0x088CC058u, {self, frame.at(0x40u), quad});
            call(rt, ctx, 0x08B5A7F0u, {quad, quad});
            const u32 record = buffer + written * 16u;
            put(rt, record, part < 2u ? first_colour : second_colour);
            put_float(rt, record + 4u, float_at(rt, quad));
            put_float(rt, record + 8u, float_at(rt, quad + 4u));
            put_float(rt, record + 0xCu, float_at(rt, quad + 8u));
            ++written;
        }
    }
    // The draw of the collected records, then the state back.
    call(rt, ctx, 0x08B569A0u, {});
    call(rt, ctx, 0x08B56510u, {});
    call(rt, ctx, 0x08B555F8u, {buffer});
    call(rt, ctx, 0x08B556A0u, {0u, 0u, 0x103u, 0u, 3u, 0u});
    call(rt, ctx, 0x08B55588u, {4u, written});
    call(rt, ctx, 0x08B56940u, {});
    call(rt, ctx, 0x08B54FB8u, {0x8002u});
    call(rt, ctx, 0x08B58A74u, {1u});
    ctx.gpr[2] = call(rt, ctx, 0x08B58874u, {0x6Du});
}

} // namespace
} // namespace new_batch_main_272
} // namespace gt::game

#define MAIN272(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_272::name, gt::ReturnKind::kind)
MAIN272(0x088CC114u, func_088CC114, Word);

