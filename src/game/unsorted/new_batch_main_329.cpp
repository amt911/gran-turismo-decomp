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

} // namespace
} // namespace new_batch_main_329
} // namespace gt::game

#define MAIN329(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_329::name, gt::ReturnKind::kind)
// Registered: func_08C6EDBC (hot_batch_185.cpp) calls it, so a decompiled caller reaches it.
