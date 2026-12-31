// Functions that share the helpers of this file.
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08CD6.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/types/0885.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/network.hpp"


namespace gt::game {

using namespace structured;

// Returns CarParameter_target(self + 0x50) when the byte at +0x16 is set and the one at +0x17 is clear, else 0.
GT_FUNCTION(0x0885D4CCu, get_target_parameter, Word, (Game &game, Ptr<Object_0885D4CC> self)) {
    if (self->is_enabled == 0u) return 0u;
    if (self->f17 != 0u) return 0u;
    GT_FRAME(0x10u);
    return CarParameter_target(game, address_of(self->target_parameter));
}

// Initializes self: vtable 0x08CC1B78 at +0, the six arguments at +4..+0x18, and zeros at +0x34 and +0x1C..+0x2C.
GT_FUNCTION(0x0888E7BCu, Class_08CC1B78_construct_2, Word, (Game &game, Ptr<Object_0888B1F8> self, Ptr<Object_08865F04_2> first, Ptr<Object_0888E77C_2> second, u32 third, Ptr<Object_0888E77C_4> fourth, Ptr<Object_08865F04_2> fifth, Ptr<Object_08865F04_4> sixth)) {
    self->method_table = pointer_cast<Object_0888D088_table>(methods_08CC1B78);
    self->entry_list = first;
    self->race_manager = second;
    self->fC = third;
    self->f10 = fourth;
    self->f14 = fifth;
    self->callback_target = sixth;
    self->record_table = 0u;
    self->state = 0u;
    self->notify_callback = 0u;
    self->close_callback = 0u;
    self->message_handler = 0u;
    self->hook_callback = 0u;
    return methods_08CC1B78;
}

// Calls the virtual slot 0x74 of the object at source +0xB04 with (object, 1) and writes its float result to *out.
GT_FUNCTION(0x0889968Cu, get_holder_float_for_one, Word, (Game &game, Ptr<float> out, Ptr<Object_0889968C_1> source)) {
    GT_FRAME(0x10u);
    const u32 holder = source->holder;
    const GuestResult result = call_virtual(game, holder, 0x74u, {holder, 1u});
    *out = result.f0;
    return result.v0;
}

// Calls the virtual slot 0x74 of the object at source +0xB04 with (object, 0) and writes its float result to *out.
GT_FUNCTION(0x0889A054u, get_holder_float_for_zero, Word, (Game &game, Ptr<float> out, Ptr<Object_0889A054_1> source)) {
    GT_FRAME(0x10u);
    const u32 holder = source->holder;
    const GuestResult result = call_virtual(game, holder, 0x74u, {holder, 0u});
    *out = result.f0;
    return result.v0;
}

// Fills a stack record from the object's +0x40/+0x44 pair through 089363FC and 08936584 and returns the byte at record +0x24.
GT_FUNCTION(0x089326F4u, get_record_kind_byte, Word, (Game &game, Ptr<Object_089326F4> self)) {
    GT_FRAME(0x40u);
    const GuestResult keyed = call_address(game, 0x089363FCu, {self});
    const u32 second = self->second_key;
    const u32 third = self->third_key;
    load_record_by_key(game, keyed.v0, keyed.a1, second, third, frame.at(0u));
    return u8_at(game, frame.at(0x24u));
}

// Writes to out[2] the two floats at self +0x13D0 divided by 19.6.
GT_FUNCTION(0x0895EDA0u, divide_value_pair, Void, (Game &game, Ptr<CarRecord> self, Ptr<float> out)) {
    const float divisor = float_of(0x419CCCCDu);
    for (u32 index = 0u; index < 2u; ++index) out[index] = self->axle_track[index] / divisor;
}

// Feeds the 64-bit answer of 08B77BF4 (for the word at holder +4, holder being object +0x14) to 08B71EC8; v0 is what that leaves.
GT_FUNCTION(0x08A697F0u, hSymbol_to_float, Word, (Game &game, Ptr<hSymbol> object)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08A695FC_field> holder = object->symbol_value;
    const u64 answer = func_08B77BF4(game, pointer_cast<u8>(holder->string));
    return call_address(game, 0x08B71EC8u, {static_cast<u32>(answer), static_cast<u32>(answer >> 32)}).v0;
}

// Runs 08AB9BF4(self), then stores value at +0x18 and the vtable 0x08CD67A0.
GT_FUNCTION(0x08AC858Cu, Class_08CD67A0_construct_4, Word, (Game &game, Ptr<Object_08AC84E4> self, u32 value)) {
    {
        GT_FRAME(0x10u);
        Class_08CD5F48_construct_2(game, pointer_cast<Object_08AB94E4>(self));
    }
    self->f18 = value;
    self->method_table = methods_08CD67A0;
    return methods_08CD67A0;
}

// Runs 08C7ADF0 under a 0x10 frame, then clears the byte 0x08D6916C.
GT_FUNCTION(0x08B322A0u, terminate_network, Void, (Game &game)) {
    {
        GT_FRAME(0x10u);
        platform::net_term(game);
    }
    g_network_initialized = 0u;
}

// Polls 08B2DE00 until it returns zero, waiting with 08B2E2B8(100000) between polls.
GT_FUNCTION(0x08B33AF4u, wait_until_not_busy, Void, (Game &game)) {
    GT_FRAME(0x10u);
    while (func_08B2DE00(game) != 0u) {
        sleep_microseconds(game, 100000u);
    }
}

} // namespace gt::game
