// ---- from main-session batch 241 (draft b5be033bc21c0daa2b412f4f80a30042ef324618) ----
// New batch main-241 (draft, unverified): functions the gate could not run with useful inputs. Structured C written from
// `tools.disasm`; the two old drafts (0889AD18 from hot_batch_97, 08AC9CC8 from hot_batch_115) were re-read against the
// asm and copied here, the other four are new. Input shapes: /tmp/claude-1000/shapes_main241.txt (for merging into
// config/synth_shapes.txt). Before registering: the four audits (frame_audit, literal_check, sp_loads, arg_reads) and
// the synthetic gate; drop what never compares.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_241 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 / v1 / f0 hold the callee's results, as after the original's `jal`.
// The argument registers are written into the caller context too, as the original sets them before the jal.
GuestResult callf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                  std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float value : floats) {
        if (freg <= 15u) ctx.fpr[freg++] = value;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return callf(rt, ctx, target, arguments).v0;
}
// A `jalr` through a vtable slot: the callee starts with v0 = its own address.
GuestResult call_slot(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = target;
    return callf(rt, ctx, target, arguments);
}
// A call with the argument registers set as the original sets them before the jal (a0-a3, t0-t3, in order).
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    return callf(rt, ctx, target, arguments).v0;
}
GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> floats) {
    return callf(rt, ctx, target, arguments, floats);
}
u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// $f20 / $f21 are callee-saved; the originals save and restore them.
struct SavedFloats {
    AllegrexContext &ctx;
    float f20;
    float f21;
    explicit SavedFloats(AllegrexContext &c) : ctx(c), f20(c.fpr[20]), f21(c.fpr[21]) {}
    ~SavedFloats() {
        ctx.fpr[20] = f20;
        ctx.fpr[21] = f21;
    }
};

// 0x08B43014(self, a1, a2, a3, t0, t1, t2, t3): finds or takes a slot in the 0x80-entry table at self+0x454 and links a
// new node (the block 08B2CB18 returns for self+0xCC) into the intrusive list. Returns -1 when a query fails or the new
// slot holds a node, else the node index 08B42204 answered.

// 0x08A930E8(self, a1, a2, a3): when the list header a3 points at itself, rebuilds the string keyed object at
// self+0x38: a temporary name from 08A6972C is looked up in a2 (08BFE7D0), the pair is moved or a new element is built,
// and the found/made object is recorded in the list through 08A924F0 / 08A91A38. Otherwise it walks the list a3 and
// rebuilds the object through 08B85EB8, 08B36170 and the virtual at +0x11C. The many stack temporaries are libstdc++
// strings and the list node; only the addresses the callees take matter.

} // namespace
} // namespace new_batch_main_241
} // namespace gt::game

#define NEWMAIN241(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_241::name, gt::ReturnKind::kind)

// ---- from main-session batch 242 (draft 364b63d4116a2d5a2ee4381cb06964c2cd8ed6ea) ----
// New batch, main session 242: seven functions the recompiler emitted that no src/ file defines or registers. Written
// by hand from `tools/disasm` as structured C; a draft batch, not verified by the differential gate.
//
// Shapes: two walks over an intrusive list of nodes (0x08A91AEC, 0x089EB244) that hand each element to a virtual; a
// strip builder over a table of 24-byte records (0x088C9C08); a straight-line slice of a 3D transform (0x088ACFD8); the
// same binary subdivision written twice (0x08901DB8 / 0x089041C8, byte-table offset 0x98 vs 0x80 and a different
// delegate); and a UMD read loop (0x08B14188) whose imports are the unresolved `scesupPreAcc` stubs.
//
// The delay slot of a `jal` runs BEFORE the call, so values a call leaves for the next instruction are read after it and
// values stored in its delay slot are the pre-call ones. v0 (and v1 / f0 where a caller could read them) is left as the
// original leaves it on every path: the call helpers below keep v0 / v1 / f0 of the callee, which is what a callee that
// never writes v0 hands on. Guest memory only through the helpers; locals are named and typed as the asm shows them.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_242 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u8 = std::uint8_t;

