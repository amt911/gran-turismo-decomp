// ---- from main-session batch 247 (draft ad550d6593378491eeb673d239761a37cdfc0a4e) ----
// New batch main 247: functions the gate could never compare (no route reaches them with a usable object), written by
// hand from `tools.disasm`. Nothing here is verified yet: the batch's synthetic shapes (the 0x08BA86F4 / 0x08BA9DB8 /
// 0x08BDC338 lines handed over with this batch) are what let the generator build a vector whose three pointers are
// valid, which is the input these bodies need to get past their first branch.
//
// The four drafted ones, and the shape each one has:
//   - 0x08BA86F4 and 0x08BA9DB8: libstdc++ vector<8-byte element>::insert(position, count, value) for an element
//     {word +0, shared-pointer control block +4}. The two are instruction-for-instruction the same body and differ only
//     in the eight library callees they call and in the throw message, so one body takes them as a table.
//   - 0x08BDC338: the same insertion, same instruction sequence again (only its callees and the throw message differ),
//     except that the original leaves v0 = the new capacity / untouched instead of v0 = a0. `hot_batch_116.cpp` holds a
//     parked copy of this body (registered nowhere); delete that one when this registers — one address, one body.
//   - 0x089E519C: an initialiser that, for a0 == 1 and a1 == 0xFFFF, sets up two objects and then registers fourteen
//     label/name pairs through 0x08C09694, each with two words copied from a global pair into the frame; for a0 == 0 it
//     shuts those two objects down and tail-calls the second teardown.
// Dropped, not drafted (the asm was read, the body not written):
//   - 0x088F82D0: about ninety VFPU instructions (lv.s, vsub.q, vdot.t, vdiv.s, vexp2.t, vscl.q, vone.q on matrix
//     columns and with E/S prefixes) that end with the VFPU register file holding its results and then write 0x10-byte
//     vertex records and two display-list runs. A transcription without checking every prefix and the harness's VFPU
//     comparison would be a guess.
//   - 0x08B2D824: the worker-thread body 0x08B2D314 starts through 0x08C7AA18(0x08CB53E8, 0x08B2D824, 0x20, 0x1000,
//     0x00200000, 0) — a streaming read over the globals 0x08D68CF8 (its state word), 0x08D68D50 and 0x08D68D54, with
//     swl/swr and lwl/lwr on an unaligned buffer and five import calls. Its behaviour is a function of those globals,
//     which no synthetic shape sets, so an input that compares is not something this batch can produce.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_247 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call that leaves v0 / v1 / f0 as the callee left them (the next instruction sees them), with the argument
// registers set in order from a0 (EABI: a0-a3, then t0-t3).
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments).v0;
}

// The eight library callees one vector<8-byte element> insertion needs. The three copies of this body (below) differ in
// nothing else but these addresses and the throw message.
struct InsertCallees {
    u32 move_tail;      // moves the (count) elements at the end out of the way
    u32 fill;           // copy-constructs `count` elements at a position from the frame element
    u32 fill_short;     // constructs the (count - after) new tail elements
    u32 move_short;     // shifts the `after` following elements up
    u32 throw_message;  // the length_error message handed to the throw helper
    u32 build_front;    // copy-constructs the range before the position into the new block
    u32 build_fill;     // fills the new range
    u32 destroy;        // destroys the old range
};
constexpr u32 kThrow = 0x08B5ADDCu;    // the length_error throw
constexpr u32 kAllocate = 0x08B35DA0u; // operator new
constexpr u32 kFree = 0x08B35254u;     // operator delete

// How the original leaves v0 when it returns: some copies end with `addu v0, a0, zero` (v0 = whatever a0 holds at the
// epilogue), the other one with the capacity it just stored in the vector.
enum class Return { A0, Capacity };

// The fourteen label/name registrations of 0x089E519C: two words copied from `source` into the frame pair at `offset`
// (a descriptor 0x08C09694 stores at `name`), labelled by `label`.
struct Registration {
    u32 name;
    u32 label;
    u32 source;
    u32 offset;
};
constexpr Registration kRegistrations[] = {
    {0x08CF5724u, 0x08CA78ECu, 0x08C8D680u, 0x68u},
    {0x08CF5714u, 0x08CA78F8u, 0x08C8D678u, 0x60u},
    {0x08CF5704u, 0x08CA7904u, 0x08C8D670u, 0x58u},
    {0x08CF56F4u, 0x08CA7918u, 0x08C8D668u, 0x50u},
    {0x08CF56E4u, 0x08CA7924u, 0x08C8D660u, 0x48u},
    {0x08CF56D4u, 0x08CA7930u, 0x08C8D658u, 0x40u},
    {0x08CF56C4u, 0x08CA7940u, 0x08C8D650u, 0x38u},
    {0x08CF56B4u, 0x08CA7950u, 0x08C8D648u, 0x30u},
    {0x08CF56A4u, 0x08CA795Cu, 0x08C8D640u, 0x28u},
    {0x08CF5694u, 0x08CA7968u, 0x08C8D638u, 0x20u},
    {0x08CF5684u, 0x08CA7978u, 0x08C8D630u, 0x18u},
    {0x08CF5674u, 0x08CA7980u, 0x08C8D628u, 0x10u},
    {0x08CF5664u, 0x08CA7994u, 0x08C8D620u, 0x08u},
    {0x08CF5654u, 0x08CA79A4u, 0x08C8D618u, 0x00u},
};

} // namespace

// 0x08BA86F4 (a0 = vector of {word, shared-pointer} elements, a1 = position, a2 = count, a3 = the value to copy): the
// libstdc++ insertion with room or with a fresh block, as the shared body above does it. v0 = a0 at the epilogue.

// 0x08BA9DB8: the same body again, inserted through the mirror library (0x08BA91A8 / 0x08BA9600 / 0x08BA9068 /
// 0x08BA90B8 / 0x08BA9158 / 0x08BA9108 / 0x08BA8D90, message 0x08CA0740).

// 0x08BDC338: the same insertion once more (0x08BDBFE0 / 0x08BDC228 / 0x08BDC030 / 0x08BDC080 / 0x08BDC1D8 /
// 0x08BDC188 / 0x08B8ECAC, message 0x08CA1A44). This one leaves v0 = the capacity it computed (or untouched when
// count == 0). hot_batch_116.cpp keeps a parked copy of this body; delete that one when this registers.

// 0x089E519C (a0 = mode, a1 = 0xFFFF for the wildcard): mode 1 with 0xFFFF sets two objects up (0x08B28DCC twice, then
// 0x08A92114 and 0x0897D534 with their tables) and registers the fourteen descriptors; mode 1 with any other a1 returns
// 0xFFFF. Mode 0 with 0xFFFF shuts the two objects down (0x08B28DC4 on the second, then a tail call on the first); any
// other mode returns 0xFFFF (mode out of range: the same, as the branch's delay slot sets v0 either way).
void func_089E519C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x80u);
    const u32 mode = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    if (mode == 1u) {
        ctx.gpr[2] = 0xFFFFu;
        if (argument != 0xFFFFu) return;
        call_set(rt, ctx, 0x08B28DCCu, {0x08CF575Cu});
        call_set(rt, ctx, 0x08B28DCCu, {0x08CF5734u});
        call_set(rt, ctx, 0x08A92114u,
                 {0x08CF5638u, 0x08CA78E0u, 0x1F0u, 0x089E4D24u, 0x089E94F8u, 0x089E4D48u});
        call_set(rt, ctx, 0x0897D534u, {0x08CF5628u, 0x08CA78E0u, 0x089E67DCu, 0x089E6798u});
        for (const Registration &registration : kRegistrations) {
            put(rt, frame.at(registration.offset), word(rt, registration.source));
            put(rt, frame.at(registration.offset + 4u), word(rt, registration.source + 4u));
            call_set(rt, ctx, 0x08C09694u,
                     {registration.name, registration.label, frame.at(registration.offset), 0x08CF5628u});
        }
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (mode != 0u) return;
    if (argument != 0xFFFFu) return;
    call_set(rt, ctx, 0x08B28DC4u, {0x08CF5734u});
    tail_call(ctx, 0x08B28DC4u, {0x08CF575Cu});
}
} // namespace new_batch_main_247
} // namespace gt::game

#define MAIN247(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_247::name, gt::ReturnKind::kind)
MAIN247(0x089E519Cu, func_089E519C, Word);

