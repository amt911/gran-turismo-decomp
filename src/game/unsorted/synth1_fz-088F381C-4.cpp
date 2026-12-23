// New batch (main-session batch 1015): functions drafted from tools.disasm that a previous draft left mismatching or skipped.
// Each body is structured C written from the asm: delay slots before the call/branch, forward and backward branches
// rendered directly, v0 as the original leaves it on every exit path.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1015_s1 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call that leaves the callee's v0 / v1 / f0 in the context like the original's jal does.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                      std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
         std::initializer_list<float> floats = {}) {
    return call_full(rt, ctx, target, arguments, floats).v0;
}

s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }
float f32(Runtime &rt, u32 a) { return float_at(rt, a); }
void f32_put(Runtime &rt, u32 a, float v) { put_float(rt, a, v); }

} // namespace

// 0x088F381C (a0 = object, a1 = transform record): renders one model node: builds its local matrix from the
// record's position and rotation, culls it against four planes, then emits the two vertex-batch groups.
// FPU ops with the asm's operand order (fs first): on x86 two NaN inputs give the first operand's payload, and a plain
// `a + b` may be compiled with the operands swapped (as in fz-08AFED50-6.cpp).
inline bool fpu_nan_operand_88F381C(float a, float b, float &out) {
    if (std::isnan(a)) { out = std::bit_cast<float>(std::bit_cast<std::uint32_t>(a) | 0x00400000u); return true; }
    if (std::isnan(b)) { out = std::bit_cast<float>(std::bit_cast<std::uint32_t>(b) | 0x00400000u); return true; }
    return false;
}
inline float fadd_o(float a, float b) { float r; return fpu_nan_operand_88F381C(a, b, r) ? r : a + b; }
inline float fsub_o(float a, float b) { float r; return fpu_nan_operand_88F381C(a, b, r) ? r : a - b; }
inline float fmul_o(float a, float b) {
    if ((std::isinf(a) && b == 0.0f) || (std::isinf(b) && a == 0.0f)) return std::bit_cast<float>(0x7FC00000u);
    float r; return fpu_nan_operand_88F381C(a, b, r) ? r : a * b;
}

// 0x08B137E0 (a0 = object, a1 = an id, a2 = a byte): looks the id up in the object's 8-byte entry table at +0x2D4
// (count at +0x4D4); a hit bubbles the entry towards the front by its ordering bytes and returns the object the
// table's arena hands back for its first word, a miss allocates a slot block, inserts the entry in order and
// dispatches the fill by the mode word at +0x208.

// 0x08862438 (a0 = object, a1 = signed slot index, a2 = record): builds the two temporary sub-objects in its frame,
// fills slot a1 of the object's 0x50-byte table (base +0x4120) from the record, copies the record's source slot
// when asked, and queues the draws through the object at +0x5AC; tears the temporaries down either way.

// 0x0888C750 (a0 = object, a1 = out list, a2 = id half array, a3 = count, t0 = a flag byte, t1 = a flag byte):
// with the object's +4 handle live, walks the ids: a first pass resets each found entry, then every id is mapped
// through +4's lookup, ranked, and emitted into the object at +0x18's list.

// 0x0889A5BC (a0 = object, a1 = source): stores the source on the object, asks it for two vectors, builds the
// object's matrix offset at +0x460, then fills and combines the 0x20-byte elements of the array at +0x8E0.

// 0x0888619C (a0 = object, a1 = source, a2 = argument, a3 = argument): the object's per-frame update: clears the
// two state bits, fills the 0x50-byte slot the sub-object maps to from the source, refreshes the two cached
// vectors and emits the three draw ranges the mode word selects.

} // namespace new_batch_main_1015_s1
} // namespace gt::game

#define NEW1015(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1015_s1::name, gt::ReturnKind::kind)
