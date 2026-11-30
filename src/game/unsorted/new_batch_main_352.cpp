// New batch main 352 (draft, unverified). Structured C written by hand from `tools.disasm 08BCE37C`.
//
// func_08BCE37C (a0 = a serialized value stream, a1 = the value object to fill): reads one value off the stream and
// hands it to a1 through the type's slot 0x20. v0 = the stream position after what it read.
//
// The stream is the file format of the script layer, little-endian throughout:
//   * "SDEF" (0x53 0x44 0x45 0x46), a 32-bit version (into the table's status word), a length-prefixed name string and
//     a 32-bit count of 0x14-byte type records: each record is { name, fields begin, fields end, capacity, index } and
//     each 0x10-byte field is { name, type, element type, fixed count }; a field whose type is 2 is an array and its
//     two remaining words (element type, count) come off the stream here. Strings are the copy-on-write kind: a data
//     pointer whose rep sits 0xC bytes before it (0x08D752A4 is the shared empty one's data pointer).
//   * then one value: a 32-bit type tag and its payload. 0 answers nothing, 1 a class number then a value of it, 2 is
//     invalid, 3 a string, 4-6 a byte, 7 a signed byte, 8/9 a 16-bit value, 10-12 a 32-bit value (one type function
//     each), 13/14 a 64-bit value and 15 a 64-bit integer turned into a float. A typed scalar is stored through the
//     value object's slot 0x20 only when the object's type token is the one its type function returns.
//     Types 0x10000 + n of a value refer to record n's name, tags below 16 to the table at 0x08CE1248.
//
// The sibling 0x08BC65F4 (src/game/unsorted/hot_batch_131.cpp) is the recursive reader of the *inside* of a value:
// the type table is its a0, so this function's frame at +0x98 (status, name, begin, end, capacity) is that argument.
//
// Branches the gate cannot reach with generated inputs (read against the asm by hand): the whole "SDEF" header and
// the value dispatch behind it need a 32-bit magic in the stream, which a synthetic case cannot write (a shape sets a
// word to a pointer or a small integer, not 0x46454453). Every generated case takes the magic mismatch path: a0 is
// only read as bytes 0-3 there and the status (0x98) is -1, so the function releases the empty type table and
// returns the position it stopped at (a0 + 1..4, whichever magic byte did not match). The header, the record and
// field loops and the value cases below are therefore written from the asm only.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_352 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u64 = std::uint64_t;

// The shared empty string's data pointer (0x08D75298 is the 0xC-byte rep behind it) and the wide one's rep.
constexpr u32 kEmptyText = 0x08D752A4u;
constexpr u32 kEmptyRep = 0x08D75298u;
constexpr u32 kEmptyWideRep = 0x08D77498u;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A virtual call. `lw v1, 0(object); lw v0, slot(v1); jalr v0` (the store slots) leaves v0 = the call's own address
// and v1 = the vtable; `lw v0, 0(object); lw v1, slot(v0); jalr v1` the other way round. Both shapes appear below.
u32 call_slot_v0(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call(rt, ctx, ctx.gpr[2], arguments);
}
u32 call_slot_v1(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = word(rt, object);
    ctx.gpr[3] = word(rt, ctx.gpr[2] + slot);
    return call(rt, ctx, ctx.gpr[3], arguments);
}
u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
u32 sext8(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(value))); }
s32 signed_of(u32 value) { return static_cast<s32>(value); }

// A little-endian 32-bit word of the stream.
u32 stream_word(Runtime &rt, u32 at) {
    return byte_u(rt, at) | byte_u(rt, at + 1u) << 8 | byte_u(rt, at + 2u) << 16 | byte_u(rt, at + 3u) << 24;
}
// (end - begin) / 0x14: the asm's `subu; sra 2; mult 0xCCCCCCCD; mflo` (0xCCCCCCCD is 5's inverse mod 2^32).
u32 record_count(u32 begin, u32 end) { return static_cast<u32>(signed_of(end - begin) >> 2) * 0xCCCCCCCDu; }

// Releases the shared string whose data pointer sits at `slot` (the copy-on-write layout: rep 0xC bytes before the
// data, its count at -4): unless it is the empty rep, func_08B60804(&count, -1) steps the count and `release`(rep,
// scratch) frees it when the old count was not positive.
void release_string(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 empty, u32 release, u32 scratch) {
    const u32 text = word(rt, slot);
    const u32 rep = text - 0xCu;
    if (rep == empty) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, release, {rep, scratch});
}

// 0x08BCE37C (a0 = stream, a1 = value object): the value deserializer. See the top of the file.

} // namespace
} // namespace new_batch_main_352
} // namespace gt::game

#define NEW_MAIN_352(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_352::name, gt::ReturnKind::kind)
