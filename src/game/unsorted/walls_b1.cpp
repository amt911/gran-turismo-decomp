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

void func_08B122C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 path = ctx.gpr[4];
    GuestFrame frame(ctx, 0x1B0u);
    const u32 sp = ctx.gpr[29];
    const u32 text = sp;              // {buffer, capacity, length}
    const u32 entry = sp + 0x10u;     // SceIoDirent
    const u32 name = sp + 0x68u;      // entry.d_name
    put(rt, sp + 0x170u, path);
    const s32 fd = static_cast<s32>(call(rt, ctx, kIoDopen, {path}));
    if (fd < 0) {
        ctx.gpr[2] = static_cast<u32>(fd);
        ctx.gpr[3] = static_cast<u32>(fd >> 31);
        return;
    }
    u32 total_low = 0u;
    u32 total_high = 0u;
    s32 status = 0;
    while (true) {
        status = static_cast<s32>(call(rt, ctx, kIoDread, {static_cast<u32>(fd), entry}));
        if (status <= 0) break;
        const u32 mode = word(rt, entry) & kModeMask;
        if (mode == kModeDirectory) {
            if (call(rt, ctx, kStringCompare, {name, kDot}) == 0u) continue;
            if (call(rt, ctx, kStringCompare, {name, kDotDot}) == 0u) continue;
            const u32 path_length = call(rt, ctx, kStringLength, {word(rt, sp + 0x170u)});
            const u32 name_length = call(rt, ctx, kStringLength, {name});
            const u32 capacity = path_length + name_length + 4u;
            const u32 buffer = call(rt, ctx, kAllocate, {capacity});
            const u32 parent = word(rt, sp + 0x170u);
            put(rt, text + 4u, capacity);
            put(rt, text, buffer);
            put(rt, text + 8u, 0u);
            rt.memory().store8(buffer, 0u);
            (void)call(rt, ctx, kStringAppendPath, {text, parent});
            (void)call(rt, ctx, kStringAppendName, {text, name});
            const GuestResult child = call_full(rt, ctx, kDirectorySize, {word(rt, text)});
            (void)call(rt, ctx, kFree, {buffer});
            if (static_cast<s32>(child.v1) < 0) {
                status = static_cast<s32>(child.v0);
                break;
            }
            const u32 low = total_low + child.v0;
            total_high += child.v1 + (low < total_low ? 1u : 0u);
            total_low = low;
        } else if (mode == kModeFile) {
            const u32 rounded = (word(rt, entry + 8u) + 0x1FFu) & ~0x1FFu;
            const u32 low = total_low + rounded;
            total_high += low < total_low ? 1u : 0u;
            total_low = low;
        }
    }
    (void)call(rt, ctx, kIoDclose, {static_cast<u32>(fd)});
    if (status < 0) {
        total_low = static_cast<u32>(status);
        total_high = static_cast<u32>(status >> 31);
    }
    ctx.gpr[2] = total_low;
    ctx.gpr[3] = total_high;
}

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

