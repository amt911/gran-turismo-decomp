// Functions that share the helpers of this file.
#include "gt/globals/08C8B.hpp"
#include "gt/globals/08CA2.hpp"
#include "gt/globals/08CF3.hpp"
#include "gt/types/0896.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

constexpr u32 kDescriptions[71] = {
    text_08CA24C4, text_08CA24CC, text_08CA24D8, text_08CA24E4, text_08CA24F0, text_08CA24FC, text_08CA2510, text_08CA2520,
    text_08CA2530, text_08CA2540, text_08CA2550, text_08CA2560, text_08CA2570, text_08CA2580, text_08CA2588, data_widget_property_3a8,
    data_widget_property_398, text_08CA259C, text_08CA25A4, text_08CA25AC, text_08CA25B8, text_08CA25C0, text_08CA25C8, text_08CA25D8,
    text_08CA25E8, text_08CA25F8, text_08CA2608, text_08CA2618, text_08CA2620, text_08CA2628, text_08CA2634, text_08CA2644,
    text_08CA2654, text_08CA2664, text_08CA2674, text_08CA2684, text_08CA2694, text_08CA26A4, text_08CA26B4, text_08CA26C4,
    text_08CA26D0, text_08CA26DC, text_08CA26E8, text_08CA26F8, text_08CA2708, text_08CA2714, text_08CA2720, text_08CA2730,
    text_08CA2740, text_08CA2754, text_08CA2768, text_08CA2778, text_08CA2784, text_08CA2790, text_08CA2798, text_08CA27A0,
    text_08CA27A8, text_08CA27B4, text_08CA27BC, text_08CA27C4, text_08CA27D0, text_08CA27D8, text_08CA27E8, text_08CA27FC,
    text_08CA2808, text_08CA2810, text_08CA281C, text_08CA2824, text_08CA2830, text_08CA283C, text_08CA2848,
};

} // namespace

// 0x089675C8 (a0 = mode, a1 = key): the module initialiser, two modes behind the key 0xFFFF.
//   mode 1: initialises the three static locks at 0x08CF3F40, 0x08CF3F18, 0x08CF3EF0 through 0x08B28DCC (a thunk to
//   0x08B344B0, which zeroes +0x20 / +0x24 and tail-calls the LwMutex create import — src/core/thunks.cpp,
//   hot_batch_83.cpp), stores two descriptor blocks (0x08A92114 fills five words at 0x08CF3A64 with a1, a3, t0, t1 and
//   a zero, 0x0897D534 fills four at 0x08CF3A54 with a1..a3 and a zero), then registers 71 entries.
//   Every other mode/key combination returns 0xFFFF and has touched nothing, except mode 0 with the right key, which
//   runs the same three locks in the reverse order through 0x08B28DC4 (a thunk to the one-argument import stub
//   platform::delete_lw_mutex; the reverse order and the callers that use it while tearing a structure down say it is the LwMutex
//   counterpart of the create above) and tail-calls it for the third.
// The registration block, one block per entry in the original: entry k gets a0 = 0x08CF3EE0 - 0x10*k (its 0x10-byte
// structure at 0x08CF3A80..0x08CF3EE0), a1 = its description, a3 = 0x08CF3A54 (the descriptor above), and a2 pointing
// at its own two words on the frame (sp + 0x230 - 8*k, filled from the read-only table at 0x08C8B85C - 8*k). Consumed
// by 0x08BE8E0C (node initialiser, src/game/unsorted/hot_batch_59.cpp: name at +0, the pair at +4 / +8, zero at
// +0xC, then its per-type tail call).
// v0: 0xFFFF on every early return, otherwise the last call's result (the tail callee's on mode 0).
GT_FUNCTION(0x089675C8u, mWidget_enlist_class, Word, (Game &game, u32 mode, u32 key)) {
    constexpr u32 kKey = 0xFFFFu;
    constexpr u32 kEntryCount = 71u;
    constexpr u32 kFirstEntry = data_widget_first_entry;  // the entry structures, stepping down by 0x10
    constexpr u32 kFirstPair = method_08C8B85C;   // the two-word payloads, stepping down by 8
    constexpr u32 kFirstSlot = 0x230u;        // where the payload is staged on this frame, stepping down by 8
    constexpr u32 kRegistry = &g_widget_class_registry;
    {
        GT_FRAME(0x250u);
        if (mode == 1u) {
            if (key != kKey) {
                return kKey;
            }
            LightMutex_create(game, &g_widget_light_mutex);
            LightMutex_create(game, &g_widget_focus_lock);
            LightMutex_create(game, &g_widget_enlist_mutex);
            ClassRecord_enlist(game, &g_widget_class_record, text_08CA24BC, 0xF0u, 0x08965B9Cu, 0x0896D650u, 0x08965BC0u);
            u32 result = func_0897D534(game, kRegistry, text_08CA24BC, 0x0896C068u, 0x0896BA78u);
            for (u32 index = 0u; index < kEntryCount; ++index) {
                const Ptr<Object_089675C8_source> source = kFirstPair - 8u * index;
                const u32 stage = frame.at(kFirstSlot - 8u * index);
                put(game, stage, source->f0);
                put(game, stage + 4u, source->f4);
                result = initialize_widget_enlist_node(game, kFirstEntry - 16u * index, kDescriptions[index], stage);
            }
            return result;
        }
        if (mode != 0u || key != kKey) {
            return kKey;
        }
        LightMutex_delete_mutex(game, &g_widget_enlist_mutex);
        LightMutex_delete_mutex(game, &g_widget_focus_lock);
    }
    return LightMutex_delete_mutex(game, &g_widget_light_mutex);
}

} // namespace gt::game
