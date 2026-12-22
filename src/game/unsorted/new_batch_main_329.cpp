// New batch (main session 329): one function the recompiler emitted, written by hand from
// `tools/disasm` as structured C. Draft batch: the differential gate has not run it, so this is
// unverified. It is registered because a decompiled caller reaches it (see below).
//
// 0x08C6E08C is libstdc++'s std::num_get<char, std::istreambuf_iterator<char> >::_M_extract_int for
// the 64-bit unsigned integer type (the do_get(unsigned long long&) body) -- the statically linked
// library's integer parser behind `istream >> value`. It is the unsigned twin of 0x08C6D2A8
// (new_batch_main_323.cpp, `long long`): the two bodies are the same instantiation of one template,
// instruction for instruction, except for the three places the signed type needs and this one does
// not -- the `'-'` sign character (`_M_atoms_in[0]`), the negation of an overflowed/negative value,
// and the sign-dependent overflow limit: 0xFFFFFFFFFFFFFFFF here, so both words of the numerator of
// 0x08B702B4 are the -1 immediate and the marker/limit sentinel logic folds away. That comparison is
// how the draft below was written: every block was read against this address's own disassembly.
//
// The wrapper 0x08C6EDBC (func_08C6EDBC, registered in hot_batch_185.cpp) calls it: it copies the
// two caller iterators into its own frame and calls this body, which is what `istream >> bool`
// instantiates (the parsed integer must be 0 or 1 before the bool is stored).
//
// The asm's model (the same one batch 323 documents):
//   a1 and a2 point at two istreambuf_iterator copies {streambuf, cached int_type character}, a3 is
//   the ios_base, t0 the iostate word and t1 the parsed integer's 64-bit output; the advanced
//   first iterator comes back in v0 (its streambuf) and v1 (its cached character).
//   The locale's numpunct cache is resolved through `word(a3 + 0x6C)` (the locale _Impl) and its
//   cache array; the 0x68-byte cache (vtable 0x08CDBAD8) is created by 0x08B62344, filled by
//   0x08C661C4 and installed by 0x08B5C2F8. +0x10 is `_M_use_grouping`, +0x24 `_M_decimal_point`,
//   +0x25 `_M_thousands_sep`, +0x4A `_M_atoms_in` = "-+xX0123456789abcdefABCDEF" (26 characters:
//   +1 '+', +2 'x', +3 'X', +4 '0', so +0x4A + 4 is the digit table and 0x16 its hex length),
//   +8/+0xC the grouping string and its size.
//   `word(a3 + 0xC) & 0x4A` is the basefield (0x40 oct, 8 hex, otherwise dec) and gives the base;
//   0x08B79998 is char_traits::find over the digit table, 0x08B60568 std::__verify_grouping. The
//   local std::string at sp+4 collects one (char)group length per thousands separator; it grows
//   through 0x08C75840 and is released through 0x08B60804 / 0x08C74884.
//   The value is accumulated in a 64-bit "measure": per digit the table position (the digit) is
//   added to measure * base, and the overflow test compares it with 0xFFFFFFFFFFFFFFFF / base (the
//   budget of 0x08B702B4); a run of digits shorter than the stream's grouping fails (iostate 4) at
//   its end. Bit 2 of the iostate is eofbit, bit 4 failbit.
//   An iterator's streambuf is a guest object: +8 the get pointer, +0xC its end, the vtable slots
//   +0x24 (sgetc, refill) and +0x28 (sbumpc, advance) reached only once the pointer is at the end.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_329 {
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
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }

constexpr u32 kNoChar = 0xFFFFFFFFu;        // "no character read yet", and the end of a cursor
constexpr u32 kEmptyRep = 0x08D77498u;      // the shared empty std::string representation
constexpr u32 kTerminator = 0x08CDBE28u;    // the byte a std::string ends with
constexpr u32 kRegistryKey = 0x08D77484u;   // the interned id of the one numpunct cache per locale
constexpr u32 kLayoutVtable = 0x08CDBAD8u;
constexpr u32 kNewObject = 0x08B62344u;
constexpr u32 kReserveString = 0x08C75840u;
constexpr u32 kReleaseCell = 0x08B60804u;   // __exchange_and_add(int *, int), answers the old value
constexpr u32 kDisposeCell = 0x08C74884u;   // frees a string representation
constexpr u32 kInitLayout = 0x08C661C4u;
constexpr u32 kRegisterLayout = 0x08B5C2F8u;
constexpr u32 kCompareTag = 0x08B60568u;    // (grouping, its size, &string): 0 when they differ
constexpr u32 kFindCharacter = 0x08B79998u; // memchr over the digit table
constexpr u32 kDivide = 0x08B702B4u;        // 64-bit division, quotient in v0/v1
constexpr u32 kInternId = 0x08B5C2B0u;      // a 0-based id for a static object

