// 0x0883ED54 (a0 = the result slot, a1 = argc, a2 = argv): an Adhoc native that draws random picks from a list of 64-bit keys.
// With argc < 2 it returns at once (v0 untouched). Otherwise argv[1] (virtual slot 0x3C) is the number of picks n, the result is
// an n-slot Array (0x08A98C1C, frame +8) and argv[0] is an Array of entries (slot 0x7C size m, slot 0x84 an element into a frame
// Ref). Each element becomes a (low, high) pair, collected in a 8 * m byte buffer (0x08B6461C):
//   * an element that is not a String (isKindOf 0x08A76F20 against the class of 0x08A6BF34): its virtual slot 0x50 answers the
//     pair in v0 / v1;
//   * a String element: its text (slot 0xC, into a std::string at sp + 0x10) must be non-empty, then argv[0]'s own text (slot 0xC
//     into sp + 0x14) goes to 0x08930170 (pair in v0 / v1; (-1, -1) = none). Both std::strings are released through
//     0x08B60804 / 0x08B8542C unless they are the shared empty rep 0x08D74FD0.
// A pair is kept unless both words are -1 (a low word of -1 alone is kept only when the high word is not -1 too). Then
// 0x0893156C(buffer, kept, picks (8 * n bytes), weights (4 * n bytes), n, 0) draws n pairs; on success slot i of the result array
// takes the object 0x0884CC18 builds from pair i and weight i. The three buffers are freed (0x08B61FC0) and the result array is
// assigned to a0. A null object reports the error 0x08A5BB7C and is dereferenced anyway, as the original does.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_0883ED54 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kNewArray = 0x08A98C1Cu;
constexpr u32 kAllocate = 0x08B6461Cu;
constexpr u32 kFree = 0x08B61FC0u;
constexpr u32 kStringClass = 0x08A6BF34u;      // () -> the String class
constexpr u32 kIsKindOf = 0x08A76F20u;
constexpr u32 kKeyOfName = 0x08930170u;        // (chars) -> (low, high)
constexpr u32 kDrawPicks = 0x0893156Cu;
constexpr u32 kNewPickObject = 0x0884CC18u;
constexpr u32 kRefAssign = 0x08A5BAD8u;
constexpr u32 kRefRelease = 0x08A5B9ECu;
constexpr u32 kNullError = 0x08A5BB7Cu;
constexpr u32 kExchangeAndAdd = 0x08B60804u;
constexpr u32 kStringRepDestroy = 0x08B8542Cu;
constexpr u32 kEmptyStringRep = 0x08D74FD0u;
constexpr u32 kNullText = 0x08C9BD48u;

struct Pair {
    u32 low;
    u32 high;
};

Pair call_pair(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return {result.v0, result.v1};
}
u32 call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    return call_pair(rt, ctx, target, arguments).low;
}

void report_null(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) call_keep(rt, ctx, kNullError, {kNullText});
}

// `lw v1, 0(object); lw v0, slot(v1); jalr v0`: the object is checked first, v0 / v1 hold the function and the table.
Pair call_slot(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    report_null(rt, ctx, object);
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + slot);
    ctx.gpr[3] = table;
    ctx.gpr[2] = method;
    return call_pair(rt, ctx, method, arguments);
}

// Release of a std::string whose characters pointer sits in the word at `slot`.
void release_string(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 flag) {
    const u32 characters = word(rt, slot);
    const u32 rep = characters - 0xCu;
    if (rep == kEmptyStringRep) return;
    if (static_cast<s32>(call_keep(rt, ctx, kExchangeAndAdd, {characters - 4u, 0xFFFFFFFFu})) > 0) return;
    call_keep(rt, ctx, kStringRepDestroy, {rep, flag});
}