// A guest call as the compiler issues it: v0 / v1 / f0 keep the callee's values afterwards, and the argument registers
// the original sets before the `jal` are written to the context, so a callee that reads one the call does not pass sees
// the value the original had.
GuestResult call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                     std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : floats) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// -------------------------------------------------------------------------------------------------------------------
// 0x08A91AEC (a0 = object, a1 = handed to every visitor): walks word(a0 + 0x14)'s chain, asks each node's object about
// the object's own word +0x14 and either dispatches it through vtable slot 0x28 or looks the pair up in a map and runs
// the mapped visitor's slot 0x28. The chain is advanced with 0x08B5F100 until it hands back the node at sp + 0x34.

// -------------------------------------------------------------------------------------------------------------------
// 0x089EB244 (a0 = object, a1 = handed to the callbacks): takes the lock at 0x08CF575C, reads the two indices at +0x19C
// / +0x1A0 (publishing the first, or -1 when they are equal), and for index 0x19C calls 0x089E7700 first and otherwise a
// run of 0x089E75AC / 0x089E7020 / 0x089E7520 / 0x089E7340. When +0x188 (index 0x19C) or +0x18C (index 0x1A0) is set it
// builds a temporary list on the frame and runs the object's slot 0xCC over it (two or three entries, a3 = the list).

// -------------------------------------------------------------------------------------------------------------------
// 0x088C9C08 (a0 = the row container, a1 = handed to 0x08AF26F0): for every row (word +0x28 of them) and both bands
// (+0x1F8 apart) builds 20 quads over the 24-byte records at +0xAB0 + row * 0x3F0, each quad two 0x30-byte vertices
// with the packed colour (alpha 0 on the first vertex of band 0, 204 otherwise).

// -------------------------------------------------------------------------------------------------------------------
// -------------------------------------------------------------------------------------------------------------------

// -------------------------------------------------------------------------------------------------------------------
// 0x08B14188 (a0 = the reader object): a UMD read loop. Takes the handle at 0x08CB4BA0, seeks to +0x254, then reads
// +0x20000-byte chunks through 0x08B33D3C while the 64-bit byte counter lasts, advancing the offset at +0x274 and the
// state at +0x278 (0 = running, 1 = +0x27C asked to stop, 2 = a step failed). The imports are the unresolved
// `scesupPreAcc` stubs at 0x08C7B208 / 0x08C7B210 / 0x08C7B218 / 0x08C7B228 / 0x08C7B230 / 0x08C7B238.

} // namespace
} // namespace new_batch_main_242
} // namespace gt::game

#define NEW242(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_242::name, gt::ReturnKind::kind)

// ---- from main-session batch 243 (draft 0ccc3211a6ec2c4de5d5a4b75d80f2c6ff299e29) ----
// New batch main 243 (main session): functions called by code already in src/ but never written by hand,
// so no route could compare them with useful inputs. Written as structured C from `tools/disasm`; this is
// a draft batch, unverified until the differential gate runs it.
//
// Skipped: 0x08C677D4 (the printf-style formatter: it lowers `sp` by a run-time amount for the argument
// buffer and its return path hands the stack pointer back through $fp, so its frame cannot be written as
// a plain GuestFrame without modelling that alloca; left for a dedicated pass).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_243 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A guest call that leaves v0 / v1 / f0 as the callee left them (a callee that never sets v0 hands the
// previous one on to the code after it).
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The same with float arguments ($f12-f$f15).
GuestResult call_keepf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                       std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// A guest call with the argument registers set like the original (a0-a3, t0-t3) and the float registers
// $f12-$f15; v0 / v1 / f0 stay as the callee left them.
GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    return call_keepf(rt, ctx, target, arguments, float_arguments);
}

u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// --- 0x08AC8110 ---
// The stream driver's run loop: set the reader up (08B0C99C / 08B0C650), start the two callbacks
// (08AC79B0 over 08B2E314/08B2E134), then pump 08AC7508 / 08AC7488 / 08AC7384 until 0x566 clears or the
// 0x564 flag ends it. The teardown releases 0x570, 0x5BC and the stream; the final block releases 0x574
// and 0x598 and sets 0x569.

