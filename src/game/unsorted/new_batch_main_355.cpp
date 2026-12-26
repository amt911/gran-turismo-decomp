// ---- from main-session batch 311 (draft d6a6dbe39939a9ad4189b2014088b13002f46ee3) ----
// New batch, main session 311: two large functions written by hand from `tools.disasm` as structured C. This is a
// draft batch: the synthetic gate could not compare these before (their inputs fault in the scenes), so the per-address
// input shapes that ship with this batch (reg:a0=struct:SIZE field:+OFF=ptr|int:LO..HI, see host/synth_case.hpp) matter
// as much as the code. Nothing here is verified yet.
//
// The audits: frame_audit reports 0 wrong; literal_check and arg_reads are clean; sp_loads lists seven loads of
// s0/s1/s4 from the frame at an offset they were not saved to — they are this code's own locals (+0x20, +0x34, +0x38),
// modelled as `word(rt, frame.at(..))` and as the two range locals respectively, not callee-saved reloads.
//
// Both functions keep the original's memory layout: the 0x1C-byte list nodes of the first one and the 0x1C0-byte
// display-list objects of the second are guest memory the callees read back, so every store is modelled where the asm
// makes it (including the stores in a delay slot, which happen before the branch or call they belong to).
#include "gt/fpu.hpp"
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_311 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 holds its result (the batch files' convention).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A guest call that leaves v0 / v1 / f0 as the callee left them (the 64-bit results and the float getters).
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
} // namespace
} // namespace new_batch_main_311
} // namespace gt::game

#define NEW311(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_311::name, gt::ReturnKind::kind)

// ---- from main-session batch 312 (draft 052ee73bbc4b81a647bd616e43a746f3ea9cb41e) ----
// Main-session batch 312: two functions the gate has never compared with useful inputs, written from tools.disasm
// (structured C, named locals; G[n] only at the call boundary). Their inputs need shapes the arena cannot build on
// its own: /tmp/claude-1000/shapes_main312.txt. Before registering: the four audits (frame_audit, literal_check,
// sp_loads, arg_reads) and the synthetic gate.
//
// Audit notes (2026-11-22): frame_audit 0 wrong; literal_check 0 missing; sp_loads lists the two `lw $s2, 0x20/0x50($sp)`
// of func_08B3D4B8, which are not saved-register reloads but the list head and the map's leftmost — both modelled as
// `word(rt, frame.at(0x20u / 0x50u))`; arg_reads (run over a copy with `call`→`call_set`) lists six calls whose callee
// reads a2/t0/t2/t3 first in text order while the code initialises them on every path before the read (func_08B37E30
// sets a2/t0 at 0x08B38048/0x08B38038, func_08C51058 and func_08C50F00 set t0 right before their byte loops, and
// func_08C518D4 sets t2/t3 at 0x08C51938/0x08C51A38) — verified by reading each callee's head, not passed.
#include "decomp_registry.hpp"
#include "guest_call.hpp"
#include "gt/game/hot_common.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_312 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using Runtime = psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A call whose v1 and f0 the caller reads too (the original's 64-bit by-value struct returns land there).
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The signed index split the original computes by hand: byte = index / 8 truncated toward zero, bit = index - 8 * byte
// (an `sllv` / `srav` amount, so only its low five bits count).
struct BitAt {
    u32 byte;
    u32 amount;
};
// The map's key comparison, as the original inlines it (the key_comp of std::map<std::pair<u8, std::string>, …>): the
// kind byte, then the string length, then two byte walks. `Before` inserts at the lower bound; `Assign` takes the node
// the lower bound already has (the original writes the value into it).
enum class KeyOrder { Before, Assign };
// 0x08B3D4B8 (a0 = the listener table): rebuilds the table's index for every entry that is free. v0 = the index
// func_08B37E30 answered for the table's own bitset (0x08D694E4 = the bit count, a global the callees read).
//
// Frame (0xA0): 0x18 {bitset pointer, byte count}, 0x20 a list 0x08B3CA7C fills (head at 0x20, tail 0x24), 0x28 the
// map key {kind byte, text pointer, length}, 0x34 a copy of that key for the insert, 0x44 the map (header at +4:
// colour 0x48, root 0x4C, left 0x50, right 0x54, count 0x58), 0x60 the entry, 0x64 the answer. The list's nodes carry
// {next +0, kind +8, first +0xC, second +0x10, text {pointer +0x14, length +0x18}}; the map's nodes carry the kind byte
// at +0x10, the key text at +0x14 / length at +0x18 and the value object at +0x1C.

// 0x0891B7D0 (a0 = the driver state, a1 = the transform): the per-frame orientation update. v0 = the last
// func_08B4A774's result.
//
// The frame is 0x2E0 and the callees take addresses of its blocks, so every block is written where the original writes
// it: the vectors at 0x3C..0xBC, the matrices at 0x1A0 / 0x1C0 / 0x200 / 0x240, the pointer pairs the by-value struct
// returns land in (0x00..0x30, 0x280/0x284), the quaternions at 0x148 and 0x158, and the small temporaries between.

} // namespace
} // namespace new_batch_main_312
} // namespace gt::game

