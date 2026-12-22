// Functions behind imports that block or have side effects (semaphores, thread exit, file access). The synthetic gate answers
// those imports itself and compares the order of the calls and their argument registers, so every call is written as the asm
// makes it. Hand-written from `tools.disasm`.
//
// 0x08AED0AC (a1 = holder of the player pointer): the streaming thread body. While the player's word +0x10 is non-zero it takes
// and releases the semaphore at +0x18 and runs one feeding step, with a 10 ms delay after the steps that had nothing to do.
// v0 = 0.
//
// 0x08B2E620 (a1 = thread parameter record): the entry of a thread. It builds the per-thread block on its own stack, records
// that stack pointer at $k0 + 4, runs the callback at a1 + 4 with a1 + 8 and tears down. v0 = 0, or -1 after the exit path.
//
// 0x08B13388 (a0 = archive object): opens the file whose path the object holds, reads and byte-swaps its header (two magics)
// and loads the table that follows.
//
// 0x08B14188 (a0 = save object): copies the file to storage in 128 KiB chunks and checks the trailing 64-byte key block.
// The result word is at +0x278; v0 = v1 = (that word == 0) on the last path, 0 otherwise.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace walls_b2 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u64 = std::uint64_t;

// A guest `jal`: v0 / v1 / a1 / f0 afterwards are the callee's.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result;
}

u32 call(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    return call_full(rt, ctx, address, arguments).v0;
}

u32 signed_byte(Runtime &rt, u32 address) {
    return static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(address))));
}

constexpr u32 kWaitSema = 0x08C7AA20u;     // import stub: sceKernelWaitSema(uid, count, timeout)
constexpr u32 kSignalSema = 0x08C7AA08u;   // import stub: sceKernelSignalSema(uid, count)
constexpr u32 kDelayThread = 0x08C7A988u;  // import stub: sceKernelDelayThread(microseconds)

// ---------------------------------------------------------------------------------------------------------
// func_08AED0AC and its steps.
constexpr u32 kDebugFlags = 0x08CDFB3Cu;
constexpr u32 kLogger = 0x08CDFB40u;
constexpr u32 kSourceName = 0x08C91F50u;
constexpr u32 kPollMicroseconds = 0x2710u;

// The error report of a failed import: only with bit 0 of the debug flags set. The caller then marks the player.
void report_failure(Runtime &rt, AllegrexContext &ctx, u32 line, u32 format, u32 error) {
    if ((word(rt, kDebugFlags) & 1u) != 0u) {
        (void)call(rt, ctx, 0x08AD83B8u, {word(rt, kLogger), kSourceName, line, format, error});
    }
}

// The stop request (byte +0x3A): releases the stream and the voice, then waits for the semaphore.
void stop_player(Runtime &rt, AllegrexContext &ctx, u32 player) {
    (void)call(rt, ctx, 0x08AEC800u, {player});
    (void)call(rt, ctx, 0x08AEEEF4u, {word(rt, player + 4u)});
    const u32 position = word(rt, player + 0x2Cu);
    if (static_cast<s32>(position) >= 0) {
        (void)call(rt, ctx, 0x08AEEE50u, {word(rt, player + 4u), word(rt, player + 0x20u), position});
        rt.memory().store8(player + 0x3Fu, 0u);
        put(rt, player + 0x2Cu, 0xFFFFFFFFu);
    }
    const u32 channel = word(rt, player + 0x208Cu);
    if (static_cast<s32>(channel) >= 0) {
        (void)call(rt, ctx, 0x08ADA528u, {channel});
        put(rt, player + 0x208Cu, 0xFFFFFFFFu);
    }
    rt.memory().store8(player + 0x38u, 0u);
    (void)call(rt, ctx, kWaitSema, {word(rt, player + 0x18u), 1u, 0u});
}

// Polls 0x08AEEFD4 every 10 ms until it answers 0. False when a stop request arrived (already handled).
bool wait_stream_idle(Runtime &rt, AllegrexContext &ctx, u32 player) {
    while (call(rt, ctx, 0x08AEEFD4u, {word(rt, player + 4u), 0u}) != 0u) {
        if (rt.memory().load8(player + 0x3Au) != 0u) {
            stop_player(rt, ctx, player);
            return false;
        }
        (void)call(rt, ctx, kDelayThread, {kPollMicroseconds});
    }
    return true;
}

