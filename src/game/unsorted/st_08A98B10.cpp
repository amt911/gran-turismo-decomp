// Structured rewrites of functions from 08A98B10 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB2.hpp"
#include "gt/globals/08CB7.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A98B10 {

using namespace gt::game::structured;

namespace {

// Drops one reference to the string whose characters are at `data` (header 0xC bytes before, count at data-4); the empty
// string is left alone, and `sink` is scratch stack for the free. False for the empty string.
static bool release_string_600(Runtime &rt, AllegrexContext &ctx, u32 data, u32 sink) {
    const u32 header = data - 0xCu;
    if (header == &g_empty_string_sentinel) return false;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, sink});
    return true;
}

} // namespace

} // namespace st_08A98B10
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A98B10;

// Constructor of `object`: base constructor, vtable 0x08CB7108, three words at +0x14 and the byte at +0x20 cleared.
GT_FUNCTION(0x08A98B10u, hArray_construct_3, Word, (Game &game, Ptr<hArray> object)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(object));
    object->method_table = pointer_cast<Object_08A9997C_inner>(methods_of_hArray);
    object->elements.f0[0u] = 0u;
    object->elements.capacity[0u] = 0u;
    object->elements.f0[1u] = 0u;
    object->f20 = 0u;
    return methods_of_hArray;
}

// Builds `object` from (text, name, value): when the last four characters of *name compare equal to the string made from
// 0x08CB2698, the default holder is replaced by one made from `text` and `name`; then 0x08A9C1C0 constructs it. Returns object.
GT_FUNCTION(0x08A9D0D4u, load_and_run_script, Void, (Game &game, u32 object, Ptr<Object_08A9BED4> text, Ptr<u32> name, u32 value)) {
    GT_FRAME(0x60u);
    GT_LOCAL(Object_08B8D96C, local_10, 0x10u);
    GT_LOCAL(Object_08A5BAD8, holder, 0x14u);
    GT_LOCAL(u32, extra, 8u);
    put(game, frame.at(0x20u), value);
    func_08A90470(game, &holder.core, &g_empty_holder);
    const u32 length = word(game, *name - 0xCu);
    if (signed_of(length) >= 4) {
        const u32 start = length - 4u;
        if (length < start) func_08B5AEDC(game, text_08CB2680);
        construct_substring(game, &local_10, pointer_cast<Object_08B8D8B4_1>(name), start, 4u);
        String_from_text(game, frame.at(0x4u), text_08CB2698, frame.at(0x2u));
        Ptr<Object_08838DA8_1> suffix = local_10.string_data;
        const Ptr<Object_08838DA8_1> expected = word(game, frame.at(0x4u));
        const u32 suffix_length = word(game, suffix - 0xCu);
        put(game, frame.at(0x18u), suffix_length);
        const u32 expected_length = word(game, expected - 0xCu);
        put(game, frame.at(0x1Cu), expected_length);
        const Ptr<Object_08A9D0D4_shorter> shorter = expected_length < suffix_length ? frame.at(0x1Cu) : frame.at(0x18u);
        s32 order = signed_of(suffix_length - expected_length);
        const u32 compared = gt_libc_memcmp(game, suffix, expected, shorter->length);
        if (compared != 0u) order = signed_of(compared);
        if (release_string_600(game.rt, game.ctx, expected, frame.at(0x1u))) suffix = local_10.string_data;
        release_string_600(game.rt, game.ctx, suffix, frame.at(0x0u));
        if (order == 0) {
            GT_LOCAL(u32, replacement, 0xCu);
            load_code_from_file(game, &replacement, text, name);
            gt_core_holder_reset(game, &holder, replacement);
            gt_core_holder_destroy(game, &replacement);
        }
    }
    Holder_make_empty(game, address_of(extra));
    run_function_with_receiver(game, object, text, &holder.core, word(game, frame.at(0x20u)), address_of(extra), 0u, 0u);
    gt_core_holder_destroy(game, &extra);
    gt_core_holder_destroy(game, &holder.core);
}

// Runs 0x08A9D0D4 on `object` with (text, name) and the value text + 0x40; returns object.
GT_FUNCTION(0x08A9D2ACu, load_script_and_return_object, Word, (Game &game, u32 object, Ptr<Object_08A9BED4> text, Ptr<u32> name)) {
    GT_FRAME(0x10u);
    load_and_run_script(game, object, text, name, text + 0x40u);
    return object;
}