#define NEW312(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_312::name, gt::ReturnKind::kind)

// ---- from main-session batch 314 (draft d8397dee3d862447e3f11570eb66d3eb6eeb5839) ----
// New batch 314 (main session): the two byte-identical copies of the library's integer reader,
// func_08C6B8FC and func_08C6C56C (740 instructions each, the same body with its own branch
// displacements and nothing else; a third copy sits at 0x08C6AC7C and is left for its own batch).
// Written by hand from `tools/disasm` as structured C. A draft batch, not yet verified by the
// differential gate.
//
// What the asm shows, and why this is `std::num_get<char, std::istreambuf_iterator<char> >::
// _M_extract_int<unsigned 32-bit>` (a statically linked piece of the C++ library, not game code):
//   - `func_08B5C2B0(0x08D77484)` is the facet-id lookup (`numpunct<char>::id`); `word(a3 + 0x6C)`
//     is the locale's `_Impl` and `word(impl + 0xC)` its cache array. A null slot gets a fresh
//     0x68-byte cache: vtable 0x08CDBAD8, the fields zeroed, filled by 0x08C661C4(locale) and
//     installed by 0x08B5C2F8(cache, index), then the slot is read again.
//   - That cache is `__numpunct_cache<char>`: +8/+0xC `_M_grouping` and its size, +0x10
//     `_M_use_grouping`, +0x24 `_M_decimal_point`, +0x25 `_M_thousands_sep`, +0x4A `_M_atoms_in`
//     ("-+xX0123456789abcdefABCDEF", 26 chars: +4 is '0', +2 'x', +3 'X', +1 '+', +22 the end used
//     as the hex digit count) and +0x64 `_M_allocated`.
//   - `word(a3 + 0xC) & 0x4A` is the stream's basefield (dec 2, hex 8, oct 0x40); `0xFFFFFFFF /
//     base` is the overflow limit; 0x08B79998 is `char_traits::find` over the atoms, 0x08B60568 is
//     `std::__verify_grouping`; the COW string at sp+4 collects one `(char)__sep_pos` per group,
//     grown by 0x08C75840 and released through 0x08B60804 / 0x08C74884.
//   - The returned pair is the advanced `__beg` iterator {_M_sbuf, _M_c} -- a 2-word
//     istreambuf_iterator in this build, so v0/v1 carry it (DoubleWord) -- and the iostate gets
//     failbit 4 and eofbit 2. Arguments: a1/a2 point at the caller's __beg/__end, a3 at the stream
//     object, t0 at the iostate, t1 at the result.
// The iterator is walked exactly as the asm does it, including libstdc++ 4.0's `equal()`: it asks
// both sides' `_M_at_eof()` (each of which reads and caches through `_M_get()`) and answers true
// when both are at eof *or* when neither is.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_314 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using s8 = std::int8_t;
using u8 = std::uint8_t;

// A guest call; afterwards v0 holds its result (the batch files' convention).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The guest's std::istreambuf_iterator<char>: the streambuf pointer and the cached int_type
// character, 0xFFFFFFFF while nothing was read yet and after end of stream (asm: lw a1/a2 pairs,
// every `lbu`/`sgetc` below feeds the second word).
struct Iterator {
    u32 stream;
    u32 character;
};

} // namespace

} // namespace new_batch_main_314
} // namespace gt::game

#define NEW314(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_314::name, gt::ReturnKind::kind)

// ---- from main-session batch 318 (draft 00fb2d8bf4df156b89e29c9e9d37819f700d54e9) ----
// New batch main 318: functions never drafted, written by hand from `tools.disasm`.
// Delay slots are read as "before the branch / call": a value computed in a `jal` delay slot is computed from what the
// registers held *before* the call, and a `bc1tl` / `bnel` style delay only runs on the path that takes the branch.
// The argument registers each callee reads are the ones the original sets before the `jal`; float arguments go in
// $f12..$f15. `v0` ends where the asm leaves it on every path. No names: none has evidence beyond the access shapes in
// the comments.
//
// 0x08944AAC (717 instructions, six argument pointers, twelve callee-saved float registers): the float physics of one
// suspension corner. It builds two per-side records (a lookup plus a scaled sample), counts the object's entries at
// +0x170 and, per entry, deepens a distance over three substeps (min with a threshold), keeps the largest, then runs a
// second three-step pass over the two sides' lateral values and writes five clamped outputs. Branches the compared
// cases may not take (each read against the asm): the `word(+0x18) != 2` halves and the `word(+0x1C) != 2` zeroing,
// which the object's own data always sends the other way, and the `word(+0x18) != 2` branch of the two-side pass.
//
// 0x08BB515C (765 instructions): the class-record allocator of the pool whose state block is 0x08D75F5C (guard byte
// 0x08D75F50). It finds or creates the 0x14-byte class record for the (key, value) pair in the holder at
// func_08BB1F48() (+0x24 the map, +0x30 the current record), grows the record's chunk when its free list is empty
// (func_08B2B4D8 / func_08BB13D4, the byte size and the record stride from the record's +0x10 / +0x14), links the
// chunk's records and returns the first one in *a0. The block-insert half appears three times (the two class records
// and the holder); it is one helper here, called with the site's own scratch slots.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_318 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call whose v0 / v1 / f0 become the caller's registers, as after the `jal`: a callee that never writes v0
// hands the previous one on to the code after it.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// 0x08944AAC (a0 = object, a1..t1 = five float outputs): see the file header. Outputs: at +0 the object+0x1360 ratio
// against 100/3 and 200/3, then four drops clamped to [0, 1]; v0 returns the last output pointer.

} // namespace
} // namespace new_batch_main_318
} // namespace gt::game

