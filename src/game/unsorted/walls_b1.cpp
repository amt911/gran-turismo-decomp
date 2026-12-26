// Two functions behind Sony imports that block or have side effects (IoFileMgr, sceMpeg, scePsmf). Every import call passes
// the argument registers the original sets, in the original's order. Hand-written from `tools.disasm`.
//
// 0x08B122C4 (a0 = directory path): the recursive size of a directory tree in bytes, each file rounded up to 512. v0:v1 = the
// 64-bit total, or the sign-extended error of sceIoDopen / sceIoDread / a recursive call.
//
// 0x08ACDEF0 (a0 = movie player, a1, a2 = what the file open takes): opens a PSMF movie, sets up the ringbuffer, the Mpeg
// handle, the header copy and one stream record per video / audio stream. v0 = 1 on success and when the file does not open;
// every later failure runs 0x08ACDD14 (teardown) and returns its v0.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace walls_b1 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest `jal`: v0 / v1 / f0 afterwards are the callee's.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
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

u32 call(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    return call_full(rt, ctx, address, arguments).v0;
}

// ---------------------------------------------------------------------------------------------------------------------------
// 0x08B122C4

constexpr u32 kIoDopen = 0x08C7A850u;
constexpr u32 kIoDread = 0x08C7A858u;
constexpr u32 kIoDclose = 0x08C7A860u;
constexpr u32 kStringCompare = 0x08B35FD8u;
constexpr u32 kStringLength = 0x08B35F60u;
constexpr u32 kAllocate = 0x08B2B5E0u;
constexpr u32 kFree = 0x08B35254u;
constexpr u32 kStringAppendPath = 0x08B23928u;
constexpr u32 kStringAppendName = 0x08B23A70u;
constexpr u32 kDirectorySize = 0x08B122C4u;
constexpr u32 kDot = 0x08CB4B58u;
constexpr u32 kDotDot = 0x08CB4B5Cu;
constexpr u32 kModeMask = 0xF000u;
constexpr u32 kModeDirectory = 0x1000u;
constexpr u32 kModeFile = 0x2000u;

// ---------------------------------------------------------------------------------------------------------------------------
// 0x08ACDEF0

constexpr u32 kInitFile = 0x08B0CE58u;
constexpr u32 kTeardown = 0x08ACDD14u;
constexpr u32 kOpenFile = 0x08B0C9ACu;
constexpr u32 kReadFile = 0x08B0C650u;
constexpr u32 kAllocateAligned = 0x08B35840u;
constexpr u32 kMalloc = 0x08B35DA0u;
constexpr u32 kAllocateAlignedChecked = 0x08B2B4D8u;
constexpr u32 kRingbufferCallback = 0x08ACCDB4u;

// Import stubs.
constexpr u32 kPsmfVerify = 0x08C7AF88u;                  // (data)
constexpr u32 kRingbufferQueryMemSize = 0x08C7ADC8u;      // (packets)
constexpr u32 kRingbufferConstruct = 0x08C7AD40u;         // (ring, packets, data, size, callback, parameter)
constexpr u32 kMpegQueryMemSize = 0x08C7ADB8u;            // (mode)
constexpr u32 kMpegCreate = 0x08C7ADD0u;                  // (mpeg, data, size, ring, width, mode, ddr top)
constexpr u32 kMpegAvcDecodeMode = 0x08C7AD90u;           // (mpeg, mode)
constexpr u32 kMpegQueryStreamOffset = 0x08C7AD38u;       // (mpeg, header, offset out)
constexpr u32 kMpegQueryStreamSize = 0x08C7AD68u;         // (header, size out)
constexpr u32 kPsmfQueryStreamOffset = 0x08C7AF98u;       // (header, offset out)
constexpr u32 kPsmfQueryStreamSize = 0x08C7AFB8u;         // (header, size out)
constexpr u32 kPsmfSet = 0x08C7AFD0u;                     // (psmf, data)
constexpr u32 kPsmfQueryE1283895 = 0x08C7AFE0u;           // (psmf)
constexpr u32 kPsmfStartTime = 0x08C7AFA8u;               // (psmf, out)
constexpr u32 kPsmfEndTime = 0x08C7AFC8u;                 // (psmf, out)
constexpr u32 kPsmfSpecificStreamCount = 0x08C7AFA0u;     // (psmf, type)
constexpr u32 kPsmfSpecifyStream = 0x08C7AF90u;           // (psmf, index)
constexpr u32 kPsmfCurrentStreamType = 0x08C7AFD8u;       // (psmf, type out, channel out)
constexpr u32 kPsmfCheckEpMap = 0x08C7AFC0u;              // (psmf)
constexpr u32 kPsmfVideoInfo = 0x08C7AF80u;               // (psmf, info out)
constexpr u32 kMpegRegistStream = 0x08C7AD48u;            // (mpeg, type, channel)
constexpr u32 kMpegMallocAvcEsBuf = 0x08C7AD98u;          // (mpeg)
constexpr u32 kMpegInitAu = 0x08C7AD30u;                  // (mpeg, es buffer, au)
constexpr u32 kMpegQueryAtracEsSize = 0x08C7ADE0u;        // (mpeg, es size out, out size out)
constexpr u32 kMpegQueryPcmEsSize = 0x08C7ADB0u;          // (mpeg, es size out, out size out)

constexpr u32 kHeaderSize = 0x800u;

}  // namespace
}  // namespace walls_b1
}  // namespace gt::game