// ---- from main-session batch 248 (draft c8ac2029cf4361b6655599a54467da832f7902af) ----
// New batch 248 (main session): hand-written drafts from `tools/disasm`, not gated yet.
//   0x08B04000: two passes over an object's 240-byte elements: (1) from the index at +0x1C, walk the chain the pointer at
//               +0x24 holds (next index at +0xE8, negative ends); every element whose halfword at +0xE2 lacks 0x80 is
//               handed to 0x08B00DF0 and has bit 14 of that halfword cleared, unless its flags say otherwise (bit 2 set,
//               bit 14 of the same word set, and bit 14 of the 6-byte table entry at +0x7C + 6*(+0xEA) set). (2) For the
//               slot at +0xC0, walk the index list [0x2C, 0x30): each later element is compared by its float at
//               +0x98 + 4*slot and, unless a flag or a predicate says otherwise, merged (0x08AFD540, 0x08AFFA70, the two
//               virtuals at +0xDC's slot 8); the round closes with 0x08B02FD4's report and 0x08B00E90. The loop advances
//               the cursor by exactly one index per round; v0 = the final cursor, 0 on an early out.
//   0x08921584: rescales an object's angles from a second object's settings: ten virtual queries (vtable slots 0x1C, 0x28,
//               0x30) pick four signs/halves from the flags plus two rates, the object's floats at +0x14 and +0x30 are
//               clamped, the angles at +0xC and +0x10 wrap into [-pi, pi] and the position at +0x1C/+0x20 moves by the
//               rates; flag 0x34 toggles, and the last query resets the whole state (v0 = the object at +0xC).
//   0x08B6C158: an odd/even function of a 64-bit double (a0/a1) with a second 64-bit value (a2/a3): x*x feeds an eleven-step
//               polynomial in x through the soft-double helpers 0x08B71394 (multiply), 0x08B71328 (add) and 0x08B712B0
//               (subtract, it flips the high word's sign); the magnitude in a1 & 0x7fffffff picks one of three branches that
//               differ in the constants and in one exponent adjustment, and 0x08B71DC8 decides early whether the small
//               constant pair at 0x08CB6818 is the answer. v0/v1 = the 64-bit result.
//   0x089E0768: draws one quad through a 2x4 matrix: the eight floats at a0+0x1E8 are scaled by the pair at a2+0x18/+0x1C
//               into the outgoing argument block, 0x089A8BF4 picks a scale factor, the source object's
//               coordinates at +0x12/+0x14 become the offset and the two rates through 0x089A8B68/0x089A8B80, flags decide
//               re-centring (0x089A8B20 + 0x089C3DA8), then the output at a1 receives the virtual call at slot 0x110, the
//               three flag bits at a0+0x1B0, the two floats at a0+0x1E0/+0x1E4 and either 0x089A9654 or 0x089ACCA0.
// The batch's other candidates are not written here: 0x08874C04 (a 0x240-byte frame with three string buffers, inline
// vtables, ll/sc reference counting and eight constructor calls) and 0x08BBFAAC (a std::vector insert whose four
// helpers take the addresses of frame flags) were not confident enough to hand in blind.
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_248 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call whose argument registers are set like the original sets them before its `jal` (a0-a3, t0-t3 in order, so a
// callee that reads one of them sees this call's value and not a previous callee's leftover). Afterwards v0, v1 and f0 are
// the callee's, as after the `jal`.
GuestResult call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// The callee-saved registers the original saves in its prologue and restores on every exit (s0..s<N-1>): the gate compares
// them, so a body that borrows them puts the caller's values back.
template <unsigned N>
struct SavedRegisters {
    AllegrexContext &ctx;
    u32 saved[N];
    explicit SavedRegisters(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0u; i < N; ++i) saved[i] = c.gpr[16u + i];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < N; ++i) ctx.gpr[16u + i] = saved[i];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;
};
// The frame pointer is callee-saved and compared as well.
struct SavedFramePointer {
    AllegrexContext &ctx;
    u32 saved;
    explicit SavedFramePointer(AllegrexContext &c) : ctx(c), saved(c.gpr[30]) {}
    ~SavedFramePointer() { ctx.gpr[30] = saved; }
    SavedFramePointer(const SavedFramePointer &) = delete;
    SavedFramePointer &operator=(const SavedFramePointer &) = delete;
};

u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
// MIPS `ins rt, rs, pos, size`: `size` bits of `value` replace the field at `pos` of `target`.
u32 insert_bits(u32 target, u32 value, unsigned pos, unsigned size) {
    const u32 mask = (size >= 32u ? 0xFFFFFFFFu : ((1u << size) - 1u)) << pos;
    return (target & ~mask) | ((value << pos) & mask);
}
float float_bits(u32 bits) { return std::bit_cast<float>(bits); }

// ---------------------------------------------------------------------------------------------------------------
// 0x08B04000 (a0 = the object): the two passes described at the top of the file.

// ---------------------------------------------------------------------------------------------------------------
// 0x08921584 (a0 = the object): the virtual queries and the two clamps described at the top of the file.
void func_08921584(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];   // s1
    SavedRegisters<3> saved(ctx);  // s0-s2
    GuestFrame frame(ctx, 0x20u);
    // 0x089260EC answers the object the eight virtual queries go to (a0+8 holds it).
    u32 object = call_set(rt, ctx, 0x089260ECu, {word(rt, self + 0x8u)}).v0;  // s0
    // Slot 0x30: two rate queries; each answer arrives in f0 and is moved into f23/f22 in the *next* call's delay slot,
    // so f23 holds the first answer and f22 the second.
    call_indirect(rt, ctx, word(rt, word(rt, object) + 0x30u), {object, 0u});
    const float answer_first = ctx.fpr[0];   // f23
    call_indirect(rt, ctx, word(rt, word(rt, object) + 0x30u), {object, 4u});
    const float answer_second = ctx.fpr[0];  // f22
    // Slot 0x1C: the four signs (1, 2, 3, 4) become +-0.5 or 0 into f21/f20, then the two flags at 0x13/0x12.
    float scale_x = float_bits(0xBF000000u);  // f21 = -0.5
    call_indirect(rt, ctx, word(rt, word(rt, object) + 0x1Cu), {object, 1u});
    if (ctx.gpr[2] == 0u) scale_x = 0.0f;
    call_indirect(rt, ctx, word(rt, word(rt, object) + 0x1Cu), {object, 2u});
    if (ctx.gpr[2] != 0u) scale_x = float_bits(0x3F000000u);
    float scale_y = float_bits(0xBF000000u);  // f20 = -0.5, set before the query below
    call_indirect(rt, ctx, word(rt, word(rt, object) + 0x1Cu), {object, 3u});
    if (ctx.gpr[2] == 0u) scale_y = 0.0f;
    call_indirect(rt, ctx, word(rt, word(rt, object) + 0x1Cu), {object, 4u});
    if (ctx.gpr[2] != 0u) scale_y = float_bits(0x3F000000u);
    const u32 flag_13 = call_indirect(rt, ctx, word(rt, word(rt, object) + 0x1Cu), {object, 0x13u});  // s2
    const u32 flag_12 = call_indirect(rt, ctx, word(rt, word(rt, object) + 0x1Cu), {object, 0x12u});  // v1
    if (byte_at(rt, self + 0x34u) == 0u) {
        if (flag_13 != 0u) {
            // 0x089216B4: the height at +0x30 follows the rate, clamped into [1e-6, 180]; +0x14 drifts by 0.01 * scale_y.
            const float drift = psp_mul(scale_y, float_bits(0xBC23D70Au));  // f20 * -0.01
            const float step = scale_x / float_bits(0x40400000u);            // f21 / 3
            put_float(rt, self + 0x14u, float_at(rt, self + 0x14u) + drift);
            float value = float_at(rt, self + 0x30u) + step;
            const float low = float_bits(0x358637BDu);   // 1e-6
            const float high = float_bits(0x43340000u);  // 180
            if (value < low) value = low;
            if (high < value) value = high;
            put_float(rt, self + 0x30u, value);
        } else if (flag_12 != 0u) {
            // 0x0892172C: the two rates move the position at +0x1C/+0x20.
            const float move_x = psp_mul(scale_y + answer_first, float_bits(0x3CA3D70Au));   // (f20 + f23) * 0.02
            const float move_y = psp_mul(scale_x + answer_second, float_bits(0xBCA3D70Au));  // (f21 + f22) * -0.02
            put_float(rt, self + 0x1Cu, float_at(rt, self + 0x1Cu) + move_x);
            put_float(rt, self + 0x20u, float_at(rt, self + 0x20u) + move_y);
        } else {
            // 0x08921770: the idling path: +0x2C drifts and stops at 0, then the two angles wrap into [-pi, pi].
            float speed = float_at(rt, self + 0x2Cu) + psp_mul(scale_x, float_bits(0x3DCCCCCDu));  // f21 * 0.1
            if (speed < 0.0f) speed = 0.0f;
            put_float(rt, self + 0x2Cu, speed);
            const float pi = float_bits(0x40490FDBu);
            const float two_pi = float_bits(0x40C90FDBu);
            float yaw = float_at(rt, self + 0xCu) + psp_mul(answer_second, float_bits(0x3CA3D70Au));
            if (pi < yaw) yaw = yaw - two_pi;
            else if (yaw < -pi) yaw = yaw + two_pi;
            put_float(rt, self + 0xCu, yaw);
            float pitch = float_at(rt, self + 0x10u) + psp_mul(answer_first, float_bits(0x3CA3D70Au));
            if (pi < pitch) pitch = pitch - two_pi;
            else if (pitch < -pi) pitch = pitch + two_pi;
            put_float(rt, self + 0x10u, pitch);
        }
    }
    // 0x0892189C: slot 0x28 with 0x1C toggles the flag at +0x34; with 0x1B it resets both vectors, the angles and the flag.
    if (call_indirect(rt, ctx, word(rt, word(rt, object) + 0x28u), {object, 0x1Cu}) != 0u) {
        put8(rt, self + 0x34u, byte_at(rt, self + 0x34u) ^ 1u);
    }
    if (call_indirect(rt, ctx, word(rt, word(rt, object) + 0x28u), {object, 0x1Bu}) != 0u) {
        for (u32 offset = 0xCu; offset < 0x2Cu; offset += 4u) put(rt, self + offset, 0u);
        put_float(rt, self + 0x30u, float_bits(0x42480000u));  // 50
        put_float(rt, self + 0x2Cu, float_bits(0x40A00000u));  // 5
        put8(rt, self + 0x34u, 0u);
    }
    ctx.gpr[2] = self + 0xCu;  // v0 = the object at +0xC (0x089218D8, the exit's delay slot)
}

