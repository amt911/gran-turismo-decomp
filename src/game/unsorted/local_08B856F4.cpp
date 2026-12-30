// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 copy_range(Game &game, u32 source, u32 last, u32 destination, u32 callee) {
    GT_FRAME(0x10u);
    if (source != last) {
        do {
            if (destination != 0u) (void)call_address(game, callee, {destination, source});
            source += 4u;
            destination += 4u;
        } while (last != source);
    }
    return destination;
}

// walk_nodes_virtual (all its branches are taken by the routes): for each node from *self to *end_iterator (a node's word 0 is the next node, word 4 the object), vtable[offset](object, x); v0 = x.
u32 walk_nodes_virtual(Game &game, u32 self, u32 end_iterator, u32 x, u32 offset) {
    u32 node = word(game, self);
    const u32 end = word(game, end_iterator);
    {
        GT_FRAME(0x10u);
        if (node != end) {
            do {
                const u32 object = word(game, node + 4u);
                (void)call_pointer(game, word(game, word(game, object) + offset), {object, x});
                node = word(game, node);
            } while (node != end);
        }
    }
    return x;
}

// walk_nodes_virtual (all its branches are taken by the routes): for each node from *self to *end_iterator (a node's word 0 is the next node, word 4 the object), vtable[offset](object, x); v0 = x.
void walk_nodes_virtual_void(Game &game, u32 self, u32 end_iterator, u32 x, u32 offset) {
    u32 node = word(game, self);
    const u32 end = word(game, end_iterator);
    {
        GT_FRAME(0x10u);
        if (node != end) {
            do {
                const u32 object = word(game, node + 4u);
                (void)call_pointer(game, word(game, word(game, object) + offset), {object, x});
                node = word(game, node);
            } while (node != end);
        }
    }
}

// clamp_step: the two-bound step shared by clamp_element_flag_relocation and clamp_rect_relocation_step. `limits` holds the bounds (+8 lower, +12 upper) and the
// words +0 / +4 added to the value; the result replaces *p, and is v0.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): the word +4 nonzero while +12 is 0 (loads the lower bound +8 in
// the delay slot of the bne, as when +12 is set), and a lower bound at or above the upper one (r2 = value < lower in the branch's delay slot, then
// word +4 when it holds, else word +0).
void clamp_step_void(Game &game, u32 limits, u32 p) {
    const u32 x = word(game, p);
    u32 result = 0u;
    if (x != 0u) {
        const u32 upper = word(game, limits + 12u);
        u32 lower = 0u;
        bool bounded = true;
        if (upper != 0u) {
            lower = word(game, limits + 8u);
        } else if (word(game, limits + 4u) != 0u) {
            lower = word(game, limits + 8u);
        } else {
            bounded = false;
            result = word(game, limits) + x;
        }
        if (bounded) {
            u32 base;
            if (lower < upper) base = x < upper ? word(game, limits) : word(game, limits + 4u);
            else base = x < lower ? word(game, limits + 4u) : word(game, limits);
            result = base + x;
        }
    }
    put(game, p, result);
}

} // namespace

// copy_construct_holder_symbols(first, last, dest) -> dest after the copy, as copy_construct_symbol_range with Holder_copy_3 (branches the routes do not take: see copy_range).
GT_FUNCTION(0x08B856F4u, copy_construct_holder_symbols, Void, (Game &game, u32 first, u32 last, u32 dest)) {
    (void)(copy_range(game, first, last, dest, 0x08A76ABCu));
}

// copy_construct_symbol_range(first, last, dest) -> dest after the copy: dest[i] (when not null) is built from first[i] by Symbol_copy(dest, element)
// (branches the routes do not take: see copy_range).
GT_FUNCTION(0x08C250A0u, copy_construct_symbol_range, Word, (Game &game, u32 first, u32 last, u32 dest)) {
    return copy_range(game, first, last, dest, 0x08A6972Cu);
}

// call_fourth_method_on_nodes(begin*, end*, x) -> x: the nodes from *begin to *end, vtable[12](object, x) on each node's object (word +4).
GT_FUNCTION(0x08C3F42Cu, call_fourth_method_on_nodes, Void, (Game &game, Ptr<Object_08C3F42C> self, Ptr<Object_08C3F42C_1> end, u32 x)) {
    walk_nodes_virtual_void(game, self, end, x, 12u);
}

