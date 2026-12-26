// Adhoc natives of GT's UI classes (names from GT's registrations, config/symbol_addrs.txt). Each one
// fetches `self` as its engine class (the *As* helpers take the native's self in a1, which these
// calls leave untouched), converts the arguments, calls the engine and drops its holders, in the
// original's order.

#include "decomp_registry.hpp"
#include "value.hpp"

namespace gt::adhoc::ui {
namespace {

constexpr std::uint32_t kHolderCopy = 0x08969188u;      // thunk to holder_copy(holder *to, const holder *from)
constexpr std::uint32_t kHolderReset = 0x08A5BAD8u;
constexpr std::uint32_t kHolderDestroy = 0x08A5B9ECu;

constexpr std::uint32_t kSelfAsRootWindow = 0x089A354Cu;    // (holder *out) [a1 = self]
constexpr std::uint32_t kRootWindowSetFocus = 0x089A301Cu;  // (root window *, widget *)
constexpr std::uint32_t kSelfAsNode = 0x089BB3A8u;          // (holder *out) [a1 = self]
constexpr std::uint32_t kNodeCopy = 0x089BB6C0u;            // (holder *out, node *, a2, a3)
constexpr std::uint32_t kSelfAsRenderContext = 0x089AB370u; // (holder *out, [self or argument])
constexpr std::uint32_t kArgumentAsEvent = 0x089FDB7Cu;     // (holder *out, argument)
constexpr std::uint32_t kPushEvent = 0x0897783Cu;           // (event queue *, event holder *)
constexpr std::uint32_t kSelfAsComposite = 0x08A01338u;     // (holder *out) [a1 = self]
constexpr std::uint32_t kArgumentAsWidget = 0x08969244u;    // (holder *out, argument)
constexpr std::uint32_t kAppendChildSlot = 142u;            // composite->append(context, child)
constexpr std::uint32_t kRenderContextEvents = 0x14u;       // render context +0x14: its update context (event queue)
constexpr std::uint32_t kSelfAsUpdateContext = 0x08978000u; // (holder *out) [a1 = self]
constexpr std::uint32_t kSelfAsTextFace = 0x089896CCu;      // (holder *out) [a1 = self]
constexpr std::uint32_t kTextFaceAdjustScale = 0x0898930Cu;
constexpr std::uint32_t kSelfAsToolTipFace = 0x0897E844u;
constexpr std::uint32_t kToolTipFaceRemove = 0x0897E3D0u;
constexpr std::uint32_t kSelfAsMovieFace = 0x089BEE4Cu;
constexpr std::uint32_t kMovieFaceUnload = 0x089C10C8u;
constexpr std::uint32_t kRootWindowFocusedWidget = 0x089A3130u;  // (root window *) -> widget
constexpr std::uint32_t kRenderContextFinish = 0x0897BB68u;      // (update context *)
constexpr std::uint32_t kCompositeChildCount = 0xF0u;
constexpr std::uint32_t kUpdateContextRenderContext = 0x08977260u;  // (update context *) -> render context
constexpr std::uint32_t kHolderCopyRenderContext = 0x089AB244u;     // holder copy instances
constexpr std::uint32_t kHolderCopyUpdateContext = 0x08977AE4u;
constexpr std::uint32_t kSelfAsOptionMenu = 0x089B6204u;       // (holder *out, [self])
constexpr std::uint32_t kOptionMenuCount = 0x089B5828u;        // (option menu *) -> item count
constexpr std::uint32_t kOptionMenuCurrentItem = 0x089B5E18u;  // (holder *out, option menu *)
constexpr std::uint32_t kOptionMenuItem = 0x089B5DB4u;         // (holder *out, option menu *, index)
constexpr std::uint32_t kOptionMenuSetIndex = 0x089B7C80u;     // (option menu *, render context *, index)
constexpr std::uint32_t kSelfAsIconBox = 0x089E5E50u;          // (holder *out) [a1 = self]
constexpr std::uint32_t kIconBoxItemCount = 0x089E6B00u;       // (icon box *) -> count
constexpr std::uint32_t kIconBoxItemVisible = 0x089E7700u;     // (icon box *, index) -> bool
constexpr std::uint32_t kSelfAsListBox = 0x089CD62Cu;          // (holder *out) [a1 = self]
constexpr std::uint32_t kListBoxSetItemCount = 0x089D027Cu;    // (list box *, count)
constexpr std::uint32_t kCompositeChild = 0x08A00BF4u;         // (composite *, index) -> widget
constexpr std::uint32_t kRemoveChildSlot = 141u;               // composite->remove(context, child)
constexpr std::uint32_t kClearWindowSlot = 147u;               // composite->clear(context)
constexpr std::uint32_t kUpdateContextSync = 0x089C4558u;      // (frames): jumped to
constexpr std::uint32_t kListBoxItemWidget = 0x089CF584u;      // (holder *out, list box *, index, template)
constexpr std::uint32_t kIconBoxItemWidget = 0x089E7AF4u;      // (holder *out, icon box *, index, template)
constexpr std::uint32_t kRenderContextClosePage = 0x089AFC78u; // (render context *, root window *)
constexpr std::uint32_t kIconBoxSetItemCount = 0x089E8848u;    // (icon box *, columns, rows)
constexpr std::uint32_t kIconBoxSetItemTemplate = 0x089E6050u; // (icon box *, render context *, template *)
constexpr std::uint32_t kIconBoxSetItemWidget = 0x089E778Cu;   // (icon box *, index, render context *, widget holder *)
constexpr std::uint32_t kReportNull = 0x08A5BB7Cu;             // (message): what the originals do with a null pointer
constexpr std::uint32_t kListBoxSetItemTemplate = 0x089CDC0Cu; // (list box *, render context *, template *)
constexpr std::uint32_t kCompositeClearChildren = 0x089B8BA0u; // (child list *): the composite's +0xE8
constexpr std::uint32_t kCompositeChildren = 0xE8u;
constexpr std::uint32_t kClearChildSlot = 144u;                // composite->clear_children(context)
constexpr std::uint32_t kRenderContextCommonPage = 0x089ABB0Cu;  // (render context *, std::string name) -> page or 0
constexpr std::uint32_t kHolderCopyPage = 0x08A76AACu;          // thunk to holder_copy
constexpr std::uint32_t kKeyFilter = 0x089D5B30u;               // () -> the key filter
constexpr std::uint32_t kUpdateContextSetKeyFilter = 0x0897BB18u;  // (update context *, filter)
constexpr std::uint32_t kSelfAsEvent = 0x089FDB7Cu;            // (holder *out) [a1 = self]
constexpr std::uint32_t kDispatchEventSlot = 66u;              // event->dispatch() -> int
constexpr std::uint32_t kUpdateContextPadButtonState = 0x08977270u;  // (update context *, button) -> int
constexpr std::uint32_t kApplyAppendSlot = 148u;               // option menu->apply_append(context)
constexpr std::uint32_t kNodePath = 0x089BCE20u;               // (std::string *out, node *, 0, separator)
constexpr std::uint32_t kNodePathSeparator = 0x08CA5DA8u;
constexpr std::uint32_t kSelfAsImageFace = 0x089E1104u;        // (holder *out) [a1 = self]
constexpr std::uint32_t kImageFacePath = 0x089DFA28u;          // (face *) -> const std::string *
constexpr std::uint32_t kImageFaceSetPath = 0x089E3200u;       // (face *, const std::string *)
constexpr std::uint32_t kImageFaceSetTexcoord = 0x089E0428u;   // (u in $f12, v in $f13, face *, corner)
constexpr std::uint32_t kNewStringObject = 0x08A6D2D4u;        // (holder *out, const std::string *)
constexpr std::uint32_t kListBoxItemCount = 0x089CDFF0u;       // (list box *) -> int

void destroy(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t holder) {
    (void)call_guest(rt, ctx, kHolderDestroy, {holder});
}

} // namespace

// self as `self_as`, then engine(object), then the holder is dropped.
void object_call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t self_as, std::uint32_t engine) {
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t holder = frame.at(0u);
    (void)call_guest(rt, ctx, self_as, {holder});
    (void)call_guest(rt, ctx, engine, {rt.memory().load32(holder)});  // NULL is not checked
    destroy(rt, ctx, holder);
}
void MMovieFace_unload(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { object_call(rt, ctx, kSelfAsMovieFace, kMovieFaceUnload); }

// self as `self_as` into a frame holder, `use(object)`, then drop the holder. The *As* helpers get
// self in a1, which call_guest leaves as the native's own.
template <typename Use>
void self_call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t self_as, Use use) {
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t holder = frame.at(0u);
    (void)call_guest(rt, ctx, self_as, {holder});
    use(rt.memory().load32(holder));  // NULL is not checked (the originals only report it)
    destroy(rt, ctx, holder);
}

