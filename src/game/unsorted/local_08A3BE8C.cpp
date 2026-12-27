// Functions that share the helpers of this file.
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
    constexpr u32 kEmpty = 0x08D74FD0u;
    const u32 text = word(game, slot);
    const u32 block = text - 0xCu;
    if (block == kEmpty) return;
    if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, block);
}

} // namespace

// Builds in `out` an array with one map per track of the MMusic object `script` names: "index" and five string keys
// ("" for a null answer). `holder` holds the object that gives the name. Nothing when count <= 0.
GT_FUNCTION(0x08A3BE8Cu, MMusic_getMusics, Void, (Game &game, u32 out, u32 script, u32 count, Ptr<Object_08A3BE8C_3> holder)) {
    Frame frame(game, 0xD0u);
    put(game, frame.at(0x90u), out);  // the original keeps `out` here and reads it back at the end
    if (static_cast<s32>(count) <= 0) return;
    const u32 held = holder->f0;
    if (held == 0u) gt_core_null_object_check(game);
    call_virtual(game, held, 0xCu, {frame.at(0x78u), held});
    const u32 name = word(game, frame.at(0x78u));
    func_08A3A9D0(game, frame.at(0x74u), script);
    const Ptr<Object_08A3BE8C_music> music = word(game, frame.at(0x74u));
    if (music == 0u) gt_core_null_object_check(game);
    const u32 table = music->f14;
    gt_core_holder_destroy(game, frame.at(0x74u));
    const u32 tracks = func_08ABCAA4(game, table, name);
    func_08A98C1C(game, frame.at(0x7Cu), tracks);
    // The map's key and value temporaries are built in the frame; `scratch` is the allocator byte each string carries.
    const auto begin_entry = [&](Ptr<u8> key, u32 slot, u32 scratch) {
        const Ptr<Object_08A3BE8C_map> map = word(game, frame.at(0x80u));
        if (map == 0u) gt_core_null_object_check(game);
        const u32 store = map->f0->fA0;
        func_08B85EB8(game, frame.at(slot), key, frame.at(scratch));
        func_08A6D2D4(game, frame.at(slot + 4u), frame.at(slot));
        return std::pair<u32, u32>{map, store};
    };
    if (static_cast<s32>(tracks) > 0) {
        for (u32 track = 0u; track != tracks; ++track) {
            func_08A813F4(game, frame.at(0x80u));
            {
                const auto [map, store] = begin_entry(0x08CAD67Cu, 0x6Cu, 0x16u);
                adhoc_new_integer_object(game, frame.at(0x68u), track);
                call_address(game, store, {map, frame.at(0x70u), frame.at(0x68u)});
                gt_core_holder_destroy(game, frame.at(0x68u));
                gt_core_holder_destroy(game, frame.at(0x70u));
                release_music_string(game, frame.at(0x6Cu));
            }
            struct Field {
                u32 key;
                u32 slot;
                u32 scratch;
                u32 (*getter)(Game &, u32, u32, u32);
            };
            static constexpr Field kFields[] = {{0x08CAD684u, 0x60u, 0x15u, func_08ABCB0C},
                                                {0x08CAD68Cu, 0x50u, 0x13u, func_08ABCB44},
                                                {0x08CAD694u, 0x40u, 0x11u, func_08ABC8F4},
                                                {0x08CAD69Cu, 0x30u, 0x0Fu, func_08ABCAD4},
                                                {0x08CAD6A4u, 0x20u, 0x0Du, func_08ABCB7C}};
            for (const Field &field : kFields) {
                const u32 text = field.getter(game, table, name, track);
                const auto [map, store] = begin_entry(field.key, field.slot, field.scratch);
                const u32 value = field.slot - 8u;
                func_08B85EB8(game, frame.at(value), text != 0u ? text : 0x08C8E7CCu, frame.at(field.scratch - 1u));
                func_08A6D2D4(game, frame.at(value + 4u), frame.at(value));
                call_address(game, store, {map, frame.at(field.slot + 4u), frame.at(value + 4u)});
                gt_core_holder_destroy(game, frame.at(value + 4u));
                release_music_string(game, frame.at(value));
                gt_core_holder_destroy(game, frame.at(field.slot + 4u));
                release_music_string(game, frame.at(field.slot));
            }
            const u32 element = word(game, word(game, frame.at(0x7Cu)) + 0x14u) + track * 4u;
            if (element != frame.at(0x80u)) gt_core_holder_reset(game, element, word(game, frame.at(0x80u)));
            gt_core_holder_destroy(game, frame.at(0x80u));
        }
    }
    const u32 kept = word(game, frame.at(0x90u));
    if (kept != frame.at(0x7Cu)) gt_core_holder_reset(game, kept, word(game, frame.at(0x7Cu)));
    gt_core_holder_destroy(game, frame.at(0x7Cu));
    release_music_string(game, frame.at(0x78u));
}

} // namespace gt::game