// One feeding step. `locals` is the entry of the frame's locals block, `buffer` the 64-byte aligned work area.
// True when the caller has to sleep before the next step.
bool stream_step(Runtime &rt, AllegrexContext &ctx, u32 player, u32 locals, u32 buffer) {
    const u32 available_out = locals;          // sp + 0x2040
    const u32 samples_out = locals + 0x04u;    // sp + 0x2044
    const u32 more_out = locals + 0x08u;       // sp + 0x2048
    const u32 flag_out = locals + 0x0Cu;       // sp + 0x204C
    const u32 extra_out = locals + 0x10u;      // sp + 0x2050
    const u32 data_out = locals + 0x14u;       // sp + 0x2054
    const u32 bytes_out = locals + 0x18u;      // sp + 0x2058
    const u32 position_out = locals + 0x1Cu;   // sp + 0x205C

    if (rt.memory().load8(player + 0x3Au) != 0u) {
        stop_player(rt, ctx, player);
        return false;
    }
    if (signed_byte(rt, player + 0x3Cu) != 0u || signed_byte(rt, player + 0x37u) != 0u) return true;

    if (static_cast<s32>(signed_byte(rt, player + 0x34u)) < 0) {
        if (call(rt, ctx, 0x08AEC6F8u, {player}) == 0u) return true;
        const u32 channel = word(rt, player + 0x208Cu);
        if (static_cast<s32>(channel) >= 0) {
            if (call(rt, ctx, 0x08ADB138u, {channel}) == 0u) {
                while (call(rt, ctx, 0x08ADB138u, {word(rt, player + 0x208Cu)}) == 0u) {
                    if (rt.memory().load8(player + 0x3Au) != 0u) {
                        stop_player(rt, ctx, player);
                        return false;
                    }
                    (void)call(rt, ctx, kDelayThread, {kPollMicroseconds});
                }
            }
        }
        s32 length = static_cast<s32>(word(rt, player + 0x2088u));
        const s32 limit = static_cast<s32>(word(rt, player + 0x28u));
        const u32 mode = signed_byte(rt, player + 0x36u);
        if (limit < length) length = limit;

        if (mode == 0u) {
            (void)call(rt, ctx, 0x08B79A88u,
                       {word(rt, player + 0x2084u), word(rt, player + 0x20u), static_cast<u32>(length)});
        } else if (mode == 1u) {
            (void)call(rt, ctx, 0x08AEEE1Cu,
                       {word(rt, player + 4u), word(rt, player + 0x20u), player + 0x2Cu, available_out});
            if (!wait_stream_idle(rt, ctx, player)) return false;
            const u32 position = word(rt, player + 0x2Cu);
            if (static_cast<s32>(position) < 0) {
                rt.memory().store8(player + 0x37u, 1u);
                if (rt.memory().load8(player + 0x3Au) != 0u) {
                    stop_player(rt, ctx, player);
                    return false;
                }
                return true;
            }
            const s32 available = static_cast<s32>(word(rt, available_out));
            if (available < length) length = available;
            (void)call(rt, ctx, 0x08AEEEB8u,
                       {word(rt, player + 4u), word(rt, player + 0x20u), position, word(rt, player + 0x24u),
                        word(rt, player + 0x2084u), static_cast<u32>(length)});
            if (!wait_stream_idle(rt, ctx, player)) return false;
        }

        (void)call(rt, ctx, 0x08C7AAE0u, {});
        u32 error = call(rt, ctx, 0x08C7AB18u,
                         {signed_byte(rt, player + 0x34u), word(rt, player + 0x2084u), static_cast<u32>(length)});
        if (static_cast<s32>(error) < 0) {
            report_failure(rt, ctx, 0x89Cu, 0x08C9224Cu, error);
            rt.memory().store8(player + 0x3Cu, 1u);
            return true;
        }
        const u32 loops = signed_byte(rt, player + 0x3Eu);
        if (static_cast<s32>(loops) >= 0) {
            error = call(rt, ctx, 0x08C7AB60u,
                         {signed_byte(rt, player + 0x34u), loops != 0u ? loops : 0xFFFFFFFFu});
            if (static_cast<s32>(error) < 0) {
                report_failure(rt, ctx, 0x8A7u, 0x08C922ECu, error);
                rt.memory().store8(player + 0x3Cu, 1u);
                return true;
            }
        }
    }

    u32 error = call(rt, ctx, 0x08C7AB28u, {signed_byte(rt, player + 0x34u), samples_out});
    if (static_cast<s32>(error) < 0) {
        report_failure(rt, ctx, 0x8B4u, 0x08C922D0u, error);
        rt.memory().store8(player + 0x3Cu, 1u);
        return true;
    }
    if (signed_byte(rt, player + 0x3Du) != 0u) {
        (void)call(rt, ctx, 0x08C7AB68u, {signed_byte(rt, player + 0x34u), more_out});
    } else {
        put(rt, more_out, 1u);
    }
    const s32 samples = static_cast<s32>(word(rt, samples_out));

    bool decode = false;
    if (samples > 0) {
        const s32 room = static_cast<s32>(call(rt, ctx, 0x08AECEBCu, {player}));
        decode = room >= static_cast<s32>(static_cast<u32>(samples) << 2) && word(rt, more_out) != 0u;
    }
    if (decode) {
        error = call(rt, ctx, 0x08C7AB40u,
                     {signed_byte(rt, player + 0x34u), buffer, samples_out, flag_out, extra_out});
        if (static_cast<s32>(error) < 0) {
            report_failure(rt, ctx, 0x8CFu, 0x08C922B8u, error);
            rt.memory().store8(player + 0x3Cu, 1u);
            return true;
        }
        (void)call(rt, ctx, 0x08AECECCu, {player, buffer, word(rt, samples_out)});
        rt.memory().store8(player + 0x3Du, 1u);
        if (word(rt, flag_out) != 0u) {
            (void)call(rt, ctx, 0x08AEC800u, {player});
            (void)call(rt, ctx, 0x08AEEEF4u, {word(rt, player + 4u)});
            const u32 position = word(rt, player + 0x2Cu);
            if (static_cast<s32>(position) >= 0) {
                (void)call(rt, ctx, 0x08AEEE50u, {word(rt, player + 4u), word(rt, player + 0x20u), position});
                rt.memory().store8(player + 0x3Fu, 0u);
                put(rt, player + 0x2Cu, 0xFFFFFFFFu);
            }
            rt.memory().store8(player + 0x3Cu, 1u);
            return false;
        }
    }

    if (signed_byte(rt, player + 0x36u) == 1u && signed_byte(rt, player + 0x3Fu) != 0u) {
        if (call(rt, ctx, 0x08AEEFD4u, {word(rt, player + 4u), 0u}) != 0u) return true;
        (void)call(rt, ctx, 0x08C7AAE0u, {});
        error = call(rt, ctx, 0x08C7AB58u, {signed_byte(rt, player + 0x34u), word(rt, player + 0x60A0u)});
        if (static_cast<s32>(error) < 0) {
            report_failure(rt, ctx, 0x901u, 0x08C9227Cu, error);
            rt.memory().store8(player + 0x3Cu, 1u);
            return true;
        }
        rt.memory().store8(player + 0x3Fu, 0u);
    }

    error = call(rt, ctx, 0x08C7AB30u, {signed_byte(rt, player + 0x34u), data_out, bytes_out, position_out});
    if (static_cast<s32>(error) < 0) {
        report_failure(rt, ctx, 0x90Du, 0x08C92298u, error);
        rt.memory().store8(player + 0x3Cu, 1u);
        return true;
    }
    const u32 bytes = word(rt, bytes_out);
    if (static_cast<s32>(bytes) <= 0) return true;
    const u32 kind = signed_byte(rt, player + 0x36u);
    const u32 position = word(rt, position_out);
    if (kind == 0u) {
        (void)call(rt, ctx, 0x08B79A88u, {word(rt, data_out), word(rt, player + 0x20u) + position, bytes});
        (void)call(rt, ctx, 0x08C7AAE0u, {});
        error = call(rt, ctx, 0x08C7AB58u, {signed_byte(rt, player + 0x34u), word(rt, bytes_out)});
        if (static_cast<s32>(error) >= 0) return false;
        report_failure(rt, ctx, 0x91Eu, 0x08C9227Cu, error);
        rt.memory().store8(player + 0x3Cu, 1u);
        return true;
    }
    if (kind == 1u) {
        (void)call(rt, ctx, 0x08AEEEB8u,
                   {word(rt, player + 4u), word(rt, player + 0x20u), word(rt, player + 0x2Cu),
                    word(rt, player + 0x24u) + position, word(rt, data_out), bytes});
        const u32 queued = word(rt, bytes_out);
        rt.memory().store8(player + 0x3Fu, static_cast<std::uint8_t>(kind));
        put(rt, player + 0x60A0u, queued);
        return false;
    }
    return true;
}

