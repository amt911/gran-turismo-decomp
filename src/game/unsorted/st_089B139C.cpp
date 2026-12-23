// Structured rewrites of functions from 089B139C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089B139C {

using namespace gt::game::structured;

namespace {

// Takes the vector {begin, end, capacity} at `vector` (leaving it empty), runs 0x08BF8B48 on its elements and frees its block.
// The three words are kept at `copy` on the stack across the call; `scratch` is the stack byte 0x08BF8B48 is given.
static void empty_vector_569(Runtime &rt, AllegrexContext &ctx, u32 vector, u32 copy, u32 scratch) {
    const u32 begin = word(rt, vector), end = word(rt, vector + 4u), capacity = word(rt, vector + 8u);
    put(rt, vector, 0u);
    put(rt, vector + 4u, 0u);
    put(rt, vector + 8u, 0u);
    put(rt, copy, begin);
    put(rt, copy + 8u, capacity);
    put(rt, copy + 4u, end);
    give(ctx, begin);
    call(rt, ctx, 0x08BF8B48u, {begin, end, scratch, capacity});
    const u32 block = word(rt, copy);
    const s32 size = signed_of(word(rt, copy + 8u) - block);
    give(ctx, block);
    if (block != 0u) call(rt, ctx, 0x08A5BC54u, {block, static_cast<u32>(size >> 2) * 4u, 4u});
}

} // namespace

// Teardown of `self`: tells the object at +0xBC (virtual +0x164), then empties and frees the vectors at +0x18, +0x24 and +0x30.
void func_089B139C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const u32 object = word(rt, self + 0xBCu);
    give(ctx, object);
    if (object != 0u) call_virtual(rt, ctx, object, 0x164u, {object, self});
    empty_vector_569(rt, ctx, self + 0x18u, frame.at(0x1Cu), frame.at(2u));
    empty_vector_569(rt, ctx, self + 0x24u, frame.at(0x10u), frame.at(1u));
    empty_vector_569(rt, ctx, self + 0x30u, frame.at(4u), frame.at(0u));
}

// Resets `self`: runs 0x089B17AC on it, then six member resets, each with a zero argument (the last one as a tail call).
void func_089B17B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x089B17ACu, {self});
        call(rt, ctx, 0x089B0044u, {self, 0u});
        call(rt, ctx, 0x089AB008u, {self, 0u});
        call(rt, ctx, 0x089B05F8u, {self, 0u});
        call(rt, ctx, 0x089B08E4u, {self, 0u});
        call(rt, ctx, 0x089AFF3Cu, {self, 0u});
    }
    tail_call(ctx, 0x089B0284u, {self, 0u});
}

// Refreshes the float at object+0x234 from the handle at +0x22C (0 without one; +0x230 picks the getter), then passes it on
// with 1.0 to 0x08968F20 and, as two rows, to 0x089E0550; finishes with 0x089E0620(object, a1).
void func_089B48E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 option = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 handle = word(rt, object + 0x22Cu);
    if (handle == 0u) {
        put(rt, object + 0x234u, 0u);
    } else {
        const u32 flag = u8_at(rt, object + 0x230u);
        give(ctx, flag);
        const float fetched = call_float(rt, ctx, flag != 0u ? 0x08A38BE0u : 0x08A38C1Cu, {handle});
        put_float(rt, object + 0x234u, fetched);
    }
    put_float(rt, frame.at(0u), float_at(rt, object + 0x234u));
    put_float(rt, frame.at(4u), 1.0f);
    call(rt, ctx, 0x08968F20u, {object, frame.at(0u)});
    const float value = float_at(rt, object + 0x234u);
    put_float(rt, frame.at(0x10u), value);
    put_float(rt, frame.at(8u), value);
    put_float(rt, frame.at(0x14u), 1.0f);
    put(rt, frame.at(0xCu), 0u);
    call(rt, ctx, 0x089E0550u, {object, 1u, frame.at(8u)});
    call(rt, ctx, 0x089E0550u, {object, 2u, frame.at(0x10u)});
    call(rt, ctx, 0x089E0620u, {object, option});
}

