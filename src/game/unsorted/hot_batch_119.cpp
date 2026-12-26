// Hot batch 119: functions of 134-400 instructions the 11-route gate reaches, written by hand from `tools.disasm`;
// role words describe access shapes, none is a game name.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"
#include "gt/vfpu.hpp"

#include <algorithm>
#include <bit>
#include <cstdint>

namespace gt::game {
namespace hot_batch_119 {
namespace {

using namespace gt::game::hot;

inline void take(psprecomp::AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose results stay in the registers like the original's: v0 / v1 / f0 of the callee are what the next instruction sees.
inline GuestResult call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what the callee does not take stays as the caller had it.
inline std::uint32_t call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
// A virtual call `object->slot(...)`: `lw v1, 0(object); lw v0, slot(v1); jalr v0`, both registers set like the original sets them.
inline std::uint32_t call_virtual_at(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object, std::uint32_t slot,
                                     std::initializer_list<std::uint32_t> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_set(rt, ctx, ctx.gpr[2], arguments);
}
inline std::uint32_t byte_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load8(address); }
inline void put8(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
inline std::uint32_t sext8(std::uint32_t value) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int8_t>(value))); }
inline std::int32_t signed_of(std::uint32_t value) { return static_cast<std::int32_t>(value); }

} // namespace

// The reference-count steps of a shared object: `ll/sc` on a word of guest memory (single-threaded here, the host never
// preempts inside one). The decrement leaves a0 = the old value, v1 = the word's address and v0 = 1 (the successful
// `sc`); true when the old value was 1.
inline bool count_down(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address) {
    const std::uint32_t old = word(rt, address);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    put(rt, address, old - 1u);
    return old == 1u;
}

// Releases one use of a shared object: its use count (+4) goes down; when that was the last use the virtual slot 8 runs,
// then the weak count (+8) goes down and when that was the last one slot 0xC runs (a0 = the object for both).
inline void release_shared(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object) {
    if (!count_down(rt, ctx, object + 4u)) return;
    call_virtual_at(rt, ctx, object, 8u, {object});
    if (count_down(rt, ctx, object + 8u)) call_virtual_at(rt, ctx, object, 0xCu, {object});
}