void func_08AED0AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = ctx.gpr[5];
    GuestFrame frame(ctx, 0x2090u);
    const u32 buffer = frame.at(0x3Fu) & ~63u;
    const u32 player = word(rt, holder);
    while (word(rt, player + 0x10u) != 0u) {
        (void)call(rt, ctx, kWaitSema, {word(rt, player + 0x18u), 1u, 0u});
        (void)call(rt, ctx, kSignalSema, {word(rt, player + 0x18u), 1u});
        if (word(rt, player + 0x10u) == 0u) break;
        if (stream_step(rt, ctx, player, frame.at(0x2040u), buffer)) {
            (void)call(rt, ctx, kDelayThread, {kPollMicroseconds});
        }
    }
    if ((word(rt, kDebugFlags) & 4u) != 0u) {
        const u32 value = call(rt, ctx, 0x08C7AA28u, {0u});
        (void)call(rt, ctx, 0x08AD8464u, {0x08C92260u, value, word(rt, 0x08D41F40u)});
    }
    ctx.gpr[2] = 0u;
}

// ---------------------------------------------------------------------------------------------------------
void func_08B2E620(Runtime &rt, AllegrexContext &ctx) {
    const u32 parameters = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u + 0x390u);
    const u32 block = frame.at(0u);
    (void)call(rt, ctx, 0x08B7A13Cu, {block});
    put(rt, block + 0x37Cu, call(rt, ctx, 0x08C7A8E0u, {}));
    put(rt, ctx.gpr[26] + 4u, block);
    (void)call(rt, ctx, 0x08B2E434u, {});
    ctx.fcr31 = 0u;
    const u32 callback = word(rt, parameters + 4u);
    ctx.gpr[2] = callback;
    (void)call(rt, ctx, callback, {word(rt, parameters + 8u)});
    (void)call(rt, ctx, 0x08B1B87Cu, {});
    (void)call(rt, ctx, 0x08B2E55Cu, {});
    (void)call(rt, ctx, 0x08C7AA50u, {word(rt, parameters), 1u});
    if (rt.memory().load8(parameters + 0xCu) != 0u) {
        (void)call(rt, ctx, 0x08B2E1ACu, {parameters, 1u});
        (void)call(rt, ctx, 0x08C7AA68u, {0u});
        ctx.gpr[2] = 0xFFFFFFFFu;
    } else {
        ctx.gpr[2] = 0u;
    }
}

