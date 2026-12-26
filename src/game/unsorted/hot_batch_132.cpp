// Hot batch 132: functions of 500+ instructions the 11-route gate reaches, written by hand from `tools.disasm`;
// role words describe access shapes, none is a game name.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>
#include <vector>
#include <optional>

namespace gt::game {
namespace hot_batch_132 {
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
// The same with float arguments in f12-f15 as well.
inline GuestResult call_setf(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments,
                             std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, float_arguments);
}
// A virtual call `object->slot(...)`: `lw v1, 0(object); lw v0, slot(v1); jalr v0`, both registers set like the original sets them.
inline std::uint32_t call_virtual_at(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object, std::uint32_t slot,
                                     std::initializer_list<std::uint32_t> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_set(rt, ctx, ctx.gpr[2], arguments);
}
inline std::uint32_t byte_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load8(address); }
inline std::uint32_t half_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load16(address); }
inline void put8(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
inline std::uint32_t sext8(std::uint32_t value) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int8_t>(value))); }
inline std::uint32_t sext16(std::uint32_t value) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int16_t>(value))); }
inline std::int32_t signed_of(std::uint32_t value) { return static_cast<std::int32_t>(value); }
// The Allegrex div's quotient: -1 (numerator >= 0) or 1 when dividing by zero, 0x80000000 for 0x80000000 / -1.
inline std::int32_t allegrex_div(std::int32_t numerator, std::int32_t denominator) {
    if (denominator == 0) return numerator >= 0 ? -1 : 1;
    if (numerator == INT32_MIN && denominator == -1) return INT32_MIN;
    return numerator / denominator;
}

// The lock pair several of these wrap their body in: func_08B344E0(lock) before, a tail jump to func_08B3457C(lock) after.
constexpr std::uint32_t kLock = 0x08B344E0u;
constexpr std::uint32_t kUnlock = 0x08B3457Cu;
// The value-object pair of the 0x08A5xxxx library: func_08A5BAD8(dst, src->+0) assigns, func_08A5B9EC(object) destroys.
constexpr std::uint32_t kAssign = 0x08A5BAD8u;
constexpr std::uint32_t kDestroy = 0x08A5B9ECu;