void func_0883ED54(Runtime &rt, AllegrexContext &ctx) {
    const u32 result_slot = ctx.gpr[4];
    const s32 argc = static_cast<s32>(ctx.gpr[5]);
    const u32 argv = ctx.gpr[6];
    GuestFrame frame(ctx, 0x60u);
    if (argc < 2) return;

    const u32 picks_ref = frame.at(0x08u);
    const u32 pick_count = call_slot(rt, ctx, word(rt, argv + 4u), 0x3Cu, {word(rt, argv + 4u)}).low;
    call_keep(rt, ctx, kNewArray, {picks_ref, pick_count});
    const u32 source = word(rt, argv);
    const s32 size = static_cast<s32>(call_slot(rt, ctx, source, 0x7Cu, {source}).low);
    const u32 pairs = call_keep(rt, ctx, kAllocate, {static_cast<u32>(size) << 3});
    u32 kept = 0u;

    u32 cursor = pairs;
    for (s32 index = 0; index < size; ++index) {
        const u32 element_ref = frame.at(0x0Cu);
        const u32 list = word(rt, argv);
        call_slot(rt, ctx, list, 0x84u, {element_ref, list, static_cast<u32>(index)});
        u32 element = word(rt, element_ref);
        report_null(rt, ctx, element);
        const u32 string_class = call_keep(rt, ctx, kStringClass, {});
        Pair key{};
        if (call_keep(rt, ctx, kIsKindOf, {element, string_class}) == 0u) {
            element = word(rt, element_ref);
            key = call_slot(rt, ctx, element, 0x50u, {element});
        } else {
            element = word(rt, element_ref);
            const u32 text_ref = frame.at(0x10u);
            call_slot(rt, ctx, element, 0x0Cu, {text_ref, element});
            key = {0xFFFFFFFFu, 0xFFFFFFFFu};
            if (word(rt, word(rt, text_ref) - 0xCu) != 0u) {
                const u32 owner = word(rt, argv);
                const u32 owner_text_ref = frame.at(0x14u);
                call_slot(rt, ctx, owner, 0x0Cu, {owner_text_ref, owner});
                key = call_pair(rt, ctx, kKeyOfName, {word(rt, owner_text_ref)});
                release_string(rt, ctx, owner_text_ref, frame.at(1u));
            }
            release_string(rt, ctx, text_ref, frame.at(0u));
        }
        if (key.low != 0xFFFFFFFFu || key.high != 0xFFFFFFFFu) {
            put(rt, cursor, key.low);
            put(rt, cursor + 4u, key.high);
            cursor += 8u;
            ++kept;
        }
        call_keep(rt, ctx, kRefRelease, {element_ref});
    }

    const u32 count = static_cast<u32>(pick_count);
    const u32 chosen = call_keep(rt, ctx, kAllocate, {count << 3});
    const u32 weights = call_keep(rt, ctx, kAllocate, {count << 2});
    const u32 drawn = call_keep(rt, ctx, kDrawPicks, {pairs, kept, chosen, weights, count, 0u});
    if (drawn != 0u) {
        for (s32 index = 0; index < static_cast<s32>(count); ++index) {
            const u32 array = word(rt, picks_ref);
            const u32 slot = word(rt, array + 0x14u) + 4u * static_cast<u32>(index);
            const u32 object_ref = frame.at(0x04u);
            call_keep(rt, ctx, kNewPickObject,
                      {object_ref, 0u, word(rt, chosen + 8u * static_cast<u32>(index)),
                       word(rt, chosen + 8u * static_cast<u32>(index) + 4u), word(rt, weights + 4u * static_cast<u32>(index))});
            if (slot != object_ref) call_keep(rt, ctx, kRefAssign, {slot, word(rt, object_ref)});
            call_keep(rt, ctx, kRefRelease, {object_ref});
        }
    }
    if (weights != 0u) call_keep(rt, ctx, kFree, {weights});
    if (chosen != 0u) call_keep(rt, ctx, kFree, {chosen});
    if (pairs != 0u) call_keep(rt, ctx, kFree, {pairs});
    if (result_slot != picks_ref) call_keep(rt, ctx, kRefAssign, {result_slot, word(rt, picks_ref)});
    call_keep(rt, ctx, kRefRelease, {picks_ref});
}

} // namespace
} // namespace big_0883ED54
} // namespace gt::game

GT_DECOMP(0x0883ED54u, gt::game::big_0883ED54::func_0883ED54, gt::ReturnKind::Word);
