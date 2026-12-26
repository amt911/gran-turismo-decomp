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
