// Small leaf functions the race path calls hundreds of thousands of times, picked with a call probe
// (GT_PROBE_SYMBOLS over every undone function). Their classes and subsystems aren't known yet, so
// they keep their addresses as names; each comment says what the code does. Written from the asm.

#include "gt/globals/08CA9.hpp"
#include "gt/globals/08CE6.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/fpu.hpp"
#include "gt/vfpu.hpp"
#include "decomp_registry.hpp"
#include "guest_call.hpp"
#include "gt/game/hot_common.hpp"

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdint>

namespace gt::game {
namespace {

// s0-s7: the original saves and restores them, so a body may set them for a callee that spills them.
class SavedS {
public:
    explicit SavedS(psprecomp::AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
    }
    ~SavedS() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
    }
    SavedS(const SavedS &) = delete;
    SavedS &operator=(const SavedS &) = delete;

private:
    psprecomp::AllegrexContext &ctx_;
    std::uint32_t saved_[8];
};
// The values the original holds in s0, s1, ... while it calls (in that order), given back at the end of the block. A callee that saves those
// registers leaves them on the stack, and some routine later reads that memory as a structure it never cleared.
class HeldValues {
public:
    HeldValues(psprecomp::AllegrexContext &ctx, std::initializer_list<std::uint32_t> values) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        unsigned reg = 16u;
        for (const std::uint32_t value : values) ctx.gpr[reg++] = value;
    }
    ~HeldValues() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
    }
    HeldValues(const HeldValues &) = delete;
    HeldValues &operator=(const HeldValues &) = delete;

private:
    psprecomp::AllegrexContext &ctx_;
    std::uint32_t saved_[8];
};

std::uint32_t word(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load32(address); }
} // namespace

// --- element addresses: this->array + index * stride (+ offset) ---

// The current-entry accessors of one class: entries (0x40 bytes) at +0xB0, the current index at +0xB4.
std::uint32_t current_entry(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    return word(rt, ctx.gpr[4] + 0xB0u) + (word(rt, ctx.gpr[4] + 0xB4u) << 6);
}
// --- flags ---

// --- stores ---

// --- text and memory ---

// --- a nesting lock ---

} // namespace gt::game

// --- batch 2 ---

namespace gt::game {
namespace {

constexpr std::uint32_t kBigRecords = data_static_block_base_table;      // 0xB60-byte records

} // namespace

// func_088CB360(i) -> &records[i] (0xB60 bytes each; a madd, so HI changes too).
void func_088CB360(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) {
    const std::uint64_t accumulator = (static_cast<std::uint64_t>(ctx.hi) << 32) | kBigRecords;
    const auto product = static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(ctx.gpr[4])) * 0xB60);
    const std::uint64_t sum = accumulator + product;
    ctx.lo = static_cast<std::uint32_t>(sum);
    ctx.hi = static_cast<std::uint32_t>(sum >> 32);
    ctx.gpr[2] = ctx.lo;
}

} // namespace gt::game

GT_DECOMP(0x088CB360u, gt::game::func_088CB360, gt::ReturnKind::Word);

// --- batch 3 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// --- batch 4 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// --- batch 5 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// --- batch 6 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// --- batch 7 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// --- batch 8 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// --- batch 9 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// --- batch 10 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// --- batch 11 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// --- batch 12 ---

namespace gt::game {
namespace {

constexpr std::uint32_t kNotifyDisabled = &g_notify_disabled;   // a global flag byte: notifications off
} // namespace

// run_second_entry_callback / ..990 / ..96C / ..948 / ..924(list): unless notifications are off (0x08CFFB70),
// runs the list with one of five callbacks (through for_each_entry or for_each_entry_with_float).
void notify(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t walk, std::uint32_t callback) {
    if (rt.memory().load8(kNotifyDisabled) != 0u) return;
    tail_call(ctx, walk, {ctx.gpr[4], callback});
}
} // namespace gt::game

// Never reached on the three routes: written, registered once one does.
// update_submodules_2 was not compared in the isolated runs (never called on the pad routes, or it blocks), so the gate can't check it.
// GT_DECOMP(0x08AD96A0u, gt::game::update_submodules_2, gt::ReturnKind::Void);

