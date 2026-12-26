// Functions that share the helpers of this file.
#include "gt/functions/088D.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Starts an object once its 64-bit deadline (+0x700) has been reached by its clock (+0x90). With none armed, one is armed and,
// if `flag` is set, waited for frame by frame. Returns 1 when started (now or before), 0 when the deadline is not waited out.
GT_FUNCTION(0x088D8918u, func_088D8918, Word, (Game &game, u32 self, u32 flag)) {
    Frame frame(game, 0x10u);
    if (u8_at(game, self + 0x6F8u) != 0u) return 1u;
    if (func_088D9E58(game, self) != 0u) func_088D6E9C(game, self);

    const u32 stored_low = word(game, self + 0x700u);
    const u32 stored_high = word(game, self + 0x704u);
    bool fire = true;
    if ((stored_low | stored_high) != 0u) {
        const u32 now_high = word(game, self + 0x94u);
        if (static_cast<s32>(now_high) < static_cast<s32>(stored_high)) return 0u;
        if (now_high == stored_high && word(game, self + 0x90u) < stored_low) return 0u;
    } else {
        const u64 deadline = func_088D9C24(game, self, stored_high, word(game, self + 0x90u), word(game, self + 0x94u));
        const u32 low = static_cast<u32>(deadline);
        const u32 high = static_cast<u32>(deadline >> 32);
        put(game, self + 0x700u, low);
        put(game, self + 0x704u, high);
        if ((flag & 0xFFu) == 0u) return 0u;
        const u32 now_high = word(game, self + 0x94u);
        if (static_cast<s32>(now_high) < static_cast<s32>(high)) {
            fire = false;
        } else if (now_high == high) {
            fire = word(game, self + 0x90u) >= low;
        }
    }
    if (!fire) {
        // Wait one frame at a time; 08B1A844 answering non-zero ends the wait early.
        while (func_08B1A844(game) == 0u) {
            func_08B2E2B8(game, 0x2710u);
            const u32 deadline_high = word(game, self + 0x704u);
            const u32 now_high = word(game, self + 0x94u);
            const u32 deadline_low = word(game, self + 0x700u);
            const u32 now_low = word(game, self + 0x90u);
            if (static_cast<s32>(now_high) < static_cast<s32>(deadline_high)) continue;
            if (now_high == deadline_high && now_low < deadline_low) continue;
            break;
        }
    }

    func_088FE6BC(game, word(game, self + 0x14u));
    const u32 started = u8_at(game, self + 0x6F8u);
    put(game, self + 0x6C0u, 0xFFFFFFFFu);
    put(game, self + 0x6C4u, 0xFFFFFFFFu);
    if (started == 0u) {
        const u32 stream = word(game, self + 0x14u);
        put8(game, self + 0x6F8u, 1u);
        func_088FE2EC(game, stream);
        func_08B28C74(game, self + 0x6CCu);
        func_08B1B99C(game, word(game, self + 0x6C8u));
        put(game, self + 0x6C8u, 0u);
    }
    func_088FE308(game, word(game, self + 0x14u));
    func_0896275C(game, self + 0x6A4u);
    const u32 holder = word(game, self + 0x6B8u);
    put(game, self + 0x6B4u, 0u);
    put(game, self + 0x6B8u, 0u);
    release_block(game, holder);
    put(game, self + 0x700u, 0u);
    put(game, self + 0x704u, 0u);
    put(game, self + 0x64Cu, 0u);
    put(game, self + 0x650u, 0u);
    return 1u;
}

// Under the lock 0x08CF6250: when the singleton 0x08CF6240 is null and the list of 08A17698 is not empty, copies the first node's
// holder to 0x08CF6244, then creates the 0x130-byte object, initialises it, stores it in the singleton and runs its vtable +8.
GT_FUNCTION(0x08A17818u, func_08A17818, Void, (Game &game)) {
    Frame frame(game, 0x30u);
    gt_libc_page_heap_heap_lock(game, 0x08CF6250u);
    u32 list = func_08A17698(game);
    if (word(game, list) != list && word(game, 0x08CF6240u) == 0u) {
        list = func_08A17698(game);
        const u32 node = word(game, list);
        if (node + 8u != 0x08CF6244u) {
            func_08B855E0(game, 0x08CF6244u, node + 8u);
            if (node + 0xCu != 0x08CF6248u) {
                const u32 incoming = word(game, node + 0xCu);
                if (incoming != 0u) gt_core_object_retain_weak(game, incoming);
                const u32 outgoing = word(game, 0x08CF6248u);
                if (outgoing != 0u) gt_core_object_release_weak(game, outgoing);
                put(game, 0x08CF6248u, word(game, node + 0xCu));
            }
        }
        list = func_08A17698(game);
        const u32 holder = word(game, list);
        func_08B5C094(game, holder);
        const u32 stored = word(game, holder + 0xCu);
        if (stored != 0u) gt_core_object_release_weak(game, stored);
        const u32 value = word(game, holder + 0x8u);
        if (value - 0xCu != 0x08D74FD0u && static_cast<s32>(func_08B60804(game, value - 0x4u, 0xFFFFFFFFu)) <= 0) {
            func_08B8542C(game, value - 0xCu);
        }
        func_08A5BC54(game, holder);
        const u32 previous = word(game, 0x08CF6244u);
        const u32 allocated = static_cast<u32>(func_08B62344(game, 0x130u));
        func_08B0DBF8(game, allocated);
        put(game, allocated, 0x08CD05C0u);
        if (func_08B0EA48(game, allocated, previous) != 0u) {
            put(game, allocated + 0x30u, 0x08A17A0Cu);
            put(game, allocated + 0x34u, 0u);
            put8(game, allocated + 0x68u, 1u);
            put(game, 0x08CF6240u, allocated);
            put8(game, allocated + 0x10Cu, 1u);
            put8(game, allocated + 0x128u, 0u);
            put(game, allocated + 0x124u, 0u);
            put(game, allocated + 0x120u, 0u);
            put(game, word(game, 0x08CF6240u) + 0x7Cu, 0u);
            put(game, word(game, 0x08CF6240u) + 0x74u, 0x08A17428u);
            put(game, word(game, 0x08CF6240u) + 0x78u, 0u);
            const u32 object = word(game, 0x08CF6240u);
            call_virtual(game, object, 8u, {object});
        } else {
            call_virtual(game, allocated, 4u, {allocated});
        }
    }
    gt_libc_page_heap_heap_unlock(game, 0x08CF6250u);
}

} // namespace gt::game
