// Functions that share the helpers of this file.
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08CCF.hpp"
#include "gt/globals/08CD0.hpp"
#include "gt/globals/08CD1.hpp"
#include "gt/globals/08CD2.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08CD5.hpp"
#include "gt/types/08A7.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// bound_node(out, _, first, second, third) with the member's vtable: the same bound-call node as batch 104's
// register_three_method_property (its template, named there). Symbol_from_text(sp + 8); a 0x2C-byte object from allocate_memory(0x2C, 4)
// initialised by Class_08CD4730_construct(object, sp + 8) gets the vtable and the three two-word pairs first / second / third at
// +0x14 / +0x1C / +0x24; Symbol_release(sp + 8) releases the temporary; the object goes into a counted pointer on the
// stack (func_08A5D414), call_method_with_resolved_value(out, pointer) takes it and gt_core_holder_destroy releases the pointer (its v0 back).
// The original tests first[0] against 0x08B867AC and first[1] against 0 on the way, and stores the same two words on
// every path.
u32 bound_node_u32(Game &game, u32 destination, u32 text, u32 first, u32 second, u32 third, u32 vtable) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08A7C5C8_1, local_4, 4u);
    put(game, frame.at(0x10u), destination);
    const u32 first_pair_low = word(game, first), first_pair_high = word(game, first + 4u);
    const u32 second_pair_low = word(game, second), third_pair_low = word(game, third), second_pair_high = word(game, second + 4u);
    const u32 third_pair_high = word(game, third + 4u);
    Symbol_from_text(game, frame.at(8u), text);
    const u32 object = allocate_memory(game, 0x2Cu, 4u);
    Class_08CD4730_construct(game, object, frame.at(8u));
    put(game, object, vtable);
    put(game, object + 0x18u, first_pair_high);
    put(game, object + 0x14u, first_pair_low);
    put(game, object + 0x20u, second_pair_high);
    put(game, object + 0x1Cu, second_pair_low);
    put(game, object + 0x28u, third_pair_high);
    put(game, object + 0x24u, third_pair_low);
    Symbol_release(game, frame.at(8u));
    local_0 = object;
    func_08A5D414(game, &local_4.value_holder, address_of(local_0));
    call_method_with_resolved_value(game, word(game, frame.at(0x10u)), &local_4);
    return gt_core_holder_destroy(game, &local_4.value_holder);
}

// bound_node(out, _, first, second, third) with the member's vtable: the same bound-call node as batch 104's
// register_three_method_property (its template, named there). Symbol_from_text(sp + 8); a 0x2C-byte object from allocate_memory(0x2C, 4)
// initialised by Class_08CD4730_construct(object, sp + 8) gets the vtable and the three two-word pairs first / second / third at
// +0x14 / +0x1C / +0x24; Symbol_release(sp + 8) releases the temporary; the object goes into a counted pointer on the
// stack (func_08A5D414), call_method_with_resolved_value(out, pointer) takes it and gt_core_holder_destroy releases the pointer (its v0 back).
// The original tests first[0] against 0x08B867AC and first[1] against 0 on the way, and stores the same two words on
// every path.
void bound_node_void(Game &game, u32 destination, u32 text, u32 first, u32 second, u32 third, u32 vtable) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08A7C5C8_1, local_4, 4u);
    put(game, frame.at(0x10u), destination);
    const u32 method_low = word(game, first), method_high = word(game, first + 4u);
    const u32 pair_1c_low = word(game, second), pair_24_low = word(game, third), pair_1c_high = word(game, second + 4u);
    const u32 pair_24_high = word(game, third + 4u);
    Symbol_from_text(game, frame.at(8u), text);
    const u32 object = allocate_memory(game, 0x2Cu, 4u);
    Class_08CD4730_construct(game, object, frame.at(8u));
    put(game, object, vtable);
    put(game, object + 0x18u, method_high);
    put(game, object + 0x14u, method_low);
    put(game, object + 0x20u, pair_1c_high);
    put(game, object + 0x1Cu, pair_1c_low);
    put(game, object + 0x28u, pair_24_high);
    put(game, object + 0x24u, pair_24_low);
    Symbol_release(game, frame.at(8u));
    local_0 = object;
    func_08A5D414(game, &local_4.value_holder, address_of(local_0));
    call_method_with_resolved_value(game, word(game, frame.at(0x10u)), &local_4);
    gt_core_holder_destroy(game, &local_4.value_holder);
}

} // namespace

