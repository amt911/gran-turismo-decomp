// Adhoc natives of GT's UI classes (names from GT's registrations, config/symbol_addrs.txt). Each one
// fetches `self` as its engine class (the *As* helpers take the native's self in a1, which these
// calls leave untouched), converts the arguments, calls the engine and drops its holders, in the
// original's order.
#include "gt/globals/08CA5.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/089B.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/089E.hpp"
#include "gt/types/08A0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/natives.hpp"


namespace gt::game {

using namespace structured;

namespace {

using namespace gt::game::natives;

// Adhoc natives of GT's UI classes (names from GT's registrations, config/symbol_addrs.txt). Each one is (result, self, argc, argv):
// it fetches `self` as its engine class (the *As* helpers), converts the arguments, calls the engine and drops its holders, in the
// original's order.
constexpr u32 kAppendChildSlot = 0x238u;    // composite->append(context, child)
constexpr u32 kRemoveChildSlot = 0x234u;    // composite->remove(context, child)
constexpr u32 kClearWindowSlot = 0x24Cu;    // composite->clear(context)
constexpr u32 kInitializeSlot = 0x160u;     // node->initialize(context)
constexpr u32 kApplyAppendSlot = 0x250u;    // option menu->apply_append(context)
constexpr u32 kDispatchEventSlot = 0x108u;  // event->dispatch() -> int
constexpr u32 kRenderContextEvents = 0x14u;  // render context +0x14: its update context (event queue)
constexpr u32 kCompositeChildCount = 0xF0u;
constexpr u32 kNodePathSeparator = text_08CA5DA8;

// What the originals do with a null pointer: report it, and use it anyway.
u32 checked(Game &game, u32 object) {
    if (object == 0u) gt_core_null_object_check(game);
    return object;
}

// self as `self_as`, then engine(object), then the holder is dropped.
template <typename SelfAs, typename Engine>
void object_call(Game &game, u32 self, SelfAs self_as, Engine engine) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, holder, 0u);
    self_as(game, address_of(holder), self);
    engine(game, checked(game, holder));
    gt_core_holder_destroy(game, &holder);
}

// MListBox/MIconBox.getItemWidget(index[, template]) -> the item's widget (made from the template, if one is given).
template <typename SelfAs, typename ItemWidget>
void get_item_widget(Game &game, u32 result, u32 self, u32 argc, u32 argv, SelfAs self_as, ItemWidget item_widget) {
    if (argc != 1u && argc != 2u) return;
    GT_FRAME(0x40u);
    GT_LOCAL(u32, holder, 0xCu);
    self_as(game, address_of(holder), self);
    u32 item_template = 0u;
    if (argc == 2u) {
        item_template = frame.at(0x10u);
        put(game, frame.at(0x4u), word(game, argv + 4u));
        func_089AB244(game, item_template, frame.at(0x4u));
    }
    const u32 box = checked(game, holder);
    const u32 index = to_int(game, checked(game, word(game, argv)));
    const u32 out = frame.at(argc == 2u ? 0x0u : 0x8u);
    item_widget(game, out, box, index, argc == 2u ? word(game, item_template) : 0u);
    hand_back(game, result, out);
    if (argc == 2u) gt_core_holder_destroy(game, item_template);
    gt_core_holder_destroy(game, &holder);
}

} // namespace

// MRootWindow.setFocus(widget): with at least one argument, focuses argv[0].
GT_FUNCTION(0x089A358Cu, MRootWindow_setFocus, Void, (Game &game, u32, Ptr<Object_0880B184_2> self, u32 argc, Ptr<u32> argv)) {
    if (signed_of(argc) <= 0) return;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, root, 4u);
    GT_LOCAL(u32, widget, 8u);
    mRootWindow_holder_from(game, address_of(root), self);
    local_0 = *argv;
    func_08969188(game, &widget, address_of(local_0));
    const Ptr<Object_08968668> window = checked(game, root);
    set_focused_widget(game, window, widget);
    gt_core_holder_destroy(game, &widget);
    gt_core_holder_destroy(game, &root);
}

