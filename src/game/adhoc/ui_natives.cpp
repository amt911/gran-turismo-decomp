// Adhoc natives of GT's UI classes (names from GT's registrations, config/symbol_addrs.txt). Each one
// fetches `self` as its engine class (the *As* helpers take the native's self in a1, which these
// calls leave untouched), converts the arguments, calls the engine and drops its holders, in the
// original's order.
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
constexpr u32 kNodePathSeparator = 0x08CA5DA8u;

// What the originals do with a null pointer: report it, and use it anyway.
u32 checked(Game &game, u32 object) {
    if (object == 0u) gt_core_null_object_check(game);
    return object;
}

// self as `self_as`, then engine(object), then the holder is dropped.
template <typename SelfAs, typename Engine>
void object_call(Game &game, u32 self, SelfAs self_as, Engine engine) {
    Frame frame(game, 0x20u);
    const u32 holder = frame.at(0u);
    self_as(game, holder, self);
    engine(game, checked(game, word(game, holder)));
    gt_core_holder_destroy(game, holder);
}

// MListBox/MIconBox.getItemWidget(index[, template]) -> the item's widget (made from the template, if one is given).
template <typename SelfAs, typename ItemWidget>
void get_item_widget(Game &game, u32 result, u32 self, u32 argc, u32 argv, SelfAs self_as, ItemWidget item_widget) {
    if (argc != 1u && argc != 2u) return;
    Frame frame(game, 0x40u);
    const u32 holder = frame.at(0xCu);
    self_as(game, holder, self);
    u32 item_template = 0u;
    if (argc == 2u) {
        item_template = frame.at(0x10u);
        put(game, frame.at(0x4u), word(game, argv + 4u));
        func_089AB244(game, item_template, frame.at(0x4u));
    }
    const u32 box = checked(game, word(game, holder));
    const u32 index = to_int(game, checked(game, word(game, argv)));
    const u32 out = frame.at(argc == 2u ? 0x0u : 0x8u);
    item_widget(game, out, box, index, argc == 2u ? word(game, item_template) : 0u);
    hand_back(game, result, out);
    if (argc == 2u) gt_core_holder_destroy(game, item_template);
    gt_core_holder_destroy(game, holder);
}

} // namespace

// MRootWindow.setFocus(widget): with at least one argument, focuses argv[0].
GT_FUNCTION(0x089A358Cu, MRootWindow_setFocus, Void, (Game &game, u32, Ptr<Object_0880B184_2> self, u32 argc, Ptr<u32> argv)) {
    if (signed_of(argc) <= 0) return;
    Frame frame(game, 0x20u);
    const u32 root = frame.at(0x4u);
    const u32 widget = frame.at(0x8u);
    func_089A354C(game, root, self);
    put(game, frame.at(0x0u), *argv);
    func_08969188(game, widget, frame.at(0x0u));
    const Ptr<Object_08968668> window = checked(game, word(game, root));
    func_089A301C(game, window, word(game, widget));
    gt_core_holder_destroy(game, widget);
    gt_core_holder_destroy(game, root);
}

// MNode.doCopy(a, b) -> the copy.
GT_FUNCTION(0x089BBE38u, MNode_doCopy, Void, (Game &game, u32 result, u32 self, u32 first, u32 second)) {
    Frame frame(game, 0x30u);
    const u32 node = frame.at(0x0u);
    const u32 copy = frame.at(0x4u);
    func_089BB3A8(game, node, self);
    func_089BB6C0(game, copy, checked(game, word(game, node)), first, second);
    if (result != copy) gt_core_holder_reset(game, result, word(game, copy));
    gt_core_holder_destroy(game, copy);
    gt_core_holder_destroy(game, node);
}

// MRenderContext.pushEvent(event): with exactly one argument, queues it on the context.
GT_FUNCTION(0x089AB54Cu, MRenderContext_pushEvent, Void, (Game &game, u32, u32 self, u32 argc, u32 argv)) {
    if (argc != 1u) return;
    Frame frame(game, 0x20u);
    const u32 context = frame.at(0x4u);
    const u32 event = frame.at(0x0u);
    func_089AB370(game, context, self);
    const Ptr<Object_089771F4> events = Ptr<Object_089AB54C_given>(checked(game, word(game, context)))->f14;
    func_089FDB7C(game, event, argv);
    func_0897783C(game, events, event);
    gt_core_holder_destroy(game, event);
    gt_core_holder_destroy(game, context);
}