// --- 0x088C2A9C ---
// The per-frame state machine of a track/camera object: self+4 holds two words and self+0x24 the state
// object (its +2 halfword is the flag word, +0xA5 the state). The state picks one of the ten handlers,
// which run the object's virtuals (slots 0x14 / 0x48 / 0x4C) and the 088BF978 callback; everything ends
// by clearing flag bits 4 and 6, storing the state back and returning the new flags.

} // namespace
} // namespace new_batch_main_243
} // namespace gt::game

#define MAIN243(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_243::name, gt::ReturnKind::kind)

// ---- from main-session batch 244 (draft f9f2e9d77205a2bb7970508fcce05791c97974b2) ----
// New batch 244 (main session): functions the recompiler emitted that no src/ file defines or registers,
// written by hand from `tools/disasm` as structured C. A draft batch: nothing here is verified yet, and the
// input shapes its synthetic cases need were written next to the batch (one line per address), not committed.
//
// The helpers below cover the shapes this batch repeats: a guest call that leaves v0/v1/f0 as the callee left
// them (several paths test the *integer* result of a float helper), the virtual call the compiler writes, and
// the "unexpected null" check (a null jumps over a call to func_08A5BB7C with the message, then the code goes on
// with the null).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_244 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 / v1 / f0 hold what the callee returned, as after the `jal`.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The same with the argument registers set like the original sets them before the `jal` (a0-a3, t0-t3 in order)
// and the float arguments in f12-f15: what the callee is not given stays as the caller had it.
GuestResult call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                     std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float value : floats) {
        if (freg <= 15u) ctx.fpr[freg++] = value;
    }
    return call_keep(rt, ctx, target, arguments, floats);
}
// The null check the original compiles as "branch over a call to the null-message printer"; the code then goes on
// with the null (the printer throws in the release build, this is the debug shape).
u32 checked(Runtime &rt, AllegrexContext &ctx, u32 pointer, u32 message) {
    if (pointer == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {message});
    return pointer;
}
// Destructor of the value-object library the batch uses: func_08A5B9EC(object).
constexpr u32 kDestroy = 0x08A5B9ECu;

// The element count of a begin/end pair as the asm computes it: `subu`, `sra 2`, then compared unsigned.
u32 element_count(u32 begin, u32 end) { return static_cast<u32>(static_cast<s32>(end - begin) >> 2); }

// f20, f21 and f22 are callee-saved: the original restores them from its frame on every exit.
struct SavedFloats {
    AllegrexContext &ctx;
    float f20, f21, f22;
    explicit SavedFloats(AllegrexContext &c) : ctx(c), f20(c.fpr[20]), f21(c.fpr[21]), f22(c.fpr[22]) {}
    ~SavedFloats() {
        ctx.fpr[20] = f20;
        ctx.fpr[21] = f21;
        ctx.fpr[22] = f22;
    }
};

// --- batch ---

// 0x0891E5BC (out = a0, target = a1, pose = a2, index = a3): with two objects looked up at `index` and the next
// stride in the pose's list, builds a matrix from their virtual +0x38 / +0x3C vectors, turns it with the +0x20..
// +0x28 floats, prints it with a 4x4 frame at sp + 0x80 and classifies target->+0x218 into target->+0x224 (1/0/3/2
// above 5, above 0, below -5, below 0), then scales by min(target->+0x218 / 30, 1) (unused) and hands the
// state's 0x48-byte table row (0x08CF213C + state * 72) to func_0891E2A8(out, target, row). Returns out; a
// missing object stores 0 first and still reaches the table.

