// Structured rewrites of functions from 08B5A344 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C95.hpp"
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08D6C.hpp"
#include "gt/globals/08D6E.hpp"
#include "gt/globals/08D72.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08B6.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/screen.hpp"
#include "gt/platform/threads.hpp"
#include "gt/game/structured.hpp"
#include "gt/render/commands.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;
using render::Command;

// Initialises the display state block at 0x08D6CE00: clears it, fills its settings and a 12-word command table,
// starts the display through the 0x08C7Axxx calls and sets up two buffers. No arguments.
GT_FUNCTION(0x08B5A344u, func_08B5A344, Void, (Game &game)) {
    constexpr Ptr<render::State> state = &render_state;
    const Ptr<u32> command_table = address_of(render_state->texture_commands[0]);
    GT_FRAME(0x20u);
    g_08D6E0F0 = 1u;
    platform::change_current_thread_attr(game, 0u, 0x4000u);
    gt_libc_memset(game, pointer_cast<u8>(state), 0u, 0x12F0u);

    const float scale = g_08CB620C;
    state->switches = 0x20u;
    state->depth_test = 4u;
    state->depth_far = scale;
    state->culled_side = 2u;
    state->blend_source = 1u;
    state->blend_target = 0u;
    state->uncached = 0u;
    state->clear_depth = scale;
    bits(state->depth_near) = 0u;
    state->front_face = 0u;
    for (u32 which = 0u; which != 12u; ++which) command_table[which] = render::command(Command::TextureMapping + which);

    state->palette_mask = 0xFFu;
    state->f255 = 1u;
    state->texture_given = 0u;
    state->texture_changed = 0u;
    state->f12E0 = 0u;
    state->f12E4 = 0u;
    platform::display_set_mode(game, 0, 0x1E0, 0x110);
    platform::ge_list_enqueue(game, data_08C95980, 0u, -1, 0u);
    const u32 field_2C = platform::ge_edram_get_size(game);
    state->video_memory_bytes = field_2C;
    const u32 field_28 = platform::ge_edram_get_addr(game);
    state->video_memory = field_28;
    state->smooth_shading = 1u;
    platform::create_lw_mutex(game, state, text_08CB5774, 0x300u, 0, 0u);
    state->vblanks = 0u;
    state->vblank_handler = 0u;
    func_08B84B5C(game, 0u, 0x08B5A330u, state);

    // Two (function, argument) pairs on the stack.
    put(game, frame.at(0x8u), 0x08B5A314u);
    put(game, frame.at(0x4u), state);
    put(game, frame.at(0xCu), state);
    put(game, frame.at(0x0u), 0x08B5A2F8u);
    const u32 field_30 = platform::ge_set_callback(game, frame.at(0x0u));
    state->callback = field_30;
    func_08B56B70(game, address_of(render_state->matrices));

    const s32 bytes = signed_of(state->video_memory_bytes);
    const u32 base = state->video_memory;
    func_08B59C90(game, address_of(render_state->video_blocks), base, static_cast<u32>(bytes / 0x2000 - 1));
}

// Builds the object (a0) from the source (a1) with value a2 at +0: copies two arrays of `count` references (retaining each
// non-null one) and duplicates up to six strings, stopping at the first null one.
GT_FUNCTION(0x08B5CFFCu, func_08B5CFFC, Word, (Game &game, Ptr<Object_08B5CFFC> object, Ptr<Object_08B5CFFC_1> source, u32 value)) {
    u32 result = 0u;
    GT_FRAME(0x20u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {21u, 0x14u}, {31u, 0x18u}});
    u32 count = source->f8;
    object->f0 = value;
    object->f4 = 0u;
    object->f8 = count;
    object->fC = 0u;
    object->f10 = 0u;
    const Ptr<u32> first_array = static_cast<u32>(func_08B6461C(game, count * 4u));
    count = object->f8;
    object->f4 = first_array;
    if (count != 0u) {
        u32 index = 0u;
        do {
            const Ptr<Object_08B5CFFC_element> element = source->f4[index];
            object->f4[index] = element;
            if (element != 0u) {
                func_08B6085C(game, address_of(element->f4), 1u);
                count = object->f8;
            }
            ++index;
        } while (index < count);
    }

    const Ptr<u32> second_array = static_cast<u32>(func_08B6461C(game, count * 4u));
    count = object->f8;
    object->fC = second_array;
    if (count != 0u) {
        u32 index = 0u;
        do {
            const Ptr<Object_08B5CFFC_element_v2> element = source->fC[index];
            object->fC[index] = element;
            if (element != 0u) {
                func_08B6085C(game, address_of(element->f4), 1u);
                count = object->f8;
            }
            ++index;
        } while (index < count);
    }

    const u32 strings = static_cast<u32>(func_08B6461C(game, 0x18u)); result = strings;
    object->f10 = strings;
    for (u32 offset = 0u; offset != 0x18u; offset += 4u) put(game, strings + offset, 0u);

    for (u32 offset = 0u; offset != 0x18u; offset += 4u) {
        const Ptr<Object_08B5CFFC_entry> entry = source->f10 + offset;
        const u32 text = entry->f0;
        if (text == 0u) {
            return entry;
        }
        const u32 size = gt_libc_strlen(game, text) + 1u;
        const Ptr<Object_08B5CFFC_slot> slot = object->f10 + offset;
        const u32 copy = static_cast<u32>(func_08B6461C(game, size));
        const u32 copies = object->f10;
        const u32 texts = source->f10;
        slot->f0 = copy;
        const Ptr<u8> from = word(game, texts + offset);
        const Ptr<Object_0880D054_2> to = word(game, copies + offset);
        result = gt_libc_memcpy(game, to, from, size);
    }
    return result;
}