// MNode.doCopy(a, b) -> the copy.
GT_FUNCTION(0x089BBE38u, MNode_doCopy, Void, (Game &game, u32 result, u32 self, u32 first, u32 second)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, node, 0u);
    GT_LOCAL(u32, copy, 4u);
    mNode_holder_from(game, address_of(node), self);
    copy_node_3(game, pointer_cast<Object_089BB6C0>(&copy), checked(game, node), first, second);
    if (result != address_of(copy)) gt_core_holder_reset(game, result, copy);
    gt_core_holder_destroy(game, &copy);
    gt_core_holder_destroy(game, &node);
}

// MRenderContext.pushEvent(event): with exactly one argument, queues it on the context.
GT_FUNCTION(0x089AB54Cu, MRenderContext_pushEvent, Void, (Game &game, u32, u32 self, u32 argc, u32 argv)) {
    if (argc != 1u) return;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, context, 4u);
    GT_LOCAL(u32, event, 0u);
    mRenderContext_holder_from(game, &context, self);
    const Ptr<Object_089771F4> events = Ptr<Object_089AB54C_given>(checked(game, context))->f14;
    mEvent_holder_from(game, &event, argv);
    push_event(game, events, &event);
    gt_core_holder_destroy(game, &event);
    gt_core_holder_destroy(game, &context);
}

// MComposite.appendChild(child) / appendChild(context, child).
GT_FUNCTION(0x08A01668u, MComposite_appendChild, Void, (Game &game, u32, u32 self, u32 argc, Ptr<Object_0880B184_2> argv)) {
    if (argc == 1u) {
        GT_FRAME(0x20u);
        GT_LOCAL(u32, composite, 4u);
        GT_LOCAL(u32, child, 0u);
        mComposite_holder_from(game, address_of(composite), self);
        mWidget_holder_from(game, address_of(child), argv);
        const u32 object = checked(game, composite);
        call_virtual(game, object, kAppendChildSlot, {object, 0u, child});
        gt_core_holder_destroy(game, &child);
        gt_core_holder_destroy(game, &composite);
    } else if (argc == 2u) {
        GT_FRAME(0x20u);
        GT_LOCAL(u32, composite, 0u);
        GT_LOCAL(u32, context, 4u);
        GT_LOCAL(u32, child, 8u);
        mComposite_holder_from(game, address_of(composite), self);
        mRenderContext_holder_from(game, &context, pointer_cast<Object_089AB2C4_1>(argv));
        mWidget_holder_from(game, address_of(child), argv + 4u);
        const u32 object = checked(game, composite);
        call_virtual(game, object, kAppendChildSlot, {object, context, child});
        gt_core_holder_destroy(game, &child);
        gt_core_holder_destroy(game, &context);
        gt_core_holder_destroy(game, &composite);
    }
}

// MUpdateContext.getRenderContext() -> the update context's render context.
GT_FUNCTION(0x08979514u, MUpdateContext_getRenderContext, Void, (Game &game, u32 result, u32 self)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, raw, 0u);
    GT_LOCAL(u32, value, 4u);
    GT_LOCAL(u32, update, 8u);
    mUpdateContext_holder_from(game, &update, self);
    raw = func_08977260(game, checked(game, update));
    func_089AB244(game, &value, address_of(raw));
    if (result != address_of(value)) gt_core_holder_reset(game, result, value);
    gt_core_holder_destroy(game, &value);
    gt_core_holder_destroy(game, &update);
}

// MRenderContext.getUpdateContext() -> the render context's update context (+0x14).
GT_FUNCTION(0x089AD804u, MRenderContext_getUpdateContext, Void, (Game &game, u32 result, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, context, 0u);
    GT_LOCAL(u32, raw, 4u);
    GT_LOCAL(u32, value, 8u);
    mRenderContext_holder_from(game, &context, self);
    raw = word(game, checked(game, context) + kRenderContextEvents);
    func_08977AE4(game, &value, address_of(raw));
    if (result != address_of(value)) gt_core_holder_reset(game, result, value);
    gt_core_holder_destroy(game, &value);
    gt_core_holder_destroy(game, &context);
}

// MTextFace.adjustScale().
GT_FUNCTION(0x08989890u, MTextFace_adjustScale, Void, (Game &game, u32, u32 self)) {
    object_call(game, self, mTextFace_holder_from, with_words<func_0898930C>);
}

// MToolTipFace.remove().
GT_FUNCTION(0x0897E994u, MToolTipFace_remove, Void, (Game &game, u32, u32 self)) {
    object_call(game, self, mToolTipFace_holder_from, with_words<notify_live_target_with_null>);
}