// 0x08A54B50 (out = a0, source = a1, context = a2): builds a value object into `out` (returned). With
// source->+0x58 set: an offset s1 = context->+0x1C (or the +0xC of context->+0x18 when that is zero), the owner
// context->+0x14's virtual slot 0x120 gives a length and func_08A950D0(sp + 0x20, s1, length, 16) a record whose
// slots 0xDC / 0xD8 give two numbers; a 24-byte block (func_08A5BC20) is filled by func_08A56018, wrapped
// (func_08A5BAB8, func_08A52AA8) and func_08A57B54(sp + 0x10, sp + 0x18, sp + 0x1C, first) builds the value,
// taken by func_08A56974 and assigned to out (func_08A76ABC). With the byte clear: for every node of source's
// circular list (from source->+0x44 to the sentinel source + 0x3C, step func_08B5F16C) a 24-byte object
// (func_08A76ACC, vtable 0x08CB6B88, func_08A6972C copying node->+0x10) joins out's value list through
// func_08A57B54 / virtual slots 0xF0 and 0xA0. Temporaries are destroyed on the way out.

// 0x08AB73CC (self = a0, writer = a1): a debug dump of `self`. With self->+0x10 set: func_08AB7054(sp + 0x14, self)
// and func_08AB7004(sp + 0x10, self) produce two strings, printed through func_08A767EC(writer, 0x08CB42B0, sp + 0x14,
// sp + 0x10) and released; when self's vector at +0x14 is non-empty, each element (checked against 0x08CB4274) gets
// its virtual slot 0x18 called with the writer, wrapped in func_08A768CC / func_08A768E0. With the byte clear: a
// vector at sp + 0x18 is filled by func_08AB70A4(self); each element is converted twice (func_08AAE2D4,
// func_08AAE224) into strings that are printed (0x08CB42C4) and released, then self's +0x14 vector is walked the same
// way, then one (func_08A768E0, func_08A767EC 0x08CB42C0) pair is printed per vector element and the vector is
// destroyed. v0 is the last call's result (the vector's word count on the destroy-the-empty-vector path).

// 0x088D13E0 (holder = a0, param1 = a1, context = a2, object = a3): a per-object state machine. scene =
// func_088DCD28(context), count = scene's slot 0x8C, list = context->+0x14C's slot 0x2C; list's slots 0x34 / 0x3C /
// 0x40 fill three words at sp + 0, +4, +8 which func_088FB0C8 turns into angles; scene's slot 0x94 decides `inside`
// (how many indices answer non-zero) and the two func_088FB100 results at f22 / f21. The switch on holder->+0x54
// (table 0x08C89E94, 7 entries: 0x088D1570, 0x088D1720, 0x088D168C, 0x088D16FC, 0x088D1708, 0x088D172C twice;
// anything above 6 takes case 0 with v0 = 0): state 1 -> 2, state 3 -> 4, state 4 -> 2 when func_088D0F38 fails,
// states 5/6 -> 0; case 2 runs func_088D0F38 then func_088FB144 and ends at 5 / 6; case 0 (with `inside` non-zero)
// runs two func_088FB144 checks, and when every index was inside compares the two func_088FB100 angles, then
// func_088D390C(sp + 0xC, sp + 0x18) and func_088D2DE0 measure holder->+0 to set state 1 when the scene's slot 0x3C
// moved by more than 0x3FB2B8C3 and |f22| < |f21|. v0 keeps the register the asm leaves on every exit (the last
// call's result, the constant a case stores, or the jump table's entry address).

} // namespace
} // namespace new_batch_main_244
} // namespace gt::game

#define NEW244(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_244::name, gt::ReturnKind::kind)

// ---- from main-session batch 245 (draft 81702d9a95e3b0e09eeeb9498d64ec50e8a48c6c) ----
// New batch, main session 245: functions the recompiler emitted that no src/ file defines or registers. Written by
// hand from `tools/disasm` as structured C; a draft batch, not yet verified by the differential gate. The helpers below
// cover the shapes it repeats: a guest call that leaves v0/v1/f0 as the callee leaves them, the byte readers, and the
// frame guard for the callee-saved floats.
//
// Input shapes (the gate's synthetic generator needs them; see /tmp/claude-1000/shapes_main245.txt): 0x089419D8 writes
// a 0x60-byte section and reads a 0x18-byte record, 0x08AA6E38 reads a cursor word and walks the byte string it points
// at, 0x08B137E0 walks the record array at +0x2D4 of a large section (its record count at +0x4D4 is past the 1024-byte
// shape cap, so most synthetic inputs end in the same fault as the original and are simply not comparable).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_245 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using s16 = std::int16_t;
using s8 = std::int8_t;
using GuestResult = gt::GuestResult;

