// try_cast: holders of a script value assigned from another holder only when its object is an
// instance of the instance's class — 111 instances of the same code, one per class:
//
//     bool try_cast(Holder *out, const Holder *src) {
//         Object *object = src->object;
//         if (object == nullptr) return false;
//         if (!isInstanceOf(object, class_of())) return false;
//         holder_reset(out, src->object);
//         return true;
//     }
//
// The table gives each instance its class getter. Listed: the ones the race path calls (the harness
// compared them equal); the others stay recompiled until a run reaches them.

#include "decomp_registry.hpp"
#include "guest_call.hpp"

#include <unordered_map>

namespace gt::adhoc {
namespace {

constexpr std::uint32_t kIsInstanceOf = 0x08A76F20u;  // (object *, class *) -> bool
constexpr std::uint32_t kHolderReset = 0x08A5BAD8u;   // (holder, object): src/core/refcount.cpp

std::unordered_map<std::uint32_t, std::uint32_t> &try_cast_table() {
    static std::unordered_map<std::uint32_t, std::uint32_t> table;
    return table;
}

} // namespace

struct TryCastRegistrar {
    TryCastRegistrar(std::uint32_t entry, std::uint32_t class_of) { try_cast_table()[entry] = class_of; }
};

// try_cast(out, src) -> whether out now holds src's object.
void try_cast(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t class_of = try_cast_table().at(ctx.pc);
    const std::uint32_t out = ctx.gpr[4];
    const std::uint32_t src = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    const std::uint32_t object = rt.memory().load32(src);
    ctx.gpr[2] = 0u;
    if (object == 0u) return;
    const std::uint32_t cls = call_guest(rt, ctx, class_of, {});
    if (call_guest(rt, ctx, kIsInstanceOf, {object, cls}) == 0u) return;
    call_guest(rt, ctx, kHolderReset, {out, rt.memory().load32(src)});
    ctx.gpr[2] = 1u;
}

} // namespace gt::adhoc

#define GT_DECOMP_TRY_CAST(entry, class_of)                                                              \
    static const ::gt::adhoc::TryCastRegistrar GT_DECOMP_CAT(gt_try_cast_, __LINE__){(entry), (class_of)}; \
    GT_DECOMP(entry, gt::adhoc::try_cast, gt::ReturnKind::Word)