// Argument `index` as an integer (its toInt()).
std::int32_t int_argument(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t argv,
                          std::uint32_t index) {
    return to_int(rt, ctx, rt.memory().load32(argv + 4u * index));
}

// *result = the holder `make(out)` fills, dropping `out` afterwards (the getters returning objects).
template <typename Make>
void return_holder(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t result, Make make) {
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t out = frame.at(0u);
    make(out);
    if (result != out) (void)call_guest(rt, ctx, kHolderReset, {result, rt.memory().load32(out)});
    destroy(rt, ctx, out);
}

// MListBox.setItemCount(count), with exactly one argument.
void MListBox_setItemCount(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t argv = ctx.gpr[7];
    if (ctx.gpr[6] != 1u) return;
    self_call(rt, ctx, kSelfAsListBox, [&](std::uint32_t box) {
        const std::int32_t count = int_argument(rt, ctx, argv, 0u);
        (void)call_guest(rt, ctx, kListBoxSetItemCount, {box, static_cast<std::uint32_t>(count)});
    });
}

// Allegrex trunc.w.s: toward zero; NaN and out-of-range values give 0x7FFFFFFF (portable: no C++ UB).
std::int32_t trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<std::int32_t>(value);
}

// MUpdateContext.Sync(seconds = 1/60): waits that many frames (seconds * 60). Module function
// (result, argc, argv); the original jumps to the wait.
void MUpdateContext_Sync(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const auto argc = static_cast<std::int32_t>(ctx.gpr[5]);
    const std::uint32_t argv = ctx.gpr[6];
    std::int32_t frames = 1;
    if (argc > 0) frames = trunc_w_s(to_float(rt, ctx, rt.memory().load32(argv)) * 60.0f);
    tail_call(ctx, kUpdateContextSync, {static_cast<std::uint32_t>(frames)});
}

