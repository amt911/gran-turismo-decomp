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

void func_08AC1B48(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 flag = ctx.gpr[5] & 0xFFu;
    GuestFrame frame(ctx, 0x40u);
    const u32 begin_at = frame.at(4u);  // the local vector: begin, end, capacity
    const u32 end_at = frame.at(8u);
    const u32 capacity_at = frame.at(0xCu);
    const u32 triple = frame.at(0x10u);  // {word, word, record address}

    // `ins v0, a1, 16, 1`: bit 16 of the word at +0x3C takes the flag's low bit
    const u32 flags = (word(rt, object + 0x3Cu) & ~0x10000u) | ((flag & 1u) << 16);
    put(rt, object + 0x3Cu, flags);
    if (((flags >> 16) & 1u) != 0u) {
        const u32 record = word(rt, object + 0x30u) + word(rt, word(rt, object + 0x34u));
        call_set(rt, ctx, kReadRecord, {object, begin_at, record});
        put(rt, object + 0x38u, object + 4u);
        call_set(rt, ctx, kEntrySetBlob, {object + 4u, word(rt, object + 0x30u)});
        call_set(rt, ctx, kEntrySetFirst, {word(rt, object + 0x38u), word(rt, begin_at)});
        call_set(rt, ctx, kEntrySetSecond, {word(rt, object + 0x38u), word(rt, end_at)});
        call_set(rt, ctx, kEntrySetRecord, {word(rt, object + 0x38u), record});
        rt.memory().store16(object + 0x3Cu, 1u);
        ctx.gpr[2] = 1u;
        return;
    }

    put(rt, begin_at, 0u);
    put(rt, end_at, 0u);
    put(rt, capacity_at, 0u);
    for (u32 index = 0u;; ++index) {
        const u32 blob = word(rt, object + 0x30u);
        if (index >= rt.memory().load16(blob + 0x10u)) break;
        const u32 record = blob + word(rt, word(rt, object + 0x34u) + 4u * index);
        call_set(rt, ctx, kReadRecord, {object, triple, record});
        const u32 end = word(rt, end_at);
        bool duplicate = false;
        for (u32 at = word(rt, begin_at); at != end; at += 0xCu) {
            if (call_set(rt, ctx, kCompare, {word(rt, at), word(rt, triple)}) != 0u) continue;
            if (call_set(rt, ctx, kCompare, {word(rt, at + 4u), word(rt, triple + 4u)}) == 0u) {
                duplicate = true;
                break;
            }
        }
        if (duplicate) continue;
        put(rt, triple + 8u, record);
        if (end != word(rt, capacity_at)) {
            if (end != 0u) {
                put(rt, end + 4u, word(rt, triple + 4u));
                put(rt, end, word(rt, triple));
                put(rt, end + 8u, word(rt, triple + 8u));
            }
            put(rt, end_at, word(rt, end_at) + 0xCu);
        } else {
            call_set(rt, ctx, kVectorInsert, {begin_at, end, triple});
        }
    }

    // the number of triples: (end - begin) / 12 through the inverse multiplier, kept in 16 bits
    const u32 span = static_cast<u32>(static_cast<s32>(word(rt, end_at) - word(rt, begin_at)) >> 2);
    const u32 count = (span * 0xAAAAAAABu) & 0xFFFFu;
    rt.memory().store16(object + 0x3Cu, count);
    ctx.gpr[2] = 0xAAAAAAABu;  // v0 when no entry exists: the multiplier
    if (count != 0u) {
        const u32 storage = call_set(rt, ctx, kNewArray, {count * 0x2Cu + 4u});
        put(rt, storage, count);
        const u32 entries = storage + 4u;
        for (u32 at = 0u; at < count; ++at) call_set(rt, ctx, kEntryInit, {entries + 0x2Cu * at});
        put(rt, object + 0x38u, entries);
        u32 entry_offset = 0u;
        u32 triple_offset = 0u;
        u32 done = 0u;
        const u32 stored = rt.memory().load16(object + 0x3Cu);
        if (stored != 0u) {
            do {
                ++done;
                call_set(rt, ctx, kEntrySetBlob, {word(rt, object + 0x38u) + entry_offset, word(rt, object + 0x30u)});
                call_set(rt, ctx, kEntrySetFirst, {word(rt, object + 0x38u) + entry_offset, word(rt, word(rt, begin_at) + triple_offset)});
                call_set(rt, ctx, kEntrySetSecond, {word(rt, object + 0x38u) + entry_offset, word(rt, word(rt, begin_at) + triple_offset + 4u)});
                call_set(rt, ctx, kEntrySetRecord, {word(rt, object + 0x38u) + entry_offset, word(rt, word(rt, begin_at) + triple_offset + 8u)});
                triple_offset += 0xCu;
                entry_offset += 0x2Cu;
            } while (done < rt.memory().load16(object + 0x3Cu));
        }
        ctx.gpr[2] = 0u;  // the loop's last sltu
    }
    call_set(rt, ctx, kDestroyRange, {word(rt, begin_at), word(rt, end_at), frame.at(0u)});
    // 0x08C3C840 never writes v0: the value set above stays when there is no storage to free
    if (word(rt, begin_at) != 0u) call_set(rt, ctx, kFree, {word(rt, begin_at)});
}

} // namespace
} // namespace big_08AC1B48
} // namespace gt::game

#define BIG08AC1B48(address, name, kind) GT_DECOMP(address, gt::game::big_08AC1B48::name, gt::ReturnKind::kind)
BIG08AC1B48(0x08AC1B48u, func_08AC1B48, Word);
