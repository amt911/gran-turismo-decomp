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


// Releases the shared string whose data pointer sits at `slot` (the libstdc++ copy-on-write layout: the rep 0xC bytes
// before the data, its count at -4): unless it is the empty rep 0x08D74FD0, func_08B60804(&count, -1) steps the count
// and func_08B8542C(rep, frame) frees it when the old count was not positive. (As in hot_batch_128.)
void release_string(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t slot, std::uint32_t frame_base) {
    const std::uint32_t text = word(rt, slot);
    const std::uint32_t rep = text - 0xCu;
    ctx.gpr[4] = text - 4u;
    ctx.gpr[5] = 0xFFFFFFFFu;
    if (rep == 0x08D74FD0u) return;
    if (static_cast<std::int32_t>(call_set(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}).v0) > 0) return;
    call_set(rt, ctx, 0x08B8542Cu, {rep, frame_base});
}

} // namespace

// Reads 4 bytes through the stream's virtual slot 0x110 (self, &local, 4) and stores them in *a1 as a big-endian word
// (zero first, as the original). Two functions with this exact body: 0x08AA1B84 and 0x08AA1C2C.
void read_big_endian_word(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t out = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[6] = 4u;
    ctx.gpr[3] = word(rt, ctx.gpr[4]);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x110u);
    call_set(rt, ctx, ctx.gpr[2], {ctx.gpr[4], frame.at(0u), 4u});
    put(rt, out, 0u);
    std::uint32_t value = 0u;
    for (std::uint32_t i = 0; i < 4u; ++i) value = (value << 8u) | rt.memory().load8(frame.at(i));
    put(rt, out, value);
    ctx.gpr[2] = value;
    ctx.gpr[4] = value;
    ctx.gpr[3] = frame.at(4u);
    ctx.gpr[5] = frame.at(4u);
}

// The object at +4 (func_08A5BB7C reports 0x08CB30B0 when it is null), then a tail jump to `target`(object, a1).
void forward_checked(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    const std::uint32_t argument = ctx.gpr[5];
    const std::uint32_t object = word(rt, ctx.gpr[4] + 4u);
    ctx.gpr[4] = 0x08CB30B0u;
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB30B0u});
    tail_call(ctx, target, {object, argument});
}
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
void func_08851760(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { half_field_native(rt, ctx, 0x15Au, true); }
void func_08851864(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { half_field_native(rt, ctx, 0x158u, false); }

// The object a source local holds after `fill`(&local) (func_08A5BB7C reports `report` when null), passed to `use`; the
// local is released. Shared by the script natives below.
std::uint32_t use_filled(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t local, std::uint32_t fill,
                         std::initializer_list<std::uint32_t> fill_arguments, std::uint32_t report, std::uint32_t use) {
    call_set(rt, ctx, fill, fill_arguments);
    const std::uint32_t object = word(rt, local);
    ctx.gpr[4] = report;
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {report});
    const std::uint32_t value = call_set(rt, ctx, use, {object}).v0;
    call_set(rt, ctx, 0x08A5B9ECu, {local});
    return value;
}

// out = virtual slot 0x9C(out, object, &key) of `object`, the key a new 0x18-byte node (func_08A5BC20(0x18, 4),
// func_08A76ACC, vtable 0x08CB6B88, a copy of the name at +0x14 via func_08A6972C) held by func_08A76AB4(&key, &node);
// the name is a temporary func_08A69B3C(&tmp, text) destroyed with func_08A69D68. tmp, holder and key are stack slots.
void attribute_by_name(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object, std::uint32_t text,
                       std::uint32_t out, std::uint32_t tmp, std::uint32_t holder, std::uint32_t key) {
    const std::uint32_t method = word(rt, word(rt, object) + 0x9Cu);
    call_set(rt, ctx, 0x08A69B3Cu, {tmp, text});
    const std::uint32_t node = call_set(rt, ctx, 0x08A5BC20u, {0x18u, 4u}).v0;
    call_set(rt, ctx, 0x08A76ACCu, {node});
    put(rt, node, 0x08CB6B88u);
    call_set(rt, ctx, 0x08A6972Cu, {node + 0x14u, tmp});
    put(rt, holder, node);
    call_set(rt, ctx, 0x08A76AB4u, {key, holder});
    call_set(rt, ctx, 0x08A69D68u, {tmp});
    call_set(rt, ctx, method, {out, object, key});
    call_set(rt, ctx, 0x08A5B9ECu, {key});
}

// Batch 158: more members of the 0x08AA91F8 family (tools.family_rows), verified by synthetic cases.
void func_08AA8F88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_checked(rt, ctx, 0x08C313ACu); }
void func_08AA9028(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_checked(rt, ctx, 0x08C3139Cu); }
void func_08AA90B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_checked(rt, ctx, 0x08C3138Cu); }
void func_08AA93A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_checked(rt, ctx, 0x08C31324u); }
void func_08AA9438(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_checked(rt, ctx, 0x08C24C48u); }
void func_08AA9558(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { forward_checked(rt, ctx, 0x08C312FCu); }
// Batch 160: more members of the 0x08851864 family (tools.family_rows), verified by synthetic cases.
void func_08851968(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { half_field_native(rt, ctx, 0x134u, false); }
void func_08851A6C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { half_field_native(rt, ctx, 0x136u, false); }
void func_08852EBC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { half_field_native(rt, ctx, 0x108u, false); }
void func_08852FC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { half_field_native(rt, ctx, 0x10Au, false); }
void func_088530C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { half_field_native(rt, ctx, 0x10Cu, false); }
void func_088531C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { half_field_native(rt, ctx, 0x10Eu, false); }
void func_088532CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { half_field_native(rt, ctx, 0x110u, false); }
void func_088533D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { half_field_native(rt, ctx, 0x112u, false); }
void func_088534D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { half_field_native(rt, ctx, 0x114u, false); }
void func_088535D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { half_field_native(rt, ctx, 0x116u, false); }
void func_088536DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { half_field_native(rt, ctx, 0x118u, false); }
void func_088537E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { half_field_native(rt, ctx, 0x11Au, false); }
void func_088538E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { half_field_native(rt, ctx, 0x11Cu, false); }
void func_088539E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { half_field_native(rt, ctx, 0x11Eu, false); }
void func_08853AEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { half_field_native(rt, ctx, 0x120u, false); }
} // namespace hot_batch_135
} // namespace gt::game

#define HOT135(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_135::name, gt::ReturnKind::kind)
HOT135(0x08AA1B84u, read_big_endian_word, Word);
HOT135(0x08851760u, func_08851760, Void);
HOT135(0x08851864u, func_08851864, Void);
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
