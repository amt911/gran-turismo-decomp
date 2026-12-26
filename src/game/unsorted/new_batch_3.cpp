// New batch 3 (functions the extra seeds made emittable). Phase A functions, structured C from tools.disasm.
// Comparable by synthetic cases (likely): the lookup getters (a0 + a name constant, one load) and the destructor-shaped functions whose
// callees only read the object; to verify: B5A-style "call then tail call" shapes read through a0 only.
// Before registering: run the four audits (frame_audit, literal_check, sp_loads, arg_reads) and the synthetic gate; drop what never compares.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_3 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }

enum class Load { Word, Half, Byte, UnsignedByte };

// The getters: v1 = lookup(a0, name); a null answer gives `fallback`, else the field at `offset` of the answer, loaded as `kind`; v0 = v1.
void lookup_getter(Runtime &rt, AllegrexContext &ctx, u32 lookup, u32 name, Load kind, u32 offset, u32 fallback) {
    GuestFrame frame(ctx, 0x10u);
    const u32 found = call(rt, ctx, lookup, {ctx.gpr[4], name});
    u32 value = fallback;
    if (found != 0u) {
        const u32 at = found + offset;
        switch (kind) {
        case Load::Word: value = word(rt, at); break;
        case Load::Half: value = static_cast<u32>(signed_half(rt, at)); break;
        case Load::Byte: value = static_cast<u32>(signed_byte(rt, at)); break;
        case Load::UnsignedByte: value = rt.memory().load8(at); break;
        }
    }
    ctx.gpr[3] = value;
    ctx.gpr[2] = value;
}

// A destructor-shaped function: the vtable word is stored at *this before the first call (it sits in the call's delay slot), s0 holds
// this for the call, the frame is popped and the work goes on in a tail call; v0 is the first call's result.
struct Saved {
    AllegrexContext &ctx;
    u32 s0;
    explicit Saved(AllegrexContext &c) : ctx(c), s0(c.gpr[16]) {}
    ~Saved() { ctx.gpr[16] = s0; }
};
void destroy_then_tail(Runtime &rt, AllegrexContext &ctx, u32 vtable, u32 first_call, u32 tail, u32 tail_argument_offset, bool through_pointer) {
    const u32 self = ctx.gpr[4];
    u32 result;
    u32 argument;
    {
        Saved saved(ctx);
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = self;
        put(rt, self, vtable);
        result = call(rt, ctx, first_call, {self});
        argument = through_pointer ? word(rt, self + 4u) : self + tail_argument_offset;
        ctx.gpr[2] = result;
    }
    tail_call(ctx, tail, {argument});
}
// The other shape: the vtable is stored first, the first call gets this + offset (the add sits in the call's delay slot), then a tail call with this.
void store_then_destroy_member(Runtime &rt, AllegrexContext &ctx, u32 vtable, u32 offset, u32 first_call, u32 tail) {
    const u32 self = ctx.gpr[4];
    u32 result;
    {
        Saved saved(ctx);
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = self;
        put(rt, self, vtable);
        result = call(rt, ctx, first_call, {self + offset});
    }
    ctx.gpr[2] = result;
    tail_call(ctx, tail, {self});
}

void func_08A12834(Runtime &rt, AllegrexContext &ctx) { destroy_then_tail(rt, ctx, 0x08CD03E0u, 0x08A1256Cu, 0x089E4C98u, 0u, false); }
void func_08A20FA8(Runtime &rt, AllegrexContext &ctx) { destroy_then_tail(rt, ctx, 0x08CD0918u, 0x08A20858u, 0x08A780B0u, 0u, false); }
void func_08A450DC(Runtime &rt, AllegrexContext &ctx) { destroy_then_tail(rt, ctx, 0x08CBE340u, 0x08A4455Cu, 0x08A780B0u, 0u, false); }
void func_08AD590C(Runtime &rt, AllegrexContext &ctx) { destroy_then_tail(rt, ctx, 0x08CD6EA0u, 0x08AD5834u, 0x08AD7DF8u, 0u, false); }
void func_08931C6C(Runtime &rt, AllegrexContext &ctx) { destroy_then_tail(rt, ctx, 0x08CC67A8u, 0x08931B20u, 0x08937B04u, 0u, true); }
void func_089F0B80(Runtime &rt, AllegrexContext &ctx) { store_then_destroy_member(rt, ctx, 0x08CCFA50u, 0xCu, 0x08B0B0FCu, 0x08A5BB5Cu); }
} // namespace
} // namespace new_batch_3
} // namespace gt::game

#define NEW3(address, name, kind) GT_DECOMP(address, gt::game::new_batch_3::name, gt::ReturnKind::kind)
NEW3(0x08931C6Cu, func_08931C6C, Word);
NEW3(0x089F0B80u, func_089F0B80, Word);
NEW3(0x08A12834u, func_08A12834, Word);
NEW3(0x08A20FA8u, func_08A20FA8, Word);
NEW3(0x08A450DCu, func_08A450DC, Word);
NEW3(0x08AD590Cu, func_08AD590C, Word);