// The inlined "current character": bounded load, or the cursor's +0x24 method at the end.
u32 read_current(Runtime &rt, AllegrexContext &ctx, u32 reader) {
    const u32 position = word(rt, reader + 8u);
    if (position < word(rt, reader + 0xCu)) return rt.memory().load8(position);
    return call_keep(rt, ctx, word(rt, word(rt, reader) + 0x24u), {reader}).v0;
}
// The inlined operator++: step first (the cursor's +0x28 refills at the end), then read.
u32 read_next(Runtime &rt, AllegrexContext &ctx, u32 reader) {
    if (word(rt, reader + 8u) < word(rt, reader + 0xCu)) {
        put(rt, reader + 8u, word(rt, reader + 8u) + 1u);
    } else {
        call_keep(rt, ctx, word(rt, word(rt, reader) + 0x28u), {reader});
    }
    return read_current(rt, ctx, reader);
}
// The pair's current character, read when the pair has not got one (the reader is cleared at the end);
// answers it as a signed byte, as the comparisons in the original do.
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
void string_push(Runtime &rt, AllegrexContext &ctx, u32 object, u32 character) {
    const u32 data = word(rt, object);
    const u32 length = word(rt, data - 0xCu);
    const u32 needed = length + 1u;
    if (word(rt, data - 8u) < needed || static_cast<s32>(word(rt, data - 4u)) > 0) {
        call(rt, ctx, kReserveString, {object, needed});
    }
    const u32 buffer = word(rt, object);
    rt.memory().store8(buffer + length, static_cast<std::uint8_t>(character));
    put(rt, buffer - 4u, 0u);
    put(rt, buffer - 0xCu, needed);
    rt.memory().store8(buffer + needed, rt.memory().load8(kTerminator));
}