// ---------------------------------------------------------------------------------------------------------------
// The soft-double helpers 0x08B71394 (multiply), 0x08B71328 (add) and 0x08B712B0 (subtract) take two 64-bit values in
// a0/a1 and a2/a3 and return one in v0/v1.
struct DoubleWord {
    u32 low;
    u32 high;
};
DoubleWord double_constant(Runtime &rt, u32 address) {
    return DoubleWord{word(rt, address), word(rt, address + 4u)};
}
DoubleWord double_operation(Runtime &rt, AllegrexContext &ctx, u32 function, DoubleWord left, DoubleWord right) {
    const GuestResult result =
        call_set(rt, ctx, function, {left.low, left.high, right.low, right.high});
    return DoubleWord{result.v0, result.v1};
}

// 0x08B6C158 (a0/a1 = the 64-bit value, a2/a3 = a second one): the three-range polynomial described at the top.
void func_08B6C158(Runtime &rt, AllegrexContext &ctx) {
    const DoubleWord value{ctx.gpr[4], ctx.gpr[5]};   // s4, s5
    const DoubleWord other{ctx.gpr[6], ctx.gpr[7]};   // sp+0x10, sp+0x14
    SavedRegisters<8> saved(ctx);                     // s0-s7
    GuestFrame frame(ctx, 0x50u);
    const u32 magnitude = insert_bits(value.high, 0u, 31u, 1u);   // s2: `ins s2, zero, 31, 1`
    const bool small_constant_maybe = !(0x3E3FFFFFu < magnitude);
    // 0x08B71DC8: the odd/even classification; a zero answer returns the constant pair at 0x08CB6818 unchanged.
    if (small_constant_maybe && call_set(rt, ctx, 0x08B71DC8u, {value.low, value.high}).v0 == 0u) {
        const DoubleWord answer = double_constant(rt, 0x08CB6818u);
        ctx.gpr[2] = answer.low;
        ctx.gpr[3] = answer.high;
        return;
    }
    // The eleven-step polynomial in value*value (0x08B6C1D4-0x08B6C2D4).
    const DoubleWord square = double_operation(rt, ctx, 0x08B71394u, value, value);  // s0, s1
    DoubleWord series = double_operation(rt, ctx, 0x08B71394u, square, double_constant(rt, 0x08CB6820u));
    series = double_operation(rt, ctx, 0x08B71328u, series, double_constant(rt, 0x08CB6828u));
    series = double_operation(rt, ctx, 0x08B71394u, square, series);
    series = double_operation(rt, ctx, 0x08B712B0u, series, double_constant(rt, 0x08CB6830u));
    series = double_operation(rt, ctx, 0x08B71394u, square, series);
    series = double_operation(rt, ctx, 0x08B71328u, series, double_constant(rt, 0x08CB6838u));
    series = double_operation(rt, ctx, 0x08B71394u, square, series);
    series = double_operation(rt, ctx, 0x08B712B0u, series, double_constant(rt, 0x08CB6840u));
    series = double_operation(rt, ctx, 0x08B71394u, square, series);
    series = double_operation(rt, ctx, 0x08B71328u, series, double_constant(rt, 0x08CB6848u));
    series = double_operation(rt, ctx, 0x08B71394u, square, series);  // s6, s7
    DoubleWord result;
    if (magnitude <= 0x3FD33332u) {
        // 0x08B6C3EC: the small-magnitude branch.
        const DoubleWord first = double_operation(rt, ctx, 0x08B71394u, square, double_constant(rt, 0x08CB6850u));
        const DoubleWord scaled = double_operation(rt, ctx, 0x08B71394u, square, series);
        const DoubleWord product = double_operation(rt, ctx, 0x08B71394u, value, other);
        const DoubleWord moved = double_operation(rt, ctx, 0x08B712B0u, scaled, product);
        const DoubleWord shifted = double_operation(rt, ctx, 0x08B712B0u, first, moved);
        result = double_operation(rt, ctx, 0x08B712B0u, double_constant(rt, 0x08CB6818u), shifted);
    } else {
        // 0x08B6C2F0: the other two share their tail; only the saved constant pair and the subtracted pair differ.
        DoubleWord saved_pair;   // sp+0x0 / sp+0x4
        DoubleWord stored_pair;  // s2 / s3
        if (magnitude <= 0x3FE90000u) {
            // 0x08B6C4A8: the constant's exponent drops by 0x200000 and 0x08CB6818 moves into the saved slot.
            // The pair goes through the frame: 0x08B6C4AC/(0x08B6C4B0) store it, 0x08B6C4BC/(0x08B6C4C0) load it back.
            put(rt, frame.at(0x8u), 0u);
            put(rt, frame.at(0xCu), magnitude + 0xFFE00000u);
            stored_pair = DoubleWord{word(rt, frame.at(0x8u)), word(rt, frame.at(0xCu))};
            saved_pair = double_operation(rt, ctx, 0x08B712B0u, double_constant(rt, 0x08CB6818u), stored_pair);
        } else {
            stored_pair = double_constant(rt, 0x08CB6858u);
            saved_pair = double_constant(rt, 0x08CB6860u);
        }
        const DoubleWord first = double_operation(rt, ctx, 0x08B71394u, square, double_constant(rt, 0x08CB6850u));
        const DoubleWord restored = double_operation(rt, ctx, 0x08B712B0u, first, stored_pair);
        const DoubleWord scaled = double_operation(rt, ctx, 0x08B71394u, square, series);
        const DoubleWord product = double_operation(rt, ctx, 0x08B71394u, value, other);
        const DoubleWord moved = double_operation(rt, ctx, 0x08B712B0u, scaled, product);
        const DoubleWord shifted = double_operation(rt, ctx, 0x08B712B0u, restored, moved);
        result = double_operation(rt, ctx, 0x08B712B0u, saved_pair, shifted);
    }
    ctx.gpr[2] = result.low;
    ctx.gpr[3] = result.high;
}

// ---------------------------------------------------------------------------------------------------------------
} // namespace
} // namespace new_batch_main_248
} // namespace gt::game

#define NEW248(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_248::name, gt::ReturnKind::kind)
NEW248(0x08921584u, func_08921584, Word);
NEW248(0x08B6C158u, func_08B6C158, DoubleWord);