// MListBox/MIconBox.getItemWidget(index[, template]) -> the item's widget (made from the template,
// if one is given).
void get_item_widget(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t self_as, std::uint32_t item_widget) {
    const std::uint32_t result = ctx.gpr[4];
    const std::uint32_t argc = ctx.gpr[6];
    const std::uint32_t argv = ctx.gpr[7];
    if (argc != 1u && argc != 2u) return;
    self_call(rt, ctx, self_as, [&](std::uint32_t box) {
        GuestFrame frame(ctx, 0x10u);
        const std::uint32_t raw = frame.at(0x0u);
        const std::uint32_t item_template = frame.at(0x4u);
        std::uint32_t template_object = 0u;
        if (argc == 2u) {
            rt.memory().store32(raw, rt.memory().load32(argv + 4u));
            (void)call_guest(rt, ctx, kHolderCopyRenderContext, {item_template, raw});
            template_object = rt.memory().load32(item_template);
        }
        const std::int32_t index = int_argument(rt, ctx, argv, 0u);
        return_holder(rt, ctx, result, [&](std::uint32_t out) {
            (void)call_guest(rt, ctx, item_widget, {out, box, static_cast<std::uint32_t>(index), template_object});
        });
        if (argc == 2u) destroy(rt, ctx, item_template);
    });
}
// MRenderContext.closePage(page), with exactly one argument.
void MRenderContext_closePage(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[5];
    const std::uint32_t argv = ctx.gpr[7];
    if (ctx.gpr[6] != 1u) return;
    GuestFrame frame(ctx, 0x10u);
    const std::uint32_t page = frame.at(0x0u);
    const std::uint32_t context = frame.at(0x4u);
    (void)call_guest(rt, ctx, kSelfAsRootWindow, {page, argv});
    (void)call_guest(rt, ctx, kSelfAsRenderContext, {context, self});
    (void)call_guest(rt, ctx, kRenderContextClosePage, {rt.memory().load32(context), rt.memory().load32(page)});
    destroy(rt, ctx, context);
    destroy(rt, ctx, page);
}