// call_first_method_on_nodes(begin*, end*, x) -> x: the same with vtable[0].
GT_FUNCTION(0x08C3F490u, call_first_method_on_nodes, Word, (Game &game, Ptr<Object_08C3F490> self, Ptr<Object_08C3F490_1> end, Ptr<Object_08AF1068_1> x)) {
    return walk_nodes_virtual(game, self, end, x, 0u);
}

GT_FUNCTION(0x08C3FEB8u, clamp_rect_relocation_step, Void, (Game &game, Ptr<Object_08AF7460_1> limits, u32 p)) {
    clamp_step_void(game, limits, p);
}

// Batch 141 (2026-10-25): the rest of this family, which no route reaches — verified by synthetic cases.
GT_FUNCTION(0x08C4015Cu, func_08C4015C, Void, (Game &game, Ptr<Object_08AF7460_1> limits, Ptr<Object_08C4015C_1> p)) {
    clamp_step_void(game, limits, p);
}

GT_FUNCTION(0x08C4022Cu, clamp_slot_for_clear_flag, Void, (Game &game, Ptr<Object_08AF7460_1> limits, Ptr<Object_08C4022C_1> p)) {
    clamp_step_void(game, limits, p);
}

GT_FUNCTION(0x08C40294u, func_08C40294, Void, (Game &game, Ptr<Object_08AF7460_1> limits, u32 p)) {
    clamp_step_void(game, limits, p);
}

GT_FUNCTION(0x08C402FCu, prepare_array_relocation_copy, Void, (Game &game, Ptr<Object_08AF7460_1> limits, Ptr<Object_08C402FC_1> p)) {
    clamp_step_void(game, limits, p);
}

GT_FUNCTION(0x08C40364u, clamp_slot_for_advance_counter, Void, (Game &game, Ptr<Object_08AF7460_1> limits, Ptr<Object_08C40364_1> p)) {
    clamp_step_void(game, limits, p);
}

// clamp_element_flag_relocation(limits, p) / clamp_rect_relocation_step(limits, p): *p = 0 for a zero *p; else *p = *p + (limits word +0 or +4, chosen by comparing *p with the bounds
// +8 and +12); v0 = the new *p. Unsigned compares. Branches the routes do not take: see clamp_step.
GT_FUNCTION(0x08C4045Cu, clamp_element_flag_relocation, Void, (Game &game, Ptr<Object_08AF7460_1> limits, Ptr<Object_08AF7684> p)) {
    clamp_step_void(game, limits, p);
}

GT_FUNCTION(0x08C405D4u, func_08C405D4, Void, (Game &game, Ptr<Object_08AF7460_1> limits, u32 p)) {
    clamp_step_void(game, limits, p);
}

GT_FUNCTION(0x08C407B4u, func_08C407B4, Void, (Game &game, Ptr<Object_08AF7460_1> limits, u32 p)) {
    clamp_step_void(game, limits, p);
}

GT_FUNCTION(0x08C4089Cu, func_08C4089C, Void, (Game &game, Ptr<Object_08AF7460_1> limits, u32 p)) {
    clamp_step_void(game, limits, p);
}

GT_FUNCTION(0x08C40DECu, clamp_array_word_relocation, Void, (Game &game, Ptr<Object_08AF7460_1> limits, u32 p)) {
    clamp_step_void(game, limits, p);
}

GT_FUNCTION(0x08C40E54u, clamp_array_holder_relocation, Void, (Game &game, Ptr<Object_08AF7460_1> limits, Ptr<Object_08C40E54_1> p)) {
    clamp_step_void(game, limits, p);
}

GT_FUNCTION(0x08C40F3Cu, func_08C40F3C, Void, (Game &game, Ptr<Object_08AF7460_1> limits, u32 p)) {
    clamp_step_void(game, limits, p);
}

GT_FUNCTION(0x08C410DCu, func_08C410DC, Void, (Game &game, Ptr<Object_08AF7460_1> limits, Ptr<Object_08C410DC_1> p)) {
    clamp_step_void(game, limits, p);
}

GT_FUNCTION(0x08C4123Cu, func_08C4123C, Void, (Game &game, Ptr<Object_08AF7460_1> limits, u32 p)) {
    clamp_step_void(game, limits, p);
}

GT_FUNCTION(0x08C412A4u, func_08C412A4, Void, (Game &game, Ptr<Object_08AF7460_1> limits, Ptr<u32> p)) {
    clamp_step_void(game, limits, p);
}

GT_FUNCTION(0x08C414ACu, func_08C414AC, Void, (Game &game, Ptr<Object_08AF7460_1> limits, Ptr<Object_08C414AC_1> p)) {
    clamp_step_void(game, limits, p);
}

} // namespace gt::game