// MListBox.getItemCount() -> the number of items; nothing happens when called with arguments.
GT_FUNCTION(0x089D0F04u, MListBox_getItemCount, Void, (Game &game, u32 result, u32 self, u32 argc)) {
    if (argc != 0u) return;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, holder, 4u);
    mListBox_holder_from(game, address_of(holder), self);
    const u32 count = count_elements_locked(game, checked(game, holder));
    return_integer(game, result, frame.at(0x0u), count);
    gt_core_holder_destroy(game, &holder);
}

// MRootWindow.getFocusedWidget() -> the focused widget.
GT_FUNCTION(0x089A3F54u, MRootWindow_getFocusedWidget, Void, (Game &game, u32 result, Ptr<Object_0880B184_2> self)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, raw, 0u);
    GT_LOCAL(u32, value, 4u);
    GT_LOCAL(u32, root, 8u);
    mRootWindow_holder_from(game, address_of(root), self);
    raw = get_focused_widget(game, checked(game, root));
    func_08969188(game, &value, address_of(raw));
    if (result != address_of(value)) gt_core_holder_reset(game, result, value);
    gt_core_holder_destroy(game, &value);
    gt_core_holder_destroy(game, &root);
}

// MComposite.countChild() -> integer (the child count at +0xF0).
GT_FUNCTION(0x08A022DCu, MComposite_countChild, Void, (Game &game, u32 result, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, composite, 4u);
    mComposite_holder_from(game, address_of(composite), self);
    const u32 count = Ptr<Object_08A022DC_given>(checked(game, composite))->fF0;
    return_integer(game, result, frame.at(0x0u), count);
    gt_core_holder_destroy(game, &composite);
}

// MOptionMenu.Count() -> integer.
GT_FUNCTION(0x089B6E00u, MOptionMenu_Count, Void, (Game &game, u32 result, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, menu, 0u);
    mOptionMenu_holder_from_2(game, address_of(menu), self);
    const u32 count = func_089B5828(game, checked(game, menu));
    return_integer(game, result, frame.at(0x4u), count);
    gt_core_holder_destroy(game, &menu);
}

// MOptionMenu.getItem() -> the current item; getItem(index) -> that item.
GT_FUNCTION(0x089B6CE8u, MOptionMenu_getItem, Void, (Game &game, u32 result, u32 self, u32 argc, Ptr<Object_089B6CE8_3> argv)) {
    GT_FRAME(0x30u);
    if (signed_of(argc) > 0) {
        GT_LOCAL(u32, holder, 8u);
        mOptionMenu_holder_from_2(game, address_of(holder), self);
        const Ptr<Object_0896F9DC> menu = checked(game, holder);
        const u32 index = to_int(game, checked(game, argv->index));
        GT_LOCAL(u32, item, 0xCu);
        get_child_holder_at(game, &item, menu, index);
        hand_back(game, result, address_of(item));
        gt_core_holder_destroy(game, &holder);
        return;
    }
    GT_LOCAL(u32, holder, 0u);
    mOptionMenu_holder_from_2(game, address_of(holder), self);
    const Ptr<Object_0896F9DC> menu = checked(game, holder);
    GT_LOCAL(u32, item, 4u);
    get_current_item(game, &item, menu);
    hand_back(game, result, address_of(item));
    gt_core_holder_destroy(game, &holder);
}

// MOptionMenu.setIndex(context, index): with at least two arguments; a nil context is passed as NULL.
GT_FUNCTION(0x089B7FD8u, MOptionMenu_setIndex, Void, (Game &game, u32, u32 self, u32 argc, Ptr<Object_089B7FD8_3> argv)) {
    if (signed_of(argc) < 2) return;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, menu, 0u);
    GT_LOCAL(u32, holder, 4u);
    u32 context = 0u;
    if (argv->f0 != 0u) {
        mRenderContext_holder_from(game, &holder, pointer_cast<Object_089AB2C4_1>(argv));
        context = holder;  // read before the holder drops its reference, as the original
        gt_core_holder_destroy(game, &holder);
    }
    mOptionMenu_holder_from_2(game, address_of(menu), self);
    const Ptr<Object_0896F9DC> object = checked(game, menu);
    const u32 index = to_int(game, checked(game, argv->f4));
    set_index_and_notify(game, object, context, index);
    gt_core_holder_destroy(game, &menu);
}

