// Functions that share the helpers of this file.
#include "gt/types/08B2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

s32 smin(s32 a, s32 b) {
    return a < b ? a : b;
}

void put_unaligned_word(Runtime &rt, u32 address, u32 value) {
    for (unsigned i = 0; i < 4u; ++i) put8(rt, address + i, static_cast<u8>(value >> (8u * i)));
}

} // namespace

// 0x08B2D824 (a0 unused, a1 = an argument block whose first word it reads): a worker entry. It opens 0x08CB5454 (the
// first result must not be negative), prepares a stream from it (0x08C7AA40 / 0x08C7A820 / 0x08C7A870) and writes a
// header: the word of 0x08D68D50 at the stream buffer, four bytes, then four bytes of zeros; the unaligned word the
// header covers is checked. It then copies the block at 0x08D68D54 (0x08D68D50 bytes, 0x10000 at a time, 08C7A818
// per piece, 08B2D2CC between the last piece and the block) and reads back in 0x10000-byte chunks, comparing each with
// 08B36170 against the block and counting the matches, until a chunk is shorter than 0x10000. Finally the count is
// written (twice), the stream is closed and the thread state 0x08D68CF8 goes 5 -> 1; v0 = 0x08C7AA68(0)'s result.
// Error paths close the handle, set the state (2, 3, 4, 6 or 7) and keep going (or answer 0 for the first two).
GT_FUNCTION(0x08B2D824u, func_08B2D824, Word, (Game &game, u32, Ptr<Object_08B2D824_1> a1)) {
    Frame frame(game, 0x70u);
    constexpr u32 kState = 0x08D68CF8u;
    const u32 argument_word = a1->f0;
    // 0x08C7A980(0x08CB5454, 2, 0, 0x10000, 1, {8, 0x40}).
    put(game, frame.at(0x10u), 8u);
    put(game, frame.at(0x14u), 0x40u);
    const s32 handle = static_cast<s32>(
        call_address(game, 0x08C7A980u, {0x08CB5454u, 2u, 0u, 0x10000u, 1u, frame.at(0x10u)}).v0);
    if (handle < 0) {
        put(game, kState, 2u);
        return 0u;
    }
    const u32 file = static_cast<u32>(handle);
    if (static_cast<s32>(call_address(game, 0x08C7AA40u, {file, frame.at(0u)}).v0) < 0) {
        call_address(game, 0x08C7A9B8u, {file});
        put(game, kState, 2u);
        return 0u;
    }
    // 0x08C7A820(0x08CB542C, 0x03435005, {0xC, argument_word, 0}, 0xC, sp + 0x24, 0x10).
    put(game, frame.at(0x18u), 0xCu);
    put(game, frame.at(0x1Cu), argument_word);
    put(game, frame.at(0x20u), 0u);
    if (static_cast<s32>(call_address(game, 0x08C7A820u, {0x08CB542Cu, 0x03435005u, frame.at(0x18u), 0xCu, frame.at(0x24u), 0x10u}).v0) < 0) {
        call_address(game, 0x08C7A9B8u, {file});  // the state store is the delay slot of the jump out, after the close
        put(game, kState, 3u);
        return 0u;
    }
    const s32 stream = static_cast<s32>(call_address(game, 0x08C7A870u, {frame.at(0x24u), 3u, 0u}).v0);
    if (stream < 0) {
        call_address(game, 0x08C7A9B8u, {file});
        put(game, kState, 4u);
        return 0u;
    }
    const u32 stream_handle = static_cast<u32>(stream);
    put(game, kState, 5u);  // the delay slot of the next call
    if (static_cast<s32>(func_08B2D7D8(game, stream_handle)) < 0) call_address(game, 0x08C7A9B8u, {file});
    // The header: 0x08D68D50's word at the stream buffer (an unaligned store), then four bytes.
    const u32 header_target = word(game, frame.at(0u));
    put_unaligned_word(game, header_target, word(game, 0x08D68D50u));
    if (static_cast<s32>(call_address(game, 0x08C7A818u, {stream_handle, word(game, frame.at(0u)), 4u}).v0) < 0) {
        put(game, kState, 6u);  // the delay slot of the close
        call_address(game, 0x08C7A9B8u, {file});
    }
    if (static_cast<s32>(func_08B2D78C(game, stream_handle)) < 0)
        call_address(game, 0x08C7A9B8u, {file, word(game, frame.at(0u))});  // a1 = [sp] was loaded in the branch's delay slot
    if (static_cast<s32>(call_address(game, 0x08C7A830u, {stream_handle, word(game, frame.at(0u)), 4u}).v0) < 0) {
        put(game, kState, 7u);  // the delay slot of the close
        call_address(game, 0x08C7A9B8u, {file});
    }
    u32 buffer = word(game, frame.at(0u));  // s3
    // The unaligned word the header covers: it must be zero.
    const u32 header = (u32(Ptr<Object_0880D054_2>(buffer)->f0[0u]) | Ptr<Object_0880D054_2>(buffer)->f0[1u] << 8u |
           u32(Ptr<Object_0880D054_2>(buffer)->f0[2u]) << 16u | static_cast<u32>(Ptr<Object_0880D054_2>(buffer)->f0[3u]) << 24u);
    put(game, frame.at(4u), header);
    if (header != 0u) {
        put(game, kState, 7u);  // the delay slot of the close
        call_address(game, 0x08C7A9B8u, {file});
        buffer = word(game, frame.at(0u));
    }
    // Copy the block at 0x08D68D54 (0x08D68D50 bytes) through the stream buffer, 0x10000 at a time. A failing
    // 0x08B2D7D8 skips the copy and goes straight to 0x08B2D2CC with the block's base as the cursor.
    u32 remaining = word(game, 0x08D68D50u);
    u32 piece = static_cast<u32>(smin(static_cast<s32>(remaining), 0x10000));
    Ptr<u8> source = word(game, 0x08D68D54u);
    const bool seek_failed = static_cast<s32>(func_08B2D7D8(game, stream_handle)) < 0;
    u32 cursor;
    if (seek_failed) {
        cursor = word(game, 0x08D68D54u);
    } else {
        if (remaining != 0u) {
            for (;;) {
                gt_libc_memcpy(game, buffer, source, piece);  // memcpy(buffer, source, piece)
                remaining -= piece;
                source += piece;
                bool stop = false;
                if (remaining == 0u) stop = static_cast<s32>(func_08B2D2CC(game, stream_handle)) < 0;
                if (stop) break;
                const s32 written = static_cast<s32>(call_address(game, 0x08C7A818u, {stream_handle, buffer, piece}).v0);
                piece = static_cast<u32>(smin(static_cast<s32>(remaining), 0x10000));
                if (written < 0) {
                    put(game, kState, 6u);
                    break;
                }
                if (remaining == 0u) break;
            }
        }
        // 0x08B2D78C(stream) ends the copy; a clean state appends four bytes.
        if (static_cast<s32>(func_08B2D78C(game, stream_handle)) >= 0) {
            call_address(game, 0x08C7A830u, {stream_handle, buffer, 4u});
        }
        cursor = word(game, 0x08D68D54u);
    }
    buffer = word(game, frame.at(0u));  // s3, loaded in the delay slot of the next call: before it
    const bool skip_tail = static_cast<s32>(func_08B2D2CC(game, stream_handle)) < 0;
    u32 total = 0xFFFFFFFFu;
    if (!skip_tail) {
        total = 0u;
        put(game, frame.at(0xCu), 0u);
        for (;;) {
            const s32 count = static_cast<s32>(call_address(game, 0x08C7A830u, {stream_handle, buffer, 0x10000u}).v0);
            if (count <= 0) {
                if (count < 0) {
                    put(game, kState, 7u);
                    total = 0xFFFFFFFFu;
                }
                break;
            }
            const u32 differs = gt_libc_memcmp(game, buffer, cursor, static_cast<u32>(count)) != 0u ? 1u : 0u;
            const u32 offset = static_cast<u32>(count) + word(game, frame.at(0xCu));
            const bool inside = offset < word(game, 0x08D68D50u);
            if (inside) cursor += static_cast<u32>(count);
            total += differs;
            put(game, frame.at(0xCu), offset);
            if (!(0xFFFF < count)) break;
        }
        // The offset goes back to the stream; a failing 0x08B2D7D8 or write leaves the count at -1.
        if (static_cast<s32>(func_08B2D7D8(game, stream_handle)) >= 0) {
            if (static_cast<s32>(call_address(game, 0x08C7A818u, {stream_handle, frame.at(0xCu), 4u}).v0) < 0) total = 0xFFFFFFFFu;
        } else {
            total = 0xFFFFFFFFu;
        }
    }
    put(game, frame.at(8u), total);
    call_address(game, 0x08C7A818u, {stream_handle, frame.at(8u), 4u});
    call_address(game, 0x08C7A840u, {stream_handle});
    put(game, kState, 1u);  // the delay slot of the close
    call_address(game, 0x08C7A9B8u, {file});
    return call_address(game, 0x08C7AA68u, {0u}).v0;
}

} // namespace gt::game