// --- batch 13 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// --- batch 14 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// --- batch 15 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// --- batch 16 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// --- batch 17 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// --- batch 18 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// --- batch 19 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// --- batch 20 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// Not registered: every case calls a kernel import the isolated diff run cannot replay ("not
// comparable 22/22" on the race route), so the gate can't check it.
// sleep_microseconds was not compared in the isolated runs (never called on the pad routes, or it blocks), so the gate can't check it.
// GT_DECOMP(0x08B2E2B8u, gt::game::sleep_microseconds, gt::ReturnKind::Word);
// Not registered: every case calls a kernel import the isolated diff run cannot replay ("not
// comparable 22/22" on the race route), so the gate can't check it.
// signal_semaphore_if_present was not compared in the isolated runs (never called on the pad routes, or it blocks), so the gate can't check it.
// GT_DECOMP(0x08AEB930u, gt::game::signal_semaphore_if_present, gt::ReturnKind::Word);
// Not registered: every case calls a kernel import the isolated diff run cannot replay ("not
// comparable 22/22" on the race route), so the gate can't check it.
// wait_semaphore_if_present was not compared in the isolated runs (never called on the pad routes, or it blocks), so the gate can't check it.
// GT_DECOMP(0x08AEB908u, gt::game::wait_semaphore_if_present, gt::ReturnKind::Word);

// --- batch 21 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// --- batch 22 ---

namespace gt::game {
namespace {

constexpr std::uint32_t kContext9138 = &g_pump_counter; // the object func_08B2EFDC passes first

// `body(this)` between `enter(this)` and the tail call `leave(this)`.
void bracketed_by(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t enter, std::uint32_t body,
                  std::uint32_t leave) {
    const std::uint32_t self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        (void)call_guest(rt, ctx, enter, {self});
        (void)call_guest(rt, ctx, body, {self});
    }
    tail_call(ctx, leave, {self});
}

} // namespace

void func_08B2EFDC(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) {
    tail_call(ctx, 0x08B1C590u, {kContext9138, ctx.gpr[5], ctx.gpr[4], ctx.gpr[5]});
}
// wait_for_signal_guarded / signal_waiter_guarded(this): wait_for_signal / pulse_waiter_or_set_pending between func_08B34880 and
// func_08B34B1C (the other lock pair of signal_waiter_locked).
void wait_for_signal_guarded(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { bracketed_by(rt, ctx, 0x08B34880u, 0x08B28C04u, 0x08B34B1Cu); }
} // namespace gt::game

// Not registered: it reaches a kernel import the isolated diff run cannot replay ("not comparable"
// in all 58 cases), so the gate can't check it.
// func_08B2EFF0 was not compared in the isolated runs (never called on the pad routes, or it blocks), so the gate can't check it.
// GT_DECOMP(0x08B2EFF0u, gt::game::func_08B2EFF0, gt::ReturnKind::Word);
// Not registered: it reaches a kernel import the isolated diff run cannot replay ("not comparable"
// in all 58 cases), so the gate can't check it.
// func_08B2EFDC was not compared in the isolated runs (never called on the pad routes, or it blocks), so the gate can't check it.
// GT_DECOMP(0x08B2EFDCu, gt::game::func_08B2EFDC, gt::ReturnKind::Word);
// Not registered: it reaches a kernel import the isolated diff run cannot replay ("not comparable"
// in all 58 cases), so the gate can't check it.
// wait_for_signal_guarded was not compared in the isolated runs (never called on the pad routes, or it blocks), so the gate can't check it.
// GT_DECOMP(0x08B28CD4u, gt::game::wait_for_signal_guarded, gt::ReturnKind::Word);

// --- batch 23 ---

namespace gt::game {
namespace {

// The queries of one class on its source at +0xC: `query(source)`, or `absent` without a source.
enum class SourceResult { Value, NonZero, IsTwo };
} // namespace

} // namespace gt::game

// --- batch 24 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// --- batch 25 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// Not registered: the harness never sees a call to it on the three pad routes ("calls 0"), so it is
// untested.

// --- batch 26 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// Not registered: the harness never sees a call to it on the three pad routes ("calls 0"), so the gate can't check it.
// Not registered: the harness never sees a call to it on the three pad routes ("calls 0"), so the gate can't check it.
// Not registered: the harness never sees a call to it on the three pad routes ("calls 0"), so the gate can't check it.

