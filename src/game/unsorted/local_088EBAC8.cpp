// Functions that share the helpers of this file.
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08CD5.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/08C2.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 own_call(Game &game, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_address(game, target, arguments, {});
    return (result.v0);
}

// 0x08C24358 and its siblings: allocates a 0x24-byte record, constructs it at a1, fills the vtable and the
// four words read from a2/a3, then 0x08A5D414(local, record), 0x08A7C5C8(a0, local) and releases the local.
void construct_record(Game &game, u32 out, u32 argument_value, u32 left, u32 right, u32 vtable) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 local = frame.at(4u);
    const u32 right_first = word(game, right);
    const u32 left_first = word(game, left);
    const u32 right_second = word(game, right + 4u);
    const u32 left_second = word(game, left + 4u);
    const u32 memory = own_call(game, 0x08A5BC20u, {0x24u, 4u});
    own_call(game, 0x08A80214u, {memory, argument_value});
    put(game, memory, vtable);
    put(game, memory + 0x18u, left_second);
    put(game, memory + 0x14u, left_first);
    put(game, memory + 0x20u, right_second);
    put(game, memory + 0x1Cu, right_first);
    local_0 = memory;
    own_call(game, 0x08A5D414u, {local, address_of(local_0)});
    own_call(game, 0x08A7C5C8u, {out, local});
    own_call(game, 0x08A5B9ECu, {local});
}

} // namespace

// 0x088EBAC8: 0x08B08754(device, 0x088EE14C), the device's virtual slot 0xD4, and when the flag at +0x521
// is set the owner's slot 0x10, three device resets, slot 0xF8, the four reset words, then a tail call to
// the device's slot 0xD8.
GT_FUNCTION(0x088EBAC8u, shut_down_member, Word, (Game &game, Ptr<Object_088EBAC8> self)) {
    Ptr<Object_088EBAC8_argument_value> argument_value = 0u;
    {
        GT_FRAME(0x10u);
        own_call(game, 0x08B08754u, {self->f538, 0x088EE14Cu});
        own_call(game, self->f538->f0->fD4, {self->f538});
        if (self->f521 != 0u) {
            own_call(game, self->method_table->f10, {self});
            own_call(game, 0x08B08544u, {self->f538, 0u, 0u});
            own_call(game, 0x08B0859Cu, {self->f538, 0u, 0u});
            own_call(game, 0x08B085F4u, {self->f538, 0u, 0u});
            own_call(game, self->f538->f0->fF8, {self->f538, 0u, 0u});
            self->f580 = 0xFFFFFFFFu;
            self->f578 = 0xFFFFFFFFu;
            self->f57C = 0xFFFFFFFFu;
            self->f588 = 0u;
        }
        argument_value = self->f538;
    }
    return call_slot(game, argument_value, 0xD8u, {argument_value}).v0;
}

// 0x08C2B76C: uninitialised copy of 0xC-byte elements into a2: 0x08A6972C(dest, src), the word at +4, then
// 0x08A76ABC(dest+8, src+8); v0 is the final destination.
GT_FUNCTION(0x08C2B76Cu, copy_construct_elements_2, Word, (Game &game, u32 source, u32 last, Ptr<Object_08C2B76C_2> dest)) {
    GT_FRAME(0x20u);
    while (source != last) {
        if (dest != 0u) {
            own_call(game, 0x08A6972Cu, {dest, source});
            const u32 tail = word(game, source + 4u);
            dest->tail = tail;
            own_call(game, 0x08A76ABCu, {dest + 8u, source + 8u});
        }
        source += 0x0Cu;
        ++dest;
    }
    return dest;
}

GT_FUNCTION(0x08C2DA9Cu, construct_method_record, Void, (Game &game, Ptr<Object_08808D54> out, u32 argument_value, u32 left, u32 right)) {
    construct_record(game, out, argument_value, left, right, methods_08CD46E8);
}

GT_FUNCTION(0x08C37934u, construct_record_object, Void, (Game &game, Ptr<Object_08808D54> out, u32 argument_value, u32 left, u32 right)) {
    construct_record(game, out, argument_value, left, right, methods_08CD5720);
}

} // namespace gt::game
