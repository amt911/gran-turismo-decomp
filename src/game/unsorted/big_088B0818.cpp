// Big function 0x088B0818 (written by hand from the asm).
//
// a0 = an object holding a std::map<std::string, {object, control block}> at +8 (its end marker is +0xC) under the lock at
// +0x20, a1 = a key (C string), a2 = a pair {object, control block}. Under the lock a null pair object does nothing. The key
// is made into a std::string at frame +4 (0x08B93CD8) and looked up (0x08BAEE1C). At a found node the key's rep is compared
// with the node's key (+0x10) through 0x08B36170 over the shorter length (a non-zero answer is used as is, otherwise the
// length difference): below zero, or the end marker, inserts. 0x08B9432C copies the key into a temporary entry at frame
// +0x10, 0x08BAFA9C inserts it with the found node as the hint, and the temporary's control block (frame +0x18) and key
// string (frame +0x10) are released. Then the node's +0x14 takes the object (the node and the passed control block each
// get a reference), the control block it held at +0x18 is released and replaced, and the passed block's extra reference is
// released. A std::string releases its rep with 0x08B60804(-1) and 0x08B93554 at zero (the empty rep 0x08D75298 is skipped);
// a control block's count is at +8 and a count of one runs its virtual 0xC. The key string goes and the lock is released:
// v0, v1 and f0 are the unlock's (0x08B34B24).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088B0818 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kLock = 0x08B34888u;
constexpr u32 kUnlock = 0x08B34B24u;
constexpr u32 kMakeString = 0x08B93CD8u;   // (out, const char *, allocator)
constexpr u32 kLowerBound = 0x08BAEE1Cu;   // (map, const std::string *): the node, or the end marker
constexpr u32 kCompare = 0x08B36170u;      // (a, b, length): memcmp-like
constexpr u32 kMakeEntry = 0x08B9432Cu;    // (out, const std::string *)
constexpr u32 kInsert = 0x08BAFA9Cu;       // (map, hint, entry *): the new node
constexpr u32 kExchangeAndAdd = 0x08B60804u;
constexpr u32 kStringDestroy = 0x08B93554u;
constexpr u32 kEmptyRep = 0x08D75298u;

// A guest call; afterwards v0 holds its result.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// A control block's count at +8 is a plain read-modify-write (the original's ll/sc loops); a released count of one runs the
// block's virtual 0xC with the block as a0.
void count_up(Runtime &rt, u32 address) { put(rt, address, word(rt, address) + 1u); }
void release_counted(Runtime &rt, AllegrexContext &ctx, u32 control) {
    if (control == 0u) return;
    const u32 old = word(rt, control + 8u);
    put(rt, control + 8u, old - 1u);
    if (old != 1u) return;
    ctx.gpr[2] = 1u;  // the sc's success flag
    ctx.gpr[3] = word(rt, control);
    (void)call_indirect(rt, ctx, word(rt, word(rt, control) + 0xCu), {control});
}

void release_string(Runtime &rt, AllegrexContext &ctx, u32 chars, u32 allocator) {
    const u32 rep = chars - 0xCu;
    if (rep == kEmptyRep) return;
    if (static_cast<s32>(call(rt, ctx, kExchangeAndAdd, {chars - 4u, 0xFFFFFFFFu})) > 0) return;
    (void)call(rt, ctx, kStringDestroy, {rep, allocator});
}

void func_088B0818(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    const u32 pair = ctx.gpr[6];
    GuestFrame frame(ctx, 0x50u);
    const u32 lock = self + 0x20u;
    (void)call(rt, ctx, kLock, {lock});
    if (word(rt, pair) != 0u) {
        (void)call(rt, ctx, kMakeString, {frame.at(4u), key, frame.at(2u)});
        const u32 found = call(rt, ctx, kLowerBound, {self + 8u, frame.at(4u)});
        bool insert = found == self + 0xCu;
        u32 node = found;
        if (!insert) {
            const u32 key_length = word(rt, word(rt, frame.at(4u)) - 0xCu);
            const u32 node_length = word(rt, word(rt, found + 0x10u) - 0xCu);
            put(rt, frame.at(8u), key_length);
            put(rt, frame.at(0xCu), node_length);
            const u32 shorter = node_length < key_length ? node_length : key_length;
            const s32 compared = static_cast<s32>(call(rt, ctx, kCompare, {word(rt, frame.at(4u)), word(rt, found + 0x10u), shorter}));
            insert = (compared != 0 ? compared : static_cast<s32>(key_length - node_length)) < 0;
        }
        if (insert) {
            (void)call(rt, ctx, kMakeEntry, {frame.at(0x10u), frame.at(4u)});
            put(rt, frame.at(0x14u), 0u);
            put(rt, frame.at(0x18u), 0u);
            node = call(rt, ctx, kInsert, {self + 8u, found, frame.at(0x10u)});
            release_counted(rt, ctx, word(rt, frame.at(0x18u)));
            release_string(rt, ctx, word(rt, frame.at(0x10u)), frame.at(1u));
        }
        const u32 control = word(rt, pair + 4u);
        const u32 object = word(rt, pair);
        if (control != 0u) count_up(rt, control + 8u);
        put(rt, node + 0x14u, object);
        if (control != 0u) count_up(rt, control + 8u);
        release_counted(rt, ctx, word(rt, node + 0x18u));
        put(rt, node + 0x18u, control);
        release_counted(rt, ctx, control);
        release_string(rt, ctx, word(rt, frame.at(4u)), frame.at(0u));
    }
    const GuestResult unlocked = call_guest(rt, ctx, kUnlock, {lock}, {});
    ctx.gpr[2] = unlocked.v0;
    ctx.gpr[3] = unlocked.v1;
    ctx.fpr[0] = unlocked.f0;
}

} // namespace
} // namespace big_088B0818
} // namespace gt::game

GT_DECOMP(0x088B0818u, gt::game::big_088B0818::func_088B0818, gt::ReturnKind::Word);