// ---- from main-session batch 249 (draft 947f9e94ef1dff7ac647c8d11d82ab4bb895155e) ----
// New batch, main session 249: hand-written structured C from `tools/disasm`, not gated here.
//   0x0888D9A8: one request entry of an object's table (see update_request_entry / finish_request below).
//   0x0897BC08: push_back(true) on the bit vector at self + 0x74, then the trailing-set-bit loop (a body of this
//               address already sits unregistered in src/game/unsorted/hot_batch_117.cpp; this one is independent).
//   0x088CA740: the basis/sampling step (see func_088CA740).
//   0x08A76330: the tokenizer (see func_08A76330).
//   0x088D351C: the ray-vs-triangle-style scan (see func_088D351C).
// The float registers the original saves around its body (f20-f24) need no model: the original restores them, and
// this file never writes them. Same for s0-s7 and fp.
// `tools.arg_reads` verdicts for the calls of this file: 0x0888A878 is listed with a2/a3, which it only ever loads
// with lwl/lwr pairs at its top (both halves written, so the incoming value never shows); 0x088DA1C8 is listed with a3,
// a loop counter it clears at 0x088DA238 before the only read (0x088DA20C). `tools.sp_loads` lists 0x088D351C's
// `lw s5, 0xA0($sp)` / `lw s7, 0xA8($sp)`: they are not saves but the range 0x088FAD1C fills in the frame, modelled here
// as the loop's begin and end.
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_249 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// ---------------------------------------------------------------------------------------------------------------


// ---------------------------------------------------------------------------------------------------------------

// 0x0897BC08 (a0 = self): push_back(true) on the bit vector at self + 0x74 {begin word pointer +0, begin offset +4,
// end word pointer +8 (self + 0x7C), end offset +0xC (self + 0x80), end-of-storage pointer +0x10}, announced through
// 0x0897BB18(self, 0x089D5B30()). With room the bit at the end iterator is set and the iterator steps; full, a block of
// 2 x size + 31 bits (63 when empty, rounded down to words; 0x08A5BC20(bytes, 4)) takes the bits one by one, the new
// bit and the tail, the old block is released (0x08A5BC54) and the members updated. Then, while the bit before the end
// is set: 0x0897B6E4(self), 0x0897B800(self), by the byte at +0x88 0x08979C60 / 0x08977318(self) and
// 0x0897BB68(self), then 0x08B1A844(). When it is clear the end iterator steps back, the announcement runs again and,
// for an empty vector, 0x08978574(self) decides on the tail jump to 0x0897851C(self). v0 = the begin word pointer.

// ---------------------------------------------------------------------------------------------------------------
// 0x088CA740 (a0 = self, a1 = four output vectors, a2 = flag byte, f12 = scale): the basis/sampling step for the
// object at self+0xC. The flag picks one of two virtual asks (slots 0x18, arguments 9 then 2, or 8 then 1) whose
// answers select `mode` (s6) and `variant` (s7); both fall back to 6/5. 0x088CA2BC samples with (mode, the 64-bit
// pair at self+0x30, two frame vectors, 0.0 and 1.0 + scale as its floats) twice, its answers carried back into
// self+0x30; 0x088C969C closes on two of the vectors. The frame gets a matrix (vec_a with w 1 in rows 0 and 1,
// vec_c with w 1 in row 2), transformed by vec_c (0x08B4A8D4), normalized, so is vec_b; their cross product fills
// the third row of the matrix the four output vectors go through (0x08B4A774). v0 = that last call's.

// ---------------------------------------------------------------------------------------------------------------
// The libstdc++ copy-on-write std::string the tokenizer builds (the 0x08A6xxxx / 0x08B86xxx library): the object is one
// word, the rep pointer; the rep keeps the length at -0xC, the capacity at -8 and the shared flag at -4, the characters
// start at the rep and the shared empty rep is 0x08D74FD0.
constexpr u32 kEmptyStringRep = 0x08D74FD0u;
// 0x08B864EC reserves; so does the release pair 0x08B60804 (count down) + 0x08B8542C (free).
constexpr u32 kStringReserve = 0x08B864ECu;
constexpr u32 kStringRelease = 0x08B8542Cu;

// 0x08A76330 (a0 = self, a1 = pointer to the character cursor): tokenize until the NUL. An iteration clears the working
// string (the shared empty rep), skips the whitespace (0x9, 0xA, 0xB, 0xC, 0xD, 0x20), then takes one token: an
// identifier (a letter or '_', then letters and digits and '_'), a quoted string (with `\'` for a quote, the closing
// quote consumed) or `::` (pushing the separator 0x08CF6FDC when the vector is empty); any other character ends the
// run (and the cursor is not advanced: the original re-reaches the same character, as its loop does). Each token is
// built as a value object (0x08A69654 from the string) into the vector {begin, current, end} at sp+0x10 (push 0x08C25730,
// element copy 0x08A6972C when there is room) and released (0x08A69D68); the working string is released too. The tail
// hands the vector to 0x08A760B4(self, vector), destroys its elements (0x08C24F04) and frees its storage
// (0x08A5BC54) when there is one; v0 is then that free's answer or (end - begin) >> 2.

// ---------------------------------------------------------------------------------------------------------------
// 0x088D351C (a0 = the output record, a1 = a pointer whose word is the object looked up through 0x088DB5C4, a2/a3 = two
// 3-float vectors): a segment-segment intersection in the XZ plane (0x08B4ABEC is a 2D cross product of the +0 and +4
// lanes). The record is cleared (its +0x18 field is read as an object later) and the two lookups plus 0x088FAB84 / the
// range from 0x088FAD1C gate the walk over the 16-byte elements of that range: each element (its partner 0x10 bytes on,
// or at +0x10 + 16*the signed halfword at +0xC when that is negative) is tested against the a2->a3 segment; when the
// parameters land in (0, 1) the record gets the intersection point (+0..+8 summed onto +0x18), its length at +0x24, the
// parameter at +0x28, the flag +0x2C and a perpendicular direction at +0xC and +0x18. v0 = the record.

} // namespace
} // namespace new_batch_main_249
} // namespace gt::game

#define NEW249(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_249::name, gt::ReturnKind::kind)
// ---- from main-session batch 250 (draft 8f53ffc1804f4e30aafa98aec43db647bd8dfa8d) ----
// New batch main 250 (draft, unverified): four of the six functions listed for this batch, hand-written as structured C
// from `tools.disasm`. They were never verified because the gate could not give them useful inputs; the input shapes
// derived for the synthetic generator are in /tmp/claude-1000/shapes_main250.txt (one `reg:` line per address, the
// format host/synth_case.cpp parses). The structures in the asm:
//  - 0x08B2D824: a worker entry (started by 0x08C7AA18 from 0x08B2DACC); a1's first word is the only input it reads
//    before it writes the global 0x08D68CF8 and the buffers 0x08D68D50 / 0x08D68D54.
//  - 0x08C5BD6C: two scan positions {stream object, char} (a1, a2) and a locale facet table (a3 + 0x6C); returns the
//    {stream, char} pair in v0 / v1.
//  - 0x089B7574: object a0 (members up to +0x174) and a text token a1 (old draft, corrected: the 0x41A0 constant is
//    20.0, not 2.0, and the frame +0x18 word is read in the jal's delay slot, before the call).
//  - 0x088D390C: point holder a0, three-float outputs a1 / a2 (old draft, corrected: 0x40A0 is 5.0, not 30.0).
// Not drafted, and why: 0x08C677D4 (an 880-byte 64-bit integer formatter with a dynamically grown stack and a local
// locale-cache creation path) and 0x088F82D0 (a VFPU-heavy float pass: vsub/vdot/vexp2/vscl on columns C000-C030,
// whose exact register side effects the differential harness compares) are both too easy to get subtly wrong by hand;
// they need their own reading pass, not a draft.
// Note: every jal delay slot runs before its call, so a value moved there is the *previous* call's result, and v0 is
// left at every exit with what the asm leaves there.
// Audits (before the gate ran): tools.frame_audit 0 wrong, tools.literal_check 0 missing, tools.arg_reads 0. tools.sp_loads
// lists five frame words read into callee-saved registers that the prologue never saved (089B7574 sp+8 = the token,
// 08B2D824 sp+0 = the stream buffer pointer); both are modelled as word(rt, frame.at(off)).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_250 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kEnd = 0xFFFFFFFFu;

// Where the prologue of a function stores a callee-saved register: `reg` 0-31 is a general register, 32-63 a floating
// one (32 + its number).
struct SavedSlot {
    unsigned reg;
    u32 offset;
};

