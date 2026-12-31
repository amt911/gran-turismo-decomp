// Functions that share the helpers of this file.
#include "gt/globals/08CF6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// The object held by the holder, after the null check of the shared pointer (which only reports, the value is used either way).
u32 checked_target(Game &game, u32 self) {
    const u32 target = word(game, self);
    if (target == 0u) gt_core_null_object_check(game);
    return target;
}

// On first use (guard byte) fills the table with the results of the builders, then adds every word of it up to the first zero to
// the object held by self.
template <u32 Count>
void add_table_words(Game &game, u32 self, u32 guard, u32 table, u32 (*const (&builders)[Count])(Game &)) {
    if (s8_at(game, guard) == 0 && static_cast<u32>(cxa_guard_acquire(game, guard)) != 0u) {
        for (u32 index = 0u; index < Count; ++index) put(game, table + index * 4u, builders[index](game));
        cxa_guard_release(game, guard);
    }
    if (word(game, table) == 0u) return;
    u32 entry = table;
    do {
        const u32 target = checked_target(game, self);
        define_object_by_name(game, target, word(game, entry));
        entry += 4u;
    } while (word(game, entry) != 0u);
}

// Builds a value object at `temporary`, hands it to the object held by self and destroys it.
template <typename Maker>
void add_value(Game &game, u32 self, u32 temporary, Maker make) {
    const u32 target = checked_target(game, self);
    make(game, temporary);
    define_holder_by_name(game, target, temporary);
    gt_core_holder_destroy(game, temporary);
}

} // namespace

// Registers the eight table words (table 0x08CF63E8, guard 0x08CF63E0) and eight value objects with the object held by self,
// then runs five more steps on self.
GT_FUNCTION(0x08A1AC08u, register_classes_and_methods, Word, (Game &game, Ptr<Object_08858E20> self)) {
    GT_FRAME(0x40u);
    static constexpr u32 (*builders[8])(Game &) = {mGameObjectManager_the_class, mEngineSound_the_class, mSoundContext_the_class, mSoundEffect_the_class,
                                                   mStreamPlayer_the_class, mSaveDataUtilPSP_the_class, mUsbPspCommPSP_the_class, mVoucher_the_class};
    add_table_words(game, self, data_class_method_words_start, data_class_method_words_end, builders);
    add_value(game, self, frame.at(0x1Cu), with_words<register_nine_script_class_methods>);
    add_value(game, self, frame.at(0x18u), with_words<register_three_method_class>);
    add_value(game, self, frame.at(0x14u), with_words<register_handler_set_2>);
    add_value(game, self, frame.at(0x10u), with_words<register_product_info_methods>);
    add_value(game, self, frame.at(0xCu), register_script_class_2);
    add_value(game, self, frame.at(0x8u), with_words<register_28_script_module_methods>);
    add_value(game, self, frame.at(0x4u), with_words<register_script_method>);
    add_value(game, self, frame.at(0x0u), register_script_class);
    define_object_with_attribute(game, self);
    register_class_table_for_range(game, self);
    register_method_table(game, self);
    register_method_table_2(game, self);
    return register_methods_and_constant(game, self);
}

// The same shape with 19 table words (table 0x08CF65B8, guard 0x08CF65A0) and four value objects, followed by the update
// functions on self.
GT_FUNCTION(0x08A2C2B4u, register_builtin_classes, Word, (Game &game, Ptr<Object_08858E20> self)) {
    GT_FRAME(0x30u);
    static constexpr u32 (*builders[19])(Game &) = {mBlob_the_class, mCipher_the_class, mDomNode_the_class, mDomNodeList_the_class, mGamePort_the_class,
                                                    mGpb_the_class, mMusic_the_class, mPipe_the_class, mProgress_the_class, mRandom_the_class,
                                                    mSound_the_class, mTime_the_class, mXml_the_class, mMonitor_the_class, mThread_the_class,
                                                    mPDINetwork_the_class, mPDINetworkUserId_the_class, mNetworkPlatform_the_class, mRText_the_class};
    add_table_words(game, self, data_builtin_class_words_start, data_builtin_class_words_end, builders);
    const u32 found = get_static_entry_2(game);
    call_chained_callbacks(game, found, self);
    register_thirty_script_methods(game, self);
    register_single_method(game, self);
    register_hmodule_methods(game, self);
    add_value(game, self, frame.at(0xCu), with_words<register_dynamic_resource_methods>);
    add_value(game, self, frame.at(0x8u), with_words<register_class_methods>);
    add_value(game, self, frame.at(0x4u), with_words<register_handler_set_3>);
    add_value(game, self, frame.at(0x0u), with_words<register_script_method_2>);
    func_08A46340(game, self);
    func_08A46B74(game, self);
    func_08A4691C(game, self);
    func_08A46A48(game, self);
    func_08A46CA0(game, self);
    func_08A459E0(game, self);
    func_08A45B0C(game, self);
    func_08A45C38(game, self);
    func_08A45D64(game, self);
    func_08A45E90(game, self);
    func_08A45FBC(game, self);
    register_first_name_value_table(game, self);
    func_08A458B4(game, self);
    register_second_name_value_table(game, self);
    func_08A45404(game, self);
    func_08A45788(game, self);
    func_08A45530(game, self);
    return func_08A4565C(game, self);
}

} // namespace gt::game
