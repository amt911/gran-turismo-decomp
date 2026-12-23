// Main-session batch 894: constructors and small forwarders whose call chains the earlier seeds could not reach.
// Hand-written structured C from tools.disasm; delay slots read as "before the branch / call". The callee-saved
// registers the original keeps values in are set where the asm sets them (a callee may read them) and put back at the
// end; v0 / v1 / f0 end as the asm leaves them on every path. No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_894 {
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
// A guest call: v0 / v1 / f0 of the callee are what the next instruction sees, and a callee that sets no v0 hands
// the caller's own v0 on to the code after it.
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    return call_keep(rt, ctx, address, arguments, {});
}
inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// s0-s7, fp and ra are callee-saved: the body sets them where the asm sets them (a callee may read them) and the
// caller's values come back.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        fp_ = ctx.gpr[30];
        ra_ = ctx.gpr[31];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = fp_;
        ctx_.gpr[31] = ra_;
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8];
    u32 fp_;
    u32 ra_;
};

// 0x08A55338 (a0 = object, a1 = argument): 0x08A52AB0(a0, 0x08CF6ED8), then a tail call of 0x08A5524C with the two
// arguments it was given.
void func_08A55338(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    ctx.gpr[16] = argument;
    ctx.gpr[17] = self;
    call_keep(rt, ctx, 0x08A52AB0u, {self, 0x08CF6ED8u});
    tail_call(ctx, 0x08A5524Cu, {self, argument});
}

// 0x08A55A30: the same shape as 0x08A55338, tail-calling 0x08A55984.

// 0x08A55A70: identical body to 0x08A55A30.
void func_08A55A70(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    ctx.gpr[16] = argument;
    ctx.gpr[17] = self;
    call_keep(rt, ctx, 0x08A52AB0u, {self, 0x08CF6ED8u});
    tail_call(ctx, 0x08A55984u, {self, argument});
}

// 0x088704B0 (a0 = object, a1 = destination): reads the pointer at +0xC, copies its four floats at +0x30..+0x3C into the
// frame, and calls 0x08B4B114(destination, source, x, y, z) -- that callee builds the matrix at a1 and never writes v0,
// so v0 stays the source pointer.
void func_088704B0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 destination = ctx.gpr[5];
    const u32 source = word(rt, ctx.gpr[4] + 0xCu);
    const float x = float_at(rt, source + 0x30u);
    const float y = float_at(rt, source + 0x34u);
    const float z = float_at(rt, source + 0x38u);
    const float w = float_at(rt, source + 0x3Cu);
    put_float(rt, frame.at(0u), x);
    put_float(rt, frame.at(4u), y);
    put_float(rt, frame.at(8u), z);
    ctx.gpr[2] = source;
    ctx.fpr[12] = x;
    ctx.fpr[13] = y;
    ctx.fpr[14] = z;
    put_float(rt, frame.at(0xCu), w);
    call_keep(rt, ctx, 0x08B4B114u, {destination, source}, {x, y, z});
}

// 0x08985EE8 (a0 = object): base 0x089ECAE0, vtable at +0, a second table at +0x30 (+0xC into 0x08D74FD0) and the word
// at +0x34 cleared.

// 0x08A3EB50 (a0 = object): base 0x08A76ACC, vtable at +0, then a tail call of 0x08B215B8(member at +0x18, 0, 0, 0, 0).
void func_08A3EB50(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    ctx.gpr[16] = self;
    call_keep(rt, ctx, 0x08A76ACCu, {self});
    put(rt, self, 0x08CD1190u);
    ctx.gpr[2] = 0x08CD1190u;
    tail_call(ctx, 0x08B215B8u, {self + 0x18u, 0u, 0u, 0u, 0u});
}

// 0x089CC760 (a0 = object): base 0x08A5B828, vtable at +0 and the table 0x08D74FDC (0xC into 0x08D74FD0) at +0xC,
// +0x10 and +0x14.
void func_089CC760(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    ctx.gpr[16] = self;
    call_keep(rt, ctx, 0x08A5B828u, {self});
    put(rt, self + 0x14u, 0x08D74FD0u + 0xCu);
    put(rt, self, 0x08CCF240u);
    put(rt, self + 0x0Cu, 0x08D74FD0u + 0xCu);
    put(rt, self + 0x10u, 0x08D74FD0u + 0xCu);
    ctx.gpr[2] = 0x08CCF240u;
    ctx.gpr[3] = 0x08D74FD0u + 0xCu;
}

// 0x08A55058 (a0 = object): vtable 0x08CB75B8 at +0, 0x08C1D728(member at +0x38, the word at +0x40 of the object), then
// the vtable 0x08CB7440 and a tail call of 0x08A7D4E4 with the object.
void func_08A55058(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 member = ctx.gpr[4] + 0x38u;
    ctx.gpr[16] = self;
    put(rt, self, 0x08CB75B8u);
    const u32 argument = word(rt, member + 8u);
    call_keep(rt, ctx, 0x08C1D728u, {member, argument});
    put(rt, self, 0x08CB7440u);
    ctx.gpr[2] = 0x08CB7440u;
    tail_call(ctx, 0x08A7D4E4u, {self});
}

} // namespace
} // namespace new_batch_main_894
} // namespace gt::game

#define NEW894(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_894::name, gt::ReturnKind::kind)
NEW894(0x08A55338u, func_08A55338, Word);
NEW894(0x08A55A70u, func_08A55A70, Word);
NEW894(0x088704B0u, func_088704B0, Word);
NEW894(0x08A3EB50u, func_08A3EB50, Word);
NEW894(0x089CC760u, func_089CC760, Word);
NEW894(0x08A55058u, func_08A55058, Word);
