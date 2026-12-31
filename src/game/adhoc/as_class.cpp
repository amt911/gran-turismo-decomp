// The "as class" template instances: GT's C++ casts an Adhoc value holder to one engine class with a
// small function per class (every native calls one or two). Each instance does the same
// two things — reset the output holder to the shared empty holder, then jump to that class's checked
// assignment `cast(out, source)` — and differs only in which holder-copy instance it calls and which
// cast it jumps to. One function body here serves them all; the table gives each instance's two
// addresses (found by matching the instances' identical code in the executable). The executable has
// 394 such instances; only those the race path calls (and the harness compared equal) are listed —
// the others stay recompiled until a run reaches them.
//
// Name evidence: the natives that call them right before using the object as that class
// (e.g. 0x088547C4 before MCarParameter methods: src/game/adhoc/game_natives.cpp).

#include "gt/globals/08CF6.hpp"
#include "decomp_registry.hpp"
#include "guest_call.hpp"

#include <unordered_map>

namespace gt::adhoc {
namespace {

constexpr std::uint32_t kEmptyHolder = &game::g_empty_holder;  // a holder that holds nothing

struct AsClass {
    std::uint32_t copy;  // holder_copy instance (holder *to, const holder *from)
    std::uint32_t cast;  // (holder *out, const holder *source): out = source if it is that class
};

std::unordered_map<std::uint32_t, AsClass> &as_class_table() {
    static std::unordered_map<std::uint32_t, AsClass> table;
    return table;
}

} // namespace

struct AsClassRegistrar {
    AsClassRegistrar(std::uint32_t entry, std::uint32_t copy, std::uint32_t cast) { as_class_table()[entry] = {copy, cast}; }
};

// as_class(holder *out, const holder *source): out = empty, then the class's cast fills it in.
// The instance is told apart by its entry address (ctx.pc when it starts).
void as_class(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const AsClass &instance = as_class_table().at(ctx.pc);
    const std::uint32_t out = ctx.gpr[4];
    const std::uint32_t source = ctx.gpr[5];
    (void)call_guest(rt, ctx, instance.copy, {out, kEmptyHolder});
    tail_call(ctx, instance.cast, {out, source});
}

// --- the cast template: holder_cast(holder *out, const holder *source) -> bool ---
// out = source when it holds an instance of the class (an empty source gives an empty out);
// otherwise out = what the class's fallback makes (nil for most classes, a conversion of the source
// for the few that convert), and the result says whether out holds something. 197 instances in the
// executable, two register allocations of the same code; a table gives each one's class getter,
// fallback and whether the fallback takes the source. Listed: the ones the race path calls.
namespace {

constexpr std::uint32_t kIsInstanceOf = 0x08A76F20u;  // (object *, class *) -> bool
constexpr std::uint32_t kHolderReset = 0x08A5BAD8u;   // (holder *, object *)
constexpr std::uint32_t kHolderDestroy = 0x08A5B9ECu;

struct HolderCast {
    std::uint32_t class_of;    // () -> the class
    std::uint32_t fallback;    // (holder *out[, const holder *source])
    bool fallback_takes_source;
};

std::unordered_map<std::uint32_t, HolderCast> &cast_table() {
    static std::unordered_map<std::uint32_t, HolderCast> table;
    return table;
}

} // namespace

struct HolderCastRegistrar {
    HolderCastRegistrar(std::uint32_t entry, std::uint32_t class_of, std::uint32_t fallback, bool takes_source) {
        cast_table()[entry] = {class_of, fallback, takes_source};
    }
};

void holder_cast(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const HolderCast &instance = cast_table().at(ctx.pc);
    auto &memory = rt.memory();
    const std::uint32_t out = ctx.gpr[4];
    const std::uint32_t source = ctx.gpr[5];
    const std::uint32_t object = memory.load32(source);
    if (object == 0u) {
        (void)call_guest(rt, ctx, kHolderReset, {out, 0u});
        ctx.gpr[2] = 1u;
        return;
    }
    const std::uint32_t cls = call_guest(rt, ctx, instance.class_of, {out, 0u});
    const GuestResult is = call_guest(rt, ctx, kIsInstanceOf, {object, cls}, {});
    if (is.v0 != 0u) {
        (void)call_guest(rt, ctx, kHolderReset, {out, memory.load32(source)});
        ctx.gpr[2] = 1u;
        return;
    }
    GuestFrame frame(ctx, 0x10u);
    const std::uint32_t made = frame.at(0u);
    ctx.gpr[3] = is.v1;  // a conversion that makes a 64-bit value can pass it on as the high word
    (void)call_guest(rt, ctx, instance.fallback, {made, instance.fallback_takes_source ? source : cls});
    std::uint32_t holds = 0u;
    if (const std::uint32_t value = memory.load32(made); value != 0u) {
        (void)call_guest(rt, ctx, kHolderReset, {out, value});
        holds = 1u;
    }
    (void)call_guest(rt, ctx, kHolderDestroy, {made});
    ctx.gpr[2] = holds;
}

} // namespace gt::adhoc

