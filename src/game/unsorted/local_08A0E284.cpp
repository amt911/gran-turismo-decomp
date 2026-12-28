// Functions that share the helpers of this file.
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
    Frame frame(game, 0x10u);
    if (s8_at(game, guard) == 0) {
        const u64 acquired = func_08B6441C(game, guard);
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
            (void)func_08B64494(game, guard);
            return pair(object, object + 0x1Cu);  // v1 still holds the second list of the object
        }
        return pair(object, static_cast<u32>(acquired >> 32));
    }
    return pair(object, object & 0xFFFF0000u);
}

// Releases a text record unless it is the static empty record or its reference count stays positive.
void release_text_083(Game &game, u32 text) {
    const u32 header = text - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) <= 0) func_08B8542C(game, header);
}

// Builds a record on the stack, reads a text through `stream`'s virtual method, and releases the previous text.
void read_record_083(Game &game, u32 stream, u32 record, u32 tag, u32 target, u32 third) {
    put(game, record + 4u, 0x08D74FD0u + 0xCu);
    put(game, record + 8u, 0xFFFFFFFFu);
    put(game, record, tag);
    put(game, record + 0xCu, target);
    call_virtual(game, stream, 8u, {stream, record, third});
    const u32 text = word(game, record + 4u);
    put(game, record, 0x08CCD990u);
    release_text_083(game, text);
}

} // namespace

// Reads a word from `stream` (a1) and passes it to 0x08A0D024 with self (a0).
GT_FUNCTION(0x08A0E284u, func_08A0E284, Word, (Game &game, Ptr<Object_08976D14> self, Ptr<Object_08A0E284_1> stream)) {
    Frame frame(game, 0x30u);
    const u32 value = frame.at(4u);
    read_record_083(game, stream, frame.at(8u), 0x08CCD978u, value, stream->f0);
    return func_08A0D024(game, self, word(game, value));
}

// Reads a word from `stream` (a1) and passes it to 0x08A0D4F8 with self (a0).
GT_FUNCTION(0x08A0E33Cu, func_08A0E33C, Word, (Game &game, Ptr<Object_08976D14> self, Ptr<Object_08A0E33C_1> stream)) {
    Frame frame(game, 0x30u);
    const u32 value = frame.at(4u);
    read_record_083(game, stream, frame.at(8u), 0x08CCD978u, value, stream->f0);
    return func_08A0D4F8(game, self, word(game, value));
}

// Initialises the static object record guarded at 0x08D754D0 and returns it.
GT_FUNCTION(0x08B9E208u, func_08B9E208, DoubleWord, (Game &game)) {
    return static_object_record(game, 0x08D754D0u, 0x08D75AACu, 0x08C89848u, 0x08CC01D0u);
}

// Initialises the static object record guarded at 0x08D761C0 and returns it.
GT_FUNCTION(0x08BBD034u, func_08BBD034, DoubleWord, (Game &game)) {
    return static_object_record(game, 0x08D761C0u, 0x08D7644Cu, 0x08C8A47Cu, 0x08CC43B8u);
}

} // namespace gt::game
