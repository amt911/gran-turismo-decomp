// Big function 0x08B1E618 (a0 = key C string, a1 = value C string or null): the global string table at 0x08D68AE8
// (an ordered map from strings to strings, header node 0x08D68AEC, node count at +0x14), under the mutex at 0x08D68B00.
//   * value given: the key's entry is found (0x08C4EF88) and, when absent, inserted (0x08C4ECB0, with an empty value);
//     the entry's value is then assigned the value text (0x08C74DD8).
//   * value null: the key's entry, if there is one (0x08C4E950), is unlinked (0x08B5F444), its value and key strings
//     are released, the node freed (0x08B64654) and the count lowered.
// A string's data pointer points 0xC bytes into its representation (length at -0xC, reference count at -4); the shared
// empty representation is at 0x08D77498. v0 is the unlock's.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08B1E618 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

constexpr u32 kLock = 0x08B344E0u;
constexpr u32 kUnlock = 0x08B3457Cu;
constexpr u32 kMutex = 0x08D68B00u;
constexpr u32 kTable = 0x08D68AE8u;
constexpr u32 kEnd = 0x08D68AECu;
constexpr u32 kEmptyRep = 0x08D77498u;
constexpr u32 kMakeString = 0x08C74A68u;   // (string, C string, tag)
constexpr u32 kCopyString = 0x08C7464Cu;   // (string, string)
constexpr u32 kFind = 0x08C4EF88u;
constexpr u32 kInsert = 0x08C4ECB0u;
constexpr u32 kFindExact = 0x08C4E950u;
constexpr u32 kUnlink = 0x08B5F444u;
constexpr u32 kCompare = 0x08B36170u;
constexpr u32 kStringLength = 0x08B35F60u;
constexpr u32 kAssign = 0x08C74DD8u;
constexpr u32 kCountDown = 0x08B60804u;
constexpr u32 kFreeRep = 0x08C74884u;
constexpr u32 kFreeNode = 0x08B64654u;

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

// Drops the reference a string's data pointer holds on its representation, freeing it when it was the last one.
void release(Runtime &rt, AllegrexContext &ctx, u32 string, u32 scratch) {
    const u32 data = word(rt, string);
    const u32 rep = data - 0xCu;
    if (rep == kEmptyRep) return;
    if (static_cast<std::int32_t>(call_set(rt, ctx, kCountDown, {data - 4u, 0xFFFFFFFFu})) > 0) return;
    call_set(rt, ctx, kFreeRep, {rep, scratch});
}

void func_08B1E618(Runtime &rt, AllegrexContext &ctx) {
    const u32 key = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    GuestFrame frame(ctx, 0x60u);
    const u32 key_string = frame.at(0x14u);

    call_set(rt, ctx, kLock, {kMutex});
    call_set(rt, ctx, kMakeString, {key_string, key, frame.at(0xAu)});

    if (value == 0u) {
        const u32 found = call_set(rt, ctx, kFindExact, {kTable, key_string});
        if (found != kEnd) {
            const u32 node = call_set(rt, ctx, kUnlink, {found, kEnd});
            release(rt, ctx, node + 0x14u, frame.at(2u));
            release(rt, ctx, node + 0x10u, frame.at(1u));
            call_set(rt, ctx, kFreeNode, {node});
            put(rt, kTable + 0x14u, word(rt, kTable + 0x14u) - 1u);
        }
        release(rt, ctx, key_string, frame.at(0u));
        call_set(rt, ctx, kUnlock, {kMutex});
        return;
    }

    const u32 value_string = frame.at(0x18u);
    const u32 lookup = frame.at(0x10u);
    call_set(rt, ctx, kMakeString, {value_string, value, frame.at(9u)});
    call_set(rt, ctx, kMakeString, {lookup, key, frame.at(8u)});
    const u32 hint = call_set(rt, ctx, kFind, {kTable, lookup});
    u32 node = 0u;
    bool present = false;
    if (hint != kEnd) {
        node = hint;
        const std::uint32_t key_data = word(rt, lookup);
        const u32 key_length = word(rt, key_data - 0xCu);
        const u32 node_length = word(rt, word(rt, hint + 0x10u) - 0xCu);
        put(rt, frame.at(0x1Cu), key_length);
        put(rt, frame.at(0x20u), node_length);
        const u32 shortest = node_length < key_length ? node_length : key_length;
        std::int32_t order = static_cast<std::int32_t>(key_length - node_length);
        const u32 compared = call_set(rt, ctx, kCompare, {key_data, word(rt, hint + 0x10u), shortest});
        if (compared != 0u) order = static_cast<std::int32_t>(compared);
        present = order >= 0;
    }
    if (!present) {
        const u32 pair = frame.at(0x24u);
        const u32 empty = frame.at(0xCu);
        put(rt, empty, kEmptyRep + 0xCu);
        call_set(rt, ctx, kCopyString, {pair, lookup});
        call_set(rt, ctx, kCopyString, {frame.at(0x28u), empty});
        node = call_set(rt, ctx, kInsert, {kTable, hint, pair});
        release(rt, ctx, frame.at(0x28u), frame.at(7u));
        release(rt, ctx, pair, frame.at(6u));
        release(rt, ctx, empty, frame.at(5u));
    }
    const u32 length = call_set(rt, ctx, kStringLength, {value});
    call_set(rt, ctx, kAssign, {node + 0x14u, value, length});
    release(rt, ctx, lookup, frame.at(4u));
    release(rt, ctx, value_string, frame.at(3u));
    release(rt, ctx, key_string, frame.at(0u));
    call_set(rt, ctx, kUnlock, {kMutex});
}

} // namespace
} // namespace big_08B1E618
} // namespace gt::game

#define BIG08B1E618(address, name, kind) GT_DECOMP(address, gt::game::big_08B1E618::name, gt::ReturnKind::kind)
BIG08B1E618(0x08B1E618u, func_08B1E618, Word);