#define GT_DECOMP_CAST(entry, class_of, fallback, takes_source)                                                \
    static const ::gt::adhoc::HolderCastRegistrar GT_DECOMP_CAT(gt_cast_, __LINE__){(entry), (class_of), (fallback), \
                                                                                    (takes_source)};            \
    GT_DECOMP(entry, gt::adhoc::holder_cast, gt::ReturnKind::Word)

#define GT_DECOMP_AS_CLASS(entry, copy, cast)                                                                  \
    static const ::gt::adhoc::AsClassRegistrar GT_DECOMP_CAT(gt_as_class_, __LINE__){(entry), (copy), (cast)}; \
    GT_DECOMP(entry, gt::adhoc::as_class, gt::ReturnKind::Void)

// More instances, found by tools.shapes (2026-10-13) with the same instructions and empty holder; the copy (jal)
// and cast (j) decoded from each. Registered: the ones a gate route reached.


// Batch 139 (2026-10-25): the rest of these families, which no route reaches — verified by synthetic cases
// (tools.decomp_gate synth); rows from tools.family_rows (each argument mapped from the template's own row). A commented row had no
// comparable synthetic case (every one faulted in the original), so nothing verifies it yet.
// GT_DECOMP_AS_CLASS(0x0880AD24u, 0x08969190u, 0x0880AC18u);  // no comparable synthetic case yet
// GT_DECOMP_AS_CLASS(0x088354ACu, 0x08A0FD20u, 0x08835334u);  // no comparable synthetic case yet
// GT_DECOMP_AS_CLASS(0x088418B4u, 0x08A76AB4u, 0x08841808u);  // no comparable synthetic case yet
// GT_DECOMP_AS_CLASS(0x08858830u, 0x08A76AB4u, 0x08858784u);  // no comparable synthetic case yet
// GT_DECOMP_AS_CLASS(0x08999AD4u, 0x089FC5D0u, 0x08999A28u);  // no comparable synthetic case yet
// GT_DECOMP_AS_CLASS(0x089C2238u, 0x08A0FD20u, 0x089C218Cu);  // no comparable synthetic case yet
// GT_DECOMP_AS_CLASS(0x089D57ACu, 0x089D5E8Cu, 0x089D55E4u);  // no comparable synthetic case yet
// GT_DECOMP_AS_CLASS(0x08A05104u, 0x089D8A60u, 0x08A05058u);  // no comparable synthetic case yet
// GT_DECOMP_AS_CLASS(0x08A12150u, 0x08A76AB4u, 0x08A120A4u);  // no comparable synthetic case yet
// GT_DECOMP_AS_CLASS(0x08A1C370u, 0x08A76AB4u, 0x08A1C264u);  // no comparable synthetic case yet
// GT_DECOMP_AS_CLASS(0x08A21818u, 0x08A76AB4u, 0x08A2176Cu);  // no comparable synthetic case yet
// GT_DECOMP_AS_CLASS(0x08A23C8Cu, 0x08A76AB4u, 0x08A23BE0u);  // no comparable synthetic case yet
// GT_DECOMP_AS_CLASS(0x08A2D338u, 0x08A76AB4u, 0x08A2D22Cu);  // no comparable synthetic case yet
// GT_DECOMP_AS_CLASS(0x08A33604u, 0x08A76AB4u, 0x08A33558u);  // no comparable synthetic case yet
// GT_DECOMP_AS_CLASS(0x08A3D8B0u, 0x08A76AB4u, 0x08A3D804u);  // no comparable synthetic case yet
// GT_DECOMP_AS_CLASS(0x08A3F684u, 0x08A76AB4u, 0x08A3F1ACu);  // no comparable synthetic case yet
// GT_DECOMP_AS_CLASS(0x08A3F76Cu, 0x08A76AB4u, 0x08A3F320u);  // no comparable synthetic case yet
// GT_DECOMP_AS_CLASS(0x08A5DCF8u, 0x08A76AB4u, 0x08A5DC48u);  // no comparable synthetic case yet
// GT_DECOMP_AS_CLASS(0x08A68F54u, 0x08A7026Cu, 0x08A68EA8u);  // no comparable synthetic case yet
// GT_DECOMP_AS_CLASS(0x08A89AA0u, 0x08A76AB4u, 0x08A899F4u);  // no comparable synthetic case yet
// GT_DECOMP_AS_CLASS(0x08A8AE70u, 0x08A76AB4u, 0x08A8ADC0u);  // no comparable synthetic case yet
// GT_DECOMP_AS_CLASS(0x08AB2D80u, 0x08A70EC8u, 0x08AB2CD4u);  // no comparable synthetic case yet
// GT_DECOMP_AS_CLASS(0x08AB3FC0u, 0x08A76AB4u, 0x08AB3EB4u);  // no comparable synthetic case yet
// GT_DECOMP_AS_CLASS(0x08AB57A4u, 0x08A7026Cu, 0x08AB56F8u);  // no comparable synthetic case yet
// GT_DECOMP_CAST(0x08835334u, 0x088350ACu, 0x08A76AA0u, false);  // no comparable synthetic case yet
// GT_DECOMP_CAST(0x08835B2Cu, 0x08835940u, 0x08A76AA0u, false);  // no comparable synthetic case yet
// GT_DECOMP_CAST(0x088434FCu, 0x088433FCu, 0x08A76AA0u, false);  // no comparable synthetic case yet
// GT_DECOMP_CAST(0x089BA138u, 0x089B9E9Cu, 0x08A76AA0u, false);  // no comparable synthetic case yet
// GT_DECOMP_CAST(0x089C218Cu, 0x089C16F4u, 0x08A76AA0u, false);  // no comparable synthetic case yet
// GT_DECOMP_CAST(0x089F240Cu, 0x089F1724u, 0x08A76AA0u, false);  // no comparable synthetic case yet
// GT_DECOMP_CAST(0x089F5574u, 0x089F5478u, 0x08A76AA0u, false);  // no comparable synthetic case yet
// GT_DECOMP_CAST(0x089F7DB0u, 0x089F789Cu, 0x08A76AA0u, false);  // no comparable synthetic case yet
// GT_DECOMP_CAST(0x08A0817Cu, 0x08A06E50u, 0x08A76AA0u, false);  // no comparable synthetic case yet
// GT_DECOMP_CAST(0x08A1B4C4u, 0x08A1B318u, 0x08A76AA0u, false);  // no comparable synthetic case yet
// GT_DECOMP_CAST(0x08A2D22Cu, 0x08A2D114u, 0x08A76AA0u, false);  // no comparable synthetic case yet
// GT_DECOMP_CAST(0x08A324ECu, 0x08A32270u, 0x08A76AA0u, false);  // no comparable synthetic case yet
// GT_DECOMP_CAST(0x08A71D64u, 0x08A719B8u, 0x08A76AA0u, false);  // no comparable synthetic case yet
// GT_DECOMP_CAST(0x08A93B7Cu, 0x08A93690u, 0x08A76AA0u, false);  // no comparable synthetic case yet

