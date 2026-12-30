// Functions that share the helpers of this file.
#include "gt/types/08AC.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/sound.hpp"

namespace gt::game {

using namespace structured;

namespace {

bool probe_record(Game &game, u32 obj, u32 sp, s32 atrac_id) {
    put(game, obj + 0x2Cu, static_cast<u32>(atrac_id));
    if (platform::atrac_is_second_buffer_needed(game, atrac_id) != 0) return false;
    if (platform::atrac_get_remain_frame(game, word(game, obj + 0x2Cu), sp + 0x4u) != 0) return false;
    const u32 val = word(game, sp + 0x4u);
    put(game, sp, 0u);
    const u32 half_src = static_cast<s32>(val) < 0 ? 0u : val;
    // The handle at +0x2C is loaded before the stores that follow (obj may overlap the stack buffers).
    const u32 handle_size = word(game, obj + 0x2Cu);
    put(game, obj + 0x30u, 2u);
    put(game, obj + 0x38u, static_cast<u32>(static_cast<s32>(half_src) / 2));
    if (platform::atrac_get_max_sample(game, handle_size, sp + 0x8u) < 0) return false;
    const u32 position = word(game, sp + 0x8u);
    const u32 handle_bounds = word(game, obj + 0x2Cu);
    put(game, obj + 0x34u, position);
    put(game, sp + 0xCu, 0u);
    put(game, sp + 0x10u, 0u);
    put(game, sp + 0x14u, 0u);
    if (platform::atrac_get_sound_sample(game, handle_bounds, sp + 0xCu, sp + 0x10u, sp + 0x14u) < 0) {
          // delay slot of the failure branch
        return false;
    }
    s32 lo = static_cast<s32>(word(game, sp + 0x10u));
    u32 a0v = word(game, sp + 0xCu);
    u32 loop_end = word(game, sp + 0x14u);
    const bool direct = lo < 0 || static_cast<s32>(a0v) < lo || static_cast<s32>(loop_end) < 0 ||
                        static_cast<s32>(a0v) < static_cast<s32>(loop_end);
    if (!direct) {
        platform::atrac_set_loop_num(game, word(game, obj + 0x2Cu), -1);
        lo = static_cast<s32>(word(game, sp + 0x10u));
        a0v = word(game, sp + 0xCu);
        loop_end = word(game, sp + 0x14u);
    }
      // $a1 at the closing call
    put(game, obj + 0x3Cu, a0v);
    put(game, obj + 0x40u, static_cast<u32>(lo));
    put(game, obj + 0x44u, loop_end);
    return true;
}

} // namespace

GT_FUNCTION(0x08AC6FE0u, set_atrac_data, Word, (Game &game, Ptr<Object_08AC6FE0> obj, u32 arg1, u32 arg2)) {
    GT_FRAME(0x30u);
    const u32 sp = frame.at(0u);
    gt_libc_page_heap_heap_lock(game, obj);
    obj->f28 = 1u;
    bool ok = false;
    const s32 atrac_id = platform::atrac_set_data_and_get_id(game, arg1, arg2);
    if (atrac_id >= 0) ok = probe_record(game, obj, sp, atrac_id);
    if (ok) obj->f28 = 0u;
    gt_libc_page_heap_heap_unlock(game, obj);
    return ok ? 1u : 0u;
}

} // namespace gt::game
