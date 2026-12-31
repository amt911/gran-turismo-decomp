// Structured rewrites of functions from 08A242EC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CAA.hpp"
#include "gt/globals/08CAB.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/types/08A2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Tail call to 0x08A24038 with a0 = the word at 0x08CF64E8; takes no arguments.
GT_FUNCTION(0x08A242ECu, mEngineSound_fill_class, Word, (Game &game)) {
    return mEngineSound_register_members(game, g_m_engine_sound_class);
}

// Tail call to 0x08A24A2C with self = the word at self+0x14, target = the incoming target.
GT_FUNCTION(0x08A24A4Cu, func_08A24A4C, Void, (Game &game, Ptr<Object_08A24A4C> self, u32 target)) {
    serialize_records_if_flagged(game, self->serialize_object, target);
}

// Tail call to 0x08A24AE4 with self = the word at self+0x14, target = the incoming target.
GT_FUNCTION(0x08A24B04u, func_08A24B04, Void, (Game &game, Ptr<Object_08A24B04> self, u32 target)) {
    serialize_records_if_flagged_2(game, self->serialize_object, target);
}

// Registers the 28 methods of the script module `self` (a0): builds a name string at frame+0 and a 0x38-byte
// descriptor at frame+4, passes them to 0x08A76AB4(self, frame+4), releases the string, then registers each
// (name, handler) pair through 0x08B86FB0(self->vtable, name, handler); returns self.
GT_FUNCTION(0x08A25498u, register_28_script_module_methods, Void, (Game &game, Ptr<u32> self)) {
    Frame frame(game, 0x20u);
    Saved(game.rt, game.ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    Symbol_from_text(game, frame.at(0u), text_08CAAFCC);
    const Ptr<hModule> descriptor = allocate_memory(game, 0x38u, 4u);
    hModule_construct(game, descriptor, frame.at(0u));
    put(game, frame.at(4u), descriptor);
    Holder_copy(game, self, frame.at(4u));
    Symbol_release(game, frame.at(0u));
    struct Method {
        u32 name;
        u32 handler;
    };
    static constexpr Method methods[] = {
        {text_08CAAFDC, 0x08A26940u}, {text_08CAAFF4, 0x08A26744u}, {text_08CAB00C, 0x08A265F8u}, {text_08CAB020, 0x08A25428u},
        {text_08CAB038, 0x08A25A48u}, {text_08CAB050, 0x08A25A9Cu}, {text_08CAB068, 0x08A26548u}, {text_08CAB07C, 0x08A25B54u},
        {text_08CAB098, 0x08A252E8u}, {text_08CAB0AC, 0x08A25B9Cu}, {text_08CAB0C0, 0x08A26498u}, {text_08CAB0D0, 0x08A25C34u},
        {text_08CAB0E8, 0x08A25338u}, {text_08CAB0F8, 0x08A25C7Cu}, {text_08CAB10C, 0x08A25D14u}, {text_08CAB124, 0x08A25DA4u},
        {text_08CAB13C, 0x08A25388u}, {text_08CAB14C, 0x08A263E8u}, {text_08CAB15C, 0x08A26340u}, {text_08CAB16C, 0x08A26290u},
        {text_08CAB17C, 0x08A261E0u}, {text_08CAB194, 0x08A25DECu}, {text_08CAB1B0, 0x08A253D8u}, {text_08CAB1C8, 0x08A26124u},
        {text_08CAB1E4, 0x08A26068u}, {text_08CAB1FC, 0x08A25FACu}, {text_08CAB214, 0x08A25EF0u}, {text_08CAB234, 0x08A25E34u},
    };
    for (const Method &method : methods) {
        const Ptr<Object_08A8220C> table = *self;
        if (table == 0u) gt_core_null_object_check(game);
        register_named_method(game, pointer_cast<Object_08808D54>(table), method.name, method.handler);
    }
}

// Tail call to 0x08A26E3C with a0 = 1, a1 = 0xFFFF; takes no arguments.
GT_FUNCTION(0x08A26E80u, func_08A26E80, Word, (Game &game)) {
    return run_static_init_or_fini(game, 1u, 0xFFFFu);
}

// Tail call to 0x08A26E3C with a0 = 0, a1 = 0xFFFF; takes no arguments.
GT_FUNCTION(0x08A26E8Cu, func_08A26E8C, Word, (Game &game)) {
    return run_static_init_or_fini(game, 0u, 0xFFFFu);
}

// Builds a 64-bit value object into the holder `target` (a0): a value chosen by the name 0x08ABD974() compared with
// 0x08B35FD8 against three names, else 0x08B702B4(0x08ABD724(), 0x3B); the object comes from 0x08A5DEE8 and the
// temporary is assigned into target and released.
GT_FUNCTION(0x08A2811Cu, MProductInformation_GetProductVersion, Word, (Game &game, u32 target)) {
    Frame frame(game, 0x20u);
    Saved(game.rt, game.ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    const u32 temporary = frame.at(0u);
    constexpr u32 kNames[3] = {text_08CAB898, text_08CAB89C, text_08CAB8A0};
    constexpr u32 kValues[3] = {0x004694A0u, 0x004694B7u, 0x004694A5u};
    u32 low = 0u;
    u32 high = 0u;
    bool found = false;
    for (u32 index = 0u; index < 3u; ++index) {
        const Ptr<u8> name = get_product_version(game);
        if (gt_libc_strcmp(game, name, kNames[index]) == 0u) {
            low = kValues[index];
            high = 0u;
            found = true;
            break;
        }
    }
    if (!found) {
        const u64 both = get_lower_of_two_results(game);
        const u32 seconds = static_cast<u32>(both);
        const u64 value = divide_unsigned_int64(game, seconds, static_cast<u32>(both >> 32), 0x3Bu, 0u);
        low = static_cast<u32>(value);
        high = static_cast<u32>(value >> 32);
    }
    adhoc_new_long_object(game, temporary, 0u, low, high);
    if (target != temporary) gt_core_holder_reset(game, target, word(game, temporary));
    return gt_core_holder_destroy(game, temporary);
}

// Tail call to 0x08A29688 with a0 = 1, a1 = 0xFFFF; takes no arguments.
GT_FUNCTION(0x08A29718u, func_08A29718, Word, (Game &game)) {
    return dispatch_script_static_objects(game, 1u, 0xFFFFu);
}

} // namespace gt::game
