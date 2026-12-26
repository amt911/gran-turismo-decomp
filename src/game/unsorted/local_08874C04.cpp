// Functions that share the helpers of this file.
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void retain(Game &game, u32 control) {
    if (control == 0u) return;
    put(game, control + 4u, word(game, control + 4u) + 1u);
}

void release(Game &game, u32 control) {
    if (control == 0u) return;
    const u32 count = word(game, control + 4u);
    put(game, control + 4u, count - 1u);
    if (count != 1u) return;
    call_virtual(game, control, 0x08u, {control});
    const u32 weak = word(game, control + 8u);
    put(game, control + 8u, weak - 1u);
    if (weak == 1u) call_virtual(game, control, 0x0Cu, {control});
}

} // namespace

// ---- 0x08874C04 ----
GT_FUNCTION(0x08874C04u, func_08874C04, Word, (Game &game, u32 self, u32 loader, u32 path)) {
    constexpr u32 kEmptyText = 0x08D75298u;
    Frame frame(game, 0x240u);
    const u32 holder = frame.at(0u);
    const u32 prefix = frame.at(8u);
    const u32 suffix = frame.at(0x28u);
    const u32 body = frame.at(0x48u);
    const u32 first_name = frame.at(0x108u);
    const u32 second_name = frame.at(0x188u);
    const u32 member = self + 0x14u;

    if ((u16_at(game, word(game, member) + 0x26u) & 1u) != 0u) {
        const u32 object = static_cast<u32>(func_08B62344(game, 0x68u));
        put(game, object, 0x08CBFB30u);
        put(game, object + 4u, 0u);
        put(game, object + 8u, 0u);
        put(game, object + 0xCu, kEmptyText + 0xCu);
        put(game, object + 0x10u, kEmptyText + 0xCu);
        for (u32 k = 0x14u; k < 0x24u; k += 4u) put(game, object + k, 0u);
        put8(game, object + 0x24u, 0u);
        put8(game, object + 0x25u, 0u);
        const u32 bits = word(game, object + 0x24u);
        put(game, object, 0x08CBFAF0u);
        put(game, object + 0x24u, bits & ~0x10000u);
        put(game, holder, object);
        const u32 control = static_cast<u32>(func_08B62344(game, 0x10u));
        put(game, control, 0x08CBFBB0u);
        put(game, control + 4u, 1u);
        put(game, control + 0xCu, object);
        put(game, control + 8u, 1u);
        put(game, holder + 4u, control);
        func_08B8E380(game, holder + 4u, object, object);

        const u32 new_object = word(game, holder);
        const u32 old_object = word(game, member);
        const u32 new_control = word(game, holder + 4u);
        const u32 old_control = word(game, member + 4u);
        put(game, holder, old_object);
        put(game, member, new_object);
        put(game, member + 4u, new_control);
        put(game, holder + 4u, old_control);
        release(game, old_control);
    }

    put8(game, body, 0u);
    put8(game, suffix, 0u);
    put8(game, prefix, 0u);
    u32 length = 0u;
    u32 start = 0u;
    u32 skip = 0u;
    if (u8_at(game, path) != 0u) {
        s32 colon = -1;
        s32 percent = -1;
        u32 c = u8_at(game, path);
        do {
            const s32 signed_c = static_cast<s8>(c);
            if (signed_c == ':') colon = static_cast<s32>(length);
            if (signed_c == '%') percent = static_cast<s32>(length);
            ++length;
            c = u8_at(game, path + length);
        } while (c != 0u);
        if (colon >= 0) {
            gt_libc_memcpy(game, prefix, path, static_cast<u32>(colon));
            skip = static_cast<u32>(colon) + 1u;
            put8(game, prefix + static_cast<u32>(colon), 0u);
            start = skip;
        }
        if (percent >= 0) {
            length = length - static_cast<u32>(percent) - 1u;
            gt_libc_memcpy(game, suffix, path + static_cast<u32>(percent) + 1u, length);
            put8(game, suffix + length, 0u);
            length = static_cast<u32>(percent);
        }
    }
    length -= start;
    gt_libc_memcpy(game, body, path + skip, length);
    put8(game, body + length, 0u);

    u32 name = path;
    u32 extra = 0u;
    if (gt_libc_strcmp(game, prefix, 0x08C9F99Cu) == 0u) {
        gt_libc_sprintf(game, first_name, 0x08C9F9A4u, body);
        const u32 present = func_0886AF64(game, loader);
        name = first_name;
        if (present != 0u) {
            gt_libc_sprintf(game, second_name, 0x08C9F9B8u, body);
            extra = second_name;
        }
    }
    const u32 entry = word(game, member);
    put(game, entry + 0x24u, word(game, entry + 0x24u) | 0x10000u);
    u32 record = word(game, member);
    put(game, record + 8u, func_0886B0A4(game, loader));
    record = word(game, member);
    put(game, record + 4u, func_0886B0C8(game, loader));
    const u32 file = word(game, member);
    if (extra != 0u) {
        put8(game, file + 0x24u, 2u);
        const u32 length_extra = gt_libc_strlen(game, extra);
        func_08B945C4(game, file + 0xCu, extra, length_extra);
        const u32 length_name = gt_libc_strlen(game, name);
        func_08B945C4(game, file + 0x10u, name, length_name);
    } else {
        put8(game, file + 0x24u, 1u);
        const u32 length_name = gt_libc_strlen(game, name);
        func_08B945C4(game, file + 0xCu, name, length_name);
    }
    func_08B99268(game, member);
    func_0886BC14(game, loader);
    return 1u;
}

