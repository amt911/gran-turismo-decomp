// Functions that share the helpers of this file.
#include "gt/globals/08CB9.hpp"
#include "gt/globals/08CBA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// --- the "advance a pointer inside a range pair" family ----------------------------------------------------------
// 0x08C4130C, 0x08C41374, 0x08C415A4, 0x08C4160C, 0x08C41674, 0x08C41934 and 0x08C41A04 (a0 = four-word range table,
// a1 = pointer to the advance): the word pointed at is moved into the range it falls in — the table's word 0 is the base of
// the first range, word 1 of the second, word 2 and 3 delimit the two ranges — and the moved pointer is stored back; v0 is it
// too. A zero advance stays zero (the store happens on that path as well).
void advance_in_range(Game &game, u32 table, u32 holder) {
    const u32 advance = word(game, holder);
    u32 result = 0u;
    if (advance != 0u) {
        const u32 first = word(game, table);
        const u32 second = word(game, table + 4u);
        const u32 third = word(game, table + 8u);
        const u32 fourth = word(game, table + 0xCu);
        u32 base = first;
        if (fourth != 0u || second != 0u) {
            if (third < fourth) {
                base = advance < fourth ? first : second;
            } else {
                base = advance < third ? second : first;
            }
        }
        result = base + advance;
    }
    put(game, holder, result);
}

// --- objects whose inline member is released through its vtable ---------------------------------------------------
// 0x0892B974, 0x0880A048, 0x0880AEC4 and 0x0880BDC8 (a0 = this, the member at this + member): the vtable word(s) are stored
// (one, or two with the second at +0x38), the member — {pointer, owned} at this + member — is released through the first
// virtual of its vtable when present, both words cleared, and the object finishes through `finish`.
u32 store_vtables_and_release(Game &game, u32 self, u32 member, u32 first_vtable, u32 second_vtable, u32 finish) {
    GT_FRAME(0x10u);
    put(game, self, first_vtable);
    if (second_vtable != 0u) put(game, self + 0x38u, second_vtable);
    const u32 held = word(game, self + member + 4u);
    if (held != 0u) {
        const u32 inner = word(game, held);
        call_pointer(game, word(game, inner), {held, word(game, self + member)});
        put(game, self + member + 4u, 0u);
        put(game, self + member, 0u);
    }
    frame.close();
    return call_address(game, finish, {self}).v0;
}

// --- lookups through a vtable that answer a float ----------------------------------------------------------------
// 0x089DA558 and 0x089DA768 (a0 = this, a1 = an index): the member at +0x8C may first correct the index through the
// virtual at vtable +0x1C8 (answer - index - 1), then the virtual at +0x1D0(this, index) names an object whose float at
// +0x14 (0x089DA558) or +0x18 (0x089DA768) is the answer, in f0.
float lookup_float(Game &game, u32 self, u32 index, u32 offset) {
    GT_FRAME(0x10u);
    const u32 vtable = word(game, self);
    const u32 second_slot = word(game, vtable + 0x1D0u);
    if (u8_at(game, self + 0x8Cu) != 0u) {
        const u32 corrected = call_pointer(game, word(game, vtable + 0x1C8u), {self, index}).v0;
        index = corrected - index - 1u;
    }
    const u32 object = call_pointer(game, second_slot, {self, index}).v0;
    return float_at(game, object + offset);
}

} // namespace

GT_FUNCTION(0x0880A048u, mRenderControl_destroy, Word, (Game &game, Ptr<mRenderControl> self)) {
    return store_vtables_and_release(game, self, 0x118u, methods_of_mRenderControl, methods_08CB9ED0, 0x08A0298Cu);
}

GT_FUNCTION(0x0880BDC8u, mSceneFace_destroy, Word, (Game &game, Ptr<mSceneFace> self)) {
    return store_vtables_and_release(game, self, 0xE8u, methods_of_mSceneFace, methods_08CBA380, 0x0896BC0Cu);
}

GT_FUNCTION(0x089DA768u, mInterpolator_getTension, Float, (Game &game, Ptr<Object_089DA768> self, u32 index)) {
    return lookup_float(game, self, index, 0x18u);
}

GT_FUNCTION(0x08C4130Cu, advance_array_base_in_range, Void, (Game &game, Ptr<Object_08AF7460_1> table, Ptr<Object_08C4130C_1> holder)) {
    advance_in_range(game, table, holder);
}

GT_FUNCTION(0x08C41374u, func_08C41374, Void, (Game &game, Ptr<Object_08AF7460_1> table, Ptr<Object_08C41374_1> holder)) {
    advance_in_range(game, table, holder);
}

GT_FUNCTION(0x08C415A4u, func_08C415A4, Void, (Game &game, Ptr<Object_08AF7460_1> table, Ptr<Object_08C415A4_1> holder)) {
    advance_in_range(game, table, holder);
}

GT_FUNCTION(0x08C4160Cu, advance_two_step_array_base, Void, (Game &game, Ptr<Object_08AF7460_1> table, Ptr<Object_08C4160C_1> holder)) {
    advance_in_range(game, table, holder);
}

GT_FUNCTION(0x08C41674u, func_08C41674, Void, (Game &game, Ptr<Object_08AF7460_1> table, Ptr<Object_08C41674_1> holder)) {
    advance_in_range(game, table, holder);
}

GT_FUNCTION(0x08C41934u, func_08C41934, Void, (Game &game, Ptr<Object_08AF7460_1> table, u32 holder)) {
    advance_in_range(game, table, holder);
}

GT_FUNCTION(0x08C41A04u, func_08C41A04, Void, (Game &game, Ptr<Object_08AF7460_1> table, u32 holder)) {
    advance_in_range(game, table, holder);
}

} // namespace gt::game