// ---------------------------------------------------------------------------------------------------------
constexpr u32 kMagicOld = 0x71D319F3u;
constexpr u32 kMagicNew = 0x515111D3u;
constexpr u32 kAlloc = 0x08B15490u;  // (bytes, flag)
constexpr u32 kReadAt = 0x08B11F30u;  // (object, offset, destination, bytes)
constexpr u32 kSwap = 0x08B1222Cu;    // (destination, source, bytes)

void func_08B13388(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0xF0u);
    const u32 handle = self + 0xACu;
    const u32 request = frame.at(8u);
    (void)call(rt, ctx, 0x08B33790u, {handle});
    rt.memory().store8(self + 0x12Cu, 0u);
    put(rt, request, self + 0x12Cu);
    put(rt, request + 4u, 0x80u);
    put(rt, request + 8u, 0u);
    const u32 path = call(rt, ctx, 0x08B1262Cu, {request});
    (void)call(rt, ctx, 0x08B23A70u, {path, 0x08CB4BD4u});
    for (;;) {
        if (call(rt, ctx, 0x08C7A848u, {handle, request}) == 0u) {
            put(rt, self + 0x1B0u, word(rt, frame.at(0x48u)));
            const u32 fd = call(rt, ctx, 0x08B33C0Cu, {handle, 1u, 0u});
            put(rt, self + 0x1B4u, fd);
            if (static_cast<s32>(fd) >= 0) break;
        }
        (void)call(rt, ctx, 0x08B2E064u, {});
    }

    const u32 header = frame.at(0x9Fu) & ~63u;
    (void)call(rt, ctx, kReadAt, {self, 0u, header, 0x40u});
    const u32 file_magic = word(rt, header);
    if (file_magic != kMagicOld && file_magic != kMagicNew) {
        ctx.gpr[2] = kMagicNew;
        ctx.gpr[3] = file_magic;
        return;
    }
    constexpr u32 kFields[7][2] = {{0x04u, 4u}, {0x08u, 8u}, {0x10u, 4u}, {0x14u, 4u},
                                   {0x18u, 4u}, {0x1Cu, 4u}, {0x20u, 4u}};
    for (const auto &field : kFields) {
        (void)call(rt, ctx, kSwap, {header + field[0], header + field[0], field[1]});
    }
    for (u32 offset = 0u; offset < 0x20u + 8u; offset += 4u) put(rt, self + 0x208u + offset, word(rt, header + offset));

    put(rt, self + 0x230u, 1u);
    put(rt, self + 0x234u, 0x800u);
    put(rt, self + 0x238u, 0xFFFFFFFFu);
    const u32 magic = word(rt, self + 0x208u);
    const u32 sector = call(rt, ctx, kAlloc, {0x800u, 1u});
    const u32 base = word(rt, self + 0x230u) + word(rt, self + 0x218u);
    put(rt, self + 0x23Cu, sector);
    put(rt, self + 0x244u, base << 11);
    put(rt, self + 0x240u, base);

    if (magic != kMagicNew) {
        const u32 bytes = (word(rt, self + 0x220u) << 1) + 2u;
        const u32 table = call(rt, ctx, kAlloc, {bytes, 1u});
        const u32 offset = word(rt, self + 0x244u);
        put(rt, self + 0x248u, table);
        (void)call(rt, ctx, kReadAt, {self, offset, table, bytes});
        const u32 loaded = word(rt, self + 0x248u);
        (void)call(rt, ctx, kSwap, {loaded, loaded, bytes});
    } else {
        const u32 bytes = word(rt, self + 0x224u);
        const u32 table = call(rt, ctx, kAlloc, {bytes, 1u});
        const u32 offset = word(rt, self + 0x244u);
        put(rt, self + 0x248u, table);
        (void)call(rt, ctx, kReadAt, {self, offset, table, bytes});
        const u32 count = word(rt, self + 0x220u);
        put(rt, self + 0x98u, 0x2800u);
        const u32 swap_bytes = (count << 2) + 4u;
        const u32 loaded = word(rt, self + 0x248u);
        (void)call(rt, ctx, kSwap, {loaded, loaded, swap_bytes});
    }

    const u32 work = call(rt, ctx, kAlloc, {0xC000u, 1u});
    put(rt, self + 0x24Cu, work);
    put(rt, frame.at(0u), work);
    put(rt, frame.at(4u), 0xC000u);
    (void)call(rt, ctx, 0x08B2B918u, {self + 0x280u, frame.at(0u)});

    const u32 bits = word(rt, self + 0x228u);
    const u32 end = word(rt, self + 0x240u) + word(rt, self + 0x21Cu);
    const u32 flag_bytes = (bits + 7u) >> 3;
    put(rt, self + 0x260u, 0xFFFFFFFFu);
    put(rt, self + 0x250u, end);
    put(rt, self + 0x25Cu, 0xFFFFFFFFu);
    put(rt, self + 0x264u, flag_bytes);
    put(rt, self + 0x254u, end << 11);
    put(rt, self + 0x2D0u, 0u);
    put(rt, self + 0x4D4u, 0u);
    rt.memory().store8(self + 0x258u, 0u);
    const u32 first_map = call(rt, ctx, 0x08B2B5E0u, {flag_bytes});
    put(rt, self + 0x268u, first_map);
    const u32 second_map = call(rt, ctx, 0x08B2B5E0u, {word(rt, self + 0x264u)});
    put(rt, self + 0x26Cu, second_map);
    put(rt, self + 0x270u, call(rt, ctx, kAlloc, {0x800u, 1u}));
    (void)call(rt, ctx, 0x08B11E3Cu, {self});
}

