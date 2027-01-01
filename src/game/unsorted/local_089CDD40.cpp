// Functions that share the helpers of this file.
#include "gt/globals/08C90.hpp"
#include "gt/globals/08CA6.hpp"
#include "gt/globals/08CA7.hpp"
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/08C7.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// MListBox / MIconBox setItemTemplate: with two arguments, build the holders of both (self from `source`, the template and its key from
// `arguments`), hand them to `assign` and destroy the holders. The s-registers hold what the original has there, for the callees.
using HolderFromSource = void (*)(Game &, u32, u32);
using AssignTemplate = void (*)(Game &, u32, u32, u32);
void set_item_template(Game &game, u32 source, u32 count, u32 arguments, u32 name, HolderFromSource make_self, AssignTemplate assign) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const Saved saved(game, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {31u, 0x20u}});
    if (count != 2u) return;
    VisibleRegisters visible(game);
    GT_LOCAL(u32, self_holder, 4u);
    GT_LOCAL(u32, template_holder, 8u);
    GT_LOCAL(u32, key_holder, 0xCu);
    visible.set(0u, arguments);
    visible.set(1u, address_of(self_holder));
    visible.set(2u, address_of(key_holder));
    visible.set(3u, address_of(template_holder));
    make_self(game, address_of(self_holder), source);
    mRenderContext_holder_from(game, &template_holder, arguments);
    local_0 = word(game, arguments + 4u);
    func_08969188(game, &key_holder, address_of(local_0));
    const u32 self = self_holder;
    visible.set(0u, self);
    if (self == 0u) call_address(game, 0x08A5BB7Cu, {name});
    assign(game, self, template_holder, key_holder);
    gt_core_holder_destroy(game, &key_holder);
    gt_core_holder_destroy(game, &template_holder);
    gt_core_holder_destroy(game, &self_holder);
}
// Leaves sp lowered when the body ends (GuestFrame::release). The frame of the comparison test has no such member.
template <typename Kept>
void keep_lowered(Kept &frame) {
    if constexpr (requires { frame.release(); }) frame.release();
}

} // namespace

// MListBox.setItemTemplate(template): see set_item_template; `count` must be 2.
GT_FUNCTION(0x089CDD40u, MListBox_setItemTemplate, Void, (Game &game, u32 source, u32, u32 count, u32 arguments)) {
    set_item_template(game, source, count, arguments, text_08CA69B8, [](Game &inner, u32 out, u32) { mListBox_holder_from(inner, out, later_argument(inner, 1u)); }, with_words<set_attached_object_from_key_2>);
}

// MIconBox.setItemTemplate(template): see set_item_template; `count` must be 2.
GT_FUNCTION(0x089E6160u, MIconBox_setItemTemplate, Void, (Game &game, u32 source, u32, u32 count, u32 arguments)) {
    set_item_template(game, source, count, arguments, text_08CA7A10, [](Game &inner, u32 out, u32) { mIconBox_holder_from_2(inner, out, later_argument(inner, 1u)); }, with_words<set_attached_object_from_key>);
}

// Logs a message: (buffer, path, four format values). Formats the header with the text after the path's first '/' (the whole path
// if there is none), expands it with the values at sp+0x820 and hands the result to 0x08AD8464.
GT_FUNCTION(0x08AD83B8u, log_formatted_message, Word, (Game &game, u32 buffer, Ptr<u8> path, u32 first, u32 second)) {
    const u32 value_a = later_argument(game, 4u);
    const u32 value_b = later_argument(game, 5u);
    const u32 extra_a = later_argument(game, 6u);
    const u32 extra_b = later_argument(game, 7u);
    GT_SHARED_FRAME(0x830u);
    GT_LOCAL(u32[4], local_820, 0x820u);
    local_820[0] = value_a;
    local_820[1] = value_b;
    local_820[2] = extra_a;
    local_820[3] = extra_b;
    const Ptr<Object_08AD83B8_slash> slash = find_last_char_3(game, path, 0x2Fu);
    const Ptr<u8> name = slash != 0u ? address_of(slash->f1) : path;
    gt_libc_sprintf(game, frame.at(0u), text_08C9084C, buffer, name, first, second);
    gt_libc_vsprintf(game, frame.at(0x400u), frame.at(0u), address_of(local_820[0]));
    // The logger is variadic and saves these registers: what the earlier calls left in them is passed on.
    return print_formatted_message(game, frame.at(0x400u), frame.at(0u), address_of(local_820[0]), name, first, second, extra_a, extra_b);
}

