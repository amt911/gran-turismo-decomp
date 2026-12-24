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

} // namespace
} // namespace big_08C6D2A8
} // namespace gt::game

#define BIG_08C6D2A8(address, name, kind) GT_DECOMP(address, gt::game::big_08C6D2A8::name, gt::ReturnKind::kind)