// The callee-saved registers (s0-s7, fp, f20-f31) a function keeps values in, and the stores of its prologue: the
// rewrite stores them where the asm does (a callee can read the stack below its caller's frame), sets the registers
// as the asm does because callees can read them too, and gives the caller's values back when it returns.
class SavedRegisters {
public:
    SavedRegisters(Runtime &rt, AllegrexContext &ctx, GuestFrame &frame, std::initializer_list<SavedSlot> slots) : ctx_(ctx) {
        for (unsigned i = 0; i < 8; ++i) gpr_[i] = ctx.gpr[16 + i];
        fp_ = ctx.gpr[30];
        for (unsigned i = 0; i < 12; ++i) fpr_[i] = ctx.fpr[20 + i];
        for (const SavedSlot &slot : slots) {
            if (slot.reg < 32u) put(rt, frame.at(slot.offset), ctx.gpr[slot.reg]);
            else put_float(rt, frame.at(slot.offset), ctx.fpr[slot.reg - 32u]);
        }
    }
    ~SavedRegisters() {
        for (unsigned i = 0; i < 8; ++i) ctx_.gpr[16 + i] = gpr_[i];
        ctx_.gpr[30] = fp_;
        for (unsigned i = 0; i < 12; ++i) ctx_.fpr[20 + i] = fpr_[i];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 gpr_[8];
    u32 fp_;
    float fpr_[12];
};

// 0x08B2D824 (a0 unused, a1 = an argument block whose first word it reads): a worker entry. It opens 0x08CB5454 (the
// first result must not be negative), prepares a stream from it (0x08C7AA40 / 0x08C7A820 / 0x08C7A870) and writes a
// header: the word of 0x08D68D50 at the stream buffer, four bytes, then four bytes of zeros; the unaligned word the
// header covers is checked. It then copies the block at 0x08D68D54 (0x08D68D50 bytes, 0x10000 at a time, 08C7A818
// per piece, 08B2D2CC between the last piece and the block) and reads back in 0x10000-byte chunks, comparing each with
// 08B36170 against the block and counting the matches, until a chunk is shorter than 0x10000. Finally the count is
// written (twice), the stream is closed and the thread state 0x08D68CF8 goes 5 -> 1; v0 = 0x08C7AA68(0)'s result.
// Error paths close the handle, set the state (2, 3, 4, 6 or 7) and keep going (or answer 0 for the first two).

// 0x08C5BD6C (a0 unused, a1 / a2 = the two scan positions {stream object, current char}, a3 = a facet whose +0x6C
// gives the character-class table, t0 = a pointer to the iostate word, t1 = a record whose +0x14 takes the value);
// v0 / v1 = the answer pair {stream object, current char}. A scan position's object is null once its stream is
// exhausted; its +8 / +0xC words are a pointer into a buffer and its end (a byte is fetched there), otherwise the
// vtable's +0x24 answers the next char (the +0x28 slot advances). The digit count decides when the accumulated value is
// committed (2: as is, 4: minus 1900), otherwise the iostate gets bit 4; bit 2 records whether the two positions agree
// on still having a char.
enum class Phase { Loop, Dispatch, Main, After, Classify, Digit };

// 0x089B7574 (a0 = the object, a1 = a text token): 0x08A36C3C builds a temporary token at frame +8 (an assert of
// 0x08CA5910 when it is empty), 0x08A34DA8 stores it under 0x08CA5918 and the token is released. With bit 2 of the
// object's +0x60 and the holder at +0x12C: three 0x08A76AA0 / 0x08A76AAC copies at frame +0xC / +0x10 / +4, the +0x10
// one assigned from the +4 copy and both released, then the holder's vtable +0xCC virtual with (holder, frame +0xC, 1,
// frame +0x10) and both released. 0x0896A35C feeds frame +0x18, 0x089B7378 the object's +0x154, 0x0896A9C4 (+0x124,
// then +0x120) the frame pair at +0x14 / +0x18 with 0x0896A4E0 between them. 0x089B5E10's answer, when non-null, is
// turned by 0x089BD4DC / 0x08969B98 into the frame quad +0x24..+0x30: the object's +0x164 / +0x160 take (y + w) - w/20
// and w/20 + y (the 0x41A0 constant is 20.0), 0x0896A35C / 0x0896A9C4 (of the negated z) then 0x08969B98 (of +0x120).
// The advance (w - w/10) compared with +0x154 either latches the state at +0x168..+0x174 and byte +0x159 = 1 or clamps
// the frame +0x18 and runs 0x08969D2C. With +0x128 set, 0x0896A35C and 0x08B70F28 / 0x08B71328 (2.5) / 0x08B712B0
// (2.9375) / 0x08B71EC8 (integer float words) give a value that 0x0896A9C4 takes with frame +0x34..+0x40. Finally byte
// +0x158 = 1, +0x15C = +0x138, 0x08967538 (+0x120, 0), 0x089AB114, 0x089C4558(1) and 0x089B601C(object, a1).

// 0x088D390C (a0 = point holder p, a1 = self, a2 = out, a3 = mode, f12 = a, f13 = b): self's and out's three words
// are cleared; when 0x088DB5C4(p->+0) fails the function ends there. Two 0x088D2BC8(p) reads at (a + 2) + b and a - 2,
// and two 0x088D32E0(p, mode) vectors at frame +0x54 and +0x48: the first is the axis (kept at +0x90 / +0x88), the
// second is copied to +0x3C / +0x9C, and 0x08B4AA68 gives their cross product at +0x3C. Its length (0x08B4A720, sqrt,
// 0x08B4A5E8) normalises it at +0x84: 0x08B66E88 of -y and 0x08B66FBC of (x, z) give out +0 and out +4.
// 0x08B4A9D0(+0x60, +0x6C = (0, 1, 0), +0x84) normalised to +0x24 / +0x6C, 0x08B4AA68(+0x30 = +0x90, +0x24) with
// +5.0 on y (0x40A0) is +0xA8, 0x08B4A5E8(+0x0C) and 0x08B4AA34(+0x18 = +0x90, +0x0C) with the same +5.0 on y is +0xB4.
// 0x088FAB84(0x088DB5C4(p->+0), +0xC0, +0xA8) then (+0xB4) fill +0xC0, copied to +0x00 / +0xB4; 0x08B4AA68(+0x00,
// +0xA8) normalised to +0x6C and 0x08B4A9D0(+0x60, +0x84, +0x6C); 0x08B66FBC of (x, z) of +0x60 gives out +8, and self
// takes +0x90's three floats. The frame pair at +0xF0 / +0xF4 (0, -1) is written as the original does.
} // namespace
} // namespace new_batch_main_250
} // namespace gt::game

#define NEWMAIN250(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_250::name, gt::ReturnKind::kind)

// ---- from main-session batch 251 (draft a57a09c5a534f6ef10a2c30ea5e8410c4b623555) ----
// New batch 251 (main session): long functions (254-270 instructions) written by hand from `tools.disasm` as structured C.
// Two of them resume an old draft (its commit is named above the function) and were re-read against the words; three are new.
// Every `jal`'s delay slot runs before the call, so a value moved there is the *previous* call's result, and v0 is left at
// each exit with what the asm leaves there (a callee's result or the constant a compare built).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_251 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call with the argument registers set like the original sets them before the `jal` (a0-a3, t0-t3 in order): what the
// callee does not take stays as the caller had it; v0 / v1 / f0 afterwards are the callee's.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
// A `jalr $v0` through a vtable slot: the callee starts with v0 = its own address, as after the original's `lw v0, slot(vtable)`.
u32 call_at(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = target;
    return call_set(rt, ctx, target, arguments);
}

