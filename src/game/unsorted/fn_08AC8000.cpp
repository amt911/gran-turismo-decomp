// Functions from 08AC8000 on, in address order.
#include "gt/types/08A1.hpp"
#include "gt/types/08A2.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08AC8484u, func_08AC8484, Word, (Game &game, Ptr<Object_08AC7E5C> a0)) {
    return func_08AC8110(game, a0);
}

// Pumps events while the busy flag stays set.
GT_FUNCTION(0x08AC848Cu, func_08AC848C, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    u32 busy = u8_at(game, 0x08CFFF99u);
    while (busy != 0u) {
        func_08B2E2B8(game, 0x18D86u);
        const u32 result = func_08B34DC0(game);
        func_08AD4F1C(game, result);
        busy = u8_at(game, 0x08CFFF99u);
    }
    return busy;
}

// 0x08AC84E4: base constructor, vtable 0x08CD67A0 at +0, zero at +0x18; v0 = the vtable.
GT_FUNCTION(0x08AC84E4u, func_08AC84E4, Word, (Game &game, Ptr<Object_08AC84E4> self)) {
    Frame frame(game, 0x10u);
    func_08AB9BF4(game, pointer_cast<Object_08AB94E4>(self));
    self->f0 = 0x08CD67A0u;
    self->f18 = 0u;
    return 0x08CD67A0u;
}

// 0x08AC8518: same body as 0x08AC84E4.
GT_FUNCTION(0x08AC8518u, func_08AC8518, Word, (Game &game, Ptr<Object_08AC84E4> self)) {
    Frame frame(game, 0x10u);
    func_08AB9BF4(game, pointer_cast<Object_08AB94E4>(self));
    self->f0 = 0x08CD67A0u;
    self->f18 = 0u;
    return 0x08CD67A0u;
}

// jal 0x08AB9BF4(this, a1), then a1 at +0x18 of this and the vtable 0x08CD67A0 at +0; v0 = the vtable.
GT_FUNCTION(0x08AC854Cu, func_08AC854C, Word, (Game &game, Ptr<Object_08AC84E4> self, u32 arg)) {
    {
        Frame frame(game, 0x10u);
        func_08AB9BF4(game, pointer_cast<Object_08AB94E4>(self));
    }
    self->f18 = arg;
    self->f0 = 0x08CD67A0u;
    return 0x08CD67A0u;
}

GT_FUNCTION(0x08AC85CCu, func_08AC85CC, Word, (Game &game, Ptr<Object_08AC84E4> self)) {
    self->f0 = 0x08CD67A0u;
    return func_08AB94E4(game, pointer_cast<Object_08AB94E4>(self));
}

GT_FUNCTION(0x08AC85DCu, func_08AC85DC, Word, (Game &game, Ptr<Object_08AC84E4> self)) {
    self->f0 = 0x08CD67A0u;
    return func_08AB94E4(game, pointer_cast<Object_08AB94E4>(self));
}

GT_FUNCTION(0x08AC85ECu, func_08AC85EC, Void, (Game &game, Ptr<Object_08AC84E4> self)) {
    self->f0 = 0x08CD67A0u;
    {
        Frame frame(game, 0x10u);
        func_08AB94E4(game, pointer_cast<Object_08AB94E4>(self));
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08AC8620u, func_08AC8620, Word, (Game &game, Ptr<Object_08AC84E4> self)) {
    return self->f18;
}

GT_FUNCTION(0x08AC8628u, func_08AC8628, Word, (Game &)) {
    return 0x08CB477Cu;
}

// Rounds the size up to 16 and passes it on with alignment 16.
GT_FUNCTION(0x08AC8634u, func_08AC8634, Word, (Game &game, u32 a0)) {
    static_cast<void>(game.rt);
    const u32 size = (a0 + 0xFu) & ~0xFu;
    return func_08B2B4D8(game, 0x10u, size);
}

GT_FUNCTION(0x08AC8644u, func_08AC8644, Void, (Game &game, u32 a0)) {
    gt_libc_free(game, a0);
}

// Sets up the video system: memory blocks, the display set-up, callbacks and the first task.
GT_FUNCTION(0x08AC864Cu, func_08AC864C, Word, (Game &game)) {
    Frame frame(game, 0x260u);
    put(game, 0x08CDFB3Cu, 0u);
    func_08B2EEB8(game, 0x08CFFF58u);
    func_08B2EEB8(game, 0x08CFFF44u);
    func_08B2EEB8(game, 0x08CFFF30u);
    put(game, frame.at(0u), 8u);
    put(game, frame.at(0x18u), 0x20u);
    put(game, frame.at(0x20u), 0x10u);
    put(game, frame.at(0x1Cu), 0x10u);
    put(game, frame.at(0x30u), 2u);
    put(game, frame.at(8u), 1u);
    put(game, frame.at(0x2Cu), 0x1000u);
    put(game, frame.at(0x24u), 0x200u);
    put(game, frame.at(4u), 0u);
    put(game, frame.at(0xCu), 0u);
    put(game, frame.at(0x10u), 0u);
    put(game, frame.at(0x14u), 0u);
    put(game, frame.at(0x28u), 0u);
    gt_libc_sprintf(game, frame.at(0x50u), 0x08CB4780u, 0x90u, 0x20u, 0x18u, 0x18u, 0x20u, 0x30u);
    func_08AD9738(game, 0x08AC8634u);
    func_08AD9748(game, 0x08AC8644u);
    func_08AD90AC(game, frame.at(0x50u));
    call_address(game, 0x08C7AB20u, {0u, 2u});
    func_08AEFB40(game, 0u, 5u);
    func_08AEFC14(game, 0u, 0x23u, 0x23u);
    func_08AEFC74(game, 0u, 0u, 0x1Eu);
    func_08AEFC74(game, 0u, 1u, 0x1Eu);
    put8(game, 0x08CFFF99u, 1u);
    put(game, frame.at(0x44u), 0x1000u);
    put(game, frame.at(0x48u), 0x08AC848Cu);
    put(game, frame.at(0x4Cu), 0u);
    put(game, frame.at(0x40u), 0u);
    const u32 first = func_08B2E314(game, 2u, 0u);
    const u32 size = func_08B2E134(game, first);
    const u32 thread = func_08B1B92C(game, frame.at(0x48u), frame.at(0x40u), size, 0u);
    put(game, 0x08CFFF9Cu, thread);
    return func_08AEC01C(game, 0x08AC8928u);
}

GT_FUNCTION(0x08AC8880u, func_08AC8880, Word, (Game &game)) {
    return gt_libc_page_heap_heap_lock(game, 0x08CFFF6Cu);
}

GT_FUNCTION(0x08AC888Cu, func_08AC888C, Word, (Game &game)) {
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, 0x08CFFF6Cu));
}

GT_FUNCTION(0x08AC8898u, func_08AC8898, Void, (Game &)) {
}

GT_FUNCTION(0x08AC88F4u, func_08AC88F4, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, float f0)) {
    return func_08AE0244(game, a0, a1, a2, a3, a4, a5, a6, a7, f0);
}

GT_FUNCTION(0x08AC88FCu, func_08AC88FC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AC8904u, func_08AC8904, Word, (Game &game)) {
    return word(game, 0x08CFFF94u);
}

GT_FUNCTION(0x08AC8910u, func_08AC8910, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AC8918u, func_08AC8918, Void, (Game &)) {
}

GT_FUNCTION(0x08AC8920u, func_08AC8920, Word, (Game &)) {
    return 0u;
}

// Calls the handler at +0x80 of a global object with the two arguments.
GT_FUNCTION(0x08AC8928u, func_08AC8928, Word, (Game &game, u32 first, u32 second)) {
    const u32 target = word(game, 0x08CFFE40u + 0x80u);
    low_word_before(game, 0x08CFFE40u);
    return call_address(game, target, {0x08CFFE40u, first, second}).v0;
}

