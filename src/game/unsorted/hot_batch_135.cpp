// Hot batch 135: functions only the routes that start from the user's finished save reach (spec
// docs/superpowers/specs/2026-10-23-savedata-routes-design.md), written by hand from `tools.disasm`; role words describe
// access shapes, none is a game name.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>

namespace gt::game {
namespace hot_batch_135 {
namespace {

using namespace gt::game::hot;

inline void take(psprecomp::AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call with the argument registers set like the original sets them before the jal (a0-a3 in order): what the
// callee does not take stays as the caller had it; v0 / v1 / f0 of the callee stay in the registers.
inline GuestResult call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address,
                            std::initializer_list<std::uint32_t> arguments, std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, floats);
    take(ctx, result);
    return result;
}

// Assigns the string `local` to *out (kAssign) unless out is the local itself, then destroys the local: the common
// ending of the string getters below.
void assign_and_destroy(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t out, std::uint32_t local) {
    ctx.gpr[4] = out;
    if (out != local) call_set(rt, ctx, 0x08A5BAD8u, {out, word(rt, local)});
    call_set(rt, ctx, 0x08A5B9ECu, {local});
}

} // namespace

// key = `lookup`(a1, &key); with no object *a2 yet, *a2 gets the string `make`(&local, key) (kAssign unless a2 is the
// local); with one, its virtual slot 0xF4(object, &string) gets `make`(&string, key). Two functions, two pairs.
void string_from_key(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t lookup, std::uint32_t make) {
    const std::uint32_t out = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    call_set(rt, ctx, lookup, {ctx.gpr[5], frame.at(8u)});
    const std::uint32_t object = word(rt, out);
    if (object == 0u) {
        call_set(rt, ctx, make, {frame.at(4u), word(rt, frame.at(8u))});
        assign_and_destroy(rt, ctx, out, frame.at(4u));
        return;
    }
    const std::uint32_t method = word(rt, word(rt, object) + 0xF4u);
    ctx.gpr[2] = word(rt, object);
    call_set(rt, ctx, make, {frame.at(0u), word(rt, frame.at(8u))});
    call_set(rt, ctx, method, {object, frame.at(0u)});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}
// A script native over a 16-bit field of the current entry (result a0, argc a2, argv a3). The context comes from
// func_088547C4(&local) (its object, func_08A5BB7C reporting 0x08C9D3BC when null, passed to func_08854678 and the local
// released). With arguments it sets the field of func_088A6608(context) to virtual slot 0x3C of the first argument
// (0x08C9D394 reported when null); without, it returns the field of func_088A65E8(context) as a value
// (func_08A85B1C(&local, field), kAssign to the result unless that is the local, the local released).
void half_field_native(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t offset, bool is_signed) {
    const std::uint32_t result = ctx.gpr[4];
    const auto argc = static_cast<std::int32_t>(ctx.gpr[6]);
    const std::uint32_t argv = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    const auto context_of = [&](std::uint32_t local) {
        call_set(rt, ctx, 0x088547C4u, {local});
        const std::uint32_t object = word(rt, local);
        ctx.gpr[4] = 0x08C9D3BCu;
        if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9D3BCu});
        const std::uint32_t context = call_set(rt, ctx, 0x08854678u, {object}).v0;
        call_set(rt, ctx, 0x08A5B9ECu, {local});
        return context;
    };
    if (argc > 0) {
        const std::uint32_t context = context_of(frame.at(8u));
        const std::uint32_t entry = call_set(rt, ctx, 0x088A6608u, {context}).v0;
        const std::uint32_t argument = word(rt, argv);
        if (argument == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9D394u});
        ctx.gpr[3] = word(rt, argument);
        ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x3Cu);
        const std::uint32_t value = call_set(rt, ctx, ctx.gpr[2], {argument}).v0;
        rt.memory().store16(entry + offset, static_cast<std::uint16_t>(value));
        return;
    }
    const std::uint32_t context = context_of(frame.at(4u));
    const std::uint32_t entry = call_set(rt, ctx, 0x088A65E8u, {context}).v0;
    const std::uint16_t raw = rt.memory().load16(entry + offset);
    const std::uint32_t field = is_signed ? static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int16_t>(raw))) : raw;
    call_set(rt, ctx, 0x08A85B1Cu, {frame.at(0u), field});
    assign_and_destroy(rt, ctx, result, frame.at(0u));
}
} // namespace hot_batch_135
} // namespace gt::game

#define HOT135(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_135::name, gt::ReturnKind::kind)
// HOT135(0x08AA8F88u, func_08AA8F88, Void);  // no comparable synthetic case yet
// HOT135(0x08AA9028u, func_08AA9028, Void);  // no comparable synthetic case yet
// HOT135(0x08AA90B8u, func_08AA90B8, Void);  // no comparable synthetic case yet
// HOT135(0x08AA93A8u, func_08AA93A8, Void);  // no comparable synthetic case yet
// HOT135(0x08AA9438u, func_08AA9438, Void);  // no comparable synthetic case yet
// HOT135(0x08AA9558u, func_08AA9558, Void);  // no comparable synthetic case yet
// HOT135(0x08851968u, func_08851968, Void);  // no comparable synthetic case yet
// HOT135(0x08851A6Cu, func_08851A6C, Void);  // no comparable synthetic case yet
// HOT135(0x08852EBCu, func_08852EBC, Void);  // no comparable synthetic case yet
// HOT135(0x08852FC0u, func_08852FC0, Void);  // no comparable synthetic case yet
// HOT135(0x088530C4u, func_088530C4, Void);  // no comparable synthetic case yet
// HOT135(0x088531C8u, func_088531C8, Void);  // no comparable synthetic case yet
// HOT135(0x088532CCu, func_088532CC, Void);  // no comparable synthetic case yet
// HOT135(0x088533D0u, func_088533D0, Void);  // no comparable synthetic case yet
// HOT135(0x088534D4u, func_088534D4, Void);  // no comparable synthetic case yet
// HOT135(0x088535D8u, func_088535D8, Void);  // no comparable synthetic case yet
// HOT135(0x088536DCu, func_088536DC, Void);  // no comparable synthetic case yet
// HOT135(0x088537E0u, func_088537E0, Void);  // no comparable synthetic case yet
// HOT135(0x088538E4u, func_088538E4, Void);  // no comparable synthetic case yet
// HOT135(0x088539E8u, func_088539E8, Void);  // no comparable synthetic case yet
// HOT135(0x08853AECu, func_08853AEC, Void);  // no comparable synthetic case yet
