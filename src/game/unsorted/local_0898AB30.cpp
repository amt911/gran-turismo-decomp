// Functions that share the helpers of this file.
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Releases the string whose data pointer is stored at `slot`, unless it is the shared empty one.
void release_string(Game &game, u32 slot) {
    const u32 text = word(game, slot);
    const u32 header = text - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0) String_free_block(game, header);
}

// Sets the text of the script's current object from the string held by `holder` (the default string when the holder is empty).
void pass_text(Game &game, Frame &frame, u32 script, u32 holder, void (*setter)(Game &, u32, u32)) {
    const u32 work = frame.at(0x10u);
    mTextFace_holder_from(game, work, script);
    u32 source = word(game, holder);
    const u32 object = word(game, work);
    if (source != 0u) {
        if (object == 0u) {
            gt_core_null_object_check(game);
            source = word(game, holder);
        }
        if (source == 0u) gt_core_null_object_check(game);
        const u32 text = frame.at(0x8u);
        call_virtual(game, source, 0xCu, {text, source});
        setter(game, object, text);
        release_string(game, text);
    } else {
        if (object == 0u) gt_core_null_object_check(game);
        const u32 text = frame.at(0x4u);
        String_from_text(game, text, table_text_face_default_text, frame.at(0x2u));
        setter(game, object, text);
        release_string(game, text);
    }
}

} // namespace

// Script accessor (destination, script, mode, holder): mode 0 stores the current object's text (0x089893DC) in the destination;
// mode 1 sets it from the holder's string (0x0898949C).
GT_FUNCTION(0x0898AB30u, mTextFace_localized_text_page, Word, (Game &game, u32 destination, u32 script, u32 mode, u32 holder)) {
    Frame frame(game, 0x40u);
    const u32 work = frame.at(0x10u);
    if (mode == 0u) {
        mTextFace_holder_from(game, work, script);
        const Ptr<Object_089893DC> object = word(game, work);
        if (object == 0u) gt_core_null_object_check(game);
        const u32 value = get_text_page(game, object);
        const u32 made = frame.at(0xCu);
        StringObject_make(game, made, value);
        if (destination != made) gt_core_holder_reset(game, destination, word(game, made));
        gt_core_holder_destroy(game, made);
        return gt_core_holder_destroy(game, work);
    }
    if (mode != 1u) return 1u;
    pass_text(game, frame, script, holder, with_words<set_localized_text_from_holder>);
    return gt_core_holder_destroy(game, work);
}

// Script method (result, script, count, arguments): with no argument the result takes the current object's value (0x08989414);
// with arguments the first one's string is set on that object (0x0898A220).
GT_FUNCTION(0x0898ACF0u, mTextFace_key, Void, (Game &game, u32 result, u32 script, u32 count, u32 arguments)) {
    Frame frame(game, 0x40u);
    const u32 work = frame.at(0x10u);
    if (count == 0u) {
        mTextFace_holder_from(game, work, script);
        const Ptr<Object_08989414> object = word(game, work);
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<u32> value = get_text_key(game, object);
        const u32 made = frame.at(0xCu);
        StringObject_make(game, made, value);
        if (result != made) gt_core_holder_reset(game, result, word(game, made));
        gt_core_holder_destroy(game, made);
        gt_core_holder_destroy(game, work);
        return;
    }
    if (signed_of(count) < 0) return;
    pass_text(game, frame, script, arguments, with_words<set_looked_up_text>);
    gt_core_holder_destroy(game, work);
}

} // namespace gt::game
