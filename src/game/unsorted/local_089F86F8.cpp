// Functions that share the helpers of this file.
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CC7.hpp"
#include "gt/globals/08D68.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/08AE.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/machine.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Packs four colour channels into one word: red in the low byte, then green, blue and alpha.
void put_packed_colour(Game &game, u32 address, u32 red, u32 green, u32 blue, u32 alpha) {
    put(game, address, (red & 0xFFu) | ((green & 0xFFu) << 8) | ((blue & 0xFFu) << 16) | (alpha << 24));
}

} // namespace

// Constructor of the object: writes the vtable 0x08CC7C38 and the slot +0x38 = 0x08CC7E24, runs 0x08BE5B74 on the array at
// +0xA8, frees it with 0x08A5BC54 when it has storage, then runs the base constructor 0x089D8D30 and gives its result.
GT_FUNCTION(0x089F86F8u, mFaceColorInterpolator_destroy_2, Word, (Game &game, Ptr<mFaceColorInterpolator> object)) {
    GT_FRAME(0x20u);
    object->method_table = pointer_cast<Object_089F78A4_0>(methods_of_mFaceColorInterpolator);
    object->f38 = methods_08CC7E24;
    const Ptr<Object_08BE834C> end = pointer_cast<Object_08BE834C>(object->records.end);
    destroy_face_color_interpolator_elements(game, pointer_cast<Object_08BE5B74>(object->records.begin), end, frame.at(0u));
    const Ptr<Object_08BE834C> data = pointer_cast<Object_08BE834C>(object->records.begin);
    object->records.capacity;
    if (data != 0u) free_memory(game, data);
    return mInterpolator_destroy_2(game, pointer_cast<mInterpolator>(object));
}

// Stores the four channels as the colour word at +0x44 of the object.
GT_FUNCTION(0x08A4CE88u, set_colour_2, Void, (Game &game, Ptr<Object_08A4CE88> object, u32 red, u32 green, u32 blue, u32 alpha)) {
    put_packed_colour(game, object + 0x44u, red, green, blue, alpha);
}

// Stores the four channels as the colour word at +0x3C of the object.
GT_FUNCTION(0x08A4D6C8u, set_colour_3, Void, (Game &game, Ptr<Object_08A4D6C8> object, u32 red, u32 green, u32 blue, u32 alpha)) {
    put_packed_colour(game, object + 0x3Cu, red, green, blue, alpha);
}

// Stores the four channels as the colour word at +0x40 of the object.
GT_FUNCTION(0x08A4D6F4u, set_colour_4, Void, (Game &game, Ptr<Object_08A4D6F4> object, u32 red, u32 green, u32 blue, u32 alpha)) {
    put_packed_colour(game, object + 0x40u, red, green, blue, alpha);
}

// Reads 4 bytes through the stream's virtual slot 0x110 and stores them in *out as a big-endian word (zero first).
GT_FUNCTION(0x08AA1B84u, read_big_endian_word, Void, (Game &game, u32 stream, Ptr<Object_08AA1B84_1> out)) {
    GT_FRAME(0x20u);
    call_virtual(game, stream, 0x110u, {stream, frame.at(0u), 4u});
    out->f0 = 0u;
    u32 value = 0u;
    for (u32 i = 0u; i < 4u; ++i) value = (value << 8) | u8_at(game, frame.at(i));
    out->f0 = value;
}

// Walks the chain from object+0x1C; every node whose (s32)word(+8) >> shift equals the key goes to 0x08AE740C.
// Gives what the last step left: that call's result, or the end-of-chain test.
GT_FUNCTION(0x08AE753Cu, release_matching_voice_groups, Word, (Game &game, Ptr<Object_08AE753C> object, u32 key, u32 shift)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08AE740C> link = object->link;
    Ptr<Object_08AE740C> result = signed_of(link->f8) < 0 ? 1u : 0u;
    Ptr<Object_08AE740C> node = result == 0u ? link : nullptr;
    while (node != 0u) {
        const Ptr<Object_08AE740C> next = node->f4;
        const u32 value = static_cast<u32>(signed_of(node->f8) >> (shift & 31u));
        result = signed_of(next->f8) < 0 ? 1u : 0u;
        const Ptr<Object_08AE740C> following = result == 0u ? next : nullptr;
        if (value == key) result = release_voice_group(game, node);
        node = following;
    }
    return result;
}

// Closes according to the state word 0x08D68CFC: 2 closes both 0x08CB5400 and 0x08CB541C, 3 runs platform::usb_deactivate first,
// 1 closes only the second. Clears the state.
GT_FUNCTION(0x08B2D45Cu, stop_usb_drivers, Void, (Game &game)) {
    constexpr Ptr<Object_08B2D45C_state_address> state_address = &g_usb_device_state;
    GT_FRAME(0x10u);
    const u32 state = state_address->state;
    if (state == 1u || state == 2u || state == 3u) {
        if (state == 3u) platform::usb_deactivate(game, later_argument(game, 0u));  // sceUsbDeactivate: a0 is what was left there
        if (state != 1u) platform::usb_stop(game, text_08CB5400, 0u, 0u);
        platform::usb_stop(game, text_08CB541C, 0u, 0u);
    }
    state_address->state = 0u;
}

} // namespace gt::game