// Template of its family (a pending member; the other members are the batch 161 rows below).
GT_FUNCTION(0x08B8C6BCu, construct_u32_bound_node, Word, (Game &game, u32 destination, u32 text, u32 first, u32 second, u32 third)) {
    return bound_node_u32(game, destination, text, first, second, third, methods_08CBE9C8);
}

GT_FUNCTION(0x08BEA0C8u, func_08BEA0C8, Void, (Game &game, u32 destination, u32 text, u32 first, u32 second, u32 third)) {
    bound_node_void(game, destination, text, first, second, third, methods_08CCDCD8);
}

GT_FUNCTION(0x08BEA3C0u, func_08BEA3C0, Void, (Game &game, u32 destination, u32 text, u32 first, u32 second, u32 third)) {
    bound_node_void(game, destination, text, first, second, third, methods_08CCDB70);
}

GT_FUNCTION(0x08BEAA6Cu, func_08BEAA6C, Void, (Game &game, u32 destination, u32 text, u32 first, u32 second, u32 third)) {
    bound_node_void(game, destination, text, first, second, third, methods_08CCDB28);
}

GT_FUNCTION(0x08BEE27Cu, make_bound_value_node, Word, (Game &game, u32 destination, u32 text, u32 first, u32 second, u32 third)) {
    return bound_node_u32(game, destination, text, first, second, third, methods_08CCE0B0);
}

GT_FUNCTION(0x08BEFF44u, func_08BEFF44, Void, (Game &game, u32 destination, u32 text, u32 first, u32 second, u32 third)) {
    bound_node_void(game, destination, text, first, second, third, methods_08CCE258);
}

GT_FUNCTION(0x08BF00C0u, func_08BF00C0, Void, (Game &game, u32 destination, u32 text, u32 first, u32 second, u32 third)) {
    bound_node_void(game, destination, text, first, second, third, methods_08CCE1C8);
}

GT_FUNCTION(0x08BF1B9Cu, make_scroll_clip_u32_bound_node, Word, (Game &game, u32 destination, u32 text, u32 first, u32 second, u32 third)) {
    return bound_node_u32(game, destination, text, first, second, third, methods_08CCE450);
}

GT_FUNCTION(0x08BF1D18u, func_08BF1D18, Void, (Game &game, u32 destination, u32 text, u32 first, u32 second, u32 third)) {
    bound_node_void(game, destination, text, first, second, third, methods_08CCE408);
}

GT_FUNCTION(0x08BF1E94u, func_08BF1E94, Void, (Game &game, u32 destination, u32 text, u32 first, u32 second, u32 third)) {
    bound_node_void(game, destination, text, first, second, third, methods_08CCE330);
}

GT_FUNCTION(0x08BF2010u, func_08BF2010, Void, (Game &game, u32 destination, u32 text, u32 first, u32 second, u32 third)) {
    bound_node_void(game, destination, text, first, second, third, methods_08CCE2E8);
}

GT_FUNCTION(0x08BF43B0u, Class_08CCE698_construct, Void, (Game &game, u32 destination, u32 text, u32 first, u32 second, u32 third)) {
    bound_node_void(game, destination, text, first, second, third, methods_08CCE698);
}

GT_FUNCTION(0x08BF5CF0u, Class_08CCE880_construct, Void, (Game &game, u32 destination, u32 text, u32 first, u32 second, u32 third)) {
    bound_node_void(game, destination, text, first, second, third, methods_08CCE880);
}

GT_FUNCTION(0x08BF7F60u, create_bound_method_node, Void, (Game &game, u32 destination, u32 text, u32 first, u32 second, u32 third)) {
    bound_node_void(game, destination, text, first, second, third, methods_08CCE958);
}