// MComposite.appendChild(child) / appendChild(context, child).
GT_FUNCTION(0x08A01668u, MComposite_appendChild, Void, (Game &game, u32, u32 self, u32 argc, Ptr<Object_0880B184_2> argv)) {
    if (argc == 1u) {
        Frame frame(game, 0x20u);
        const u32 composite = frame.at(0x4u);
        const u32 child = frame.at(0x0u);
        func_08A01338(game, composite, self);
        func_08969244(game, child, argv);
        const u32 object = checked(game, word(game, composite));
        call_virtual(game, object, kAppendChildSlot, {object, 0u, word(game, child)});
        gt_core_holder_destroy(game, child);
        gt_core_holder_destroy(game, composite);
    } else if (argc == 2u) {
        Frame frame(game, 0x20u);
        const u32 composite = frame.at(0x0u);
        const u32 context = frame.at(0x4u);
        const u32 child = frame.at(0x8u);
        func_08A01338(game, composite, self);
        func_089AB370(game, context, pointer_cast<Object_089AB2C4_1>(argv));
        func_08969244(game, child, argv + 4u);
        const u32 object = checked(game, word(game, composite));
        call_virtual(game, object, kAppendChildSlot, {object, word(game, context), word(game, child)});
        gt_core_holder_destroy(game, child);
        gt_core_holder_destroy(game, context);
        gt_core_holder_destroy(game, composite);
    }
}

// MUpdateContext.getRenderContext() -> the update context's render context.
GT_FUNCTION(0x08979514u, MUpdateContext_getRenderContext, Void, (Game &game, u32 result, u32 self)) {
    Frame frame(game, 0x30u);
    const u32 raw = frame.at(0x0u);
    const u32 value = frame.at(0x4u);
    const u32 update = frame.at(0x8u);
    func_08978000(game, update, self);
    put(game, raw, func_08977260(game, checked(game, word(game, update))));
    func_089AB244(game, value, raw);
    if (result != value) gt_core_holder_reset(game, result, word(game, value));
    gt_core_holder_destroy(game, value);
    gt_core_holder_destroy(game, update);
}