GT_DECOMP_TRY_CAST(0x08A7C28Cu, 0x08A7BC88u);
GT_DECOMP_TRY_CAST(0x08809CA4u, 0x08809B28u);
GT_DECOMP_TRY_CAST(0x0880A62Cu, 0x0880A530u);
GT_DECOMP_TRY_CAST(0x0880B780u, 0x0880B640u);
GT_DECOMP_TRY_CAST(0x0880D744u, 0x0880D668u);
GT_DECOMP_TRY_CAST(0x08829690u, 0x0882930Cu);
GT_DECOMP_TRY_CAST(0x08835AC0u, 0x08835940u);
GT_DECOMP_TRY_CAST(0x08837574u, 0x08837430u);
GT_DECOMP_TRY_CAST(0x08838EA4u, 0x08838DA0u);
GT_DECOMP_TRY_CAST(0x08843470u, 0x088433FCu);
GT_DECOMP_TRY_CAST(0x088446D0u, 0x0884462Cu);
GT_DECOMP_TRY_CAST(0x0884C750u, 0x0884C494u);
GT_DECOMP_TRY_CAST(0x089656A4u, 0x08965454u);
GT_DECOMP_TRY_CAST(0x08973D2Cu, 0x08973B54u);
GT_DECOMP_TRY_CAST(0x089768CCu, 0x089767B8u);
GT_DECOMP_TRY_CAST(0x08976DF0u, 0x08976CDCu);
GT_DECOMP_TRY_CAST(0x0897E72Cu, 0x0897E290u);
GT_DECOMP_TRY_CAST(0x089895B4u, 0x08988EE4u);
GT_DECOMP_TRY_CAST(0x08991888u, 0x089915FCu);
GT_DECOMP_TRY_CAST(0x08991C34u, 0x08991AD8u);
GT_DECOMP_TRY_CAST(0x089926E8u, 0x089922E8u);
GT_DECOMP_TRY_CAST(0x08995310u, 0x08994F9Cu);
GT_DECOMP_TRY_CAST(0x0899AE34u, 0x0899A8F8u);
GT_DECOMP_TRY_CAST(0x0899B94Cu, 0x0899B8B8u);
GT_DECOMP_TRY_CAST(0x089B3698u, 0x089B3410u);
GT_DECOMP_TRY_CAST(0x089BA0ACu, 0x089B9E9Cu);
GT_DECOMP_TRY_CAST(0x089C38BCu, 0x089C362Cu);
GT_DECOMP_TRY_CAST(0x089C5738u, 0x089C40DCu);
GT_DECOMP_TRY_CAST(0x089D4E40u, 0x089D4CDCu);
GT_DECOMP_TRY_CAST(0x089D5118u, 0x089D5034u);
GT_DECOMP_TRY_CAST(0x089D5578u, 0x089D5494u);
GT_DECOMP_TRY_CAST(0x089ED0BCu, 0x089ECFA8u);
GT_DECOMP_TRY_CAST(0x089ED5E0u, 0x089ED4CCu);
GT_DECOMP_TRY_CAST(0x089F5508u, 0x089F5478u);
GT_DECOMP_TRY_CAST(0x089F5B5Cu, 0x089F5ACCu);
GT_DECOMP_TRY_CAST(0x089FC4B8u, 0x089FB8E0u);
GT_DECOMP_TRY_CAST(0x089FCA78u, 0x089FC8C8u);
GT_DECOMP_TRY_CAST(0x089FDA44u, 0x089FD970u);
GT_DECOMP_TRY_CAST(0x089FE120u, 0x089FDFBCu);
GT_DECOMP_TRY_CAST(0x089FE71Cu, 0x089FE420u);
GT_DECOMP_TRY_CAST(0x089FEF70u, 0x089FEE38u);
GT_DECOMP_TRY_CAST(0x08A03674u, 0x08A03568u);
GT_DECOMP_TRY_CAST(0x08A080F0u, 0x08A06E50u);
GT_DECOMP_TRY_CAST(0x08A0C180u, 0x08A0C09Cu);
GT_DECOMP_TRY_CAST(0x08A0C5DCu, 0x08A0C4F8u);
GT_DECOMP_TRY_CAST(0x08A0C9ECu, 0x08A0C954u);
GT_DECOMP_TRY_CAST(0x08A0EA3Cu, 0x08A0E850u);
GT_DECOMP_TRY_CAST(0x08A1180Cu, 0x08A11748u);
GT_DECOMP_TRY_CAST(0x08A12000u, 0x08A11E3Cu);
GT_DECOMP_TRY_CAST(0x08A1B458u, 0x08A1B318u);
GT_DECOMP_TRY_CAST(0x08A31690u, 0x08A315FCu);
GT_DECOMP_TRY_CAST(0x08A31DC4u, 0x08A31CC8u);
GT_DECOMP_TRY_CAST(0x08A32460u, 0x08A32270u);
GT_DECOMP_TRY_CAST(0x08A399D8u, 0x08A398BCu);
GT_DECOMP_TRY_CAST(0x08A3A898u, 0x08A3A2D8u);
GT_DECOMP_TRY_CAST(0x08A3CC60u, 0x08A3CB74u);
GT_DECOMP_TRY_CAST(0x08A3EF10u, 0x08A3EA60u);
GT_DECOMP_TRY_CAST(0x08A43D90u, 0x08A43C9Cu);
GT_DECOMP_TRY_CAST(0x08A51D28u, 0x08A51C94u);
GT_DECOMP_TRY_CAST(0x08A521F8u, 0x08A52164u);
GT_DECOMP_TRY_CAST(0x08A53234u, 0x08A53080u);
GT_DECOMP_TRY_CAST(0x08A551E0u, 0x08A5514Cu);
GT_DECOMP_TRY_CAST(0x08A55918u, 0x08A55884u);
GT_DECOMP_TRY_CAST(0x08A58A20u, 0x08A588D8u);
GT_DECOMP_TRY_CAST(0x08A59200u, 0x08A5916Cu);
GT_DECOMP_TRY_CAST(0x08A596D0u, 0x08A5963Cu);
GT_DECOMP_TRY_CAST(0x08A59B94u, 0x08A59B00u);
GT_DECOMP_TRY_CAST(0x08A5A05Cu, 0x08A59FC8u);
GT_DECOMP_TRY_CAST(0x08A5D1BCu, 0x08A5CF80u);
GT_DECOMP_TRY_CAST(0x08A60C58u, 0x08A60BECu);
GT_DECOMP_TRY_CAST(0x08A71CF8u, 0x08A719B8u);
GT_DECOMP_TRY_CAST(0x08A7306Cu, 0x08A72CC0u);
GT_DECOMP_TRY_CAST(0x08A7AF18u, 0x08A7AD98u);
GT_DECOMP_TRY_CAST(0x08A84F30u, 0x08A84C98u);
GT_DECOMP_TRY_CAST(0x08A89968u, 0x08A898D4u);
GT_DECOMP_TRY_CAST(0x08A903FCu, 0x08A90368u);
GT_DECOMP_TRY_CAST(0x08A94B24u, 0x08A94460u);
GT_DECOMP_TRY_CAST(0x08A95DE0u, 0x08A95A34u);
GT_DECOMP_TRY_CAST(0x08AABB74u, 0x08AABAE0u);
GT_DECOMP_TRY_CAST(0x08AAC03Cu, 0x08AABFA8u);
GT_DECOMP_TRY_CAST(0x08AAC504u, 0x08AAC470u);
GT_DECOMP_TRY_CAST(0x08AAFF4Cu, 0x08AAFB80u);
GT_DECOMP_TRY_CAST(0x08AB16D0u, 0x08AB1304u);
GT_DECOMP_TRY_CAST(0x08AB2C68u, 0x08AB2AB0u);
GT_DECOMP_TRY_CAST(0x08AB4BD4u, 0x08AB4A50u);
GT_DECOMP_TRY_CAST(0x08AB55B4u, 0x08AB5460u);
GT_DECOMP_TRY_CAST(0x08AB60C4u, 0x08AB5E5Cu);
GT_DECOMP_TRY_CAST(0x08A922DCu, 0x08A921A8u);