// Where the prologue of a function stores a callee-saved register: the rewrite stores them where the asm does (a callee can read
// the stack below its caller's frame), sets the registers as the asm does because callees can read them too, and gives the
// caller's values back when it returns.
struct SavedSlot {
    unsigned reg;
    u32 offset;
};
class SavedRegisters {
public:
    SavedRegisters(Runtime &rt, AllegrexContext &ctx, GuestFrame &frame, std::initializer_list<SavedSlot> slots) : ctx_(ctx) {
        for (unsigned i = 0; i < 8; ++i) gpr_[i] = ctx.gpr[16 + i];
        fp_ = ctx.gpr[30];
        for (const SavedSlot &slot : slots) put(rt, frame.at(slot.offset), ctx.gpr[slot.reg]);
    }
    ~SavedRegisters() {
        for (unsigned i = 0; i < 8; ++i) ctx_.gpr[16 + i] = gpr_[i];
        ctx_.gpr[30] = fp_;
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 gpr_[8];
    u32 fp_;
};

// --- 0x08BD837C (old draft: commit 37204d10, src/game/unsorted/new_batch_main_36.cpp, re-read against the words) ---
// (a0 = out, a1 = a {object, counted block} pair, a2 = an argument, a3 / t0 = two more): out's two words are cleared, and so
// they stay when the pair's object is null or 0x08BD5D54(object, a2) answers object + 0x98. Otherwise, under object +0x6C's lock
// (0x08B34888 / 0x08B34B24), 0x08B2CB18(object + 8, 0x10, t0, a3, t0) gives a handle h: a null answer releases h through
// 0x08BBFF7C and 0x08BBCFA0. With h, its four words are cleared, the pair's block's strong count rises (three bumps) and falls
// (three drops) around a 0x18-byte control block {vtable 0x08CC55E0, strong 1, weak 1, h, object, block} (0x08B62344); when that
// allocation failed, 0x08909D98(h), 0x08BBD3B4(object, h) and 0x08BBEA18(object + 0x98, block) run. 0x08B8E380(frame + 4, h, h)
// spills its argument registers into the caller's frame, the handle's +0xC takes h, the control block's weak count rises and the
// handle's +0x10 slot drops its previous block's weak count (its vtable +0xC when that reaches zero) before taking the new one.
// out then takes h and the block (strong count up), the temporary control block is released and 0x08BBCFA0(pair) ends it. v0 = out.

// --- 0x0886ECD4 (old draft: commit 0f7ab10f, src/game/unsorted/new_batch_main_38.cpp, re-read against the words) ---
// --- 0x088B3834 ---
// A factory over a global pooled allocator. The pool state is at 0x08D75F5C (K below): a vector of chunk pointers (+4 begin,
// +8 end), a circular free list of {next, size-in-8-byte-units} nodes (+0x14 head), the next chunk's size (+0x18), the units
// handed out (+0x1C), the units in use (+0x20) and their high-water mark (+0x24); 0x08D75F50 is its once-flag and 0x08D75F68 the
// sentinel node the list starts life with. The function first asks the free list for 2 units (creating a 0x1001-unit chunk, and
// more after it, when no node has 2), then puts those 2 units back right away, and finally builds the 0x338-byte object
// (vtable 0x08CC30D0, 0x088B301C(object, a1, a2)) that out's +4 takes. v0 is that constructor's result.
namespace pool {
constexpr u32 kState = 0x08D75F5Cu;   // +0x00, +0x04 begin, +0x08 end, +0x0C sentinel next, +0x10, +0x14 list head,
                                      // +0x18 chunk units, +0x1C, +0x20 in use, +0x24 peak
constexpr u32 kOnce = 0x08D75F50u;
constexpr u32 kSentinel = 0x08D75F68u;
constexpr u32 kUnitBytes = 8u;

} // namespace pool

// --- 0x088FCCCC ---
// A shared_ptr-shaped assignment: a0's +0x28 pair is replaced. A 0x548-byte object is built (vtable 0x08CC4300, 0x088FCA30 with
// a1 / a2 and 1) and a control block {vtable 0x08CC4370, strong 1, weak 1, object} follows (0x08B62344); the pair on the stack
// {object, control} is spilled through 0x08B8E380 and swapped into the destination, the old control released. The new object's
// +4 object is locked (0x08B34888), and either a member-function pointer decoded from the pair at 0x08C8A4D8 (0x08BBC08C) is
// called on it, or (when word(lock + 0x2C) is not zero) a 0x14-byte holder {vtable 0x08CC4388, object, control, pair} is put
// into lock + 0x34 (its previous +0x38 disposed of through vtable slot 0, and +0x38 set to the once-guarded 0x08D76448). The
// lock is released (0x08B34B24) and the control block dropped twice. v0 is 1 or the last vtable call's result.
namespace shared {
constexpr u32 kObjectVtable = 0x08CC4300u;
constexpr u32 kControlVtable = 0x08CC4370u;
constexpr u32 kHolderVtable = 0x08CC4388u;
constexpr u32 kPairSource = 0x08C8A4D8u;   // {function, adjustment} the 0x08BBC08C decode starts from
constexpr u32 kOnce = 0x08D761B0u;
constexpr u32 kDeleter = 0x08D76448u;
constexpr u32 kDeleterVtable = 0x08CC43A0u;
} // namespace shared


// --- 0x08C7759C: std::basic_filebuf's underflow (the throws it reaches name it) ---
// A0's filebuf is checked (bit 3 of +0x2C set, +0x82 clear), a pending putback is folded back into the get area (+0x8C), and an
// unread byte is returned as is. With the get area exhausted, +0x90's codecvt (vtable slots 0x10 / 0x14 / 0x18 / 0x20) is used:
// 0x08B61718 reads more into the buffer (+0x94, size +0x98, indexes +0x9C / +0xA0), the conversion may grow that buffer
// (0x08B6461C / 0x08B79A88 / 0x08B79BAC / 0x08B61FC0), and the get area (+4 / +8 / +0xC) is set to the buffer with +0x81 flagged.
// A null codecvt, a partial character and a failed read end in 0x08B5A9FC / 0x08B5AA30, which do not return. v0 is the byte or
// -1.
namespace filebuf {
constexpr u32 kThrow = 0x08B5AA30u;
constexpr u32 kIncomplete = 0x08CB5CCCu;      // "basic_filebuf::underflow incomplete character in file"
constexpr u32 kInvalidSequence = 0x08CB5D04u; // "basic_filebuf::underflow invalid byte sequence in file"
constexpr u32 kReadError = 0x08CB5D3Cu;       // "basic_filebuf::underflow error reading the file"
constexpr u32 kMaxLength = 0x08CB5C90u;       // "basic_filebuf::underflow codecvt::max_length() is not valid"
constexpr u32 kNoCodecvt = 0x08CB5C90u;       // the null-codecvt path runs the same assert blocks
constexpr u32 kEof = 0xFFFFFFFFu;
} // namespace filebuf

void func_08C7759C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x28u}, {21u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u},
                                           {17u, 0x14u}});
    if ((word(rt, self + 0x2Cu) & 8u) == 0u) {
        ctx.gpr[2] = filebuf::kEof;
        return;
    }
    if (rt.memory().load8(self + 0x82u) != 0u) {
        ctx.gpr[2] = filebuf::kEof;
        return;
    }
    u32 read_pointer = word(rt, self + 8u);
    if (rt.memory().load8(self + 0x8Cu) != 0u) {
        const u32 current = word(rt, self + 4u);
        const u32 saved_position = word(rt, self + 0x84u);
        const u32 saved_end = word(rt, self + 0x88u);
        const u32 moved = (read_pointer ^ current) != 0u ? 1u : 0u;
        read_pointer = moved + saved_position;
        put(rt, self + 4u, word(rt, self + 0x78u));
        put(rt, self + 0xCu, saved_end);
        put(rt, self + 0x84u, read_pointer);
        put(rt, self + 8u, read_pointer);
        rt.memory().store8(self + 0x8Cu, 0u);
    }
    if (read_pointer < word(rt, self + 0xCu)) {
        ctx.gpr[2] = rt.memory().load8(read_pointer);
        return;
    }
    const u32 source = word(rt, self + 0x90u);
    const u32 unit = word(rt, self + 0x7Cu);
    const u32 count = unit < 2u ? 1u : unit - 1u;  // 0x08C77668, `movz v1, unit - 1, unit < 2`
    put(rt, frame.at(0u), count);
    if (source == 0u) {
        call_set(rt, ctx, 0x08B5A9FCu, {unit - 1u});
        call_set(rt, ctx, filebuf::kThrow, {filebuf::kNoCodecvt});
        call_set(rt, ctx, filebuf::kThrow, {filebuf::kReadError});
        return;  // the original's three calls do not return
    }
    u32 status = 0u;     // s3: 0 none, 1 a partial character, 2 an invalid byte sequence, 3 consumed
    u32 wrote_eof = 0u;  // s4's later use
    u32 excess = 0u;     // s2
    // The shared no-data tail: the get area goes back to the buffer start; a partial character throws instead of returning eof.
    const auto reset = [&](u32 code) {
        const u32 base = word(rt, self + 0x78u);
        rt.memory().store8(self + 0x81u, 0u);
        put(rt, self + 0xCu, base);
        put(rt, self + 4u, base);
        put(rt, self + 8u, base);
        put(rt, self + 0x14u, 0u);
        put(rt, self + 0x10u, 0u);
        put(rt, self + 0x18u, 0u);
        if (code != 1u) {
            ctx.gpr[2] = filebuf::kEof;
            return;
        }
        call_set(rt, ctx, filebuf::kThrow, {filebuf::kIncomplete});
    };
    const auto throw_status = [&](u32 code) {
        if (code == 2u) {
            call_set(rt, ctx, filebuf::kThrow, {filebuf::kInvalidSequence});
            return;
        }
        call_set(rt, ctx, filebuf::kThrow, {filebuf::kReadError});
    };
    // 0x08C77850: the get area takes `produced` bytes from the buffer; a non-positive count either resets or throws.
    const auto set_area = [&](u32 produced) {
        if (static_cast<s32>(produced) <= 0) {
            if (wrote_eof != 0u) {
                reset(status);
                return;
            }
            throw_status(status);
            return;
        }
        const u32 base = word(rt, self + 0x78u);
        if ((word(rt, self + 0x2Cu) & 8u) != 0u) {
            put(rt, self + 0xCu, base + produced);
            put(rt, self + 4u, base);
            put(rt, self + 8u, base);
        } else {
            put(rt, self + 0xCu, base);
            put(rt, self + 4u, base);
            put(rt, self + 8u, base);
        }
        rt.memory().store8(self + 0x81u, 1u);
        put(rt, self + 0x14u, 0u);
        put(rt, self + 0x10u, 0u);
        put(rt, self + 0x18u, 0u);
        ctx.gpr[2] = rt.memory().load8(word(rt, self + 8u));
    };
    u32 converted_size;  // s4 while it holds the size the conversion needs
    u32 scaled;          // a3
    if (call_at(rt, ctx, word(rt, word(rt, source) + 0x18u), {source}) != 0u) {
        // 0x08C7768C: the pending putback is already in the buffer, so one read fills it.
        status = 0u;
        u32 produced = call_set(rt, ctx, 0x08B61718u, {self + 0x24u, word(rt, self + 4u), count});
        status = 0u;
        if (produced == 0u) {
            reset(status);
            return;
        }
        wrote_eof = 0u;
        set_area(produced);
        return;
    }
    {
        const u32 units = call_at(rt, ctx, word(rt, word(rt, source) + 0x14u), {source});
        if (static_cast<s32>(units) <= 0) {
            const u32 again = call_at(rt, ctx, word(rt, word(rt, source) + 0x20u), {source});
            converted_size = (again + count) - 1u;
            scaled = count;
        } else {
            scaled = count * units;
            converted_size = scaled;
        }
    }
    const u32 available = word(rt, self + 0xA0u) - word(rt, self + 0x9Cu);
    excess = available < scaled ? scaled - available : 0u;
    if (rt.memory().load8(self + 0x81u) != 0u) {
        u32 adjusted = 0u;
        if (available == 0u) adjusted = excess;
        if ((word(rt, self + 0xCu) ^ word(rt, self + 4u)) == 0u) excess = adjusted;
    }
    u32 carried = 0u;  // s3's use here: the bytes already in the buffer
    if (static_cast<s32>(word(rt, self + 0x98u)) < static_cast<s32>(converted_size)) {
        const u32 grown = call_set(rt, ctx, 0x08B6461Cu, {converted_size});
        if (available != 0u) {
            call_set(rt, ctx, 0x08B79A88u, {grown, word(rt, self + 0x9Cu), available});
            carried = available;
        }
        const u32 old_buffer = word(rt, self + 0x94u);
        if (old_buffer != 0u) call_set(rt, ctx, 0x08B61FC0u, {old_buffer});
        put(rt, self + 0x94u, grown);
        put(rt, self + 0x98u, converted_size);
    } else if (available != 0u) {
        call_set(rt, ctx, 0x08B79BACu, {word(rt, self + 0x94u), word(rt, self + 0x9Cu), available});
        carried = available;
    }
    u32 buffer = word(rt, self + 0x94u);
    put(rt, self + 0x60u, word(rt, self + 0x48u));
    put(rt, self + 0x64u, word(rt, self + 0x4Cu));
    put(rt, self + 0x68u, word(rt, self + 0x50u));
    put(rt, self + 0x6Cu, word(rt, self + 0x54u));
    put(rt, self + 0x70u, word(rt, self + 0x58u));
    put(rt, self + 0x74u, word(rt, self + 0x5Cu));
    put(rt, self + 0x9Cu, buffer);
    put(rt, self + 0xA0u, buffer + carried);
    status = 0u;
    wrote_eof = 0u;
    bool need_read = static_cast<s32>(excess) > 0;
    for (;;) {
        if (need_read) {
            if (static_cast<s32>(word(rt, self + 0x98u)) <
                static_cast<s32>((word(rt, self + 0xA0u) - buffer) + excess)) {
                call_set(rt, ctx, filebuf::kThrow, {filebuf::kMaxLength});
                return;  // does not return in the original
            }
            const u32 got = call_set(rt, ctx, 0x08B61718u, {self + 0x24u, word(rt, self + 0xA0u), excess});
            u32 end;
            if (got == 0u) {
                wrote_eof = 1u;
                end = word(rt, self + 0xA0u);
            } else if (got == 0xFFFFFFFFu) {
                throw_status(status);
                return;
            } else {
                end = word(rt, self + 0xA0u) + got;
            }
            put(rt, self + 0xA0u, end);
        }
        need_read = true;
        status = call_set(rt, ctx, word(rt, word(rt, source) + 0x10u),
                          {source, self + 0x48u, word(rt, self + 0x9Cu), word(rt, self + 0xA0u), self + 0x9Cu,
                           word(rt, self + 4u), word(rt, self + 4u) + count, frame.at(4u)});
        u32 consumed;
        if (status == 3u) {
            const u32 base = word(rt, self + 0x94u);
            const u32 total = word(rt, self + 0xA0u) - base;
            put(rt, frame.at(8u), total);
            consumed = count < total ? count : total;
            call_set(rt, ctx, 0x08B79A88u, {word(rt, self + 4u), base, consumed});
            put(rt, self + 0x9Cu, word(rt, self + 0x94u) + consumed);
        } else {
            consumed = word(rt, frame.at(4u)) - word(rt, self + 4u);
        }
        if (status == 2u || consumed != 0u) {
            set_area(consumed);
            return;
        }
        if (wrote_eof != 0u) {
            reset(status);
            return;
        }
        excess = 1u; // delay slot 0x08C7783C: one more byte is read on the next turn
        buffer = word(rt, self + 0x94u);
    }
}

} // namespace
} // namespace new_batch_main_251
} // namespace gt::game

