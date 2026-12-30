// Functions that share the helpers of this file.
#include "gt/globals/08C89.hpp"
#include "gt/globals/08C8A.hpp"
#include "gt/globals/08CC0.hpp"
#include "gt/globals/08CC4.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/08A0.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Initialises a static object record once, under the guard at `guard`, and returns the record; the high word is what v1
// holds at the end (the second list of the object once it has been built).
u64 static_object_record(Game &game, u32 guard, u32 object, u32 pointer, u32 class_pointer) {
    GT_FRAME(0x10u);
    if (s8_at(game, guard) == 0) {
        const u64 acquired = cxa_guard_acquire(game, guard);
        if (static_cast<u32>(acquired) != 0u) {
            put(game, object + 8u, pointer);
            put(game, object + 4u, 0u);
            put(game, object + 12u, 0u);
            put(game, object + 20u, 0u);
            put(game, object + 36u, 0u);
            put(game, object + 16u, 0u);
            put(game, object + 32u, 0u);
            put(game, object + 28u, 0u);
            put(game, object + 44u, 0u);
            put(game, object, class_pointer);
            put(game, object + 48u, 0u);
            (void)cxa_guard_release(game, guard);
            return pair(object, object + 0x1Cu);  // v1 still holds the second list of the object
        }
        return pair(object, static_cast<u32>(acquired >> 32));
    }
    return pair(object, object & 0xFFFF0000u);
}

// Releases a text record unless it is the static empty record or its reference count stays positive.
void release_text_083(Game &game, u32 text) {
    const u32 header = text - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0) String_free_block(game, header);
}

// Builds a record on the stack, reads a text through `stream`'s virtual method, and releases the previous text.
void read_record_083(Game &game, u32 stream, u32 record, u32 tag, u32 target, u32 third) {
    put(game, record + 4u, &g_empty_string_table);
    put(game, record + 8u, 0xFFFFFFFFu);
    put(game, record, tag);
    put(game, record + 0xCu, target);
    call_virtual(game, stream, 8u, {stream, record, third});
    const u32 text = word(game, record + 4u);
    put(game, record, methods_08CCD990);
    release_text_083(game, text);
}

} // namespace

// Reads a word from `stream` (a1) and passes it to 0x08A0D024 with self (a0).
GT_FUNCTION(0x08A0E284u, mBox_load_pad_bottom, Word, (Game &game, Ptr<mVBox> self, Ptr<Object_08A0E284_1> stream)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, value, 4u);
    read_record_083(game, stream, frame.at(8u), methods_08CCD978, address_of(value), stream->f0);
    return set_height_2(game, self, value);
}

// Reads a word from `stream` (a1) and passes it to 0x08A0D4F8 with self (a0).
GT_FUNCTION(0x08A0E33Cu, mBox_load_pad_top, Word, (Game &game, Ptr<mVBox> self, Ptr<Object_08A0E33C_1> stream)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, value, 4u);
    read_record_083(game, stream, frame.at(8u), methods_08CCD978, address_of(value), stream->f0);
    return set_width_2(game, self, value);
}

// Initialises the static object record guarded at 0x08D754D0 and returns it.
GT_FUNCTION(0x08B9E208u, func_08B9E208, DoubleWord, (Game &game)) {
    return static_object_record(game, data_08D754D0, data_08D75AAC, data_record_type_descriptor, methods_08CC01D0);
}

// Initialises the static object record guarded at 0x08D761C0 and returns it.
GT_FUNCTION(0x08BBD034u, init_static_object_record, DoubleWord, (Game &game)) {
    return static_object_record(game, data_static_object_record_is_ready, data_static_object_record_storage, data_static_type_descriptor, methods_08CC43B8);
}

} // namespace gt::game
