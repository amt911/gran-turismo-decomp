// Structured rewrites of functions from 08C21C38 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C21C38 {

using namespace gt::game::structured;

namespace {

// A pointer to member function as the records keep it: the word at `record` is the function (or its vtable offset), the word
// after it is twice the `this` adjustment, odd for a virtual one.
struct Method_443 {
    u32 object;
    u32 function;
};
static Method_443 bound_method_443(Runtime &rt, u32 record, u32 object) {
    const u32 adjustment = word(rt, record + 4u);
    u32 function = word(rt, record);
    const u32 target = object + static_cast<u32>(signed_of(adjustment) >> 1);
    if ((adjustment & 1u) != 0u) function = word(rt, word(rt, target) + function);
    return {target, function};
}
// The call of the getter held at self+0x14 on `object`; a virtual one leaves the address of its vtable entry in v0.
static u32 call_getter_443(Runtime &rt, AllegrexContext &ctx, u32 self, u32 object) {
    const u32 adjustment = word(rt, self + 0x18u);
    const u32 pointer = word(rt, self + 0x14u);
    const u32 target = object + static_cast<u32>(signed_of(adjustment) >> 1);
    u32 function = pointer;
    if ((adjustment & 1u) != 0u) {
        const u32 entry = word(rt, target) + pointer;
        give(ctx, entry);
        function = word(rt, entry);
    }
    return call(rt, ctx, function, {target, adjustment, pointer, function});
}

} // namespace

// Asks 0x08A6158C about the object (second argument) and hands the answer to 0x08A61E3C together with the object.
void func_08C21C38(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    u32 value;
    {
        GuestFrame frame(ctx, 0x10u);
        value = call(rt, ctx, 0x08A6158Cu, {object});
    }
    tail_call(ctx, 0x08A61E3Cu, {object, value});
}

// Builds a temporary string through 0x08A7C3A4 from what 0x08A6158C says about the object (second argument), passes it to
// 0x08A62C54 for the object and destroys it.
void func_08C23038(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 value = call(rt, ctx, 0x08A6158Cu, {object});
    call(rt, ctx, 0x08A7C3A4u, {frame.at(0u), value});
    call(rt, ctx, 0x08A62C54u, {object, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// std::string::find_first_not_of(this, set, position, count): the first index from position on whose character is not among
// the count bytes at set, or -1.
void func_08C24530(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 set = argument(ctx, 1);
    u32 index = argument(ctx, 2);
    const u32 count = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    u32 characters = word(rt, self);
    if (index < word(rt, characters - 0xCu)) {
        do {
            give(ctx, index + characters);
            const s32 character = s8_at(rt, index + characters);
            if (call(rt, ctx, 0x08B79998u, {set, static_cast<u32>(character), count}) == 0u) {
                give(ctx, index);
                return;
            }
            characters = word(rt, self);
            ++index;
        } while (index < word(rt, characters - 0xCu));
    }
    give(ctx, 0xFFFFFFFFu);
}

// Stores at out (first argument) what 0x08C19348 answers for (a1, a2 as a signed byte, a3).
void func_08C24838(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 byte = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 2))));
    put(rt, out, call(rt, ctx, 0x08C19348u, {argument(ctx, 1), byte, argument(ctx, 3)}));
}

// vector<char>::insert(vector, position, pointer to the byte): vector is {begin, end, capacity end}. With room the tail
// moves up by one in place; without it the buffer is doubled, copied around the new byte and the old one freed.
void func_08C24AEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    u32 end = word(rt, vector + 4u);
    if (end != word(rt, vector + 8u)) {
        u32 old_end = 0u;
        if (end != 0u) {
            put8(rt, end, u8_at(rt, end - 1u));
            end = word(rt, vector + 4u);
            old_end = end;
        }
        put(rt, vector + 4u, end + 1u);
        const u32 count = old_end - 1u - position;
        const u32 byte = u8_at(rt, source);
        call(rt, ctx, guest::memmove, {old_end - count, position, count});
        put8(rt, position, byte);
        return;
    }
    const u32 size = end - word(rt, vector);
    if (size == 0xFFFFFFFFu) call(rt, ctx, 0x08B5ADDCu, {0x08CB09FCu});
    u32 bytes = 1u;
    if (size != 0u) {
        bytes = size << 1;
        if (bytes < size) bytes = 0xFFFFFFFFu;
    }
    const u32 buffer = call(rt, ctx, 0x08A5BC20u, {bytes, 4u});
    const u32 gap = call(rt, ctx, 0x08C24A38u, {word(rt, vector), position, buffer, frame.at(2u)});
    if (gap != 0u) put8(rt, gap, u8_at(rt, source));
    const u32 new_end = call(rt, ctx, 0x08C24A38u, {position, word(rt, vector + 4u), gap + 1u, frame.at(1u)});
    call(rt, ctx, 0x08C24A18u, {word(rt, vector), word(rt, vector + 4u), frame.at(0u)});
    const u32 old_buffer = word(rt, vector);
    const u32 old_capacity_end = word(rt, vector + 8u);
    if (old_buffer != 0u) call(rt, ctx, 0x08A5BC54u, {old_buffer, old_capacity_end - old_buffer, 4u});
    give(ctx, buffer + bytes);
    put(rt, vector + 8u, buffer + bytes);
    put(rt, vector + 4u, new_end);
    put(rt, vector, buffer);
}

