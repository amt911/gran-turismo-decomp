// Structured rewrites of functions from 089C5148 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0896.hpp"
#include "gt/types/089C.hpp"
#include "gt/types/08A4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089C5148 {

using namespace gt::game::structured;

namespace {

// add.s / mul.s with the first operand's NaN winning, as the original: the host compiler may swap the operands of + and *.
static float add_zr455(float a, float b) { return std::isnan(a) ? a + 0.0f : a + b; }
static float mul_zr455(float a, float b) { return std::isnan(a) ? a + 0.0f : psp_mul(a, b); }

} // namespace

} // namespace st_089C5148
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089C5148;

// Returns the element count of the vector at object+0x160+0xC*index, where index is the word at object+0x178.
GT_FUNCTION(0x089CDFC4u, count_current_vector_elements, Word, (Game &game, Ptr<Object_0896E9F4_1> object)) {
    const u32 index = object->style.f88;
    const Ptr<Object_089CDFC4_vector> vector = object + index * 0xCu + 0x160u;
    const u32 begin = vector->f0;
    const u32 end = vector->f4;
    return static_cast<u32>(signed_of(end - begin) >> 2);
}

// (owner, value): pushes value into the vector at owner + 0x14. A full vector (end == limit) goes to 0x08C1ABE0(list, end, value);
// otherwise 0x08A40C24 builds the element at a non-null end and the end advances by 4.
GT_FUNCTION(0x08A413B0u, push_back_value, Void, (Game &game, Ptr<Object_08A413B0> owner, Ptr<u32> value)) {
    const Ptr<Object_08C1ABE0> list = address_of(owner->list);
    u32 end;
    {
        GT_FRAME(0x10u);
        end = list->end;
        const u32 limit = list->capacity;
        if (end != limit) {
            if (end != 0u) {
                func_08A40C24(game, end, value);
                end = list->end;
            }
            list->end = end + 4u;
            return;
        }
    }
    insert_holder_into_vector(game, list, end, value);
}

// (-, source, a2, other): builds two holders on the frame (0x08A40E90 from other, 0x08A40CF8 from source), checks the second's
// object for null, pushes the first into that object's vector with 0x08A413B0 and destroys both holders.
GT_FUNCTION(0x08A41414u, mDomNodeList_push, Word, (Game &game, u32, u32 source, u32 third, u32 other)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, first_holder, 4u);
    GT_LOCAL(u32, second_holder, 0u);
    mDomNode_holder_from(game, &first_holder, other);
    mDomNodeList_holder_from(game, &second_holder, source);
    const Ptr<Object_08A413B0> object = second_holder;
    if (object == 0u) gt_core_null_object_check(game);
    push_back_value(game, object, &first_holder);
    gt_core_holder_destroy(game, &second_holder);
    return gt_core_holder_destroy(game, &first_holder);
}

} // namespace gt::game
