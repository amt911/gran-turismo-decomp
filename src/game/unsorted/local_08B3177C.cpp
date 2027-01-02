// Functions that share the helpers of this file.
#include "gt/globals/08CB6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/vector_math.hpp"


namespace gt::game {

using namespace structured;

namespace {

inline constexpr u32 lui_of(u32 address) { return (address + 0x8000u) & 0xFFFF0000u; }


} // namespace

// 0x08B3177C (self): while the field at +0xC is not negative, either restarts (state 8) when the stored 64-bit
// time is stale / more than 10 s away, or goes on with the update at 0x08B31600.
GT_FUNCTION(0x08B3177Cu, update_matching_session, Void, (Game &game, Ptr<Object_08B2F44C> self)) {
    GT_FRAME(0x10u);
    const u32 state = self->matching_id;
    if (static_cast<s32>(state) < 0) return;
    const u32 pending = self->pending;
    const u32 lock = self + 0x8FCu;
    if (pending != 0u) {
        self->pending = 0u;
        frame.close();
        func_08B3027C(game, self);
        return;
    }
    gt_libc_page_heap_heap_lock(game, lock);
    bool expired = false;
    if (self->is_enabled == 0u && signed_of(self->member_slots[14u].f88) < 0) {
        const u64 time = func_08B2E05C(game);
        const u32 low = static_cast<u32>(time);
        const s32 high = static_cast<s32>(time >> 32);
        const s32 limit_high = static_cast<s32>(self->member_slots[14u].f94);
        if (limit_high < high) {
            expired = true;
        } else if (limit_high == high) {
            expired = self->member_slots[14u].f90 < low;
        }
    }
    bool restart = expired;
    gt_libc_page_heap_heap_unlock(game, lock);
    if (!expired) {
        const u32 timed = self->is_timed;
        if (timed != 0u) {
            const u64 now = func_08B2E05C(game);
            const u32 now_low = static_cast<u32>(now);
            const u32 now_high = static_cast<u32>(now >> 32);
            const u32 start_low = self->start_low;
            const u32 start_high = self->start_high;
            u32 low = now_low - start_low;
            const u32 borrow = now_low < low ? 1u : 0u;
            u32 high = now_high - start_high - borrow;
            const u32 sign = static_cast<u32>(static_cast<s32>(high) >> 31);
            low ^= sign;
            high ^= sign;
            const u32 magnitude_low = low - sign;
            const u32 carry = low < magnitude_low ? 1u : 0u;
            const s32 magnitude_high = static_cast<s32>(high - sign - carry);
            if (magnitude_high > 0) {
                restart = true;
            } else if (magnitude_high == 0) {
                const u32 over = 0x00989680u < magnitude_low ? 1u : 0u;
                restart = over != 0u;
            }
        }
    }
    if (restart) {
        notify_event(game, self, 8u);
        frame.close();
        func_08B3027C(game, self);
        return;
    }
    frame.close();
    send_pending_slots(game, self);
}

// build_rotation_y(m, f12 = angle): m = the rotation by the angle about the second axis, built directly (the start of
// rotate_about_y without its input matrix; coefficients at 0x08CB69F0), stored C030, C000, C010, C020.
GT_FUNCTION(0x08B4F174u, build_rotation_y, Word, (Game &game, Ptr<Object_0886CBE8_1> matrix, float angle)) {
    const math::Vector series = math::load_vector(game, data_rotation_y_start_constants);
    math::store(game, matrix, math::rotation_about_y({math::sine(angle, series), math::cosine(angle, series)}));
    return lui_of(data_rotation_y_start_constants);
}

} // namespace gt::game