// --- batch 27 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// Not registered: it reaches a kernel import the isolated diff run cannot replay ("not comparable" in
// all 30 cases), so the gate can't check it.
// func_089C4558 was not compared in the isolated runs (never called on the pad routes, or it blocks), so the gate can't check it.
// GT_DECOMP(0x089C4558u, gt::game::func_089C4558, gt::ReturnKind::Word);

// --- batch 28 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// --- batch 29 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// Not registered: it reaches a kernel import the isolated diff run cannot replay ("not comparable" in
// all 23 cases), so the gate can't check it.
// func_08B1C47C was not compared in the isolated runs (never called on the pad routes, or it blocks), so the gate can't check it.
// GT_DECOMP(0x08B1C47Cu, gt::game::func_08B1C47C, gt::ReturnKind::Word);

// --- batch 30 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// Not registered: the harness never sees a call to it on the three pad routes ("calls 0"), so it is
// untested.

// --- batch 31 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// Not registered: it reaches a kernel import the isolated diff run cannot replay ("not comparable" in
// all 18 cases), so the gate can't check it.
// replace_own_font_entry was not compared in the isolated runs (never called on the pad routes, or it blocks), so the gate can't check it.
// GT_DECOMP(0x08A4D2D4u, gt::game::replace_own_font_entry, gt::ReturnKind::Word);
// Not registered: it reaches a kernel import the isolated diff run cannot replay ("not comparable" in
// all 17 cases), so the gate can't check it.
// func_08A4D2F8 was not compared in the isolated runs (never called on the pad routes, or it blocks), so the gate can't check it.
// GT_DECOMP(0x08A4D2F8u, gt::game::func_08A4D2F8, gt::ReturnKind::Word);
// Not registered: it reaches a kernel import the isolated diff run cannot replay ("not comparable" in
// all 17 cases), so the gate can't check it.
// func_089F0AF4 was not compared in the isolated runs (never called on the pad routes, or it blocks), so the gate can't check it.
// GT_DECOMP(0x089F0AF4u, gt::game::func_089F0AF4, gt::ReturnKind::Word);

// --- batch 32 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// Not registered: the harness never sees a call to it on the three pad routes ("calls 0"), so it is
// untested.
// Not registered: the harness never sees a call to it on the three pad routes ("calls 0"), so it is
// untested.

// --- batch 33 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// construct_scroll_box_base is reached only from inside its generated unit (the harness saw no call), so the gate
// can't check it.
// mProject_init_and_load_localized_file reaches kernel imports the isolated run can't replay (not comparable in all 12 cases), so
// the gate can't check it.
// mProject_init_and_load_localized_file was not compared in the isolated runs (never called on the pad routes, or it blocks), so the gate can't check it.
// GT_DECOMP(0x089B45ECu, gt::game::mProject_init_and_load_localized_file, gt::ReturnKind::Word);

// --- batch 34 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// forward_values_flag_and_floats reaches kernel imports through its virtual (not comparable in all 10 cases), so the gate can't check it.
// GT_DECOMP(0x08ABC9D0u, gt::game::forward_values_flag_and_floats, gt::ReturnKind::Word);

// --- batch 35 ---

namespace gt::game {
namespace {


} // namespace

// Class_08CD91A0_stop_active_request(this): when the flag at +0x19DD is set: clears +0x19EC / +0x19F0, signal_waiter_locked(this +
// 0x1984), wait_for_signal_locked(this + 0x1900), and clears the flag.
void Class_08CD91A0_stop_active_request(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    ctx.gpr[2] = rt.memory().load8(self + 0x19DDu);
    ctx.gpr[4] = self + 0x1984u;
    if (ctx.gpr[2] == 0u) return;
    rt.memory().store32(self + 0x19F0u, 0u);
    rt.memory().store32(self + 0x19ECu, 0u);
    {
        GuestFrame frame(ctx, 0x10u);
        (void)call_guest(rt, ctx, 0x08B28C74u, {self + 0x1984u});
        ctx.gpr[2] = call_guest(rt, ctx, 0x08B28C44u, {self + 0x1900u});
    }
    rt.memory().store8(self + 0x19DDu, 0u);
}

} // namespace gt::game

