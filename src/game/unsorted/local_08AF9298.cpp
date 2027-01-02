// Functions that share the helpers of this file.
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CD9.hpp"
#include "gt/globals/08CE0.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/08B7.hpp"
#include "gt/types/08C7.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// Counts up past the halfword at object+0x1E: high word count + 1, low word 0. When the count is 0, high word 0 and v0 is left alone.
GT_FUNCTION(0x08AF9298u, get_count_plus_one, DoubleWord, (Game &game, Ptr<Object_08AF9298> object)) {
    const u32 count = object->count;
    if (count == 0u) return pair(low_word_left(game), 0u);
    return pair(0u, count + 1u);
}

// Teardown with vtable 0x08CD9340: 08B1C68C(object, second, -1, -1), 08B34DA0, then 08B64654 on the object. `second` is the caller's a1.
GT_FUNCTION(0x08B1C764u, Class_08CD9340_destroy_and_free, Void, (Game &game, Ptr<Object_08B1C500> object)) {
    const u32 second = later_argument(game, 1u);
    {
        GT_FRAME(0x10u);
        const Saved saved(game, frame, {{16u, 0x0u}, {31u, 0x4u}});
        object->method_table = methods_08CD9340;
        remove_entries_up_to_key(game, object, second, 0xFFFFFFFFu, 0xFFFFFFFFu);
        func_08B34DA0(game);
    }
    operator_delete(game, object);
}

// Stores vtable 0x08CD9340, runs 08B1C68C(object, second, -1, -1), then 08B34DA0. `second` is the caller's a1, passed on.
GT_FUNCTION(0x08B1C7E4u, func_08B1C7E4, Void, (Game &game, Ptr<Object_08B1C500> object)) {
    const u32 second = later_argument(game, 1u);
    {
        GT_FRAME(0x10u);
        const Saved saved(game, frame, {{16u, 0x0u}, {31u, 0x4u}});
        object->method_table = methods_08CD9340;
        remove_entries_up_to_key(game, object, second, 0xFFFFFFFFu, 0xFFFFFFFFu);
    }
    func_08B34DA0(game);
}

// sprintf(buffer, format, ...): spills the arguments from the third on as a list and passes it to vsprintf.
GT_FUNCTION(0x08B37640u, gt_libc_sprintf, Word, (Game &game, u32 buffer, u32 format)) {
    GT_SHARED_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    const Saved saved(game, frame, {{31u, 0x10u}});
    for (u32 n = 2u; n < 8u; ++n) put(game, frame.at(0x20u + 4u * n), later_argument(game, n));
    const u32 list = frame.at(0x28u);
    local_0 = list;
    return gt_libc_vsprintf(game, buffer, format, list);
}

// snprintf(buffer, size, format, ...): spills the arguments from the fourth on as a list and passes it to vsnprintf.
GT_FUNCTION(0x08B3767Cu, gt_libc_snprintf, Void, (Game &game, u32 buffer, u32 size, u32 format)) {
    GT_SHARED_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    const Saved saved(game, frame, {{31u, 0x10u}});
    for (u32 n = 3u; n < 8u; ++n) put(game, frame.at(0x20u + 4u * n), later_argument(game, n));
    const u32 list = frame.at(0x2Cu);
    local_0 = list;
    gt_libc_vsnprintf(game, buffer, size, format, list);
}

// Variadic front end: spills the arguments after the first as a list and calls 08B3A710(object, list).
GT_FUNCTION(0x08B376B4u, format_variadic_message, Word, (Game &game, u32 object)) {
    GT_SHARED_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    const Saved saved(game, frame, {{31u, 0x10u}});
    for (u32 n = 1u; n < 8u; ++n) put(game, frame.at(0x20u + 4u * n), later_argument(game, n));
    const u32 list = frame.at(0x24u);
    local_0 = list;
    return format_through_local_block(game, object, list);
}

