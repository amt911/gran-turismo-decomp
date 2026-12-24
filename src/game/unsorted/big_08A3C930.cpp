// 0x08A3C930 (520 bytes): an Adhoc native taking up to three arguments (argc = a2, argv = a3; each argv
// entry is one word, the Adhoc object pointer). a0 is the result holder, a1 the Ref that holds `self`.
//
// The original, step by step (tools/disasm, read in this order):
//   * self is cast first: 0x08A3A9D0 copies the Adhoc holder 0x08CF6ED8 into the local std::string-like
//     slot at frame+0xC and checks `self` against its class (0x08A3A924); the word it returns is kept at
//     frame+0x8. If the cast gives no object, the error reporter 0x08A5BB7C is called (a no-op here);
//   * the cast object (frame+0xC, its word 0) is read: 0x08A3A318 returns its byte flag at +0x24 (kept
//     in s4), 0x08A3A320 its float at +0x20 (kept in $f20). A missing object is reported the same way;
//   * argc selects the arguments: 1 reads argv[0] only; 2 reads argv[1] (its vtable slot 0x30 gives a byte,
//     kept in s4 after masking) and then argv[0]; 3 reads argv[2] first (its vtable slot 0x54 gives a float,
//     kept in $f20), then argv[1] and argv[0]; any other argc skips to the cleanup;
//   * for argc 1..3 argv[0] (null is an error) is printed through its vtable slot 0x0C into the frame's
//     +0x4 string, which is assigned to the +0x8 string (0x08B855E0 operator=), the +0x4 string is released
//     (0x08B60804 exchange-and-add, then 0x08B8542C _M_destroy on the empty-rep check), and 0x08A3A520 is
//     called with (cast object, the +0x8 string's characters, s4) and $f12 = $f20;
//   * the cast slot at frame+0xC is released (0x08A5B9EC), the +0x8 string is released the same way, and
//     the function returns the last call's v0 (the epilogue restores s0-s6, ra and $f20).
//
// Every std::string is the libstdc++ copy-on-write one: the characters at rep+0xC, the rep's size at
// chars-0xC, capacity at chars-8, the "shared" count at chars-4. The empty rep is 0x08D74FD0.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A3C930 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kCastSelf = 0x08A3A9D0u;       // (out, self-ref): copies the holder, casts self
constexpr u32 kFlagOf = 0x08A3A318u;         // (obj) -> byte at +0x24
constexpr u32 kFloatOf = 0x08A3A320u;        // (obj) -> float at +0x20 (in $f0)
constexpr u32 kStoreValues = 0x08A3A520u;    // (obj, text chars, flag; $f12 = float)
constexpr u32 kReleaseHolder = 0x08A5B9ECu;  // (slot *): releases the holder's object
constexpr u32 kReport = 0x08A5BB7Cu;         // error reporter (returns at once)
constexpr u32 kStringAssign = 0x08B855E0u;   // std::string::operator=(this, src)
constexpr u32 kExchangeAndAdd = 0x08B60804u; // __exchange_and_add(int *, int)
constexpr u32 kStringRepDestroy = 0x08B8542Cu;  // _Rep::_M_destroy(rep *, allocator &)
constexpr u32 kEmptyRep = 0x08D74FD0u;
constexpr u32 kErrorClassCast = 0x08CAD544u;   // the report text for a missing cast object
constexpr u32 kErrorArgument = 0x08CAD518u;    // the report text for a missing argument

// Frame slots (offsets into the original's 0x40-byte frame).
constexpr u32 kCastOut = 0x0Cu;   // s6: the cast's output (std::string-like)
constexpr u32 kTextOut = 0x04u;   // toString of argv[0]
constexpr u32 kTextCopy = 0x08u;  // the copy that is handed to kStoreValues

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

s32 signed_of(u32 value) { return static_cast<s32>(value); }

// The float result of a call (vtable slot 0x54 and kFloatOf) and the call's own v0.
float call_for_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.fpr[0] = result.f0;
    return result.f0;
}

void release_string(Runtime &rt, AllegrexContext &ctx, GuestFrame &frame, u32 string_slot, u32 alloc_offset) {
    const u32 chars = word(rt, string_slot);
    const u32 rep = chars - 0xCu;
    if (rep == kEmptyRep) return;
    const s32 old = signed_of(call(rt, ctx, kExchangeAndAdd, {chars - 4u, 0xFFFFFFFFu}));
    if (old > 0) return;
    (void)call(rt, ctx, kStringRepDestroy, {rep, frame.at(alloc_offset)});
}

} // namespace