// Sets the flag of the static object and applies it.
GT_FUNCTION(0x08AC8948u, func_08AC8948, Word, (Game &game, Ptr<Object_08AC84E4>, u32 a1)) {
    const u32 flag = (a1 & 0xFFu) != 0u ? 1u : 0u;
    put8(game, 0x08CFFE40u + 0x84u, static_cast<u8>(flag));
    return func_08AD44B4(game, 0x08CFFE40u);
}

// Copies five words of the global block into the output and answers 1.
GT_FUNCTION(0x08AC8964u, func_08AC8964, Word, (Game &game, Ptr<Object_08AC84E4>, Ptr<Object_08AC8964_1> out)) {
    const u32 fifth = word(game, 0x08CFFE40u + 0x98u);
    const u32 first = word(game, 0x08CFFE40u + 0x88u);
    const u32 second = word(game, 0x08CFFE40u + 0x8Cu);
    const u32 third = word(game, 0x08CFFE40u + 0x90u);
    const u32 fourth = word(game, 0x08CFFE40u + 0x94u);
    out->f10 = fifth;
    out->f0 = first;
    out->f4 = second;
    out->f8 = third;
    out->fC = fourth;
    return 1u;
}

GT_FUNCTION(0x08AC8A58u, func_08AC8A58, Void, (Game &game, float step)) {
    // Runs one step of the loop with the frame time in f12, or only flags that a step is wanted.
    if (u8_at(game, 0x08CFFF99u) == 0u) {
        put8(game, 0x08CFFF98u, 1u);
        return;
    }
    {
    Frame frame(game, 0x20u);
    gt_libc_page_heap_heap_lock(game, 0x08CFFF6Cu);
    const u32 first = func_08AEB954(game);
    func_08AD9784(game, first);
    func_08AB9C48(game);
    func_08AD95A0(game);
    func_08AB9A9C(game);
    gt_libc_page_heap_heap_unlock(game, 0x08CFFF6Cu);
    func_08AD96A0(game, step);
    }
    func_08AB9610(game);
}

GT_FUNCTION(0x08AC8AF4u, func_08AC8AF4, Word, (Game &game, Ptr<Object_08AC84E4>, u32 request, Ptr<Object_08AC84E4>, Ptr<Object_08AC84E4>, Ptr<Object_08AC84E4>, Ptr<Object_08AC84E4>, Ptr<Object_08AC84E4>, Ptr<Object_08AC84E4>)) {
    // Records the request, picks the handler by its command, and tail-calls the dispatcher.
    const u32 command = request & 0x3FF;
    const u32 mode = (request >> 10) & 0x3F;
    u32 flag = 1;
    put(game, 0x08CFFF94u, request);
    if (command == 1) {
        put(game, 0x08CDFA84u, 0x08AC8898u);
        flag = 0;
    } else if (command == 2) {
        if (mode == 0) {
            put(game, 0x08CDFA84u, 0x08AC88A0u);
        } else if (mode == 1) {
            put(game, 0x08CDFA84u, 0x08AC88F4u);
        }
    }
    return func_08AD97D8(game, flag);
}

// 0x08AC8BDC: base 0x08ABBB90, vtable 0x08CD67F0.
GT_FUNCTION(0x08AC8BDCu, func_08AC8BDC, Word, (Game &game, Ptr<Object_08AC8BDC> self)) {
    Frame frame(game, 0x10u);
    func_08ABBB90(game, pointer_cast<u32>(self));
    self->f0 = 0x08CD67F0u;
    return 0x08CD67F0u;
}

GT_FUNCTION(0x08AC8C0Cu, func_08AC8C0C, Void, (Game &game, Ptr<Object_08AC8BDC> self)) {
    Frame frame(game, 0x10u);
    func_08ABBB90(game, pointer_cast<u32>(self));
    self->f0 = 0x08CD67F0u;
}

GT_FUNCTION(0x08AC8C3Cu, func_08AC8C3C, Word, (Game &game, Ptr<Object_08AC8BDC> self)) {
    self->f0 = 0x08CD67F0u;
    return func_08ABB390(game, pointer_cast<u32>(self));
}

GT_FUNCTION(0x08AC8C4Cu, func_08AC8C4C, Word, (Game &game, Ptr<Object_08AC8BDC> self)) {
    self->f0 = 0x08CD67F0u;
    return func_08ABB390(game, pointer_cast<u32>(self));
}

