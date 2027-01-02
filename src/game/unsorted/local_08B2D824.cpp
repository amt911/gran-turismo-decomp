// Functions that share the helpers of this file.
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08D68.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/files.hpp"
#include "gt/platform/threads.hpp"

namespace gt::game {

using namespace structured;

namespace {

s32 smin(s32 a, s32 b) {
    return a < b ? a : b;
}

void put_unaligned_word(Game &game, u32 address, u32 value) {
    for (unsigned i = 0; i < 4u; ++i) put8(game, address + i, static_cast<u8>(value >> (8u * i)));
}

} // namespace

// 0x08B2D824 (a0 unused, object = an argument block whose first word it reads): a worker entry. It opens 0x08CB5454 (the
// first result must not be negative), prepares a stream from it (platform::try_allocate_from_fixed_pool / platform::devctl / platform::open) and writes a
// header: the word of 0x08D68D50 at the stream buffer, four bytes, then four bytes of zeros; the unaligned word the
// header covers is checked. It then copies the block at 0x08D68D54 (0x08D68D50 bytes, 0x10000 at a time, 08C7A818
// per piece, 08B2D2CC between the last piece and the block) and reads back in 0x10000-byte chunks, comparing each with
// 08B36170 against the block and counting the matches, until a chunk is shorter than 0x10000. Finally the count is
// written (twice), the stream is closed and the thread state 0x08D68CF8 goes 5 -> 1; v0 = platform::exit_delete_thread(0)'s result.
// Error paths close the handle, set the state (2, 3, 4, 6 or 7) and keep going (or answer 0 for the first two).
GT_FUNCTION(0x08B2D824u, run_usb_send_verify_thread, Word, (Game &game, u32, Ptr<Object_08B2D824_1> object)) {
    GT_FRAME(0x70u);
    GT_LOCAL(u32[2], local_0, 0u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32[2], local_10, 0x10u);
    GT_LOCAL(u32[3], local_18, 0x18u);
    constexpr u32 kState = &g_usb_send_state;
    const u32 argument_word = object->f0;
    // platform::create_fixed_pool(0x08CB5454, 2, 0, 0x10000, 1, {8, 0x40}).
    local_10[0] = 8u;
    local_10[1] = 0x40u;
    const s32 handle = static_cast<s32>(
        static_cast<u32>(platform::create_fixed_pool(game, text_08CB5454, 2, 0u, 0x10000u, 1u, address_of(local_10[0]))));
    if (handle < 0) {
        put(game, kState, 2u);
        return 0u;
    }
    const u32 file = static_cast<u32>(handle);
    if (platform::try_allocate_from_fixed_pool(game, file, address_of(local_0[0])) < 0) {
        platform::delete_fixed_pool(game, file);
        put(game, kState, 2u);
        return 0u;
    }
    // platform::devctl(0x08CB542C, 0x03435005, {0xC, argument_word, 0}, 0xC, sp + 0x24, 0x10).
    local_18[0] = 0xCu;
    local_18[1] = argument_word;
    local_18[2] = 0u;
    if (platform::devctl(game, text_08CB542C, 0x03435005u, address_of(local_18[0]), 0xC, frame.at(0x24u), 0x10) < 0) {
        platform::delete_fixed_pool(game, file);  // the state store is the delay slot of the jump out, after the close
        put(game, kState, 3u);
        return 0u;
    }
    const s32 stream = platform::open(game, frame.at(0x24u), 3, 0);
    if (stream < 0) {
        platform::delete_fixed_pool(game, file);
        put(game, kState, 4u);
        return 0u;
    }
    const u32 stream_handle = static_cast<u32>(stream);
    put(game, kState, 5u);  // the delay slot of the next call
    if (static_cast<s32>(send_value_two(game, stream_handle)) < 0) platform::delete_fixed_pool(game, file);
    // The header: 0x08D68D50's word at the stream buffer (an unaligned store), then four bytes.
    const u32 header_target = local_0[0];
    put_unaligned_word(game, header_target, g_usb_send_remaining);
    if (platform::write(game, stream_handle, local_0[0], 4) < 0) {
        put(game, kState, 6u);  // the delay slot of the close
        platform::delete_fixed_pool(game, file);
    }
    if (static_cast<s32>(send_value_one(game, stream_handle)) < 0)
        platform::delete_fixed_pool(game, file);  // object = [sp] was loaded in the branch's delay slot
    if (platform::read(game, stream_handle, local_0[0], 4) < 0) {
        put(game, kState, 7u);  // the delay slot of the close
        platform::delete_fixed_pool(game, file);
    }
    u32 buffer = local_0[0];  // s3
    // The unaligned word the header covers: it must be zero.
    const u32 header = (u32(Ptr<Object_0880D054_2>(buffer)->buffer[0u]) | Ptr<Object_0880D054_2>(buffer)->buffer[1u] << 8u |
           u32(Ptr<Object_0880D054_2>(buffer)->buffer[2u]) << 16u | static_cast<u32>(Ptr<Object_0880D054_2>(buffer)->buffer[3u]) << 24u);
    local_0[1] = header;
    if (header != 0u) {
        put(game, kState, 7u);  // the delay slot of the close
        platform::delete_fixed_pool(game, file);
        buffer = local_0[0];
    }
    // Copy the block at 0x08D68D54 (0x08D68D50 bytes) through the stream buffer, 0x10000 at a time. A failing
    // 0x08B2D7D8 skips the copy and goes straight to 0x08B2D2CC with the block's base as the cursor.
    u32 remaining = g_usb_send_remaining;
    u32 piece = static_cast<u32>(smin(static_cast<s32>(remaining), 0x10000));
    Ptr<u8> source = g_usb_send_source;
    const bool seek_failed = static_cast<s32>(send_value_two(game, stream_handle)) < 0;
    u32 cursor;
    if (seek_failed) {
        cursor = g_usb_send_source;
    } else {
        if (remaining != 0u) {
            for (;;) {
                gt_libc_memcpy(game, buffer, source, piece);  // memcpy(buffer, source, piece)
                remaining -= piece;
                source += piece;
                bool stop = false;
                if (remaining == 0u) stop = static_cast<s32>(send_value_zero(game, stream_handle)) < 0;
                if (stop) break;
                const s32 written = platform::write(game, stream_handle, buffer, piece);
                piece = static_cast<u32>(smin(static_cast<s32>(remaining), 0x10000));
                if (written < 0) {
                    put(game, kState, 6u);
                    break;
                }
                if (remaining == 0u) break;
            }
        }
        // 0x08B2D78C(stream) ends the copy; a clean state appends four bytes.
        if (static_cast<s32>(send_value_one(game, stream_handle)) >= 0) {
            platform::read(game, stream_handle, buffer, 4);
        }
        cursor = g_usb_send_source;
    }
    buffer = local_0[0];  // s3, loaded in the delay slot of the next call: before it
    const bool skip_tail = static_cast<s32>(send_value_zero(game, stream_handle)) < 0;
    u32 total = 0xFFFFFFFFu;
    if (!skip_tail) {
        total = 0u;
        local_C = 0u;
        for (;;) {
            const s32 count = platform::read(game, stream_handle, buffer, 0x10000);
            if (count <= 0) {
                if (count < 0) {
                    put(game, kState, 7u);
                    total = 0xFFFFFFFFu;
                }
                break;
            }
            const u32 differs = gt_libc_memcmp(game, buffer, cursor, static_cast<u32>(count)) != 0u ? 1u : 0u;
            const u32 offset = static_cast<u32>(count) + local_C;
            const bool inside = offset < g_usb_send_remaining;
            if (inside) cursor += static_cast<u32>(count);
            total += differs;
            local_C = offset;
            if (!(0xFFFF < count)) break;
        }
        // The offset goes back to the stream; a failing 0x08B2D7D8 or write leaves the count at -1.
        if (static_cast<s32>(send_value_two(game, stream_handle)) >= 0) {
            if (platform::write(game, stream_handle, address_of(local_C), 4) < 0) total = 0xFFFFFFFFu;
        } else {
            total = 0xFFFFFFFFu;
        }
    }
    local_8 = total;
    platform::write(game, stream_handle, address_of(local_8), 4);
    platform::close(game, stream_handle);
    put(game, kState, 1u);  // the delay slot of the close
    platform::delete_fixed_pool(game, file);
    return platform::exit_delete_thread(game, 0);
}

} // namespace gt::game
