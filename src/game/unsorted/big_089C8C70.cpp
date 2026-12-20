// Big function 0x089C8C70 (written by hand from the asm).
//
// a0 = a GPB data cache (a std::map<std::string, Ref> whose object starts at +0x48: header node at +0x4C, root at
// +0x50, leftmost/rightmost at +0x54/+0x58, count at +0x5C), a1 = a pointer to a word holding the first C string, a2 = a
// pointer to a word holding the third one. Under the global lock 0x08CF4E98 it builds the key "%s/%s/%s.gpb" (format at
// 0x08CA6664: the first string, the language name 0x08B49634(word 0x08D69524), the third string) into a 0x80-byte buffer
// at sp+0x28 and looks it up (0x08C00DB4). A hit unlocks and returns. A miss makes a new "MGpbData" object (0x089F0AA4: a
// 0x28-byte object, held by the Ref at sp+0x14; a null Ref reports 0x08A5BB7C with the message at 0x08CA638C), gives it the
// key as its path (0x089F0AF4), finds the insertion point (lower_bound 0x08C00D14 on a std::string made again from the
// buffer), and, unless the point's key compares equal or greater (then the point's node is used), inserts the pair
// {key, Ref} (0x08C0195C, the Ref copied with 0x089F09EC and released with 0x08A5B9EC). The node's value slot (+0x14) then
// takes the new object (0x08A5BAD8) and the temporaries are released. Every std::string is the libstdc++ copy-on-write
// one: a shared rep loses a reference (0x08B60804) and is destroyed at zero (0x08B8542C); the empty rep is skipped.
// Frame (0xE0): sp+4.. allocator bytes (their addresses are handed to the callees), sp+8 and sp+0x14 Refs, sp+0xC and
// sp+0x10 and sp+0x20 std::string objects, sp+0x18/0x1C the two lengths, sp+0x24 a Ref copy, sp+0x28 the 0x80-byte key buffer.
// Returns the unlock's v0.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_089C8C70 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kLock = 0x08B344E0u;            // (lock address)
constexpr u32 kUnlock = 0x08B3457Cu;
constexpr u32 kLockAddress = 0x08CF4E98u;
constexpr u32 kLanguageName = 0x08B49634u;    // (language index): its C string
constexpr u32 kLanguageIndex = 0x08D69524u;
constexpr u32 kSnprintf = 0x08B3767Cu;        // (buffer, size, format, ...)
constexpr u32 kKeyFormat = 0x08CA6664u;       // "%s/%s/%s.gpb"
constexpr u32 kStringFromCString = 0x08B85EB8u;  // (out, const char *, const allocator &)
constexpr u32 kStringCopy = 0x08B88F44u;      // (out, const std::string *)
constexpr u32 kExchangeAndAdd = 0x08B60804u;  // (int *, delta)
constexpr u32 kStringRepDestroy = 0x08B8542Cu;  // (rep, allocator)
constexpr u32 kEmptyRep = 0x08D74FD0u;
constexpr u32 kFind = 0x08C00DB4u;            // (map, const std::string *): the node, or the header when absent
constexpr u32 kLowerBound = 0x08C00D14u;      // (map, const std::string *)
constexpr u32 kInsert = 0x08C0195Cu;          // (map, hint, const pair *): the new node
constexpr u32 kNewObject = 0x089F0AA4u;       // (Ref *): a new MGpbData
constexpr u32 kSetPath = 0x089F0AF4u;         // (object, const char *)
constexpr u32 kRefCopy = 0x089F09ECu;         // (dst Ref, src Ref *)
constexpr u32 kRefRelease = 0x08A5B9ECu;      // (Ref *)
constexpr u32 kRefAssign = 0x08A5BAD8u;       // (Ref slot, object)
constexpr u32 kNullCheck = 0x08A5BB7Cu;       // (message)
constexpr u32 kNullMessage = 0x08CA638Cu;
constexpr u32 kCompare = 0x08B36170u;         // (a, b, length): memcmp-like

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

