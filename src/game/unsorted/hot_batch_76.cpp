// Hot batch 76: picked by reach, not by shape. The call probe is the one of batches 70-75 (every function of up to 70 instructions not yet decompiled,
// run on the five routes with --decomp off; batches 74 and 75 excluded with --exclude-ref), but instead of taking the families a template already
// covers, the reached functions were ordered by calls and by decompiled callers, and each one was read by hand against the asm (Ghidra / rabbitizer
// output and the generated code were reading aids only). Their classes aren't known yet, so they keep their addresses as names.
//
// Read one by one:
//  - display-list writers over the state at 0x08D6CE00 (write pointer +0x5C, flags +0x6C): render::copy_palettes, render::set_texture_option, set_depth_buffer, render::set_texture
//    and render::set_ambient_from;
//  - float helpers: transform_point2_copy (a pair through transform_point2_by_matrix3), render::set_fog_colour / render::set_mesh_ambient_low (a float handed to the VFPU loader pack_colour_from_floats),
//    compute_sine_and_cosine (compute_sine_2 / compute_cosine_2 of an angle), compute_arccosine (pi/2 minus compute_arcsine), rotate_vector3, Class_08CD72C0_build_look_at_from_fields and its caller
//    Class_08CBFA00_build_view_matrix;
//  - double_to_float and float_to_double (unpack a value through a helper and hand the words, with sticky bits folded into a3 / t0 / t1, to the next one);
//  - pulse_first_waiter (moves a node between two lists between the interrupt-suspend and -resume stubs), concatenate_strings, make_string_locked, lookup_named_value_by_key
//    (virtual calls through a temporary) and get_balance_and_limits (table lookups).
//
// Families (one member read in full by hand, the others compared with it word by word: `tools.family_members` prints no `!!` line; each member's
// constants were decoded from its own relocated words and `--check` re-reads every row of this file against them):
//  - "init handle with an index" (18 instructions, the 16-instruction family of batches 66 / 73 plus a3): 10 functions, all with the initialiser construct_holding_thread_handle;
//  - "pair call D" (19 instructions): the static pair, a2's pair, a worker call; 9 functions;
//  - "relocation loop" (36 instructions): three of its members are called by hot_leaves' relocate_track_block; 9 functions;
//  - "handle wrapper" (21 instructions): a variadic maker returns the payload stored in a handle; 6 functions (construct_holding_thread_handle is the maker the init handles use);
//  - "guarded static object, constructor without a size" (35 instructions; batch 70's shape): 8 functions.
//
// Written but not registered (the gate could not compare them: the original reaches an import the harness does not replay, or blocks): update_submodules_2,
// wait_semaphore_if_present, signal_semaphore_if_present, forward_value_with_flag, close_handle_with_retry, render::show_picture, set_shown_picture, render::send_list, render::wait_for_list, sound::mix_over and sound::ended_voices.
//
// Every call_guest / tail_call passes the argument registers the original sets before the jal (a0-a3, t0-t3): the ones it leaves alone keep
// the caller's value, which call_guest copies from ctx. Where the original ends with a tail call to an import stub, v0 is set as the original leaves it
// (the HLE of the interrupt-resume stub does not write v0).

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/render/drawing.hpp"
#include "gt/render/lights.hpp"
#include "gt/render/lists.hpp"
#include "gt/render/meshes.hpp"
#include "gt/render/pictures.hpp"
#include "gt/render/texture_copies.hpp"
#include "gt/sound/voices.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>