// Class_08CD91A0_stop_active_request reaches kernel imports the isolated run can't replay (not comparable in all 28 cases),
// so the gate can't check it.
// GT_DECOMP(0x08B17308u, gt::game::Class_08CD91A0_stop_active_request, gt::ReturnKind::Void);

// --- batch 36 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// --- batch 37 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// --- batch 38 ---

namespace gt::game {
namespace {

} // namespace

// func_08B177E4(this, keep): wait_for_signal_locked(this + 0x1958); unless keep or +0x19F8 is non-negative:
// signal_waiter_locked(this + 0x19B0), the byte +0x15 of +0x19E0 set, func_08B7B34C(this + 0x1878, 2).
void func_08B177E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t keep = ctx.gpr[5] & 0xFFu;
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = call_guest(rt, ctx, 0x08B28C44u, {self + 0x1958u});
    if (keep != 0u) return;
    ctx.gpr[2] = word(rt, self + 0x19F8u);
    if (static_cast<std::int32_t>(ctx.gpr[2]) >= 0) return;
    (void)call_guest(rt, ctx, 0x08B28C74u, {self + 0x19B0u});
    rt.memory().store8(word(rt, self + 0x19E0u) + 0x15u, 1u);
    throw_call(frame, ctx, 0x08B7B34Cu, 0x08B17838u, {self + 0x1878u, 2u});  // longjmp: never back, so no host frame of this call is left
}

} // namespace gt::game

GT_DECOMP(0x08B177E4u, gt::game::func_08B177E4, gt::ReturnKind::Void);
// forward_value_to_device_2 reaches kernel imports the isolated run can't replay (not comparable in all 36 cases),
// so the gate can't check it.
// GT_DECOMP(0x08B0C6B8u, gt::game::forward_value_to_device_2, gt::ReturnKind::Word);

// --- batch 39 ---

namespace gt::game {
namespace {

} // namespace

// forward_value_with_flag(a, b) -> the virtual +0x84 (r, a, b, 1) of r = func_08B0C43C(a, b), -1 without one.
void forward_value_with_flag(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t a = ctx.gpr[4], b = ctx.gpr[5];
    std::uint32_t r;
    {
        GuestFrame frame(ctx, 0x10u);
        r = call_guest(rt, ctx, 0x08B0C43Cu, {a, b});
    }
    if (r == 0u) {
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    ctx.gpr[3] = word(rt, r);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x84u);
    tail_call(ctx, ctx.gpr[2], {r, a, b, 1u});
}

} // namespace gt::game

// forward_value_with_flag reaches kernel imports the isolated run can't replay (not comparable in all 42 cases),
// so the gate can't check it.
// GT_DECOMP(0x08B0C650u, gt::game::forward_value_with_flag, gt::ReturnKind::Word);
// submit_pair_and_flip_index reaches kernel imports the isolated run can't replay (not comparable in all 33 cases),
// so the gate can't check it.
// GT_DECOMP(0x08B180F4u, gt::game::submit_pair_and_flip_index, gt::ReturnKind::Word);

// --- batch 40 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// --- batch 41 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// --- batch 42 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// --- batch 43 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// show_channel_picture reaches kernel imports the isolated run can't replay (not comparable in all 58 cases),
// so the gate can't check it.
// process_object_if_claimed reaches kernel imports the isolated run can't replay (not comparable in all 26 cases),
// so the gate can't check it.
// GT_DECOMP(0x08B10D34u, gt::game::process_object_if_claimed, gt::ReturnKind::Void);

// --- batch 44 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// --- batch 45 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// request_file_with_zero_pair_2 reaches kernel imports the isolated run can't replay (not comparable in all 24 cases),
// so the gate can't check it.
// GT_DECOMP(0x08B10204u, gt::game::request_file_with_zero_pair_2, gt::ReturnKind::Word);
// get_file_status reaches kernel imports the isolated run can't replay (not comparable in all 21 cases),
// so the gate can't check it.
// GT_DECOMP(0x08B0EC60u, gt::game::get_file_status, gt::ReturnKind::Word);

// --- batch 46 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// apply_pending_record_changes reaches kernel imports the isolated run can't replay (not comparable in all 55 cases),
// so the gate can't check it.
// GT_DECOMP(0x08AEC61Cu, gt::game::apply_pending_record_changes, gt::ReturnKind::Word);