// Sets the smart pointer at self+0x22C from `record` (a1): builds a temporary one (from 0x08CF6ED8 when the record's first
// word is 0), stores it in the member and destroys the temporary.
void func_089B49AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 temporary = frame.at(0u);
    const u32 member = self + 0x22Cu;
    const u32 first_word = word(rt, record);
    give(ctx, first_word);
    if (first_word == 0u) call(rt, ctx, 0x08A39198u, {temporary, 0x08CF6ED8u});
    else call(rt, ctx, 0x08A391F0u, {temporary, record});
    if (member != temporary) call(rt, ctx, guest::holder_reset, {member, word(rt, temporary)});
    call(rt, ctx, guest::holder_destroy, {temporary});
}

// Forwards to the virtual function at slot +0x19C of the object.
void func_089B5088(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 vtable = word(rt, object);
    give(ctx, vtable);
    tail_call(ctx, word(rt, vtable + 0x19Cu), {object});
}

// Walks the object chain of `self` (+0x124, then +0xF4, then 0x08968A38), numbering the objects without flag 0x1000 at +0xE0.
// Returns the first number that reaches `limit` (a1), or -1 when the chain ends first.
void func_089B5BD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const s32 limit = signed_of(argument(ctx, 1));
    GuestFrame frame(ctx, 0x10u);
    const u32 head = word(rt, self + 0x124u);
    if (head != 0u) {
        u32 object = word(rt, head + 0xF4u);
        s32 index = 0;
        while (object != 0u) {
            const u32 flag = word(rt, object + 0xE0u) & 0x1000u;
            if (flag == 0u) {
                if (index >= limit) {
                    give(ctx, static_cast<u32>(index));
                    return;
                }
                ++index;
            }
            give(ctx, flag);
            object = call(rt, ctx, 0x08968A38u, {object});
        }
    }
    give(ctx, 0xFFFFFFFFu);
}

// The position of `target` (a1) among the objects of `self`'s chain without flag 0x1000 at +0xE0 (the walk of 0x089B5BD8).
// If it is not found, the position of the last counted one; -1 when the chain is empty.
void func_089B5CD4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    s32 index = -1;
    const u32 head = word(rt, self + 0x124u);
    if (head != 0u) {
        u32 object = word(rt, head + 0xF4u);
        while (object != 0u) {
            const u32 flag = word(rt, object + 0xE0u) & 0x1000u;
            if (flag == 0u) {
                ++index;
                if (object == target) break;
            }
            give(ctx, flag);
            object = call(rt, ctx, 0x08968A38u, {object});
        }
    }
    give(ctx, static_cast<u32>(index));
}

// Asks 0x089B5D48(a1, a2) for a value and hands it, by address, to 0x08969188(object, ...); 0x08CF6ED8 stands in when it is 0.
// Returns the object (a0).
void func_089B5DB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 found = call(rt, ctx, 0x089B5D48u, {argument(ctx, 1), argument(ctx, 2)});
    if (found != 0u) {
        put(rt, frame.at(0u), found);
        call(rt, ctx, 0x08969188u, {object, frame.at(0u)});
    } else {
        call(rt, ctx, 0x08969188u, {object, 0x08CF6ED8u});
    }
    give(ctx, object);
}

// Destructor: sets the vtables at +0 and +0x38, destroys the smart pointers at +0x134, +0x130 and +0x12C, then the base
// destructor 0x089A29E4.
void func_089B7124(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CCAC10u);
        put(rt, self + 0x38u, 0x08CCAE6Cu);
        give(ctx, 0x08CCAE6Cu);
        call(rt, ctx, guest::holder_destroy, {self + 0x134u});
        call(rt, ctx, guest::holder_destroy, {self + 0x130u});
        call(rt, ctx, guest::holder_destroy, {self + 0x12Cu});
    }
    tail_call(ctx, 0x089A29E4u, {self});
}