GT_FUNCTION(0x08BF80DCu, create_bound_method_node_2, Void, (Game &game, u32 destination, u32 text, u32 first, u32 second, u32 third)) {
    bound_node_void(game, destination, text, first, second, third, methods_08CCE8C8);
}

GT_FUNCTION(0x08BFAF4Cu, func_08BFAF4C, Void, (Game &game, u32 destination, u32 text, u32 first, u32 second, u32 third)) {
    bound_node_void(game, destination, text, first, second, third, methods_08CCEC90);
}

GT_FUNCTION(0x08BFB0C8u, func_08BFB0C8, Void, (Game &game, u32 destination, u32 text, u32 first, u32 second, u32 third)) {
    bound_node_void(game, destination, text, first, second, third, methods_08CCEC00);
}

GT_FUNCTION(0x08BFB244u, func_08BFB244, Void, (Game &game, u32 destination, u32 text, u32 first, u32 second, u32 third)) {
    bound_node_void(game, destination, text, first, second, third, methods_08CCEBB8);
}

GT_FUNCTION(0x08BFB3C0u, func_08BFB3C0, Void, (Game &game, u32 destination, u32 text, u32 first, u32 second, u32 third)) {
    bound_node_void(game, destination, text, first, second, third, methods_08CCEB70);
}

GT_FUNCTION(0x08BFD5E4u, make_void_bound_node, Void, (Game &game, u32 destination, u32 text, u32 first, u32 second, u32 third)) {
    bound_node_void(game, destination, text, first, second, third, methods_08CCEE38);
}

GT_FUNCTION(0x08BFEE30u, make_void_bound_node_2, Void, (Game &game, u32 destination, u32 text, u32 first, u32 second, u32 third)) {
    bound_node_void(game, destination, text, first, second, third, methods_08CCEF68);
}

GT_FUNCTION(0x08BFFF08u, make_u32_bound_node, Word, (Game &game, u32 destination, u32 text, u32 first, u32 second, u32 third)) {
    return bound_node_u32(game, destination, text, first, second, third, methods_08CCF0C8);
}

GT_FUNCTION(0x08C00084u, make_void_bound_node_3, Void, (Game &game, u32 destination, u32 text, u32 first, u32 second, u32 third)) {
    bound_node_void(game, destination, text, first, second, third, methods_08CCF080);
}

GT_FUNCTION(0x08C02DC0u, construct_u32_binding_node, Word, (Game &game, u32 destination, u32 text, u32 first, u32 second, u32 third)) {
    return bound_node_u32(game, destination, text, first, second, third, methods_08CCF3F8);
}

GT_FUNCTION(0x08C02F3Cu, construct_binding_node, Void, (Game &game, u32 destination, u32 text, u32 first, u32 second, u32 third)) {
    bound_node_void(game, destination, text, first, second, third, methods_08CCF3B0);
}

GT_FUNCTION(0x08C030B8u, construct_binding_node_2, Void, (Game &game, u32 destination, u32 text, u32 first, u32 second, u32 third)) {
    bound_node_void(game, destination, text, first, second, third, methods_08CCF368);
}

GT_FUNCTION(0x08C03608u, make_void_bound_node_4, Void, (Game &game, u32 destination, u32 text, u32 first, u32 second, u32 third)) {
    bound_node_void(game, destination, text, first, second, third, methods_08CCF2D8);
}

GT_FUNCTION(0x08C04964u, create_bound_node, Void, (Game &game, u32 destination, u32 text, u32 first, u32 second, u32 third)) {
    bound_node_void(game, destination, text, first, second, third, methods_08CCF580);
}

GT_FUNCTION(0x08C04AE0u, create_bound_node_2, Void, (Game &game, u32 destination, u32 text, u32 first, u32 second, u32 third)) {
    bound_node_void(game, destination, text, first, second, third, methods_08CCF538);
}

GT_FUNCTION(0x08C04DD8u, create_bound_node_3, Void, (Game &game, u32 destination, u32 text, u32 first, u32 second, u32 third)) {
    bound_node_void(game, destination, text, first, second, third, methods_08CCF460);
}