// MIconBox.getItemCount() -> integer, with no arguments.
GT_FUNCTION(0x089E98B4u, MIconBox_getItemCount, Void, (Game &game, u32 result, u32 self, u32 argc)) {
    if (argc != 0u) return;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, holder, 4u);
    mIconBox_holder_from_2(game, address_of(holder), self);
    const u32 count = get_item_count(game, checked(game, holder));
    return_integer(game, result, frame.at(0x0u), count);
    gt_core_holder_destroy(game, &holder);
}

// MIconBox.getItemVisible(index) -> boolean, with exactly one argument.
GT_FUNCTION(0x089E9AC8u, MIconBox_getItemVisible, Void, (Game &game, u32 result, u32 self, u32 argc, Ptr<Object_089E9AC8_3> argv)) {
    if (argc != 1u) return;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, holder, 4u);
    mIconBox_holder_from_2(game, address_of(holder), self);
    const u32 box = checked(game, holder);
    const u32 index = to_int(game, checked(game, argv->index));
    const u32 visible = is_item_visible(game, box, index);
    return_bool(game, result, frame.at(0x0u), visible);
    gt_core_holder_destroy(game, &holder);
}

// MComposite.getChild(index) -> the child widget, with at least one argument.
GT_FUNCTION(0x08A0235Cu, MComposite_getChild, Void, (Game &game, u32 result, u32 self, u32 argc, Ptr<Object_08A0235C_3> argv)) {
    if (signed_of(argc) <= 0) return;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, holder, 8u);
    mComposite_holder_from(game, address_of(holder), self);
    const Ptr<Object_08A00B0C> composite = checked(game, holder);
    const u32 index = to_int(game, checked(game, argv->f0));
    GT_LOCAL(u32, raw, 0u);
    GT_LOCAL(u32, child, 4u);
    raw = get_child_at_index_2(game, composite, index);
    func_08969188(game, &child, address_of(raw));
    hand_back(game, result, address_of(child));
    gt_core_holder_destroy(game, &holder);
}

// MComposite.removeChild(child) / removeChild(context, child).
GT_FUNCTION(0x08A01558u, MComposite_removeChild, Void, (Game &game, u32, u32 self, u32 argc, Ptr<Object_0880B184_2> argv)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, composite, 0u);
    GT_LOCAL(u32, context, 4u);
    GT_LOCAL(u32, child, 8u);
    mComposite_holder_from(game, address_of(composite), self);
    if (argc == 2u) {
        mRenderContext_holder_from(game, &context, pointer_cast<Object_089AB2C4_1>(argv));
        mWidget_holder_from(game, address_of(child), argv + 4u);
        const u32 object = checked(game, composite);
        call_virtual(game, object, kRemoveChildSlot, {object, context, child});
        gt_core_holder_destroy(game, &child);
        gt_core_holder_destroy(game, &context);
    } else if (argc == 1u) {
        mWidget_holder_from(game, address_of(child), argv);
        const u32 object = checked(game, composite);
        call_virtual(game, object, kRemoveChildSlot, {object, 0u, child});
        gt_core_holder_destroy(game, &child);
    }
    gt_core_holder_destroy(game, &composite);
}

// MComposite.clearWindow(context), with at least one argument.
GT_FUNCTION(0x08A019A0u, MComposite_clearWindow, Void, (Game &game, u32, u32 self, u32 argc, u32 argv)) {
    if (signed_of(argc) <= 0) return;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, composite, 0u);
    GT_LOCAL(u32, context, 4u);
    mComposite_holder_from(game, address_of(composite), self);
    mRenderContext_holder_from(game, &context, argv);
    const u32 object = checked(game, composite);
    call_virtual(game, object, kClearWindowSlot, {object, context});
    gt_core_holder_destroy(game, &context);
    gt_core_holder_destroy(game, &composite);
}

// MNode.doInitialize(context), with at least one argument: the node's virtual initialize(context).
GT_FUNCTION(0x089BB440u, MNode_doInitialize, Void, (Game &game, u32, u32 self, u32 argc, u32 argv)) {
    if (signed_of(argc) <= 0) return;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, node, 0u);
    GT_LOCAL(u32, context, 4u);
    mNode_holder_from(game, address_of(node), self);
    mRenderContext_holder_from(game, &context, argv);
    const u32 object = checked(game, node);
    call_virtual(game, object, kInitializeSlot, {object, context});
    gt_core_holder_destroy(game, &context);
    gt_core_holder_destroy(game, &node);
}