GT_FUNCTION(0x08AC8C5Cu, func_08AC8C5C, Void, (Game &game, Ptr<Object_08AC8BDC> self)) {
    self->f0 = 0x08CD67F0u;
    {
        Frame frame(game, 0x10u);
        func_08ABB390(game, pointer_cast<u32>(self));
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08AC8C90u, func_08AC8C90, Word, (Game &)) {
    return 0x08CB48E8u;
}

GT_FUNCTION(0x08AC8C9Cu, func_08AC8C9C, Void, (Game &game)) {
    u32 size;
    u32 buffer;
    {
        Frame frame(game, 0x10u);
        const u32 n = func_08C1A1B8(game, 0x08CFFFE4u);
        size = (n << 5) + (n << 8);
        buffer = func_08B2B5E0(game, size);
    }
    func_08B2B760(game, 0x08CFFFC8u, buffer, size, 288u);
}

// 0x08AC8CF0: 0x08B2B6F4(0x08CFFFC8) makes a handle, 0x08B35254(handle) releases it, and 0x08AD34E0(0x08D00000)
// runs as a tail call. The first `lui a0` is hoisted above the prologue in the asm; only its value matters.
GT_FUNCTION(0x08AC8CF0u, func_08AC8CF0, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    const u32 handle = func_08B2B6F4(game, 0x08CFFFC8u);
    gt_libc_free(game, handle);
    frame.close();
    return func_08AD34E0(game, 0x08D00000u);
}

// func_08AC8D20(): calls the virtual at +0x14 of every object in a global list (object at +0, next
// at +8), under its lock.
GT_FUNCTION(0x08AC8D20u, func_08AC8D20, Void, (Game &game)) {
    constexpr Ptr<Object_08AC8D20_kListHeadC> kListHeadC = 0x08D4059Cu;
    constexpr u32 kListLockC = 0x08D405A4u;
    {
        Frame frame(game, 0x10u);
        (void)gt_libc_page_heap_heap_lock(game, kListLockC);
        for (Ptr<Object_08AC8D20_node> node = kListHeadC->f0; node != 0u; node = node->f8) {
            const Ptr<Object_08AC8D20_object> object = node->f0;
            call_pointer(game, object->f0->f14, {object});
        }
    }
    gt_libc_page_heap_heap_unlock(game, kListLockC);
}

GT_FUNCTION(0x08AC8DA4u, func_08AC8DA4, Word, (Game &game, Ptr<Object_08AC8BDC>, Ptr<u8> a1)) {
    return func_08AD3310(game, 0x08D00000u, a1);
}

// Fills the static pair (value, 0) and returns it.
GT_FUNCTION(0x08AC8DB0u, func_08AC8DB0, Word, (Game &game, Ptr<Object_08AC8BDC> a0)) {
    put(game, 0x08D00108u, a0);
    put(game, 0x08D00108u + 0x4u, 0u);
    return 0x08D00108u;
}

// Hands the block at a1+4 to 08AD35C8 when it starts with the "ESGX" magic.
GT_FUNCTION(0x08AC8DC8u, func_08AC8DC8, Word, (Game &game, Ptr<Object_08AC8BDC>, Ptr<Object_08AC8DC8_1> a1)) {
    const Ptr<Object_08AD35C8> block = a1->f4;
    if (block == 0u) {
        return 0x58470000u;
    }
    const u32 magic = block->f0;
    if (magic == 0x58475345u) return func_08AD35C8(game, block);
    return 0x58475345u;
}

GT_FUNCTION(0x08AC8DF4u, func_08AC8DF4, Word, (Game &)) {
    return 0x08CB48ECu;
}

GT_FUNCTION(0x08AC8E00u, func_08AC8E00, Void, (Game &)) {
}

GT_FUNCTION(0x08AC8E08u, func_08AC8E08, Void, (Game &)) {
}

GT_FUNCTION(0x08AC8E10u, func_08AC8E10, Void, (Game &)) {
}

GT_FUNCTION(0x08AC8E18u, func_08AC8E18, Void, (Game &)) {
}

// Stores a byte at +0x4C of the object the second argument holds.
GT_FUNCTION(0x08AC8E20u, func_08AC8E20, Word, (Game &game, Ptr<Object_08AC8BDC>, Ptr<Object_08AC8E20_1> a1, u32 a2)) {
    const Ptr<Object_08AC8E20_result> object = a1->f4;
    object->f4C = static_cast<u8>(a2);
    return object;
}

// 0x08AC8E2C (a0 = mode, a1 = value): v0 = 0xFFFF unless the 0xFFFF value picks an action. Mode 1 with 0xFFFF: eight 0x20-byte entries from 0x08D00008 are
// set up with 0x08AB94C4 (each one's byte at 0x08D00018 + 0x20 * i cleared after its call), the words 0x08D00000 = 0x08D00008 and 0x08D00004 = 8 are stored,
// 0x08C3C230(0x08CFFFE4, 0x08CB48F4, 0x10) and 0x08C3CD4C(0x08CFFFC8) run, and the function ends with the tail call 0x08B28DCC(0x08CFFFA0) (made after
// the frame is gone). Mode 0 with 0xFFFF: 0x08B28DC4(0x08CFFFA0), 0x08C3CD7C(0x08CFFFC8), 0x08C3C284(0x08CFFFE4), then 0x08AB9404 on the entries from the last
// (0x08D000E8) down to the first (0x08D00008); v0 is the last call's.
GT_FUNCTION(0x08AC8E2Cu, func_08AC8E2C, Void, (Game &game, u32 mode, u32 value)) {
    bool tail = false;
    {
        Frame frame(game, 0x20u);
        if (value != 0xFFFFu || mode > 1u) return;
        if (mode == 1u) {
            for (u32 i = 0; i < 8u; ++i) {
                func_08AB94C4(game, 0x08D00008u + 0x20u * i);
                put8(game, 0x08D00018u + 0x20u * i, 0u);
            }
            put(game, 0x08D00000u + 4u, 8u);
            put(game, 0x08D00000u, 0x08D00008u);
            func_08C3C230(game, 0x08CFFFE4u, 0x08CB48F4u, 0x10u);
            func_08C3CD4C(game, 0x08CFFFC8u);
            tail = true;
        } else {
            func_08B28DC4(game, 0x08CFFFA0u);
            func_08C3CD7C(game, 0x08CFFFC8u);
            func_08C3C284(game, 0x08CFFFE4u);
            u32 entry = 0x08D00108u - 0x20u;
            for (;;) {
                func_08AB9404(game, entry);
                if (entry == 0x08D00008u) break;
                entry -= 0x20u;
            }
        }
    }
    if (tail) func_08B28DCC(game, 0x08CFFFA0u);
}

// Lets the object fill the request, then queues its payload under the lock.
GT_FUNCTION(0x08AC8F74u, func_08AC8F74, Word, (Game &game, Ptr<Object_08AC8BDC> self, Ptr<Object_08AC8F74_1> request)) {
    {
        Frame frame(game, 0x10u);
        call_pointer(game, self->f0->f44, {self});
        const Ptr<Object_08AC8F74_payload> payload = request->f4;
        gt_libc_page_heap_heap_lock(game, 0x08CFFFA0u);
        func_08AD58D8(game, address_of(payload->f8));
        func_08B2B800(game, 0x08CFFFC8u, pointer_cast<Object_08B2B800_1>(payload));
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, 0x08CFFFA0u));
}

// Virtual call (slot +0x10) on the member at +8 of the object a1 refers to.
GT_FUNCTION(0x08AC90BCu, func_08AC90BC, Word, (Game &game, Ptr<Object_08AC8BDC>, Ptr<Object_08AC90BC_1> a1)) {
    const Ptr<Object_08AC90BC_object> object = a1->f4;
    const Ptr<Object_08AC90BC_table> table = object->f8;
    const u32 method = table->f10;
    low_word_before(game, table);
    return call_address(game, method, {object + 0x8u}).v0;
}

// Virtual call on the member at +8 of the object at a1+4.
GT_FUNCTION(0x08AC90D0u, func_08AC90D0, Word, (Game &game, Ptr<Object_08AC8BDC>, Ptr<Object_08AC90D0_1> a1, u32 argument_value)) {
    const Ptr<Object_08AC90D0_object> object = a1->f4;
    const Ptr<Object_08AC90D0_table> table = object->f8;
    const u32 target = table->f8;
    low_word_before(game, table);
    return call_address(game, target, {object + 0x8u, argument_value, 0u, 0u}).v0;
}

// func_08AC90BC with other constants:
GT_FUNCTION(0x08AC90F0u, func_08AC90F0, Word, (Game &game, Ptr<Object_08AC8BDC>, Ptr<Object_08AC90F0_1> a1)) {
    const Ptr<Object_08AC90F0_object> object = a1->f4;
    const Ptr<Object_08AC90F0_table> table = object->f8;
    const u32 method = table->fC;
    low_word_before(game, table);
    return call_address(game, method, {object + 0x8u}).v0;
}

// Stores a word at +0x48 of the object the second argument holds.
GT_FUNCTION(0x08AC9104u, func_08AC9104, Word, (Game &game, Ptr<Object_08AC8BDC>, Ptr<Object_08AC9104_1> a1, u32 a2)) {
    const Ptr<Object_08AC9104_result> object = a1->f4;
    object->f48 = a2;
    return object;
}

// func_08AC9104 with other constants:
GT_FUNCTION(0x08AC9110u, func_08AC9110, Word, (Game &game, Ptr<Object_08AC8BDC>, Ptr<Object_08AC9110_1> a1, u32 a2)) {
    const Ptr<Object_08AC9110_result> object = a1->f4;
    object->f34 = a2;
    return object;
}

// Stores the two floats in the block that follows the header of a1's object.
GT_FUNCTION(0x08AC911Cu, func_08AC911C, Word, (Game &game, Ptr<Object_08AC8BDC>, Ptr<Object_08AC911C_1> a1, float f0, float f1)) {
    const Ptr<Object_08AC911C_result> block = address_of(a1->f4->f8);
    block->f34 = f1;
    block->f30 = f0;
    return block;
}

// Stores a float at +0x40 of the object the second argument holds.
GT_FUNCTION(0x08AC9130u, func_08AC9130, Word, (Game &game, Ptr<Object_08AC8BDC>, Ptr<Object_08AC9130_1> a1, float f0)) {
    const Ptr<Object_08AC9130_result> object = a1->f4;
    object->f40 = f0;
    return object;
}

// func_08AC9130 with other constants:
GT_FUNCTION(0x08AC913Cu, func_08AC913C, Word, (Game &game, Ptr<Object_08AC8BDC>, Ptr<Object_08AC913C_1> a1, float f0)) {
    const Ptr<Object_08AC913C_result> object = a1->f4;
    object->f44 = f0;
    return object;
}