GT_FUNCTION(0x08C06AC0u, func_08C06AC0, Void, (Game &game, u32 destination, u32 text, u32 first, u32 second, u32 third)) {
    bound_node_void(game, destination, text, first, second, third, methods_08CCF6E8);
}

GT_FUNCTION(0x08C06DB8u, func_08C06DB8, Void, (Game &game, u32 destination, u32 text, u32 first, u32 second, u32 third)) {
    bound_node_void(game, destination, text, first, second, third, methods_08CCF658);
}

GT_FUNCTION(0x08C08198u, func_08C08198, Word, (Game &game, u32 destination, u32 text, u32 first, u32 second, u32 third)) {
    return bound_node_u32(game, destination, text, first, second, third, methods_08CCF868);
}

GT_FUNCTION(0x08C08490u, func_08C08490, Void, (Game &game, u32 destination, u32 text, u32 first, u32 second, u32 third)) {
    bound_node_void(game, destination, text, first, second, third, methods_08CCF7D8);
}

GT_FUNCTION(0x08C09964u, func_08C09964, Void, (Game &game, u32 destination, u32 text, u32 first, u32 second, u32 third)) {
    bound_node_void(game, destination, text, first, second, third, methods_08CCF9A0);
}

GT_FUNCTION(0x08C09AE0u, func_08C09AE0, Void, (Game &game, u32 destination, u32 text, u32 first, u32 second, u32 third)) {
    bound_node_void(game, destination, text, first, second, third, methods_08CCF958);
}

GT_FUNCTION(0x08C0B838u, func_08C0B838, Void, (Game &game, u32 destination, u32 text, u32 first, u32 second, u32 third)) {
    bound_node_void(game, destination, text, first, second, third, methods_08CCFBB8);
}

GT_FUNCTION(0x08C102A8u, construct_color_object_bound_node, Void, (Game &game, u32 destination, u32 text, u32 first, u32 second, u32 third)) {
    bound_node_void(game, destination, text, first, second, third, methods_08CCFEF8);
}

GT_FUNCTION(0x08C12674u, func_08C12674, Void, (Game &game, u32 destination, u32 text, u32 first, u32 second, u32 third)) {
    bound_node_void(game, destination, text, first, second, third, methods_08CD0158);
}

GT_FUNCTION(0x08C1296Cu, func_08C1296C, Void, (Game &game, u32 destination, u32 text, u32 first, u32 second, u32 third)) {
    bound_node_void(game, destination, text, first, second, third, methods_08CD0080);
}

GT_FUNCTION(0x08C14CA4u, func_08C14CA4, Void, (Game &game, u32 destination, u32 text, u32 first, u32 second, u32 third)) {
    bound_node_void(game, destination, text, first, second, third, methods_08CD0308);
}

GT_FUNCTION(0x08C14E20u, func_08C14E20, Void, (Game &game, u32 destination, u32 text, u32 first, u32 second, u32 third)) {
    bound_node_void(game, destination, text, first, second, third, methods_08CD02C0);
}

GT_FUNCTION(0x08C1DB8Cu, create_structure_bound_node, Word, (Game &game, u32 destination, u32 text, u32 first, u32 second, u32 third)) {
    return bound_node_u32(game, destination, text, first, second, third, methods_08CD1F68);
}

GT_FUNCTION(0x08C1E9A0u, create_array_bound_node, Word, (Game &game, u32 destination, u32 text, u32 first, u32 second, u32 third)) {
    return bound_node_u32(game, destination, text, first, second, third, methods_08CD22D0);
}

GT_FUNCTION(0x08C2CA48u, create_h, Void, (Game &game, u32 destination, u32 text, u32 first, u32 second, u32 third)) {
    bound_node_void(game, destination, text, first, second, third, methods_08CD4418);
}

GT_FUNCTION(0x08C36E64u, create_h_2, Void, (Game &game, u32 destination, u32 text, u32 first, u32 second, u32 third)) {
    bound_node_void(game, destination, text, first, second, third, methods_08CD5648);
}

} // namespace gt::game