// MRenderContext.getUpdateContext() -> the render context's update context (+0x14).
GT_FUNCTION(0x089AD804u, MRenderContext_getUpdateContext, Void, (Game &game, u32 result, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 context = frame.at(0x0u);
    const u32 raw = frame.at(0x4u);
    const u32 value = frame.at(0x8u);
    func_089AB370(game, context, self);
    put(game, raw, word(game, checked(game, word(game, context)) + kRenderContextEvents));
    func_08977AE4(game, value, raw);
    if (result != value) gt_core_holder_reset(game, result, word(game, value));
    gt_core_holder_destroy(game, value);
    gt_core_holder_destroy(game, context);
}

// MTextFace.adjustScale().
GT_FUNCTION(0x08989890u, MTextFace_adjustScale, Void, (Game &game, u32, u32 self)) {
    object_call(game, self, func_089896CC, with_words<func_0898930C>);
}

// MToolTipFace.remove().
GT_FUNCTION(0x0897E994u, MToolTipFace_remove, Void, (Game &game, u32, u32 self)) {
    object_call(game, self, func_0897E844, with_words<func_0897E3D0>);
}

// MListBox.getItemCount() -> the number of items; nothing happens when called with arguments.
GT_FUNCTION(0x089D0F04u, MListBox_getItemCount, Void, (Game &game, u32 result, u32 self, u32 argc)) {
    if (argc != 0u) return;
    Frame frame(game, 0x20u);
    const u32 holder = frame.at(0x4u);
    func_089CD62C(game, holder, self);
    const u32 count = func_089CDFF0(game, checked(game, word(game, holder)));
    return_integer(game, result, frame.at(0x0u), count);
    gt_core_holder_destroy(game, holder);
}

// MRootWindow.getFocusedWidget() -> the focused widget.
GT_FUNCTION(0x089A3F54u, MRootWindow_getFocusedWidget, Void, (Game &game, u32 result, Ptr<Object_0880B184_2> self)) {
    Frame frame(game, 0x30u);
    const u32 raw = frame.at(0x0u);
    const u32 value = frame.at(0x4u);
    const u32 root = frame.at(0x8u);
    func_089A354C(game, root, self);
    put(game, raw, func_089A3130(game, checked(game, word(game, root))));
    func_08969188(game, value, raw);
    if (result != value) gt_core_holder_reset(game, result, word(game, value));
    gt_core_holder_destroy(game, value);
    gt_core_holder_destroy(game, root);
}

// MComposite.countChild() -> integer (the child count at +0xF0).
GT_FUNCTION(0x08A022DCu, MComposite_countChild, Void, (Game &game, u32 result, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 composite = frame.at(0x4u);
    func_08A01338(game, composite, self);
    const u32 count = Ptr<Object_08A022DC_given>(checked(game, word(game, composite)))->fF0;
    return_integer(game, result, frame.at(0x0u), count);
    gt_core_holder_destroy(game, composite);
}

// MOptionMenu.Count() -> integer.
GT_FUNCTION(0x089B6E00u, MOptionMenu_Count, Void, (Game &game, u32 result, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 menu = frame.at(0x0u);
    func_089B6204(game, menu, self);
    const u32 count = func_089B5828(game, checked(game, word(game, menu)));
    return_integer(game, result, frame.at(0x4u), count);
    gt_core_holder_destroy(game, menu);
}

// MOptionMenu.getItem() -> the current item; getItem(index) -> that item.
GT_FUNCTION(0x089B6CE8u, MOptionMenu_getItem, Void, (Game &game, u32 result, u32 self, u32 argc, Ptr<Object_089B6CE8_3> argv)) {
    Frame frame(game, 0x30u);
    if (signed_of(argc) > 0) {
        const u32 holder = frame.at(0x8u);
        func_089B6204(game, holder, self);
        const Ptr<Object_0896F9DC> menu = checked(game, word(game, holder));
        const u32 index = to_int(game, checked(game, argv->f0));
        const u32 item = frame.at(0xCu);
        func_089B5DB4(game, item, menu, index);
        hand_back(game, result, item);
        gt_core_holder_destroy(game, holder);
        return;
    }
    const u32 holder = frame.at(0x0u);
    func_089B6204(game, holder, self);
    const Ptr<Object_0896F9DC> menu = checked(game, word(game, holder));
    const u32 item = frame.at(0x4u);
    func_089B5E18(game, item, menu);
    hand_back(game, result, item);
    gt_core_holder_destroy(game, holder);
}

// MOptionMenu.setIndex(context, index): with at least two arguments; a nil context is passed as NULL.
GT_FUNCTION(0x089B7FD8u, MOptionMenu_setIndex, Void, (Game &game, u32, u32 self, u32 argc, Ptr<Object_089B7FD8_3> argv)) {
    if (signed_of(argc) < 2) return;
    Frame frame(game, 0x30u);
    const u32 menu = frame.at(0x0u);
    const u32 holder = frame.at(0x4u);
    u32 context = 0u;
    if (argv->f0 != 0u) {
        func_089AB370(game, holder, pointer_cast<Object_089AB2C4_1>(argv));
        context = word(game, holder);  // read before the holder drops its reference, as the original
        gt_core_holder_destroy(game, holder);
    }
    func_089B6204(game, menu, self);
    const Ptr<Object_0896F9DC> object = checked(game, word(game, menu));
    const u32 index = to_int(game, checked(game, argv->f4));
    func_089B7C80(game, object, context, index);
    gt_core_holder_destroy(game, menu);
}

// MIconBox.getItemCount() -> integer, with no arguments.
GT_FUNCTION(0x089E98B4u, MIconBox_getItemCount, Void, (Game &game, u32 result, u32 self, u32 argc)) {
    if (argc != 0u) return;
    Frame frame(game, 0x20u);
    const u32 holder = frame.at(0x4u);
    func_089E5E50(game, holder, self);
    const u32 count = func_089E6B00(game, checked(game, word(game, holder)));
    return_integer(game, result, frame.at(0x0u), count);
    gt_core_holder_destroy(game, holder);
}

// MIconBox.getItemVisible(index) -> boolean, with exactly one argument.
GT_FUNCTION(0x089E9AC8u, MIconBox_getItemVisible, Void, (Game &game, u32 result, u32 self, u32 argc, Ptr<Object_089E9AC8_3> argv)) {
    if (argc != 1u) return;
    Frame frame(game, 0x30u);
    const u32 holder = frame.at(0x4u);
    func_089E5E50(game, holder, self);
    const u32 box = checked(game, word(game, holder));
    const u32 index = to_int(game, checked(game, argv->f0));
    const u32 visible = func_089E7700(game, box, index);
    return_bool(game, result, frame.at(0x0u), visible);
    gt_core_holder_destroy(game, holder);
}

// MComposite.getChild(index) -> the child widget, with at least one argument.
GT_FUNCTION(0x08A0235Cu, MComposite_getChild, Void, (Game &game, u32 result, u32 self, u32 argc, Ptr<Object_08A0235C_3> argv)) {
    if (signed_of(argc) <= 0) return;
    Frame frame(game, 0x30u);
    const u32 holder = frame.at(0x8u);
    func_08A01338(game, holder, self);
    const Ptr<Object_08A00B0C> composite = checked(game, word(game, holder));
    const u32 index = to_int(game, checked(game, argv->f0));
    const u32 raw = frame.at(0x0u);
    const u32 child = frame.at(0x4u);
    put(game, raw, func_08A00BF4(game, composite, index));
    func_08969188(game, child, raw);
    hand_back(game, result, child);
    gt_core_holder_destroy(game, holder);
}

// MComposite.removeChild(child) / removeChild(context, child).
GT_FUNCTION(0x08A01558u, MComposite_removeChild, Void, (Game &game, u32, u32 self, u32 argc, Ptr<Object_0880B184_2> argv)) {
    Frame frame(game, 0x30u);
    const u32 composite = frame.at(0x0u);
    const u32 context = frame.at(0x4u);
    const u32 child = frame.at(0x8u);
    func_08A01338(game, composite, self);
    if (argc == 2u) {
        func_089AB370(game, context, pointer_cast<Object_089AB2C4_1>(argv));
        func_08969244(game, child, argv + 4u);
        const u32 object = checked(game, word(game, composite));
        call_virtual(game, object, kRemoveChildSlot, {object, word(game, context), word(game, child)});
        gt_core_holder_destroy(game, child);
        gt_core_holder_destroy(game, context);
    } else if (argc == 1u) {
        func_08969244(game, child, argv);
        const u32 object = checked(game, word(game, composite));
        call_virtual(game, object, kRemoveChildSlot, {object, 0u, word(game, child)});
        gt_core_holder_destroy(game, child);
    }
    gt_core_holder_destroy(game, composite);
}

// MComposite.clearWindow(context), with at least one argument.
GT_FUNCTION(0x08A019A0u, MComposite_clearWindow, Void, (Game &game, u32, u32 self, u32 argc, u32 argv)) {
    if (signed_of(argc) <= 0) return;
    Frame frame(game, 0x20u);
    const u32 composite = frame.at(0x0u);
    const u32 context = frame.at(0x4u);
    func_08A01338(game, composite, self);
    func_089AB370(game, context, argv);
    const u32 object = checked(game, word(game, composite));
    call_virtual(game, object, kClearWindowSlot, {object, word(game, context)});
    gt_core_holder_destroy(game, context);
    gt_core_holder_destroy(game, composite);
}

// MNode.doInitialize(context), with at least one argument: the node's virtual initialize(context).
GT_FUNCTION(0x089BB440u, MNode_doInitialize, Void, (Game &game, u32, u32 self, u32 argc, u32 argv)) {
    if (signed_of(argc) <= 0) return;
    Frame frame(game, 0x20u);
    const u32 node = frame.at(0x0u);
    const u32 context = frame.at(0x4u);
    func_089BB3A8(game, node, self);
    func_089AB370(game, context, argv);
    const u32 object = checked(game, word(game, node));
    call_virtual(game, object, kInitializeSlot, {object, word(game, context)});
    gt_core_holder_destroy(game, context);
    gt_core_holder_destroy(game, node);
}

// MListBox.getItemWidget(index[, template]) -> the item's widget.
GT_FUNCTION(0x089D0F94u, MListBox_getItemWidget, Void, (Game &game, u32 result, u32 self, u32 argc, u32 argv)) {
    get_item_widget(game, result, self, argc, argv, with_words<func_089CD62C>, with_words<func_089CF584>);
}

// MIconBox.getItemWidget(index[, template]) -> the item's widget.
GT_FUNCTION(0x089E9944u, MIconBox_getItemWidget, Void, (Game &game, u32 result, u32 self, u32 argc, u32 argv)) {
    get_item_widget(game, result, self, argc, argv, func_089E5E50, with_words<func_089E7AF4>);
}

// MIconBox.setItemCount(columns, rows), with exactly two arguments.
GT_FUNCTION(0x089E8894u, MIconBox_setItemCount, Void, (Game &game, u32, u32 self, u32 argc, Ptr<Object_089E8894_3> argv)) {
    if (argc != 2u) return;
    Frame frame(game, 0x30u);
    const u32 holder = frame.at(0x0u);
    func_089E5E50(game, holder, self);
    const Ptr<Object_0899AFCC> box = checked(game, word(game, holder));
    const u32 columns = to_int(game, checked(game, argv->f0));
    const u32 rows = to_int(game, checked(game, argv->f4));
    func_089E8848(game, box, columns, rows);
    gt_core_holder_destroy(game, holder);
}

// MRenderContext.getCommonPage(name) -> the shared page of that name, if any.
GT_FUNCTION(0x089AE57Cu, MRenderContext_getCommonPage, Void, (Game &game, u32 result, u32 self, u32 argc, Ptr<Object_089AE57C_3> argv)) {
    if (signed_of(argc) <= 0) return;
    Frame frame(game, 0x40u);
    const u32 name = frame.at(0x10u);
    const u32 context = frame.at(0xCu);
    to_string(game, checked(game, argv->f0), name);
    func_089AB370(game, context, self);
    const Ptr<Object_089ABB0C> object = checked(game, word(game, context));
    const u32 page = func_089ABB0C(game, object, word(game, name));
    gt_core_holder_destroy(game, context);
    if (page != 0u) {
        const u32 raw = frame.at(0x4u);
        const u32 made = frame.at(0x8u);
        put(game, raw, page);
        func_08A76AAC(game, made, raw);
        hand_back(game, result, made);
    }
    release_string(game, word(game, name));
}

// MRenderContext.filterKeyEvent(): installs the key filter on the context's update context.
GT_FUNCTION(0x089AB3ECu, MRenderContext_filterKeyEvent, Void, (Game &game, u32, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 context = frame.at(0x0u);
    func_089AB370(game, context, self);
    const Ptr<Object_089771F4> events = Ptr<Object_089AB3EC_given>(checked(game, word(game, context)))->f14;
    func_0897BB18(game, events, func_089D5B30(game));
    gt_core_holder_destroy(game, context);
}

// MEvent.dispatchEvent() -> integer.
GT_FUNCTION(0x089FDBBCu, MEvent_dispatchEvent, Void, (Game &game, u32 result, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 holder = frame.at(0x0u);
    func_089FDB7C(game, holder, self);
    const u32 event = checked(game, word(game, holder));
    const u32 handled = call_virtual(game, event, kDispatchEventSlot, {event}).v0;
    return_integer(game, result, frame.at(0x4u), handled);
    gt_core_holder_destroy(game, holder);
}

// MUpdateContext.getPadButtonState(button) -> integer, with exactly one argument.
GT_FUNCTION(0x08979174u, MUpdateContext_getPadButtonState, Void, (Game &game, u32 result, u32 self, u32 argc, Ptr<Object_08979174_3> argv)) {
    if (argc != 1u) return;
    Frame frame(game, 0x30u);
    const u32 holder = frame.at(0x4u);
    func_08978000(game, holder, self);
    const Ptr<Object_089771F4> update = checked(game, word(game, holder));
    const u32 button = to_int(game, checked(game, argv->f0));
    const u32 state = func_08977270(game, update, button);
    return_integer(game, result, frame.at(0x0u), state);
    gt_core_holder_destroy(game, holder);
}

// MOptionMenu.applyAppend(context), with at least one argument.
GT_FUNCTION(0x089B62BCu, MOptionMenu_applyAppend, Void, (Game &game, u32, u32 self, u32 argc, u32 argv)) {
    if (signed_of(argc) <= 0) return;
    Frame frame(game, 0x20u);
    const u32 menu = frame.at(0x0u);
    const u32 context = frame.at(0x4u);
    func_089AB370(game, context, argv);
    func_089B6204(game, menu, self);
    const u32 object = checked(game, word(game, menu));
    call_virtual(game, object, kApplyAppendSlot, {object, word(game, context)});
    gt_core_holder_destroy(game, menu);
    gt_core_holder_destroy(game, context);
}

// MNode.getNodePath() -> the node's path.
GT_FUNCTION(0x089BD080u, MNode_getNodePath, Void, (Game &game, u32 result, u32 self)) {
    Frame frame(game, 0x30u);
    const u32 holder = frame.at(0x4u);
    const u32 path = frame.at(0x8u);
    func_089BB3A8(game, holder, self);
    func_089BCE20(game, path, checked(game, word(game, holder)), 0u, kNodePathSeparator);
    return_string(game, result, frame.at(0xCu), path);
    release_string(game, word(game, path));
    gt_core_holder_destroy(game, holder);
}

// MImageFace.getImagePath() -> path; getImagePath(path) sets it. One 0x30 frame as in the original: the string (+4) must sit
// where it does there, since a toString that leaves it unwritten releases what is on the stack.
GT_FUNCTION(0x089E3334u, MImageFace_getImagePath, Void, (Game &game, u32 result, u32 self, u32 argc, Ptr<Object_089E3334_3> argv)) {
    if (argc > 1u) return;
    Frame frame(game, 0x30u);
    const u32 holder = frame.at(0xCu);
    func_089E1104(game, holder, self);
    const u32 face = checked(game, word(game, holder));
    if (argc == 0u) {
        const u32 text = func_089DFA28(game, face);
        return_string(game, result, frame.at(0x8u), text);
    } else {
        const u32 value = checked(game, argv->f0);
        const u32 path = frame.at(0x4u);
        to_string(game, value, path);
        func_089E3200(game, pointer_cast<Object_089E3200>(Ptr<Object_089DFA28>(face)), path);
        release_string(game, word(game, path));
    }
    gt_core_holder_destroy(game, holder);
}

// MImageFace.Texcoord(u0, v0, u1, v1), with exactly four arguments: the four corners' coordinates.
GT_FUNCTION(0x089E14C4u, MImageFace_Texcoord, Void, (Game &game, u32, u32 self, u32 argc, Ptr<u32> argv)) {
    if (argc != 4u) return;
    Frame frame(game, 0x30u);
    const u32 holder = frame.at(0x0u);
    func_089E1104(game, holder, self);
    float value[4];
    for (u32 i = 0u; i < 4u; ++i) value[i] = to_float(game, checked(game, argv[i]));
    func_089E0428(game, checked(game, word(game, holder)), 0u, value[0], value[1]);
    func_089E0428(game, checked(game, word(game, holder)), 1u, value[2], value[1]);
    func_089E0428(game, checked(game, word(game, holder)), 2u, value[2], value[3]);
    func_089E0428(game, checked(game, word(game, holder)), 3u, value[0], value[3]);
    gt_core_holder_destroy(game, holder);
}

// MIconBox.setItemWidget(index, context, widget): with exactly three arguments, sets item argv[0] (its toInt()) of the box to
// argv[2] in context argv[1]. A null box or index value is reported and used anyway.
GT_FUNCTION(0x089E7A00u, MIconBox_setItemWidget, Void, (Game &game, u32, u32 self, u32 argc, Ptr<Object_089E7A00_3> argv)) {
    if (argc != 3u) return;
    Frame frame(game, 0x40u);
    const u32 box = frame.at(0x8u);
    const u32 context = frame.at(0xCu);
    const u32 widget = frame.at(0x10u);
    func_089E5E50(game, box, self);
    put(game, frame.at(0x4u), argv->f4);
    func_089AB244(game, context, frame.at(0x4u));
    put(game, frame.at(0x0u), argv->f8);
    func_08969188(game, widget, frame.at(0x0u));
    const Ptr<Object_089699D8> icon_box = checked(game, word(game, box));
    const u32 index = to_int(game, checked(game, argv->f0));
    func_089E778C(game, icon_box, index, word(game, context), widget);
    gt_core_holder_destroy(game, widget);
    gt_core_holder_destroy(game, context);
    gt_core_holder_destroy(game, box);
}

} // namespace gt::game
