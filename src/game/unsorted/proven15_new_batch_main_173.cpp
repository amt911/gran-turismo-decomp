// Main-session batch 173: functions an earlier draft left unverified because the synthetic generator had no useful
// inputs for them (hot_leaves 0x08AD0900 / 0x08ACB500, hot_batch_135 / 148 / 153, hot_batch_108, new_batch_main_4_p15 and
// the 0x08B843xx/0x08B32950 shapes). Structured C from `tools.disasm`. These are two- and three-line wrappers plus a
// handful of constructors/setters:
//   * constructors that store a vtable, call two member constructors and store the final vtable;
//   * a VFPU record copy (four lv.q / eight svl-svr.q);
//   * loop destructors, `this`-reassign setters and checked forwarders whose a0 holds `this` and whose +4 word is the
//     real object (a null one trips the empty assert at 0x08CB30B0);
//   * a graphics-state reset, two container-view builders and two table-driven getters.
// No names: none has evidence. DRAFT ONLY: the differential gate has not run yet.
// Input shapes for the synthetic generator: /tmp/claude-1000/shapes_main173.txt.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/vfpu.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_173_p15 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// ---- 0x08AD0900: 0x08B1A8BC(0x08AD093C); 0x08B2ECAC(0x08CB4A18, 0x08AD08D8, 0); tail 0x08C7A8C0(that). ----
void func_08AD0900(Runtime &rt, AllegrexContext &ctx) {
    u32 handle;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B1A8BCu, {0x08AD093Cu});
        handle = call(rt, ctx, 0x08B2ECACu, {0x08CB4A18u, 0x08AD08D8u, 0u});
    }
    tail_call(ctx, 0x08C7A8C0u, {handle});
}

// ---- 0x08B32950: self = a0; *self = 0x08CDA730; 0x08B3252C(self); 0x08B31918(self + 0x18); *self = 0x08CDA7A8;
// v0 = 0x08CDA7A8. ----

// ---- 0x08B567B0: the 0x40-byte record selected by a0->+0xD10 at a0 + 0xD00 is copied to a1 (a column a row at a time,
// svl/svr); v0 = a0 + the index * 4. ----
void func_08B567B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 destination = ctx.gpr[5];
    const u32 index = word(rt, self + 0xD10u);
    const u32 slot = self + index * 4u;
    const u32 source = word(rt, slot + 0xD00u);
    gt::vfpu::load_column(rt, ctx, 0u, 0u, source);
    gt::vfpu::load_column(rt, ctx, 0u, 1u, source + 0x10u);
    gt::vfpu::load_column(rt, ctx, 0u, 2u, source + 0x20u);
    gt::vfpu::load_column(rt, ctx, 0u, 3u, source + 0x30u);
    gt::vfpu::store_quad_left(rt, ctx, 0u, destination + 0xCu);
    gt::vfpu::store_quad_right(rt, ctx, 0u, destination);
    gt::vfpu::store_quad_left(rt, ctx, 1u, destination + 0x1Cu);
    gt::vfpu::store_quad_right(rt, ctx, 1u, destination + 0x10u);
    gt::vfpu::store_quad_left(rt, ctx, 2u, destination + 0x2Cu);
    gt::vfpu::store_quad_right(rt, ctx, 2u, destination + 0x20u);
    gt::vfpu::store_quad_left(rt, ctx, 3u, destination + 0x3Cu);
    gt::vfpu::store_quad_right(rt, ctx, 3u, destination + 0x30u);
    ctx.gpr[2] = slot;
}

// ---- 0x08B8436C: when the global word 0x08D740F8 is 1, v0 = 0x08C7B0B8(0x08D74100, 0x08042100, 1); otherwise
// v0 = 0x08042100. ----

// ---- 0x08B84324: when the global word 0x08D740F8 is 1, v0 = 0x08C7B0C8(0x08D74100, a0, 0x08042100, 1); otherwise
// v0 = 0x08042100. ----

// ---- 0x08B843B0: as 0x08B84324 with 0x08C7B0E8. ----

// The four loop destructors: `destroy` runs on every word from a0 up to (not including) a1; v0 is the last call's.
void destroy_range(Runtime &rt, AllegrexContext &ctx, u32 destroy) {
    GuestFrame frame(ctx, 0x10u);
    const u32 end = ctx.gpr[5];
    for (u32 p = ctx.gpr[4]; p != end; p += 4u) call(rt, ctx, destroy, {p});
}

// The four `this` reassigners: value = getter(this); setter(&local, value) moves it into the local; release it; then the
// local is destroyed. -> v0 is the destructor's result. The local starts at sp + 0.
void name_assign(Runtime &rt, AllegrexContext &ctx, u32 getter, u32 setter) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 value = call(rt, ctx, getter, {self});
    call(rt, ctx, setter, {frame.at(0u), value});
    if (self != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {self, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// The checked forwarders: object = this->+4; a null one is reported through the empty assert at 0x08CB30B0; then the
// original tail-calls `target` with (object, a1) after popping its frame.
void forward_checked(Runtime &rt, AllegrexContext &ctx, u32 target) {
    const u32 object = word(rt, ctx.gpr[4] + 4u);
    const u32 argument = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB30B0u});
    }
    tail_call(ctx, target, {object, argument});
}

// ---- 0x08ACB500: 0x08ACB4F8(this); when this->+4 exists, call its vtable word 0 with (object, *this) and clear both
// words. v0 is the last call's. ----

// ---- 0x08B590D0: resets the graphics library's state — 0x08C7AC48(0), then 0x08C7AC20(word(0x08D6CE00 + 0x34), 0)
// when that word is set, and the word is cleared. v0 is that call's result, or 0. ----

// ---- 0x08C754BC (a2 = container, a3 = count, t0 = limit): object = *container; size = object[-0xC]; when size < count
// the original reports it through 0x08B5AEDC (which does not return), otherwise it tail-calls 0x08C752BC(a0, a1,
// object + count, min(limit, size - count)). ----

// ---- 0x08C762D4 (a3 = container, t0 = count, t1 = limit): as 0x08C754BC with a five-argument tail call to
// 0x08C75FF8. ----

// ---- 0x088B13CC: builds the block {0x08CC3020, 7, a1} on the stack and calls the object's vtable word 0x30 with
// (object, object->+4, block); v0 is that call's. ----

// The singleton accessors: getter(&guard) fills a guard object on the stack; word(guard) is the object; a null one trips
// the empty assert; `action` runs on the object and the guard's destructor releases it. v0 is the destructor's result.
struct SavedS0 {
    AllegrexContext &ctx;
    u32 value;
    explicit SavedS0(AllegrexContext &c) : ctx(c), value(c.gpr[16]) {}
    ~SavedS0() { ctx.gpr[16] = value; }
};
void singleton_action(Runtime &rt, AllegrexContext &ctx, u32 getter, u32 assert_string, u32 action) {
    SavedS0 saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, getter, {frame.at(0u)});
    const u32 object = word(rt, frame.at(0u));
    ctx.gpr[16] = object;
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {assert_string});
    call(rt, ctx, action, {object});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

} // namespace
} // namespace new_batch_main_173_p15
} // namespace gt::game

#define NEWMAIN173(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_173_p15::name, gt::ReturnKind::kind)
NEWMAIN173(0x08AD0900u, func_08AD0900, Word);
NEWMAIN173(0x08B567B0u, func_08B567B0, Word);
