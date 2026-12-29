// Functions from 08A58000 on, in address order.
#include "gt/globals/08CAF.hpp"
#include "gt/globals/08CB7.hpp"
#include "gt/globals/08CB8.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CD2.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08CF0.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CF7.hpp"
#include "gt/globals/08CFE.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08A58014u, func_08A58014, Word, (Game &game, Ptr<Object_08A54104_1> self)) {
    {
        GT_FRAME(0x10u);
        {
            self->f0 = pointer_cast<Object_08A56CD8_table>(methods_08CB7730);
            gt_core_holder_destroy(game, self + 0x18u);
            gt_core_holder_destroy(game, self + 0x18u - 4u);
        }
    }
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

// 0x08A58458: s2 = a0 (out), s1 = a1 (holder); obj = 0x08A5BC20(0x20, 4); 0x08A58394(obj, holder); local = obj;
// 0x08A76AB4(out, &local); v0 = its result. frame 0x20.
GT_FUNCTION(0x08A58458u, func_08A58458, Word, (Game &game, Ptr<u32> out, u32 holder)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08A54104_1> object = func_08A5BC20(game, 0x20u, 4u);
    func_08A58394(game, object, holder);
    put(game, frame.at(0u), object);
    return func_08A76AB4(game, out, frame.at(0u));
}

// 0x08A58518 (a0 = holder): object = word(holder+0x14) (the assert 0x08A5BB7C with 0x08CAF798 if null), then the
// virtual at +0x120 on the object; v0 = (result + 15) rounded down to 16.
GT_FUNCTION(0x08A58518u, func_08A58518, Word, (Game &game, Ptr<Object_08A58518> holder)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08A58518_object> object = holder->f14;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 method = object->f0->f120;
    const u32 answer = call_pointer(game, method, {object}).v0;
    return (answer + 0xFu) & 0xFFFFFFF0u;  // ins $v0, $zero, 0, 4
}

// 0x08A58564 (a0 = this, a1 = destination): the size comes from word(this+0x1C) or, when null, from word(this+0x18)+0xC
// (0x08A5BB7C asserts on both being null); 0x08B79A88(a1, size, slot 0x120 of word(this+0x14)); then the same slot again
// rounds its answer up to 16. v0 = a1 + that rounded size.
GT_FUNCTION(0x08A58564u, func_08A58564, Word, (Game &game, Ptr<Object_08A58564> self, Ptr<Object_0880D054_2> destination)) {
    GT_FRAME(0x20u);
    Ptr<u8> size = self->f1C;
    if (size == 0u) {
        const Ptr<Object_08A58564_holder> holder = self->f18;
        if (holder == 0u) gt_core_null_object_check(game);
        size = holder->fC;
    }
    Ptr<Object_08A58564_object> object = self->f14;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 amount = call_pointer(game, object->f0->f120, {object}).v0;
    gt_libc_memcpy(game, destination, size, amount);
    object = self->f14;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 written = call_pointer(game, object->f0->f120, {object}).v0;
    return destination + ((written + 0xFu) & ~0xFu);
}

GT_FUNCTION(0x08A588CCu, func_08A588CC, Word, (Game &game)) {
    return g_08CF6E40;
}

GT_FUNCTION(0x08A588D8u, func_08A588D8, Word, (Game &game)) {
    return func_08A588CC(game);
}

GT_FUNCTION(0x08A588E0u, func_08A588E0, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    GT_FRAME(0x10u);
    answer = func_08A9212C(game); result = answer;
    g_08CF6E40 = answer;
    return result;
}

GT_FUNCTION(0x08A58904u, func_08A58904, Word, (Game &game)) {
    g_08CF6E40 = 0u;
    return ((data_08CFEE40) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A58974u, func_08A58974, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, &g_08CF6E2C, text_08CAF86C, 0x3Cu, 0x08A588E0u, 0x08A58DE0u, 0x08A58904u);
    }
    return 0xFFFFu;
}

// Calls 08A76AAC with a2 in a stack slot passed by address; returns a0.
GT_FUNCTION(0x08A589D0u, func_08A589D0, Word, (Game &game, Ptr<Object_08A58910> self, u32, u32 a2)) {
    GT_FRAME(0x20u);
    put(game, frame.at(0x0u), a2);
    func_08A76AAC(game, self, frame.at(0x0u));
    return self;
}

GT_FUNCTION(0x08A58A00u, func_08A58A00, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AA0(game, target, source);
}

GT_FUNCTION(0x08A58A08u, func_08A58A08, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AA0(game, target, source);
}

GT_FUNCTION(0x08A58A10u, func_08A58A10, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AB0(game, target, source);
}

GT_FUNCTION(0x08A58A18u, func_08A58A18, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AB0(game, target, source);
}

