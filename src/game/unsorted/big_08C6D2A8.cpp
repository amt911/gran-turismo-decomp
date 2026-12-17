// New batch (main session 332): one function the recompiler emitted that no src/ file defines or
// registers, written by hand from `tools/disasm` as structured C. Draft batch: the differential gate
// has not run it, so this is unverified; the shapes file for the synthetic cases is
// /tmp/claude-1000/shapes_main332.txt.
//
// 0x08C6D2A8 is libstdc++'s std::num_get<char, istreambuf_iterator<char>>::_M_extract_int<long long>
// (the do_get(long long&) body). Evidence: a0 is a constant naming the numpunct facet's id
// (0x08D77484, the same id the facet accessor at 0x08C5AC7C hands to the locale), a3 is an
// ios_base (its +0x0C flags pick base 8/10/16 from basefield and its +0x6C registry holds the facet
// cache), t0 is the iostate word and t1 the 64-bit destination; a1/a2 are the begin/end
// istreambuf_iterator pairs, and v0/v1 return the updated begin pair.
//
// Reachability: the whole .text holds exactly one call to it (the 20-instruction forwarder
// 0x08C6E03C at 0x08C6E070, itself called by nothing and referenced by no data word), so no game
// route reaches it; it is registered for the synthetic gate, which is the only way dead code can be
// compared. Being statically linked libstdc++, it is not a decompilation target until the game code is.
//
// What it does, from the asm: it skips the class's sign/format characters, accumulates the digits a
// width table holds (`value = value * base + width` in 64-bit, with the overflow flag the original
// keeps), records the size of each digit group in a local std::string, and reports either the integer
// in *t1 (negated for a '-' lead) or iostate bit 4 when the text is not a number, plus iostate bit 2
// when the run consumed characters.
//
// An iterator's streambuf is a guest object: +0x00 its vtable, +0x08 the get pointer, +0x0C its end.
// The compiler inlines "current character" as a bounded byte load and calls the streambuf's +0x24
// method only once the get pointer has reached the end (it refills and answers the character); +0x28
// advances it. A character of 0xFFFFFFFF means end of input.
//
// The locale/numpunct object L (0x68 bytes, built once per ios_base at 0x08C6DC80 from the interned id
// of 0x08D77484 and kept in the ios_base's +0x6C registry, vtable 0x08CDBAD8) holds +0x08 a C string,
// +0x0C its length, +0x10 a flag byte, +0x24 and +0x25 single characters (signs), +0x4A..+0x4D single
// characters and +0x4E the digit table.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08C6D2A8 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using s8 = std::int8_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A call whose second result word is read as well: 0x08B702B4 answers a 64-bit quotient in v0/v1.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result;
}
// A word the original keeps in its frame. A callee may rewrite any frame word the function has not stored since
// the call, so every read is a load, at the point where the asm reads the slot.
struct Slot {
    Runtime &rt;
    u32 address;
    operator u32() const { return word(rt, address); }
    Slot &operator=(u32 value) { put(rt, address, value); return *this; }
    Slot &operator=(const Slot &other) { put(rt, address, static_cast<u32>(other)); return *this; }
    Slot &operator+=(u32 value) { put(rt, address, word(rt, address) + value); return *this; }
    Slot &operator|=(u32 value) { put(rt, address, word(rt, address) | value); return *this; }
};
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }

constexpr u32 kNoChar = 0xFFFFFFFFu;       // "no character read yet", and the end of a cursor
constexpr u32 kEmptyRep = 0x08D77498u;     // the shared empty std::string representation
constexpr u32 kTerminator = 0x08CDBE28u;   // the byte a std::string ends with
constexpr u32 kRegistryKey = 0x08D77484u;  // the interned id of the one facet cache per host
constexpr u32 kLayoutVtable = 0x08CDBAD8u;
constexpr u32 kNewObject = 0x08B62344u;
constexpr u32 kReserveString = 0x08C75840u;
constexpr u32 kReleaseCell = 0x08B60804u;   // __exchange_and_add(int *, int), answers the old value
constexpr u32 kDisposeCell = 0x08C74884u;   // frees a string representation
constexpr u32 kInitLayout = 0x08C661C4u;
constexpr u32 kRegisterLayout = 0x08B5C2F8u;
constexpr u32 kCompareTag = 0x08B60568u;    // a tag string against the local std::string, 0 when equal
constexpr u32 kFindCharacter = 0x08B79998u; // memchr over the digit table
constexpr u32 kDivide = 0x08B702B4u;        // 64-bit division, quotient in v0/v1
constexpr u32 kInternId = 0x08B5C2B0u;      // a 0-based id for a static object

