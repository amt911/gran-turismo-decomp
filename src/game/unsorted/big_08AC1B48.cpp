// Big function 0x08AC1B48 (a0 = the target-table object, a1 = single-record flag).
//
// The object holds a chunked data blob at +0x30 (halfword +0x10 of the blob = the number of records, offsets of the
// records in the word table at +0x34), a pointer at +0x38 to its array of 0x2C-byte entries (the embedded entry at
// +4 for the single-record form) and, at +0x3C, the entry count in the low halfword and the flag in bit 16.
//
//   * flag set: the first record's chunks are read by 0x08AC1934 into a pair of words (kept on the stack); the object's
//     array is its own embedded entry (+4), which takes the blob (0x08AC2204), the two words (0x08AC220C, 0x08AC2214)
//     and the record address (0x08AC22F4); the count becomes 1 and v0 = 1.
//   * flag clear: every record is read into a {word, word, record address} triple and added to a local vector of
//     triples (12 bytes each: begin/end/capacity at sp+4/+8/+0xC) unless an equal pair (both words compare equal
//     through 0x08B7B8C4) is already there; the vector then becomes the object's array of count 0x2C-byte entries
//     (a new[] of count * 0x2C + 4 whose first word is the count, each entry constructed by 0x08AC263C and filled
//     like the single form), the vector's elements are destroyed (0x08C3C840) and its storage freed (0x08B35254).
//     v0 is the last call's v0: 0x08B35254's, or 0x08C3C840's, which never writes v0 (the original's v0 before
//     that call: 0xAAAAAAAB when no entry was found, 0 after the fill loop).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08AC1B48 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kReadRecord = 0x08AC1934u;    // (object, out two words, record address)
constexpr u32 kEntrySetBlob = 0x08AC2204u;  // entry+4 = blob
constexpr u32 kEntrySetFirst = 0x08AC220Cu; // entry+0x18 = word
constexpr u32 kEntrySetSecond = 0x08AC2214u; // entry+0x1C = word
constexpr u32 kEntrySetRecord = 0x08AC22F4u; // entry+0xC = record address, then refreshes the entry
constexpr u32 kEntryInit = 0x08AC263Cu;
constexpr u32 kCompare = 0x08B7B8C4u;
constexpr u32 kVectorInsert = 0x08C3C898u;  // (vector, position, triple)
constexpr u32 kDestroyRange = 0x08C3C840u;  // (begin, end, allocator)
constexpr u32 kNewArray = 0x08B6461Cu;
constexpr u32 kFree = 0x08B35254u;

// A guest `jal` with its argument registers set as the original sets them before it; v0 is the callee's (a callee
// that never writes v0 hands the caller's current one on).
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

} // namespace
} // namespace big_08AC1B48
} // namespace gt::game

#define BIG08AC1B48(address, name, kind) GT_DECOMP(address, gt::game::big_08AC1B48::name, gt::ReturnKind::kind)