// MListBox.getItemWidget(index[, template]) -> the item's widget.
GT_FUNCTION(0x089D0F94u, MListBox_getItemWidget, Void, (Game &game, u32 result, u32 self, u32 argc, u32 argv)) {
    get_item_widget(game, result, self, argc, argv, with_words<mListBox_holder_from>, with_words<get_or_create_item_widget_2>);
}

// MIconBox.getItemWidget(index[, template]) -> the item's widget.
GT_FUNCTION(0x089E9944u, MIconBox_getItemWidget, Void, (Game &game, u32 result, u32 self, u32 argc, u32 argv)) {
    get_item_widget(game, result, self, argc, argv, mIconBox_holder_from_2, with_words<get_or_create_item_widget>);
}

// MIconBox.setItemCount(columns, rows), with exactly two arguments.
GT_FUNCTION(0x089E8894u, MIconBox_setItemCount, Void, (Game &game, u32, u32 self, u32 argc, Ptr<Object_089E8894_3> argv)) {
    if (argc != 2u) return;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, holder, 0u);
    mIconBox_holder_from_2(game, address_of(holder), self);
    const Ptr<mIconBox> box = checked(game, holder);
    const u32 columns = to_int(game, checked(game, argv->columns));
    const u32 rows = to_int(game, checked(game, argv->rows));
    set_item_count(game, box, columns, rows);
    gt_core_holder_destroy(game, &holder);
}

// MRenderContext.getCommonPage(name) -> the shared page of that name, if any.
GT_FUNCTION(0x089AE57Cu, MRenderContext_getCommonPage, Void, (Game &game, u32 result, u32 self, u32 argc, Ptr<Object_089AE57C_3> argv)) {
    if (signed_of(argc) <= 0) return;
    GT_FRAME(0x40u);
    const u32 name = frame.at(0x10u);
    GT_LOCAL(u32, context, 0xCu);
    to_string(game, checked(game, argv->f0), name);
    mRenderContext_holder_from(game, &context, self);
    const Ptr<Object_089ABB0C> object = checked(game, context);
    const u32 page = find_style_by_name(game, object, word(game, name));
    gt_core_holder_destroy(game, &context);
    if (page != 0u) {
        GT_LOCAL(u32, raw, 4u);
        GT_LOCAL(u32, made, 8u);
        raw = page;
        Holder_copy_2(game, address_of(made), address_of(raw));
        hand_back(game, result, address_of(made));
    }
    release_string(game, word(game, name));
}

// MRenderContext.filterKeyEvent(): installs the key filter on the context's update context.
GT_FUNCTION(0x089AB3ECu, MRenderContext_filterKeyEvent, Void, (Game &game, u32, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, context, 0u);
    mRenderContext_holder_from(game, &context, self);
    const Ptr<Object_089771F4> events = Ptr<Object_089AB3EC_given>(checked(game, context))->f14;
    destroy_nodes_of_class_locked(game, events, mKeyEvent_the_class(game));
    gt_core_holder_destroy(game, &context);
}

// MEvent.dispatchEvent() -> integer.
GT_FUNCTION(0x089FDBBCu, MEvent_dispatchEvent, Void, (Game &game, u32 result, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, holder, 0u);
    mEvent_holder_from(game, &holder, self);
    const u32 event = checked(game, holder);
    const u32 handled = call_virtual(game, event, kDispatchEventSlot, {event}).v0;
    return_integer(game, result, frame.at(0x4u), handled);
    gt_core_holder_destroy(game, &holder);
}

// MUpdateContext.getPadButtonState(button) -> integer, with exactly one argument.
GT_FUNCTION(0x08979174u, MUpdateContext_getPadButtonState, Void, (Game &game, u32 result, u32 self, u32 argc, Ptr<Object_08979174_3> argv)) {
    if (argc != 1u) return;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, holder, 4u);
    mUpdateContext_holder_from(game, &holder, self);
    const Ptr<Object_089771F4> update = checked(game, holder);
    const u32 button = to_int(game, checked(game, argv->button));
    const u32 state = func_08977270(game, update, button);
    return_integer(game, result, frame.at(0x0u), state);
    gt_core_holder_destroy(game, &holder);
}

