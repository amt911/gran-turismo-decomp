// Structured rewrites of functions from 08AEB908 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C92.hpp"
#include "gt/globals/08D41.hpp"
#include "gt/types/08AE.hpp"
#include "gt/types/08AF.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/threads.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AEB908 {

using namespace gt::game::structured;

} // namespace st_08AEB908
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AEB908;

// Calls the import platform::wait_semaphore(*a0, 1, 0) when a0 is non-null; leaves its result in v0, or v0 untouched.
GT_FUNCTION(0x08AEB908u, wait_semaphore_if_present, Void, (Game &game, Ptr<u32> handle)) {
    GT_FRAME(0x10u);
    if (handle != 0u) platform::wait_semaphore(game, *handle, 1, 0u);
}

// Calls the import platform::signal_semaphore(*a0, 1) when a0 is non-null; leaves its result in v0, or v0 untouched.
GT_FUNCTION(0x08AEB930u, signal_semaphore_if_present, Void, (Game &game, Ptr<u32> handle)) {
    GT_FRAME(0x10u);
    if (handle != 0u) platform::signal_semaphore(game, *handle, 1);
}

// Asks 0x08AEDA20(0x08C92364, a1) for an object; when it returns one, stores min(a1, 0x4000) (1 when a1 <= 0)
// at its +0x60A4 as a halfword and returns that value, else returns 0.
GT_FUNCTION(0x08AEDBF8u, set_record_clamped_value, Void, (Game &game, u32 index, Ptr<Object_08AEDBF8_1> count)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08AEDA20_result> object = get_available_record(game, index, text_08C92364);
    if (object == 0u) return;
    const Ptr<Object_08AEDBF8_1> value = signed_of(count) <= 0 ? Ptr<Object_08AEDBF8_1>(1u) : Ptr<Object_08AEDBF8_1>(signed_of(count) < 0x4000 ? count : Ptr<Object_08AEDBF8_1>(0x4000u));
    object->clamped_value = value;
}

// Asks 0x08AEDA20(index, 0) for an object and returns the 64-bit value at its +0x60A8 (0 when there is none).
GT_FUNCTION(0x08AEDCF4u, get_record_long_value_2, DoubleWord, (Game &game, u32 index)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08AEDA20_result> object = get_available_record(game, index, 0u);
    if (object == 0u) {
        return pair(0u, 0u);
    }
    return pair(object->long_value_low, object->long_value_high);
}

// Clears bit 0 of the byte at +4 of entry a0 (0x38 bytes each) of the table whose pointer is at 0x08D41B6C.
GT_FUNCTION(0x08AEF1A8u, clear_entry_flag, Void, (Game &game, u32 index)) {
    const Ptr<Object_08AEF1A8_entry> entry = g_channel_entry_array + index * 0x38u;
    const u32 value = entry->f4 & ~1u;
    entry->f4 = value;
}

// Calls 0x08AEFD90(index, 0x08C926AC) and returns the word at its result + 0x20 minus the word at + 0x24, or -1 when it
// returns null.
GT_FUNCTION(0x08AF0978u, get_channel_ring_free_space, Word, (Game &game, u32 index)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08AF0978_object> object = get_active_record_3(game, index, text_08C926AC);
    if (object == 0u) {
        return 0xFFFFFFFFu;
    }
    return object->f20 - object->f24;
}

} // namespace gt::game