// Compares the text (a0, a1 = its length) backwards against the string at *a2 (length at string - 0xC): answers whether
// it matches, also checking the text byte after the compared part against the string's first byte.
GT_FUNCTION(0x08B60568u, func_08B60568, Word, (Game &game, u32 text, u32 a1, Ptr<Object_08B60568_2> a2)) {
    const Ptr<s8> pattern = a2->f0;
    const u32 text_last = a1 - 1u;
    u32 remaining = word(game, pattern - 0xCu) - 1u;
    GT_FRAME(0x10u);
    const u32 count = text_last < remaining ? text_last : remaining;

    bool match = true;
    if (count != 0u) {
        u32 done = 0u;
        do {
            match = pattern[remaining] == s8_at(game, text + done);
            ++done;
            --remaining;
        } while (done != count && match);
    }

    const s32 next = s8_at(game, text + count);
    if (remaining != 0u && match) {
        // The rest of the pattern must all be that byte.
        for (u32 step = 0u;; ++step) {
            match = s8_at(game, pattern + remaining - step) == next;
            if (step == remaining - 1u || !match) break;
        }
    }

    if (next <= 0) {
        return match ? 1u : 0u;
    }
    return match && next >= *pattern ? 1u : 0u;
}

// Creates an object from a2 and, unless 0x08B61534 reports the slot (a0) busy, stores in it what 0x08B78750 makes of a1 and
// the object. Returns the slot (with its flag at +4 set) or 0.
GT_FUNCTION(0x08B615E0u, func_08B615E0, Word, (Game &game, Ptr<Object_08B61528> slot, u32 source, u32 key)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B77F84_2> object = func_08B613D8(game, key);
    if (object != 0u && func_08B61534(game, pointer_cast<u32>(slot)) == 0u) {
        const Ptr<Object_08B6197C_1> handle = func_08B78750(game, source, object);
        slot->f0 = handle;
        if (handle != 0u) {
            slot->f4 = 1u;
            return slot;
        }
    }
    return 0u;
}

// Closes the slot (a0): if its flag at +4 is set, repeats 0x08B77E28 on the handle while it fails with error 4. Clears the
// handle and returns the slot on success, 0 otherwise.
GT_FUNCTION(0x08B61674u, func_08B61674, Word, (Game &game, Ptr<Object_08B61674> slot)) {
    GT_FRAME(0x10u);
    if (func_08B61534(game, pointer_cast<u32>(slot)) == 0u) {
        return 0u;
    }
    if (slot->f4 != 0u) {
        const Ptr<u32> error = func_08B77D40(game);
        *error = 0u;
        while (func_08B77E28(game, slot->f0) != 0u) {
            if (*Ptr<u32>{func_08B77D40(game)} != 4u) {
                slot->f0 = 0u;
                return 0u;
            }
        }
    }
    slot->f0 = 0u;
    return slot;
}

// Calls 0x08B7E894 on the handle of the object (a0) with a1 and a2, again while it returns -1 with error 4. Returns its result.
GT_FUNCTION(0x08B61718u, func_08B61718, Word, (Game &game, Ptr<Object_08B61528> object, u32 buffer, u32 size)) {
    GT_FRAME(0x20u);
    u32 result;
    do {
        const u32 handle = func_08B61664(game, pointer_cast<Object_08B61664>(object));
        result = func_08B7E894(game, handle, buffer, size);
        if (result != 0xFFFFFFFFu) break;
    } while (*Ptr<u32>{func_08B77D40(game)} == 4u);
    return result;
}

