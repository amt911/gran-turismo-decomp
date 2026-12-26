// Small leaf functions the race path calls hundreds of thousands of times, picked with a call probe
// (GT_PROBE_SYMBOLS over every undone function). Their classes and subsystems aren't known yet, so
// they keep their addresses as names; each comment says what the code does. Written from the asm.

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

constexpr std::uint32_t kBigRecords = 0x08CE6E10u;      // 0xB60-byte records
std::uint32_t slot(psprecomp::Runtime &rt, std::uint32_t self, std::uint32_t i) {
    return word(rt, self + 0xC0u) + i * 0x2F8u;
}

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

constexpr std::uint32_t kNotifyDisabled = 0x08CFFB70u;   // a global flag byte: notifications off
} // namespace

// func_08ABF9B4 / ..990 / ..96C / ..948 / ..924(list): unless notifications are off (0x08CFFB70),
// runs the list with one of five callbacks (through func_08ABFF20 or func_08ABFFA0).
void notify(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t walk, std::uint32_t callback) {
    if (rt.memory().load8(kNotifyDisabled) != 0u) return;
    tail_call(ctx, walk, {ctx.gpr[4], callback});
}
} // namespace gt::game

// Never reached on the three routes: written, registered once one does.
// func_08AD96A0 was not compared in the isolated runs (never called on the pad routes, or it blocks), so the gate can't check it.
// GT_DECOMP(0x08AD96A0u, gt::game::func_08AD96A0, gt::ReturnKind::Void);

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
// func_08B2E2B8 was not compared in the isolated runs (never called on the pad routes, or it blocks), so the gate can't check it.
// GT_DECOMP(0x08B2E2B8u, gt::game::func_08B2E2B8, gt::ReturnKind::Word);
// Not registered: every case calls a kernel import the isolated diff run cannot replay ("not
// comparable 22/22" on the race route), so the gate can't check it.
// func_08AEB930 was not compared in the isolated runs (never called on the pad routes, or it blocks), so the gate can't check it.
// GT_DECOMP(0x08AEB930u, gt::game::func_08AEB930, gt::ReturnKind::Word);
// Not registered: every case calls a kernel import the isolated diff run cannot replay ("not
// comparable 22/22" on the race route), so the gate can't check it.
// func_08AEB908 was not compared in the isolated runs (never called on the pad routes, or it blocks), so the gate can't check it.
// GT_DECOMP(0x08AEB908u, gt::game::func_08AEB908, gt::ReturnKind::Word);

// --- batch 21 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// --- batch 22 ---