// Lists the entries of `object` in a stack buffer (0x08ADE3A8) and hands them to 0x08AE0F64 with the amount, clamped to
// [-0x80, 0x80] and converted, and the float scale.
GT_FUNCTION(0x08AE1280u, set_levels_by_name, Void, (Game &game, Ptr<s8> object, u32 amount, float scale)) {
    GT_FRAME(0x40u);
    const SavedAndReloaded saved(game, frame, {{30u, 0x1Cu}, {31u, 0x20u}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});
    const SavedFloats floats(game, frame, 0x30u, 1u);
    VisibleRegisters visible(game);
    visible.set(8u, frame.at(0u));
    visible.set(1u, amount);
    visible.set(0u, object);
    call_enter_hook(game);
    VariableFrame room(game, 0u);
    const Ptr<u32> entries = room.alloca_bytes(g_entry_capacity * 4u, 0xFu, 4u);
    const u32 count = collect_nodes_matching_name(game, entries, object, 0u);
    visible.set(2u, count);
    call_leave_hook(game);
    const s32 wanted = static_cast<s32>(amount);
    const s32 clamped = wanted < -0x80 ? -0x80 : (wanted < 0x80 ? wanted : 0x80);
    visible.set(0u, entries);
    const u32 level = func_08ADFC5C(game, static_cast<u32>(clamped));
    set_levels_over_time(game, entries, static_cast<s32>(count), level, scale);
}

// Compares a substring of the string `lstr` points to (from lpos, at most lmax bytes) with one of the string
// `rstr` points to: memcmp of the common part, else the difference of the two lengths. An offset past the end calls
// 0x08B5AEDC and runs on into 0x08C74110 with sp still lowered, as the original does.
GT_FUNCTION(0x08C74068u, compare_substrings, Word, (Game &game, Ptr<Object_08C74068> lstr, u32 lpos, u32 lmax, Ptr<Object_08C74068_3> rstr, u32 rpos, u32 rmax)) {
    const u32 left = lstr->left;
    Frame frame(game, 0x20u);
    const Saved saved(game, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    put(game, frame.at(0x0u), lmax);
    put(game, frame.at(0x4u), rmax);
    const u32 left_length = word(game, left - 0xCu);
    u32 right = 0u;
    u32 right_length = 0u;
    bool in_range = left_length >= lpos;
    if (in_range) {
        right = rstr->right;
        right_length = word(game, right - 0xCu);
        in_range = right_length >= rpos;
    }
    if (!in_range) {
        low_word_before(game, 1u);
        throw_out_of_range(game, text_08CB5830);
        const u32 result = func_08C74110(game, later_argument(game, 0u), later_argument(game, 1u), later_argument(game, 2u), later_argument(game, 3u));
        keep_lowered(frame);
        return result;
    }
    const u32 left_room = left_length - lpos;
    const u32 right_room = right_length - rpos;
    const u32 left_count = lmax < left_room ? lmax : left_room;
    const u32 right_count = rmax < right_room ? rmax : right_room;
    put(game, frame.at(0x0u), left_count);
    put(game, frame.at(0x4u), right_count);
    const u32 common = right_count < left_count ? right_count : left_count;
    const u32 order = gt_libc_memcmp(game, left + lpos, right + rpos, common);
    return order != 0u ? order : left_count - right_count;
}

} // namespace gt::game