// MOptionMenu.applyAppend(context), with at least one argument.
GT_FUNCTION(0x089B62BCu, MOptionMenu_applyAppend, Void, (Game &game, u32, u32 self, u32 argc, u32 argv)) {
    if (signed_of(argc) <= 0) return;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, menu, 0u);
    GT_LOCAL(u32, context, 4u);
    mRenderContext_holder_from(game, &context, argv);
    mOptionMenu_holder_from_2(game, address_of(menu), self);
    const u32 object = checked(game, menu);
    call_virtual(game, object, kApplyAppendSlot, {object, context});
    gt_core_holder_destroy(game, &menu);
    gt_core_holder_destroy(game, &context);
}

// MNode.getNodePath() -> the node's path.
GT_FUNCTION(0x089BD080u, MNode_getNodePath, Void, (Game &game, u32 result, u32 self)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, holder, 4u);
    GT_LOCAL(u32, path, 8u);
    mNode_holder_from(game, address_of(holder), self);
    build_node_path(game, &path, checked(game, holder), 0u, kNodePathSeparator);
    return_string(game, result, address_of(local_C), address_of(path));
    release_string(game, path);
    gt_core_holder_destroy(game, &holder);
}

// MImageFace.getImagePath() -> path; getImagePath(path) sets it. One 0x30 frame as in the original: the string (+4) must sit
// where it does there, since a toString that leaves it unwritten releases what is on the stack.
GT_FUNCTION(0x089E3334u, MImageFace_getImagePath, Void, (Game &game, u32 result, u32 self, u32 argc, Ptr<Object_089E3334_3> argv)) {
    if (argc > 1u) return;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, holder, 0xCu);
    mImageFace_holder_from(game, address_of(holder), self);
    const u32 face = checked(game, holder);
    if (argc == 0u) {
        const u32 text = func_089DFA28(game, face);
        return_string(game, result, address_of(local_8), text);
    } else {
        const u32 value = checked(game, argv->f0);
        GT_LOCAL(u32, path, 4u);
        to_string(game, value, address_of(path));
        set_image_path(game, pointer_cast<Object_089E3200>(Ptr<Object_089DFA28>(face)), &path);
        release_string(game, path);
    }
    gt_core_holder_destroy(game, &holder);
}

// MImageFace.Texcoord(u0, v0, u1, v1), with exactly four arguments: the four corners' coordinates.
GT_FUNCTION(0x089E14C4u, MImageFace_Texcoord, Void, (Game &game, u32, u32 self, u32 argc, Ptr<u32> argv)) {
    if (argc != 4u) return;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, holder, 0u);
    mImageFace_holder_from(game, address_of(holder), self);
    float value[4];
    for (u32 i = 0u; i < 4u; ++i) value[i] = to_float(game, checked(game, argv[i]));
    func_089E0428(game, checked(game, holder), 0u, value[0], value[1]);
    func_089E0428(game, checked(game, holder), 1u, value[2], value[1]);
    func_089E0428(game, checked(game, holder), 2u, value[2], value[3]);
    func_089E0428(game, checked(game, holder), 3u, value[0], value[3]);
    gt_core_holder_destroy(game, &holder);
}

// MIconBox.setItemWidget(index, context, widget): with exactly three arguments, sets item argv[0] (its toInt()) of the box to
// argv[2] in context argv[1]. A null box or index value is reported and used anyway.
GT_FUNCTION(0x089E7A00u, MIconBox_setItemWidget, Void, (Game &game, u32, u32 self, u32 argc, Ptr<Object_089E7A00_3> argv)) {
    if (argc != 3u) return;
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, box, 8u);
    GT_LOCAL(u32, context, 0xCu);
    GT_LOCAL(u32, widget, 0x10u);
    mIconBox_holder_from_2(game, address_of(box), self);
    local_4 = argv->f4;
    func_089AB244(game, &context, address_of(local_4));
    local_0 = argv->f8;
    func_08969188(game, &widget, address_of(local_0));
    const Ptr<Object_089699D8> icon_box = checked(game, box);
    const u32 index = to_int(game, checked(game, argv->f0));
    set_item_widget(game, icon_box, index, context, &widget);
    gt_core_holder_destroy(game, &widget);
    gt_core_holder_destroy(game, &context);
    gt_core_holder_destroy(game, &box);
}

} // namespace gt::game
