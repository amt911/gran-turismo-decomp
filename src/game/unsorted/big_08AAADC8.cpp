// Big function 0x08AAADC8 (written by hand from the asm).
//
// a0 = an Adhoc script writer's registry (the object 0x08AAA2C0 fills: a map of native names at +8, a second map at
// +0x20 whose header is at +0x24 and whose count is at +0x34, a std::vector<std::string> at +0x38/+0x3C/+0x40, and at
// +4 the output stream object, an Adhoc writer whose vtable slot 0x10C writes bytes, 0x118 returns the position and 0x114
// patches a position), a1 = a pointer to a Ref (one word holding an object or 0).
// It re-registers the natives (0x08AAA2C0, which first resets both maps and the vector through 0x08AA97D4), writes a
// zero word (0x08AA1BE4 via 0x08C312E4) and the Ref's registry entry (0x08C34248) to the stream, resizes the string
// vector to the second map's count (erase 0x08C311E0, or insert empty strings 0x08C30F28), copies every map node's key
// into the slot its index names, writes the count (0x08A71B00) and each string (0x08AA1EE4: its length, then the bytes),
// patches the start position with the value slot 0x118 returned first, writes the position it returned last, and
// resets the registry again (0x08AA97D4).
// Every use of the stream object at +4 is preceded by the original's null check (0x08A5BB7C with the message at 0x08CB30B0).
// Frame (0x40): sp+4 an empty std::string (chars pointer), sp+8 a std::string copy, sp+0xC a Ref copy.
// The reset in 0x08AAA2C0 zeroes the count at +0x34 and the vector, so the string loops (count > 0) are not reached by a
// valid registry; they are written from the asm all the same.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08AAADC8 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kRegisterNatives = 0x08AAA2C0u;  // (registry)
constexpr u32 kNullCheck = 0x08A5BB7Cu;        // (message): the "null object" report
constexpr u32 kNullMessage = 0x08CB30B0u;
constexpr u32 kWriteInt = 0x08A71B00u;         // (stream, value): variable-length integer through slot 0x10C
constexpr u32 kWriteWord = 0x08C312E4u;        // (stream, value): 4 bytes through slot 0x10C
constexpr u32 kWriteRef = 0x08C34248u;         // (registry, Ref *)
constexpr u32 kWriteString = 0x08C312ECu;      // (stream, std::string *)
constexpr u32 kRefCopy = 0x08A76ABCu;          // (dst Ref, src Ref *)
constexpr u32 kRefRelease = 0x08A5B9ECu;       // (Ref *)
constexpr u32 kVectorErase = 0x08C311E0u;      // (vector, first, last)
constexpr u32 kVectorFill = 0x08C30F28u;       // (vector, position, count, const std::string *)
constexpr u32 kStringAssign = 0x08B855E0u;     // (dst, src)
constexpr u32 kStringCopy = 0x08B88F44u;       // (out, const std::string *)
constexpr u32 kExchangeAndAdd = 0x08B60804u;   // (int *, delta)
constexpr u32 kStringRepDestroy = 0x08B8542Cu; // (rep, allocator)
constexpr u32 kTreeNext = 0x08B5F100u;         // (node): the next node of the map
constexpr u32 kReset = 0x08AA97D4u;            // (registry)
constexpr u32 kEmptyRep = 0x08D74FD0u;         // the shared empty std::string rep
constexpr u32 kPositionSlot = 0x118u;
constexpr u32 kPatchSlot = 0x114u;
constexpr u32 kCountValue = 0x08CDF808u;       // a global word written as the first integer

// A guest `jal` with its argument registers set as the original sets them before the `jal`; what the call does not
// pass keeps the value the context holds. Afterwards v0 / v1 are the callee's.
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

// A `lw v0, slot(vtable); jalr v0` call: the callee starts with v0 = its own address (what a bare `jr ra` stub returns).
u32 call_slot(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const u32 target = word(rt, word(rt, object) + slot);
    const u32 v0 = call_indirect(rt, ctx, target, arguments);
    return v0;
}

// The stream object at +4, after the original's null check.
u32 stream_of(Runtime &rt, AllegrexContext &ctx, u32 self) {
    const u32 stream = word(rt, self + 4u);
    if (stream == 0u) (void)call_set(rt, ctx, kNullCheck, {kNullMessage});
    return stream;
}