namespace gt::game {
namespace {

constexpr std::uint32_t kContext9138 = 0x08D69138u; // the object func_08B2EFDC passes first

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
// func_08B28CD4 / func_08B28D04(this): func_08B28C04 / func_08B28BE8 between func_08B34880 and
// func_08B34B1C (the other lock pair of func_08B28C74).
void func_08B28CD4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { bracketed_by(rt, ctx, 0x08B34880u, 0x08B28C04u, 0x08B34B1Cu); }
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
// func_08B28CD4 was not compared in the isolated runs (never called on the pad routes, or it blocks), so the gate can't check it.
// GT_DECOMP(0x08B28CD4u, gt::game::func_08B28CD4, gt::ReturnKind::Word);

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
// func_08A4D2D4 was not compared in the isolated runs (never called on the pad routes, or it blocks), so the gate can't check it.
// GT_DECOMP(0x08A4D2D4u, gt::game::func_08A4D2D4, gt::ReturnKind::Word);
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

// func_089FB918 is reached only from inside its generated unit (the harness saw no call), so the gate
// can't check it.
// func_089B45EC reaches kernel imports the isolated run can't replay (not comparable in all 12 cases), so
// the gate can't check it.
// func_089B45EC was not compared in the isolated runs (never called on the pad routes, or it blocks), so the gate can't check it.
// GT_DECOMP(0x089B45ECu, gt::game::func_089B45EC, gt::ReturnKind::Word);

// --- batch 34 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// func_08ABC9D0 reaches kernel imports through its virtual (not comparable in all 10 cases), so the gate can't check it.
// GT_DECOMP(0x08ABC9D0u, gt::game::func_08ABC9D0, gt::ReturnKind::Word);

// --- batch 35 ---

namespace gt::game {
namespace {

constexpr std::uint32_t kReleaseLocal = 0x08A5B9ECu;     // destroys a temporary (as with_temporary)
constexpr std::uint32_t kAssignValue = 0x08A76ABCu;      // (this, &temporary): assigns a built value
// `this = value built by build(&local, args...)`: built, assigned (kAssignValue), released; returns this.
void assign_built(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t build,
                  std::initializer_list<std::uint32_t> args, std::initializer_list<float> floats = {}) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    psprecomp::AllegrexContext call = ctx;
    unsigned reg = 5u;
    for (const std::uint32_t value : args) call.gpr[reg++] = value;
    (void)call_guest(rt, call, build, {frame.at(0u)}, floats);
    (void)call_guest(rt, ctx, kAssignValue, {self, frame.at(0u)});
    (void)call_guest(rt, ctx, kReleaseLocal, {frame.at(0u)});
    ctx.gpr[2] = self;
}

} // namespace

// func_08B17308(this): when the flag at +0x19DD is set: clears +0x19EC / +0x19F0, func_08B28C74(this +
// 0x1984), func_08B28C44(this + 0x1900), and clears the flag.
void func_08B17308(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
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

// func_08B17308 reaches kernel imports the isolated run can't replay (not comparable in all 28 cases),
// so the gate can't check it.
// GT_DECOMP(0x08B17308u, gt::game::func_08B17308, gt::ReturnKind::Void);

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

// func_08B177E4(this, keep): func_08B28C44(this + 0x1958); unless keep or +0x19F8 is non-negative:
// func_08B28C74(this + 0x19B0), the byte +0x15 of +0x19E0 set, func_08B7B34C(this + 0x1878, 2).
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
// func_08B0C6B8 reaches kernel imports the isolated run can't replay (not comparable in all 36 cases),
// so the gate can't check it.
// GT_DECOMP(0x08B0C6B8u, gt::game::func_08B0C6B8, gt::ReturnKind::Word);

// --- batch 39 ---

namespace gt::game {
namespace {

} // namespace

// func_08B0C650(a, b) -> the virtual +0x84 (r, a, b, 1) of r = func_08B0C43C(a, b), -1 without one.
void func_08B0C650(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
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

// func_08B0C650 reaches kernel imports the isolated run can't replay (not comparable in all 42 cases),
// so the gate can't check it.
// GT_DECOMP(0x08B0C650u, gt::game::func_08B0C650, gt::ReturnKind::Word);
// func_08B180F4 reaches kernel imports the isolated run can't replay (not comparable in all 33 cases),
// so the gate can't check it.
// GT_DECOMP(0x08B180F4u, gt::game::func_08B180F4, gt::ReturnKind::Word);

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

// func_08A5BB7C(message) when `object` is null (the original's null-object assert).
void null_check(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object, std::uint32_t message) {
    if (object == 0u) (void)call_guest(rt, ctx, 0x08A5BB7Cu, {message});
}

} // namespace

} // namespace gt::game

// func_08AF4F90 reaches kernel imports the isolated run can't replay (not comparable in all 58 cases),
// so the gate can't check it.
// func_08B10D34 reaches kernel imports the isolated run can't replay (not comparable in all 26 cases),
// so the gate can't check it.
// GT_DECOMP(0x08B10D34u, gt::game::func_08B10D34, gt::ReturnKind::Void);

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

// func_08B10204 reaches kernel imports the isolated run can't replay (not comparable in all 24 cases),
// so the gate can't check it.
// GT_DECOMP(0x08B10204u, gt::game::func_08B10204, gt::ReturnKind::Word);
// func_08B0EC60 reaches kernel imports the isolated run can't replay (not comparable in all 21 cases),
// so the gate can't check it.
// GT_DECOMP(0x08B0EC60u, gt::game::func_08B0EC60, gt::ReturnKind::Word);

// --- batch 46 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// func_08AEC61C reaches kernel imports the isolated run can't replay (not comparable in all 55 cases),
// so the gate can't check it.
// GT_DECOMP(0x08AEC61Cu, gt::game::func_08AEC61C, gt::ReturnKind::Word);

// --- batch 47 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// func_08AC03E0 reaches kernel imports the isolated run can't replay (not comparable in all 14 cases),
// so the gate can't check it.
// GT_DECOMP(0x08AC03E0u, gt::game::func_08AC03E0, gt::ReturnKind::Word);

// --- batch 48 ---

namespace gt::game {
namespace {

} // namespace

// func_08A56CD8(this, holder, x): this's method +0x88 of the held object's virtual +0x4C when the +0x14 object's
// virtual +0x160 holds; else this's virtual +0xA0(holder, x) when its virtual +0x164 does.
void func_08A56CD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t holder = ctx.gpr[5], x = ctx.gpr[6];
    std::uint32_t target, first;
    {
        GuestFrame frame(ctx, 0x20u);
        std::uint32_t object = word(rt, self + 20u);
        const HeldValues held(ctx, {object, self, holder, x});
        null_check(rt, ctx, object, 0x08CAF798u);
        if (gt::game::hot::call_indirect(rt, ctx, word(rt, word(rt, object) + 0x160u), {object}) != 0u) {
            const std::uint32_t source = word(rt, holder);
            target = word(rt, word(rt, self) + 136u);
            ctx.gpr[16] = source;
            ctx.gpr[18] = target;
            null_check(rt, ctx, source, 0x08CAF778u);
            first = gt::game::hot::call_indirect(rt, ctx, word(rt, word(rt, source) + 0x4Cu), {source});
        } else {
            object = word(rt, self + 20u);
            ctx.gpr[16] = object;
            null_check(rt, ctx, object, 0x08CAF798u);
            ctx.gpr[2] = gt::game::hot::call_indirect(rt, ctx, word(rt, word(rt, object) + 0x164u), {object});
            if (ctx.gpr[2] == 0u) return;
            target = word(rt, word(rt, self) + 160u);
            first = holder;
        }
    }
    tail_call(ctx, target, {self, first, x});
}

} // namespace gt::game

GT_DECOMP(0x08A56CD8u, gt::game::func_08A56CD8, gt::ReturnKind::Void);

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
// func_08B0C71C reaches kernel imports the isolated run can't replay (not comparable in all 30 cases),
// so the gate can't check it.
// GT_DECOMP(0x08B0C71Cu, gt::game::func_08B0C71C, gt::ReturnKind::Word);
// func_08B10170 reaches kernel imports the isolated run can't replay (not comparable in all 13 cases),
// so the gate can't check it.
// GT_DECOMP(0x08B10170u, gt::game::func_08B10170, gt::ReturnKind::Word);
// func_08AC0290 reaches kernel imports the isolated run can't replay (not comparable in all 11 cases),
// so the gate can't check it.
// GT_DECOMP(0x08AC0290u, gt::game::func_08AC0290, gt::ReturnKind::Word);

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

// func_08B100D0 reaches kernel imports the isolated run can't replay (not comparable in all 25 cases),
// so the gate can't check it.
// GT_DECOMP(0x08B100D0u, gt::game::func_08B100D0, gt::ReturnKind::Word);
// func_089C5BB8 reaches kernel imports the isolated run can't replay (not comparable in all 12 cases),
// so the gate can't check it.
// GT_DECOMP(0x089C5BB8u, gt::game::func_089C5BB8, gt::ReturnKind::Void);

// --- batch 53 ---

namespace gt::game {
namespace {

// The script setting of func_0884DF90 and its siblings: the target `make` gives (`convert` of it); with
// n > 0 `set`(target, the held object's virtual +0x3C, as a bool when `as_bool`), else out = func_08A85B1C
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
// func_08B2EE2C reaches kernel imports the isolated run can't replay (not comparable in all 12 cases),
// so the gate can't check it.
// GT_DECOMP(0x08B2EE2Cu, gt::game::func_08B2EE2C, gt::ReturnKind::Void);
// func_08AEFC14 reaches kernel imports the isolated run can't replay (not comparable in all 12 cases),
// so the gate can't check it.
// func_089B17B8 reaches kernel imports the isolated run can't replay (not comparable in all 12 cases),
// so the gate can't check it.
// GT_DECOMP(0x089B17B8u, gt::game::func_089B17B8, gt::ReturnKind::Void);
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

// func_08AEFC74 reaches kernel imports the isolated run can't replay (not comparable in all 8 cases),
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

// func_08927440 is never called on the pad routes (compared 0, calls 0), so the gate can\'t check it.
// func_088D09E8 is never called on the pad routes (compared 0, calls 0), so the gate can\'t check it.
// GT_DECOMP(0x088D09E8u, gt::game::func_088D09E8, gt::ReturnKind::Word);
// func_088D0674 is never called on the pad routes (compared 0, calls 0), so the gate can\'t check it.
// GT_DECOMP(0x088D0674u, gt::game::func_088D0674, gt::ReturnKind::Void);
// func_08B2ECAC reaches calls the isolated run can\'t replay (not comparable in all its cases),
// so the gate can\'t check it.
// GT_DECOMP(0x08B2ECACu, gt::game::func_08B2ECAC, gt::ReturnKind::Word);
// func_08ACE9DC reaches calls the isolated run can\'t replay (not comparable in all its cases),
// so the gate can\'t check it.
// GT_DECOMP(0x08ACE9DCu, gt::game::func_08ACE9DC, gt::ReturnKind::Void);
// func_08ACB500 reaches calls the isolated run can\'t replay (not comparable in all its cases),
// so the gate can\'t check it.
// GT_DECOMP(0x08ACB500u, gt::game::func_08ACB500, gt::ReturnKind::Void);
// func_08AC0194 reaches calls the isolated run can\'t replay (not comparable in all its cases),
// so the gate can\'t check it.
// GT_DECOMP(0x08AC0194u, gt::game::func_08AC0194, gt::ReturnKind::Void);
// func_08ABBAE0 reaches calls the isolated run can\'t replay (not comparable in all its cases),
// so the gate can\'t check it.
// GT_DECOMP(0x08ABBAE0u, gt::game::func_08ABBAE0, gt::ReturnKind::Word);
// func_08B2E250 reaches calls the isolated run can\'t replay (not comparable in all its cases),
// so the gate can\'t check it.
// GT_DECOMP(0x08B2E250u, gt::game::func_08B2E250, gt::ReturnKind::Void);

// --- batch 57 ---

namespace gt::game {
namespace {

} // namespace

// func_08A14FF0(): a holder made by func_08A14610 (func_08A5BB7C(message) when its object is null), func_08A14D94(object),
// the holder released (func_08A5B9EC).
void func_08A14FF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    (void)call_guest(rt, ctx, 0x08A14610u, {frame.at(0u)});
    const std::uint32_t object = word(rt, frame.at(0u));
    if (object == 0u) (void)call_guest(rt, ctx, 0x08A5BB7Cu, {0x08CA9A6Cu});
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
// func_08AD08A4 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08AD08A4u, gt::game::func_08AD08A4, gt::ReturnKind::Void);
// func_08ACEFD4 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08ACEFD4u, gt::game::func_08ACEFD4, gt::ReturnKind::Void);  // batch 104: still not comparable (its cases reach sceGeListEnQueue)
// func_08ACAFDC reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08ACAFDCu, gt::game::func_08ACAFDC, gt::ReturnKind::Void);
// func_08ACAFCC reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08ACAFCCu, gt::game::func_08ACAFCC, gt::ReturnKind::Void);
// func_08AC4398 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08AC4398u, gt::game::func_08AC4398, gt::ReturnKind::Void);
// func_08AC3308 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08AC3308u, gt::game::func_08AC3308, gt::ReturnKind::Word);
// func_08AC0388 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08AC0388u, gt::game::func_08AC0388, gt::ReturnKind::Void);
// func_08ABCC1C reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08ABCC1Cu, gt::game::func_08ABCC1C, gt::ReturnKind::Void);
// func_08A5176C reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08A5176Cu, gt::game::func_08A5176C, gt::ReturnKind::Void);
// func_08A14FF0 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08A14FF0u, gt::game::func_08A14FF0, gt::ReturnKind::Void);

// --- batch 58 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// func_089B8C18 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x089B8C18u, gt::game::func_089B8C18, gt::ReturnKind::Void);
// func_089378D4 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x089378D4u, gt::game::func_089378D4, gt::ReturnKind::Void);
// func_0892C8B8 is a tail call (v0 is the callee's) that no route calls on its own: compared 0 in every fast run, so its sabotage
// was not detected and it can't be verified; it runs as the recompiled original.
// GT_DECOMP(0x0892C8B8u, gt::game::func_0892C8B8, gt::ReturnKind::Word);
// func_089272EC is never called on the pad routes (compared 0, calls 0), so the gate can't check it.
// GT_DECOMP(0x089272ECu, gt::game::func_089272EC, gt::ReturnKind::Void);
// func_0891FEF0 is never called on the pad routes (compared 0, calls 0), so the gate can't check it.
// GT_DECOMP(0x0891FEF0u, gt::game::func_0891FEF0, gt::ReturnKind::Void);
// func_0891C840 is never called on the pad routes (compared 0, calls 0), so the gate can't check it.
// GT_DECOMP(0x0891C840u, gt::game::func_0891C840, gt::ReturnKind::Void);
// func_0891C724 is never called on the pad routes (compared 0, calls 0), so the gate can't check it.
// GT_DECOMP(0x0891C724u, gt::game::func_0891C724, gt::ReturnKind::Void);
// func_0891A508 is never called on the pad routes (compared 0, calls 0), so the gate can't check it.
// GT_DECOMP(0x0891A508u, gt::game::func_0891A508, gt::ReturnKind::Void);
// func_08917918 is never called on the pad routes (compared 0, calls 0), so the gate can't check it.
// GT_DECOMP(0x08917918u, gt::game::func_08917918, gt::ReturnKind::Word);

// --- batch 59 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// func_088E43C0 is never called on the pad routes (compared 0, calls 0), so the gate can't check it.
// GT_DECOMP(0x088E43C0u, gt::game::func_088E43C0, gt::ReturnKind::Void);
// func_0885E710 is never called on the pad routes (compared 0, calls 0), so the gate can't check it.
// GT_DECOMP(0x0885E710u, gt::game::func_0885E710, gt::ReturnKind::Word);
// func_0885EF5C is never called on the pad routes (compared 0, calls 0), so the gate can't check it.
// GT_DECOMP(0x0885EF5Cu, gt::game::func_0885EF5C, gt::ReturnKind::Word);
// func_08809608 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08809608u, gt::game::func_08809608, gt::ReturnKind::Void);

// --- batch 60 ---

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// func_08A563E8 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08A563E8u, gt::game::func_08A563E8, gt::ReturnKind::Word);
// func_088152F8 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x088152F8u, gt::game::func_088152F8, gt::ReturnKind::Void);
// func_0885D010 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x0885D010u, gt::game::func_0885D010, gt::ReturnKind::Word);
// func_0892EE54 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x0892EE54u, gt::game::func_0892EE54, gt::ReturnKind::Void);
// func_08A1D6B8 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08A1D6B8u, gt::game::func_08A1D6B8, gt::ReturnKind::Void);
// func_089BFB70 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x089BFB70u, gt::game::func_089BFB70, gt::ReturnKind::Void);
// func_089C5680 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x089C5680u, gt::game::func_089C5680, gt::ReturnKind::Word);
// func_08A79420 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08A79420u, gt::game::func_08A79420, gt::ReturnKind::Void);

// --- batch 61 ---

namespace gt::game {

} // namespace gt::game

namespace gt::game {
namespace {

} // namespace

} // namespace gt::game

// func_08A1B720 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08A1B720u, gt::game::func_08A1B720, gt::ReturnKind::Void);
// func_08A1B848 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08A1B848u, gt::game::func_08A1B848, gt::ReturnKind::Void);
// func_08A7C194 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08A7C194u, gt::game::func_08A7C194, gt::ReturnKind::Word);
// func_08ABA868 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08ABA868u, gt::game::func_08ABA868, gt::ReturnKind::Void);
// func_08ACEB40 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08ACEB40u, gt::game::func_08ACEB40, gt::ReturnKind::Void);
// func_08B2E98C reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08B2E98Cu, gt::game::func_08B2E98C, gt::ReturnKind::Void);
// func_08B2F060 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08B2F060u, gt::game::func_08B2F060, gt::ReturnKind::Void);
// func_08B33218 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08B33218u, gt::game::func_08B33218, gt::ReturnKind::Void);  // batch 104: still not comparable (its cases reach sceKernelStartThread: kernel isolation, start would preempt)

// --- batch 62 ---

namespace gt::game {

} // namespace gt::game

// func_08ACE760 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08ACE760u, gt::game::func_08ACE760, gt::ReturnKind::Void);
// func_08B2E224 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08B2E224u, gt::game::func_08B2E224, gt::ReturnKind::Void);
// func_08B102D0 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08B102D0u, gt::game::func_08B102D0, gt::ReturnKind::Void);
// func_08ABB298 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08ABB298u, gt::game::func_08ABB298, gt::ReturnKind::Void);
// func_08B19F10 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08B19F10u, gt::game::func_08B19F10, gt::ReturnKind::Void);
// func_08AC0584 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08AC0584u, gt::game::func_08AC0584, gt::ReturnKind::Word);

// --- batch 63 ---

namespace gt::game {

} // namespace gt::game

// --- batch 64 ---
// (Also re-registers 49 earlier functions the import record/replay harness can now compare.)

namespace gt::game {

} // namespace gt::game

// func_08B1B92C reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08B1B92Cu, gt::game::func_08B1B92C, gt::ReturnKind::Word);  // batch 104: compared 5 times in one run but 0 in the next ones (kernel isolation, start would preempt in 30 of 35 cases): not stable enough to pin
// func_08B33688 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08B33688u, gt::game::func_08B33688, gt::ReturnKind::Void);  // batch 104: still not comparable (LwMutex contention in all 5 cases)
// func_08B2DD2C reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08B2DD2Cu, gt::game::func_08B2DD2C, gt::ReturnKind::Void);
// func_08B17924 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08B17924u, gt::game::func_08B17924, gt::ReturnKind::Void);
// func_08AD0900 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08AD0900u, gt::game::func_08AD0900, gt::ReturnKind::Void);
// func_08B09448 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08B09448u, gt::game::func_08B09448, gt::ReturnKind::Word);

// --- batch 65 ---

namespace gt::game {

} // namespace gt::game

// func_08A12E38 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08A12E38u, gt::game::func_08A12E38, gt::ReturnKind::Void);
// func_08A641F4 reaches calls the isolated run can't replay (not comparable in all its cases),
// so the gate can't check it.
// GT_DECOMP(0x08A641F4u, gt::game::func_08A641F4, gt::ReturnKind::Void);

// Batch 158: more members of the 0x08AA20F4 family (tools.family_rows), verified by synthetic cases.
namespace gt::game {
} // namespace gt::game

// Batch 158: more members of the init_once family (tools.family_rows), verified by synthetic cases.
namespace gt::game {
} // namespace gt::game

// Batch 160: more members of the 0x08A64624 family (tools.family_rows), verified by synthetic cases.
namespace gt::game {
} // namespace gt::game
// GT_DECOMP(0x08A66C60u, gt::game::func_08A66C60, gt::ReturnKind::Word);  // no comparable synthetic case yet

// Batch 160: more members of the 0x089D80D8 family (tools.family_rows), verified by synthetic cases.
namespace gt::game {
} // namespace gt::game
// GT_DECOMP(0x089D9850u, gt::game::func_089D9850, gt::ReturnKind::Void);  // no comparable synthetic case yet