// A guest call that leaves v0/v1/f0 as the callee left them (a callee that never writes v0 hands the caller's value on).
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The same with float arguments in $f12-$f19.
GuestResult call_keepf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                       std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// `lbu` / `lhu` / `lh` / `seb` widen a loaded field the way the instruction does.
u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 sext8(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<s8>(value))); }

// $f20 and $f22 are callee-saved: the body sets them where the original does and the caller's values come back at exit.
class SavedFloats {
public:
    SavedFloats(AllegrexContext &ctx, std::initializer_list<unsigned> registers) : ctx_(ctx), count_(0u) {
        for (const unsigned reg : registers) {
            saved_[count_] = ctx.fpr[reg];
            indexes_[count_] = reg;
            ++count_;
        }
    }
    ~SavedFloats() {
        for (unsigned i = 0u; i < count_; ++i) ctx_.fpr[indexes_[i]] = saved_[i];
    }
    SavedFloats(const SavedFloats &) = delete;
    SavedFloats &operator=(const SavedFloats &) = delete;

private:
    AllegrexContext &ctx_;
    float saved_[8]{};
    unsigned indexes_[8]{};
    unsigned count_;
};

// The flag word the two vector writers check (0x08CDE508 + 0x14D); nonzero stores the vectors straight.
constexpr u32 kVectorFlagBase = 0x08CDE508u;

// 0x089419D8 (a0 = the section to fill, a1 = the packed record, a2 = a percentage byte, a3 = the mode, t0 = a config
// object, f12 = a scale): fills the section's twelve parameters. In modes 1 and 3 the first value is the halfword at
// +0x12 through 0x0895EDD8 (fourth and fifth float arguments), otherwise the halfword at +0x10 times 980, scaled by
// the byte's percentage twice. 0x089416B8 turns the byte into the second scale. Modes 1 and 2 read two more halves as
// spline weights (0x0895EE04); every other mode reads four bytes (0x089416D4). Each pair of vectors then goes through
// 0x08941750, and with the flag at 0x08CDE655 set it is stored into the section as is, otherwise 0x08941784 writes it
// (a0-a2 point at the three x/y/z words, a3 is the config object, t0 the axis table).

// 0x08B137E0 (a0 = the section, a1 = a key, a2 = a class byte): finds the key among the 8-byte records at +0x2D4
// (count at +0x4D4, the key being the halfword at record+4) by bubbling the matching record into order (the class
// bytes at record+6/+7 through 0x08B1205C decide); when it is absent, allocates the record's buffer for the key's
// range (the halfword pair at word(+0x248)[2*key] / [2*key+1], 64 bytes each) through 0x08B2BFDC, dropping the last
// record while that fails, finds the insertion point by the class bytes and stores the record. The buffer's answer
// from 0x08B2C1C0 is returned, and 0x08B2C1C0's argument (the record) is left at +0x2D0.

} // namespace
} // namespace new_batch_main_245
} // namespace gt::game

#define NEW245(address, name) GT_DECOMP(address, gt::game::new_batch_main_245::name, gt::ReturnKind::Word)

