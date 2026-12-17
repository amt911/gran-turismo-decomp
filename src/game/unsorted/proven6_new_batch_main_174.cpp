// Main-session batch 174: 30 short functions written by hand from `tools.disasm` as structured C (draft, not yet
// verified by the differential gate). Every one of them is one of two shapes:
//   * 28 singleton-under-guard accessors (0x089A53B0 .. 0x08A3F7AC): the same 0x20-byte prologue (s0 and ra saved, a
//     guard holder at sp). A maker fills the guard; the object is the holder's word; a null object reports through
//     0x08A5BB7C (an empty `jr $ra` in this build) with a message constant and the action still runs on it; then
//     0x08A5B9EC releases the holder. v0 is the release's result.
//   * 2 destructors (0x08A357FC, 0x08A8123C): a 0x10-byte frame, the vtable word stored at +0, three member holders
//     released (plus one member pair released for 0x08A8123C), then a tail call to 0x08A780B0 with the object.
// Each body keeps its own `GuestFrame` (the size the original's prologue allocates, checked by tools.frame_audit).
// tools.sp_loads lists the 28 accessors' `lw $s0, 0x0($sp)`: that is the guard's word, modelled in held_object_action
// as `word(rt, frame.at(0u))`; the destructors' `lw s0, 0x0(sp)` is the saved-s0 restore.
// tools.arg_reads sees none of these calls (they go through the local `call()`), so the callee heads were read by
// hand: each maker reads a0 (the guard) and a1 (the native's self, which goes through untouched); every action, the
// null report and both releases read only a0; 0x08C28648 takes a0 and the a1 this body passes.
// The func_ names stay: where config/symbol_addrs.txt records which Adhoc native registers the address, the comment
// above the body names it and cites that registration (evidence, not a guess); the address takes the name only when
// a subsystem owns it.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_174_p6 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// A guest call; afterwards v0 holds its result, as it does after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// s0 is callee-saved: the original keeps the object in it across the calls and restores the caller's value at the
// end (lw s0, 0x10(sp) in the accessors, 0x0(sp) in the destructors), so the visible exit state has the entry s0 back.
struct SavedS0 {
    AllegrexContext &ctx;
    u32 value;
    explicit SavedS0(AllegrexContext &c) : ctx(c), value(c.gpr[16]) {}
    ~SavedS0() { ctx.gpr[16] = value; }
};

// The null report every accessor calls: 0x08A5BB7C is `jr $ra; nop` in this build (the message is ignored).
inline constexpr u32 kReportNull = 0x08A5BB7Cu;
// The holder release: 0x08A5B9EC releases word(holder) through 0x08A5B970, or does nothing for a null holder;
// v0 = the release's result (the holder's word when null).
inline constexpr u32 kReleaseHolder = 0x08A5B9ECu;

// The guard accessor: maker(guard) fills the holder at frame.at(0) (a1, the native's self, goes in as it came); the
// object is the holder's word; a null one reports and the action still runs on it; then the holder is released.
// v0 = the release's result, the last call's.
void held_object_action(Runtime &rt, AllegrexContext &ctx, GuestFrame &frame, u32 maker, u32 message, u32 action,
                        u32 action_offset) {
    SavedS0 saved(ctx);
    const u32 holder = frame.at(0u);
    call(rt, ctx, maker, {holder});
    const u32 object = word(rt, holder);
    ctx.gpr[16] = object;
    if (object == 0u) call(rt, ctx, kReportNull, {message});
    call(rt, ctx, action, {object + action_offset});
    call(rt, ctx, kReleaseHolder, {holder});
}