// Singleton at 0x08CFF6EC: a nonzero low byte of the argument forgets it; otherwise it is created (0x80 bytes) if null.
// Returns the pointer as stored.
GT_FUNCTION(0x08A9DCB0u, get_or_forget_instance, Word, (Game &game, u32 forget_word)) {
    const u32 forget = forget_word & 0xFFu;
    GT_FRAME(0x10u);
    if (forget != 0u) {
        g_08CFF6EC = 0u;
    } else if (g_08CFF6EC == 0u) {
        const Ptr<Object_08A9CEFC> block = allocate_memory(game, 0x80u, 4u);
        Class_08CD48C0_construct_2(game, block);
        g_08CFF6EC = block;
    }
    return g_08CFF6EC;
}

// Constructor of `object`: base constructor, vtable 0x08CD48E0, `value` at +0x20 and +0x24 cleared.
GT_FUNCTION(0x08A9E0F4u, Class_08CD48E0_construct, Word, (Game &game, Ptr<Object_08A9E0F4> object, Ptr<u32> value)) {
    GT_FRAME(0x10u);
    func_08A9E820(game, pointer_cast<Object_08A9E820>(object));
    object->method_table = methods_08CD48E0;
    object->text_buffer = value;
    object->cursor = 0u;
    return methods_08CD48E0;
}

// Stores the third argument at object+0x24 and tail-calls the virtual method at vtable slot 0x20.
GT_FUNCTION(0x08A9E20Cu, func_08A9E20C, Void, (Game &game, Ptr<Object_08A9E20C> object, u32 value, u32 arguments)) {
    const Ptr<Object_08A9E20C_table> table = object->table;
    object->f24 = arguments;
    const u32 target = table->target;
    call_address(game, target, {object, value, arguments});
}

// Takes the next word of the stream (cursor at stream+0x24) and hands it to 0x08B85EB8 with `object`; returns object.
GT_FUNCTION(0x08A9E268u, Class_08CD48E0_read_next_string, Word, (Game &game, Ptr<Object_08A9E0F4> object, Ptr<Object_08A9E268_1> stream)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08A9E268_cursor> cursor = stream->cursor;
    stream->cursor = cursor + 4u;
    String_from_text(game, pointer_cast<Object_08B85EB8>(object), cursor->f0, frame.at(0u));
    return object;
}

// Forwards to 0x08BEED1C on the member at object+0x20; returns object.
GT_FUNCTION(0x08A9E300u, append_text, Word, (Game &game, Ptr<Object_08A9E300> object, Ptr<u8> text, u32 count)) {
    GT_FRAME(0x10u);
    String_append_text(game, object->text_buffer, text, count);
    return object;
}

// Forwards to 0x08B89054 on the member at object+0x20; returns object.
GT_FUNCTION(0x08A9E3FCu, append_to_member_string, Word, (Game &game, Ptr<Object_08A9E3FC> object, u32 a1)) {
    GT_FRAME(0x10u);
    append_byte_string_in_place(game, object->text_buffer, a1);
    return object;
}

// Looks up a value with three keys through 0x08AA0690 and, if found, converts it into (object, destination) with
// 0x08B7C830. Returns 1 when that happened, else 0.
GT_FUNCTION(0x08AA0800u, copy_keyed_global_string, Word, (Game &game, Ptr<u8> object, u32 destination, u32 first_key, u32 second_key, u32 third_key)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, holder, 0u);
    StringObject_make(game, &holder, &g_global_string_object);
    u32 converted = 0u;
    if (query_named_global_with_keys(game, address_of(holder), first_key, second_key, third_key) != 0u && holder != 0u) {
        const Ptr<u8> value = func_08A6BFFC(game, holder);
        libc_strncpy(game, object, value, destination);
        converted = 1u;
    }
    gt_core_holder_destroy(game, &holder);
    return converted;
}

// Tail-calls the virtual method at vtable slot 0x110 with 1 as third argument.
GT_FUNCTION(0x08AA1988u, func_08AA1988, Void, (Game &game, Ptr<Object_08AA1988> object, u32 a1)) {
    const Ptr<Object_08AA1988_table> table = object->method_table;
    const u32 target = table->target;
    call_address(game, target, {object, a1, 1u});
}

} // namespace gt::game
