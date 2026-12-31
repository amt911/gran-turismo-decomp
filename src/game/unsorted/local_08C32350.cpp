// Functions that share the helpers of this file.
#include "gt/globals/08D74.hpp"
#include "gt/types/08C3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void release_string(Game &game, u32 slot, u32 frame_base) {
    const u32 text = word(game, slot);
    const u32 rep = text - 0xCu;
    if (rep == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, rep);
}

// key = `lookup`(source, &key); with no object *a2 yet, *a2 gets the string `make`(&local, key) (kAssign unless a2 is the
// local); with one, its virtual slot 0xF4(object, &string) gets `make`(&string, key). Two functions, two pairs.
u32 string_from_key(Game &game, u32 source, u32 out, u32 lookup, u32 make) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    call_address(game, lookup, {source, frame.at(8u)});
    const u32 object = word(game, out);
    if (object == 0u) {
        call_address(game, make, {frame.at(4u), word(game, frame.at(8u))});
        {
            u32 local = frame.at(4u);
            if (out != local) gt_core_holder_reset(game, out, word(game, local));
            return gt_core_holder_destroy(game, local);
        }
    }
    const u32 method = word(game, word(game, object) + 0xF4u);
    low_word_before(game, word(game, object)); call_address(game, make, {address_of(local_0), word(game, frame.at(8u))});
    call_address(game, method, {object, address_of(local_0)});
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace

GT_FUNCTION(0x08C32350u, Class_08CD54A8_make_string_from_key, Word, (Game &game, Ptr<Object_08C313CC>, u32 source, Ptr<Object_08C32350_2> out)) {
    return string_from_key(game, source, out, 0x08C319D8u, 0x08BF3BD0u);
}

GT_FUNCTION(0x08C325E0u, Class_08CD5428_format_key_as_string, Word, (Game &game, Ptr<Object_08C313FC>, u32 source, Ptr<Object_08C32350_2> out)) {
    return string_from_key(game, source, out, 0x08C31A58u, 0x08BE9040u);
}

// A key string (empty, then read_key_string(source, &key)); with no object *a2, *a2 gets StringObject_make(&local, &key) (kAssign
// unless a2 is the local); with one, its virtual slot 0xF4(object, &string) gets StringObject_make(&string, &key). The key
// is released.
GT_FUNCTION(0x08C33268u, Class_08CD5548_read_string_value, Void, (Game &game, Ptr<Object_08C33268>, Ptr<Object_08AA95E8_1> source, Ptr<Object_08C33268_2> out)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, key, 0xCu);
    key = &g_empty_string_table;
    read_key_string(game, source, &key);
    const Ptr<Object_08C33268_object> object = out->f0;
    if (object == 0u) {
        StringObject_make(game, frame.at(8u), &key);
        {
            u32 local = frame.at(8u);
            if (out != local) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), word(game, local));
            gt_core_holder_destroy(game, local);
        }
    } else {
        const u32 method = object->method_table->fF4;
        StringObject_make(game, &local_4, &key);
        call_address(game, method, {object, address_of(local_4)});
        gt_core_holder_destroy(game, &local_4);
    }
    release_string(game, address_of(key), frame.at(0u));
}

} // namespace gt::game
