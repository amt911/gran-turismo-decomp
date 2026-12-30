// Structured rewrites of functions from 08938808 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0893.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Sets the value a2 for key a1 in the object a0: 0x08939F4C locks, 0x0893A174 looks the key up; a found index runs
// 0x0893A3DC, copies the value with 0x08B79A88 and commits with 0x0893A13C; 0x08939F54 unlocks. Returns 1 if it ran.
GT_FUNCTION(0x0893A414u, update_entry_by_key, Word, (Game &game, Ptr<Object_08939F4C> object, u32 key, Ptr<Object_0880D054_2> value)) {
    GT_FRAME(0x20u);
    func_08939F4C(game, object);
    const u32 index = find_used_entry_by_key(game, object, key);
    u32 ran = 0u;
    if (index != 0xFFFFFFFFu) {
        ran = 1u;
        const Ptr<u8> destination = get_element_at_offset_sixteen(game, object, index);
        gt_libc_memcpy(game, value, destination, object->entry_size);
        increment_entry_counter(game, object, index);
    }
    func_08939F54(game, object);
    return ran;
}

// Converts four bytes into four floats: the first and third as hundredths, the second and fourth as byte * 5 * 9.8.
GT_FUNCTION(0x089416D4u, convert_four_bytes_to_floats, Void, (Game &game, Ptr<float> first_out, Ptr<float> second_out, Ptr<float> third_out, Ptr<float> fourth_out, u32 first_channel, u32 second_channel, u32 third_channel, u32 fourth_channel)) {
    const float first = static_cast<float>(static_cast<s32>(first_channel & 0xFFu));
    const float second = static_cast<float>(static_cast<s32>(second_channel & 0xFFu));
    const float third = static_cast<float>(static_cast<s32>(third_channel & 0xFFu));
    const float fourth = static_cast<float>(static_cast<s32>(fourth_channel & 0xFFu));
    *first_out = first * 0.01f;
    *second_out = second * 5.0f * 9.8f;
    *third_out = third * 0.01f;
    *fourth_out = fourth * 5.0f * 9.8f;
}

} // namespace gt::game
