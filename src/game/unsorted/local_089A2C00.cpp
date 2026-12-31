// Functions that share the helpers of this file.
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08CA4.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

struct NamedEntry {
    u32 source;
    u32 name;
    u32 label;
    u32 slot;
};

} // namespace

GT_FUNCTION(0x089A2C00u, mRootWindow_enlist_class, Word, (Game &game, u32 phase, u32 key)) {
    static const NamedEntry entries[] = {
        {method_08C8C5E8, data_08CF4938, text_08CA4C08, 0x68u}, {method_08C8C5E0, data_08CF4928, text_08CA4C14, 0x60u},
        {method_08C8C5D8, data_08CF4918, text_08CA4C28, 0x58u}, {method_08C8C5D0, data_08CF4908, text_08CA4C38, 0x50u},
        {method_08C8C5C8, data_08CF48F8, text_08CA4C4C, 0x48u}, {method_08C8C5C0, data_08CF48E8, text_08CA4C50, 0x40u},
        {method_08C8C5B8, data_08CF48D8, text_08CA4C58, 0x38u}, {method_08C8C5B0, data_08CF48C8, text_08CA4C6C, 0x30u},
        {method_08C8C5A8, data_08CF48B8, text_08CA4C74, 0x28u}, {method_08C8C5A0, data_08CF48A8, text_08CA4C8C, 0x20u},
        {method_08C8C598, data_08CF4898, text_08CA4CA0, 0x18u}, {method_08C8C590, data_08CF4888, text_08CA4CB4, 0x10u},
        {method_08C8C588, data_08CF4878, text_08CA4CCC, 0x08u}, {method_08C8C580, data_08CF4868, text_08CA4CE0, 0x00u},
    };
    GT_FRAME(0x80u);
    if (phase != 1u) {
        // 0x089A2F7C `ori v0, zero, 0xFFFF` is the delay slot of `bnez a0`, so it runs on both paths (phase 0 and the others).
        if (phase != 0u) return 0xFFFFu;
        if (key != 0xFFFFu) return 0xFFFFu;
        frame.close();
        return LightMutex_delete_mutex(game, &g_focused_widget_lock);
    }
    if (key != 0xFFFFu) return 0xFFFFu;
    LightMutex_create(game, &g_focused_widget_lock);
    func_08B2095C(game, &g_root_window_cursor_names, data_cursor_type_names, 3u);
    ClassRecord_enlist(game, &g_root_window_class_record, text_08CA4BFC, 0x190u, 0x089A2B64u, 0x089A4AD8u, 0x089A2B88u);
    u32 result = func_0897D534(game, &g_root_window_class_info, text_08CA4BFC, 0x089A4C9Cu, 0x089A4C58u);
    for (const NamedEntry &entry : entries) {
        const u32 low = word(game, entry.source);
        const u32 high = word(game, entry.source + 4u);
        put(game, frame.at(entry.slot), low);
        put(game, frame.at(entry.slot + 4u), high);
        result = init_root_window_member_node(game, entry.name, entry.label, frame.at(entry.slot));
    }
    return result;
}

} // namespace gt::game
