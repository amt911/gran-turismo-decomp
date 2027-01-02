// Structured rewrites of functions from 08B618AC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "game_exception.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/globals/08CDC.hpp"
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D72.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

namespace {

// What the search of the language-specific data found for the frame.
struct Handler_646 {
    u32 kind;     // 1 terminate, 2 cleanup only, 3 handler
    s32 selector; // the type filter of the matching action
    u32 landing;  // the landing pad address
    u32 action;   // the action record that matched
};

// Looks up the call site that covers the current instruction and walks its actions. False: nothing for this frame.
// `work` is the 0x80-byte frame of 0x08B63BEC: +0 the thrown object, +4..+0x10 the decoded values, +0x14 the parsed header.
static bool find_handler_646(Game &game, u32 work, u32 context, u32 lsda, u32 exception, u32 actions,
                             bool native, Handler_646 &found) {
    const u32 header = work + 0x14u;
    const u32 call_start = work + 4u;
    const u32 call_action = work + 8u;
    const u32 call_landing = work + 0xCu;
    const u32 call_length = work + 0x10u;
    u32 position = parse_exception_table_header(game, context, lsda, header);
    put(game, work + 0x1Cu, get_encoded_value_base(game, u8_at(game, work + 0x28u), context));
    const u32 ip = func_08B72A14(game, context) - 1u;

    bool covered = false;
    while (position < word(game, work + 0x24u)) {
        for (const u32 out : {call_start, call_length, call_landing}) {
            const u32 encoding = u8_at(game, work + 0x29u);
            const u32 base = get_encoded_value_base(game, encoding, 0u);
            position = read_encoded_value(game, encoding, base, position, out);
        }
        position = read_unsigned_varint(game, position, call_action);
        const u32 start = word(game, header) + word(game, call_start);
        if (ip < start) break;  // the table is sorted: no later entry covers it
        if (ip < start + word(game, call_length)) {
            covered = true;
            break;
        }
    }
    if (!covered) {
        found = {1u, 0, 0u, 0u};
        return true;
    }

    found.landing = word(game, call_landing) != 0u ? word(game, call_landing) + word(game, work + 0x18u) : 0u;
    u32 action = word(game, call_action) != 0u ? word(game, work + 0x24u) + word(game, call_action) - 1u : 0u;
    if (found.landing == 0u) return false;
    found.kind = 2u;
    found.selector = 0;
    found.action = action;
    if (action == 0u) return true;

    const u32 thrown = (actions & 8u) == 0u && native ? word(game, exception) : 0u;
    bool cleanup = false;
    for (;;) {
        const u32 after_filter = read_signed_varint(game, action, work + 8u);
        read_signed_varint(game, after_filter, work + 0xCu);
        const s32 filter = s32_at(game, work + 8u);
        bool matches = false;
        if (filter == 0) {
            cleanup = true;
        } else if (filter > 0) {
            const u32 type = read_type_table_entry(game, header, static_cast<u32>(filter));
            matches = type == 0u || (thrown != 0u && can_catch_thrown_object(game, type, thrown, work) != 0u);
        } else if (thrown == 0u) {
            read_unsigned_varint(game, word(game, work + 0x20u) - static_cast<u32>(filter) - 1u, work + 0x10u);
            matches = word(game, work + 0x10u) == 0u;
        } else {
            const u32 allowed = is_allowed_by_exception_spec(game, header, thrown, word(game, work), static_cast<u32>(filter));
            matches = ((allowed ^ 1u) & 0xFFu) != 0u;
        }
        if (matches) {
            found.kind = 3u;
            found.selector = s32_at(game, work + 8u);
            found.action = action;
            return true;
        }
        const u32 next = word(game, work + 0xCu);
        if (next == 0u) {
            found.action = action;
            return cleanup;
        }
        action = after_filter + next;
    }
}

} // namespace