// MIconBox/MListBox.setItemTemplate(context, template), with exactly two arguments.
void set_item_template(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t self_as, std::uint32_t set) {
    const std::uint32_t argv = ctx.gpr[7];
    if (ctx.gpr[6] != 2u) return;
    auto &memory = rt.memory();
    GuestFrame frame(ctx, 0x30u);
    const std::uint32_t raw = frame.at(0x0u);
    const std::uint32_t box = frame.at(0x4u);
    const std::uint32_t context = frame.at(0x8u);
    const std::uint32_t item_template = frame.at(0xCu);
    // The callees spill s0-s3 where later stale reads find them: keep the original's values.
    const std::uint32_t s0 = ctx.gpr[16], s1 = ctx.gpr[17], s2 = ctx.gpr[18], s3 = ctx.gpr[19];
    ctx.gpr[16] = argv;
    ctx.gpr[17] = box;
    ctx.gpr[18] = item_template;
    ctx.gpr[19] = context;
    (void)call_guest(rt, ctx, self_as, {box});
    (void)call_guest(rt, ctx, kSelfAsRenderContext, {context, argv});
    memory.store32(raw, memory.load32(argv + 4u));
    (void)call_guest(rt, ctx, kHolderCopy, {item_template, raw});
    ctx.gpr[16] = memory.load32(box);
    (void)call_guest(rt, ctx, set, {memory.load32(box), memory.load32(context), memory.load32(item_template)});
    destroy(rt, ctx, item_template);
    destroy(rt, ctx, context);
    destroy(rt, ctx, box);
    ctx.gpr[16] = s0;
    ctx.gpr[17] = s1;
    ctx.gpr[18] = s2;
    ctx.gpr[19] = s3;
}
void MIconBox_setItemTemplate(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { set_item_template(rt, ctx, kSelfAsIconBox, kIconBoxSetItemTemplate); }
void MListBox_setItemTemplate(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { set_item_template(rt, ctx, kSelfAsListBox, kListBoxSetItemTemplate); }

// MComposite.clearChild() / clearChild(context).
void MComposite_clearChild(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t argc = ctx.gpr[6];
    const std::uint32_t argv = ctx.gpr[7];
    if (argc == 0u) {
        self_call(rt, ctx, kSelfAsComposite, [&](std::uint32_t composite) {
            (void)call_guest(rt, ctx, kCompositeClearChildren, {composite + kCompositeChildren});
        });
    } else if (argc == 1u) {
        self_call(rt, ctx, kSelfAsComposite, [&](std::uint32_t composite) {
            GuestFrame frame(ctx, 0x10u);
            const std::uint32_t context = frame.at(0u);
            (void)call_guest(rt, ctx, kSelfAsRenderContext, {context, argv});
            (void)call_guest(rt, ctx, virtual_function(rt, composite, kClearChildSlot), {composite, rt.memory().load32(context)});
            destroy(rt, ctx, context);
        });
    }
}

// MRenderContext.finish(): with no arguments, finishes the context's update context.
void MRenderContext_finish(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    if (ctx.gpr[6] != 0u) return;
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t context = frame.at(0u);
    (void)call_guest(rt, ctx, kSelfAsRenderContext, {context});
    (void)call_guest(rt, ctx, kRenderContextFinish, {rt.memory().load32(rt.memory().load32(context) + kRenderContextEvents)});
    destroy(rt, ctx, context);
}

} // namespace gt::adhoc::ui

// Not comparable yet (calls a kernel import that is not replay-safe), so not swapped in: GT_DECOMP(0x089C11D0u, gt::adhoc::ui::MMovieFace_unload, gt::ReturnKind::Void);
// Not comparable yet (calls a kernel import that is not replay-safe), so not swapped in: GT_DECOMP(0x089D02B8u, gt::adhoc::ui::MListBox_setItemCount, gt::ReturnKind::Void);
// Not comparable yet (calls a kernel import that is not replay-safe), so not swapped in: GT_DECOMP(0x08978080u, gt::adhoc::ui::MUpdateContext_Sync, gt::ReturnKind::Void);
// Not comparable yet (calls a kernel import that is not replay-safe), so not swapped in: GT_DECOMP(0x089AB5D8u, gt::adhoc::ui::MRenderContext_finish, gt::ReturnKind::Void);
// Not comparable yet (sleeps the thread: sceKernelSleepThread), so not swapped in: GT_DECOMP(0x089AFE00u, gt::adhoc::ui::MRenderContext_closePage, gt::ReturnKind::Void);
GT_DECOMP(0x089E6160u, gt::adhoc::ui::MIconBox_setItemTemplate, gt::ReturnKind::Void);
GT_DECOMP(0x089CDD40u, gt::adhoc::ui::MListBox_setItemTemplate, gt::ReturnKind::Void);
// Not comparable yet (sleeps the thread: sceKernelSleepThread), so not swapped in: GT_DECOMP(0x08A018D8u, gt::adhoc::ui::MComposite_clearChild, gt::ReturnKind::Void);
