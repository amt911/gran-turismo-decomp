// Functions that share the helpers of this file.
#include "gt/globals/08CA4.hpp"
#include "gt/globals/08CBA.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void release_string(Game &game, u32 holder, u32 scratch) {
    constexpr u32 kEmptyString = &g_empty_string_sentinel;
    const u32 data = word(game, holder);
    const u32 rep = data - 0x0Cu;
    if (rep == kEmptyString) return;
    if (static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, rep);
}

} // namespace

// Formats a message from the object's two strings and a counter, reloads the resource at self+0x150 and passes it on.
GT_FUNCTION(0x089A4DB8u, load_localized_resource, Void, (Game &game, Ptr<Object_08968668> self)) {
    GT_FRAME(0xB0u);
    const u32 buffer = frame.at(0x10u);
    GT_LOCAL(u32, first_text, 0xCu);
    const u32 second_text = frame.at(8u);

    const u32 number = get_language_code(game, g_language_setting->language_index);
    const Ptr<Object_089B3560_1> source = resolve_translation_lookup_target(game, self);
    get_directory(game, address_of(first_text), source);
    const u32 first = first_text;
    String_copy(game, second_text, self + 0x130u);
    const u32 second = word(game, second_text);
    gt_libc_snprintf(game, buffer, 0x80u, text_08CA4EE8, first, number, second);
    release_string(game, second_text, frame.at(1u));
    release_string(game, address_of(first_text), frame.at(0u));

    GT_LOCAL(u32, loaded, 4u);
    const Ptr<u32> member = address_of(self->held_handle);
    Class_08CCFA50_new_object(game, address_of(loaded));
    if (member != address_of(loaded)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(member), loaded);
    gt_core_holder_destroy(game, &loaded);
    const Ptr<Object_089F0AF4> resource = self->held_handle;
    if (resource == 0u) gt_core_null_object_check(game);
    func_089F0AF4(game, resource, buffer);
}

// Destructor: sets the two vtables, destroys the members and three strings, then the base.
GT_FUNCTION(0x089A5994u, mRootWindow_destroy_2, Word, (Game &game, Ptr<Object_08968668> self)) {
    GT_FRAME(0x20u);

    self->method_table = pointer_cast<Object_089BC2CC_table>(methods_of_mRootWindow);
    self->secondary_method_table = methods_08CBAF78;
    destroy_holder_tree(game, address_of(self->tree), self->tree.root);
    destroy_weak_ref_tree(game, self + 0x154u, word(game, self + 0x15Cu));
    gt_core_holder_destroy(game, address_of(self->held_handle));
    const Ptr<Object_08808D54> owned = self->focused_widget;
    if (owned != 0u) gt_core_object_release_weak(game, owned);
    free_list_nodes(game, address_of(self->focus_list));
    release_string(game, self + 0x130u, frame.at(2u));
    release_string(game, self + 0x12Cu, frame.at(1u));
    release_string(game, self + 0x128u, frame.at(0u));
    return mSBox_destroy_2(game, pointer_cast<mSBox>(self));
}

// Looks a name up and, if it is registered, hands the found object to `self`; v0 = whether one was handed over.
GT_FUNCTION(0x08AA03E8u, read_global_value_by_name, Word, (Game &game, u32 self, u32 key)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08B85EB8, text, 8u);

    String_from_text(game, &text, key, frame.at(1u));
    const u32 found = forward_to_global_object(game, pointer_cast<u32>(&text));
    release_string(game, address_of(text), frame.at(0u));

    u32 handed = 0u;
    if (found != 0u) {
        GT_LOCAL(u32, module, 0xCu);
        GT_LOCAL(u32, result, 0x10u);
        acquire_initialized_instance(game, address_of(module));
        make_zero_int_holder(game, &result);
        const u32 instance = module;
        if (instance == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08AA03E8_slot> slot = get_third_member_after_lock_2(game, instance);
        const u32 loader = slot->loader;
        if (loader == 0u) gt_core_null_object_check(game);
        GT_LOCAL(Object_08A69B3C, name, 4u);
        Symbol_from_text(game, &name, key);
        lookup_named_value_by_key(game, loader, address_of(result), address_of(name));
        Symbol_release(game, &name.symbol);
        const Ptr<Object_08A855D8> object = result;
        if (object != 0u) {
            func_08A855D8(game, object, self);
            handed = 1u;
        }
        gt_core_holder_destroy(game, &result);
        gt_core_holder_destroy(game, &module);
    }
    return handed;
}

} // namespace gt::game
