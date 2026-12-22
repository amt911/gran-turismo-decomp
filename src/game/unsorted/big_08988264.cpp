// Big function 0x08988264 (a0 = the table owner: word +4 = a std::string key, word +0xC = where the halfword result goes;
// a1 = the lookup object). Copies the key string, builds the std::string "digit" (0x08CA3960), compares the two with
// 0x08B36170 (length difference when the common part is equal) and releases both. When they are equal it asks
// 0x08987A74(a1, &entry) twice (entry starts as the empty string's characters); when the second answer is 0x101 the
// halfword 0x08985D80(entry) is stored at *(a0 + 0xC). 0x0898682C(a1, 1) closes the lookup and the entry string is
// released. v0 is the last call's. (libstdc++ copy-on-write strings: length at chars-0xC, shared count at chars-4.)
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08988264 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kEmptyStringRep = 0x08D74FD0u;    // the shared empty rep
constexpr u32 kStringCopy = 0x08B88F44u;        // std::string(out, const string &)
constexpr u32 kStringFromCString = 0x08B85EB8u; // std::string(out, const char *, const allocator &)
constexpr u32 kMemcmp = 0x08B36170u;
constexpr u32 kExchangeAndAdd = 0x08B60804u;    // __exchange_and_add(int *, int)
constexpr u32 kStringRepDestroy = 0x08B8542Cu;  // _Rep::_M_destroy(rep *, const allocator &)
constexpr u32 kText = 0x08CA3960u;              // "digit"
constexpr u32 kFind = 0x08987A74u;
constexpr u32 kValue = 0x08985D80u;
constexpr u32 kClose = 0x0898682Cu;

// A guest call as the compiler issues it: v0 / v1 / f0 keep the callee's values.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// The string's reference drop: the rep is destroyed when the shared count goes to zero or below (never the empty rep).
void release(Runtime &rt, AllegrexContext &ctx, u32 chars, u32 allocator_slot) {
    const u32 rep = chars - 0xCu;
    if (rep == kEmptyStringRep) return;
    if (static_cast<s32>(call_full(rt, ctx, kExchangeAndAdd, {chars - 4u, 0xFFFFFFFFu}).v0) <= 0)
        call_full(rt, ctx, kStringRepDestroy, {rep, allocator_slot});
}

void func_08988264(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 lookup = ctx.gpr[5];
    GuestFrame frame(ctx, 0x40u);
    call_full(rt, ctx, kStringCopy, {frame.at(0x8u), self + 4u});
    call_full(rt, ctx, kStringFromCString, {frame.at(0x4u), kText, frame.at(0x3u)});

    const u32 key = word(rt, frame.at(0x8u));
    const u32 text = word(rt, frame.at(0x4u));
    const u32 key_length = word(rt, key - 0xCu);
    const u32 text_length = word(rt, text - 0xCu);
    put(rt, frame.at(0xCu), key_length);
    put(rt, frame.at(0x10u), text_length);
    const u32 shorter = text_length < key_length ? frame.at(0x10u) : frame.at(0xCu);
    u32 difference = key_length - text_length;
    const u32 compared = call_full(rt, ctx, kMemcmp, {key, text, word(rt, shorter), key_length}).v0;
    if (compared != 0u) difference = compared;
    release(rt, ctx, text, frame.at(0x2u));
    release(rt, ctx, word(rt, frame.at(0x8u)), frame.at(0x1u));
    if (difference != 0u) return;

    put(rt, frame.at(0x14u), kEmptyStringRep + 0xCu);
    call_full(rt, ctx, kFind, {lookup, frame.at(0x14u)});
    const u32 found = call_full(rt, ctx, kFind, {lookup, frame.at(0x14u)}).v0;
    if (found == 0x101u) {
        const u32 entry = word(rt, frame.at(0x14u));
        const u32 dst = word(rt, self + 0xCu);
        const u32 value = call_full(rt, ctx, kValue, {entry}).v0;
        put_half(rt, dst, value);
    }
    call_full(rt, ctx, kClose, {lookup, 1u});
    release(rt, ctx, word(rt, frame.at(0x14u)), frame.at(0x0u));
}

} // namespace
} // namespace big_08988264
} // namespace gt::game

GT_DECOMP(0x08988264u, gt::game::big_08988264::func_08988264, gt::ReturnKind::Word);
