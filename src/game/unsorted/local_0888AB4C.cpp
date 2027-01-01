// Functions that share the helpers of this file.
#include "gt/globals/08C89.hpp"
#include "gt/globals/08D72.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08B7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Initializes a table of 0xA8-byte entries and four slots through initialize_entry, passing the caller's fourth argument on;
// returns the last call's result.
GT_FUNCTION(0x0888AB4Cu, initialize_entry_table_2, Word, (Game &game, Ptr<Object_0888A9B8> object, u32 value)) {
    const u32 fourth = later_argument(game, 3u);
    GT_FRAME(0x20u);
    const SavedAndReloaded saved(game, frame, {{16u, 0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu},
                                               {20u, 0x10u}, {21u, 0x14u}, {22u, 0x18u}, {31u, 0x1Cu}});
    const u32 masked = value & 0xFFu;
    for (u32 i = 0u; i < 0x14u; ++i) {
        object->entries[i].f11 = 0u;
        object->indices[i] = i;
    }
    object->fD70 = 0u;
    u32 result = 0u;
    for (u32 i = 0u; i < 4u; ++i) {
        result = initialize_entry(game, object, i, table_entry_initialization_data, fourth, 0u, 0u, 1u);
        object->layout_indices[i] = 0u;
        object->f1558[i] = 0xFFFFu;
        object->f1C20[i] = 0u;
    }
    object->colour_mode = masked;
    object->f1C28 = 0u;
    object->entry_count = 0u;
    object->f1C34 = 0u;
    return result;
}

// Rotates the object's text forms against text; returns 0 when a form matches or the forms run out.
GT_FUNCTION(0x08B51F7Cu, skip_until_text_found, Word, (Game &game, Ptr<Object_08B51EE8> object, Ptr<u8> text)) {
    VariableFrame frame(game, 0x40u);
    const Frame slots(game, 0u);
    const SavedAndReloaded saved(game, slots, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu},
                                               {20u, 0x20u}, {21u, 0x24u}, {22u, 0x28u}, {23u, 0x2Cu},
                                               {30u, 0x30u}, {31u, 0x34u}});
    const u32 length = gt_libc_strlen(game, text);
    const Ptr<u8> rotated = frame.alloca_bytes(length, 0x1Fu, 4u);
    const Ptr<u8> candidate = frame.alloca_bytes(length, 0x1Fu, 4u);
    candidate[length] = 0u;
    rotated[length] = 0u;
    u32 round = 0u;
    for (;;) {
        const Ptr<Object_08B51F7C_form> form = read_next_or_mark_end(game, object);
        if (form == 0u) return 0u;
        const Ptr<Object_08B51F7C_offset> offset = static_cast<u32>(remainder(signed_of(round), signed_of(length)));
        u8 fill = 0u;
        if (form->is_valid != 0u) fill = static_cast<u8>(form->fill);
        round += 1u;
        put8(game, rotated + offset, fill);
        const u32 tail = length - offset - 1u;
        (void)libc_strncpy(game, candidate, rotated + offset + 1u, tail);
        (void)libc_strncpy(game, address_of(candidate[tail]), rotated, offset + 1u);
        if (compare_string_prefix(game, text, candidate, length) == 0u) return 1u;
    }
}

// Copies differing non-zero words between scene and holder with sizes from 0x08D72BB4; returns 0 if scene+0x74 is set, else
// holder's +0x74 word minus scene's +0x4CC word plus holder's +0x4E4 word.
GT_FUNCTION(0x08B73D9Cu, install_unwind_context, Word, (Game &game, Ptr<Object_08B73D9C> scene, Ptr<Object_08B73D9C_1> holder)) {
    const Ptr<u32> arg2 = later_argument(game, 2u);
    const u32 arg3 = later_argument(game, 3u);
    alignas(VisibleRegisters) unsigned char visible_storage[sizeof(VisibleRegisters)];
    VisibleRegisters &visible = *new (visible_storage) VisibleRegisters(game);
    alignas(Frame) unsigned char frame_storage[sizeof(Frame)];
    Frame &frame = *new (frame_storage) Frame(game, 0x30u);
    const Saved saved(game, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu},
                                    {20u, 0x20u}, {21u, 0x24u}, {22u, 0x28u}});
    const SavedAndReloaded return_address(game, frame, {{31u, 0x2Cu}});
    visible.set(6u, 0x08D70000u);
    visible.set(5u, scene);
    visible.set(4u, holder);
    if (holder->unwind_context == 0u) {
        if (g_unwind_context_state != 4u) {
            (void)func_08B77B04(game);
            const u32 result = evaluate_bytecode(game, scene, holder, arg2, arg3);
            put(game, frame.at(0x2Cu), 0x08B73ED0u);
            return result;
        }
        put(game, frame.at(0u), holder->f4CC);
        holder->unwind_context = frame.at(0u);
    }
    visible.set(3u, data_bytecode_kinds_end);
    u32 target = scene;
    u32 source = holder;
    for (u32 size = table_bytecode_kinds; size != data_bytecode_kinds_end; ++size, target += 4u, source += 4u) {
        const Ptr<u8> from = word(game, source);
        const Ptr<Object_0880D054_2> to = word(game, target);
        if (from != 0u && to != 0u && to != from) {
            visible.set(0u, source);
            visible.set(1u, target);
            visible.set(2u, size);
            (void)gt_libc_memcpy(game, to, from, *Ptr<u8>{size});
        }
    }
    visible.set(0u, source);
    visible.set(1u, target);
    visible.set(2u, data_bytecode_kinds_end);
    if (scene->f74 != 0u) {
        frame.~Frame();
        visible.~VisibleRegisters();
        return 0u;
    }
    if (g_unwind_context_state != 4u) {
        (void)func_08B77B04(game);
        const u32 result = evaluate_bytecode(game, scene, holder, arg2, arg3);
        put(game, frame.at(0x2Cu), 0x08B73ED0u);
        return result;
    }
    const u32 result = *holder->unwind_context - scene->f4CC + holder->f4E4;
    frame.~Frame();
    visible.~VisibleRegisters();
    return result;
}

} // namespace gt::game