namespace gt::game {
namespace hot_batch_76 {

using namespace gt::game::hot;

// ---- the graphics library's display-list writers ---------------------------------------------------------------------------------------
// (its state is render::State, gt/render/state.hpp; the commands, gt/render/commands.hpp)

// forward_value_with_flag(a0, a1): n = func_08B0C43C(a0, a1); -1 when n is 0, else a tail call to n->vtable[0x84 / 4](n, a0, a1, 1).
void forward_value_with_flag(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t a0 = ctx.gpr[4], a1 = ctx.gpr[5];
    const std::uint32_t object = call_guest(rt, ctx, 0x08B0C43Cu, {a0, a1});
    if (object == 0u) {
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    const std::uint32_t target = word(rt, word(rt, object) + 0x84u);
    ctx.gpr[2] = target;
    tail_call(ctx, target, {object, a0, a1, 1u});
}

// ---- shape families (templates read in full by hand; the members' constants decoded with tools.family_members) ----------------------------------

// Handle wrapper (21 instructions): the wrapper is variadic (a2-t3 are spilled to its frame, dead), `maker`(a0, a1, a2, ... as they came) returns the
// payload, then this[0] = payload, this[1] = a1, byte this[8] = 0. v0 = the stores' last value is left as the callee returned it.
// Branches: none, the function is straight-line.
void handle_wrapper(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t maker) {
    const std::uint32_t self = ctx.gpr[4], a1 = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    const std::uint32_t payload = call_guest(rt, ctx, maker, {});
    put(rt, self, payload);
    put(rt, self + 4u, a1);
    rt.memory().store8(self + 8u, 0u);
    ctx.gpr[2] = payload;
}

// Guarded static object, constructor without a size (35 instructions; batch 70's shape minus the size): `static T x(source, 0);` inside a function.
// If the guard byte is 0 and cxa_guard_acquire(guard) lets this caller build it, object != 0: constructor(object, source, 0), object[0] = vtable (stored
// before the next call runs), registrar() (the accessor of another function-local static; it reads no argument); then the tail call
// cxa_guard_release(guard).
// v0 is hi(guard) when the guard byte is already set, 0 when the acquire fails, else whatever the release leaves.
// Branches the routes do not take (checked against the asm by hand, reading the targets): cxa_guard_acquire answering 0 (the beqz at 0x08B9FB6C lands on the
// epilogue with v0 = 0; its delay slot only sets v1) and the null object (the beqz at 0x08B9FB80 lands on `move a0, s0` and the same tail call, skipping the
// construction; the object is a constant above the load base, so it cannot happen).
void guarded_static_plain(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t guard, std::uint32_t object, std::uint32_t source,
                          std::uint32_t constructor, std::uint32_t vtable, std::uint32_t registrar) {
    {
        GuestFrame frame(ctx, 0x10u);
        if (static_cast<std::int8_t>(rt.memory().load8(guard)) != 0) {
            ctx.gpr[2] = (guard + 0x8000u) & 0xFFFF0000u;
            return;
        }
        if (call_guest(rt, ctx, 0x08B6441Cu, {guard}) == 0u) {
            ctx.gpr[2] = 0u;
            return;
        }
        if (object != 0u) {
            (void)call_guest(rt, ctx, constructor, {object, source, 0u});
            put(rt, object, vtable);
            (void)call_guest(rt, ctx, registrar, {});
        }
    }
    tail_call(ctx, 0x08B64494u, {guard});
}

} // namespace hot_batch_76
} // namespace gt::game

#define HOT76(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_76::name, gt::ReturnKind::kind)
// HOT76(0x08B590D0u, render::wait_for_list, Word);  // not comparable: import stub platform::ge_draw_sync (sceGe_user::0xB287BD61) (99 cases)
// HOT76(0x08B58E84u, render::send_list, Word);  // not comparable: import stub platform::ge_draw_sync (sceGe_user::0xB287BD61) (99 cases)
// HOT76(0x08B0C650u, forward_value_with_flag, Word);  // not comparable: kernel isolation (LwMutex contention) in func_08B0C43C (69 cases)

// Batch 140 (2026-10-25): the rows above, verified by synthetic cases; a commented registration had no comparable
// synthetic case (every one faulted in the original), so its row runs as the recompiled original.
// HOT76(0x08BC4DDCu, construct_with_static_record, Word);  // compared equal but the synthetic sabotage was not detected: not verified
// HOT76(0x08BC5178u, init_block_with_static_pair, Word);  // compared equal but the synthetic sabotage was not detected: not verified
// HOT76(0x08BC60E4u, init_block_with_static_pair_2, Word);  // compared equal but the synthetic sabotage was not detected: not verified
