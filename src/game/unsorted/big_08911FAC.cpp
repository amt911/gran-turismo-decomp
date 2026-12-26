// 0x08911FAC (a0 = state object, a1 = owner/context, a2 = source object with a vtable): the (re)initializer of a large
// render/particle state object; written by hand from `tools/disasm` as structured C. Verified by the synthetic gate with the
// hand-built corpus config/synth_corpus/08911FAC.txt (a source object whose vtable slots are real getters, sub-object slots
// preset so 0x08911D88 does not load resources). Fixed against the asm: the draft missed the call 0x08911D88(context,
// self + 0x10C) at 0x089126A4. Not reached by any case: the paths where a sub-object slot is null (0x08911D88 then loads a
// resource through the context: the original faults on generated contexts), `level != 1` (0x30 was just set to 1), and the
// max compare of the element table's last two floats (stale stack words).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"
#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08911FAC {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using s8 = std::int8_t;

// A guest call; afterwards v0 holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// A guest call with float arguments in $f12- and a float answer; v0, v1 and f0 land in the context as
// after the original's `jal`.
GuestResult call_f(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                   std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// A `lw v0, slot(vtable of object); jalr v0` call: v1 = the vtable and v0 = the slot before the call.
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    ctx.gpr[3] = table;
    return call_indirect(rt, ctx, word(rt, table + offset), arguments);
}
GuestResult call_virtual_f(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments,
                           std::initializer_list<float> floats) {
    const u32 table = word(rt, object);
    ctx.gpr[3] = table;
    return call_indirect(rt, ctx, word(rt, table + offset), arguments, floats);
}

// The empty-object check 0x08A5BB7C the game calls with the class-name table 0x08CA230C before
// dereferencing a smart-pointer holder; it is called only when the holder is null (release build).
void require_object(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA230Cu});
}

// 0x08A5B9EC(holder): destroys the smart pointer (the object at a0, not the pointed-to object).
void release(Runtime &rt, AllegrexContext &ctx, u32 holder) { call(rt, ctx, 0x08A5B9ECu, {holder}); }

// The reference-counted release of a std::string's representation (same idiom as new_batch_main_52).
void string_release(Runtime &rt, AllegrexContext &ctx, u32 chars, u32 allocator) {
    const u32 representation = chars - 0xCu;
    if (representation == 0x08D74FD0u) return;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {chars - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {representation, allocator});
}


// ---- 0x08911FAC's shapes ----

// 0x08911F48(context = a0, field = a1, name = a2) creates/configures the sub-object at `field`.
void make_tuned(Runtime &rt, AllegrexContext &ctx, u32 context, u32 field, u32 name) {
    call(rt, ctx, 0x08911F48u, {context, field, name});
}

// The state's slot tuning: while the sub-object exists, slots 0x18 / 0x1C / 0x20 get one angle each.
void tune(Runtime &rt, AllegrexContext &ctx, u32 field, float first, float second, float third) {
    if (word(rt, field) == 0u) return;
    call_virtual_f(rt, ctx, word(rt, field), 0x18u, {word(rt, field)}, {first});
    call_virtual_f(rt, ctx, word(rt, field), 0x1Cu, {word(rt, field)}, {second});
    call_virtual_f(rt, ctx, word(rt, field), 0x20u, {word(rt, field)}, {third});
}

} // namespace
} // namespace big_08911FAC
} // namespace gt::game

#define BIG11(address, name, kind) GT_DECOMP(address, gt::game::big_08911FAC::name, gt::ReturnKind::kind)
