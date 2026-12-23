// Structured rewrites of functions from 08A74CF4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A74CF4 {

using namespace gt::game::structured;

// Looks up the object 0x08A62AB8 returns (asserted non-null), builds the smart-pointer output at `out` from
// 0x08A64008(&temp, object, self + 0x14, a, b, c), then releases the temporaries. Arguments: self, out, a, b, c.
void func_08A74CF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 a = argument(ctx, 2);
    const u32 b = argument(ctx, 3);
    const u32 c = argument(ctx, 4);
    GuestFrame frame(ctx, 0x30u);
    const Saved saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu},
                                        {20u, 0x20u}, {21u, 0x24u}, {22u, 0x28u}, {31u, 0x2Cu}});
    call(rt, ctx, 0x08A62AB8u, {frame.at(4u)});
    const u32 object = word(rt, frame.at(4u));
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB0C8Cu});
    call(rt, ctx, 0x08A64008u, {frame.at(0u), object, self + 0x14u, a, b, c});
    if (out != frame.at(0u)) call(rt, ctx, guest::holder_reset, {out, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
}

// Queries the object's virtual +0x78 method: nonzero returns the global at 0x08CDF7CC, otherwise the virtual +0x90
// decides between the globals at 0x08CDF804 (zero) and 0x08CDF7C8 (nonzero). Argument: object.
void func_08A76D00(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 first = call_virtual(rt, ctx, object, 0x78u, {object});
    if (first != 0u) {
        give(ctx, word(rt, 0x08CDF7CCu));
        return;
    }
    const u32 second = call_virtual(rt, ctx, object, 0x90u, {object});
    give(ctx, word(rt, second == 0u ? 0x08CDF804u : 0x08CDF7C8u));
}

// Looks up the object 0x08A774B0(self, &slot, key) finds and, when non-null, calls its virtual +0xCC(a, c, d); then
// releases the slot. Arguments: self, a, key, c, d.
void func_08A77C54(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 a = argument(ctx, 1);
    const u32 key = argument(ctx, 2);
    const u32 c = argument(ctx, 3);
    const u32 d = argument(ctx, 4);
    GuestFrame frame(ctx, 0x30u);
    const Saved saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu},
                                        {20u, 0x20u}, {31u, 0x24u}});
    call(rt, ctx, 0x08A76AA0u, {frame.at(0u)});
    call(rt, ctx, 0x08A774B0u, {self, frame.at(0u), key});
    const u32 object = word(rt, frame.at(0u));
    if (object != 0u) call_virtual(rt, ctx, object, 0xCCu, {object, a, c, d});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Installs the vtable 0x08CD3C58, notifies 0x08C25BFC and frees the object at +0x10 if set, then tail-calls
// 0x08A5BB5C(self). Argument: self.
void func_08A7810C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        const u32 object = word(rt, self + 0x10u);
        put(rt, self, 0x08CD3C58u);
        if (object != 0u) {
            call(rt, ctx, 0x08C25BFCu, {object, word(rt, object + 0x8u)});
            call(rt, ctx, 0x08A5BC54u, {object, 0x240u, 4u});
        }
    }
    tail_call(ctx, 0x08A5BB5Cu, {self});
}

// Creates an integer object from the word at +4 of the owner held at *owner_slot (asserted non-null), stores it into
// `out` unless out is the temp slot, and destroys the temp. Arguments: out, owner_slot.
void func_08A78B20(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 owner = word(rt, argument(ctx, 1));
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08CB0E38u});
    call(rt, ctx, guest::new_integer_object, {frame.at(0u), word(rt, owner + 4u)});
    if (out != frame.at(0u)) call(rt, ctx, guest::holder_reset, {out, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// As 0x08A78B20, with the word at +8 of the owner held at *owner_slot passed to 0x08A85B1C. Arguments: out, owner_slot.
void func_08A78B84(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 owner = word(rt, argument(ctx, 1));
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08CB0E38u});
    call(rt, ctx, guest::new_integer_object, {frame.at(0u), word(rt, owner + 8u)});
    if (out != frame.at(0u)) call(rt, ctx, guest::holder_reset, {out, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Wraps the object at *object_slot (asserted non-null) through 0x08A77444(&temp, object) into `destination` unless
// destination is the temp slot, then destroys the temp. Arguments: destination, object_slot.
void func_08A78D20(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 object = word(rt, argument(ctx, 1));
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB0E38u});
    call(rt, ctx, 0x08A77444u, {frame.at(0u), object});
    if (destination != frame.at(0u)) call(rt, ctx, guest::holder_reset, {destination, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Calls the virtual +0x40 of the helper at *helper_slot (asserted non-null), passes the answer with its v1 to
// 0x08A83160(&temp, other, answer, v1), stores the temp into `self` unless it is the temp, then destroys it.
// Arguments: self, helper_slot.
void func_08A78F54(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 helper = word(rt, argument(ctx, 1));
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    if (helper == 0u) call(rt, ctx, guest::null_object_check, {0x08CB0E38u});
    const u32 table = word(rt, helper);
    const u32 answer = call_pointer(rt, ctx, word(rt, table + 0x40u), {helper});
    call(rt, ctx, 0x08A83160u, {frame.at(0u), argument(ctx, 1), answer, table});
    if (self != frame.at(0u)) call(rt, ctx, guest::holder_reset, {self, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Calls 0x08A5CFB8(self, arg1), installs the vtable 0x08CD2758, copies arg2 into self+0x18 via 0x08A76ABC, then
// tail-calls 0x08A5D424(self + 0x1C, arg3). Arguments: self, arg1, arg2, arg3.
void func_08A7B08C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arg1 = argument(ctx, 1);
    const u32 arg2 = argument(ctx, 2);
    const u32 arg3 = argument(ctx, 3);
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
        call(rt, ctx, 0x08A5CFB8u, {self, arg1});
        put(rt, self, 0x08CD2758u);
        call(rt, ctx, 0x08A76ABCu, {self + 0x18u, arg2});
    }
    tail_call(ctx, 0x08A5D424u, {self + 0x1Cu, arg3});
}

} // namespace st_08A74CF4
} // namespace gt::game

GT_DECOMP(0x08A74CF4u, gt::game::st_08A74CF4::func_08A74CF4, gt::ReturnKind::Void);
GT_DECOMP(0x08A76D00u, gt::game::st_08A74CF4::func_08A76D00, gt::ReturnKind::Word);
GT_DECOMP(0x08A77C54u, gt::game::st_08A74CF4::func_08A77C54, gt::ReturnKind::Void);
GT_DECOMP(0x08A7810Cu, gt::game::st_08A74CF4::func_08A7810C, gt::ReturnKind::Word);
GT_DECOMP(0x08A78B20u, gt::game::st_08A74CF4::func_08A78B20, gt::ReturnKind::Word);
GT_DECOMP(0x08A78B84u, gt::game::st_08A74CF4::func_08A78B84, gt::ReturnKind::Word);
GT_DECOMP(0x08A78D20u, gt::game::st_08A74CF4::func_08A78D20, gt::ReturnKind::Word);
GT_DECOMP(0x08A78F54u, gt::game::st_08A74CF4::func_08A78F54, gt::ReturnKind::Word);
GT_DECOMP(0x08A7B08Cu, gt::game::st_08A74CF4::func_08A7B08C, gt::ReturnKind::Word);