#define NEW318(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_318::name, gt::ReturnKind::kind)

// ---- from main-session batch 333 (draft af28808d41a13b178f2b799504b3203fbddb06c2) ----
// Main-session batch 333: a state-machine method written from `tools.disasm` (structured C, not an emitter draft).
//
// 0x08BD8780 is a virtual method of the 0x16C-byte state object built by func_0890A188 (its slot at +0x30 is this
// function; the object's own vtable is 0x08CC5588). `this` at +0 holds a vtable and +4 holds a state word the method
// dispatches on: 0 processes one step, 0xF5 advances a prepared frame and 0x144 retries it; any other value returns.
// The body is dominated by the standard library's refcounted strings (COW rep 12 bytes before the data, empty rep
// 0x08D75298) and shared objects (use count at +4, weak count at +8, virtual slots 8 and 0xC), plus the object's
// shared_ptr members at 0x20, 0x40, 0x44, 0x140, 0x148, 0x150, 0x15C, 0x164 and 0x168. The recurring blocks are
// modelled with the helpers below (single-threaded ll/sc == plain load/store; the harness never preempts inside one).
//
// DRAFT: not gate-verified. Branches reached only through the game's own states are transcribed from the asm but
// were not exercised yet; the `call` delay-slot results are captured before the call that follows them, as the asm does.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_333 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// A guest call whose v0 stays in the context like the original's (a callee that writes no v0 hands the previous one on).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const u32 result = call_guest(rt, ctx, target, arguments);
    ctx.gpr[2] = result;
    return result;
}

// 0x08BD8780 (a0 = the state object): one dispatch step of a 0x16C-byte state machine. It copies the object's
// {+0x20, +0x24} shared_ptr into a local, calls the object's virtual slot 3 with the local, then dispatches on the
// state word at +4: 0 runs the next step (a flag at +0x158 and a string/shared pair decide whether it schedules a
// callback or reports a shared object), 0xF5 advances a prepared frame through the graphics library, 0x144 retries a
// callback, anything else returns. Every exit releases the local copy's control block.
} // namespace
} // namespace new_batch_main_333
} // namespace gt::game

#define MAIN333(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_333::name, gt::ReturnKind::kind)

// ---- from main-session batch 340 (draft 5328deaac51fb8e8493c8916d1a5f3f51b9632e6) ----
// New batch main 340: functions of the main session drafted from `tools.disasm` (structured C, no emitter bodies).
// 0x0893F088 is the engine / gearbox torque model one step of the car update calls (its caller func_0895C394 in batch 123
// takes f0 as the engine torque). It was never verified: the routes reach it only through that drivetrain step and the
// synthetic generator needs a0's +8 / +0xC to be pointers (see the shapes line 0x0893F088), so the draft is written to be
// comparable by synthetic cases (the shapes file lays out a0's +8 / +0xC as pointers). Reading aids used: Ghidra's
// pseudo-C (never pasted) cross-checked against the asm, branch-likely nullification included.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_340 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose results stay in the registers like the original's.
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
// 0x0893F088 (a0 = car): the engine torque and rev model for one step. settings = car+8 (per-axle final drive +0x5FC,
// gear ratios +0x58 of the drivetrain, throttle +0x534, engine-brake band +0x538, launch band +0x530, band limit +0x57C,
// clutch byte +0x5F8, an enable byte +0xD, engine speed +0x590, clutch torque +0x5C4, rev-model gate +0x5EC, dash speed
// +0x778, dash value +0x77C, state byte +0x780 and shift state +0x781); state = car+0xC (idle rpm half +0x23E, mode byte
// +0x282); drivetrain = state+0x270 (driven axle byte +2, model byte +0x12, gear ratios +0x58). dt = func_0895549C(car).
// The torque is the launch-clutch model (curves 0x08CDDF9C / 0x08CDDF48 over the crawl speed), func_0893ECC4(car, ratio),
// the clutch curve 0x08CDDF3C and the engine curve 0x08CDE010 / 0x08CDDFCC, scaled by func_089491A0(car, pedal). Returns
// f0 = torque (f26) + hold (f22). Ghidra reads the flow the same way; the `|` stores are the flag byte +0x780.
} // namespace
} // namespace new_batch_main_340
} // namespace gt::game

// func_0893F088 returns f0 (torque + hold); the routes reach it only through func_0895C394, so the synthetic gate is its
// first comparison.