// The C++ exception personality routine: (version, actions, class low, class high, exception header, unwind context).
// Returns 3 bad version, 6 handler found, 7 install context, 8 continue unwinding; a handler that may not run terminates.
GT_FUNCTION(0x08B63BECu, func_08B63BEC, Word, (Game &game, u32 version, u32 actions, u32 class_low, u32 class_high, u32 header, u32 context)) {
    Frame frame(game, 0x80u);
    const u32 work = frame.at(0u);
    const u32 exception = header - 0x30u;
    put(game, work, header + 0x20u);
    if (version != 1u) {
        return 3u;
    }
    const bool native = class_low == 0x432B2B00u && class_high == 0x474E5543u;

    Handler_646 found{};
    u32 lsda = 0u;
    if (actions == 6u && native) {
        // The handler frame, on the second pass: what the search saved in the exception.
        lsda = word(game, exception + 0x20u);
        found.landing = word(game, exception + 0x24u);
        found.selector = s32_at(game, exception + 0x18u);
        found.kind = found.landing != 0u ? 3u : 1u;
    } else {
        lsda = func_08B72A24(game, context);
        if (lsda == 0u || !find_handler_646(game, work, context, lsda, exception, actions, native, found)) {
            return 8u;
        }
        if ((actions & 1u) != 0u) {  // search phase
            if (found.kind == 2u) {
                return 8u;
            }
            if (!native) {
                return 6u;
            }
            put(game, exception + 0x18u, static_cast<u32>(found.selector));
            put(game, exception + 0x20u, lsda);
            put(game, exception + 0x24u, found.landing);
            put(game, exception + 0x1Cu, found.action);
            put(game, exception + 0x28u, word(game, work));
            return 6u;
        }
    }

    const bool catchable = (actions & 8u) == 0u && native;
    bool fatal = found.kind == 1u;
    if (catchable) {
        if (!fatal && found.selector < 0) {
            parse_exception_table_header(game, context, lsda, work + 0x14u);
            put(game, exception + 0x24u, get_encoded_value_base(game, u8_at(game, work + 0x28u), context));
        }
    } else {
        if (!fatal && found.selector < 0) {
            func_08B645CC(game);
            fatal = true;
        }
        if (fatal) func_08B6459C(game);
    }
    if (!fatal) {
        func_08B729C4(game, context, 4u, exception + 0x30u);
        func_08B729C4(game, context, 5u, static_cast<u32>(found.selector));
        func_08B72A1C(game, context, found.landing);
        return 7u;
    }
    begin_catch(game, exception + 0x30u);
    end_program_after(game, word(game, exception + 0x0Cu));
    return 0u;  // never reached: end_program_after does not come back
}

// 64-bit result (sign-extended) of 0x08B7E88C on what 0x08B61664 gives for `object`, when the 64-bit value (a2 low, a3 high) is
// 0..0x7FFFFFFF or 0xFFFFFFFF80000000..-1; otherwise -1. t0 goes on to 0x08B7E88C.
GT_FUNCTION(0x08B618ACu, seek_file_checked_range, DoubleWord, (Game &game, Ptr<Object_08B61674> object, u32, u32 low, s32 high, u32 extra)) {
    GT_FRAME(0x10u);
    const bool in_range = (high == 0 && signed_of(low) >= 0) || (high == -1 && low >= 0x80000000u);
    if (!in_range) {
        return pair(0xFFFFFFFFu, 0xFFFFFFFFu);
    }
    const u32 source = func_08B61664(game, pointer_cast<Object_08B61664>(object));
    const u32 value = func_08B7E88C(game, source, low, extra);
    return pair(value, static_cast<u32>(signed_of(value) >> 31));
}

// Destroys a list: 0x08B733F0 on the payload (+0x30) of every node from the head at list+0 (next at +0x10), then frees the list.
GT_FUNCTION(0x08B61FC8u, destroy_exception_list, Void, (Game &game, Ptr<Object_08B61FC8> list)) {
    if (list == 0u) return;
    {
        GT_FRAME(0x10u);
        Saved saved(game, frame, {{31u, 0x8u}, {16u, 0x0u}, {17u, 0x4u}});
        Ptr<Object_08B61FC8_next> node = list->f0;
        while (node != 0u) {
            const Ptr<Object_08B61FC8_next> next = node->next;
            run_exception_cleanup(game, address_of(node->f30));
            node = next;
        }
    }
    gt_libc_free(game, list);
}