// Makes two temporary strings from the two words at t0, runs the getter of self (a0) on the object at *a2 and then the
// method at self+0x1C on its answer with both strings.
void func_08C26328(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 2);
    const u32 names = argument(ctx, 4);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08A76ABCu, {frame.at(4u), names});
    call(rt, ctx, 0x08A76ABCu, {frame.at(0u), names + 4u});
    const u32 value = call_getter_443(rt, ctx, self, word(rt, source));
    const Method_443 method = bound_method_443(rt, self + 0x1Cu, value);
    call_pointer(rt, ctx, method.function, {method.object, frame.at(4u), frame.at(0u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
}

// Converts the two words at t0 (the second into a temporary string), runs the getter of self (a0) on the object at *a2 and
// then the method at self+0x1C on its answer with both.
void func_08C26414(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 2);
    const u32 names = argument(ctx, 4);
    GuestFrame frame(ctx, 0x30u);
    const u32 converted = call(rt, ctx, 0x08AA2920u, {names});
    call(rt, ctx, 0x08A76ABCu, {frame.at(0u), names + 4u});
    const u32 value = call_getter_443(rt, ctx, self, word(rt, source));
    const Method_443 method = bound_method_443(rt, self + 0x1Cu, value);
    call_pointer(rt, ctx, method.function, {method.object, converted, frame.at(0u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Runs the getter of self (a0) on the object at *a2, has the method at self+0x1C return a temporary string for it and the
// converted t0, and assigns the string made from that by 0x08BF7C60 to text (a1).
void func_08C26B8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 text = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 converted = call(rt, ctx, 0x08AA2920u, {argument(ctx, 4), text});
    const u32 value = call_getter_443(rt, ctx, self, word(rt, source));
    const Method_443 method = bound_method_443(rt, self + 0x1Cu, value);
    call_pointer(rt, ctx, method.function, {frame.at(0u), method.object, converted});
    call(rt, ctx, 0x08BF7C60u, {frame.at(4u), frame.at(0u)});
    if (text != frame.at(4u)) call(rt, ctx, guest::holder_reset, {text, word(rt, frame.at(4u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Calls 0x08BFEBAC(owner, owner + 4, node + 0x10) for every node in [first, last); 0x08B5F16C gives the next node.
void func_08C27DC8(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    u32 node = argument(ctx, 1);
    const u32 last = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    if (last == node) return;
    do {
        call(rt, ctx, 0x08BFEBACu, {owner, owner + 4u, node + 0x10u});
        node = call(rt, ctx, 0x08B5F16Cu, {node});
    } while (last != node);
}

// Destructor of the object (a0): releases its members at +0xC and +8, then the base part at +4, and ends in 0x08B64654.
void func_08C281AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CD4108u);
        give(ctx, 0x08CD4108u);
        call(rt, ctx, 0x08C00860u, {self + 0xCu, word(rt, self + 0x14u)});
        call(rt, ctx, guest::holder_destroy, {self + 8u});
        give(ctx, 0x08CD1F30u);
        put(rt, self, 0x08CD1F30u);
        call(rt, ctx, guest::holder_destroy, {self + 4u});
    }
    tail_call(ctx, 0x08B64654u, {self});
}

// Runs the getter of self (a0) on the object at *a2, then the method at self+0x1C on its answer with a temporary string made
// from t0, and assigns the string 0x08B8C564 makes of the result to destination (a1).
void func_08C282B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08A80BACu, {frame.at(4u), argument(ctx, 4)});
    const u32 value = call_getter_443(rt, ctx, self, word(rt, source));
    const Method_443 method = bound_method_443(rt, self + 0x1Cu, value);
    const u32 result = call_pointer(rt, ctx, method.function, {method.object, frame.at(4u)});
    call(rt, ctx, 0x08B8C564u, {frame.at(0u), result});
    if (destination != frame.at(0u)) call(rt, ctx, guest::holder_reset, {destination, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
}

// Has 0x08A76AA0 fill a temporary string, lets 0x08A640EC work on it for the object at self+8 and copies it to self+4.
void func_08C283A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08A76AA0u, {frame.at(0u)});
    const u32 object = word(rt, self + 8u);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB14E0u});
    call(rt, ctx, 0x08A640ECu, {object, frame.at(0u)});
    if (self + 4u != frame.at(0u)) call(rt, ctx, guest::holder_reset, {self + 4u, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

} // namespace st_08C21C38
} // namespace gt::game

GT_DECOMP(0x08C21C38u, gt::game::st_08C21C38::func_08C21C38, gt::ReturnKind::Word);
GT_DECOMP(0x08C23038u, gt::game::st_08C21C38::func_08C23038, gt::ReturnKind::Word);
GT_DECOMP(0x08C24530u, gt::game::st_08C21C38::func_08C24530, gt::ReturnKind::Word);
GT_DECOMP(0x08C24838u, gt::game::st_08C21C38::func_08C24838, gt::ReturnKind::Word);
GT_DECOMP(0x08C24AECu, gt::game::st_08C21C38::func_08C24AEC, gt::ReturnKind::Word);
GT_DECOMP(0x08C26328u, gt::game::st_08C21C38::func_08C26328, gt::ReturnKind::Word);
GT_DECOMP(0x08C26414u, gt::game::st_08C21C38::func_08C26414, gt::ReturnKind::Word);
GT_DECOMP(0x08C26B8Cu, gt::game::st_08C21C38::func_08C26B8C, gt::ReturnKind::Word);
GT_DECOMP(0x08C27DC8u, gt::game::st_08C21C38::func_08C27DC8, gt::ReturnKind::Word);
GT_DECOMP(0x08C281ACu, gt::game::st_08C21C38::func_08C281AC, gt::ReturnKind::Word);
GT_DECOMP(0x08C282B0u, gt::game::st_08C21C38::func_08C282B0, gt::ReturnKind::Word);
GT_DECOMP(0x08C283A8u, gt::game::st_08C21C38::func_08C283A8, gt::ReturnKind::Word);