// ---------------------------------------------------------------------------------------------------------
constexpr u32 kSaveName = 0x08CB4BA0u;
constexpr u32 kEntryName = 0x08CB4BD4u;
constexpr u32 kKeyName = 0x08CB4BE4u;
constexpr u32 kKeyBlock = 0x08D47500u;
constexpr u32 kChunkBytes = 0x20000u;

// Copies the file `fd` in chunks through `buffer` to the storage (result word +0x278).
void copy_to_storage(Runtime &rt, AllegrexContext &ctx, u32 self, u32 fd, u32 buffer, u32 sector_bytes, u64 remaining) {
    u64 offset = 0u;
    for (;;) {
        if (rt.memory().load8(self + 0x27Cu) != 0u) {
            put(rt, self + 0x278u, 1u);
            (void)call(rt, ctx, 0x08C7B228u, {});
            return;
        }
        u64 chunk = kChunkBytes;
        u32 size = kChunkBytes;
        u32 expected = kChunkBytes;
        if (call(rt, ctx, 0x08B3412Cu, {}) != sector_bytes) {
            put(rt, self + 0x278u, 2u);
            (void)call(rt, ctx, 0x08C7B228u, {});
            return;
        }
        if (remaining <= kChunkBytes) {
            chunk = remaining;
            size = static_cast<u32>(remaining);
            expected = size;
        }
        const GuestResult read = call_full(rt, ctx, 0x08B33D3Cu, {fd, buffer, size});
        ctx.gpr[4] = kEntryName;  // still in a0 / a1 at the imports below, which may read them
        if (read.v0 != expected) {
            put(rt, self + 0x278u, 2u);
            (void)call(rt, ctx, 0x08C7B228u, {});
            return;
        }
        const u32 written = call(rt, ctx, 0x08C7B238u,
                                 {kEntryName, read.a1, static_cast<u32>(offset), static_cast<u32>(offset >> 32), buffer, size});
        remaining -= chunk;
        offset += chunk;
        if (written != read.v0) {
            put(rt, self + 0x278u, call(rt, ctx, 0x08B120BCu, {written}));
            (void)call(rt, ctx, 0x08C7B228u, {});
            return;
        }
        put(rt, self + 0x274u, word(rt, self + 0x274u) + size);
        ctx.gpr[4] = size;
        ctx.gpr[5] = static_cast<u32>(offset >> 32);
        if (remaining == 0u) break;
    }
    const u32 error = call(rt, ctx, 0x08C7B208u, {});
    if (error != 0u) put(rt, self + 0x278u, call(rt, ctx, 0x08B120BCu, {error}));
}

