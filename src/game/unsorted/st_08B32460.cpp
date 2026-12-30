// Structured rewrites of functions from 08B32460 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C93.hpp"
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CD9.hpp"
#include "gt/globals/08CDA.hpp"
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/08C4.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/files.hpp"
#include "gt/platform/network.hpp"
#include "gt/platform/threads.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B32460 {

using namespace gt::game::structured;

} // namespace st_08B32460
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B32460;

// Resets the subsystem at self: clears self+4, ends the session at 0x08CE0C84 when it is active, queries
// platform::net_adhocctl_get_state(&flag) and ends the stream when the status and the flag are both non-zero, then tears down
// self+0x18 with 0x08B323E4 and calls platform::net_adhoc_term.
GT_FUNCTION(0x08B32460u, terminate_adhoc, Void, (Game &game, Ptr<Object_08B31950> self)) {
    GT_FRAME(0x20u);
    self->f4 = 0u;
    const u32 handle = g_adhoc_handle;
    if (static_cast<s32>(handle) >= 0) platform::net_adhocctl_del_handler(game, handle);
    const s32 status = platform::net_adhocctl_get_state(game, frame.at(0u));
    const u32 flag = word(game, frame.at(0u));
    if (status >= 0 && flag != 0u) platform::net_adhocctl_disconnect(game);
    terminate_adhocctl(game, address_of(self->adhoc_stack));
    platform::net_adhoc_term(game);
}

// Constructor for the object at self: installs the vtable 0x08CDA730, clears self+4 and self+8, allocates
// 0x2C00 bytes with 0x08B318E4 into self+0x18, and clears the nine bytes at self+0xC..self+0x14.
GT_FUNCTION(0x08B328E8u, Class_08CDA730_construct_2, Word, (Game &game, Ptr<Object_08B31950> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CDA730;
    self->f4 = 0u;
    self->f8 = 0u;
    const u32 answer = allocate_memory_block_2(game, 0x2C00u);
    self->adhoc_stack.f0 = answer;
    for (u32 offset = 0u; offset < 9u; ++offset) put8(game, self + 0xCu + offset, 0u);
    return answer;
}

// Constructs the object at self by calling 0x08B22C74(self, second, 0x08C93B34), then installs the vtable
// 0x08CDA820 at self+0 (v0 = that vtable).
GT_FUNCTION(0x08B32AD0u, Class_08CDA820_construct_2, Word, (Game &game, Ptr<Object_08B32A98> self, u32 second)) {
    GT_FRAME(0x10u);
    Class_08CD95C0_construct_3(game, pointer_cast<Object_08B22C04>(self), second, text_08C93B34);
    self->method_table = methods_08CDA820;
    return methods_08CDA820;
}

// Calls 0x08B34DA8(self), then clears self+0x14, self+8, the byte at self+0xC and self+0x10.
GT_FUNCTION(0x08B331E4u, reset_state_2, Void, (Game &game, Ptr<Object_08B331E4> self)) {
    GT_FRAME(0x10u);
    func_08B34DA8(game, address_of(self->f0));
    self->f14 = 0u;
    self->f8 = 0u;
    self->fC = 0u;
    self->f10 = 0u;
}

// If the counter at 0x08D69274 is positive, writes it into a stack slot, runs platform::devctl(0x08CB54FC,
// 0x02415822, &slot, 4, 0, 0), releases the counter through platform::delete_callback and clears it.
GT_FUNCTION(0x08B340D0u, unregister_memory_stick_callback, Void, (Game &game)) {
    constexpr u32 kCounter = &g_memory_stick_callback_handle;
    GT_FRAME(0x20u);
    const s32 count = static_cast<s32>(word(game, kCounter));
    if (count <= 0) return;
    put(game, frame.at(0u), static_cast<u32>(count));
    platform::devctl(game, text_08CB54FC, 0x02415822u, frame.at(0u), 4, 0u, 0);
    platform::delete_callback(game, word(game, kCounter));
    put(game, kCounter, 0u);
}

// Destructor: installs the vtable 0x08CDA928 at self+0, destroys the members at self+0x1C and self+0x14 with
// 0x08C50CCC, stores 0x08CDA8F8 at self+0xC, releases the shared object at self+0x10 (virtual slot 4 when
// its count reaches zero), then installs the base vtable 0x08CD9428 at self+0 (v0 = that vtable).
GT_FUNCTION(0x08B38D70u, Class_08CDA928_destroy, Word, (Game &game, Ptr<Object_08B38C00> self)) {
    GT_FRAME(0x10u);
    self->method_table = pointer_cast<Object_08B38C00_0>(methods_08CDA928);
    Class_08CDA908_destroy(game, address_of(self->f1C));
    Class_08CDA908_destroy(game, address_of(self->f14));
    const Ptr<Object_08C4F1B4> counted = self->buffer;
    self->method = methods_08CDA8F8;
    if (counted != 0u) {
        const u32 references = counted->reference_count - 1u;
        counted->reference_count = references;
        if (references == 0u) call_virtual(game, counted, 4u, {counted});
    }
    self->method_table = pointer_cast<Object_08B38C00_0>(methods_08CD9428);
    return methods_08CD9428;
}

} // namespace gt::game