// Batch 151: more members of the 0x0880881C family (tools.family_rows), verified by synthetic cases.
// GT_DECOMP_CAST(0x0880EFB4u, 0x0880DB84u, 0x08A76AA0u, false);  // no comparable synthetic case yet
// GT_DECOMP_CAST(0x08835334u, 0x088350ACu, 0x08A76AA0u, false);  // no comparable synthetic case yet
// GT_DECOMP_CAST(0x08835B2Cu, 0x08835940u, 0x08A76AA0u, false);  // no comparable synthetic case yet
// GT_DECOMP_CAST(0x088434FCu, 0x088433FCu, 0x08A76AA0u, false);  // no comparable synthetic case yet
// GT_DECOMP_CAST(0x089BA138u, 0x089B9E9Cu, 0x08A76AA0u, false);  // no comparable synthetic case yet
// GT_DECOMP_CAST(0x089C218Cu, 0x089C16F4u, 0x08A76AA0u, false);  // no comparable synthetic case yet
// GT_DECOMP_CAST(0x089F240Cu, 0x089F1724u, 0x08A76AA0u, false);  // no comparable synthetic case yet
// GT_DECOMP_CAST(0x089F5574u, 0x089F5478u, 0x08A76AA0u, false);  // no comparable synthetic case yet
// GT_DECOMP_CAST(0x089F6AE8u, 0x089F60F0u, 0x08A76AA0u, false);  // no comparable synthetic case yet
// GT_DECOMP_CAST(0x089F7DB0u, 0x089F789Cu, 0x08A76AA0u, false);  // no comparable synthetic case yet
// GT_DECOMP_CAST(0x08A0817Cu, 0x08A06E50u, 0x08A76AA0u, false);  // no comparable synthetic case yet
// GT_DECOMP_CAST(0x08A1B4C4u, 0x08A1B318u, 0x08A76AA0u, false);  // no comparable synthetic case yet
// GT_DECOMP_CAST(0x08A23BE0u, 0x08A2397Cu, 0x08A76AA0u, false);  // no comparable synthetic case yet
// GT_DECOMP_CAST(0x08A2D22Cu, 0x08A2D114u, 0x08A76AA0u, false);  // no comparable synthetic case yet
// GT_DECOMP_CAST(0x08A324ECu, 0x08A32270u, 0x08A76AA0u, false);  // no comparable synthetic case yet
// GT_DECOMP_CAST(0x08A36E58u, 0x08A36D38u, 0x08A76AA0u, false);  // no comparable synthetic case yet
// GT_DECOMP_CAST(0x08A390E4u, 0x08A38A38u, 0x08A76AA0u, false);  // no comparable synthetic case yet
// GT_DECOMP_CAST(0x08A3CCCCu, 0x08A3CB74u, 0x08A76AA0u, false);  // no comparable synthetic case yet
// GT_DECOMP_CAST(0x08A3F320u, 0x08A3ED6Cu, 0x08A76AA0u, false);  // no comparable synthetic case yet
// GT_DECOMP_CAST(0x08A7028Cu, 0x08A701C4u, 0x08A76AA0u, false);  // no comparable synthetic case yet
// GT_DECOMP_CAST(0x08A71D64u, 0x08A719B8u, 0x08A76AA0u, false);  // no comparable synthetic case yet
// GT_DECOMP_CAST(0x08A87274u, 0x08A86D8Cu, 0x08A76AA0u, false);  // no comparable synthetic case yet
// GT_DECOMP_CAST(0x08A93B7Cu, 0x08A93690u, 0x08A76AA0u, false);  // no comparable synthetic case yet
// GT_DECOMP_CAST(0x08AB3EB4u, 0x08AB3D54u, 0x08A76AA0u, false);  // no comparable synthetic case yet

