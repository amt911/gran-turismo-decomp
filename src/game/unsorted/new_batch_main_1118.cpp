// New batch main 1118: constructor and copy-constructor shapes, written by hand from `tools/disasm` as structured C
// (named locals, `G[n]` only at the call boundary). Draft batch, not yet verified by the differential gate; the input
// shapes of its arguments live in gt-ops/shapes/shapes_main1118.txt. Three shapes repeat: the copy constructor over
// 0x08A782D8 (the base copies a small map's head word), the vtable constructors that hand the member at +0x14 on to a
// tail call, and the constructors that only store the vtable and clear their members.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1118 {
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

// Saves the caller's callee-saved registers (16 = s0 ... 18 = s2) and restores them on scope exit: the end state
// compares them, so a shape that saves one must give the same value back.
class SavedRegisters {
public:
    SavedRegisters(AllegrexContext &ctx, std::initializer_list<unsigned> registers) : ctx_(ctx) {
        for (const unsigned reg : registers) {
            indexes_[count_] = reg;
            values_[count_] = ctx.gpr[reg];
            ++count_;
        }
    }
    ~SavedRegisters() {
        for (unsigned i = 0; i < count_; ++i) ctx_.gpr[indexes_[i]] = values_[i];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    unsigned indexes_[8]{};
    u32 values_[8]{};
    unsigned count_{};
};

enum class Field { Word, Half, Byte, Float };

// The copy constructors: the base ctor at `base` copies the object at `other` (it reads other's word at +0xC and the
// node pointer at +0x10, whose null keeps the copy shallow), then the field at `offset` of `other` is copied into
// `this` and the vtable word stored at +0; v0 is that vtable word and v1 the copied value (as the asm leaves them).
void copy_ctor(Runtime &rt, AllegrexContext &ctx, u32 base, u32 vtable, u32 offset, Field field) {
    const u32 self = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    {
        SavedRegisters saved(ctx, {16u, 17u});
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = self;
        ctx.gpr[17] = other;
        call(rt, ctx, base, {self, other});
        u32 value = 0;
        switch (field) {
        case Field::Word:
        case Field::Float:  // lwc1 / swc1 move the bits, they do not convert
            value = word(rt, other + offset);
            put(rt, self + offset, value);
            break;
        case Field::Half:
            value = rt.memory().load16(other + offset);
            rt.memory().store16(self + offset, static_cast<std::uint16_t>(value));
            break;
        case Field::Byte:
            value = rt.memory().load8(other + offset);
            rt.memory().store8(self + offset, static_cast<std::uint8_t>(value));
            break;
        }
        ctx.gpr[3] = value;
        put(rt, self, vtable);
        ctx.gpr[2] = vtable;
    }
}

// The vtable constructors that hand a member on: the base ctor at `base` runs with (this, a1), the vtable word is stored
// at +0, and the member at +0x14 along with the argument saved at entry goes to `tail`; v0 is the base's result.
void ctor_member_tail(Runtime &rt, AllegrexContext &ctx, u32 base, u32 vtable, u32 tail, u32 second) {
    const u32 self = ctx.gpr[4];
    u32 result;
    {
        SavedRegisters saved(ctx, {16u, 17u});
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = self;
        ctx.gpr[17] = second;
        result = call(rt, ctx, base, {self, ctx.gpr[5]});
        put(rt, self, vtable);
    }
    ctx.gpr[2] = result;
    tail_call(ctx, tail, {self + 0x14u, second});
}

// The constructors that leave the members to their base: the base ctor at `base` runs with (this, a1), the vtable word
// is stored at +0; v0 is that word.
void base_ctor_vtable(Runtime &rt, AllegrexContext &ctx, u32 base, u32 vtable) {
    const u32 self = ctx.gpr[4];
    {
        SavedRegisters saved(ctx, {16u});
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = self;
        call(rt, ctx, base, {self, ctx.gpr[5]});
        put(rt, self, vtable);
        ctx.gpr[2] = vtable;
    }
}

// --- the assignment constructor and the two container constructors --------------------------------------------------
} // namespace
} // namespace new_batch_main_1118
} // namespace gt::game

#define NEW1118(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1118::name, gt::ReturnKind::kind)