void func_08ACDEF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 open_first = ctx.gpr[5];
    const u32 open_second = ctx.gpr[6];
    GuestFrame frame(ctx, 0x8E0u);
    const u32 sp = ctx.gpr[29];
    const u32 header = sp + 0x90u;  // 0x800 bytes
    const u32 file = self + 0x40u;
    const u32 psmf = self + 0x2C8u;

    const auto teardown = [&] { (void)call(rt, ctx, kTeardown, {self}); };

    (void)call(rt, ctx, kInitFile, {sp + 0x50u});
    teardown();
    if (static_cast<s32>(call(rt, ctx, kOpenFile, {file, open_first, open_second})) < 0) {
        ctx.gpr[2] = 1u;
        return;
    }
    rt.memory().store8(self + 0x160u, 1u);
    put(rt, sp + 0x30u, header);
    put(rt, sp + 0x34u, kHeaderSize);
    if (call(rt, ctx, kReadFile, {file, sp + 0x30u}) != kHeaderSize) return teardown();
    if (call(rt, ctx, kPsmfVerify, {header}) != 0u) return teardown();

    const u32 ring_size = call(rt, ctx, kRingbufferQueryMemSize, {0x400u});
    put(rt, self + 0x310u, ring_size);
    const u32 ring_data = call(rt, ctx, kAllocate, {ring_size});
    const u32 ring = self + 0x1C0u;
    const u32 ring_bytes = word(rt, self + 0x310u);
    put(rt, self + 0x314u, ring_data);
    if (call(rt, ctx, kRingbufferConstruct, {ring, 0x400u, ring_data, ring_bytes, kRingbufferCallback, self}) != 0u) {
        return teardown();
    }

    const u32 mpeg_size = call(rt, ctx, kMpegQueryMemSize, {0u});
    put(rt, self + 0x308u, mpeg_size);
    const u32 mpeg_data = call(rt, ctx, kAllocateAligned, {0x40u, mpeg_size});
    const u32 handle = self + 0x240u;
    const u32 data_size = word(rt, self + 0x308u);
    put(rt, self + 0x30Cu, mpeg_data);
    put(rt, self + 0x244u, handle);
    if (call(rt, ctx, kMpegCreate, {handle, mpeg_data, data_size, ring, 0x200u, 0u, 0u}) != 0u) return teardown();

    const u32 pixel_mode = word(rt, self + 0x514u);
    if (static_cast<s32>(pixel_mode) < 0) return teardown();
    const u32 decode_mpeg = word(rt, self + 0x244u);
    put(rt, sp + 0x40u, 0xFFFFFFFFu);
    put(rt, sp + 0x44u, pixel_mode);
    if (call(rt, ctx, kMpegAvcDecodeMode, {decode_mpeg, sp + 0x40u}) != 0u) return teardown();
    if (call(rt, ctx, kMpegQueryStreamOffset, {word(rt, self + 0x244u), header, sp}) != 0u) return teardown();
    if (call(rt, ctx, kMpegQueryStreamSize, {header, sp + 4u}) != 0u) return teardown();
    if (call(rt, ctx, kPsmfQueryStreamOffset, {header, sp + 8u}) != 0u) return teardown();
    if (call(rt, ctx, kPsmfQueryStreamSize, {header, sp + 0xCu}) != 0u) return teardown();
    const u32 offset = word(rt, sp);
    if (offset != word(rt, sp + 8u)) return teardown();
    const u32 stream_size = word(rt, sp + 4u);
    if (stream_size != word(rt, sp + 0xCu)) return teardown();

    put(rt, self + 0x15Cu, stream_size);
    put(rt, self + 0x158u, offset);
    put(rt, self + 0x318u, offset);
    const u32 copy = call(rt, ctx, kMalloc, {offset});
    put(rt, self + 0x31Cu, copy);
    for (u32 at = 0u; at < kHeaderSize; at += 16u) {
        std::uint8_t block[16];
        for (u32 i = 0u; i < 16u; ++i) block[i] = static_cast<std::uint8_t>(rt.memory().load8(header + at + i));
        for (u32 i = 0u; i < 16u; ++i) rt.memory().store8(copy + at + i, block[i]);
    }
    const u32 data_offset = word(rt, sp + 8u);
    if (data_offset >= kHeaderSize + 1u) {
        put(rt, sp + 0x28u, word(rt, self + 0x31Cu) + kHeaderSize);
        put(rt, sp + 0x2Cu, data_offset - kHeaderSize);
        (void)call(rt, ctx, kReadFile, {file, sp + 0x28u});
    }

    if (call(rt, ctx, kPsmfSet, {psmf, word(rt, self + 0x31Cu)}) != 0u) return teardown();
    (void)call(rt, ctx, kPsmfQueryE1283895, {psmf});
    if (call(rt, ctx, kPsmfStartTime, {psmf, sp + 0x10u}) != 0u) return teardown();
    if (call(rt, ctx, kPsmfEndTime, {psmf, sp + 0x14u}) != 0u) return teardown();
    const u32 end_time = word(rt, sp + 0x14u);
    const u32 start_time = word(rt, sp + 0x10u);
    put(rt, self + 0x324u, end_time);
    put(rt, self + 0x320u, start_time);
    const s32 video_streams = static_cast<s32>(call(rt, ctx, kPsmfSpecificStreamCount, {psmf, 0u}));
    (void)call(rt, ctx, kPsmfSpecificStreamCount, {psmf, 1u});
    (void)call(rt, ctx, kPsmfSpecificStreamCount, {psmf, 2u});
    const s32 audio_streams = static_cast<s32>(call(rt, ctx, kPsmfSpecificStreamCount, {psmf, 0xFu}));
    const s32 count = static_cast<s32>(static_cast<u32>(video_streams) + static_cast<u32>(audio_streams));
    put(rt, sp + 0x894u, static_cast<u32>(count));
    if (video_streams <= 0 || audio_streams < 0 || video_streams >= 2 || audio_streams >= 2) return teardown();

    u32 videos = 0u;
    u32 audios = 0u;
    put(rt, self + 0x330u, static_cast<u32>(count));
    rt.memory().store8(self + 0x161u, 0u);
    if (count > 0) {
        put(rt, sp + 0x890u, 0u);
        u32 au = self + 0x248u;
        u32 audio = self;
        u32 video = self;
        do {
            const u32 index = word(rt, sp + 0x890u);
            if (call(rt, ctx, kPsmfSpecifyStream, {psmf, index}) != 0u) return teardown();
            if (call(rt, ctx, kPsmfCurrentStreamType, {psmf, sp + 0x20u, sp + 0x24u}) != 0u) return teardown();
            const s32 type = static_cast<s32>(word(rt, sp + 0x20u));
            if (type == 0) {
                if (videos == 0u) {
                    if (call(rt, ctx, kPsmfSpecifyStream, {psmf, word(rt, sp + 0x890u)}) == 0u &&
                        call(rt, ctx, kPsmfCheckEpMap, {psmf}) == 0u) {
                        rt.memory().store8(self + 0x161u, 1u);
                    }
                    if (call(rt, ctx, kPsmfVideoInfo, {psmf, sp + 0x38u}) != 0u) return teardown();
                    const u32 channel = word(rt, sp + 0x24u);
                    const u32 stream = call(rt, ctx, kMpegRegistStream, {word(rt, self + 0x244u), 0u, channel});
                    if (stream == 0u) return teardown();
                    const u32 es = call(rt, ctx, kMpegMallocAvcEsBuf, {word(rt, self + 0x244u)});
                    if (call(rt, ctx, kMpegInitAu, {word(rt, self + 0x244u), es, au}) != 0u) return teardown();
                    const u32 packets = word(rt, self + 0x518u);
                    ++videos;
                    const u32 pictures = call(rt, ctx, kAllocateAlignedChecked, {0x40u, (packets << 13) + (packets << 17)});
                    put(rt, video + 0x410u, pictures);
                    put(rt, video + 0x3F4u, stream);
                    put(rt, video + 0x3ECu, es);
                    put(rt, video + 0x3E4u, self);
                    put(rt, video + 0x3F0u, au);
                    put(rt, video + 0x3F8u, word(rt, sp + 0x890u));
                    const u32 mpeg = word(rt, self + 0x244u);
                    const u32 width = word(rt, sp + 0x38u);
                    const u32 height = word(rt, sp + 0x3Cu);
                    const u32 start = word(rt, sp + 0x10u);
                    put(rt, video + 0x3E8u, mpeg);
                    put(rt, video + 0x3FCu, width);
                    rt.memory().store8(video + 0x41Du, 0u);
                    put(rt, video + 0x400u, height);
                    put(rt, video + 0x408u, start);
                    put(rt, video + 0x404u, 0x200u);
                    rt.memory().store8(video + 0x414u, 1u);
                    put(rt, video + 0x418u, 0u);
                    rt.memory().store8(video + 0x41Cu, 0u);
                    put(rt, video + 0x40Cu, 0u);
                    rt.memory().store8(video + 0x415u, 0u);
                    rt.memory().store8(video + 0x416u, 0u);
                    video += 0xECu;
                }
            } else if (type > 0 && type < 3 && audios == 0u) {
                const u32 channel = word(rt, sp + 0x24u);
                const u32 stream = call(rt, ctx, kMpegRegistStream,
                                        {word(rt, self + 0x244u), static_cast<u32>(type), channel});
                if (stream == 0u) return teardown();
                const u32 query = word(rt, sp + 0x20u) == 1u ? kMpegQueryAtracEsSize : kMpegQueryPcmEsSize;
                (void)call(rt, ctx, query, {word(rt, self + 0x244u), sp + 0x18u, sp + 0x1Cu});
                const u32 es = call(rt, ctx, kAllocateAligned, {0x40u, word(rt, sp + 0x18u)});
                if (es == 0u) return teardown();
                if (call(rt, ctx, kMpegInitAu, {word(rt, self + 0x244u), es, au}) != 0u) return teardown();
                const u32 final_type = word(rt, sp + 0x20u);
                put(rt, audio + 0x4DCu, stream);
                ++audios;
                put(rt, audio + 0x4ECu, final_type != 1u ? 1u : 0u);
                put(rt, audio + 0x4D4u, es);
                put(rt, audio + 0x4CCu, self);
                put(rt, audio + 0x4D8u, au);
                put(rt, audio + 0x4E0u, word(rt, sp + 0x890u));
                const u32 mpeg = word(rt, self + 0x244u);
                const u32 start = word(rt, sp + 0x10u);
                rt.memory().store8(audio + 0x4F5u, 0u);
                put(rt, audio + 0x4D0u, mpeg);
                rt.memory().store8(audio + 0x4F4u, 0u);
                put(rt, audio + 0x4E4u, start);
                rt.memory().store8(audio + 0x50Eu, 0u);
                rt.memory().store8(audio + 0x4E8u, 1u);
                rt.memory().store8(audio + 0x50Du, 0u);
                put(rt, audio + 0x4F0u, 0u);
                put_float(rt, audio + 0x4F8u, 1.0f);
                put(rt, audio + 0x4FCu, 0u);
                put(rt, audio + 0x508u, 0u);
                rt.memory().store8(audio + 0x50Cu, 0u);
                put(rt, audio + 0x500u, start);
                rt.memory().store8(audio + 0x4E9u, 0u);
                rt.memory().store8(audio + 0x4EAu, 0u);
                audio += 0xF0u;
            }
            au += 0x40u;
            put(rt, sp + 0x890u, word(rt, sp + 0x890u) + 1u);
        } while (word(rt, sp + 0x890u) != word(rt, sp + 0x894u));
        ctx.gpr[3] = word(rt, sp + 0x890u);
    }
    rt.memory().store8(self + 0x162u, 1u);
    put(rt, self + 0x328u, videos);
    put(rt, self + 0x32Cu, audios);
    ctx.gpr[2] = 1u;
}

}  // namespace
}  // namespace walls_b1
}  // namespace gt::game

GT_DECOMP(0x08B122C4u, gt::game::walls_b1::func_08B122C4, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08ACDEF0u, gt::game::walls_b1::func_08ACDEF0, gt::ReturnKind::Word);