// Batch 151: more members of the 0x088088C8 family (tools.family_rows), verified by synthetic cases.
// GT_DECOMP_AS_CLASS(0x0880AD24u, 0x08969190u, 0x0880AC18u);  // no comparable synthetic case yet
// GT_DECOMP_AS_CLASS(0x088354ACu, 0x08A0FD20u, 0x08835334u);  // no comparable synthetic case yet
// GT_DECOMP_AS_CLASS(0x088418B4u, 0x08A76AB4u, 0x08841808u);  // no comparable synthetic case yet
// GT_DECOMP_AS_CLASS(0x08858830u, 0x08A76AB4u, 0x08858784u);  // no comparable synthetic case yet
// GT_DECOMP_AS_CLASS(0x08999AD4u, 0x089FC5D0u, 0x08999A28u);  // no comparable synthetic case yet
// GT_DECOMP_AS_CLASS(0x089C2238u, 0x08A0FD20u, 0x089C218Cu);  // no comparable synthetic case yet
// GT_DECOMP_AS_CLASS(0x089D57ACu, 0x089D5E8Cu, 0x089D55E4u);  // no comparable synthetic case yet
// GT_DECOMP_AS_CLASS(0x08A05104u, 0x089D8A60u, 0x08A05058u);  // no comparable synthetic case yet
// GT_DECOMP_AS_CLASS(0x08A12150u, 0x08A76AB4u, 0x08A120A4u);  // no comparable synthetic case yet
// GT_DECOMP_AS_CLASS(0x08A1C370u, 0x08A76AB4u, 0x08A1C264u);  // no comparable synthetic case yet
// GT_DECOMP_AS_CLASS(0x08A21818u, 0x08A76AB4u, 0x08A2176Cu);  // no comparable synthetic case yet
// GT_DECOMP_AS_CLASS(0x08A23C8Cu, 0x08A76AB4u, 0x08A23BE0u);  // no comparable synthetic case yet
// GT_DECOMP_AS_CLASS(0x08A2D338u, 0x08A76AB4u, 0x08A2D22Cu);  // no comparable synthetic case yet
// GT_DECOMP_AS_CLASS(0x08A33604u, 0x08A76AB4u, 0x08A33558u);  // no comparable synthetic case yet
// GT_DECOMP_AS_CLASS(0x08A3D8B0u, 0x08A76AB4u, 0x08A3D804u);  // no comparable synthetic case yet
// GT_DECOMP_AS_CLASS(0x08A3F5E4u, 0x08A76AB4u, 0x08A3F094u);  // no comparable synthetic case yet
// GT_DECOMP_AS_CLASS(0x08A3F684u, 0x08A76AB4u, 0x08A3F1ACu);  // no comparable synthetic case yet
// GT_DECOMP_AS_CLASS(0x08A3F76Cu, 0x08A76AB4u, 0x08A3F320u);  // no comparable synthetic case yet
// GT_DECOMP_AS_CLASS(0x08A5DCF8u, 0x08A76AB4u, 0x08A5DC48u);  // no comparable synthetic case yet
// GT_DECOMP_AS_CLASS(0x08A68F54u, 0x08A7026Cu, 0x08A68EA8u);  // no comparable synthetic case yet
// GT_DECOMP_AS_CLASS(0x08A89AA0u, 0x08A76AB4u, 0x08A899F4u);  // no comparable synthetic case yet
// GT_DECOMP_AS_CLASS(0x08A8AE70u, 0x08A76AB4u, 0x08A8ADC0u);  // no comparable synthetic case yet
// GT_DECOMP_AS_CLASS(0x08AB2D80u, 0x08A70EC8u, 0x08AB2CD4u);  // no comparable synthetic case yet
// GT_DECOMP_AS_CLASS(0x08AB3FC0u, 0x08A76AB4u, 0x08AB3EB4u);  // no comparable synthetic case yet
// GT_DECOMP_AS_CLASS(0x08AB57A4u, 0x08A7026Cu, 0x08AB56F8u);  // no comparable synthetic case yet

// Batch 151: more members of the 0x08A6C360 family (tools.family_rows), verified by synthetic cases.
// GT_DECOMP_CAST(0x08A730D8u, 0x08A72CC0u, 0x08AA257Cu, true);  // no comparable synthetic case yet
// GT_DECOMP_CAST(0x08A82EC0u, 0x08A82A68u, 0x08AA23A8u, true);  // no comparable synthetic case yet
// GT_DECOMP_CAST(0x08A87C28u, 0x08A87690u, 0x08AA22BCu, true);  // no comparable synthetic case yet
// GT_DECOMP_CAST(0x08AB173Cu, 0x08AB1304u, 0x08AA25F0u, true);  // no comparable synthetic case yet