// Releases the shared string whose data pointer sits at `slot` (the libstdc++ copy-on-write layout: the rep 0xC bytes
// before the data, its count at -4): unless it is the empty rep `empty`, func_08B60804(&count, -1) steps the count and
// `release`(rep, frame) frees it when the old count was not positive.
inline void release_string(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t slot, std::uint32_t empty,
                           std::uint32_t release, std::uint32_t frame_base) {
    const std::uint32_t text = word(rt, slot);
    const std::uint32_t rep = text - 0xCu;
    ctx.gpr[4] = text - 4u;
    ctx.gpr[5] = 0xFFFFFFFFu;
    if (rep == empty) return;
    if (signed_of(call_set(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) > 0) return;
    call_set(rt, ctx, release, {rep, frame_base});
}

// The `ll/sc` increment of a reference count (single-threaded here): v1 = the address, v0 = 1 (the successful `sc`).
inline void count_up(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address) {
    put(rt, address, word(rt, address) + 1u);
    ctx.gpr[3] = address;
    ctx.gpr[2] = 1u;
}

// A static object built once behind its guard (func_08B6441C acquires, func_08B64494 releases).
template <typename Init>
inline void once(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t guard, Init init) {
    if (sext8(byte_u(rt, guard)) != 0u) return;
    if (call_set(rt, ctx, 0x08B6441Cu, {guard}) == 0u) return;
    init();
    call_set(rt, ctx, 0x08B64494u, {guard});
}

// func_08B907F8(self): constructor of a 0x46A8-byte race-world object: the base part (func_08AD023C), its vtables
// 0x08CBF5E8 / 0x08CBF654 and arena constants (+0x68..+0x8C), then each member built in place in the original's order
// (two 0x1C38-byte car slots at +0x608, the lists at +0x4490..+0x4508, the vtabled sub-objects at +0x4524..+0x45D4)
// with the scalar fields between them cleared or set (1.0 scales at +0x3FAC..+0x3FC4, 52.0 at +0x4624, 1.7778 at
// +0x462C). The sub-objects at +0x4538 / +0x458C / +0x45A4 / +0x45B4 / +0x45C4 and the ones returned by
// func_088CBFD4 / func_088CA548 / func_088C7F64 / func_08916474 are registered with the scheduler at +0x4584
// (func_08889D4C). Ends clearing +0x4120 (0x140 bytes) and four slot tables, func_0885DD70(self), and sizing the two
// vectors at +0x4270 / +0x427C to 4 (func_08B8E998).
void func_08B907F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x40u);
    const auto set = [&](std::uint32_t offset, std::uint32_t value) { put(rt, self + offset, value); };
    const auto zero = [&](std::initializer_list<std::uint32_t> offsets) { for (const std::uint32_t o : offsets) set(o, 0u); };
    const auto zero8 = [&](std::initializer_list<std::uint32_t> offsets) { for (const std::uint32_t o : offsets) put8(rt, self + o, 0u); };
    const auto build = [&](std::uint32_t constructor, std::uint32_t offset) { call_set(rt, ctx, constructor, {self + offset}); };
    build(0x08AD023Cu, 0u);
    set(0u, 0x08CBF5E8u);
    set(0x64u, 0x08CBF654u);
    set(0x68u, 0x00996000u);
    set(0x6Cu, 0x00065800u);
    set(0x70u, 0x00010000u);
    set(0x74u, 0x80u);
    set(0x78u, 0x000F0000u);
    set(0x8Cu, 0x00020000u);
    zero({0x7Cu, 0x80u, 0x84u, 0x88u, 0x90u, 0x94u, 0x98u});
    zero8({0x9Cu});
    build(0x08B22A74u, 0xA0u);
    build(0x0892BE4Cu, 0xD8u);
    build(0x08B225C8u, 0x340u);
    zero({0x5A0u, 0x5A4u});
    zero8({0x5A8u, 0x5A9u, 0x5AAu});
    zero({0x5ACu, 0x5B0u, 0x5B8u});
    build(0x08896CB0u, 0x5BCu);
    build(0x089187BCu, 0x5CCu);
    zero({0x5F0u, 0x5F4u, 0x5F8u, 0x5FCu});
    build(0x08893A2Cu, 0x600u);
    for (std::uint32_t k = 0u; k < 2u; ++k) build(0x0888AC24u, 0x608u + k * 0x1C38u);
    zero({0x3E78u, 0x3F50u, 0x3F54u});
    build(0x08865E94u, 0x3F58u);
    build(0x08892A7Cu, 0x3F80u);
    build(0x08894444u, 0x3F88u);
    build(0x08893F7Cu, 0x3F90u);
    put8(rt, self + 0x3FB9u, 1u);
    set(0x3FC8u, 1u);
    for (const std::uint32_t o : {0x3FC4u, 0x3FACu, 0x3FB0u, 0x3FBCu, 0x3FC0u}) put_float(rt, self + o, 1.0f);
    zero({0x3F98u, 0x3F9Cu, 0x3FA0u, 0x3FA4u});
    zero8({0x3FA8u});
    zero({0x3FB4u});
    zero8({0x3FB8u, 0x3FCCu});
    zero({0x3FD0u});
    zero8({0x3FD8u, 0x3FD9u, 0x3FDAu, 0x3FDBu});
    call_set(rt, ctx, 0x08B04D98u, {self + 0x3FDCu, 0u, 0u, 0u});
    call_set(rt, ctx, 0x088FA158u, {self + 0x3FE4u, self + 0x3FDCu});
    for (std::uint32_t k = 0u; k < 4u; ++k) zero({0x3FECu + k * 8u, 0x3FF0u + k * 8u});
    zero({0x400Cu, 0x4010u});
    put8(rt, frame.at(0u), 0u);
    call_set(rt, ctx, 0x08B8E4E0u, {self + 0x4014u, self + 0x4018u, frame.at(0u)});
    zero8({0x4018u, 0x4019u});
    build(0x08866388u, 0x401Cu);
    zero({0x4274u, 0x4278u, 0x4270u, 0x427Cu, 0x4280u, 0x4284u});
    build(0x08B8ED84u, 0x4490u);
    zero({0x44A8u, 0x44A4u, 0x44A0u});
    build(0x08B8ED84u, 0x44ACu);
    build(0x08B8ED84u, 0x44BCu);
    build(0x08B8ED84u, 0x44CCu);
    build(0x08B907C4u, 0x44DCu);
    build(0x08B8ED84u, 0x4508u);
    build(0x0890F1B0u, 0x4518u);
    set(0x4524u, 0x08CD70F8u);
    zero({0x452Cu, 0x4530u, 0x4528u});
    call_set(rt, ctx, 0x08B8EA8Cu, {self + 0x4528u, 8u});
    set(0x4534u, 0x08CBF440u);
    call_set(rt, ctx, 0x08889A14u, {self + 0x4538u, self + 0x4534u});
    set(0x4554u, 0x08CBF4B8u);
    set(0x4558u, 0x08CBF4E8u);
    call_set(rt, ctx, 0x08888370u, {self + 0x455Cu, self + 0x4554u, self + 0x4558u, self + 0x4540u});
    build(0x0888A600u, 0x4584u);
    set(0x4594u, 0x08CC4250u);
    set(0x4598u, 0x08CC4264u);
    zero({0x4590u});
    set(0x458Cu, 0x08CC4200u);
    zero({0x459Cu, 0x45A0u});
    build(0x088F2AF8u, 0x45A4u);
    call_set(rt, ctx, 0x088F9970u, {self + 0x45B4u, self + 0x4598u});
    build(0x088F2728u, 0x45C4u);
    set(0x45D4u, 0x08CC3660u);
    zero({0x45D8u});
    call_set(rt, ctx, 0x089170E0u, {self + 0x45DCu, 1u});
    put8(rt, self + 0x4620u, 1u);
    put_float(rt, self + 0x4624u, 52.0f);
    set(0x462Cu, 0x3FE38E39u);
    set(0x4658u, 0x08CC6838u);
    zero8({0x45F8u, 0x45F9u, 0x45FAu});
    zero({0x460Cu, 0x4610u, 0x4614u});
    zero8({0x4618u});
    zero({0x461Cu});
    zero8({0x4628u});
    zero({0x4630u, 0x4634u, 0x4638u});
    zero8({0x463Cu});
    zero({0x4640u, 0x4644u, 0x4648u, 0x464Cu});
    zero8({0x4650u, 0x4651u, 0x4652u, 0x4653u, 0x4654u});
    zero({0x465Cu, 0x4660u, 0x4664u, 0x4668u});
    build(0x08B28DCCu, 0x4670u);
    set(0x4658u, 0x08CC6850u);
    zero({0x4698u, 0x469Cu, 0x46A4u});
    const std::uint32_t scheduler = self + 0x4584u;
    call_set(rt, ctx, 0x08889BB4u, {scheduler, self + 0x4594u});
    for (const std::uint32_t o : {0x458Cu, 0x4538u, 0x45B4u, 0x45A4u, 0x45C4u}) call_set(rt, ctx, 0x08889D4Cu, {scheduler, self + o});
    for (const std::uint32_t source : {0x088CBFD4u, 0x088CA548u, 0x088C7F64u, 0x08916474u}) {
        const std::uint32_t part = call_set(rt, ctx, source, {});
        call_set(rt, ctx, 0x08889D4Cu, {scheduler, part});
    }
    call_set(rt, ctx, 0x08B36018u, {self + 0x4120u, 0u, 0x140u});
    zero8({0x45FBu});
    for (std::uint32_t k = 0u; k < 4u; ++k) {
        set(0x4260u + k * 4u, 0u);
        put16(rt, self + 0x3E7Cu + k * 2u, 0u);
        put16(rt, self + 0x3E84u + k * 2u, 0xFFFFu);
        put8(rt, self + 0x3E8Cu + k, 0u);
    }
    call_set(rt, ctx, 0x0885DD70u, {self});
    call_set(rt, ctx, 0x08B8E998u, {self + 0x4270u, 4u});
    call_set(rt, ctx, 0x08B8E998u, {self + 0x427Cu, 4u});
}

// One member of a script module built by build_module: its name string, the type name its constructor takes
// (func_08A52660), its vtable and its slot in the module.
struct ModuleMember {
    std::uint32_t name, type_name, vtable, slot;
};

} // namespace hot_batch_119
} // namespace gt::game

#define HOT119(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_119::name, gt::ReturnKind::kind)
// HOT119(0x088E29DCu, func_088E29DC, Word);  // batch 119: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT119(0x08B907F8u, func_08B907F8, Word);  // batch 119: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT119(0x08828D74u, func_08828D74, Word);  // batch 119: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT119(0x08834A8Cu, func_08834A8C, Word);  // batch 119: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT119(0x089645C4u, func_089645C4, Word);  // batch 119: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