// Variadic front end: spills the arguments after the first as a list and calls 08B3A6AC(first, list).
GT_FUNCTION(0x08B3A3D0u, forward_variadic_arguments, Void, (Game &game, u32 first)) {
    GT_SHARED_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    const Saved saved(game, frame, {{31u, 0x10u}});
    for (u32 n = 1u; n < 8u; ++n) put(game, frame.at(0x20u + 4u * n), later_argument(game, n));
    const u32 list = frame.at(0x24u);
    local_0 = list;
    build_object_1_0_with_hook(game, first, list);
}

// Calls 08B7E89C(2, 0x08CB5B50, 0x1B), then the fatal 08B6459C; the code runs on into 08B61FC0 with the frame still open.
GT_FUNCTION(0x08B61F9Cu, abort_with_message, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Saved saved(game, frame, {{31u, 0x0u}});
    func_08B7E89C(game, 2u, text_08CB5B50, 0x1Bu);
    func_08B6459C(game);
    operator_delete_array(game, later_argument(game, 0u));
    return low_word_left(game);
}

// The current thread record: the word at +4 of the thread block (k0), else (no block or no record) the global at 0x08CE0E60.
GT_FUNCTION(0x08B796C4u, libc_reent, Word, (Game &game)) {
    const Ptr<Object_08B796C4_block> block = thread_block(game);
    u32 thread = 0u;
    if (block != 0u) thread = block->thread;
    return thread != 0u ? thread : g_default_thread_data;
}

// Variadic stub: only spills the arguments after the first into its own frame.
GT_FUNCTION(0x08B8E380u, ignore_variadic_arguments, Void, (Game &game, u32)) {
    GT_SHARED_FRAME(0x20u);
    for (u32 n = 1u; n < 8u; ++n) put(game, frame.at(4u * n), later_argument(game, n));
}

// Forwards to 08C46DA4 with the second argument sign-extended from 16 bits; the arguments from the fourth on are stored in the frame.
GT_FUNCTION(0x08C46DACu, forward_with_short_argument, Void, (Game &game, Ptr<Object_08C46DA4> first, u32 second, u32)) {
    GT_SHARED_FRAME(0x30u);
    const Saved saved(game, frame, {{31u, 0x0u}});
    for (u32 n = 3u; n < 8u; ++n) put(game, frame.at(0x10u + 4u * n), later_argument(game, n));
    func_08C46DA4(game, first, static_cast<u32>(static_cast<s32>(static_cast<s16>(second))));
}

// text = string object (data pointer at +0): returns 0 when 0x3FFFFFFC - (length - position) is not below count, else calls the
// length-error helper 08B5ADDC(context) and runs on into 08C73F3C with the frame still open.
GT_FUNCTION(0x08C73EFCu, check_length_limit, Word, (Game &game, Ptr<Object_08C73EFC> text, u32 position, u32 count, u32 context)) {
    const u32 data = text->f0;
    const u32 remaining = word(game, data - 0xCu) - position;
    GT_FRAME(0x10u);
    const Saved saved(game, frame, {{31u, 0x0u}});
    if (0x3FFFFFFCu - remaining >= count) return 0u;
    throw_length_error(game, context);
    return func_08C73F3C(game, later_argument(game, 0u), later_argument(game, 1u));
}

// String member: tail-calls 08C752BC(text, position, data + count, min(limit, size - count)). A count past the size is reported,
// then the code runs on into 08C75504 with the frame still open.
GT_FUNCTION(0x08C754BCu, insert_substring, Word, (Game &game, u32 text, u32 position, Ptr<Object_08C754BC_2> source, u32 count, u32 limit)) {
    const u32 data = source->f0;
    u32 taken = limit;
    {
        GT_FRAME(0x10u);
        const Saved saved(game, frame, {{31u, 0x0u}});
        const u32 size = word(game, data - 0xCu);
        if (size < count) {
            throw_out_of_range(game, text_08CB58F0);
            return func_08C75504(game, later_argument(game, 0u), later_argument(game, 1u), later_argument(game, 2u));
        }
        const u32 rest = size - count;
        if (!(limit < rest)) taken = rest;
    }
    return insert_characters(game, text, position, data + count, taken);
}

} // namespace gt::game
