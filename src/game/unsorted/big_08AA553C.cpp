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

void func_08AA553C(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = ctx.gpr[4];
    const u32 base_string = ctx.gpr[5];
    const u32 path_string = ctx.gpr[6];
    GuestFrame frame(ctx, 0xC20u);
    const u32 base = frame.at(1u);       // s1: the canonical base
    const u32 path = frame.at(0x401u);   // s0: the canonical path
    const u32 out = frame.at(0x801u);    // the answer under construction

    ctx.gpr[2] = result;
    if (word(rt, word(rt, path_string) - 0xCu) == 0u || call_set(rt, ctx, kIsAbsolute, {path_string}).v0 == 0u) {
        (void)call_set(rt, ctx, kCopyString, {result, path_string});
        ctx.gpr[2] = result;
        return;
    }
    (void)call_set(rt, ctx, kCanonicalise, {base, word(rt, base_string)});
    (void)call_set(rt, ctx, kCanonicalise, {path, word(rt, path_string)});

    // The answer is written at `write`; the string goes out through `finish` (a trailing '/' is dropped).
    u32 write = out;
    const auto finish = [&]() {
        if (out < write && byte_at(rt, write - 1u) == '/') --write;
        put_byte(rt, write, 0u);
        (void)call_set(rt, ctx, kStringFromCString, {result, out, frame.at(0u)});
        ctx.gpr[2] = result;
    };
    // The path's characters from `from` up to its end, appended to the answer.
    const auto append = [&](u32 from) {
        while (byte_at(rt, from) != 0u) put_byte(rt, write++, byte_at(rt, from++));
    };

    if (byte_at(rt, path) == 0u) {
        put_byte(rt, out, 0u);
        (void)call_set(rt, ctx, kStringFromCString, {result, out, frame.at(0u)});
        ctx.gpr[2] = result;
        return;
    }
    if (byte_at(rt, base) != byte_at(rt, path) && byte_at(rt, base) != 0u) {
        append(path);
        finish();
        return;
    }

    u32 common = 0u;      // t0: the index of the last '/' inside the common prefix
    u32 base_at = base;   // a0: where the scan of the base stopped
    u32 path_at = path;   // a3: where the scan of the path stopped
    bool base_ended = false;
    if (byte_at(rt, base) == 0u) {
        base_ended = true;   // an empty base: nothing in common
    } else {
        for (u32 i = 0u;; ++i) {
            if (byte_at(rt, base + i) == '/') common = i;
            base_at = base + i + 1u;
            path_at = path + i + 1u;
            if (byte_at(rt, base_at) == 0u) {
                base_ended = true;
                break;
            }
            if (byte_at(rt, path_at) == 0u || byte_at(rt, path_at) != byte_at(rt, base_at)) break;
        }
    }

    if (base_ended) {
        // The base is used up: what is left of the path, from its next '/'.
        const u32 next = byte_at(rt, path_at);
        if (next == 0u) {
            put_byte(rt, write++, '.');
            append(path_at);
            finish();
            return;
        }
        u32 from = path_at;
        if (next != '/') from = path + common;
        if (base < base_at) ++from;
        append(from);
        finish();
        return;
    }

    if (static_cast<s32>(common) <= 0) {
        // No directory in common: the rest of the path from the first difference.
        append(path_at);
        finish();
        return;
    }

    // One "../" for every component of the base below the common directory.
    u32 scan = base_at;
    for (u32 c = byte_at(rt, scan); c != 0u; c = byte_at(rt, scan)) {
        ++scan;
        if (c == '/') continue;
        while (byte_at(rt, scan) != '/' && byte_at(rt, scan) != 0u) ++scan;
        put_byte(rt, write + 1u, '.');
        put_byte(rt, write + 2u, '/');
        put_byte(rt, write, '.');
        write += 3u;
    }
    if (out < write && byte_at(rt, write - 1u) == '/') --write;
    const bool path_rest = byte_at(rt, path_at) != 0u;
    if (path_rest) append(path + common);
    finish();
}

} // namespace big_08AA553C
} // namespace gt::game

GT_DECOMP(0x08AA553Cu, gt::game::big_08AA553C::func_08AA553C, gt::ReturnKind::Word);