// Forwards to the handler with the member of a1 and a2.
GT_FUNCTION(0x08AC9148u, func_08AC9148, Word, (Game &game, Ptr<Object_08AC8BDC>, Ptr<Object_08AC9148_1> a1, u32 a2, float f0)) {
    const Ptr<Object_08AC9148_member> member = a1->f4;
    return func_08AD5990(game, address_of(member->f8), a2, f0);
}

GT_FUNCTION(0x08AC9158u, func_08AC9158, Word, (Game &game, Ptr<Object_08AC8BDC> owner)) {
    // Takes a block from the pool under its lock and records the owner in it.
    Frame frame(game, 0x10);
    gt_libc_page_heap_heap_lock(game, 0x08CFFFA0u);
    const Ptr<Object_08AC8BAC> found = func_08B2B7D8(game, 0x08CFFFC8u);
    Ptr<Object_08AC8BAC> block = 0;
    if (found != 0) {
        block = found;
        func_08AC8BAC(game, found);
    }
    gt_libc_page_heap_heap_unlock(game, 0x08CFFFA0u);
    Ptr<Object_08AC8BAC> result = 0;
    if (block != 0) {
        block->f0 = owner;
        result = block;
    }
    return result;
}

// 0x08AC91D0: callee(a0) first; then the object's links and flags are cleared. v0 stays the callee's result.
GT_FUNCTION(0x08AC91D0u, func_08AC91D0, Word, (Game &game, Ptr<Object_08AC91D0> self)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    result = func_08AD55EC(game, self);
    self->f2C = self;
    self->f30 = 0u;
    self->f34 = 0u;
    self->f35 = 0u;
    self->f28 = 0u;
    return result;
}

// Calls 08AD55EC on self, then sets: self at +0x2C, words zero at +0x28 and +0x30, bytes zero at +0x34 and +0x35.
GT_FUNCTION(0x08AC9208u, func_08AC9208, Void, (Game &game, Ptr<Object_08AC91D0> self)) {
    Frame frame(game, 0x10u);
    {
        func_08AD55EC(game, self);
    }
    self->f2C = self;
    self->f30 = 0u;
    self->f34 = 0u;
    self->f35 = 0u;
    self->f28 = 0u;
}

GT_FUNCTION(0x08AC9240u, func_08AC9240, Void, (Game &game, Ptr<Object_08AC9240> self)) {
    bool tail = false;
    {
        Frame frame(game, 0x10u);
        func_08B1FC48(game, 0x08D00114u, pointer_cast<Object_08B1FC48_1>(self));
        if (self != 0u) {
            func_08AD380C(game, self);
            tail = true;
        }
    }
    if (tail) func_08B64654(game, self);
}

// 0x08AC9294: base 0x08ABC5E0, vtable 0x08CD6890.
GT_FUNCTION(0x08AC9294u, func_08AC9294, Word, (Game &game, Ptr<Object_08AC9294> self)) {
    Frame frame(game, 0x10u);
    func_08ABC5E0(game, pointer_cast<u32>(self));
    self->f0 = 0x08CD6890u;
    return 0x08CD6890u;
}

GT_FUNCTION(0x08AC92C4u, func_08AC92C4, Void, (Game &game, Ptr<Object_08AC9294> self)) {
    Frame frame(game, 0x10u);
    func_08ABC5E0(game, pointer_cast<u32>(self));
    self->f0 = 0x08CD6890u;
}

GT_FUNCTION(0x08AC92F4u, func_08AC92F4, Word, (Game &game, Ptr<Object_08AC9294> self)) {
    self->f0 = 0x08CD6890u;
    return func_08ABBCD8(game, pointer_cast<u32>(self));
}

GT_FUNCTION(0x08AC9304u, func_08AC9304, Word, (Game &game, Ptr<Object_08AC9294> self)) {
    self->f0 = 0x08CD6890u;
    return func_08ABBCD8(game, pointer_cast<u32>(self));
}