// The release of a std::string whose chars pointer is `chars`: a shared rep loses a reference and dies at zero.
void release_string(Runtime &rt, AllegrexContext &ctx, u32 chars, u32 allocator) {
    const u32 rep = chars - 0xCu;
    if (rep == kEmptyRep) return;
    if (static_cast<s32>(call_set(rt, ctx, kExchangeAndAdd, {chars - 4u, 0xFFFFFFFFu}).v0) <= 0)
        (void)call_set(rt, ctx, kStringRepDestroy, {rep, allocator});
}

void write_script(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 ref = ctx.gpr[5];
    GuestFrame frame(ctx, 0x40u);
    const auto sp = [&](u32 offset) { return frame.at(offset); };

    (void)call_set(rt, ctx, kRegisterNatives, {self});
    u32 stream = stream_of(rt, ctx, self);
    (void)call_set(rt, ctx, kWriteInt, {stream, word(rt, kCountValue)});

    stream = stream_of(rt, ctx, self);
    const u32 start = call_slot(rt, ctx, stream, kPositionSlot, {stream});
    stream = stream_of(rt, ctx, self);
    (void)call_set(rt, ctx, kWriteWord, {stream, 0u});
    (void)call_set(rt, ctx, kRefCopy, {sp(0xCu), ref});
    (void)call_set(rt, ctx, kWriteRef, {self, sp(0xCu)});
    (void)call_set(rt, ctx, kRefRelease, {sp(0xCu)});

    stream = stream_of(rt, ctx, self);
    const u32 end_position = call_slot(rt, ctx, stream, kPositionSlot, {stream});

    // Make the string vector as long as the second map says (the count word at +0x34), through an empty string.
    const u32 vector = self + 0x38u;
    const u32 begin = word(rt, vector);
    const u32 count = word(rt, self + 0x34u);
    const s32 size = static_cast<s32>(word(rt, self + 0x3Cu) - begin) >> 2;
    put(rt, sp(4u), kEmptyRep + 0xCu);
    if (count < static_cast<u32>(size)) {
        (void)call_set(rt, ctx, kVectorErase, {vector, begin + count * 4u, word(rt, self + 0x3Cu)});
    } else {
        (void)call_set(rt, ctx, kVectorFill, {vector, word(rt, self + 0x3Cu), count - static_cast<u32>(size), sp(4u)});
    }
    release_string(rt, ctx, word(rt, sp(4u)), sp(1u));

    // Each node of the second map (header +0x24, leftmost +0x2C) names a vector slot (+0x14) and carries the key (+0x10).
    const u32 header = self + 0x24u;
    for (u32 node = word(rt, self + 0x2Cu); node != header;) {
        (void)call_set(rt, ctx, kStringAssign, {word(rt, self + 0x38u) + (word(rt, node + 0x14u) << 2), node + 0x10u});
        node = call_set(rt, ctx, kTreeNext, {node}).v0;
    }

    stream = stream_of(rt, ctx, self);
    (void)call_set(rt, ctx, kWriteInt, {stream, count});
    if (count != 0u) {
        stream = word(rt, self + 4u);
        for (u32 i = 0u; i != count; ++i) {
            if (stream == 0u) (void)call_set(rt, ctx, kNullCheck, {kNullMessage});
            (void)call_set(rt, ctx, kStringCopy, {sp(8u), word(rt, self + 0x38u) + i * 4u});
            (void)call_set(rt, ctx, kWriteString, {stream, sp(8u)});
            release_string(rt, ctx, word(rt, sp(8u)), sp(0u));
            stream = word(rt, self + 4u);
        }
    } else {
        stream = word(rt, self + 4u);
    }

    if (stream == 0u) (void)call_set(rt, ctx, kNullCheck, {kNullMessage});
    (void)call_slot(rt, ctx, stream, kPatchSlot, {stream, start});
    stream = stream_of(rt, ctx, self);
    (void)call_set(rt, ctx, kWriteWord, {stream, end_position});
    (void)call_set(rt, ctx, kReset, {self});
}

} // namespace

void func_08AAADC8(Runtime &rt, AllegrexContext &ctx) { write_script(rt, ctx); }

} // namespace big_08AAADC8
} // namespace gt::game

GT_DECOMP(0x08AAADC8u, gt::game::big_08AAADC8::func_08AAADC8, gt::ReturnKind::Void);