// The trailing key block of the save: returns v1, 1 when the result word ends up zero.
u32 check_key_block(Runtime &rt, AllegrexContext &ctx, u32 self, u32 save) {
    const u32 vtable = word(rt, self);
    const u32 method = word(rt, vtable + 0x24u);
    ctx.gpr[2] = method;
    ctx.gpr[3] = vtable;  // a method that returns 32 bits leaves this as the high half
    const GuestResult total = call_full(rt, ctx, method, {self});
    if (call(rt, ctx, 0x08B136A8u, {kKeyBlock, total.a1, total.v0, total.v1}) == 0u) {
        put(rt, self + 0x278u, 2u);
        return 0u;
    }
    (void)call(rt, ctx, 0x08B13DC8u, {0u, kKeyBlock, 0x40u});
    std::uint8_t key = 0xCCu;
    for (u32 i = 0u; i < 0x40u; ++i) {
        const std::uint8_t byte = rt.memory().load8(kKeyBlock + i);
        rt.memory().store8(kKeyBlock + i, static_cast<std::uint8_t>(byte ^ key));
        key = byte;
    }
    u32 error = call(rt, ctx, 0x08C7B210u, {save, key});  // a1 still holds the last key byte
    if (error == 0u) {
        const u32 written = call(rt, ctx, 0x08C7B230u, {kKeyName, kKeyBlock, 0x40u});
        if (written != 0x40u) {
            put(rt, self + 0x278u, call(rt, ctx, 0x08B120BCu, {written}));
            (void)call(rt, ctx, 0x08C7B228u, {});
            return word(rt, self + 0x278u) < 1u ? 1u : 0u;
        }
        error = call(rt, ctx, 0x08C7B208u, {});
        if (error == 0u) return word(rt, self + 0x278u) < 1u ? 1u : 0u;
    }
    const u32 result = call(rt, ctx, 0x08B120BCu, {error});
    put(rt, self + 0x278u, result);
    return result < 1u ? 1u : 0u;
}