GT_FUNCTION(0x08AC9314u, func_08AC9314, Void, (Game &game, Ptr<Object_08AC9294> self)) {
    self->f0 = 0x08CD6890u;
    {
        Frame frame(game, 0x10u);
        func_08ABBCD8(game, pointer_cast<u32>(self));
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08AC9348u, func_08AC9348, Word, (Game &)) {
    return 0x08CB4914u;
}

// func_08AC9354() / func_08AC8C9C(): sizes from func_08C1A1B8(0x08D00194 / 0x08CFFFE4) (n << 6 / (n << 5) + (n << 8)),
// func_08B2B5E0(size), then func_08B2B760(0x08D00178 / 0x08CFFFC8, buffer, size, 64 / 288) (tail call).
GT_FUNCTION(0x08AC9354u, func_08AC9354, Void, (Game &game)) {
    u32 size;
    u32 buffer;
    {
        Frame frame(game, 0x10u);
        size = func_08C1A1B8(game, 0x08D00194u) << 6;
        buffer = func_08B2B5E0(game, size);
    }
    func_08B2B760(game, 0x08D00178u, buffer, size, 64u);
}

GT_FUNCTION(0x08AC93C0u, func_08AC93C0, Word, (Game &game, Ptr<Object_08AC9294>, Ptr<Object_08AC9294>, Ptr<Object_08AC9294>, Ptr<Object_08AC9294>, Ptr<Object_08AC9294>, Ptr<Object_08AC9294>, Ptr<Object_08AC9294>, Ptr<Object_08AC9294>)) {
    return func_08AD95A0(game);
}

GT_FUNCTION(0x08AC93C8u, func_08AC93C8, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

// func_08AC93D0(_, key, out_owner, out_index) -> whether some registered object (list at 0x08D00118, next
// +0x8) has key (func_08AD3798); then out = (object + 0x28, index), else (0, -1).
GT_FUNCTION(0x08AC93D0u, func_08AC93D0, Word, (Game &game, Ptr<Object_08AC9294>, u32 key, Ptr<Object_08AC93D0_2> out_owner, Ptr<Object_08AC93D0_3> out_index)) {
    Frame frame(game, 0x20u);
    for (Ptr<Object_08AC93D0_node> node = word(game, 0x08D00118u); node != 0u; node = node->f8) {
        const Ptr<Object_08AD3798> object = node->f0;
        const u32 index = func_08AD3798(game, object, key);
        if (static_cast<s32>(index) >= 0) {
            out_owner->f0 = object + 0x28u;
            out_index->f0 = index;
            return 1u;
        }
    }
    out_owner->f0 = 0u;
    out_index->f0 = 0xFFFFFFFFu;
    return 0u;
}

GT_FUNCTION(0x08AC9470u, func_08AC9470, Word, (Game &game, Ptr<Object_08AC9294>, Ptr<Object_08AC9470_1> a1, Ptr<Object_08AC9470_1> a2, Ptr<Object_08AC9470_1> a3, Ptr<Object_08AC9470_1> a4, Ptr<Object_08AC9470_1> a5, Ptr<Object_08AC9470_1> a6, Ptr<Object_08AC9470_1> a7)) {
    const Ptr<Object_08AD5624> object = a1->f4;
    Frame frame(game, 0x10u);
    return func_08AD5624(game, object, a1, a2, a3, a4, a5, a6, a7) & 0xFFu;
}

GT_FUNCTION(0x08AC9490u, func_08AC9490, Word, (Game &game, Ptr<Object_08AC9294> a0, Ptr<u8> a1)) {
    return func_08AD4F8C(game, a0, a1);
}

GT_FUNCTION(0x08AC94C4u, func_08AC94C4, Void, (Game &)) {
}

GT_FUNCTION(0x08AC94CCu, func_08AC94CC, Void, (Game &)) {
}

GT_FUNCTION(0x08AC94D4u, func_08AC94D4, Void, (Game &)) {
}

GT_FUNCTION(0x08AC94DCu, func_08AC94DC, Word, (Game &game, Ptr<Object_08AC9294>, Ptr<Object_08AC94DC_1> a1, float f0)) {
    const Ptr<Object_08AC94DC_result> object = a1->f4;
    object->f14 = f0;
    return object;
}

GT_FUNCTION(0x08AC94E8u, func_08AC94E8, Word, (Game &game, Ptr<Object_08AC9294>, Ptr<Object_08AC94E8_1> a1, float f0)) {
    const Ptr<Object_08AC94E8_result> object = a1->f4;
    object->f18 = f0;
    return object;
}

GT_FUNCTION(0x08AC94F4u, func_08AC94F4, Word, (Game &game, Ptr<Object_08AC9294>, Ptr<Object_08AC94F4_1> a1, float f0)) {
    const Ptr<Object_08AC94F4_result> object = a1->f4;
    object->f1C = f0;
    return object;
}

// Stores f12 into slot `a2` (below 2) of the float pair at +0x20 of the object held by a1.
GT_FUNCTION(0x08AC9500u, func_08AC9500, Word, (Game &game, Ptr<Object_08AC9294>, Ptr<Object_08AC9500_1> a1, u32 index, float f0)) {
    u32 entry = a1->f4;
    if (static_cast<s32>(index) < 2) {
        entry += index * 4u;
        put_float(game, entry + 0x20u, f0);
    }
    return entry;
}

GT_FUNCTION(0x08AC9520u, func_08AC9520, Void, (Game &)) {
}

// Sets the flag byte of the object a1 refers to.
GT_FUNCTION(0x08AC9528u, func_08AC9528, Word, (Game &game, Ptr<Object_08AC9294>, Ptr<Object_08AC9528_1> a1)) {
    const Ptr<Object_08AC9528_object> object = a1->f4;
    object->f34 = 1u;
    return 1u;
}

GT_FUNCTION(0x08AC9538u, func_08AC9538, Void, (Game &)) {
}

// func_08AC9540(this, request): between func_08AB9CB0 / func_08AB9CFC, the request's item (+0x4) takes its kind
// and ids from the packed +0x30 and is resolved (func_08AD572C, keeping it when it was marked +0x34), marked
// done (+0x35); a marked item then goes to this's virtual +0x40(request).
GT_FUNCTION(0x08AC9540u, func_08AC9540, Void, (Game &game, Ptr<Object_08AC9294> self, Ptr<Object_08AC9540_1> request)) {
    const Ptr<Object_08AD56AC> item = request->f4;
    const bool marked = item->f34 != 0u;
    {
        Frame frame(game, 0x20u);
        (void)func_08AB9CB0(game);
        const u32 packed = item->f30;
        const u32 group = (packed >> 16) & 0xFFu;
        item->f0 = group == 1u ? 2u : group == 2u ? 0u : 1u;
        item->f8 = (packed >> 8) & 0xFFu;
        item->fC = packed & 0xFFu;
        (void)func_08AD572C(game, item, marked ? 0u : 1u);
        item->f35 = 1u;
        func_08AB9CFC(game);
    }
    if (marked) call_slot(game, self, 0x40u, {self, request});
}

// func_08AC9854(this, request): unless the request's item (+0x4) is marked (+0x34), this's virtual
// +0x78(request, 1); then, under the lock at 0x08D00150, func_08AD569C(item) and its removal from the
// set at 0x08D00178 (func_08B2B800).
GT_FUNCTION(0x08AC9854u, func_08AC9854, Void, (Game &game, Ptr<Object_08AC9294> self, Ptr<Object_08AC9854_1> request)) {
    const Ptr<Object_08AD5658> item = request->f4;
    {
        Frame frame(game, 0x10u);
        if (item->f34 == 0u) (void)call_slot(game, self, 0x78u, {self, request, 1u});
        (void)gt_libc_page_heap_heap_lock(game, 0x08D00150u);
        (void)func_08AD569C(game, item);
        func_08B2B800(game, 0x08D00178u, pointer_cast<Object_08B2B800_1>(item));
    }
    gt_libc_page_heap_heap_unlock(game, 0x08D00150u);
}

// 0x08AC99A4: the node of the list headed at 0x08D00118 whose word at +0x10 is a0 and whose word at +0x14 is a1; 0 if none.
GT_FUNCTION(0x08AC99A4u, func_08AC99A4, Word, (Game &game, u32 first, u32 second)) {
    Ptr<Object_08AC99A4_result> found = 0u;
    for (Ptr<Object_08AC99A4_entry> entry = word(game, 0x08D00118u); entry != 0u; entry = entry->f8) {
        const Ptr<Object_08AC99A4_result> node = entry->f0;
        if (node->f10 == first && node->f14 == second) {
            found = node;
            break;
        }
    }
    return found;
}

// func_08AC9A8C(this, request, n) -> the +0x28 of a free voice (func_08B2B7D8 on the set at 0x08D00178,
// prepared by func_08AC9208 under the lock at 0x08D00150) bound to this and to sample n of the request's
// item (func_08AD37F8's key, its bank entry's +0x10); 0 when n is out of range.
GT_FUNCTION(0x08AC9A8Cu, func_08AC9A8C, Word, (Game &game, Ptr<Object_08AC9294> self, Ptr<Object_08AC9A8C_1> a1, u32 n)) {
    const Ptr<Object_08AD37F8> item = a1->f4;
    if (!(static_cast<s32>(n) < static_cast<s32>(item->f18))) {
        return 0u;
    }
    Frame frame(game, 0x20u);
    (void)gt_libc_page_heap_heap_lock(game, 0x08D00150u);
    Ptr<Object_08AC91D0> voice = 0u;
    if (const Ptr<Object_08AC91D0> found = func_08B2B7D8(game, 0x08D00178u); found != 0u) {
        voice = found;
        (void)func_08AC9208(game, found);
    }
    (void)gt_libc_page_heap_heap_unlock(game, 0x08D00150u);
    voice->f28 = self;
    const u32 key = func_08AD37F8(game, item, n);
    voice->f30 = key;
    voice->f4 = word(game, item->f30[key >> 24] + 16u);
    return voice + 40u;
}

// Sets up or tears down the game's shared state according to the selector: 1 initializes, 0 resets; other selectors do nothing.
// selector is a0 and tag (must be 0xFFFF to act) is a1.
GT_FUNCTION(0x08ACA02Cu, func_08ACA02C, Word, (Game &game, u32 selector, u32 tag)) {
    Frame frame(game, 0x10u);
    if (selector == 1u) {
        if (tag != 0xFFFFu) return 0xFFFFu;
        func_08C3C230(game, 0x08D00194u, 0x08CB4958u, 0x40u);
        func_08C3CD4C(game, 0x08D00178u);
        func_08B28DCC(game, 0x08D00150u);
        func_08C1A21C(game, 0x08D00138u, 0x08CB4978u);
        func_08C3CF04(game, 0x08D00120u, 0x08CB4990u);
        frame.close();
        return func_08C3CF3C(game, 0x08D00114u);
    }
    if (selector != 0u) return 1u;
    if (tag != 0xFFFFu) return 0xFFFFu;
    put(game, 0x08D00114u, 0x08CD6930u);
    func_08B1FD74(game, 0x08D00114u);
    func_08C3CFAC(game, 0x08D00120u);
    func_08C1A2D4(game, 0x08D00138u);
    func_08B28DC4(game, 0x08D00150u);
    func_08C3CD7C(game, 0x08D00178u);
    frame.close();
    return func_08C3C284(game, 0x08D00194u);
}

GT_FUNCTION(0x08ACA300u, func_08ACA300, Void, (Game &game, Ptr<Object_08ACA300> a0)) {
    a0->f220.f0 = 0u;
}

// Table lookup: a1 is an index, a0 the table, +0x220 the count. Inside the count, the entry address is a0 + 68 * a1 (stored to a2 when a2 is non-null, result 0); otherwise (or a2 null) the result is 0x80001000. v1 = 1 when inside, else 0 (the scaled index when inside).
GT_FUNCTION(0x08ACA378u, func_08ACA378, Word, (Game &game, Ptr<Object_08ACA378> self, u32 index, Ptr<Object_08ACA378_2> out)) {
    const u32 inside = index < self->f220 ? 1u : 0u;
    u32 result = 0x80001000u;
    u32 scaled = inside;
    if (inside != 0u) {
        scaled = index << 6;
        const u32 entry = self + ((index << 2) + scaled);
        if (out != 0u) {
            out->f0 = entry;
            result = 0u;
        }
    }
    return result;
}

GT_FUNCTION(0x08ACA3B0u, func_08ACA3B0, Word, (Game &game, Ptr<Object_08ACA3B0> self)) {
    return self->f220;
}

GT_FUNCTION(0x08ACA3B8u, func_08ACA3B8, Word, (Game &game, Ptr<Object_08ACA3B8> self)) {
    self->f4 = 0u;
    self->f0 = 0u;
    return 0u;
}

GT_FUNCTION(0x08ACA3C8u, func_08ACA3C8, Void, (Game &game, Ptr<Object_08ACA3B8> a0, Ptr<Object_08ACA300> a1)) {
    a0->f0 = a1;
}

GT_FUNCTION(0x08ACA3D4u, func_08ACA3D4, Word, (Game &game, Ptr<Object_08ACA3D4> a0)) {
    a0->f4 = 0u;
    return 0u;
}

GT_FUNCTION(0x08ACA3E0u, func_08ACA3E0, Word, (Game &game, Ptr<Object_08ACA3E0> a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = a0->f4 + 1u;
    a0->f4 = kept_v1;
    return 0u;
}

// Answers 1 when the object at +0 is there and its count at +4 is below what 0x08ACA3B0 returns for it; the null path
// answers 0x80001002.
GT_FUNCTION(0x08ACA3F4u, func_08ACA3F4, Word, (Game &game, Ptr<Object_08ACA3F4> self)) {
    u32 below = 0x80001002u;
    {
        Frame frame(game, 0x10u);
        const Ptr<Object_08ACA3B0> object = self->f0;
        if (object != 0u) {
            const u32 limit = func_08ACA3B0(game, object);
            below = self->f4 < limit ? 1u : 0u;
        }
    }
    return below;
}

GT_FUNCTION(0x08ACA49Cu, func_08ACA49C, Word, (Game &game, Ptr<Object_08ACA460> a0)) {
    return func_08ACA460(game, a0);
}

GT_FUNCTION(0x08ACA4A4u, func_08ACA4A4, Word, (Game &game, Ptr<Object_08ACA460> a0)) {
    return func_08ACA460(game, a0);
}

GT_FUNCTION(0x08ACA4ACu, func_08ACA4AC, Void, (Game &)) {
}

GT_FUNCTION(0x08ACA4B4u, func_08ACA4B4, Void, (Game &)) {
}

GT_FUNCTION(0x08ACA4BCu, func_08ACA4BC, Word, (Game &game, Ptr<u32> a0)) {
    return (*a0 + 0xBCAAB0AAu) == 0u ? 1u : 0u;
}

GT_FUNCTION(0x08ACA4D4u, func_08ACA4D4, Void, (Game &)) {
}

GT_FUNCTION(0x08ACA4DCu, func_08ACA4DC, Void, (Game &)) {
}

GT_FUNCTION(0x08ACA4E4u, func_08ACA4E4, Void, (Game &)) {
}

GT_FUNCTION(0x08ACA4ECu, func_08ACA4EC, Void, (Game &)) {
}

GT_FUNCTION(0x08ACA584u, func_08ACA584, Word, (Game &game, u32, Ptr<Object_08ACA584_1> object)) {
    bool accepted = false;
    {
        Frame frame(game, 0x10u);
        if (object != 0u) accepted = func_08ACA4BC(game, address_of(object->f0)) != 0u;
    }
    if (accepted) {
        return func_08ACA3D4(game, address_of(object->f22C));
    }
    return 0x80001000u;
}

GT_FUNCTION(0x08ACA5D4u, func_08ACA5D4, Word, (Game &game, u32, Ptr<Object_08ACA5D4_1> object)) {
    bool accepted = false;
    {
        Frame frame(game, 0x10u);
        if (object != 0u) accepted = func_08ACA4BC(game, address_of(object->f0)) != 0u;
    }
    if (accepted) {
        return func_08ACA3E0(game, address_of(object->f22C));
    }
    return 0x80001000u;
}

GT_FUNCTION(0x08ACA624u, func_08ACA624, Word, (Game &game, u32, Ptr<Object_08ACA624_1> object)) {
    bool accepted = false;
    {
        Frame frame(game, 0x10u);
        if (object != 0u) accepted = func_08ACA4BC(game, address_of(object->f0)) != 0u;
    }
    if (accepted) {
        return func_08ACA3F4(game, address_of(object->f22C));
    }
    return 0x80001000u;
}

// func_08ACA948(this) -> 0x80001000 when +0x0 is set; else +0x0 = 0x08D001B4 and 0.
GT_FUNCTION(0x08ACA948u, func_08ACA948, Word, (Game &game, Ptr<u32> a0)) {
    if (*a0 != 0u) {
        return 0x80001000u;
    }
    *a0 = 0x08D001B4u;
    return 0u;
}

// func_08ACA970(this): as func_08894028.
GT_FUNCTION(0x08ACA970u, func_08ACA970, Void, (Game &game, Ptr<Object_08ACA970> self)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_08ACA970_object> object = self->f4;
    if (object == 0u) return;
    call_pointer(game, *object->f0, {object, self->f0});
    self->f0 = 0u;
    self->f4 = 0u;
}

// 0x08ACAC0C (a0 = object): 0x08ACA30C(object, frame, 0x40) fills a 0x40-byte block; when that did not fail it goes on to
// 0x08ACAA20(object, frame, object, 8, object + 0x220). v0 is the failed read's result on the early exit.
GT_FUNCTION(0x08ACAC0Cu, func_08ACAC0C, Word, (Game &game, Ptr<Object_08ACA300> self)) {
    Frame frame(game, 0x50u);
    const u32 result = func_08ACA30C(game, self, frame.at(0u), 0x40u);
    if (static_cast<s32>(result) < 0) return result;
    return func_08ACAA20(game, self, frame.at(0u), self, 8u, address_of(self->f220));
}

GT_FUNCTION(0x08ACADA0u, func_08ACADA0, Word, (Game &game, Ptr<Object_08A1B3C4> self, Ptr<Object_08ACAD3C_1> a1)) {
    return func_08ACAD3C(game, self->f0, a1);
}

GT_FUNCTION(0x08ACAFCCu, func_08ACAFCC, Word, (Game &game, Ptr<Object_08A1B388> self, Ptr<u32> a1)) {
    return func_08ACA4F4(game, self->f0, a1);
}

GT_FUNCTION(0x08ACAFD4u, func_08ACAFD4, Word, (Game &game, Ptr<Object_08A1B390> self, Ptr<u32> a1)) {
    return func_08ACA53C(game, self->f0, a1);
}

GT_FUNCTION(0x08ACAFDCu, func_08ACAFDC, Word, (Game &game, Ptr<Object_08A1B398> self, Ptr<Object_08ACA460> a1)) {
    return func_08ACAC58(game, self->f0, a1);
}

GT_FUNCTION(0x08ACAFE4u, func_08ACAFE4, Word, (Game &game, Ptr<Object_08A1B3A0> self, Ptr<Object_08ACA584_1> a1)) {
    return func_08ACA584(game, self->f0, a1);
}

GT_FUNCTION(0x08ACAFECu, func_08ACAFEC, Word, (Game &game, Ptr<Object_08A1B3A8> self, Ptr<Object_08ACA5D4_1> a1)) {
    return func_08ACA5D4(game, self->f0, a1);
}

GT_FUNCTION(0x08ACAFF4u, func_08ACAFF4, Word, (Game &game, Ptr<Object_08A1B3B0> self, Ptr<Object_08ACA624_1> a1)) {
    return func_08ACA624(game, self->f0, a1);
}

GT_FUNCTION(0x08ACAFFCu, func_08ACAFFC, Word, (Game &game, Ptr<Object_08A1B3B8> self, Ptr<Object_08ACA674_1> a1, Ptr<Object_08A1B3B8_1> a2)) {
    return func_08ACAEB0(game, self->f0, a1, a2);
}

// 08ACB048: a three-word output (call result, then a 0x08D771B0 pointer); a name byte decides whether 08B64494 runs.
GT_FUNCTION(0x08ACB048u, func_08ACB048, Word, (Game &game, Ptr<Object_08ACB048> out)) {
    constexpr u32 kName = 0x08D771A8u;
    constexpr u32 kSlot = 0x08D771B0u;
    constexpr u32 kHigh = 0x08D70000u;
    u32 result = 0u;
    {
        Frame frame(game, 0x10u);
        out->f0 = static_cast<u32>(func_08B62344(game, 1u));
        if (s8_at(game, kName) != 0) {
            result = kHigh;
        } else {
            const u32 found = static_cast<u32>(func_08B6441C(game, kName));
            if (found == 0u) {
                result = 0u;
            } else {
                put(game, kSlot, 0x08CD6940u);
                result = static_cast<u32>(func_08B64494(game, kName));
            }
        }
        out->f4 = kSlot;
    }
    return result;
}

GT_FUNCTION(0x08ACB168u, func_08ACB168, Void, (Game &game, Ptr<Object_08ACB168> self)) {
    Frame frame(game, 0x10u);
    func_08ABFD0C(game, pointer_cast<Object_08A1AA24>(self), 0x08D77204u, 0x08D771D0u);
    self->f0 = 0x08CD6970u;
    func_08B28D34(game, address_of(self->f60));
    self->f60.f2C.f4 = 0u;
    put8(game, self + 0x8Cu, 0u);
    put8(game, self + 0x8Du, 0u);
}

GT_FUNCTION(0x08ACB1BCu, func_08ACB1BC, Word, (Game &game, Ptr<Object_08A1CB1C> self)) {
    const Ptr<Object_08ACB484> inner = self->f0;
    return u8_at(game, inner + 140u);
}

GT_FUNCTION(0x08ACB358u, func_08ACB358, Word, (Game &game, Ptr<Object_08ACB358> self)) {
    return func_08ACB30C(game, self->f0);
}

// func_08ACB168 with other constants:
GT_FUNCTION(0x08ACB360u, func_08ACB360, Word, (Game &game, Ptr<Object_08ACB168> self)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    func_08ABFD0C(game, pointer_cast<Object_08A1AA24>(self), 0x08D77204u, 0x08D771D0u);
    self->f0 = 0x08CD6970u;
    result = func_08B28D34(game, address_of(self->f60));
    self->f60.f2C.f4 = 0u;
    put8(game, self + 0x8Cu, 0u);
    put8(game, self + 0x8Du, 0u);
    return result;
}

// 0x208 (0x08ACB3B4, a0 = object): takes the 0x08B34888 lock on this+0x60, asks 0x08C7B1A8 for a state and, when the byte
// at +0x8C is set and the state is not 1..4, asks 0x08C7B190(word at +0x94) for a value (+0x90 = it, byte +0x8D = 1 when
// it is null) and clears +0x8C. Otherwise state 2 runs 0x08C7B1D8(1), state 3 0x08C7B1C0, and state 0 clears +0x8D
// with 0x08B34CA0 when it was set. The lock is released by 0x08B34B24, which the function jumps to with this+0x60.
GT_FUNCTION(0x08ACB3B4u, func_08ACB3B4, Word, (Game &game, Ptr<Object_08ACB168> self)) {
    const Ptr<Object_08ACD404_1> lock = address_of(self->f60);
    {
        Frame frame(game, 0x10u);
        func_08B34888(game, lock);
        const u32 state = call_address(game, 0x08C7B1A8u, {lock}).v0;
        if (u8_at(game, self + 0x8Cu) != 0u && state - 1u >= 4u) {
            const u32 value = call_address(game, 0x08C7B190u, {self->f60.f2C.f8.f0}).v0;
            self->f60.f2C.f4 = value;
            if (value == 0u) put8(game, self + 0x8Du, 1u);
            put8(game, self + 0x8Cu, 0u);
        } else if (state == 2u) {
            call_address(game, 0x08C7B1D8u, {1u});
        } else if (state == 3u) {
            call_address(game, 0x08C7B1C0u, {lock});
        } else if (state == 0u && u8_at(game, self + 0x8Du) != 0u) {
            put8(game, self + 0x8Du, 0u);
            func_08B34CA0(game, lock);
        }
    }
    return static_cast<u32>(func_08B34B24(game, lock));
}

GT_FUNCTION(0x08ACB4F8u, func_08ACB4F8, Word, (Game &game, Ptr<Object_08A1CB1C> self)) {
    return func_08ACB484(game, self->f0);
}

// ---- 0x08ACB500: 0x08ACB4F8(this); when this->+4 exists, call its vtable word 0 with (object, *this) and clear both
// words. v0 is the last call's. ----
GT_FUNCTION(0x08ACB500u, func_08ACB500, Void, (Game &game, Ptr<Object_08A1CB1C> self)) {
    Frame frame(game, 0x10u);
    func_08ACB4F8(game, self);
    const Ptr<Object_08ACB500_object> object = self->f4;
    if (object != 0u) {
        const Ptr<u32> vtable = object->f0;
        call_pointer(game, *vtable, {object, self->f0});
        self->f0 = 0u;
        self->f4 = 0u;
    }
}

GT_FUNCTION(0x08ACB5B4u, func_08ACB5B4, Void, (Game &game, Ptr<Object_08A1CB1C> self, Ptr<Object_08A1CDBC> a1)) {
    func_08ACB548(game, self->f0, a1);
}

// Written out (not via guarded_singleton): the asm loads the HI half of the guard/slot address (0x08D70000) into
// v0 and v1 at 0x08ACB634/638, and the guard calls' own v0/v1 are the exit values; the helper's 0x08D70000 is wrong here.
GT_FUNCTION(0x08ACB604u, func_08ACB604, Word, (Game &game, Ptr<Object_08ACB604> self)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    const Ptr<Object_08ACB168> obj = static_cast<u32>(func_08B62344(game, 0x0098u));
    func_08ACB168(game, obj);
    self->f0 = obj;
    const Ptr<s8> guard = 0x08D771C8u;
    const Ptr<u32> slot = 0x08D77238u;
    result = 0x08D70000u;
    if (*guard == 0) {
        const u32 init = static_cast<u32>(func_08B6441C(game, guard));
        result = init;
        if (init != 0u) {
            *slot = 0x08CD69E8u;
            const u32 release = static_cast<u32>(func_08B64494(game, pointer_cast<Object_08B64494>(guard)));
            result = release;
        }
    }
    self->f4 = slot;
    return result;
}

// Copies the 0x44 bytes at a1 to a0 + 0x60 (four words per turn, then the last one); answers that last word.
GT_FUNCTION(0x08ACB788u, func_08ACB788, Void, (Game &game, Ptr<Object_08ACB788> a0, Ptr<Object_08ACB788_1> a1)) {
    const u32 end = a1 + 0x40u;
    u32 source = a1;
    Ptr<Object_08ACB788_destination> destination = address_of(a0->f60);
    do {
        const u32 first = word(game, source);
        const u32 second = word(game, source + 4u);
        const u32 third = word(game, source + 8u);
        const u32 fourth = word(game, source + 0xCu);
        destination->f0 = first;
        source += 0x10u;
        ++destination;
        put(game, destination - 0xCu, second);
        put(game, destination - 8u, third);
        put(game, destination - 4u, fourth);
    } while (source != end);
    const u32 last = word(game, source);
    destination->f0 = last;
}

// 0x08ACB910 (a1 = the record): memset(0x44), then word(+4) is a 13-entry table lookup of the global 0x08D69524 (0
// above 12). 0x08B2ED74(9, record + 8) failing leaves v1 = 0; otherwise word(record) = 0x44 and 0x08B2E314(1, 1), (1,
// 3), (1, 2) and (1, 0) fill +0xC, +0x10, +0x14 and +0x18, the words at +0x20, +0x24, +0x28, +0x2C, +0x38 and +0x40
// are cleared and v1 = 1. v0 = v1.
GT_FUNCTION(0x08ACB910u, func_08ACB910, Word, (Game &game, Ptr<Object_08ACB910>, Ptr<Object_08ACB910_1> record)) {
    Frame frame(game, 0x10u);
    static const u32 kIds[13] = {0u, 1u, 1u, 2u, 3u, 4u, 5u, 6u, 7u, 8u, 9u, 10u, 11u};
    gt_libc_memset(game, pointer_cast<u8>(record), 0u, 0x44u);
    const u32 state = word(game, 0x08D69524u);
    record->f4 = state < 13u ? kIds[state] : 0u;
    if (func_08B2ED74(game, 9u, record + 8u) != 0u) {
        return 0u;
    }
    record->f0 = 0x44u;
    record->fC = func_08B2E314(game, 1u, 1u);
    record->f10 = func_08B2E314(game, 1u, 3u);
    record->f14 = func_08B2E314(game, 1u, 2u);
    record->f18 = func_08B2E314(game, 1u, 0u);
    record->f40 = 0u;
    record->f20 = 0u;
    record->f24 = 0u;
    record->f28 = 0u;
    record->f2C = 0u;
    record->f38 = 0u;
    return 1u;
}

GT_FUNCTION(0x08ACBA4Cu, func_08ACBA4C, Word, (Game &game, Ptr<Object_08ACBA4C> self)) {
    const Ptr<Object_08ACBA4C_inner> inner = self->f0;
    return inner->fA4;
}

// 0x08ACBACC (a0 = object): under the lock at a0+0xA8, 0x08C7B198's state with the byte at +0xA5 set and a state of
// 1..4 goes to 0x08C7B188 on +0x60 (a non-negative answer sets the byte at +0xA4); otherwise state 2 asks 0x08C7B1B0
// and states 3 or a negative answer ask 0x08C7B1E8, after whose success a zero state clears +0xA4 through 0x08B34CA0.
// The lock is always released by the tail call 0x08B34B24.
GT_FUNCTION(0x08ACBACCu, func_08ACBACC, Word, (Game &game, Ptr<Object_08ACB73C> self)) {
    const Ptr<Object_08ACD404_1> lock = address_of(self->fA8);
    {
        Frame frame(game, 0x10u);
        func_08B34888(game, lock);
        const u32 state = call_address(game, 0x08C7B198u, {}).v0;
        if (self->fA5 != 0u && !(state - 1u < 4u)) {
            const s32 answer = static_cast<s32>(call_address(game, 0x08C7B188u, {self + 0x60u}).v0);
            if (answer >= 0) self->fA4 = 1u;
            self->fA5 = 0u;
        } else {
            u32 compared = 0u;
            if (state == 2u) compared = call_address(game, 0x08C7B1B0u, {1u}).v0;
            const bool proceed = state == 3u || static_cast<s32>(compared) < 0
                                     ? static_cast<s32>(call_address(game, 0x08C7B1E8u, {}).v0) >= 0
                                     : true;
            if (proceed && state == 0u && self->fA4 != 0u) {
                self->fA4 = 0u;
                func_08B34CA0(game, lock);
            }
        }
    }
    return static_cast<u32>(func_08B34B24(game, lock));
}

// 0x08ACBBA8 (a0 = object): lock object + 0xA8, 0x08C7B1E8 asks for a value, unlock; v0 = the negation of its sign bit.
GT_FUNCTION(0x08ACBBA8u, func_08ACBBA8, Word, (Game &game, Ptr<Object_08ACBBA8> a0)) {
    const Ptr<Object_08ACD404_1> handle = address_of(a0->fA8);
    Frame frame(game, 0x10u);
    func_08B34888(game, handle);
    const u32 value = call_address(game, 0x08C7B1E8u, {handle}).v0;
    const u32 sign = value >> 31u;
    func_08B34B24(game, handle);
    return sign ^ 1u;
}

// 0x088750E4 (a0 = pointer to the argument): 0x08875CD0(*a0); v0 = its result.
// 0x08892084 (a0 = pointer to the object): 0x08891F04(*a0); v0 = its result.
// 0x08ACBBF4 (a0 = pointer to the object): 0x08ACBBA8(*a0); v0 = its result.
GT_FUNCTION(0x08ACBBF4u, func_08ACBBF4, Word, (Game &game, Ptr<Object_08A2AA84> a0)) {
    Frame frame(game, 0x10u);
    return func_08ACBBA8(game, a0->f0);
}

// 0x08ACBC78 (a0 = object, a1 = an argument passed on): the object's state block (*object + 0xA8) is locked, *object
// prepared (0x08ACBC10); when bytes +0xA5 and +0xA4 are both clear, 0x08ACB788(*object, a1) runs, the vtable slot 0x1C is called and
// byte +0xA5 set. The block is unlocked. v0 = 1 when that arm ran, else 0.
GT_FUNCTION(0x08ACBC78u, func_08ACBC78, Word, (Game &game, Ptr<Object_08ACB910> self, Ptr<Object_08ACB788_1> arg)) {
    Frame frame(game, 0x20u);
    u32 result = 0u;
    const Ptr<Object_08ACD404_1> state = address_of(self->f0->fA8);
    func_08B34888(game, state);
    func_08ACBC10(game, self->f0);
    const Ptr<Object_08ACB788> object = self->f0;
    if (object->fA5 == 0u && object->fA4 == 0u) {
        func_08ACB788(game, object, arg);   // a1 = the entry a1 (s1), set in the bnez delay slot
        result = 1u;
        const Ptr<Object_08ACB788> handle = self->f0;
        const Ptr<Object_08ACBC78_vtable> vtable = handle->f0;
        const u32 slot = vtable->f1C;
        call_pointer(game, slot, {handle});
        self->f0->fA5 = 1u;
    }
    func_08B34B24(game, state);
    return result;
}

GT_FUNCTION(0x08ACBF70u, func_08ACBF70, Word, (Game &game, Ptr<Object_08ACB910> self)) {
    Frame frame(game, 0x60u);
    u32 result = 0u;
    if (func_08B319A4(game) != 0u || func_08B327AC(game, 0x08D69170u, 1u) != 0u) {
        if (func_08ACB910(game, self, frame.at(0)) != 0u) {
            put(game, frame.at(0x30), 3u);
            result = func_08ACBC78(game, self, frame.at(0));
        }
    }
    return result;
}

} // namespace gt::game