// The end of a function that built a value object in its frame at `temporary`: assigned to `target` (skipped when the
// target is that temporary itself), then the temporary is destroyed.
inline void keep_temporary(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target, std::uint32_t temporary) {
    if (target != temporary) call_set(rt, ctx, kAssign, {target, word(rt, temporary)});
    call_set(rt, ctx, kDestroy, {temporary});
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

// A script class's method table: func_08B86FB0(*holder, name, method) for each pair, *holder read again each time (an
// empty one first reported through func_08A5BB7C(report)); with `tail` the last registration is the function's tail jump.
inline void register_methods(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t holder,
                             std::uint32_t report, const std::uint32_t (*methods)[2], std::size_t count, bool tail) {
    for (std::size_t index = 0u; index < count; ++index) {
        const std::uint32_t object = word(rt, holder);
        if (object == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {report});
        if (tail && index + 1u == count) return tail_call(ctx, 0x08B86FB0u, {object, methods[index][0], methods[index][1]});
        (void)call_set(rt, ctx, 0x08B86FB0u, {object, methods[index][0], methods[index][1]});
    }
}

// A script class definition (func_08822920's shape): the class object is made at begin (symbol, func_08A5BC20(0x5C, 4),
// func_08A54F3C(object, symbol, size), held at `handle` through func_08A52AB0), each attribute's value is built as a
// chain (a typed object or a plain value, then up to two 0x44-byte boxes), added by func_08A535A4(class, &name, &value,
// a3, flags) and its holders released last to first; finish hands the class to func_08A7CE50(owner, &class), keeps it
// in a global and releases the handle. An empty class / owner is reported through func_08A5BB7C first, as the original.
class ClassBuilder {
public:
    struct Field {
        std::uint32_t offset;
        std::uint32_t value;
    };
    ClassBuilder(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, const GuestFrame &frame, std::uint32_t handle,
                 std::uint32_t report)
        : rt_(rt), ctx_(ctx), frame_(frame), handle_(handle), report_(report) {}
    void begin(std::uint32_t symbol_slot, std::uint32_t symbol, std::uint32_t size, std::uint32_t object_slot) {
        (void)call_set(rt_, ctx_, 0x08A69B3Cu, {sp(symbol_slot), symbol});
        const std::uint32_t object = call_set(rt_, ctx_, 0x08A5BC20u, {0x5Cu, 4u});
        (void)call_set(rt_, ctx_, 0x08A54F3Cu, {object, sp(symbol_slot), size});
        put(rt_, sp(object_slot), object);
        (void)call_set(rt_, ctx_, 0x08A52AB0u, {handle_, sp(object_slot)});
        (void)call_set(rt_, ctx_, 0x08A69D68u, {sp(symbol_slot)});
    }
    void typed(std::uint32_t size, std::uint32_t type_slot, std::uint32_t type, std::initializer_list<Field> fields,
               std::uint32_t object_slot, std::uint32_t holder_slot) {
        const std::uint32_t object = call_set(rt_, ctx_, 0x08A5BC20u, {size, 4u});
        (void)call_set(rt_, ctx_, 0x08A69B3Cu, {sp(type_slot), type});
        (void)call_set(rt_, ctx_, 0x08A52660u, {object, sp(type_slot)});
        (void)call_set(rt_, ctx_, 0x08A69D68u, {sp(type_slot)});
        for (const Field &field : fields) put(rt_, object + field.offset, field.value);
        put(rt_, sp(object_slot), object);
        hold(holder_slot, object_slot);
    }
    void plain(std::uint32_t maker, std::uint32_t slot) {
        (void)call_set(rt_, ctx_, maker, {sp(slot)});
        held_.push_back(slot);
    }
    void box(std::uint32_t inner_slot, std::uint32_t n, std::uint32_t object_slot, std::uint32_t holder_slot) {
        const std::uint32_t object = call_set(rt_, ctx_, 0x08A5BC20u, {0x44u, 4u});
        (void)call_set(rt_, ctx_, 0x08A5B70Cu, {object, sp(inner_slot), n});
        put(rt_, sp(object_slot), object);
        hold(holder_slot, object_slot);
    }
    template <typename Build>
    void define(std::uint32_t name_slot, std::uint32_t name, std::uint32_t value_slot, std::uint32_t a3, std::uint32_t flags,
                const Build &build) {
        const std::uint32_t target = word(rt_, handle_);
        if (target == 0u) (void)call_set(rt_, ctx_, 0x08A5BB7Cu, {report_});
        (void)call_set(rt_, ctx_, 0x08A69B3Cu, {sp(name_slot), name});
        held_.clear();
        build();
        (void)call_set(rt_, ctx_, 0x08A535A4u, {target, sp(name_slot), sp(value_slot), a3, flags});
        for (auto slot = held_.rbegin(); slot != held_.rend(); ++slot) (void)call_set(rt_, ctx_, 0x08A5B9ECu, {sp(*slot)});
        (void)call_set(rt_, ctx_, 0x08A69D68u, {sp(name_slot)});
    }
    void finish(std::uint32_t owner, std::uint32_t report, std::uint32_t global) {
        if (owner == 0u) (void)call_set(rt_, ctx_, 0x08A5BB7Cu, {report});
        (void)call_set(rt_, ctx_, 0x08A7CE50u, {owner, handle_});
        put(rt_, global, word(rt_, handle_));
        (void)call_set(rt_, ctx_, 0x08A5B9ECu, {handle_});
    }

private:
    std::uint32_t sp(std::uint32_t offset) const { return frame_.at(offset); }
    void hold(std::uint32_t holder_slot, std::uint32_t object_slot) {
        (void)call_set(rt_, ctx_, 0x08A52AB0u, {sp(holder_slot), sp(object_slot)});
        held_.push_back(holder_slot);
    }
    psprecomp::Runtime &rt_;
    psprecomp::AllegrexContext &ctx_;
    const GuestFrame &frame_;
    std::uint32_t handle_;
    std::uint32_t report_;
    std::vector<std::uint32_t> held_;
};

} // namespace

} // namespace hot_batch_132
} // namespace gt::game

#define HOT132(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_132::name, gt::ReturnKind::kind)