// The inlined "current character" (a bounded load, or the cursor's +0x24 method at the end).
u32 read_current(Runtime &rt, AllegrexContext &ctx, u32 reader) {
    const u32 position = word(rt, reader + 8u);
    if (position < word(rt, reader + 0xCu)) return rt.memory().load8(position);
    // `lw v0, 0x24(vtable); jalr v0`: a method that never writes v0 answers its own address.
    return call_indirect(rt, ctx, word(rt, word(rt, reader) + 0x24u), {reader});
}
// The inlined operator++: step first (the cursor's +0x28 method at the end), then read.
u32 read_next(Runtime &rt, AllegrexContext &ctx, u32 reader) {
    if (word(rt, reader + 8u) < word(rt, reader + 0xCu)) {
        put(rt, reader + 8u, word(rt, reader + 8u) + 1u);
    } else {
        call_indirect(rt, ctx, word(rt, word(rt, reader) + 0x28u), {reader});
    }
    return read_current(rt, ctx, reader);
}
// The pair's current character, read when the pair has not got one yet (a cursor is cleared at the
// end); answers it as a signed byte, as the comparisons in the original do.
s32 ensure_character(Runtime &rt, AllegrexContext &ctx, u32 &reader, u32 &character) {
    if (reader == 0u) return -1;
    if (character == kNoChar) {
        character = read_current(rt, ctx, reader);
        if (character == kNoChar) reader = 0u;
    }
    return static_cast<s8>(character);
}

// The local std::string's push_back as batches 201/202 write it: the object's one word is the data
// pointer, the representation 0xC bytes before it is {length, capacity, reference count}.
bool string_push(Runtime &rt, AllegrexContext &ctx, u32 object, u32 character, u32 terminator_slot, bool a3_set,
                 u32 a3_value) {
    bool called = false;
    const u32 data = word(rt, object);
    const u32 length = word(rt, data - 0xCu);
    const u32 needed = length + 1u;
    if (word(rt, data - 8u) < needed || static_cast<s32>(word(rt, data - 4u)) > 0) {
        // a2 is the string's data pointer (`lw a2, 0x4(sp)`), a3 whatever the original wrote since the last call
        if (a3_set) call(rt, ctx, kReserveString, {object, needed, data, a3_value});
        else call(rt, ctx, kReserveString, {object, needed, data});
        called = true;
    }
    const u32 buffer = word(rt, object);
    // 0x08C6D4C0: the length is read again after the call, from the string as the call left it
    rt.memory().store8(buffer + word(rt, buffer - 0xCu), static_cast<std::uint8_t>(character));
    put(rt, buffer - 4u, 0u);
    put(rt, buffer - 0xCu, needed);
    rt.memory().store8(buffer + needed, rt.memory().load8(terminator_slot != 0u ? terminator_slot : kTerminator));
    return called;
}

// 0x08C6D5F8 / 0x08C6D704 / 0x08C6D888: step the first cursor (the old character answers `staged`
// when the cursor is already spent, the new one otherwise) and make sure the second has a character.
// Whether the two still hold one is read off the cursor's presence: a spent cursor is cleared.
template <class SecondReader, class SecondChar>
void step_cursors(Runtime &rt, AllegrexContext &ctx, u32 &first_reader, u32 &first_char, SecondReader &second_reader,
                  SecondChar &second_char, u32 &staged, bool run = false) {
    staged = first_char;
    if (first_reader != 0u) {
        staged = read_next(rt, ctx, first_reader);
        if (staged == kNoChar) first_reader = 0u;
        if (run) ctx.gpr[6] = 0xFFFFFFFFu;  // 0x08C6D8C0: addiu a2, zero, -1
    }
    first_char = staged;
    if (run) ctx.gpr[7] = second_reader;  // 0x08C6D8CC: lw a3, 0x20(sp)
    if (second_reader != 0u && second_char == kNoChar) {
        second_char = read_current(rt, ctx, second_reader);
        if (run) {
            ctx.gpr[5] = second_char;  // 0x08C6DAEC / 0x08C6DAF0: the character read back, then a2 = -1
            ctx.gpr[6] = 0xFFFFFFFFu;
        }
        if (second_char == kNoChar) second_reader = 0u;
    }
    if (run) ctx.gpr[7] = 0xFFFFFFFFu;  // 0x08C6D8EC
}

