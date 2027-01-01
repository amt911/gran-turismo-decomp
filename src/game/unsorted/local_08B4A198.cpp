// Functions that share the helpers of this file.
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08BC.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

namespace {

u32 refcount_decrement(Game &game, u32 address) {
    const u32 old = word(game, address);
    put(game, address, old - 1u);
    return old;
}

void release_object(Game &game, u32 object) {
    if (object == 0u) return;
    if (refcount_decrement(game, object + 4u) != 1u) return;
    call_virtual(game, object, 8u, {object});
    if (refcount_decrement(game, object + 8u) != 1u) return;
    call_virtual(game, object, 0xCu, {object});
}

void release_object_second_count(Game &game, u32 object) {
    if (object == 0u) return;
    if (refcount_decrement(game, object + 8u) != 1u) return;
    call_virtual(game, object, 0xCu, {object});
}

// The same destructor shape whose body ends with a tail call of 0x08B64654(this) after the frame is popped.
void destroy_members_then_tail(Game &game, u32 self, u32 vtable, u32 base_vtable, u32 last_vtable, u32 tail) {
    {
        GT_FRAME(0x10u);
        put(game, self, vtable);
        release_object(game, word(game, self + 0xA0u));
        release_object(game, word(game, self + 0x98u));
        release_object(game, word(game, self + 0x8Cu));
        release_object(game, word(game, self + 0x84u));
        put(game, self, base_vtable);
        release_object(game, word(game, self + 0x2Cu));
        release_object_second_count(game, word(game, self + 0x24u));
        put(game, self, last_vtable);
    }
    call_address(game, tail, {self});
}

float atanh_ratio(float x) {
    const float one = 1.0f;
    const float x2 = x * x;
    float x3 = x * x2;
    float term_den = x2 * std::bit_cast<float>(0x3FD8A1AAu);
    float x4 = x * x3;
    x3 = x3 * std::bit_cast<float>(0x3FADF6FFu);
    float x5 = x * x4;
    x4 = x4 * std::bit_cast<float>(0x3F5A0E95u);
    float numerator = x + x3;
    float x6 = x * x5;
    term_den = term_den + x4;
    x5 = x5 * std::bit_cast<float>(0x3EF9ABFEu);
    float x7 = x * x6;
    x6 = x6 * std::bit_cast<float>(0x3E01D871u);
    float x8 = x * x7;
    numerator = numerator + x5;
    x7 = x7 * std::bit_cast<float>(0x3D1DB830u);
    term_den = term_den + x6;
    x8 = x8 * std::bit_cast<float>(0x3B29A972u);
    numerator = numerator + x7;
    x8 = x8 + one;
    term_den = term_den + x8;
    return numerator / term_den;
}

// vtable 0x08CC5608, then the members at 0x148, 0x140, 0x50, 0x48 and 0x3C released, and the pointer at 0x54 freed by
// 08B93554(this-0xC, frame) unless it sits on the sentinel 0x08D75298 or 08B60804(p-4, -1) still counts references.
// The body then calls 0x08BD7388(this); 0x08BD99B4 additionally calls 0x08B64654(this), and v0 is the last call's.
void destroy_members_bd_void(Game &game, u32 self, bool extra_call) {
    GT_FRAME(0x20u);
    put(game, self, methods_08CC5608);
    release_object(game, word(game, self + 0x148u));
    release_object(game, word(game, self + 0x140u));
    const u32 buffer = word(game, self + 0x54u);
    const u32 inner = buffer - 0xCu;
    if (inner != data_shared_empty_cell) {
        const u32 users = exchange_and_add(game, buffer - 4u, 0xFFFFFFFFu);
        if (!(static_cast<s32>(users) > 0)) free_memory_3(game, inner);
    }
    release_object(game, word(game, self + 0x50u));
    release_object(game, word(game, self + 0x48u));
    release_object(game, word(game, self + 0x3Cu));
    destroy_shared_pointer_members(game, self);
    if (extra_call) operator_delete(game, self);
}

} // namespace

GT_FUNCTION(0x08B4A198u, compute_arctangent, Float, (Game &, float x)) {
    const float pi_over_two = std::bit_cast<float>(0x3FC90FDBu);
    float result;
    if (x <= 1.0f) {
        if (-1.0f <= x) {
            result = atanh_ratio(x);
        } else {
            result = atanh_ratio(-1.0f / x) - pi_over_two;
        }
    } else {
        result = atanh_ratio(-1.0f / x) + pi_over_two;
    }
    return result;
}

GT_FUNCTION(0x08BC1538u, Class_08CC5200_destroy_and_free, Void, (Game &game, Ptr<Object_08BC12AC> self)) {
    destroy_members_then_tail(game, self, methods_08CC5200, methods_08CC5220, methods_08CC3000, 0x08B64654u);
}

GT_FUNCTION(0x08BD045Cu, Class_08CC53A0_destroy, Word, (Game &game, Ptr<Object_08BCF958_2> self)) {
    GT_FRAME(0x10u);
    self->method_table = pointer_cast<Object_08BCF828_table>(methods_08CC53A0);
    release_object(game, self->fA0);
    release_object(game, self->f98);
    release_object(game, self->f8C);
    release_object(game, self->f84);
    self->method_table = pointer_cast<Object_08BCF828_table>(methods_08CC53C0);
    release_object(game, self->f2C);
    release_object_second_count(game, self->inner_object.next.f0);
    self->method_table = pointer_cast<Object_08BCF828_table>(methods_08CC3000);
    return methods_08CC3000;
}

GT_FUNCTION(0x08BD06E8u, Class_08CC53A0_destroy_and_free, Void, (Game &game, Ptr<Object_08BCF958_2> self)) {
    destroy_members_then_tail(game, self, methods_08CC53A0, methods_08CC53C0, methods_08CC3000, 0x08B64654u);
}

GT_FUNCTION(0x08BD99B4u, Class_08CC5608_destroy_and_free, Void, (Game &game, Ptr<Object_08BD668C_2> self)) {
    destroy_members_bd_void(game, self, true);
}

} // namespace gt::game