// If the state word at 0x08CE0E04 is set (a negative one is first handled by 0x08B62038), allocates 8 bytes and calls 0x08B6459C.
// Returns 0x08D721A8.
GT_FUNCTION(0x08B62100u, get_exception_globals, Word, (Game &game)) {
    GT_FRAME(0x10u);
    Saved saved(game, frame, {{16u, 0x0u}, {31u, 0x4u}});
    s32 state = s32_at(game, &g_library_state);
    if (state < 0) {
        initialize_library_once(game);
        state = s32_at(game, &g_library_state);
    }
    if (state != 0) {
        gt_libc_malloc(game, 8u);
        func_08B6459C(game);
    }
    return data_exception_globals;
}

// Returns 1 when the third and fifth arguments differ, else 6.
GT_FUNCTION(0x08B62778u, ClassTypeInfo_do_find_public_src, Word, (Game &, Ptr<Object_08B6259C>, Ptr<Object_08B6259C>, u32 kind, Ptr<Object_08B6259C>, u32 wanted_kind)) {
    return wanted_kind != kind ? 1u : 6u;
}

// Returns 6 when the fifth argument equals the third and other+4 matches object+4; otherwise forwards to slot 0x20 of the
// inner object at object+8, passing the object itself last.
GT_FUNCTION(0x08B62804u, SiClassTypeInfo_do_find_public_src, Word, (Game &game, Ptr<Object_08B626D0> object, u32 a1, u32 kind, Ptr<Object_08B62804_3> other, u32 wanted)) {
    if (wanted == kind) {
        const u32 theirs = other->f4;
        if (object->f4 == theirs) {
            return 6u;
        }
    }
    const Ptr<Object_08B62804_inner> inner = object->inner_object;
    const u32 method = inner->vtable->f20;
    return call_pointer(game, method, {inner, a1, kind, other, wanted, object}).v0;
}

// Stores the third argument through the fifth and the sixth through the eighth; returns 3.
GT_FUNCTION(0x08B6466Cu, Codecvt_do_out, Word, (Game &game, u32, u32, u32 first_value, u32, Ptr<Object_08B6466C_4> first_out, u32 second_value, u32, Ptr<Object_08B6466C_7> second_out)) {
    first_out->f0 = first_value;
    second_out->f0 = second_value;
    return 3u;
}

// Stores the third argument through the fifth; returns 3.
GT_FUNCTION(0x08B6467Cu, Codecvt_do_unshift, Word, (Game &game, u32, u32, u32 value, u32, Ptr<Object_08B6467C_4> object)) {
    object->f0 = value;
    return 3u;
}

// Stores the third argument through the fifth and the sixth through the eighth; returns 3.
GT_FUNCTION(0x08B64688u, Codecvt_do_in, Word, (Game &game, u32, u32, u32 first_value, u32, Ptr<Object_08B64688_4> first_out, u32 second_value, u32, Ptr<Object_08B64688_7> second_out)) {
    first_out->f0 = first_value;
    second_out->f0 = second_value;
    return 3u;
}

// Returns the smaller (unsigned) of end - start and the fifth argument.
GT_FUNCTION(0x08B646A8u, Codecvt_do_length, Word, (Game &, u32, u32, u32 start, u32 end, u32 limit)) {
    const u32 span = end - start;
    return span < limit ? span : limit;
}

// Constructor (vtable 0x08CDC170): object, -, buffer (null: taken from 0x08B64CC0), byte flag, enabled. Clears two 256-byte areas.
GT_FUNCTION(0x08B650ACu, Ctype_construct_2, Void, (Game &game, Ptr<Object_08B64CD0> object, u32, u32 buffer, u32 byte_flag_word, u32 enable_flag)) {
    const u32 byte_flag = byte_flag_word & 0xFFu;
    const u32 enabled = enable_flag != 0u ? 1u : 0u;
    GT_FRAME(0x10u);
    Saved saved(game, frame, {{16u, 0x0u}, {31u, 0x4u}});
    object->enabled = enabled;
    object->method_table = methods_08CDC170;
    object->fC = buffer != 0u && byte_flag != 0u ? 1u : 0u;
    object->f10 = 0u;
    object->f14 = 0u;
    if (buffer != 0u) {
        object->buffer = buffer;
    } else {
        object->buffer = func_08B64CC0(game);
    }
    gt_libc_memset(game, address_of(object->f1D), 0u, 0x100u);
    object->f1C = 0u;
    gt_libc_memset(game, address_of(object->f11D), 0u, 0x100u);
    object->f21D = 0u;
}

} // namespace gt::game
