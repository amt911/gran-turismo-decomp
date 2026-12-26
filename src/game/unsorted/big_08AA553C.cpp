// Big function 0x08AA553C (written by hand from the asm; allocation is reachable in the synthetic scene).
//
// a0 = the std::string to construct (the result), a1 = the base directory (a std::string), a2 = the path (a
// std::string). The relative path from the base to the path:
//   * an empty path, or one that is not absolute (0x08AA43CC: a leading '/' or `letters:/`), is copied unchanged
//     (0x08B88F44);
//   * otherwise both are canonicalised into 1 KiB frame buffers (0x08AA4C64): base at sp+1, path at sp+0x401, and the
//     answer is assembled at sp+0x801 and turned into a std::string by 0x08B85EB8;
//   * the common prefix of the two buffers is scanned; its last '/' is the index `common`. If there is no common first
//     byte the path is copied whole; if the base is used up first the rest of the path follows its last '/'; if the
//     base has more directories below the common one, one "../" is written for each (a trailing '/' is removed), then
//     the path's remainder from `common` (its '/') is appended. A path equal to the base answers ".".
// v0 = the result string.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08AA553C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kCopyString = 0x08B88F44u;     // std::string(out, const string &)
constexpr u32 kStringFromCString = 0x08B85EB8u;  // std::string(out, const char *, const allocator &)
constexpr u32 kIsAbsolute = 0x08AA43CCu;
constexpr u32 kCanonicalise = 0x08AA4C64u;   // (buffer, const char *)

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

u32 byte_at(Runtime &rt, u32 address) { return static_cast<u32>(static_cast<std::int8_t>(rt.memory().load8(address))); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

} // namespace

} // namespace big_08AA553C
} // namespace gt::game