// 0x08C6E08C: the unsigned 64-bit integer reader (see the file header).
void func_08C6E08C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x90u);
    // The argument registers first: the first call below clobbers the caller-saved ones.
    const u32 host = ctx.gpr[7];        // a3, the ios_base
    const u32 out_flags = ctx.gpr[8];   // t0, the iostate word
    const u32 out_value = ctx.gpr[9];   // t1, the parsed value (two words)
    u32 a_reader = word(rt, ctx.gpr[5]);
    u32 a_char = word(rt, ctx.gpr[5] + 4u);
    u32 b_reader = word(rt, ctx.gpr[6]);
    u32 b_char = word(rt, ctx.gpr[6] + 4u);
    const u32 text = frame.at(4u);  // the local std::string (one word: its data pointer)

    // ---- the one numpunct cache of this locale, built on first use
    const u32 index = call(rt, ctx, kInternId, {kRegistryKey});
    const u32 registry = host + 0x6Cu;
    const u32 slot = word(rt, word(rt, registry) + 0xCu) + index * 4u;
    u32 layout = word(rt, slot);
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
        call(rt, ctx, kInitLayout, {created, registry});
        call(rt, ctx, kRegisterLayout, {word(rt, registry), created, index});
        layout = word(rt, slot);
    }
    const u32 chars = layout + 0x4Au;   // _M_atoms_in: "-+xX0123456789abcdefABCDEF"
    const u32 digits = chars + 4u;      // _S_izero: the digit table 0x08B79998 searches
    const u32 class_flags = word(rt, host + 0xCu) & 0x4Au;
    const u32 use_grouping = rt.memory().load8(layout + 0x10u);
    const u32 decimal_point = static_cast<u32>(signed_byte(rt, layout + 0x24u));
    const u32 thousands_sep = static_cast<u32>(signed_byte(rt, layout + 0x25u));

    // 0x08C6E0E0: the base the stream's basefield names (0x40 oct, 8 hex, otherwise decimal).
    u32 format = class_flags == 0x40u ? 8u : class_flags == 8u ? 0x10u : 0xAu;

    // ---- 0x08C6E140: each cursor's current character (a pair may already carry one)
    if (a_reader != 0u && a_char == kNoChar) {
        a_char = read_current(rt, ctx, a_reader);
        if (a_char == kNoChar) a_reader = 0u;
    }
    if (b_reader != 0u && b_char == kNoChar) {
        b_char = read_current(rt, ctx, b_reader);
        if (b_char == kNoChar) b_reader = 0u;
    }
    const u32 a_seen = a_reader != 0u ? a_char : kNoChar;
    const u32 b_seen = b_reader != 0u ? b_char : kNoChar;

    // The state the original keeps in its frame: 0x20/0x24 the measure, 0x28 the run needed more
    // room, 0x2C the characters measured, 0x30 the lookup length, 0x34 a dispatch flag, 0x18 the
    // digit table.
    u32 measure_lo = 0u, measure_hi = 0u;
    u32 room = 0u;
    u32 length = 0u;
    u32 count = 0u;
    u32 dispatch_flag = 0u;
    u32 started = 0u;
    u32 step = format;                     // s0, the base the measure is expressed in
    u32 budget_lo = 0u, budget_hi = 0u;    // s6 / s7, the run's budget
    s32 current = 0;                       // s3, the character the dispatch looks at
    u32 leave_inner = 0u;                  // 1: the count step is entered past its count assignment
    bool to_dispatch = false;

    // =========================================================================================
    // 0x08C6E178: a character on both cursors (or on neither) sends the pass straight to the count
    // step; exactly one of them and the dispatch looks at the first cursor's character first.
    // =========================================================================================
    if ((a_seen == kNoChar) == (b_seen == kNoChar)) {
        current = 0;
        dispatch_flag = 0u;
        started = 1u;
    } else {
        // ---- 0x08C6E35C: the first character against the class's characters. This instantiation
        // is unsigned, so only '+' (the atoms' +1, not the '-' at +0) is a sign here.
        current = ensure_character(rt, ctx, a_reader, a_char);
        bool dispatch = true;
        dispatch_flag = 0u;
        if (current != signed_byte(rt, chars + 1u)) {
            // 0x08C6E37C: not the '+', dispatch the character as it is.
        } else if ((use_grouping != 0u && static_cast<u32>(current) == thousands_sep) ||
                   static_cast<u32>(current) == decimal_point) {
            // 0x08C6E7AC: a '+' that is also the separator or the point is dispatched as it is.
        } else {
            // 0x08C6E7CC: a real sign, advance the first cursor first.
            dispatch = false;
        }
        if (dispatch) {
            to_dispatch = true;
        } else {
            // ---- 0x08C6E7CC: advance the first cursor, then look at the two again
            u32 staged = kNoChar;
            u32 held = a_char;
            if (a_reader != 0u) {
                staged = read_next(rt, ctx, a_reader);
                if (staged == kNoChar) a_reader = 0u;
                held = staged;
            }
            u32 second = kNoChar;
            if (b_reader != 0u) {
                if (b_char == kNoChar) {
                    b_char = read_current(rt, ctx, b_reader);
                    if (b_char == kNoChar) b_reader = 0u;
                }
                second = b_char;
            }
            a_char = held;
            if ((staged == kNoChar) == (second == kNoChar)) {
                dispatch_flag = 0u;
                started = 1u;
            } else {
                current = ensure_character(rt, ctx, a_reader, held);
                a_char = held;
                to_dispatch = true;
            }
        }
    }

    // =========================================================================================
    // 0x08C6E388: the dispatch. Each turn either advances the first cursor and dispatches the new
    // character again, or leaves for the count step.
    // =========================================================================================
    if (to_dispatch) {
        for (;;) {
            if (use_grouping != 0u && current == static_cast<s32>(thousands_sep)) {
                started = 0u;
                break;
            }
            if (current == static_cast<s32>(decimal_point)) {
                started = 0u;
                break;
            }
            const bool of_class =
                current == signed_byte(rt, chars + 2u) || current == signed_byte(rt, chars + 3u);
            bool keep_flag = false;
            const bool zero = current == signed_byte(rt, chars + 4u);
            if (zero && (dispatch_flag == 0u || format == 0xAu)) {
                // 0x08C6E778: the leading zero keeps the flag and the advance does not clear it.
                dispatch_flag = 1u;
                keep_flag = true;
            } else {
                if (!zero && dispatch_flag == 0u) {
                    started = 0u;  // 0x08C6EBC0: nothing to parse
                    break;
                }
                if (of_class) {
                    // 0x08C6E3E0: a hex prefix. With grouping in force the base must already be
                    // 16, else the pass leaves for the count step with this format.
                    if (class_flags != 0u && format != 0x10u) {
                        started = 0u;
                        count = format;
                        dispatch_flag = 1u;
                        leave_inner = 1u;
                        break;
                    }
                    format = 0x10u;
                } else {
                    // 0x08C6EB94: a character outside the base's set. With grouping in force the
                    // pass ends here (a counted run); else the base is octal for that run.
                    dispatch_flag = 1u;
                    started = 0u;
                    if (class_flags != 0u) break;
                    format = 8u;
                    count = format;
                    leave_inner = 1u;
                    break;
                }
            }
            // ---- 0x08C6E3F8: advance the first cursor, then look at the two again
            if (!keep_flag) dispatch_flag = 0u;
            u32 staged = kNoChar;
            u32 held = a_char;
            if (a_reader != 0u) {
                staged = read_next(rt, ctx, a_reader);
                if (staged == kNoChar) a_reader = 0u;
                held = staged;
            }
            u32 second = kNoChar;
            if (b_reader != 0u) {
                if (b_char == kNoChar) {
                    b_char = read_current(rt, ctx, b_reader);
                    if (b_char == kNoChar) b_reader = 0u;
                }
                second = b_char;
            }
            a_char = held;
            if ((staged == kNoChar) == (second == kNoChar)) {
                started = 1u;  // 0x08C6E74C: both cursors spent, or neither
                break;
            }
            current = ensure_character(rt, ctx, a_reader, a_char);
            if (dispatch_flag == 0u) {
                started = 0u;  // 0x08C6EBB8: an empty run
                break;
            }
            dispatch_flag = 1u;
        }
    }

    // =========================================================================================
    // 0x08C6E1A4: the lookup length, then the run's string starts at the shared empty
    // representation and the class's own buffer is reserved up front when it asks for one.
    // =========================================================================================
    if (leave_inner == 0u) count = format == 0x10u ? 0x16u : format;
    put(rt, text, kEmptyRep + 0xCu);
    if (use_grouping != 0u) call(rt, ctx, kReserveString, {text, 0x20u});
    // ---- 0x08C6E1D0: the budget is 0xFFFFFFFFFFFFFFFF over the base; this instantiation's
    // overflow limit is all ones, so both words of the numerator are the -1 immediate.
    {
        const GuestResult quotient = call_keep(rt, ctx, kDivide, {0xFFFFFFFFu, 0xFFFFFFFFu, format, 0u});
        step = format;
        budget_lo = quotient.v0;
        budget_hi = quotient.v1;
    }

    if (started == 0u) {
        // =====================================================================================
        // 0x08C6E510: a run starts. Characters are looked up in the class's digit table, their
        // positions accumulated in the 64-bit measure; the run ends at the class's "no measure"
        // character, where the table stops holding the character, or once the other cursor still
        // has one.
        // =====================================================================================
        room = 0u;
        measure_lo = 0u;
        measure_hi = 0u;
        length = 0u;
        for (;;) {
            if (use_grouping != 0u && current == static_cast<s32>(thousands_sep)) {
                // ---- 0x08C6E638: the separator is appended to the run as its length
                if (length == 0u) {
                    put(rt, out_flags, word(rt, out_flags) | 4u);
                    started = 0u;
                    break;
                }
                string_push(rt, ctx, text, length);
                length = 0u;
            } else {
                // ---- 0x08C6E544: the character must be in the digit table
                if (current == static_cast<s32>(decimal_point)) {
                    started = 0u;
                    break;
                }
                const u32 found = call(rt, ctx, kFindCharacter,
                                       {digits, static_cast<u32>(current), count});
                if (found == 0u) {
                    started = 0u;
                    break;
                }
                u32 width = found - digits;
                if (budget_hi < measure_hi) {
                    // 0x08C6E578: the wide part of the table sits six steps in
                    if (width >= 0x10u) width -= 6u;
                    room = 1u;
                } else if (budget_hi == measure_hi && budget_lo < measure_lo) {
                    room = 1u;  // 0x08C6E9A4: past the budget
                } else {
                    // ---- 0x08C6E6B4: measure = measure * base + digit, in 64 bits; the flag says
                    // the product went past what the numerator has left. The sign of the width is
                    // part of the high word as the original computes it (a table position never
                    // makes it -1).
                    const u32 sign = static_cast<u32>(static_cast<s32>(width) >> 31);
                    const std::uint64_t product = static_cast<std::uint64_t>(step) * measure_lo;
                    const u32 product_low = static_cast<u32>(product);
                    const u32 product_high = static_cast<u32>((product >> 32u) +
                                                              static_cast<std::uint64_t>(step) * measure_hi);
                    const u32 limit_lo = ~width;
                    const u32 limit_hi = ~sign;
                    const bool needed = limit_hi < product_high ||
                                        (limit_hi == product_high && limit_lo < product_low);
                    const u32 sum_lo = product_low + width;
                    measure_hi = product_high + sign + (sum_lo < product_low ? 1u : 0u);
                    measure_lo = sum_lo;
                    length += 1u;
                    room |= needed ? 1u : 0u;
                }
            }
            // ---- 0x08C6E584: step the first cursor; the run ends when the second cursor is spent
            u32 staged = kNoChar;
            u32 held = a_char;
            if (a_reader != 0u) {
                staged = read_next(rt, ctx, a_reader);
                if (staged == kNoChar) a_reader = 0u;
                held = staged;
            }
            u32 second = kNoChar;
            if (b_reader != 0u) {
                if (b_char == kNoChar) {
                    b_char = read_current(rt, ctx, b_reader);
                    if (b_char == kNoChar) b_reader = 0u;
                }
                second = b_char;
            }
            a_char = held;
            if ((staged == kNoChar) == (second == kNoChar)) {
                started = 1u;  // 0x08C6E738: both cursors spent or neither, go on to the report
                break;
            }
            // 0x08C6E604: one of the two is spent, go on with what the first cursor holds
            current = ensure_character(rt, ctx, a_reader, held);
            a_char = held;
        }
    }

    // =========================================================================================
    // 0x08C6E21C: append the pending character to the run, then decide what to report
    // =========================================================================================
    if (word(rt, word(rt, text) - 0xCu) != 0u) {
        string_push(rt, ctx, text, length);
        // 0x08C6E290: the run spells the class's own tag, so there is nothing to measure
        if (call(rt, ctx, kCompareTag, {word(rt, layout + 8u), word(rt, layout + 0xCu), text}) == 0u) {
            put(rt, out_flags, word(rt, out_flags) | 4u);
        }
    }
    // ---- 0x08C6E4B4 / 0x08C6E2C8. This instantiation has no sign to negate, so the measure is
    // stored as it is.
    {
        const u32 flags = word(rt, out_flags);
        if ((flags & 4u) != 0u || room != 0u) {
            put(rt, out_flags, flags | 4u);
        } else if (length != 0u || dispatch_flag != 0u) {
            put(rt, out_value, measure_lo);
            put(rt, out_value + 4u, measure_hi);
        } else if (word(rt, word(rt, text) - 0xCu) == 0u) {
            put(rt, out_flags, flags | 4u);
        } else {
            put(rt, out_value, measure_lo);
            put(rt, out_value + 4u, measure_hi);
        }
    }

    // ---- 0x08C6E2D0: the run's flag and the local string's release
    if (started != 0u) put(rt, out_flags, word(rt, out_flags) | 2u);
    {
        const u32 data = word(rt, text);
        if (data - 0xCu != kEmptyRep) {
            if (static_cast<s32>(call(rt, ctx, kReleaseCell, {data - 4u, kNoChar})) <= 0) {
                call(rt, ctx, kDisposeCell, {data - 0xCu, frame.at(0u)});
            }
        }
    }
    ctx.gpr[2] = a_reader;
    ctx.gpr[3] = a_char;
}

} // namespace
} // namespace new_batch_main_329
} // namespace gt::game

#define MAIN329(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_329::name, gt::ReturnKind::kind)
// Registered: func_08C6EDBC (hot_batch_185.cpp) calls it, so a decompiled caller reaches it.
MAIN329(0x08C6E08Cu, func_08C6E08C, DoubleWord);