// --- batch 47 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// read_into_buffer reaches kernel imports the isolated run can't replay (not comparable in all 14 cases),
// so the gate can't check it.
// GT_DECOMP(0x08AC03E0u, gt::game::read_into_buffer, gt::ReturnKind::Word);

// --- batch 48 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// --- batch 49 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// --- batch 50 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// Batch 141 (2026-10-25): the rest of this family, which no route reaches — verified by synthetic cases.
// close_open_file_through_device reaches kernel imports the isolated run can't replay (not comparable in all 30 cases),
// so the gate can't check it.
// GT_DECOMP(0x08B0C71Cu, gt::game::close_open_file_through_device, gt::ReturnKind::Word);
// build_file_record_with_empty_ranges reaches kernel imports the isolated run can't replay (not comparable in all 13 cases),
// so the gate can't check it.
// GT_DECOMP(0x08B10170u, gt::game::build_file_record_with_empty_ranges, gt::ReturnKind::Word);
// run_callback_on_open_file reaches kernel imports the isolated run can't replay (not comparable in all 11 cases),
// so the gate can't check it.
// GT_DECOMP(0x08AC0290u, gt::game::run_callback_on_open_file, gt::ReturnKind::Word);

// --- batch 51 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

namespace gt::game {

} // namespace gt::game

namespace gt::game {

} // namespace gt::game

// --- batch 52 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

namespace gt::game {

} // namespace gt::game

// request_file_with_empty_ranges_2 reaches kernel imports the isolated run can't replay (not comparable in all 25 cases),
// so the gate can't check it.
// GT_DECOMP(0x08B100D0u, gt::game::request_file_with_empty_ranges_2, gt::ReturnKind::Word);
// require_script_for_source reaches kernel imports the isolated run can't replay (not comparable in all 12 cases),
// so the gate can't check it.
// GT_DECOMP(0x089C5BB8u, gt::game::require_script_for_source, gt::ReturnKind::Void);

// --- batch 53 ---

namespace gt::game {
namespace {

// The script setting of MCarDriverParameter_manual and its siblings: the target `make` gives (`convert` of it); with
// n > 0 `set`(target, the held object's virtual +0x3C, as a bool when `as_bool`), else out = adhoc_new_integer_object
// of `get`(target). The made object sits at sp + `slot` (n > 0) or sp + 4.
struct TargetSetting {
    std::uint32_t make, convert, target_message, held_message, get, set;
    bool as_bool;
    std::uint32_t slot;
};

} // namespace

} // namespace gt::game

// Not registered: the harness never sees a call to it on the three pad routes ("calls 0": only reached from inside its generated unit), so the gate can't check it.
// Not registered: the harness never sees a call to it on the three pad routes ("calls 0": only reached from inside its generated unit), so the gate can't check it.
// Not registered: the harness never sees a call to it on the three pad routes ("calls 0": only reached from inside its generated unit), so the gate can't check it.
// Not registered: the harness never sees a call to it on the three pad routes ("calls 0": only reached from inside its generated unit), so the gate can't check it.
// unload_module_2 reaches kernel imports the isolated run can't replay (not comparable in all 12 cases),
// so the gate can't check it.
// GT_DECOMP(0x08B2EE2Cu, gt::game::unload_module_2, gt::ReturnKind::Void);
// set_clamped_reverb_volume reaches kernel imports the isolated run can't replay (not comparable in all 12 cases),
// so the gate can't check it.
// clear_widget_references reaches kernel imports the isolated run can't replay (not comparable in all 12 cases),
// so the gate can't check it.
// GT_DECOMP(0x089B17B8u, gt::game::clear_widget_references, gt::ReturnKind::Void);
// --- batch 54 ---

namespace gt::game {

namespace {

} // namespace

namespace {

} // namespace

} // namespace gt::game

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// set_reverb_param reaches kernel imports the isolated run can't replay (not comparable in all 8 cases),
// so the gate can't check it.
// --- batch 55 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

namespace gt::game {

namespace {

} // namespace

} // namespace gt::game

