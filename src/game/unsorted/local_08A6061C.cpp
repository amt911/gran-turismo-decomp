// Functions that share the helpers of this file.
#include "gt/globals/08C91.hpp"
#include "gt/globals/08C92.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08D41.hpp"
#include "gt/types/08AE.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/threads.hpp"
#include "gt/sound/echo.hpp"
#include "gt/sound/voices.hpp"


namespace gt::game {

using namespace structured;

namespace {

// The shape shared by these operators: out = make(this's +0x14 combined with the held object's virtual +0x4C).
template <typename Combine>
void held_value_op(Game &game, u32 self, u32 out, u32 holder, void (*make)(Game &, u32, u32), Combine combine) {
    const u32 held = word(game, holder);
    const u32 mine = word(game, self + 0x14u);
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (held == 0u) gt_core_null_object_check(game);
    const u32 theirs = call_virtual(game, held, 0x4Cu, {held}).v0;
    make(game, address_of(local_0), combine(mine, theirs));
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    gt_core_holder_destroy(game, &local_0);
}

} // namespace

// bitwise_and_word_field_with_boxed(this, holder *out, _, holder): out = hUInt_new_object_for_2 of this's +0x14 and'ed with the held object's virtual +0x4C.
GT_FUNCTION(0x08A6061Cu, bitwise_and_word_field_with_boxed, Void, (Game &game, u32 self, u32 out, u32, u32 holder)) {
    held_value_op(game, self, out, holder, with_words<hUInt_new_object_for_2>, [](u32 a, u32 b) { return a & b; });
}

// bitwise_or_word_field_with_boxed(this, holder *out, _, holder): out = hUInt_new_object_for_2 of this's +0x14 or'ed with the held object's virtual +0x4C.
GT_FUNCTION(0x08A6069Cu, bitwise_or_word_field_with_boxed, Void, (Game &game, u32 self, u32 out, u32, u32 holder)) {
    held_value_op(game, self, out, holder, with_words<hUInt_new_object_for_2>, [](u32 a, u32 b) { return a | b; });
}

// int_value_shift_left(this, holder *out, _, holder): out = an int value (adhoc_new_integer_object) of this's +0x14 shifted left by the held object's
// virtual +0x4C.
GT_FUNCTION(0x08A867C8u, int_value_shift_left, Void, (Game &game, u32 self, u32 out, u32, u32 holder)) {
    held_value_op(game, self, out, holder, adhoc_new_integer_object, [](u32 a, u32 b) { return a << (b & 31u); });
}

// Starts the subsystem: opens `name` with 0x08B83CE8, sets up 0x08B8443C/0x08B844D0, allocates `count` records of 0x6C bytes
// and gets a handle from platform::create_semaphore. Returns 1, or 0 after cleanup (logs when 0x08CDFB3C & 1).
GT_FUNCTION(0x08AEC030u, initialize_sas_system, Word, (Game &game, u32 count, u32 name)) {
    constexpr Ptr<Object_08AEC030_handle_address> handle_address = &g_sas_handle_address;
    constexpr Ptr<Object_08AEC030_records_address> records_address = &g_records_address;
    GT_FRAME(0x10u);
    const auto log = [&](u32 line, u32 message) {
        if ((g_log_flags->flags & 1u) != 0u) log_formatted_message(game, g_logger->log_handle, text_08C91F50, line, message);
    };
    const auto cleanup = [&]() -> u32 {
        if (static_cast<s32>(handle_address->semaphore) >= 0) platform::delete_semaphore(game, handle_address->semaphore);
        if (records_address->hook != 0u) call_hook_if_non_null(game, records_address->hook);
        sound::stop_voices(game);
        return 0u;
    };
    handle_address->semaphore = 0xFFFFFFFFu;
    const u32 opened = sound::start_voices(game, name);
    if (static_cast<s32>(opened) < 0) {
        log(0x553u, text_08C920BC);
        return cleanup();
    }
    sound::switch_echo(game, 1u, 0u);
    sound::set_echo_volume(game, 0u, 0u);
    g_sas_system_count = count;
    const u32 records = allocate_aligned_block_2(game, count * 0x6Cu, 1u);
    records_address->hook = records;
    if (records == 0u) return cleanup();
    const s32 handle = platform::create_semaphore(game, text_08C92084, 0u, 1, 1, 0u);
    handle_address->semaphore = handle;
    if (handle < 0) {
        log(0x569u, text_08C9209C);
        return cleanup();
    }
    g_sas_system_is_ready = 1u;
    return 1u;
}

} // namespace gt::game