// Parses the text (a0) into the 8-byte value at a1 under the locale at 0x08CB5B14; on failure sets bit 2 of the state word
// at a2. Does nothing if that bit is already set.
GT_FUNCTION(0x08B61A80u, func_08B61A80, Void, (Game &game, u32 text, Ptr<Object_08B61A80_1> out, Ptr<u32> state)) {
    GT_FRAME(0x30u);
    const u32 failed = *state & 4u;
    if (failed != 0u) {
        return;
    }
    const u32 current_locale = func_08B79794(game, 0u, 0u);
    const Ptr<u8> saved_locale = func_08B7BBF4(game, current_locale);
    func_08B79794(game, 0u, table_08CB5B14);
    const Ptr<u32> error = func_08B77D40(game);
    *error = 0u;
    const u32 matched = func_08B7B5D8(game, text, text_08CB5B18, frame.at(0x0u));

    if (matched != 0u && matched != 0xFFFFFFFFu && *Ptr<u32>{func_08B77D40(game)} != 0x22u) {
        const u32 low = word(game, frame.at(0x0u));
        const u32 high = word(game, frame.at(0x4u));
        out->f0 = low;
        out->f4 = high;
    } else {
        *state |= 4u;
    }
    func_08B79794(game, 0u, saved_locale);
    gt_libc_free(game, saved_locale);
}

// Converts the text (a0) to a 64-bit value stored at a1, under the locale at 0x08CB5B14; if nothing was read or it is out of
// range, sets bit 2 of the state word at a2. Does nothing if that bit is already set.
GT_FUNCTION(0x08B61CDCu, func_08B61CDC, Void, (Game &game, Ptr<u8> text, Ptr<Object_08B61CDC_1> out, Ptr<u32> state)) {
    GT_FRAME(0x30u);
    const u32 failed = *state & 4u;
    if (failed != 0u) {
        return;
    }
    const u32 current_locale = func_08B79794(game, 0u, 0u);
    const Ptr<u8> saved_locale = func_08B7BBF4(game, current_locale);
    func_08B79794(game, 0u, table_08CB5B14);
    const Ptr<u32> error = func_08B77D40(game);
    *error = 0u;
    const u64 value = func_08B7DC1C(game, text, frame.at(0x0u));
    const u32 end = word(game, frame.at(0x0u));

    if (text != end && *Ptr<u32>{func_08B77D40(game)} != 0x22u) {
        out->f0 = static_cast<u32>(value);
        out->f4 = static_cast<u32>(value >> 32);
    } else {
        *state |= 4u;
    }
    func_08B79794(game, 0u, saved_locale);
    gt_libc_free(game, saved_locale);
}

// Frees the block at a0: a block of the 512-byte pool at 0x08D6E1A0 has its bit cleared in the used mask with interrupts
// suspended; any other goes to free() from 0x50 bytes before.
GT_FUNCTION(0x08B61DF4u, func_08B61DF4, Void, (Game &game, u32 block)) {
    constexpr u32 pool_begin = data_08D6E1A0;
    constexpr u32 pool_end = data_08D721A0;
    constexpr Ptr<Object_08B61DF4_used_mask> used_mask = &g_08D6E194;
    {
        GT_FRAME(0x10u);
        const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        if (block >= pool_begin && block < pool_end) {
            const u32 offset = block - pool_begin;
            const u32 slot = offset >> 9;
            const u32 interrupts = platform::cpu_suspend_intr(game);
            const u32 used = used_mask->f0;
            used_mask->f0 = used & ~(1u << (slot & 31u));
            g_08D6E198 = interrupts;
            platform::cpu_resume_intr(game, interrupts);
            return;
        }
    }
    gt_libc_free(game, block - 0x50u);
}

// Asks the object (a0, virtual +0x18) about the handle at *a2 through a 16-byte record; if bits 1-2 of the record's flags
// are both set, stores the record's first word at a2 and returns 1, else 0.
GT_FUNCTION(0x08B62E34u, func_08B62E34, Word, (Game &game, Ptr<Object_08B62E34> object, u32 mode, Ptr<Object_08B62E34_2> handle)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08B62E34_table> table = object->f0;
    const u32 current = handle->f0;
    put(game, frame.at(0x8u), 0x10u);
    const u32 method = table->f18;
    put(game, frame.at(0x0u), 0u);
    put(game, frame.at(0x4u), 0u);
    put(game, frame.at(0xCu), 0u);
    call_pointer(game, method, {object, mode, current, frame.at(0x0u)});
    if ((word(game, frame.at(0x4u)) & 6u) != 6u) {
        return 0u;
    }
    handle->f0 = word(game, frame.at(0x0u));
    return 1u;
}

} // namespace gt::game
