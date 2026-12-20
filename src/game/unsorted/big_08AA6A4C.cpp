// Big function 0x08AA6A4C (a0 = a serialized "string list" writer): writes a std::map<?, std::string>'s strings as a counted list.
//   * the map header sits at a0 + 8 (a0 + 0x10 is its leftmost node, a0 + 0x18 its element count n), the output stream object is
//     the word at a0 + 0 (its virtual slot 0x10C writes a byte run, reached through 0x08AA5D2C), and a0 + 0x1C is a
//     std::vector<std::string> (begin +0x1C, end +0x20) used as the staging list;
//   * 0x08AA5E90(a0, n) writes the count as a variable-length integer; with n == 0 that is all;
//   * otherwise the vector is resized to n strings: 0x08C311E0 erases the tail when it is longer (erase(begin + n, end)), else
//     0x08C30F28 appends n - size empty copies (an empty std::string, characters 0x08D74FDC, on the frame at +4, released again);
//   * every map node (in order, 0x08B5F100) assigns its string (+0x10) to the vector slot its index (+0x14) names (0x08B855E0);
//   * then each of the n strings is written by 0x08AA6178(a0, &vector[i]) (length as a varint, then its bytes).
// The result is the last call's v0, as the original's tail calls leave it.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08AA6A4C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kWriteVarint = 0x08AA5E90u;      // (writer, value)
constexpr u32 kWriteString = 0x08AA6178u;      // (writer, std::string *)
constexpr u32 kVectorErase = 0x08C311E0u;      // (vector, first, last)
constexpr u32 kVectorInsertFill = 0x08C30F28u; // (vector, position, count, value *)
constexpr u32 kStringAssign = 0x08B855E0u;     // (dst *, src *)
constexpr u32 kNodeNext = 0x08B5F100u;
constexpr u32 kExchangeAndAdd = 0x08B60804u;
constexpr u32 kStringRepDestroy = 0x08B8542Cu;
constexpr u32 kEmptyStringRep = 0x08D74FD0u;

u32 call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

void func_08AA6A4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 writer = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    const u32 header = writer + 8u;
    const u32 count = word(rt, writer + 0x18u);
    u32 node = word(rt, writer + 0x10u);
    const u32 vector = writer + 0x1Cu;

    call_keep(rt, ctx, kWriteVarint, {writer, count});
    if (count == 0u) return;

    const u32 empty_slot = frame.at(4u);
    const u32 first = word(rt, vector);
    const u32 size = static_cast<u32>(static_cast<s32>(word(rt, vector + 4u) - first) >> 2);
    put(rt, empty_slot, kEmptyStringRep + 0xCu);
    if (count < size) {
        call_keep(rt, ctx, kVectorErase, {vector, first + (count << 2), word(rt, vector + 4u)});
    } else {
        call_keep(rt, ctx, kVectorInsertFill, {vector, word(rt, vector + 4u), count - size, empty_slot});
    }

    const u32 characters = word(rt, empty_slot);
    const u32 rep = characters - 0xCu;
    if (rep != kEmptyStringRep) {
        if (static_cast<s32>(call_keep(rt, ctx, kExchangeAndAdd, {characters - 4u, 0xFFFFFFFFu})) <= 0) {
            call_keep(rt, ctx, kStringRepDestroy, {rep, frame.at(0u)});
        }
    }

    while (node != header) {
        const u32 destination = word(rt, vector) + (word(rt, node + 0x14u) << 2);
        call_keep(rt, ctx, kStringAssign, {destination, node + 0x10u});
        node = call_keep(rt, ctx, kNodeNext, {node});
    }

    u32 index = 0u;
    do {
        call_keep(rt, ctx, kWriteString, {writer, (index << 2) + word(rt, vector)});
        ++index;
    } while (index != count);
}

} // namespace
} // namespace big_08AA6A4C
} // namespace gt::game

GT_DECOMP(0x08AA6A4Cu, gt::game::big_08AA6A4C::func_08AA6A4C, gt::ReturnKind::Word);