void func_08B14188(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x50u);
    const u32 save = call(rt, ctx, 0x08B1D7F0u, {kSaveName, 0u});
    (void)call(rt, ctx, 0x08C7B218u, {save});
    const u32 busy = call(rt, ctx, 0x08C7B210u, {save});
    if (busy != 0u) {
        put(rt, self + 0x278u, call(rt, ctx, 0x08B120BCu, {busy}));
        ctx.gpr[2] = 0u;
        ctx.gpr[3] = 0u;
        return;
    }
    const GuestResult total = call_full(rt, ctx, 0x08B1212Cu, {self});
    const u64 bytes = (static_cast<u64>(total.v1) << 32) | total.v0;
    const u32 buffer = call(rt, ctx, 0x08B2B4D8u, {0x40u, kChunkBytes});
    const u32 sector_bytes = call(rt, ctx, 0x08B3412Cu, {});
    const GuestResult opened = call_full(rt, ctx, 0x08B33C0Cu, {self + 0xACu, 0x4001u, 0u});
    const u32 fd = opened.v0;
    if (static_cast<s32>(fd) < 0) {
        put(rt, self + 0x278u, 2u);
    } else {
        const u32 length = word(rt, self + 0x254u);
        const GuestResult seek = call_full(rt, ctx, 0x08B33B30u, {fd, opened.a1, length, 0u, 0u});
        if (word(rt, self + 0x254u) != seek.v0 || seek.v1 != 0u) {
            put(rt, self + 0x278u, 2u);
            (void)call(rt, ctx, 0x08C7B228u, {});
        } else {
            ctx.gpr[4] = seek.v0;
            copy_to_storage(rt, ctx, self, fd, buffer, sector_bytes, bytes);
        }
        (void)call(rt, ctx, 0x08B33A24u, {fd});
    }
    (void)call(rt, ctx, 0x08B35254u, {buffer});

    u32 ok = 0u;
    if (word(rt, self + 0x278u) == 0u) ok = check_key_block(rt, ctx, self, save);
    ctx.gpr[2] = ok;
    ctx.gpr[3] = ok;
}

}  // namespace
}  // namespace walls_b2
}  // namespace gt::game

GT_DECOMP(0x08AED0ACu, gt::game::walls_b2::func_08AED0AC, gt::ReturnKind::Word);
GT_DECOMP(0x08B2E620u, gt::game::walls_b2::func_08B2E620, gt::ReturnKind::Word);
GT_DECOMP(0x08B13388u, gt::game::walls_b2::func_08B13388, gt::ReturnKind::Word);
GT_DECOMP(0x08B14188u, gt::game::walls_b2::func_08B14188, gt::ReturnKind::Word);