// --- batch 56 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// set_value_and_notify_entries is never called on the pad routes (compared 0, calls 0), so the gate can\'t check it.
// has_matching_valid_time is never called on the pad routes (compared 0, calls 0), so the gate can\'t check it.
// GT_DECOMP(0x088D09E8u, gt::game::has_matching_valid_time, gt::ReturnKind::Word);
// transfer_and_reset_record is never called on the pad routes (compared 0, calls 0), so the gate can\'t check it.
// GT_DECOMP(0x088D0674u, gt::game::transfer_and_reset_record, gt::ReturnKind::Void);
// create_callback_on_owner_thread reaches calls the isolated run can\'t replay (not comparable in all its cases),
// so the gate can\'t check it.
// GT_DECOMP(0x08B2ECACu, gt::game::create_callback_on_owner_thread, gt::ReturnKind::Word);
// start_record_worker_once reaches calls the isolated run can\'t replay (not comparable in all its cases),
// so the gate can\'t check it.
// GT_DECOMP(0x08ACE9DCu, gt::game::start_record_worker_once, gt::ReturnKind::Void);
// shut_down_and_release_handle reaches calls the isolated run can\'t replay (not comparable in all its cases),
// so the gate can\'t check it.
// GT_DECOMP(0x08ACB500u, gt::game::shut_down_and_release_handle, gt::ReturnKind::Void);
// func_08AC0194 reaches calls the isolated run can\'t replay (not comparable in all its cases),
// so the gate can\'t check it.
// GT_DECOMP(0x08AC0194u, gt::game::func_08AC0194, gt::ReturnKind::Void);
// forward_name_to_object reaches calls the isolated run can\'t replay (not comparable in all its cases),
// so the gate can\'t check it.
// GT_DECOMP(0x08ABBAE0u, gt::game::forward_name_to_object, gt::ReturnKind::Word);
// start_global_thread reaches calls the isolated run can\'t replay (not comparable in all its cases),
// so the gate can\'t check it.
// GT_DECOMP(0x08B2E250u, gt::game::start_global_thread, gt::ReturnKind::Void);

// --- batch 57 ---