// Moves `node` (a1) into the place of `holder` (a2) in the list of `self` (first +0xC, last +0x10; links +0x50/+0x54) under
// the lock 0x08CF4C2C, releases the holder, hands the node a temporary string and notifies the manager at self+4.
void func_089B8F38(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 node = argument(ctx, 1);
    const u32 holder = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, guest::object_retain, {node, node});
    const u32 attached = word(rt, node + 0x48u);
    if (attached != 0u) call(rt, ctx, 0x089B8BACu, {attached, node});
    const u32 manager = word(rt, self + 4u);
    call_virtual(rt, ctx, manager, 0x18Cu, {manager, holder});
    call(rt, ctx, 0x08B344ECu, {0x08CF4C2Cu});

    const u32 next = word(rt, holder + 0x50u);
    const u32 previous = word(rt, holder + 0x54u);
    if (next != 0u) put(rt, next + 0x54u, node);
    else put(rt, self + 0xCu, node);
    if (previous != 0u) put(rt, previous + 0x50u, node);
    else put(rt, self + 0x10u, node);
    const u32 new_previous = word(rt, holder + 0x54u);
    const u32 new_next = word(rt, holder + 0x50u);
    put(rt, node + 0x54u, new_previous);
    put(rt, node + 0x50u, new_next);
    give(ctx, new_next);
    call(rt, ctx, 0x089BA6CCu, {node, self});
    put(rt, holder + 0x50u, 0u);
    put(rt, holder + 0x54u, 0u);
    call(rt, ctx, 0x089BA6CCu, {holder, 0u});
    call(rt, ctx, 0x08B34584u, {0x08CF4C2Cu});

    const u32 registry = word(rt, self + 4u);
    const u32 described = call(rt, ctx, 0x08A7BCC0u, {holder});
    call(rt, ctx, 0x08A7DE18u, {registry, described});
    call(rt, ctx, guest::object_release, {holder});

    const u32 vtable = word(rt, node);
    const u32 receive = word(rt, vtable + 0x108u);
    give(ctx, vtable);
    const u32 source = call(rt, ctx, 0x08A7BDB0u, {node});
    const u32 text = frame.at(4u);
    call(rt, ctx, 0x08B85EB8u, {text, source, frame.at(1u)});
    call(rt, ctx, receive, {node, text});

    // Release of the string: its header of 0xC bytes precedes the characters, the count is at header+8.
    const u32 characters = word(rt, text);
    const u32 header = characters - 0xCu;
    if (header != 0x08D74FD0u) {
        const s32 uses = signed_of(call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu}));
        if (uses <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    const u32 observer = word(rt, self + 4u);
    call_virtual(rt, ctx, observer, 0x188u, {observer, node});
}

// Constructor: the base 0x089BB804, the vtables at +0 and +0x38, then 0x089B883C(self + 0x64, self).
void func_089B92E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x089BB804u, {self});
        put(rt, self, 0x08CCA7C8u);
        put(rt, self + 0x38u, 0x08CCA978u);
    }
    give(ctx, 0x08CCA978u);
    tail_call(ctx, 0x089B883Cu, {self + 0x64u, self});
}

// Constructor (same code as 0x089B92E8): the base 0x089BB804, the vtables at +0 and +0x38, then 0x089B883C(self + 0x64, self).
void func_089B932C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x089BB804u, {self});
        put(rt, self, 0x08CCA7C8u);
        put(rt, self + 0x38u, 0x08CCA978u);
    }
    give(ctx, 0x08CCA978u);
    tail_call(ctx, 0x089B883Cu, {self + 0x64u, self});
}

} // namespace st_089B139C
} // namespace gt::game

GT_DECOMP(0x089B139Cu, gt::game::st_089B139C::func_089B139C, gt::ReturnKind::Word);
GT_DECOMP(0x089B17B8u, gt::game::st_089B139C::func_089B17B8, gt::ReturnKind::Word);
GT_DECOMP(0x089B48E0u, gt::game::st_089B139C::func_089B48E0, gt::ReturnKind::Word);
GT_DECOMP(0x089B49ACu, gt::game::st_089B139C::func_089B49AC, gt::ReturnKind::Word);
GT_DECOMP(0x089B5088u, gt::game::st_089B139C::func_089B5088, gt::ReturnKind::Word);
GT_DECOMP(0x089B5BD8u, gt::game::st_089B139C::func_089B5BD8, gt::ReturnKind::Word);
GT_DECOMP(0x089B5CD4u, gt::game::st_089B139C::func_089B5CD4, gt::ReturnKind::Word);
GT_DECOMP(0x089B5DB4u, gt::game::st_089B139C::func_089B5DB4, gt::ReturnKind::Word);
GT_DECOMP(0x089B7124u, gt::game::st_089B139C::func_089B7124, gt::ReturnKind::Word);
GT_DECOMP(0x089B8F38u, gt::game::st_089B139C::func_089B8F38, gt::ReturnKind::Word);
GT_DECOMP(0x089B92E8u, gt::game::st_089B139C::func_089B92E8, gt::ReturnKind::Word);
GT_DECOMP(0x089B932Cu, gt::game::st_089B139C::func_089B932C, gt::ReturnKind::Word);