// 0x08C6D2A8 (a0 = the num_get facet, a1/a2 = the begin/end iterator pairs, a3 = the ios_base,
// t0 = the iostate word, t1 = the destination): v0/v1 = the updated begin pair.
void func_08C6D2A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 saved_ra = ctx.gpr[31];
    GuestFrame frame(ctx, 0xA0u);
    // The oracle gives every frame word a callee could write a fresh value after each call, so the slots the asm reads
    // back after a call are read back here too (see the notes at each use).
    const auto slot = [&](u32 offset) { return frame.at(offset); };
    const auto spill = [&](u32 offset, u32 value) { put(rt, slot(offset), value); };
    const auto slot_w = [&](u32 offset) { return word(rt, slot(offset)); };
    // Prologue (0x08C6D2A8..0x08C6D2EC): the callee-saved registers, then the iostate pointer and the destination.
    spill(0x94u, saved_ra);
    spill(0x90u, ctx.gpr[30]);
    for (u32 reg = 0; reg < 8u; ++reg) spill(0x70u + 4u * reg, ctx.gpr[16 + reg]);
    spill(0x58u, ctx.gpr[8]);
    spill(0x5Cu, ctx.gpr[9]);

    const u32 host = ctx.gpr[7];
    u32 first_reader = word(rt, ctx.gpr[5]);
    u32 first_char = word(rt, ctx.gpr[5] + 4u);
    const u32 second_given = word(rt, ctx.gpr[6]);
    u32 second_char = word(rt, ctx.gpr[6] + 4u);
    const u32 text = frame.at(4u);  // the local std::string (one word: its data pointer)

    // ---- 0x08C6D2F4: the one facet-cache object of this host, built on first use
    const u32 index = call(rt, ctx, kInternId, {kRegistryKey});
    spill(0x6Cu, 0u);
    spill(0x68u, 0u);
    spill(0x54u, host + 0x6Cu);
    const u32 registry_field = host + 0x6Cu;
    const u32 cell = word(rt, word(rt, registry_field) + 0xCu) + index * 4u;
    u32 layout = word(rt, cell);
    if (layout == 0u) {
        const u32 created = call(rt, ctx, kNewObject, {0x68u});
        put(rt, created, kLayoutVtable);
        put(rt, created + 4u, 0u);
        put(rt, created + 8u, 0u);
        put(rt, created + 0xCu, 0u);
        rt.memory().store8(created + 0x10u, 0u);
        put(rt, created + 0x14u, 0u);
        put(rt, created + 0x18u, 0u);
        put(rt, created + 0x1Cu, 0u);
        put(rt, created + 0x20u, 0u);
        rt.memory().store8(created + 0x24u, 0u);
        rt.memory().store8(created + 0x25u, 0u);
        rt.memory().store8(created + 0x64u, 0u);
        call(rt, ctx, kInitLayout, {created, slot_w(0x54u)});  // a1 is the slot's copy of the registry field address
        call(rt, ctx, kRegisterLayout, {word(rt, slot_w(0x54u)), created, index});
        layout = word(rt, cell);
    }
    const u32 chars = layout + 0x4Au;
    spill(0x50u, chars);

    // ---- 0x08C6D330: the class's flags pick the base (8, 10 or 16)
    const u32 class_flags = word(rt, host + 0xCu) & 0x4Au;
    spill(0x24u, class_flags);
    u32 base = class_flags == 0x40u ? 8u : class_flags == 8u ? 0x10u : 0xAu;

    // ---- 0x08C6D364: each cursor's current character (a pair may already carry one)
    if (first_reader != 0u && first_char == kNoChar) {
        first_char = read_current(rt, ctx, first_reader);
        if (first_char == kNoChar) first_reader = 0u;
    }
    // 0x08C6D380..0x08C6D398 / 0x08C6DC2C: the second cursor lives in the frame slot 0x20, cleared when it has no character.
    Slot second_reader{rt, slot(0x20u)};
    second_reader = 0u;
    if (second_given != 0u) {
        if (second_char == kNoChar) {
            second_reader = second_given;  // 0x08C6D398 (a delay slot: stored before the character is read)
            second_char = read_current(rt, ctx, second_given);
            second_reader = second_given;
            if (second_char == kNoChar) second_reader = 0u;
        } else {
            second_reader = second_given;
        }
    }

    // ---- the state the original keeps in its frame: 0x30/0x34 the value, 0x38 the run needed more
    // room, 0x3C the pending group's length, 0x40 the table length, 0x44 the dispatch flag, 0x48 the
    // first character was the class's marker, 0x4C the scan is spent.
    Slot measure_lo{rt, slot(0x30u)}, measure_hi{rt, slot(0x34u)};
    Slot room{rt, slot(0x38u)};
    Slot length{rt, slot(0x3Cu)};
    Slot count{rt, slot(0x40u)};
    bool count_ready = false;              // 0x40 written before 0x08C6D3D0
    Slot dispatch_flag{rt, slot(0x44u)};
    Slot marker{rt, slot(0x48u)};
    Slot started{rt, slot(0x4Cu)};

    // =========================================================================================
    // 0x08C6D3A4: a character on both cursors (or on neither) leaves nothing to scan; exactly one and
    // the dispatch looks at the first cursor's character.
    // =========================================================================================
    const bool first_has = first_reader != 0u;
    const bool second_has = second_reader != 0u;
    u32 current = 0u;
    bool scanning = false;
    if (first_has == second_has) {
        started = 1u;  // 0x08C6D3B4: nothing to scan
        dispatch_flag = 0u;
        marker = 0u;
    } else {
        // ---- 0x08C6D5B0: the first character against the class's first two characters
        current = ensure_character(rt, ctx, first_reader, first_char);
        marker = rt.memory().load8(slot_w(0x50u)) == static_cast<std::uint8_t>(current) ? 1u : 0u;
        bool advance = false;
        if (marker == 0u && current != signed_byte(rt, slot_w(0x50u) + 1u)) {
            dispatch_flag = 0u;  // 0x08C6DA38 / 0x08C6D68C: not a sign, dispatch it as it is
            scanning = true;
        } else if (rt.memory().load8(layout + 0x10u) != 0u) {
            // 0x08C6DAB8: the marker characters go straight to the dispatch, anything else is skipped
            if (current == signed_byte(rt, layout + 0x25u) || current == signed_byte(rt, layout + 0x24u)) {
                dispatch_flag = 0u;
                scanning = true;
            } else {
                advance = true;
            }
        } else if (current == signed_byte(rt, layout + 0x24u)) {
            dispatch_flag = 0u;
            scanning = true;
        } else {
            advance = true;
        }
        if (advance) {
            // ---- 0x08C6D5F8: advance the first cursor, then look at the two again
            u32 staged = kNoChar;
            step_cursors(rt, ctx, first_reader, first_char, second_reader, second_char, staged);
            if ((first_reader != 0u) == (second_reader != 0u)) {
                dispatch_flag = 0u;
                started = 1u;  // 0x08C6DBB0: both have a character (or neither has)
            } else {
                // 0x08C6D66C: one of the two is spent, dispatch the first cursor's character again
                current = ensure_character(rt, ctx, first_reader, first_char);
                dispatch_flag = 0u;
                scanning = true;
            }
        }
    }

    // =========================================================================================
    // 0x08C6D690 / 0x08C6D694: the dispatch. Each turn either advances the first cursor and dispatches
    // the new character again, or leaves for the count.
    // =========================================================================================
    while (scanning) {
        // 0x08C6D694: the separator characters end the scan with nothing to report
        if (rt.memory().load8(layout + 0x10u) != 0u && current == signed_byte(rt, layout + 0x25u)) {
            started = 0u;
            break;
        }
        if (current == signed_byte(rt, layout + 0x24u)) {
            started = 0u;
            break;
        }
        // 0x08C6D6B8: the class's format characters keep the dispatch going, others leave it
        bool advance = false;
        bool keep_flag = false;
        if (current == signed_byte(rt, slot_w(0x50u) + 4u)) {
            // 0x08C6DBC8
            if (dispatch_flag == 0u || base == 0xAu) {
                dispatch_flag = 1u;
                keep_flag = true;
                advance = true;
            }
        } else if (dispatch_flag == 0u) {
            started = 0u;  // 0x08C6D6C8
            break;
        }
        if (!advance && !keep_flag) {
            // 0x08C6D6D0 / 0x08C6D6E8: the class's own characters
            const bool of_class = current == signed_byte(rt, slot_w(0x50u) + 2u) || current == signed_byte(rt, slot_w(0x50u) + 3u);
            if (!of_class) {
                // 0x08C6DE3C: the character leaves the class
                dispatch_flag = 1u;
                if (slot_w(0x24u) != 0u) {
                    started = 0u;
                    break;
                }
                base = 8u;
                count = 8u;
                count_ready = true;
                started = 0u;
                break;
            }
            if (slot_w(0x24u) != 0u && base != 0x10u) {
                // 0x08C6DD64: the run has a length already, a switch to hexadecimal is too late
                count = base;
                count_ready = true;
                dispatch_flag = 1u;
                started = 0u;
                break;
            }
            base = 0x10u;
            advance = true;
        }
        // ---- 0x08C6D700 / 0x08C6D704: advance the first cursor, then look at the two again
        if (!keep_flag) dispatch_flag = 0u;
        u32 staged = kNoChar;
        step_cursors(rt, ctx, first_reader, first_char, second_reader, second_char, staged);
        if ((first_reader != 0u) == (second_reader != 0u)) {
            started = 1u;  // 0x08C6DA6C: both have a character (or neither has)
            break;
        }
        // 0x08C6D778: one of the two is spent
        current = ensure_character(rt, ctx, first_reader, first_char);
        if (dispatch_flag == 0u) {
            started = 0u;  // 0x08C6DE64: an empty run
            break;
        }
        dispatch_flag = 1u;
    }

    // =========================================================================================
    // 0x08C6D3D0: the table length; 0x08C6D3E4: the local string starts at the shared empty
    // representation and the class's own buffer is reserved up front when it asks for one.
    // =========================================================================================
    if (!count_ready) count = base == 0x10u ? 0x16u : base;
    put(rt, text, kEmptyRep + 0xCu);
    if (rt.memory().load8(layout + 0x10u) != 0u) call(rt, ctx, kReserveString, {text, 0x20u, kEmptyRep + 0xCu, kEmptyRep});  // a2/a3 from 0x08C6D3E8
    // 0x08C6D3FC: the numerator of the budget: 0 when the run started on the class's marker, else -1.
    const u32 numerator_lo = marker != 0u ? 0u : 0xFFFFFFFFu;
    const u32 numerator_hi = marker != 0u ? 0x80000000u : 0x7FFFFFFFu;
    spill(0x18u, numerator_lo);
    spill(0x1Cu, numerator_hi);
    const GuestResult quotient = call_keep(rt, ctx, kDivide, {numerator_lo, numerator_hi, base, 0u});
    const u32 step = base;  // s0, the value's fixed-point step, saved across the divide
    const u32 budget_lo = quotient.v0;
    const u32 budget_hi = quotient.v1;
    spill(0x28u, slot_w(0x50u) + 4u);  // 0x08C6D45C: the width table

    // a3 as the original leaves it since the previous call: the string calls after the run read it, the oracle compares it
    // only when the original wrote it.
    bool a3_set = false;
    u32 a3_value = 0u;
    const auto zero_run = [&]() {
        length = 0u;
        room = 0u;
        measure_lo = 0u;
        measure_hi = 0u;
    };
    if (started != 0u) zero_run();  // 0x08C6D468: the run is empty before it is looked at
    if (started == 0u) {
        // =====================================================================================
        // 0x08C6D814: a run starts. Characters are looked up in the width table, the fixed-point value
        // accumulated in 64 bits; the run ends at the class's "no measure" character, where the table
        // stops holding the character, or once the two cursors no longer hold exactly one character.
        // =====================================================================================
        // 0x08C6D814: the byte a std::string ends with is kept in the frame, the second character too
        rt.memory().store8(slot(0x60u), rt.memory().load8(kTerminator));
        spill(0x10u, second_char);
        room = 0u;
        measure_lo = 0u;
        measure_hi = 0u;
        length = 0u;
        Slot second_char_slot{rt, slot(0x10u)};
        for (;;) {
            if (rt.memory().load8(layout + 0x10u) != 0u && current == signed_byte(rt, layout + 0x25u)) {
                // ---- 0x08C6D934: the group's length is appended to the run
                if (length == 0u) {
                    a3_set = true;  // 0x08C6DEA0: lw a3, 0x58(sp)
                    a3_value = slot_w(0x58u);
                    put(rt, slot_w(0x58u), word(rt, slot_w(0x58u)) | 4u);
                    started = 0u;
                    break;
                }
                if (string_push(rt, ctx, text, length, slot(0x60u), a3_set, a3_value)) a3_set = false;
                length = 0u;
            } else {
                // ---- 0x08C6D848: the character must be in the width table
                if (current == signed_byte(rt, layout + 0x24u)) {
                    started = 0u;
                    break;
                }
                const u32 table = slot_w(0x28u);
                const u32 table_count = count;
                const u32 found = a3_set ? call(rt, ctx, kFindCharacter, {table, static_cast<u32>(current), table_count, a3_value})
                                         : call(rt, ctx, kFindCharacter, {table, static_cast<u32>(current), table_count});
                a3_set = false;
                if (found == 0u) {
                    started = 0u;
                    break;
                }
                // 0x08C6D868: the table's first sixteen entries are six steps wide
                // (`slti` then `movz`: an index of 0x10 or more is the upper-case run, six entries on)
                u32 width = found - slot_w(0x28u);
                if (static_cast<s32>(width) >= 0x10) width -= 6u;
                ctx.gpr[6] = measure_hi;  // 0x08C6D864
                ctx.gpr[5] = width;       // 0x08C6D868 / 0x08C6D87C
                if (budget_hi < measure_hi || (budget_hi == measure_hi && budget_lo < measure_lo)) {
                    room = 1u;  // 0x08C6D884: the value is past the budget, only its digits count
                } else {
                    // ---- 0x08C6D9B0: value = value * step + width. The multiply is the low 64 bits of
                    // the 64x64 product of the value (measure_hi:measure_lo) and the base, whose high
                    // word the original keeps in s1 and zeroes at 0x08C6D430 (the third `madd` adds
                    // measure_lo * 0); the low 64 bits wrap, as unsigned arithmetic does.
                    const std::uint64_t product =
                        ((static_cast<std::uint64_t>(measure_hi) << 32u) | measure_lo) * step;
                    const u32 product_low = static_cast<u32>(product);
                    const u32 product_high = static_cast<u32>(product >> 32u);
                    const u32 limit_lo = slot_w(0x18u) - width;
                    const u32 borrow = slot_w(0x18u) < limit_lo ? 1u : 0u;
                    const u32 sign = static_cast<u32>(static_cast<s32>(width) >> 31);
                    const u32 limit_hi = slot_w(0x1Cu) - sign - borrow;
                    const u32 needed =
                        limit_hi < product_high || (limit_hi == product_high && limit_lo < product_low) ? 1u : 0u;
                    const u32 sum_lo = product_low + width;
                    measure_hi = product_high + sign + (sum_lo < product_low ? 1u : 0u);
                    measure_lo = sum_lo;
                    length += 1u;
                    room |= needed;
                    // what the multiply leaves in the registers the next call reads
                    ctx.gpr[5] = length;
                    ctx.gpr[6] = width;
                    ctx.gpr[7] = sign;
                    ctx.gpr[8] = product_low;
                    ctx.gpr[9] = product_high;
                    ctx.gpr[10] = needed;
                    a3_set = true;
                    a3_value = sign;
                }
            }
            // ---- 0x08C6D888: step the first cursor; the run ends once the two cursors no longer
            // hold exactly one character
            u32 staged = kNoChar;
            step_cursors(rt, ctx, first_reader, first_char, second_reader, second_char_slot, staged, true);
            a3_set = true;  // 0x08C6D8EC: addiu a3, zero, -1
            a3_value = 0xFFFFFFFFu;
            if ((first_reader != 0u) == (second_reader != 0u)) {
                started = 1u;  // 0x08C6DA54
                break;
            }
            // 0x08C6D900: one of the two is spent, go on with the first cursor's character
            current = ensure_character(rt, ctx, first_reader, first_char);
        }
    }

    // =========================================================================================
    // 0x08C6D478: append the pending group's length to the run, then decide what to report
    // =========================================================================================
    const auto flags_ptr = [&]() { return slot_w(0x58u); };  // the iostate word's address, a frame slot
    bool reported = false;
    if (word(rt, word(rt, text) - 0xCu) != 0u) {
        if (string_push(rt, ctx, text, length, 0u, a3_set, a3_value)) a3_set = false;
        // 0x08C6D4EC: the run spells the class's own tag, so there is nothing to measure
        const u32 tag_a = word(rt, layout + 8u);
        const u32 tag_b = word(rt, layout + 0xCu);
        const bool equal = (a3_set ? call(rt, ctx, kCompareTag, {tag_a, tag_b, text, a3_value})
                                   : call(rt, ctx, kCompareTag, {tag_a, tag_b, text})) == 0u;
        a3_set = false;
        if (equal) {
            a3_set = true;  // 0x08C6D504: lw a3, 0x58(sp)
            a3_value = slot_w(0x58u);
            put(rt, flags_ptr(), word(rt, flags_ptr()) | 4u);
            reported = true;
        }
    }
    if (!reported) {
        // ---- 0x08C6D7AC / 0x08C6D7B4
        const u32 flags = word(rt, flags_ptr());
        const bool early = (flags & 4u) != 0u || room != 0u;
        if (!early) {
            a3_set = true;  // 0x08C6D7CC: lw a3, 0x3C(sp)
            a3_value = length;
        }
        if (early) {
            put(rt, flags_ptr(), flags | 4u);  // 0x08C6D524
        } else if (length == 0u && dispatch_flag == 0u && word(rt, word(rt, text) - 0xCu) == 0u) {
            put(rt, flags_ptr(), flags | 4u);  // 0x08C6D528: nothing was read at all
        } else if (marker != 0u) {
            // 0x08C6DB08: the value negated, the marker as the borrow of the low word
            const u32 low = measure_lo;
            const u32 high = measure_hi;
            const u32 negated = 0u - low;
            measure_lo = negated;  // 0x08C6DB1C: the negation goes back to its slots first
            measure_hi = 0u - high - (negated != 0u ? 1u : 0u);
            const u32 out_value = slot_w(0x5Cu);
            put(rt, out_value, measure_lo);
            put(rt, out_value + 4u, measure_hi);
        } else {
            const u32 low = measure_lo;
            const u32 high = measure_hi;
            const u32 out_value = slot_w(0x5Cu);
            put(rt, out_value, low);
            put(rt, out_value + 4u, high);
        }
    }

    // ---- 0x08C6D52C: the run consumed characters, then the local string's release
    if (started != 0u) {
        a3_set = true;  // 0x08C6D538: lw a3, 0x58(sp)
        a3_value = slot_w(0x58u);
        put(rt, flags_ptr(), word(rt, flags_ptr()) | 2u);
    }
    spill(0x8u, first_reader);   // 0x08C6D55C
    spill(0xCu, first_char);     // 0x08C6D554
    {
        const u32 data = word(rt, text);
        if (data - 0xCu != kEmptyRep) {
            std::initializer_list<u32> release_args = {data - 4u, 0xFFFFFFFFu, data};
            const u32 release_result = a3_set ? call(rt, ctx, kReleaseCell, {data - 4u, 0xFFFFFFFFu, data, a3_value})
                                              : call(rt, ctx, kReleaseCell, release_args);
            if (static_cast<s32>(release_result) <= 0) {
                call(rt, ctx, kDisposeCell, {data - 0xCu, frame.at(0u)});
            }
        }
    }
    // 0x08C6D560: the answer goes through the frame, then the epilogue reloads what the prologue saved
    const u32 result_lo = slot_w(0x8u);
    const u32 result_hi = slot_w(0xCu);
    spill(0x68u, result_lo);
    spill(0x6Cu, result_hi);
    ctx.gpr[31] = slot_w(0x94u);
    ctx.gpr[2] = slot_w(0x68u);
    ctx.gpr[3] = slot_w(0x6Cu);
    ctx.gpr[30] = slot_w(0x90u);
    for (u32 reg = 7; reg-- > 0;) ctx.gpr[16 + reg + 0] = slot_w(0x70u + 4u * reg);
    ctx.gpr[23] = slot_w(0x8Cu);
}

} // namespace
} // namespace big_08C6D2A8
} // namespace gt::game

#define BIG_08C6D2A8(address, name, kind) GT_DECOMP(address, gt::game::big_08C6D2A8::name, gt::ReturnKind::kind)
BIG_08C6D2A8(0x08C6D2A8u, func_08C6D2A8, DoubleWord);
