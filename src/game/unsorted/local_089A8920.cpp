// Functions that share the helpers of this file.
#include "gt/globals/08CCA.hpp"
#include "gt/globals/08D6C.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A8.hpp"
#include "gt/types/08B5.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Constructs the object at self: runs func_08965984, installs the vtable 0x08CCA250 and stores the float pair at +0x24 / +0x28.
u32 construct_float_pair(Game &game, u32 self, u32 arg, u32 value, float x, float y) {
    {
        GT_FRAME(0x20u);
        func_08965984(game, self, arg, value);
    }
    constexpr u32 table = methods_08CCA250;
    put_float(game, self + 0x28u, y);
    put(game, self, table);
    put_float(game, self + 0x24u, x);
    return table;
}

// Builds a temporary object on the stack with `build`, assigns it to self and destroys the temporary. Returns self.
template <typename Build>
u32 assign_built(Game &game, u32 self, Build build) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    build(address_of(local_0));
    func_08A76ABC(game, self, &local_0);
    gt_core_holder_destroy(game, &local_0);
    return self;
}

} // namespace

// Adds the 64-bit result of func_08B6F37C(seconds * 60) to the 64-bit counter at self+0x108 (low) / +0x10C (high).
GT_FUNCTION(0x089A8920u, func_089A8920, Void, (Game &game, Ptr<Object_089A8920> self, float seconds)) {
    const float scaled = psp_mul(seconds, 60.0f);
    u64 amount = 0u;
    {
        GT_FRAME(0x10u);
        amount = func_08B6F37C(game, scaled);
    }
    const u32 low = self->f108;
    const u32 high = self->f10C;
    const u32 sum = low + static_cast<u32>(amount);
    const u32 carry = sum < low ? 1u : 0u;
    self->f108 = sum;
    self->f10C = high + static_cast<u32>(amount >> 32) + carry;
}

// Constructor with a float pair (x at +0x24, y at +0x28) and vtable 0x08CCA250; returns the vtable address (left in v0).
GT_FUNCTION(0x089C3634u, func_089C3634, Word, (Game &game, Ptr<Object_08965984> self, u32 arg, u32 value, float x, float y)) {
    return construct_float_pair(game, self, arg, value, x, y);
}

// Constructor with a float pair (x at +0x24, y at +0x28) and vtable 0x08CCA250.
GT_FUNCTION(0x089C3684u, func_089C3684, Void, (Game &game, Ptr<Object_08965984> self, u32 arg, u32 value, float x, float y)) {
    construct_float_pair(game, self, arg, value, x, y);
}

// Assigns to self a long object built from src and its words at +0x18 / +0x1C. Returns self.
GT_FUNCTION(0x08A5DFD0u, func_08A5DFD0, Word, (Game &game, Ptr<Object_08A5D750> self, Ptr<Object_08A5DFD0_1> src)) {
    const u32 low = src->f18;
    const u32 high = src->f1C;
    return assign_built(game, self, [&](u32 temporary) { adhoc_new_long_object(game, temporary, src, low, high); });
}

// Assigns to self an integer object built from the word at src+0x14. Returns self.
GT_FUNCTION(0x08A85BF0u, func_08A85BF0, Word, (Game &game, Ptr<Object_08A8548C> self, Ptr<Object_08A85BF0_1> src)) {
    const u32 value = src->f14;
    return assign_built(game, self, [&](u32 temporary) { adhoc_new_integer_object(game, temporary, value); });
}

// The graphics library's enable / disable table: a state number maps to a bit of the state block, which func_08B54F54 sets.
// 0x77 and 0x78 clear a byte (+0x148 / +0x240) and set a flag of the flag word (+0x6C) themselves; other states touch nothing.
GT_FUNCTION(0x08B54FB8u, func_08B54FB8, Word, (Game &game, u32 state)) {
    constexpr Ptr<render::State> gu_state = &render_state;
    const auto set_bit = [&](u32 bit) { return func_08B54F54(game, gu_state, 1u << (bit & 31u)); };
    const auto set_state_flag = [&](Ptr<u8> byte, u32 flag) {
        const u32 flags = gu_state->pending | flag;
        *byte = 0u;
        gu_state->pending = flags;
        return flags;
    };
    const u32 index = state - 0x64u;
    if (state < 0x6Eu) {
        if (state >= 0x6Cu) return set_bit(index);
        if (state == 2u) return set_bit(7u);
        if (state >= 2u && index < 7u) return set_bit(index);
        return 0u;
    }
    if (state == 0x77u) return set_state_flag(address_of(gu_state->scissor_on), render::Pending::Scissor);
    if (state < 0x78u) {
        if (state - 0x6Fu < 7u) return set_bit(index);
        return 0u;
    }
    if (state == 0x78u) return set_state_flag(address_of(gu_state->material_from_vertex_on), render::Pending::Material);
    if (state == 0x8002u) return set_bit(0xAu);
    return 0x8002u;
}

} // namespace gt::game