// The release of the std::string object at `slot`: a shared rep loses a reference and dies at zero.
void release_string(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 allocator) {
    const u32 chars = word(rt, slot);
    const u32 rep = chars - 0xCu;
    if (rep == kEmptyRep) return;
    if (static_cast<s32>(call_set(rt, ctx, kExchangeAndAdd, {chars - 4u, 0xFFFFFFFFu}).v0) <= 0)
        (void)call_set(rt, ctx, kStringRepDestroy, {rep, allocator});
}

void lookup_or_create(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    GuestFrame frame(ctx, 0xE0u);
    const auto sp = [&](u32 offset) { return frame.at(offset); };
    const u32 map = self + 0x48u;
    const u32 header = self + 0x4Cu;

    (void)call_set(rt, ctx, kLock, {kLockAddress});
    const u32 language = call_set(rt, ctx, kLanguageName, {word(rt, kLanguageIndex)}).v0;
    (void)call_set(rt, ctx, kSnprintf, {sp(0x28u), 0x80u, kKeyFormat, word(rt, first), language, word(rt, third)});
    (void)call_set(rt, ctx, kStringFromCString, {sp(0x10u), sp(0x28u), sp(4u)});
    const u32 found = call_set(rt, ctx, kFind, {map, sp(0x10u)}).v0;
    release_string(rt, ctx, sp(0x10u), sp(2u));

    if (header == found) {
        (void)call_set(rt, ctx, kNewObject, {sp(0x14u)});
        const u32 object = word(rt, sp(0x14u));
        if (object == 0u) (void)call_set(rt, ctx, kNullCheck, {kNullMessage});
        (void)call_set(rt, ctx, kSetPath, {object, sp(0x28u)});
        (void)call_set(rt, ctx, kStringFromCString, {sp(0xCu), sp(0x28u), sp(3u)});
        const u32 point = call_set(rt, ctx, kLowerBound, {map, sp(0xCu)}).v0;

        u32 node = point;
        bool existing = false;
        if (point != header) {
            const u32 length = word(rt, word(rt, sp(0xCu)) - 0xCu);
            const u32 point_length = word(rt, word(rt, point + 0x10u) - 0xCu);
            put(rt, sp(0x18u), length);
            put(rt, sp(0x1Cu), point_length);
            const u32 shorter = point_length < length ? point_length : length;
            s32 order = static_cast<s32>(length - point_length);
            const s32 compared = static_cast<s32>(
                call_set(rt, ctx, kCompare, {word(rt, sp(0xCu)), word(rt, point + 0x10u), shorter}).v0);
            if (compared != 0) order = compared;
            existing = order >= 0;
        }
        if (!existing) {
            (void)call_set(rt, ctx, kNewObject, {sp(8u)});
            (void)call_set(rt, ctx, kStringCopy, {sp(0x20u), sp(0xCu)});
            (void)call_set(rt, ctx, kRefCopy, {sp(0x24u), sp(8u)});
            const u32 inserted = call_set(rt, ctx, kInsert, {map, point, sp(0x20u)}).v0;
            (void)call_set(rt, ctx, kRefRelease, {sp(0x24u)});
            release_string(rt, ctx, sp(0x20u), sp(1u));
            (void)call_set(rt, ctx, kRefRelease, {sp(8u)});
            node = inserted;
        }
        if (node + 0x14u != sp(0x14u)) (void)call_set(rt, ctx, kRefAssign, {node + 0x14u, word(rt, sp(0x14u))});
        release_string(rt, ctx, sp(0xCu), sp(0u));
        (void)call_set(rt, ctx, kRefRelease, {sp(0x14u)});
    }
    (void)call_set(rt, ctx, kUnlock, {kLockAddress});
}

} // namespace

void func_089C8C70(Runtime &rt, AllegrexContext &ctx) { lookup_or_create(rt, ctx); }

} // namespace big_089C8C70
} // namespace gt::game

GT_DECOMP(0x089C8C70u, gt::game::big_089C8C70::func_089C8C70, gt::ReturnKind::Void);