// --- 0x089A53B0: MRootWindow::setPreloadAfterRealized (adhoc native, registrar 0x383108) ---
// --- 0x089BF92C: MMovieFace::clearKey (adhoc native, registrar 0x383108) ---
// --- 0x089C11D0: MMovieFace::unload (adhoc native, registrar 0x383108) ---
// --- 0x089C2278: MMoveActor::resetGeometry (adhoc native, registrar 0x383108) ---
// --- 0x089C22C4: MMoveActor::doFlip (adhoc native, registrar 0x383108) ---
// --- 0x089C5CB8: MManager::finishProject (adhoc native, registrar 0x383108) ---
void func_089C5CB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); held_object_action(rt, ctx, frame, 0x089C5850u, 0x08CA63A0u, 0x089C4FDCu, 0u); }
// --- 0x08A146EC: MMenuGameObjectManager::finalize (adhoc native, registrar 0x383108) ---
// --- 0x08A14FF0: MMenuGameObjectManager::initialize (adhoc native, registrar 0x383108) ---
void func_08A14FF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); held_object_action(rt, ctx, frame, 0x08A14610u, 0x08CA9A6Cu, 0x08A14D94u, 0u); }
// --- 0x08A20D48: MStreamPlayer::unload (adhoc native, registrar 0x383108) ---
// --- 0x08A23D78: MEngineSound::stop (adhoc native, registrar 0x383108) ---
// --- 0x08A23DC4: MEngineSound::play (adhoc native, registrar 0x383108) ---
void func_08A23DC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); held_object_action(rt, ctx, frame, 0x08A23C8Cu, 0x08CAACE0u, 0x08A23BA0u, 0u); }
// --- 0x08A34404: MThread::join (adhoc native, registrar 0x383108) ---
void func_08A34404(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); held_object_action(rt, ctx, frame, 0x08A343C4u, 0x08CACE80u, 0x08A3412Cu, 0u); }
// --- 0x08A34450: MThread::start (adhoc native, registrar 0x383108) ---
// --- 0x08A355FC: MSound::unload (adhoc native, registrar 0x383108) ---
// --- 0x08A35694: MSound::stopStream (adhoc native, registrar 0x383108) ---
// --- 0x08A39230: MProgress::warp (adhoc native, registrar 0x383108) ---
void func_08A39230(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); held_object_action(rt, ctx, frame, 0x08A391F0u, 0x08CAD378u, 0x08A38BD4u, 0u); }
// --- 0x08A3927C: MProgress::complete (adhoc native, registrar 0x383108) ---
// --- 0x08A3ABF4: MMusic::unload (adhoc native, registrar 0x383108) ---
void func_08A3ABF4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); held_object_action(rt, ctx, frame, 0x08A3A9D0u, 0x08CAD544u, 0x08A3A6FCu, 0u); }
// The MMonitor family (0x08A3CDB8 .. 0x08A3D018): the action is one of the monitor's thread helpers at 0x08B3xxxx and
// gets the member at object + 0x14, not the object itself.
// --- 0x08A3CDB8: MMonitor::puls2 (adhoc native, registrar 0x383108) ---
// --- 0x08A3CE04: MMonitor::wait2 (adhoc native, registrar 0x383108) ---
void func_08A3CE04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); held_object_action(rt, ctx, frame, 0x08A3CD78u, 0x08CAD754u, 0x08B28C44u, 0x14u); }
// --- 0x08A3CE50: MMonitor::clear2 (adhoc native, registrar 0x383108) ---
// --- 0x08A3CE9C: MMonitor::pulsAll (adhoc native, registrar 0x383108) ---
// --- 0x08A3CEE8: MMonitor::puls (adhoc native, registrar 0x383108) ---
void func_08A3CEE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); held_object_action(rt, ctx, frame, 0x08A3CD78u, 0x08CAD754u, 0x08B34C1Cu, 0x14u); }
// --- 0x08A3CF34: MMonitor::wait (adhoc native, registrar 0x383108) ---
// --- 0x08A3CF80: MMonitor::unlock (adhoc native, registrar 0x383108) ---
// --- 0x08A3CFCC: MMonitor::trylock (adhoc native, registrar 0x383108) ---
// --- 0x08A3D018: MMonitor::lock (adhoc native, registrar 0x383108) ---
void func_08A3D018(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); held_object_action(rt, ctx, frame, 0x08A3CD78u, 0x08CAD754u, 0x08B34888u, 0x14u); }
// --- 0x08A3F7AC: MGamePort::update (adhoc native, registrar 0x383108) ---

// 0x08A357FC (a0 = object): a destructor in two vtable runs — vtable 0x08CCE588 stored at +0 (the first jal's delay
// slot), the base destructor 0x08A35114, the three holder members at +0x1C, +0x18, +0x14 released in that order
// (0x08A5B9EC), then a tail call to 0x08A780B0 with the object. Identical body to 0x08A35848.

// 0x08A8123C (a0 = object): a destructor — vtable 0x08CB8798 at +0, the members at +0x30 and +0x2C released
// (0x08A5B9EC), then 0x08C28648(self + 0x14, word(self + 0x1C)); the word is loaded in the call's delay slot, before
// it, from a0 = self + 0x14 (a0 + 8). Ends in a tail call to 0x08A780B0 with the object.

} // namespace
} // namespace new_batch_main_174_p6
} // namespace gt::game

#define MAIN174(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_174_p6::name, gt::ReturnKind::kind)
MAIN174(0x089C5CB8u, func_089C5CB8, Word);
MAIN174(0x08A14FF0u, func_08A14FF0, Word);
MAIN174(0x08A23DC4u, func_08A23DC4, Word);
MAIN174(0x08A34404u, func_08A34404, Word);
MAIN174(0x08A39230u, func_08A39230, Word);
MAIN174(0x08A3ABF4u, func_08A3ABF4, Word);
MAIN174(0x08A3CE04u, func_08A3CE04, Word);
MAIN174(0x08A3CEE8u, func_08A3CEE8, Word);
MAIN174(0x08A3D018u, func_08A3D018, Word);