// ---- from main-session batch 246 (draft a15b63db932a975a7a00467e9fe44e07725566fe) ----
// New batch 246 (main session): the six long functions (234-237 instructions) listed for it, all written and registered.
// The gate never had input shapes for them, so they are drafted here together with the shapes for the synthetic generator
// (/tmp/claude-1000/shapes_main246.txt, evidence per line; the verifier merges them into config/synth_shapes.txt).
// Written from `tools.disasm` one function at a time; the comments describe access shapes, not game names.
//
//   * 0x08A192D4 / 0x08A7B8C8 — one child-walk body, two constant sets (the tree node at a0->+0x14, visitor a1).
//   * 0x08A15800 — the ordering test between two 2-row blocks in `self`'s space (0/1 answer).
//   * 0x0889A5BC — fills the 32-byte skin entries at self + 0x8E0 from the painter's list, with a quaternion product.
//   * 0x08862438 — builds the 0x50-byte record at self + 0x4120 + 0x50 * index and hands the indices to func_08860C80.
//   * 0x08BBAA74 — the structured rewrite of the emitter-style draft in hot_batch_115 (see its own comment).
//
// Audits: frame_audit 0 wrong, literal_check 0 missing, arg_reads 0. sp_loads lists 7 `lw $s0, off($sp)` at offsets s0 was
// never saved to (08A192D4 0x10/0x10/4, 08A7B8C8 0xC/0xC/0x18, 08BBAA74 0x24): every one is a real frame read and is
// modelled (`word(rt, frame.at(off))`), not a register restore.
//
// Conventions (as in hot_batch_102): every call_guest sets the argument registers the original sets before the `jal`
// (a0-a3, t0-t3, f12-f15) and keeps v0/v1/f0 as the callee leaves them. A `jal`'s delay slot runs BEFORE the call, a
// `beql`/`bnel`/`bc1tl`/`bc1fl`/`bgtzl` delay slot only when the branch is taken, and the delay slot of a non-likely
// branch on both paths. Callee-saved registers are never written (the original restores them), so there is no SavedRegs.
// v0 is set as the original leaves it on every exit, `lui` leftovers included.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_246 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose v0 / v1 / f0 stay in the context like the original's (a callee that sets no v0 hands the previous
// one on to the code after it, so ctx starts it with whatever the original's v0 was at the `jal`).
inline GuestResult call_result(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                               std::initializer_list<float> float_arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
// The argument registers as the original sets them before the jal (a0-a3, t0-t3 in order); what the callee does not take
// keeps the caller's value.
inline void set_arguments(AllegrexContext &ctx, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
}
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    set_arguments(ctx, arguments);
    return call_result(rt, ctx, address, arguments).v0;
}
inline s32 signed_of(u32 value) { return static_cast<s32>(value); }

// ---------------------------------------------------------------------------------------------------------------------
// The child-walk pair 0x08A192D4 / 0x08A7B8C8: one body, two constant sets (the assertion strings the null checks
// report and the separator of the path builder).

struct ChildWalk {
    u32 container_null;  // reported when this->+0x14 (the node the walk belongs to) is null
    u32 child_null;      // reported when a walked node's +0x14 attribute is null
    u32 output_null;     // reported when the lookup func_08A7C0E0 answers no object
    u32 wrapper_null;    // reported when the wrapper func_08A7B544 answers no object
    u32 separator;       // the separator func_08A7F8E8 joins the path with
    // The frame slots the original keeps its temporaries in (the two functions allocate the same 0x90 frame but do not
    // assign the slots alike), so each twin keeps its own layout.
    u32 path1;      // the walked node's path (released at the very end)
    u32 held;       // func_08A7C0E0's output object
    u32 path2;      // the child's path
    u32 output;     // func_08A8CE2C's output object
    u32 cursor;     // the converted child path func_08A5D444 / func_08A9032C take
    u32 alternate;  // func_08A7B544's wrapper output
    u32 key;        // the word handed to func_08A7C0E0
};

// 0x08A192D4 — the walk of the children of a0->+0x14 for the visitor a1.
// 0x08A7B8C8 — the same body with its own constants (and its own frame slots).

// ---------------------------------------------------------------------------------------------------------------------