namespace gt::game {
namespace {

} // namespace

// MMenuGameObjectManager_initialize(): a holder made by mMenuGameObjectManager_holder_from (gt_core_null_object_check(message) when its object is null), load_project_and_start_thread(object),
// the holder released (gt_core_holder_destroy).
void MMenuGameObjectManager_initialize(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    (void)call_guest(rt, ctx, 0x08A14610u, {frame.at(0u)});
    const std::uint32_t object = word(rt, frame.at(0u));
    if (object == 0u) (void)call_guest(rt, ctx, 0x08A5BB7Cu, {text_08CA9A6C});
    (void)call_guest(rt, ctx, 0x08A14D94u, {object});
    (void)call_guest(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

} // namespace gt::game

// func_08B1C3E4 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08B1C3E4u, gt::game::func_08B1C3E4, gt::ReturnKind::Void);
// func_08AD0974 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08AD0974u, gt::game::func_08AD0974, gt::ReturnKind::Void);
// create_thread_and_notify_instance reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08AD08A4u, gt::game::create_thread_and_notify_instance, gt::ReturnKind::Void);
// Class_08CD6B38_start_screen_rendering reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08ACEFD4u, gt::game::Class_08CD6B38_start_screen_rendering, gt::ReturnKind::Void);  // batch 104: still not comparable (its cases reach sceGeListEnQueue)
// func_08ACAFDC reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08ACAFDCu, gt::game::func_08ACAFDC, gt::ReturnKind::Void);
// func_08ACAFCC reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08ACAFCCu, gt::game::func_08ACAFCC, gt::ReturnKind::Void);
// ensure_singleton_thread_started reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08AC4398u, gt::game::ensure_singleton_thread_started, gt::ReturnKind::Void);
// ensure_member_thread_started reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08AC3308u, gt::game::ensure_member_thread_started, gt::ReturnKind::Word);
// func_08AC0388 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08AC0388u, gt::game::func_08AC0388, gt::ReturnKind::Void);
// stop_handle_immediately reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08ABCC1Cu, gt::game::stop_handle_immediately, gt::ReturnKind::Void);
// render_glyphs reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08A5176Cu, gt::game::render_glyphs, gt::ReturnKind::Void);
// MMenuGameObjectManager_initialize reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08A14FF0u, gt::game::MMenuGameObjectManager_initialize, gt::ReturnKind::Void);

// --- batch 58 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// process_list_nodes reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x089B8C18u, gt::game::process_list_nodes, gt::ReturnKind::Void);
// set_display_text_by_key reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x089378D4u, gt::game::set_display_text_by_key, gt::ReturnKind::Void);
// func_0892C8B8 is a tail call (v0 is the callee's) that no route calls on its own: compared 0 in every fast run, so its sabotage
// was not detected and it can't be verified; it runs as the recompiled original.
// GT_DECOMP(0x0892C8B8u, gt::game::func_0892C8B8, gt::ReturnKind::Word);
// func_089272EC is never called on the pad routes (compared 0, calls 0), so the gate can't check it.
// GT_DECOMP(0x089272ECu, gt::game::func_089272EC, gt::ReturnKind::Void);
// Class_08CC5DC8_reset_rig_and_clear_index is never called on the pad routes (compared 0, calls 0), so the gate can't check it.
// GT_DECOMP(0x0891FEF0u, gt::game::Class_08CC5DC8_reset_rig_and_clear_index, gt::ReturnKind::Void);
// Class_08CC5CC0_reset_rig_and_vectors is never called on the pad routes (compared 0, calls 0), so the gate can't check it.
// GT_DECOMP(0x0891C840u, gt::game::Class_08CC5CC0_reset_rig_and_vectors, gt::ReturnKind::Void);
// Class_08CC5D70_reset_rig_and_state is never called on the pad routes (compared 0, calls 0), so the gate can't check it.
// GT_DECOMP(0x0891C724u, gt::game::Class_08CC5D70_reset_rig_and_state, gt::ReturnKind::Void);
// Class_08CC5B98_reset_rig_and_set_ten is never called on the pad routes (compared 0, calls 0), so the gate can't check it.
// GT_DECOMP(0x0891A508u, gt::game::Class_08CC5B98_reset_rig_and_set_ten, gt::ReturnKind::Void);
// get_second_element_value is never called on the pad routes (compared 0, calls 0), so the gate can't check it.
// GT_DECOMP(0x08917918u, gt::game::get_second_element_value, gt::ReturnKind::Word);

// --- batch 59 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// func_088E43C0 is never called on the pad routes (compared 0, calls 0), so the gate can't check it.
// GT_DECOMP(0x088E43C0u, gt::game::func_088E43C0, gt::ReturnKind::Void);
// func_0885E710 is never called on the pad routes (compared 0, calls 0), so the gate can't check it.
// GT_DECOMP(0x0885E710u, gt::game::func_0885E710, gt::ReturnKind::Word);
// is_target_busy is never called on the pad routes (compared 0, calls 0), so the gate can't check it.
// GT_DECOMP(0x0885EF5Cu, gt::game::is_target_busy, gt::ReturnKind::Word);
// adhoc_init_0049D4_load_map_and_array reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08809608u, gt::game::adhoc_init_0049D4_load_map_and_array, gt::ReturnKind::Void);

// --- batch 60 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// func_08A563E8 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08A563E8u, gt::game::func_08A563E8, gt::ReturnKind::Word);
// mRaceDisplayFace_beginN reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x088152F8u, gt::game::mRaceDisplayFace_beginN, gt::ReturnKind::Void);
// set_up_race_locked reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x0885D010u, gt::game::set_up_race_locked, gt::ReturnKind::Word);
// init_display_text_and_clear_registers reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x0892EE54u, gt::game::init_display_text_and_clear_registers, gt::ReturnKind::Void);
// mSaveDataUtilPSP_destroy_and_free reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08A1D6B8u, gt::game::mSaveDataUtilPSP_destroy_and_free, gt::ReturnKind::Void);
// mMovieFace_set_owner_and_fill_holder reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x089BFB70u, gt::game::mMovieFace_set_owner_and_fill_holder, gt::ReturnKind::Void);
// build_and_report_held_value reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x089C5680u, gt::game::build_and_report_held_value, gt::ReturnKind::Word);
// Object_generator reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08A79420u, gt::game::Object_generator, gt::ReturnKind::Void);

// --- batch 61 ---

namespace gt::game {

} // namespace gt::game

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// MVoucher_loadDRMModule reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08A1B720u, gt::game::MVoucher_loadDRMModule, gt::ReturnKind::Void);
// MVoucher_buildIndex reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08A1B848u, gt::game::MVoucher_buildIndex, gt::ReturnKind::Void);
// require_script_in_object reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08A7C194u, gt::game::require_script_in_object, gt::ReturnKind::Word);
// Class_08CD6018_initialize_pool_and_thread reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08ABA868u, gt::game::Class_08CD6018_initialize_pool_and_thread, gt::ReturnKind::Void);
// start_element_threads_once reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08ACEB40u, gt::game::start_element_threads_once, gt::ReturnKind::Void);
// create_singleton_thread_once reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08B2E98Cu, gt::game::create_singleton_thread_once, gt::ReturnKind::Void);
// create_global_thread_once reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08B2F060u, gt::game::create_global_thread_once, gt::ReturnKind::Void);
// start_controller_sampling_thread reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08B33218u, gt::game::start_controller_sampling_thread, gt::ReturnKind::Void);  // batch 104: still not comparable (its cases reach sceKernelStartThread: kernel isolation, start would preempt)

// --- batch 62 ---

namespace gt::game {

} // namespace gt::game

// func_08ACE760 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08ACE760u, gt::game::func_08ACE760, gt::ReturnKind::Void);
// func_08B2E224 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08B2E224u, gt::game::func_08B2E224, gt::ReturnKind::Void);
// call_helper_then_virtual_3c reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08B102D0u, gt::game::call_helper_then_virtual_3c, gt::ReturnKind::Void);
// broadcast_to_all_lists reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08ABB298u, gt::game::broadcast_to_all_lists, gt::ReturnKind::Void);
// create_thread_record_once reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08B19F10u, gt::game::create_thread_record_once, gt::ReturnKind::Void);
// read_member_sized_data reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08AC0584u, gt::game::read_member_sized_data, gt::ReturnKind::Word);

// --- batch 63 ---

namespace gt::game {

} // namespace gt::game

// --- batch 64 ---
// (Also re-registers 49 earlier functions the import record/replay harness can now compare.)

namespace gt::game {

} // namespace gt::game

// create_tagged_thread_record reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08B1B92Cu, gt::game::create_tagged_thread_record, gt::ReturnKind::Word);  // batch 104: compared 5 times in one run but 0 in the next ones (kernel isolation, start would preempt in 30 of 35 cases): not stable enough to pin
// register_umd_callback_once reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08B33688u, gt::game::register_umd_callback_once, gt::ReturnKind::Void);  // batch 104: still not comparable (LwMutex contention in all 5 cases)
// register_power_callback_once reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08B2DD2Cu, gt::game::register_power_callback_once, gt::ReturnKind::Void);
// create_global_threads reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08B17924u, gt::game::create_global_threads, gt::ReturnKind::Void);
// install_exit_callback reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08AD0900u, gt::game::install_exit_callback, gt::ReturnKind::Void);
// create_and_start_thread_2 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08B09448u, gt::game::create_and_start_thread_2, gt::ReturnKind::Word);

// --- batch 65 ---

namespace gt::game {

} // namespace gt::game

// create_and_attach_block reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08A12E38u, gt::game::create_and_attach_block, gt::ReturnKind::Void);
// call_object_and_resume reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08A641F4u, gt::game::call_object_and_resume, gt::ReturnKind::Void);

// Batch 158: more members of the 0x08AA20F4 family (tools.family_rows), verified by synthetic cases.
namespace gt::game {
} // namespace gt::game

// Batch 158: more members of the init_once family (tools.family_rows), verified by synthetic cases.
namespace gt::game {
} // namespace gt::game

// Batch 160: more members of the 0x08A64624 family (tools.family_rows), verified by synthetic cases.
namespace gt::game {
} // namespace gt::game
// GT_DECOMP(0x08A66C60u, gt::game::construct_class_08cd2e08, gt::ReturnKind::Word);  // no comparable synthetic case yet

// Batch 160: more members of the 0x089D80D8 family (tools.family_rows), verified by synthetic cases.
namespace gt::game {
} // namespace gt::game
// GT_DECOMP(0x089D9850u, gt::game::mInterpolator_load_operation_type_name, gt::ReturnKind::Void);  // no comparable synthetic case yet