#define NEWMAIN251(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_251::name, gt::ReturnKind::kind)
NEWMAIN251(0x08C7759Cu, func_08C7759C, Word);

// ---- from main-session batch 252 (draft c757722ae1a663f2f387838df0df7df3a10626bd) ----
// New batch, main session 252: five long functions (276-280 instructions) the recompiler emits and nothing had taken, written as
// structured C from `tools.disasm` (every branch target read, every delay slot read as "before the call/branch", a `bnel` / `beql`
// delay slot as "when the branch is taken"). Three of them start from the older draft in `new_batch_main_42.cpp` (commit 720e308)
// and were re-read against the asm; the object pairs, the argument registers of the pair call and the float operand order were
// corrected there.
//
// Written (registered at the end of this file): func_088C22C8 (per-frame state update), func_088FD508 (installs a counted pair and
// a delegate), func_0891ABC4 (steering floats), func_089B1874 (merges two pointer lists and writes the merged order into the
// caller's vector), func_08A2BDF0 (formats one string per entry of a 0x40-byte block into a shared object's vector and hands that
// object to the caller's out parameter).
//
// The roles below come from the accesses, not from the game: `self` is a0, `state` / `entry` / `member` a fixed object reached
// through a word, and `counted` a reference-counted object whose strong counter sits at +4 and weak one at +8 and whose vtable
// words at offsets 8 and 0xC run when a counter reaches zero (the ll / sc pairs read as a plain load and store, as
// `src/game/unsorted/hot_batch_118.cpp` does: one thread, and the sc's success flag is 1 in v0 either way). No name is claimed:
// none of these functions has evidence for one.
//
// Every call goes through `call_set` / `call_setf` (v0, v1 and f0 stay where the original's `jal` leaves them) and passes the
// argument registers the original has set at that point; the callee-saved registers are restored on the way out (SavedRegs) and
// the floating ones the original saves (f20-f25) are kept there too (SavedFloat). Frames are the original's own sizes, so the
// addresses a callee writes through (`sp + N`) land in the original's slots.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_252 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// The callee-saved registers s0-s7 / fp as they were at entry.
class SavedRegs {
public:
    explicit SavedRegs(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        saved_fp_ = ctx.gpr[30];
    }
    ~SavedRegs() {
        for (unsigned i = 0; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = saved_fp_;
    }
    SavedRegs(const SavedRegs &) = delete;
    SavedRegs &operator=(const SavedRegs &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8];
    u32 saved_fp_;
};

// A floating-point register as it was at entry (the original saves it in its frame and restores it before returning).
class SavedFloat {
public:
    SavedFloat(AllegrexContext &ctx, unsigned index) : ctx_(ctx), index_(index), saved_(ctx.fpr[index]) {}
    ~SavedFloat() { ctx_.fpr[index_] = saved_; }
    SavedFloat(const SavedFloat &) = delete;
    SavedFloat &operator=(const SavedFloat &) = delete;

private:
    AllegrexContext &ctx_;
    unsigned index_;
    float saved_;
};

// ----------------------------------------------------------------------------------------------------------------------------------------------------
// 0x088C22C8 (a0 = self): the per-frame state update. 0x088BCA5C(self) runs first; the state block at self+0x24 has a mode byte at
// +0xA5: 7 and 9 just run 0x088BD0C4(self, 0.0) and return its answer. With the byte at word(self+8)+3 set the object is ended
// (a value of 2 runs 0x088C4BB0(self)). Otherwise the mode picks the work: mode 0 asks the member at self+0x1C for index 7 and
// reports a different answer through 0x088BF94C; modes 1/2/4/5 look the entry up with 0x088DF13C(word(self+12), word(self+16)),
// and an entry whose byte +0x25 is set (or the state's halfword +2 having bit 1) runs a 3-or-7 sequence of the member's virtual
// words 0x18 / 0x24 reporting through 0x088BF94C and 0x088BF978, while a clear one raises byte +0x52 to 0x78, sets bit 1 of the
// halfword and drives the same words. Then 0x088BEC3C(self) (its f0 kept in f21) clears bit 0 of word(self+0x2C) when the state
// byte +0x12 is set, 0x088BC21C(self) runs, four lane records (0x0894268C(word(self+4), lane, byte at lane record +0xE9)) are
// summed, and the ratio (float at word(self+8)+0x720 over a quarter of that sum, absolute) goes through 0x088BFE70 /
// 0x088C0738 / 0x088C10B0 / 0x088BE248 / 0x088BC000 / 0x088C12B0. v0 is the last call's, or 4 / 0 on the two early exits.

// ----------------------------------------------------------------------------------------------------------------------------------------------------
// 0x088FD508 (a0 = self, a1 = source, a2 = other): installs a new counted pair, the same shape as 0x088FD0F0
// (`hot_batch_118.cpp`) with the pair built from source / other. 0x089624FC(source, source, other) decides first (zero returns
// 0, a null a2 returns its answer); the object at a2 answers virtual word 0x38, and two -1 words return 0. A 0x548-byte object is
// allocated (0x08B62344), constructed with 0x088FCA30(object, source, other, 0) and given the vtable 0x08CC51A8; a 0x10-byte
// holder takes 0x08CC51B8 and the counts 1 / 1 with the object at +0xC, and 0x08B8E380(sp+4, object, object, 1) runs on it. The
// pair at self+0x10 / +0x14 is replaced (the previous holder released through its counted vtable words 8 / 0xC), the global pair
// 0x08C8A4E8 goes through 0x08BBC08C, the new object's owner word at +4 is locked (0x08B34888) and read at +0x2C: not zero
// inserts a 0x14-byte node 0x08CC51D0 into the owner's 0x34 / 0x38 list (a guarded static 0x08CC51E8 at 0x08D76498 built under
// the byte 0x08D761B8) and releases the holder; zero invokes the delegate pair (bit 0 of the second word selects a virtual slot)
// with the object and the second word's half as the this adjustment. The owner is unlocked (0x08B34B24) and the holder released
// (the second time as a doubled release). v0 = 1 at the end, 0 on the early exits.

// ----------------------------------------------------------------------------------------------------------------------------------------------------
// 0x0891ABC4 (a0 = self, a1 = other): the steering update. The float holder at self+0x1F8 answers three values (0x0891A698,
// 0x0891A874, 0x0891A864). With the kind word at self+0x1FC equal to 1, 3 or 4 the controller from 0x089260F4(self) is asked for
// four floats (its virtual word 0x30 with 0 / 4 / 8) and seven indices (word 0x28 with 0x19, 0x1A, 1, 2, 3, 4, 8): the flags fold
// into the two accumulators (+-1 and the byte at holder+0x29 picking -2.0 / 0.7 or -0.2 / 0.2), indices 0x19 / 0x1A pass the
// accumulator through 0x08B66684, the last index / 1.0 is written at holder+0x29, the third float scaled by 0x3C8EFA35 (degrees to
// radians) joins f23, and the sum goes to float(self+0x200). Kind 2 skips all that. Any other kind takes the other branch: the
// holder's float at self+0x200 is fed to 0x088D2BC8(word(other+0x61C)) and stored back (the store sits in the call's delay slot),
// 0x088DA460(other) is compared with the first accumulator and the accumulator moves by 0x088DA460's answer (subtracting under a
// half of it), then relaxes toward the stored value by the factor at self+0x204. Both branches end with 0x0891A6A0(holder, f21,
// f22) / 0x0891A87C(holder, f23) and 0x0891A884(holder, f12, f13, f14) with the constants kind 3 and 4 pick, the other object
// stored at holder+8, 0x0892632C(holder, self+0x10), and 0x08B4A774(self+0x1E4, self+0x10, sp) with a {0, 0, 0, 1.0} record;
// v0 is that last call's.

// ----------------------------------------------------------------------------------------------------------------------------------------------------
// 0x089B1874 (a0 = passed on, a1 = list, a2 = key, a3 = source): collects the elements of `source` that do not have bit 7 of
// word(element+0x60), merges them with a locked copy of `list` into a 8-byte-per-item array (element, rank) whose ranks are split
// at `key`: the elements of the copy up to and including `key` keep their positions 0.., the `key` one records the boundary, and
// the collected elements plus the rest of the copy get the ranks from there on. The array goes through 0x08BF9240 (fill) and
// 0x08BF933C (the ordered container), each collected element's virtual slot 0x160 runs with a1 = a0, and the container's rank
// fields are copied back into `list`'s array, which was resized to the merged count (0x08BF9B6C erase or 0x08BFB68C fill). The
// lock is released (0x08B3457C), the temporaries are destroyed and freed. v0 is the last free's answer, or 0 when there was
// nothing to free.

// ----------------------------------------------------------------------------------------------------------------------------------------------------
// 0x08A2BDF0 (a0 = out): formats one string per entry of the block the first import call fills, keeps them in a vector of the
// shared object built at fp+0x2C (0x08A98A70) and hands that object to `out` (0x08A5BAD8). 0x08C7A8F0(fp+0x30, 0x40, fp+0x28)
// fills a 0x40-byte block and its count (a negative answer ends the function); `count` empty strings are default-constructed on
// a variable-length stack array (`subu $sp, $sp, $v1`, `(((count - 1) << 2) + 0x22) & ~0xF`, the base kept in $s3). Per entry:
// 0x08C7A8F8(entry, info = fp+0x70 with its size word 0x60, fp+0x28) fills a 0x60-byte info block (a negative answer ends the
// loop and skips the copy-out), nine (format, value) pairs go through 0x08A6BBE8 (assign from a literal) and 0x08A85B1C (build a
// temporary from a value at temps fp+0x24 down to fp+4; each temporary is copied onto the answer when that is not the temporary
// itself and destroyed), and the last temporary at fp is 0x08A76ABC'd into the vector at object+0x14 (grow with 0x08B8A03C when
// the next slot equals the limit) and destroyed. Afterwards the object is copied out, the stack strings are destroyed from the
// last one down to the base (0x08A5B9EC), and the object at fp+0x2C is destroyed last: v0 is that call's answer.
// The 0x40-byte block is an output (`a1` is its size), so nothing here reads it before 0x08C7A8F0 writes it.

} // namespace
} // namespace new_batch_main_252
} // namespace gt::game

#define NEW252(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_252::name, gt::ReturnKind::kind)