// ---------------------------------------------------------------------------------------------------------------------
// 0x08862438(self, index, source): builds the 0x50-byte record at self + 0x4120 + 0x50 * index from `source` and its
// neighbours, then hands the touched indices to func_08860C80.
//
// Frame: an array object constructed by func_088A79AC(frame, 0) (destroyed by func_088A7548 at the end) with two 0x30-byte
// items at frame +0x48 / +0x78 (func_08897B8C constructs one, func_088978B4 destroys it, in reverse order at the end).
// func_08866510(source + 8, source + 0xC, frame + 0x10, frame, frame + 0x48) fills the record's fields: the half at
// frame +0x10, the signed byte at +0x1B, the words at +0x14 / +0x20 / +0x24 / +0x28, and the 16 bytes at +0x32 and the
// four at +0x2C the record receives. A negative index skips straight to the destruction.
//
// The record: byte +0x17 = 1, +0x18 = (source[0] != 0), +0x19 / +0x1A / +0x1B / +0x1C = 0, +0x44 = source[8],
// +0x48 = source[0xC], +0x1E = the half from the frame, +0x24 = the signed byte, +0x38 / +0x3C / +0x40 = the three words,
// +0x28 = source[0x14], a 0x10-byte copy from frame +0x32 to +6 and a 4-byte one from frame +0x2C to +0, +0x16 = 0 and
// the bytes +4 / +5 = 0xFF. With +0x18 clear, the node at word(word(self + 0x3F50)) + 0x188 * (+0x1E) is told
// func_0885D508 and its byte +0x15 = (the frame word at +0x14 != 0). Then func_088DAA40(self + 0x5AC, index, +0x40),
// func_0885DDD8(self, index, +0x38, +0x3C) answers an object whose +0xC = the record's +0x40, and:
//   * with the frame word at +0x14 set: func_0888A9B8(self + 0x608 + 0x1C38 * word(self + 0x3E78), index, the record + 6,
//     -1, -1, 0, 0);
//   * with it clear and source[0x18] set: func_08860C80(self, index, frame, -1) and straight to the destruction;
//   * with it clear and source[0x18] clear: the record's block (+6, 0x10 bytes and +0..3, +0x16) is copied to the record
//     of source[0x10] when that index is not negative, and then func_08860C80(self, word(frame + 8 + 4 * k), frame,
//     k == 0 ? -1 : index) is called for k in [0, 2) — one call, or two when the copy happened.
// Finally func_088D4D9C(self + 0x5AC + 4) non-zero runs func_088DC784(self + 0x5AC, 1).

// ---------------------------------------------------------------------------------------------------------------------
// 0x08BBAA74(self, actor): returns 0 when self->+8 (the world object) is null. Else graphics set-up calls
// (func_08B56790(1, frame + 0x3C, 0, 0), func_08B55140(0x65, 0xD, frame + 0xC)) and, with pos = func_08AF26F0(actor),
// dir = func_08AF2724(actor) and the world's +0x68 value through func_08AF8904(world, value), the scale 0x08CE9ECC squared
// is the limit base. For each of the count elements of self->+0xC (virtual slot 8; slot 0xC fills a half at frame +0x1C
// and a point pointer at frame +0x24, and takes (the object, index, frame + 0x1C)) the record
// world->+0xA4[world->+0x30[index].half(+0x2C)] is tested: the squared distance from pos must not exceed
// scale^2 x record->+0x20^2 and the dot product with dir must not be below -2 x record->+0x20. A passing element builds a
// transform (func_08B4B114 with the point, a plane height from the plane at frame +0x28, func_08AF52E4's distance; when
// positive func_08B5894C(-0.02 x d), func_08B569A0, func_08AF5394, func_08B566BC x2, func_08B56364(-record +0x24 / +0x28 /
// +0x2C), func_08AF9E88(world, index * 2 + 1, value, 0), func_08B56940, func_08B5894C(0)) and always func_08B569A0,
// func_08B566BC, func_08B56364 (the negated record fields), func_08AF9E88(world, index * 2, value, func_08AF2954(actor))
// and func_08B56940. Last func_08AF8434(world).
//
// Structured rewrite of the emitter-style draft in hot_batch_115 (its HOT115 line is still commented out: with the
// batch-329 set the synthetic gate faults the decompiled run on the frame word at +0x20, which this function reads and
// never writes — a scene needs to fill it, FINDINGS "A callee can read a stale stack slot").

} // namespace
} // namespace new_batch_main_246
} // namespace gt::game

#define NEW246(address, name) GT_DECOMP(address, gt::game::new_batch_main_246::name, gt::ReturnKind::Word)