GT_FUNCTION(0x08A58A20u, func_08A58A20, Word, (Game &game, u32 out, Ptr<Object_08A58A20_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = func_08A588D8(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A58A8Cu, func_08A58A8C, Word, (Game &game, u32 out, Ptr<Object_08A58A8C_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = func_08A588D8(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, source->f0);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    func_08A76AA0(game, address_of(made));
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

GT_FUNCTION(0x08A58B38u, func_08A58B38, Void, (Game &game, u32 out, u32 source)) {
    func_08A52AB0(game, out, &g_08CF6ED8);  // a holder that holds nothing
    func_08A58A8C(game, out, source);
}

// 0x08A58B78: call 0x08A52AB0(a0, 0x08CF6ED8); tail 0x08A58A8C(a0, a1).
GT_FUNCTION(0x08A58B78u, func_08A58B78, Word, (Game &game, u32 self, u32 other)) {
    {
        GT_FRAME(0x10u);
        func_08A52AB0(game, self, &g_08CF6ED8);
    }
    return func_08A58A8C(game, self, other);
}

// func_08A58C2C(_, a, mode, value): in mode 1, the object func_08A58B38 gives for a gets a binding
// (func_08A58928) to an 8-byte holder {0x08CD2168, the object func_08A92548 makes of value}.
GT_FUNCTION(0x08A58C2Cu, func_08A58C2C, Void, (Game &game, u32, u32 a, u32 a2, u32 source)) {
    if (a2 != 1u) return;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    (void)func_08A92548(game, address_of(local_4), source);
    (void)func_08A58B38(game, address_of(local_0), a);
    const Ptr<Object_08A58928> target = local_0;
    if (target == 0u) (void)gt_core_null_object_check(game);
    const u32 value = local_4;
    if (value == 0u) (void)gt_core_null_object_check(game);
    const Ptr<Object_08A58910> binding = static_cast<u32>(func_08B62344(game, 8u));
    binding->f0 = pointer_cast<Object_08A58928_table>(methods_08CD2168);
    binding->f4 = value;
    (void)func_08A58928(game, target, binding);
    (void)gt_core_holder_destroy(game, &local_0);
    gt_core_holder_destroy(game, &local_4);
}

GT_FUNCTION(0x08A58DECu, func_08A58DEC, Word, (Game &game, Ptr<Object_08A58DEC> output, Ptr<Object_08A58DEC_1> owner, Ptr<Object_08A58DEC_2> field)) {
    // Calls the formatter object's virtual +0x10 on the field's value, writing to the output.
    GT_FRAME(0x10);
    Ptr<Object_08A58DEC_value> value = field->f1C;
    if (value == 0) {
        const Ptr<Object_08A58DEC_node> node = field->f18;
        if (node == 0) gt_core_null_object_check(game);
        value = node->fC;
    }
    const Ptr<Object_08A58DEC_formatter> formatter = owner->f38;
    const u32 content = value->f0;
    const Ptr<Object_08A58DEC_table> table = formatter->f0;
    call_pointer(game, table->f10, {output, formatter, content});
    return output;
}

// Finds the node and, when it holds no value yet, asks the member of `self` for one through the virtual at +8. The virtual at +0x10
// of the member then fills a local holder. Returns 0 when the result slot is empty.
GT_FUNCTION(0x08A58EF0u, func_08A58EF0, Word, (Game &game, Ptr<Object_08A58DEC> self, Ptr<Object_08A58EF0_1> source, Ptr<u32> result_slot)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, holder, 0u);
    Ptr<Object_08A58EF0_s0> node = source->f1C;
    if (node == 0u) {
        const Ptr<Object_08A58EF0_t> owner = source->f18;
        if (owner == 0u) (void)gt_core_null_object_check(game);
        node = owner->fC;
    }
    if (*result_slot == 0u) {
        return 0u;
    }
    u32 value;
    if (node->f0 != 0u) {
        value = node->f0;
    } else {
        const u32 member = self->f38;
        value = call_virtual(game, member, 8u, {member}).v0;
        node->f0 = value;
    }
    const u32 member = self->f38;
    call_virtual(game, member, 0x10u, {address_of(holder), member, value});
    u32 held = holder;
    if (held == 0u) (void)gt_core_null_object_check(game);
    call_virtual(game, held, 0xF4u, {held, result_slot});
    return gt_core_holder_destroy(game, &holder);
}

// func_08A59014(holder *out): out = a new 60-byte node (base func_08A52660 with the symbol of 0x08CAF8D8,
// vtable 0x08CBEDF8, +0x38 cleared) wrapped by func_08A52AB0.
GT_FUNCTION(0x08A59014u, func_08A59014, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A69B3C, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    const Ptr<Object_08A58DEC> node = func_08A5BC20(game, 60u, 4u);
    (void)func_08A69B3C(game, &local_0, text_08CAF8D8);
    (void)func_08A52660(game, pointer_cast<Object_08A52660>(node), address_of(local_0));
    (void)func_08A69D68(game, &local_0.f0);
    node->f0 = methods_08CBEDF8;
    node->f38 = 0u;
    local_4 = node;
    (void)func_08A52AB0(game, address_of(local_8), address_of(local_4));
    if (out != address_of(local_8)) (void)gt_core_holder_reset(game, out, local_8);
    gt_core_holder_destroy(game, &local_8);
}

GT_FUNCTION(0x08A590B4u, func_08A590B4, Word, (Game &game, u32 target, u32 source)) {
    return gt_core_holder_copy_2(game, target, source);
}

GT_FUNCTION(0x08A590BCu, func_08A590BC, Word, (Game &game, u32 target, u32 source)) {
    return gt_core_holder_copy_2(game, target, source);
}

GT_FUNCTION(0x08A590C4u, func_08A590C4, Word, (Game &game, u32 target, u32 source)) {
    return gt_core_holder_copy(game, target, source);
}

GT_FUNCTION(0x08A590CCu, func_08A590CC, Void, (Game &game, u32 target, u32 source)) {
    gt_core_holder_copy(game, target, source);
}

// Stores a child's answer at +0x10 and returns it plus the child's own count.
GT_FUNCTION(0x08A590D4u, func_08A590D4, Word, (Game &game, Ptr<Object_08A590D4> self, u32 argument_value)) {
    GT_FRAME(0x10u);
    Ptr<Object_08A590D4_child> child = self->fC;
    if (child == 0u) gt_core_null_object_check(game);
    const u32 first = func_08A527E8(game, child, argument_value);
    child = self->fC;
    self->f10 = first;
    if (child == 0u) gt_core_null_object_check(game);
    const u32 method = child->f0->f120;
    const u32 second = call_pointer(game, method, {child}).v0;
    return first + second;
}

GT_FUNCTION(0x08A59160u, func_08A59160, Word, (Game &game)) {
    return g_08CF6E60;
}

GT_FUNCTION(0x08A5916Cu, func_08A5916C, Word, (Game &game)) {
    return func_08A59160(game);
}

GT_FUNCTION(0x08A59174u, func_08A59174, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    GT_FRAME(0x10u);
    answer = func_08A9212C(game); result = answer;
    g_08CF6E60 = answer;
    return result;
}

GT_FUNCTION(0x08A59198u, func_08A59198, Word, (Game &game)) {
    g_08CF6E60 = 0u;
    return ((data_08CFEE60) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A591A4u, func_08A591A4, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, &g_08CF6E4C, text_08CAF918, 0x38u, 0x08A59174u, 0x08A59588u, 0x08A59198u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A59200u, func_08A59200, Word, (Game &game, u32 out, Ptr<Object_08A59200_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = func_08A5916C(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

// 0x08A59318: call 0x08A52AB0(a0, 0x08CF6ED8); tail 0x08A5926C(a0, a1).
GT_FUNCTION(0x08A59318u, func_08A59318, Word, (Game &game, u32 self, u32 other)) {
    {
        GT_FRAME(0x10u);
        func_08A52AB0(game, self, &g_08CF6ED8);
    }
    return func_08A5926C(game, self, other);
}

GT_FUNCTION(0x08A59358u, func_08A59358, Word, (Game &game, u32 self, u32 other)) {
    GT_FRAME(0x10u);
    func_08A52AB0(game, self, &g_08CF6ED8);
    frame.close();
    return func_08A5926C(game, self, other);
}

GT_FUNCTION(0x08A59398u, func_08A59398, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AA0(game, target, source);
}

GT_FUNCTION(0x08A593A0u, func_08A593A0, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AA0(game, target, source);
}

GT_FUNCTION(0x08A593A8u, func_08A593A8, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AB0(game, target, source);
}

GT_FUNCTION(0x08A593B0u, func_08A593B0, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AB0(game, target, source);
}

// func_08A51EE0 with other constants:
GT_FUNCTION(0x08A593B8u, func_08A593B8, Word, (Game &game, Ptr<Object_08A593B8> output, u32 a1, Ptr<Object_08A593B8_2> field)) {
    // Builds the formatted text of the field's value and assigns it to the output string.
    GT_FRAME(0x20);
    GT_LOCAL(u32, local_0, 0u);
    Ptr<Object_08A593B8_value> value = field->f1C;
    if (value == 0) {
        const Ptr<Object_08A593B8_node> node = field->f18;
        if (node == 0) gt_core_null_object_check(game);
        value = node->fC;
    }
    const u32 second = value->f4;
    const u32 first = value->f0;
    func_08A83160(game, &local_0, a1, first, second);
    func_08A76ABC(game, output, &local_0);
    gt_core_holder_destroy(game, &local_0);
    return output;
}

GT_FUNCTION(0x08A59594u, func_08A59594, Word, (Game &game, u32 out)) {
    // Creates a named 0x38-byte object and returns it through a smart pointer assigned to a0.
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A69B3C, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    const Ptr<Object_08A593B8> object = func_08A5BC20(game, 0x38u, 4u);
    func_08A69B3C(game, &local_0, text_08CAF980);
    func_08A52660(game, pointer_cast<Object_08A52660>(object), address_of(local_0));
    func_08A69D68(game, &local_0.f0);
    object->f0 = methods_08CB7CA8;
    local_4 = object;
    func_08A52AB0(game, address_of(local_8), address_of(local_4));
    if (out != address_of(local_8)) gt_core_holder_reset(game, out, local_8);
    return gt_core_holder_destroy(game, &local_8);
}

GT_FUNCTION(0x08A59630u, func_08A59630, Word, (Game &game)) {
    return g_08CF6E7C;
}

GT_FUNCTION(0x08A5963Cu, func_08A5963C, Word, (Game &game)) {
    return func_08A59630(game);
}

GT_FUNCTION(0x08A59644u, func_08A59644, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    GT_FRAME(0x10u);
    answer = func_08A9212C(game); result = answer;
    g_08CF6E7C = answer;
    return result;
}

GT_FUNCTION(0x08A59668u, func_08A59668, Word, (Game &game)) {
    g_08CF6E7C = 0u;
    return ((data_08CFEE7C) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A59674u, func_08A59674, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, &g_08CF6E68, text_08CAF990, 0x38u, 0x08A59644u, 0x08A59A4Cu, 0x08A59668u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A596D0u, func_08A596D0, Word, (Game &game, u32 out, Ptr<Object_08A596D0_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = func_08A5963C(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A597E8u, func_08A597E8, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        func_08A52AB0(game, self, &g_08CF6ED8);
    }
    return func_08A5973C(game, self, argument_value);
}

// 0x08A59828 (a0, a1 = object): 0x08A52AB0(a0, 0x08CF6ED8); tail 0x08A5973C(a0, a1).
GT_FUNCTION(0x08A59828u, func_08A59828, Word, (Game &game, u32 object, u32 second)) {
    {
        GT_FRAME(0x10u);
        func_08A52AB0(game, object, &g_08CF6ED8);
    }
    return func_08A5973C(game, object, second);
}

GT_FUNCTION(0x08A59868u, func_08A59868, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AA0(game, target, source);
}

GT_FUNCTION(0x08A59870u, func_08A59870, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AA0(game, target, source);
}

GT_FUNCTION(0x08A59878u, func_08A59878, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AB0(game, target, source);
}

GT_FUNCTION(0x08A59880u, func_08A59880, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AB0(game, target, source);
}

// func_08A523B0 with other constants:
GT_FUNCTION(0x08A59888u, func_08A59888, Word, (Game &game, Ptr<Object_08A59888> result, u32, Ptr<Object_08A59888_2> request)) {
    Ptr<Object_08A59888_text> text = request->f1C;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (text == 0u) {
        const Ptr<Object_08A59888_owner> owner = request->f18;
        if (owner == 0u) gt_core_null_object_check(game);
        text = owner->fC;
    }
    adhoc_new_integer_object(game, address_of(local_0), text->f0);
    func_08A76ABC(game, result, &local_0);
    gt_core_holder_destroy(game, &local_0);
    return result;
}

GT_FUNCTION(0x08A59A58u, func_08A59A58, Word, (Game &game, u32 out)) {
    // Creates a named 0x38-byte object and returns it through a smart pointer assigned to a0.
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A69B3C, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    const Ptr<Object_08A59888> object = func_08A5BC20(game, 0x38u, 4u);
    func_08A69B3C(game, &local_0, text_08CAF9F8);
    func_08A52660(game, pointer_cast<Object_08A52660>(object), address_of(local_0));
    func_08A69D68(game, &local_0.f0);
    object->f0 = methods_08CB79B8;
    local_4 = object;
    func_08A52AB0(game, address_of(local_8), address_of(local_4));
    if (out != address_of(local_8)) gt_core_holder_reset(game, out, local_8);
    return gt_core_holder_destroy(game, &local_8);
}

GT_FUNCTION(0x08A59AF4u, func_08A59AF4, Word, (Game &game)) {
    return g_08CF6E98;
}

GT_FUNCTION(0x08A59B00u, func_08A59B00, Word, (Game &game)) {
    return func_08A59AF4(game);
}

GT_FUNCTION(0x08A59B08u, func_08A59B08, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    GT_FRAME(0x10u);
    answer = func_08A9212C(game); result = answer;
    g_08CF6E98 = answer;
    return result;
}

GT_FUNCTION(0x08A59B2Cu, func_08A59B2C, Word, (Game &game)) {
    g_08CF6E98 = 0u;
    return ((data_08CFEE98) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A59B38u, func_08A59B38, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, &g_08CF6E84, text_08CAFA08, 0x38u, 0x08A59B08u, 0x08A59F14u, 0x08A59B2Cu);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A59B94u, func_08A59B94, Word, (Game &game, u32 out, Ptr<Object_08A59B94_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = func_08A59B00(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A59CACu, func_08A59CAC, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        func_08A52AB0(game, self, &g_08CF6ED8);
    }
    return func_08A59C00(game, self, argument_value);
}

// The 16-insn wrapper idiom: 0x08A52AB0(a0, 0x08CF6ED8) selects the member, then the tail gets the original (a0, a1).
GT_FUNCTION(0x08A59CECu, func_08A59CEC, Word, (Game &game, u32 self, u32 other)) {
    GT_FRAME(0x10u);
    func_08A52AB0(game, self, &g_08CF6ED8);
    frame.close();
    return func_08A59C00(game, self, other);
}

GT_FUNCTION(0x08A59D2Cu, func_08A59D2C, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AA0(game, target, source);
}

GT_FUNCTION(0x08A59D34u, func_08A59D34, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AA0(game, target, source);
}

GT_FUNCTION(0x08A59D3Cu, func_08A59D3C, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AB0(game, target, source);
}

GT_FUNCTION(0x08A59D44u, func_08A59D44, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AB0(game, target, source);
}

GT_FUNCTION(0x08A59D4Cu, func_08A59D4C, Word, (Game &game, Ptr<Object_08A59D4C> output, u32, Ptr<Object_08A59D4C_2> field)) {
    // Builds the formatted text of the field's value and assigns it to the output string.
    GT_FRAME(0x20);
    GT_LOCAL(u32, local_0, 0u);
    Ptr<float> value = field->f1C;
    if (value == 0) {
        const Ptr<Object_08A59D4C_node> node = field->f18;
        if (node == 0) gt_core_null_object_check(game);
        value = node->fC;
    }
    adhoc_new_float_object(game, address_of(local_0), *value);
    func_08A76ABC(game, output, &local_0);
    gt_core_holder_destroy(game, &local_0);
    return output;
}

GT_FUNCTION(0x08A59F20u, func_08A59F20, Word, (Game &game, u32 out)) {
    // Creates a named 0x38-byte object and returns it through a smart pointer assigned to a0.
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A69B3C, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    const Ptr<Object_08A59D4C> object = func_08A5BC20(game, 0x38u, 4u);
    func_08A69B3C(game, &local_0, text_08CAFA70);
    func_08A52660(game, pointer_cast<Object_08A52660>(object), address_of(local_0));
    func_08A69D68(game, &local_0.f0);
    object->f0 = methods_08CB8110;
    local_4 = object;
    func_08A52AB0(game, address_of(local_8), address_of(local_4));
    if (out != address_of(local_8)) gt_core_holder_reset(game, out, local_8);
    return gt_core_holder_destroy(game, &local_8);
}

GT_FUNCTION(0x08A59FBCu, func_08A59FBC, Word, (Game &game)) {
    return g_08CF6EB4;
}

GT_FUNCTION(0x08A59FC8u, func_08A59FC8, Word, (Game &game)) {
    return func_08A59FBC(game);
}

GT_FUNCTION(0x08A59FD0u, func_08A59FD0, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    GT_FRAME(0x10u);
    answer = func_08A9212C(game); result = answer;
    g_08CF6EB4 = answer;
    return result;
}

GT_FUNCTION(0x08A59FF4u, func_08A59FF4, Word, (Game &game)) {
    g_08CF6EB4 = 0u;
    return ((data_08CFEEB4) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A5A000u, func_08A5A000, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, &g_08CF6EA0, text_08CAFA80, 0x38u, 0x08A59FD0u, 0x08A5A3DCu, 0x08A59FF4u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A5A05Cu, func_08A5A05C, Word, (Game &game, u32 out, Ptr<Object_08A5A05C_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = func_08A59FC8(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A5A174u, func_08A5A174, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        func_08A52AB0(game, self, &g_08CF6ED8);
    }
    return func_08A5A0C8(game, self, argument_value);
}

GT_FUNCTION(0x08A5A1B4u, func_08A5A1B4, Word, (Game &game, u32 self, u32 other)) {
    GT_FRAME(0x10u);
    func_08A52AB0(game, self, &g_08CF6ED8);
    frame.close();
    return func_08A5A0C8(game, self, other);
}

GT_FUNCTION(0x08A5A1F4u, func_08A5A1F4, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AA0(game, target, source);
}

GT_FUNCTION(0x08A5A1FCu, func_08A5A1FC, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AA0(game, target, source);
}

GT_FUNCTION(0x08A5A204u, func_08A5A204, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AB0(game, target, source);
}

GT_FUNCTION(0x08A5A20Cu, func_08A5A20C, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AB0(game, target, source);
}

GT_FUNCTION(0x08A5A214u, func_08A5A214, Word, (Game &game, Ptr<Object_08A5A214> output, u32, Ptr<Object_08A5A214_2> field)) {
    // Builds the formatted text of the field's value and assigns it to the output string.
    GT_FRAME(0x20);
    GT_LOCAL(u32, local_0, 0u);
    Ptr<s8> value = field->f1C;
    if (value == 0) {
        const Ptr<Object_08A5A214_node> node = field->f18;
        if (node == 0) gt_core_null_object_check(game);
        value = node->fC;
    }
    func_08A960C0(game, &local_0, static_cast<u32>(*value));
    func_08A76ABC(game, output, &local_0);
    gt_core_holder_destroy(game, &local_0);
    return output;
}

// 0x08A5A28C (a1 = a holder, a2 = a pointer to an object): the byte at the holder's +0x1C member (else the +0x18 member's
// +0xC member, asserted, message 0x08CAFA9C) is set from the object's virtual slot 0x34 when the pointer is non-null.
GT_FUNCTION(0x08A5A28Cu, func_08A5A28C, Void, (Game &game, Ptr<Object_08A5A214>, Ptr<Object_08A5A28C_1> holder, Ptr<Object_08A5A28C_2> pointer)) {
    GT_FRAME(0x10u);
    Ptr<u8> target = holder->f1C;
    if (target == 0u) {
        const Ptr<Object_08A5A28C_owner> owner = holder->f18;
        if (owner == 0u) gt_core_null_object_check(game);
        target = owner->fC;
    }
    const u32 object = pointer->f0;
    if (object != 0u) *target = call_virtual(game, object, 0x34u, {object}).v0;
}

GT_FUNCTION(0x08A5A3E8u, func_08A5A3E8, Word, (Game &game, u32 out)) {
    // Creates a named 0x38-byte object and returns it through a smart pointer assigned to a0.
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A69B3C, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    const Ptr<Object_08A5A214> object = func_08A5BC20(game, 0x38u, 4u);
    func_08A69B3C(game, &local_0, text_08CAFAE8);
    func_08A52660(game, pointer_cast<Object_08A52660>(object), address_of(local_0));
    func_08A69D68(game, &local_0.f0);
    object->f0 = methods_08CB7840;
    local_4 = object;
    func_08A52AB0(game, address_of(local_8), address_of(local_4));
    if (out != address_of(local_8)) gt_core_holder_reset(game, out, local_8);
    return gt_core_holder_destroy(game, &local_8);
}

GT_FUNCTION(0x08A5A484u, func_08A5A484, Word, (Game &game)) {
    return g_08CF6ED0;
}

GT_FUNCTION(0x08A5A490u, func_08A5A490, Word, (Game &game)) {
    return func_08A5A484(game);
}

GT_FUNCTION(0x08A5A498u, func_08A5A498, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    GT_FRAME(0x10u);
    answer = func_08A9212C(game); result = answer;
    g_08CF6ED0 = answer;
    return result;
}

GT_FUNCTION(0x08A5A4BCu, func_08A5A4BC, Word, (Game &game)) {
    g_08CF6ED0 = 0u;
    return ((data_08CFEED0) & 0xFFFF0000u);
}

// One of two global words, by the byte at +0x40.
GT_FUNCTION(0x08A5A4C8u, func_08A5A4C8, Word, (Game &game, Ptr<Object_08A56884> self)) {
    if (u8_at(game, self + 0x40u) != 0u) {
        return g_08CDF7C4;
    }
    return g_08CDF7CC;
}

GT_FUNCTION(0x08A5A4E8u, func_08A5A4E8, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, &g_08CF6EBC, text_08CAFAF0, 0x44u, 0x08A5A498u, 0x08A5AB58u, 0x08A5A4BCu);
    }
    return 0xFFFFu;
}

// Calls the member's virtual at +0x15C with 0, then tail-calls the base step.
GT_FUNCTION(0x08A5A544u, func_08A5A544, Word, (Game &game, Ptr<Object_08A56884> self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08A56884> member = self->f38;
        if (member == 0u) gt_core_null_object_check(game);
        call_pointer(game, member->f0->f15C, {member, 0u});
    }
    return func_08A52824(game, pointer_cast<Object_08A52824>(self), argument_value);
}

GT_FUNCTION(0x08A5A5ACu, func_08A5A5AC, Word, (Game &game, u32 self, Ptr<Object_08A5A5AC_1> arg)) {
    GT_FRAME(0x10u);
    const u32 record = arg->f0;
    u32 result = 0u;
    if (record != 0u) {
        const u32 found = func_08A5A490(game);
        if (gt_game_isInstanceOf(game, record, found) != 0u) {
            gt_core_holder_reset(game, self, arg->f0);
            result = 1u;
        }
    }
    return result;
}

GT_FUNCTION(0x08A5A618u, func_08A5A618, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AB0(game, target, source);
}

GT_FUNCTION(0x08A5A620u, func_08A5A620, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AB0(game, target, source);
}

GT_FUNCTION(0x08A5A628u, func_08A5A628, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AA0(game, target, source);
}

GT_FUNCTION(0x08A5A630u, func_08A5A630, Word, (Game &game, u32 target, u32 source)) {
    return func_08A52AA0(game, target, source);
}

GT_FUNCTION(0x08A5A638u, func_08A5A638, Word, (Game &game, u32 out, Ptr<Object_08A5A638_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = func_08A5A490(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, source->f0);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    func_08A76AA0(game, address_of(made));
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

GT_FUNCTION(0x08A5A6E4u, func_08A5A6E4, Void, (Game &game, u32 out, u32 source)) {
    func_08A52AB0(game, out, &g_08CF6ED8);  // a holder that holds nothing
    func_08A5A638(game, out, source);
}

GT_FUNCTION(0x08A5A724u, func_08A5A724, Word, (Game &game, u32 object, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        func_08A52AB0(game, object, &g_08CF6ED8);
    }
    return func_08A5A638(game, object, argument_value);
}

// func_08A5A7D4(this, _, x) -> this = a value func_08A577FC builds from &x (as func_08A531C0);
// func_08AA20B0(this, flag) -> this = func_08A97A6C(flag).
GT_FUNCTION(0x08A5A7D4u, func_08A5A7D4, Word, (Game &game, Ptr<Object_08A56884> self, u32, u32 value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    local_0 = value;
    (void)func_08A577FC(game, &local_4, address_of(local_0));
    (void)func_08A76ABC(game, self, &local_4);
    (void)gt_core_holder_destroy(game, &local_4);
    return self;
}

// func_08A5A828(_, a, n, holder): with n == 2, the object func_08A5A6E4 gives takes the held value
// (func_08A52A18, at +0x38) and, from a second lookup, the held object's virtual +0x3C at +0x3C.
GT_FUNCTION(0x08A5A828u, func_08A5A828, Void, (Game &game, u32, u32 a, u32 a2, Ptr<Object_08A5A828_3> holder)) {
    if (a2 != 2u) return;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    (void)func_08A5A6E4(game, address_of(local_8), a);
    u32 object = local_8;
    if (object == 0u) (void)gt_core_null_object_check(game);
    (void)func_08A52A18(game, address_of(local_4), holder);
    if (object + 56u != address_of(local_4)) (void)gt_core_holder_reset(game, object + 56u, local_4);
    (void)gt_core_holder_destroy(game, &local_4);
    (void)gt_core_holder_destroy(game, &local_8);
    (void)func_08A5A6E4(game, address_of(local_0), a);
    object = local_0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    const Ptr<Object_08A5A828_held> held = holder->f4;
    if (held == 0u) (void)gt_core_null_object_check(game);
    Ptr<Object_08A5A828_object_v2>(object)->f3C = call_pointer(game, held->f0->f3C, {held}).v0;
    gt_core_holder_destroy(game, &local_0);
}

// Jumps to the routine that handles the global object.
GT_FUNCTION(0x08A5AB58u, func_08A5AB58, Word, (Game &game)) {
    return func_08A5AA18(game, g_08CF6ED0);
}

// ---------------------------------------------------------------------------------------------------------------------------
// 0x08A5AD68 (a0 = destination, a1 = source object, a2 = layout object): copies the source's items into the destination, one
// block built from the layout (byte at +0x40 set) or item by item (the +0x3C items at +0x38).
GT_FUNCTION(0x08A5AD68u, func_08A5AD68, Word, (Game &game, Ptr<Object_08A56884> destination, Ptr<Object_08A5AD68_1> source, Ptr<Object_08A5AD68_2> layout)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08A5BAB8_1, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(Object_08A5BAB8, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    if (u8_at(game, source + 0x40u) != 0u) {
        Ptr<u8> stride = layout->f1C;
        if (stride == 0u) {
            const Ptr<Object_08A5AD68_owner> owner = layout->f18;
            if (owner == 0u) gt_core_null_object_check(game);
            stride = owner->fC;
        }
        u32 element = layout->f14;
        if (element == 0u) gt_core_null_object_check(game);
        const u32 size = call_virtual(game, element, 0x120u, {element}).v0;
        GT_LOCAL(u32, block, 0x14u);
        func_08A950D0(game, address_of(block), stride, size, 0x10u);
        u32 maker = block;
        if (maker == 0u) gt_core_null_object_check(game);
        const Ptr<u8> first = call_virtual(game, maker, 0xDCu, {maker, 0u}).v0;
        maker = block;
        if (maker == 0u) gt_core_null_object_check(game);
        const u32 second = call_virtual(game, maker, 0xD8u, {maker}).v0;
        const Ptr<Object_08A56018> created = func_08A5BC20(game, 0x18u, 4u);
        func_08A56018(game, created, first, second, 0u, 0u);
        local_0.f0 = created;
        gt_core_holder_copy_2(game, &local_18, &local_0);
        local_10 = source;
        func_08A52AA8(game, address_of(local_1C), address_of(local_10));
        func_08A57B54(game, address_of(local_C), &local_1C, &local_18.f0, first);
        const Ptr<Object_08A56974> built = local_C;
        if (built == 0u) gt_core_null_object_check(game);
        func_08A56974(game, built);
        gt_core_holder_destroy(game, &local_C);
        func_08A76ABC(game, destination, &block);
        gt_core_holder_destroy(game, &local_1C);
        gt_core_holder_destroy(game, &local_18.f0);
        gt_core_holder_destroy(game, &block);
        return destination;
    }
    func_08A98C1C(game, &local_1C, source->f3C);
    if (source->f3C != 0u) {
        u32 index = 0u;
        do {
            u32 element = source->f38;
            if (element == 0u) gt_core_null_object_check(game);
            const u32 size = call_virtual(game, element, 0x120u, {element}).v0;
            const u32 offset = index * size;
            Ptr<u8> base = layout->f1C;
            if (base == 0u) {
                const Ptr<Object_08A5AD68_owner> owner = layout->f18;
                if (owner == 0u) gt_core_null_object_check(game);
                base = owner->fC;
            }
            const u32 target_slot = word(game, local_1C + 0x14u) + (index << 2);
            func_08A57B54(game, address_of(local_4), address_of(source->f38), address_of(layout->f18), base + offset);
            const u32 item = local_4;
            if (item == 0u) gt_core_null_object_check(game);
            call_virtual(game, item, 0xF0u, {address_of(local_8), item});
            if (target_slot != address_of(local_8)) gt_core_holder_reset(game, target_slot, local_8);
            gt_core_holder_destroy(game, &local_8);
            gt_core_holder_destroy(game, &local_4);
            ++index;
        } while (index < source->f3C);
    }
    func_08A76ABC(game, destination, &local_1C);
    gt_core_holder_destroy(game, &local_1C);
    return destination;
}

// func_08A5B3F0(out, x, frame, n) -> out: func_08A56884(out, slot) for the slot func_08A57B54 finds at offset
// n x (x's +0x38 object's virtual +0x120) into the frame's locals (+0x1C, else +0x18's +0xC).
GT_FUNCTION(0x08A5B3F0u, func_08A5B3F0, Word, (Game &game, Ptr<Object_08A56884> out, Ptr<Object_08A5B3F0_1> x, Ptr<Object_08A5B3F0_2> scope, u32 n)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08A5B3F0_object> object = x->f38;
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 offset = call_pointer(game, object->f0->f120, {object}).v0 * n;
    u32 base = scope->f1C;
    if (base == 0u) {
        const Ptr<Object_08A5B3F0_parent> parent = scope->f18;
        if (parent == 0u) (void)gt_core_null_object_check(game);
        base = parent->fC;
    }
    (void)func_08A57B54(game, address_of(local_0), address_of(x->f38), address_of(scope->f18), base + offset);
    const Ptr<Object_08A54104_1> slot = local_0;
    if (slot == 0u) (void)gt_core_null_object_check(game);
    (void)func_08A56884(game, out, slot);
    (void)gt_core_holder_destroy(game, &local_0);
    return out;
}

GT_FUNCTION(0x08A5B5C0u, func_08A5B5C0, Word, (Game &game, Ptr<Object_08A56884> slot, Ptr<Object_08A5B5C0_1> source, Ptr<Object_08A5B5C0_2> descriptor, u32 count)) {
    constexpr u32 kElementSizeSlot = 0x120u;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, record, 0u);
    const Ptr<Object_08A5B5C0_typed> typed = source->f38;
    if (typed == 0u) (void)gt_core_null_object_check(game);
    const u32 element_size = call_pointer(game, typed->f0->f120, {typed}).v0;
    const u32 span = element_size * count;
    u32 end = descriptor->f1C;
    if (end == 0u) {
        const Ptr<Object_08A5B5C0_owner> owner = descriptor->f18;
        if (owner == 0u) (void)gt_core_null_object_check(game);
        end = owner->fC;
    }
    end += span;
    (void)func_08A57B54(game, address_of(record), address_of(source->f38), address_of(descriptor->f18), end);
    (void)func_08A76ABC(game, slot, &record);
    (void)gt_core_holder_destroy(game, &record);
    return slot;
}

// 0x08A5B690 (a0 = object, source, value): block constructed and destructed around 0x08A52A98 on source; sets vtable 0x08CB8400.
GT_FUNCTION(0x08A5B690u, func_08A5B690, Word, (Game &game, Ptr<Object_08A56884> self, Ptr<u32> source, u32 value)) {
    u32 result = 0u;
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A69B3C, sp, 0u);
    func_08A69B3C(game, &sp, text_08CAFB60);
    func_08A52660(game, pointer_cast<Object_08A52660>(self), address_of(sp));
    func_08A69D68(game, &sp.f0);
    self->f0 = pointer_cast<Object_08B86DFC_table>(methods_08CB8400);
    result = func_08A52A98(game, address_of(self->f38), source);
    self->f3C = value;
    put8(game, self + 0x40u, 0);
    return result;
}

// func_08A5B70C(this, a, b): constructor — base func_08A52660 with the symbol of 0x08CAFB60 (func_08A69B3C),
// vtable 0x08CB8400, func_08A52A98(+0x38, a), +0x3C = b, +0x40 cleared.
GT_FUNCTION(0x08A5B70Cu, func_08A5B70C, Void, (Game &game, Ptr<Object_08A56884> self, Ptr<u32> a, u32 b)) {
    {
        GT_FRAME(0x20u);
        GT_LOCAL(Object_08A69B3C, local_0, 0u);
        (void)func_08A69B3C(game, &local_0, text_08CAFB60);
        (void)func_08A52660(game, pointer_cast<Object_08A52660>(self), address_of(local_0));
        (void)func_08A69D68(game, &local_0.f0);
        self->f0 = pointer_cast<Object_08B86DFC_table>(methods_08CB8400);
        func_08A52A98(game, address_of(self->f38), a);
    }
    self->f3C = b;
    put8(game, self + 0x40u, 0u);
}

// func_08A5B788(holder *out): out = func_08A52AB0 of a new 68-byte func_08A5B70C(null value, 0).
GT_FUNCTION(0x08A5B788u, func_08A5B788, Void, (Game &game, u32 out)) {
    constexpr u32 kNullValue = &g_08CF6ED8;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    (void)func_08A7C0D8(game, &local_4, kNullValue);
    const Ptr<Object_08A56884> object = func_08A5BC20(game, 68u, 4u);
    (void)func_08A5B70C(game, object, &local_4, 0u);
    local_0 = object;
    (void)func_08A52AB0(game, address_of(local_8), address_of(local_0));
    if (out != address_of(local_8)) (void)gt_core_holder_reset(game, out, local_8);
    (void)gt_core_holder_destroy(game, &local_8);
    gt_core_holder_destroy(game, &local_4);
}

// func_08A5B828(list): an empty list — its vtable, +4 and +8 cleared.
GT_FUNCTION(0x08A5B828u, func_08A5B828, Void, (Game &game, Ptr<Object_08A5B828> self)) {
    constexpr u32 kEmptyListVtable = methods_08CD2318;
    self->f4 = 0u;
    self->f0 = kEmptyListVtable;
    self->f8 = 0u;
}

// func_08A5B828 with other constants:
GT_FUNCTION(0x08A5B844u, func_08A5B844, Void, (Game &game, Ptr<Object_08A5B844> self)) {
    constexpr u32 kEmptyListVtable = methods_08CD2318;
    self->f4 = 0u;
    self->f0 = kEmptyListVtable;
    self->f8 = 0u;
}

// func_08A0DD40 with other constants:
GT_FUNCTION(0x08A5B860u, func_08A5B860, Void, (Game &game, Ptr<Object_0881C378> self)) {
    constexpr u32 kVtable2318 = methods_08CD2318;
    self->f4 = 0u;
    self->f0 = kVtable2318;
    self->f8 = 0u;
}

GT_FUNCTION(0x08A5B87Cu, func_08A5B87C, Void, (Game &game, Ptr<Object_08A5B87C> self)) {
    constexpr u32 kEmptyListVtable = methods_08CD2318;
    self->f4 = 0u;
    self->f0 = kEmptyListVtable;
    self->f8 = 0u;
}

// Constructor: vtable, then the base setup with sizes 12 and 4.
GT_FUNCTION(0x08A5B898u, func_08A5B898, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD2318;
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08A5B8B0u, func_08A5B8B0, Void, (Game &, Ptr<Object_08A5B8B0> first)) {
}

GT_FUNCTION(0x08A5B8B8u, func_08A5B8B8, Void, (Game &)) {
}

// Clears a global when called with (1, 0xFFFF).
GT_FUNCTION(0x08A5B8C0u, func_08A5B8C0, Word, (Game &game, u32 first, u32 second)) {
    u32 result = 0u;
    result = 0xFFFFu;
    if (first == 1u) {
        result = pointer_cast<Object_08A59888>(&g_08CF0000);
        if (second == 0xFFFFu) g_08CF6ED8->f0 = 0u;
    }
    return result;
}

// Builds a temporary from the a1 object's virtual +0x10 result and returns the a0 object.
GT_FUNCTION(0x08A5B8ECu, func_08A5B8EC, Word, (Game &game, u32 self, Ptr<Object_08A5B8EC_1> source)) {
    GT_FRAME(0x20u);
    const u32 method = source->f0->f10;
    const u32 value = call_pointer(game, method, {source, source}).v0;
    func_08B85EB8(game, self, value, frame.at(0x0u));
    return self;
}

// func_08A5BB5C(object): resets its vtable to the empty list's (a base destructor).
GT_FUNCTION(0x08A5BB5Cu, func_08A5BB5C, Word, (Game &game, Ptr<u32> a0)) {
    constexpr u32 kEmptyListVtable = methods_08CD2318;
    *a0 = kEmptyListVtable;
    return kEmptyListVtable;
}

GT_FUNCTION(0x08A5BB6Cu, func_08A5BB6C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD2318;
    return methods_08CD2318;
}

GT_FUNCTION(0x08A5BB7Cu, gt_core_null_object_check, Void, (Game &)) {
}

GT_FUNCTION(0x08A5BB84u, func_08A5BB84, Void, (Game &game, u32 ptr)) {
    gt_libc_free(game, ptr);
}

// Pushes a node on a global list head.
GT_FUNCTION(0x08A5BB8Cu, func_08A5BB8C, Word, (Game &game, Ptr<Object_08A5BB8C> node, u32 next_head)) {
    const u32 old_head = g_08CDF7BC;
    node->f0 = old_head;
    g_08CDF7BC = next_head;
    return old_head;
}

// Pushes value onto the head at 0x08CDF7BC, returning the old head in v0 and writing it to self.
GT_FUNCTION(0x08A5BBA0u, func_08A5BBA0, Word, (Game &game, Ptr<Object_08A5BBA0> self, u32 value)) {
    const u32 old_head = g_08CDF7BC;
    self->f0 = old_head;
    g_08CDF7BC = value;
    return old_head;
}

// Copies the first word into a global.
GT_FUNCTION(0x08A5BBB4u, func_08A5BBB4, Void, (Game &game, Ptr<Object_08A5BBB4> self)) {
    const u32 value = self->f0;
    g_08CDF7BC = value;
}

// Stores the word at self into 0x08CDF7BC.
GT_FUNCTION(0x08A5BBC4u, func_08A5BBC4, Word, (Game &game, Ptr<Object_08A5BBC4> self)) {
    const u32 value = self->f0;
    g_08CDF7BC = value;
    return 0x08CE0000u;
}

GT_FUNCTION(0x08A5BBD4u, func_08A5BBD4, Word, (Game &game)) {
    return g_08CDF7BC;
}

// 0x08A5BBE0: v0 = ((*(*(0x08CFFAAC) + 0x10) ^ func_08B2E750(a0)) == 0).
GT_FUNCTION(0x08A5BBE0u, func_08A5BBE0, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 value = word(game, g_08CFFAAC + 0x10u);
    const u32 result = func_08B2E750(game);
    return (value ^ result) == 0u ? 1u : 0u;
}

// func_08A5BC14(size) -> func_08B2B4D8(16, size): 16-byte aligned allocation.
GT_FUNCTION(0x08A5BC14u, func_08A5BC14, Word, (Game &game, u32 size)) {
    return func_08B2B4D8(game, 16u, size);
}

// func_08A5BC20(size, alignment): allocates with an alignment of at least 4, 8 or 16 by size (<= 4,
// <= 8, larger) when the requested one is below 16. The object factories call it (src/core/factories.cpp).
GT_FUNCTION(0x08A5BC20u, func_08A5BC20, Word, (Game &game, u32 size, u32 alignment)) {
    if (alignment < 0x10u) alignment = size < 5u ? 4u : size < 9u ? 8u : 0x10u;
    return func_08B2B4D8(game, alignment, size);
}

GT_FUNCTION(0x08A5BC54u, func_08A5BC54, Void, (Game &game, u32 ptr)) {
    gt_libc_free(game, ptr);
}

GT_FUNCTION(0x08A5BC5Cu, func_08A5BC5C, Void, (Game &)) {
}

GT_FUNCTION(0x08A5BC64u, func_08A5BC64, Void, (Game &)) {
}

GT_FUNCTION(0x08A5BC6Cu, func_08A5BC6C, Word, (Game &game)) {
    return func_08A7BE84(game);
}

GT_FUNCTION(0x08A5BC74u, func_08A5BC74, Void, (Game &)) {
}

GT_FUNCTION(0x08A5BC7Cu, func_08A5BC7C, Word, (Game &game)) {
    return func_08B28DC4(game, &g_08CFF140);
}

GT_FUNCTION(0x08A5BC88u, func_08A5BC88, Word, (Game &game)) {
    u32 kept_v1 = 0u;
    kept_v1 = static_cast<u32>(g_08CFF138);
    if (kept_v1 == 0u) {
        GT_FRAME(0x10u);
        if (static_cast<u32>(func_08B6441C(game, &g_08CFF138)) != 0u) {
            (void)func_08B28DCC(game, &g_08CFF140);
            (void)func_08B64494(game, pointer_cast<Object_08B64494>(&g_08CFF138));
            (void)func_08B77B1C(game, 0x08A5BC7Cu);
        }
    }
    return &g_08CFF140;
}

GT_FUNCTION(0x08A5BCF4u, func_08A5BCF4, Void, (Game &)) {
}

GT_FUNCTION(0x08A5BCFCu, func_08A5BCFC, Void, (Game &)) {
}

GT_FUNCTION(0x08A5BD04u, func_08A5BD04, Void, (Game &)) {
}

GT_FUNCTION(0x08A5BD58u, func_08A5BD58, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08A5BD60u, func_08A5BD60, Void, (Game &game, Ptr<Object_08A5BD60> self)) {
    self->f4 = 0u;
    self->f0 = 0u;
}

GT_FUNCTION(0x08A5BD6Cu, func_08A5BD6C, Void, (Game &game, Ptr<Object_08A5BD6C> self)) {
    self->f4 = 0u;
    self->f0 = 0u;
}

GT_FUNCTION(0x08A5BD78u, func_08A5BD78, Void, (Game &)) {
}

GT_FUNCTION(0x08A5BD80u, func_08A5BD80, Void, (Game &)) {
}

GT_FUNCTION(0x08A5BD88u, func_08A5BD88, Word, (Game &)) {
    return 0u;
}

// func_08A5BE8C(initialize, priority): a translation unit's static constructor / destructor (only for priority 0xFFFF;
// otherwise v0 = 0xFFFF and nothing happens). initialize == 1: func_08AAD5F0(0x08CFF060), func_08AAD9C4(0x08CF705C),
// the 94 global symbols below made by func_08A69B3C(global, name), an empty tree at 0x08CFF120 (header 0x08CFF124
// linked to itself) and the destructor 0x08A5BD90 of 0x08CFF110 registered by a tail jump to func_08B1B858(object,
// destructor, 0). initialize == 0: func_08C1EC60(tree, its root +8), the symbols released by func_08A69D68 in reverse,
// func_08AAD860(0x08CF705C) and a tail jump to func_08AAD510(0x08CFF060).
GT_FUNCTION(0x08A5BE8Cu, func_08A5BE8C, Void, (Game &game, u32 initialize, u32 priority)) {
    static constexpr u32 kSymbols[][2] = {
        {table_08CF7054, text_08CAFC54}, {data_08CF7050, text_08CAFC5C}, {data_08CF704C, text_08CAFC60},
        {data_08CF7048, text_08CAFC6C}, {data_08CF7044, text_08CAFC74}, {data_08CF7040, text_08CAFC7C},
        {data_08CF703C, text_08CAFC84}, {data_08CF7038, text_08CAFC8C}, {data_08CF7034, text_08CAFC94},
        {data_08CF7030, text_08CAFCA0}, {data_08CF702C, text_08CAFCB0}, {data_08CF7028, text_08CAFCB8},
        {data_08CF7024, text_08CAFCBC}, {data_08CF7020, text_08CAFCC4}, {data_08CF701C, text_08CAFCCC},
        {data_08CF7018, text_08CAFCD4}, {data_08CF7014, text_08CAFCDC}, {data_08CF7010, text_08CAFCE4},
        {data_08CF700C, text_08CAFCE8}, {table_08CF7008, text_08CAFCF0}, {data_08CF7004, text_08CAFCFC},
        {data_08CF7000, text_08CAFD00}, {data_08CF6FFC, text_08CAFD08}, {data_08CF6FF8, text_08CAFD0C},
        {data_08CF6FF4, text_08CAFD14}, {table_08CF6FF0, text_08CAFD24}, {table_08CF6FEC, text_08CAFD30},
        {table_08CF6FE8, text_08CAFD38}, {data_08CF6FE4, text_08CAFD40}, {table_08CF6FE0, text_08CAFD48},
        {&g_08CF6FDC, text_08CAFD4C}, {data_08CF6FD8, text_08CAFD50}, {&g_08CF6FD4, text_08CAFD5C},
        {table_08CF6FD0, text_08CAFD64}, {data_08CF6FCC, text_08CAFD6C}, {data_08CF6FC8, text_08CAFD74},
        {table_08CF6FC4, text_08CAFD7C}, {table_08CF6FC0, text_08CAFD88}, {table_08CF6FBC, text_08CAFD90},
        {table_08CF6FB8, text_08CAFD98}, {data_08CF6FB4, text_08CAFDA0}, {table_08CF6FB0, text_08CAFDAC},
        {data_08CF6FAC, text_08CAFDB4}, {table_08CF6FA8, text_08CAFDC0}, {data_08CF6FA4, text_08CAFDC8},
        {&g_08CF6FA0, text_08CAFDD0}, {table_08CF6F9C, text_08CAFDD8}, {data_08CF6F98, text_08CAFDE0},
        {data_08CF6F94, text_08CAFDE8}, {data_08CF6F90, text_08CAFDF0}, {data_08CF6F8C, text_08CAFE00},
        {data_08CF6F88, text_08CAFE10}, {data_08CF6F84, text_08CAFE18}, {data_08CF6F80, text_08CAFE28},
        {data_08CF6F7C, text_08CAFE38}, {data_08CF6F78, text_08CAFE44}, {data_08CF6F74, text_08CAFE4C},
        {data_08CF6F70, text_08CAFE58}, {data_08CF6F6C, text_08CAFE64}, {data_08CF6F68, text_08CAFE6C},
        {data_08CF6F64, text_08CAFE78}, {data_08CF6F60, text_08CAFE7C}, {data_08CF6F5C, text_08CAFE84},
        {data_08CF6F58, text_08CAFE90}, {data_08CF6F54, text_08CAFE98}, {data_08CF6F50, text_08CAFEA0},
        {data_08CF6F4C, text_08CAFEA4}, {data_08CF6F48, text_08CAFEAC}, {data_08CF6F44, text_08CAFEB4},
        {data_08CF6F40, text_08CAFEBC}, {data_08CF6F3C, text_08CAFEC4}, {table_08CF6F38, text_08CAFECC},
        {table_08CF6F34, text_08CAFED4}, {data_08CF6F30, text_08CAFEE0}, {data_08CF6F2C, text_08CAFEF0},
        {data_08CF6F28, text_08CAFEFC}, {table_08CF6F24, text_08CAFF0C}, {data_08CF6F20, text_08CAFF18},
        {data_08CF6F1C, text_08CAFF24}, {&g_08CF6F18, text_08CAFF30}, {&g_08CF6F14, text_08CAFF3C},
        {&g_08CF6F10, text_08CAFF44}, {table_08CF6F0C, text_08CAFF54}, {&g_08CF6F08, text_08CAFF64},
        {&g_08CF6F04, text_08CAFF70}, {data_08CF6F00, text_08CAFF80}, {data_08CF6EFC, text_08CAFF88},
        {data_08CF6EF8, text_08CAFF8C}, {data_08CF6EF4, text_08CAFF94}, {data_08CF6EF0, text_08CAFF9C},
        {data_08CF6EEC, text_08CAFFA8}, {data_08CF6EE8, text_08CAFFAC}, {data_08CF6EE4, text_08CAFFB4},
        {data_08CF6EE0, text_08CAFFBC},
    };
    GT_FRAME(0x10u);
    constexpr u32 kTree = &g_08CFF120;
    if (priority != 0xFFFFu || (initialize != 1u && initialize != 0u)) return;
    if (initialize == 1u) {
        func_08AAD5F0(game, pointer_cast<Object_08AACE40>(&g_08CFF060));
        func_08AAD9C4(game, pointer_cast<Object_08AAD9C4>(&g_08CF705C));
        for (const auto &symbol : kSymbols) (void)func_08A69B3C(game, symbol[0], symbol[1]);
        put(game, kTree + 0x10u, kTree + 4u);
        put(game, kTree + 0x14u, 0u);
        put(game, kTree + 4u, 0u);
        put(game, kTree + 8u, 0u);
        put(game, kTree + 0xCu, kTree + 4u);
        { frame.close();
          func_08B1B858(game, &g_08CFF110, 0x08A5BD90u, 0u); return; }
    }
    func_08C1EC60(game, kTree, word(game, kTree + 8u));
    for (std::size_t index = std::size(kSymbols); index-- > 0u;) (void)func_08A69D68(game, kSymbols[index][0]);
    func_08AAD860(game, &g_08CF705C);
    frame.close();
    func_08AAD510(game, pointer_cast<Object_08AACE40>(&g_08CFF060));
}

} // namespace gt::game