// ---- 0x088D81C4 ----
GT_FUNCTION(0x088D81C4u, func_088D81C4, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x110u);
    const u32 pair_frame = frame.at(0u);
    const u32 path = frame.at(8u);
    const u32 stat = frame.at(0x48u);
    const u32 found = frame.at(0x90u);
    const u32 name = self + 4u;
    const u32 pair_member = self + 0x6B4u;

    for (;;) {
        func_08B28C44(game, self + 0x6CCu);
        if (word(game, self + 0x14u) != 0u && u8_at(game, self + 0x6F8u) == 0u) {
            put8(game, path + 0u, 'c');
            put8(game, path + 1u, 'r');
            put8(game, path + 3u, '/');
            put8(game, path + 2u, 's');
            func_088D5FDC(game, name, path + 4u, 0x3Cu);
            func_08B0EC60(game, found, path);
            for (u32 k = 0u; k < 0x3Cu; k += 4u) put(game, stat + k, word(game, found + k));

            const u32 status = word(game, stat);
            const u32 size = word(game, stat + 0x10u);
            const u32 old_control = word(game, pair_member + 4u);
            put(game, pair_member, 0u);
            const u32 wanted = (status == 0u) ? size : 0u;
            put(game, pair_member + 4u, 0u);
            release(game, old_control);

            if (wanted != 0u) {
                const u32 source = func_089624EC(game, self + 0x6A4u);
                const u32 holder = word(game, source);
                u32 value = 0u;
                if (holder != 0u) {
                    const u32 mutex = holder + 0x6Cu;
                    func_08B34888(game, mutex);
                    value = func_08B2CB18(game, holder + 8u, wanted, 0x80u);
                    func_08B34B24(game, mutex);
                    const u32 control = word(game, source + 4u);
                    const u32 object = word(game, source);
                    retain(game, control);
                    put(game, pair_frame, value);
                    retain(game, control);
                    retain(game, control);

                    const u32 node = static_cast<u32>(func_08B62344(game, 0x18u));
                    put(game, node + 4u, 1u);
                    put(game, node, 0x08CC2F90u);
                    put(game, node + 0xCu, value);
                    put(game, node + 8u, 1u);
                    put(game, node + 0x10u, object);
                    put(game, node + 0x14u, control);
                    retain(game, control);
                    put(game, pair_frame + 4u, node);
                    release(game, control);
                    if (word(game, pair_frame + 4u) == 0u) {
                        const u32 mutex2 = object + 0x6Cu;
                        func_08B34888(game, mutex2);
                        func_08B2CE7C(game, object + 8u, value);
                        const u32 used = func_08B2D1A8(game, object + 8u);
                        if (used == word(game, object + 0x68u)) func_08B34CA0(game, mutex2);
                        func_08B34B24(game, mutex2);
                    }
                    release(game, control);
                    func_08B8E380(game, pair_frame + 4u, value, value);
                    release(game, control);
                } else {
                    put(game, pair_frame, 0u);
                    put(game, pair_frame + 4u, 0u);
                }

                const u32 next_control = word(game, pair_frame + 4u);
                const u32 previous = word(game, pair_member + 4u);
                put(game, pair_member, word(game, pair_frame));
                if (next_control != previous) {
                    retain(game, next_control);
                    const u32 displaced = word(game, pair_member + 4u);
                    release(game, displaced);
                    put(game, pair_member + 4u, next_control);
                }
                release(game, word(game, pair_frame + 4u));
                func_088FE08C(game, word(game, self + 0x18u), path, word(game, pair_member), wanted);
            }

            func_088D6048(game, name, path, 0x40u);
            const u32 extra = word(game, self + 0x640u);
            if (extra != 0u) {
                func_088E6A9C(game, extra, path, word(game, self + 0x6C0u), word(game, self + 0x6C4u));
            }
            const u32 screen = word(game, self + 0x130u);
            const u32 low = word(game, self + 0x6C0u);
            const u32 high = word(game, self + 0x6C4u);
            put(game, screen + 0x20u, low);
            put(game, screen + 0x24u, high);
            func_088FF228(game, word(game, self + 0x14u), path);
        }
        const u32 quit = u8_at(game, self + 0x6F8u);
        if (quit != 0u) return quit;
    }
}

} // namespace gt::game