void func_08A3C930(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    // The prologue's saves, reloaded by the epilogue (a callee can change them).
    put(rt, frame.at(0x2Cu), ctx.gpr[31]);
    for (u32 i = 0u; i < 7u; ++i) put(rt, frame.at(0x28u - 4u * i), ctx.gpr[22u - i]);
    put(rt, frame.at(0x30u), std::bit_cast<u32>(ctx.fpr[20]));

    const u32 self_ref = ctx.gpr[5];
    const u32 argc = ctx.gpr[6];
    const u32 argv = ctx.gpr[7];
    const u32 cast_out = frame.at(kCastOut);

    // Cast self: the copy of the holder goes to cast_out; frame+0x8 holds the empty string (the delay slot).
    put(rt, frame.at(kTextCopy), 0x08D74FDCu);  // the jal's delay slot runs first: the empty string's chars
    (void)call(rt, ctx, kCastSelf, {cast_out, self_ref});
    u32 object = word(rt, cast_out);
    if (object == 0u) (void)call(rt, ctx, kReport, {kErrorClassCast});
    object = word(rt, cast_out);

    const u32 cast_obj = object;
    const u32 flag = call(rt, ctx, kFlagOf, {cast_obj});
    u32 s4 = flag;
    if (cast_obj == 0u) (void)call(rt, ctx, kReport, {kErrorClassCast});
    float f20 = call_for_float(rt, ctx, kFloatOf, {cast_obj});

    u32 s1 = 0u;
    if (argc == 3u) {
        // argv[2] gives the float ($f20) through slot 0x54.
        u32 arg2 = word(rt, argv + 8u);
        if (arg2 == 0u) (void)call(rt, ctx, kReport, {kErrorArgument});
        f20 = call_for_float(rt, ctx, word(rt, word(rt, arg2) + 0x54u), {arg2});
    }

    const bool through_argv1 = argc == 2u || argc == 3u;
    if (through_argv1) {
        // argv[1] gives the byte (slot 0x30), masked into s4.
        u32 arg1 = word(rt, argv + 4u);
        if (arg1 == 0u) (void)call(rt, ctx, kReport, {kErrorArgument});
        const u32 byte = call(rt, ctx, word(rt, word(rt, arg1) + 0x30u), {arg1});
        s4 = byte & 0xFFu;
    }

    if (argc == 1u || through_argv1) {
        s1 = word(rt, argv);  // argv[0]: the printed value
        if (s1 == 0u) (void)call(rt, ctx, kReport, {kErrorArgument});
        const u32 method = word(rt, word(rt, s1) + 0x0Cu);
        const u32 text_out = frame.at(kTextOut);
        (void)call(rt, ctx, method, {text_out, s1});
        const u32 copy = frame.at(kTextCopy);
        (void)call(rt, ctx, kStringAssign, {copy, text_out});
        release_string(rt, ctx, frame, text_out, 0x01u);

        // The stored values: the cast object, the copy's characters, s4 and $f20 (as $f12).
        u32 target = word(rt, cast_out);
        if (target == 0u) (void)call(rt, ctx, kReport, {kErrorClassCast});
        target = word(rt, cast_out);
        const GuestResult stored = call_guest(rt, ctx, kStoreValues, {target, word(rt, copy), s4}, {f20});
        ctx.gpr[2] = stored.v0;
        ctx.fpr[0] = stored.f0;
    }

    // Release the cast slot and the copy.
    (void)call(rt, ctx, kReleaseHolder, {cast_out});
    release_string(rt, ctx, frame, frame.at(kTextCopy), 0x00u);

    // Epilogue: the saves are put back as the original's epilogue restores them.
    ctx.gpr[31] = word(rt, frame.at(0x2Cu));
    for (u32 i = 0u; i < 7u; ++i) ctx.gpr[22u - i] = word(rt, frame.at(0x28u - 4u * i));
    ctx.fpr[20] = std::bit_cast<float>(word(rt, frame.at(0x30u)));
}

} // namespace big_08A3C930
} // namespace gt::game

#define MAIN_08A3C930(address, name, kind) GT_DECOMP(address, gt::game::big_08A3C930::name, gt::ReturnKind::kind)
MAIN_08A3C930(0x08A3C930u, func_08A3C930, Word);
