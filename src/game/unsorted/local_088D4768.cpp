// Functions that share the helpers of this file.
#include "gt/globals/08CF6.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 sext(u32 value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<u32>(static_cast<s32>(value << shift) >> shift);
}

bool take_flag(Game &game, u32 object, u32 lock_offset, u32 flag_offset) {
    gt_libc_page_heap_heap_lock(game, object + lock_offset);
    const u32 flag = u8_at(game, object + flag_offset);
    put8(game, object + flag_offset, 0u);
    gt_libc_page_heap_heap_unlock(game, object + lock_offset);
    return flag != 0u;
}

} // namespace

// 0x088D4768 (a0 = the object, a1 = the call's first argument, a2 = a code; v0 = 1): a code other than -1 is stored in the object's byte +0x7A
// and becomes the value; -1 reads that byte, adds 1, sign-extends it and stores it back, and a value of 3 or more wraps to 0 (also stored). The
// value (sign-extended again) times 40 indexes the object from +0, and 0x08B09298(a1, object + 40 * value) is called.
GT_FUNCTION(0x088D4768u, copy_ring_entry_out, Word, (Game &game, Ptr<Object_088D46B8> object, Ptr<Object_088D4768_1> argument1, u32 code)) {
    GT_FRAME(0x10u);
    u32 value;
    if (code != 0xFFFFFFFFu) {
        object->code = code;
        value = code;
    } else {
        value = sext(object->code + 0x1u, 8u);
        object->code = value;
        if (static_cast<s32>(value) >= 3) {
            value = 0u;
            object->code = 0u;
        }
    }
    const u32 entry = sext(value, 8u);
    copy_ten_words(game, argument1, object + 0x28u * entry);
    return 0x1u;
}

// 0x08A17698: one-time setup of the two-link ring at 0x08CF6280 (its +4 points at itself and the head stores it) behind the
// "already done" byte 0x08CF6278: a non-zero byte skips it, and otherwise 0x08B6441C's answer decides whether the ring is built
// (0x08B64494 ends the init and 0x08B77B1C registers 0x08A17704). v0 = 0x08CF6280 on every path.
GT_FUNCTION(0x08A17698u, get_static_ring, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<u8> once = table_static_ring_is_ready;
    if (sext(*once, 8u) == 0u) {
        const u32 guard = static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(once)));
        if (guard != 0u) {
            const Ptr<Object_08A17698_ring> ring = pointer_cast<Object_08A17698_ring>(&g_static_ring);
            ring->f4 = ring;
            g_static_ring = ring;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(once));
            libc_atexit(game, 0x08A17704u);
        }
    }
    return &g_static_ring;
}

GT_FUNCTION(0x08ACD4F0u, signal_waiter_if_flag_taken, Void, (Game &game, Ptr<Object_08ACCB50>, Ptr<Object_08ACD404_1> object)) {
    bool again;
    {
        GT_FRAME(0x10u);
        again = take_flag(game, object, 0x84u, 0xE2u);
    }
    if (again) signal_waiter_locked(game, object + 0x58u);
}

GT_FUNCTION(0x08ACD8B4u, take_flag_and_wake_waiter, Void, (Game &game, Ptr<Object_08ACCB50>, Ptr<Object_08ACD7F4_1> object)) {
    bool again;
    {
        GT_FRAME(0x10u);
        again = take_flag(game, object, 0x80u, 0xCAu);
    }
    if (again) signal_waiter_locked(game, object + 0x54u);
}

// 0x08AD8A84 (a0 and a1 = two byte strings): a strcmp-like walk while both sign-extended bytes agree and the first is non-zero;
// v0 = 1 only when the walk ended on the first string's terminator and the second is terminated too (an unsigned sltiu of its
// sign-extended byte), and 0 otherwise.
GT_FUNCTION(0x08AD8A84u, is_string_equal, Word, (Game &game, u32 first, u32 second)) {
    u32 byte = *Ptr<u8>{first};
    if (sext(byte, 8u) != 0u) {
        u32 other = sext(*Ptr<u8>{second}, 8u);
        while (other != 0u && sext(byte, 8u) == other) {
            ++first;
            byte = *Ptr<u8>{first};
            ++second;
            if (sext(byte, 8u) == 0u) break;
            other = sext(*Ptr<u8>{second}, 8u);
            if (other == 0u) break;
        }
    }
    u32 answer = 0u;
    if (sext(byte, 8u) == 0u) answer = sext(*Ptr<u8>{second}, 8u) < 1u ? 1u : 0u;
    return answer;
}

} // namespace gt::game
