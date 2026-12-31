// Functions that share the helpers of this file.
#include "gt/globals/08C8E.hpp"
#include "gt/globals/08CAD.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A3.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Drops one reference of the string whose text pointer is at `slot`, and releases its block after the last one.
// The shared empty string is left alone.
void release_music_string(Game &game, u32 slot) {
    constexpr u32 kEmpty = &g_empty_string_sentinel;
    const u32 text = word(game, slot);
    const u32 block = text - 0xCu;
    if (block == kEmpty) return;
    if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, block);
}

} // namespace

// Builds in `out` an array with one map per track of the MMusic object `script` names: "index" and five string keys
// ("" for a null answer). `holder` holds the object that gives the name. Nothing when count <= 0.
GT_FUNCTION(0x08A3BE8Cu, MMusic_getMusics, Void, (Game &game, u32 out, u32 script, u32 count, Ptr<Object_08A3BE8C_3> holder)) {
    GT_FRAME(0xD0u);
    GT_LOCAL(u32, local_68, 0x68u);
    GT_LOCAL(u32, local_6C, 0x6Cu);
    GT_LOCAL(u32, local_70, 0x70u);
    GT_LOCAL(u32, local_74, 0x74u);
    GT_LOCAL(u32, local_78, 0x78u);
    GT_LOCAL(u32, local_7C, 0x7Cu);
    put(game, frame.at(0x90u), out);  // the original keeps `out` here and reads it back at the end
    if (static_cast<s32>(count) <= 0) return;
    const u32 held = holder->held_value;
    if (held == 0u) gt_core_null_object_check(game);
    call_virtual(game, held, 0xCu, {address_of(local_78), held});
    const u32 name = local_78;
    mMusic_holder_from(game, &local_74, script);
    const Ptr<Object_08A3BE8C_music> music = local_74;
    if (music == 0u) gt_core_null_object_check(game);
    const u32 table = music->table;
    gt_core_holder_destroy(game, &local_74);
    const u32 tracks = get_group_2(game, table, name);
    ArrayObject_make(game, &local_7C, tracks);
    // The map's key and value temporaries are built in the frame; `scratch` is the allocator byte each string carries.
    const auto begin_entry = [&](u32 key, u32 slot, u32 scratch) {
        const Ptr<Object_08A3BE8C_map> map = word(game, frame.at(0x80u));
        if (map == 0u) gt_core_null_object_check(game);
        const u32 store = map->f0->fA0;
        String_from_text(game, frame.at(slot), key, frame.at(scratch));
        StringObject_make(game, frame.at(slot + 4u), frame.at(slot));
        return std::pair<u32, u32>{map, store};
    };
    if (static_cast<s32>(tracks) > 0) {
        for (u32 track = 0u; track != tracks; ++track) {
            hMap_new_object(game, frame.at(0x80u));
            {
                const auto [map, store] = begin_entry(text_08CAD67C, 0x6Cu, 0x16u);
                adhoc_new_integer_object(game, address_of(local_68), track);
                call_address(game, store, {map, address_of(local_70), address_of(local_68)});
                gt_core_holder_destroy(game, &local_68);
                gt_core_holder_destroy(game, &local_70);
                release_music_string(game, address_of(local_6C));
            }
            struct Field {
                u32 key;
                u32 slot;
                u32 scratch;
                u32 (*getter)(Game &, u32, u32, u32);
            };
            static constexpr Field kFields[] = {{text_08CAD684, 0x60u, 0x15u, forward_value_pair_to_object},
                                                {text_08CAD68C, 0x50u, 0x13u, call_held_with_two_args},
                                                {text_08CAD694, 0x40u, 0x11u, func_08ABC8F4},
                                                {text_08CAD69C, 0x30u, 0x0Fu, forward_two_args_to_object},
                                                {text_08CAD6A4, 0x20u, 0x0Du, call_held_with_value_pair}};
            for (const Field &field : kFields) {
                const u32 text = field.getter(game, table, name, track);
                const auto [map, store] = begin_entry(field.key, field.slot, field.scratch);
                const u32 value = field.slot - 8u;
                String_from_text(game, frame.at(value), text != 0u ? text : data_default_music_text.address, frame.at(field.scratch - 1u));
                StringObject_make(game, frame.at(value + 4u), frame.at(value));
                call_address(game, store, {map, frame.at(field.slot + 4u), frame.at(value + 4u)});
                gt_core_holder_destroy(game, frame.at(value + 4u));
                release_music_string(game, frame.at(value));
                gt_core_holder_destroy(game, frame.at(field.slot + 4u));
                release_music_string(game, frame.at(field.slot));
            }
            const u32 element = word(game, local_7C + 0x14u) + track * 4u;
            if (element != frame.at(0x80u)) gt_core_holder_reset(game, element, word(game, frame.at(0x80u)));
            gt_core_holder_destroy(game, frame.at(0x80u));
        }
    }
    const u32 kept = word(game, frame.at(0x90u));
    if (kept != address_of(local_7C)) gt_core_holder_reset(game, kept, local_7C);
    gt_core_holder_destroy(game, &local_7C);
    release_music_string(game, address_of(local_78));
}

} // namespace gt::game
