// Functions that share the helpers of this file.
#include "gt/globals/08C96.hpp"
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D72.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08B7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/files.hpp"
#include "gt/platform/threads.hpp"


namespace gt::game {

using namespace structured;

// Formats text with the variadic arguments (a2-t3, spilled at frame + 0x428 and passed as frame + 0) into the buffer at
// frame + 4, prefixed by word(object) << 2 spaces when the flag byte at +4 is set, passes the buffer to
// forward_string_with_length(object, buffer), sets the flag to whether the last formatted byte is a newline and returns the end of text.
GT_FUNCTION(0x08A767ECu, print_indented_format, Word, (Game &game, Ptr<Object_08A62908_1> object, u32 text)) {
    GT_SHARED_FRAME(0x440u);
    GT_LOCAL(u32, local_0, 0u);
    for (u32 n = 2u; n < 8u; ++n) put(game, frame.at(0x428u + 4u * (n - 2u)), later_argument(game, n));
    local_0 = frame.at(0x428u);
    const u32 buffer = frame.at(4u);
    u32 start = buffer;
    if (object->f4 != 0u) {
        const s32 count = signed_of(object->indent_level << 2);
        if (count > 0) {
            s32 index = 0;
            do {
                put8(game, buffer + static_cast<u32>(index), 0x20u);
                ++index;
            } while (index < count);
            start = buffer + static_cast<u32>(index);
        }
    }
    (void)gt_libc_vsprintf(game, start, text, local_0);
    forward_string_with_length(game, object, buffer);
    const u32 end = text + gt_libc_strlen(game, text);
    object->f4 = s8_at(game, end - 1u) == 0xA ? 1u : 0u;
    return end;
}

// Looks up the current thread's record (key at +0x37C of $k0's object) in the 32-bucket table 0x08D72D1C and returns its
// +4 word; with no context or no record it reports through platform::print and returns the global 0x08CE0E60.
GT_FUNCTION(0x08B79E68u, get_current_thread_data, Word, (Game &game)) {
    const Ptr<Object_08B79E68_kernel> kernel = thread_block(game);
    GT_FRAME(0x10u);
    const Ptr<Object_08B79E68_thread> thread = kernel != 0u ? Ptr<Object_08B79E68_thread>(kernel->thread) : nullptr;
    u32 message = text_08CB5E9C;
    if (thread != 0u) {
        const u32 token = platform::cpu_suspend_intr(game);
        const u32 key = thread->key;
        const u32 offset = static_cast<u32>(signed_of(key) % 32) * 4u;
        Ptr<Object_08B79E68_chain> chain = &g_thread_record_chain;
        do {
            const Ptr<Object_08B79E68_entry> entry = chain + offset;
            if (entry->f84 == key) {
                const u32 record = entry->record;
                platform::cpu_resume_intr(game, token);
                return record;
            }
            chain = chain->next;
        } while (chain != 0u);
        platform::cpu_resume_intr(game, token);
        message = text_08CB5EBC;
    }
    platform::print(game, message);
    return g_default_thread_data;
}

// Formats (list, format, up to six variadic words) into a temporary, makes a string of it and appends that string to the
// list (cursor at +4, end at +8), then releases the temporary.
GT_FUNCTION(0x08B96B54u, append_formatted_string_2, Void, (Game &game, Ptr<Object_08871614_1> list, u32 format)) {
    GT_SHARED_FRAME(0x440u);
    const u32 string = frame.at(4u);
    GT_LOCAL(u8, text, 0xCu);
    const u32 variadic = frame.at(0x428u);
    for (u32 n = 2u; n < 8u; ++n) put(game, frame.at(0x428u + 4u * (n - 2u)), later_argument(game, n));
    put(game, frame.at(8u), variadic);  // the va_list
    (void)gt_libc_vsprintf(game, address_of(text), format, variadic);
    String_construct_characters(game, string, &text, frame.at(1u));
    Ptr<Object_088B0AA0> cursor = list->end;
    if (cursor != list->capacity) {
        if (cursor != 0u) {
            copy_construct_string(game, cursor, string);
            cursor = list->end;
        }
        list->end = cursor + 4u;
    } else {
        insert_string_element(game, list, cursor, string);
    }
    // Drop one use of the temporary string; the shared empty body (0x08D75298) is never counted.
    const u32 data = word(game, string);
    const u32 rep = data - 0xCu;
    low_word_before(game, data_shared_empty_cell);
    if (rep != data_shared_empty_cell && signed_of(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0) {
        free_memory_3(game, rep);
    }
}

} // namespace gt::game
