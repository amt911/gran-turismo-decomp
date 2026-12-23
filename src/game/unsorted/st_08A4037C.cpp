// Structured rewrites of functions from 08A4037C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A4037C {

using namespace gt::game::structured;

namespace {

// Drops one reference of the string whose characters are at `text` (header 0xC bytes before, count at text - 4); the shared
// empty string is not counted. `scratch` is a stack byte the deallocation takes.
static void release_string_366(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    if (header == 0x08D74FD0u) {
        give(ctx, 0x08D74FD0u);
        return;
    }
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

// Common start of several class set-up functions: the object's virtual +0x108 receives a string made from `name`, then the
// result of 0x08A76A94 replaces the weakly held object at +0x38. `stack` is the caller's sp (bytes 0, 1 and word 4).
static void replace_held_object_366(Runtime &rt, AllegrexContext &ctx, u32 self, u32 name, u32 stack) {
    const u32 text_slot = stack + 4u;
    const u32 method = word(rt, word(rt, self) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {text_slot, name, stack + 1u});
    call(rt, ctx, method, {self, text_slot});
    release_string_366(rt, ctx, word(rt, text_slot), stack);
    const u32 replacement = call(rt, ctx, 0x08A76A94u);
    if (replacement != 0u) call(rt, ctx, guest::object_retain_weak, {replacement});
    const u32 held = word(rt, self + 0x38u);
    give(ctx, held);
    if (held != 0u) call(rt, ctx, guest::object_release_weak, {held});
    put(rt, self + 0x38u, replacement);
}

} // namespace

// Set-up of the object in a0: replaces its held object (+0x38) and registers eight named handlers on it.
void func_08A4037C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    replace_held_object_366(rt, ctx, self, 0x08CADA50u, frame.at(0u));
    call(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x08A40294u});
    call(rt, ctx, 0x08B87108u, {self, 0x08CADA94u, 0x08A3F7ACu});
    call(rt, ctx, 0x08B878E8u, {self, 0x08CADA9Cu, 0x08A3FC30u, 0x08A40A54u});
    call(rt, ctx, 0x08B8D51Cu, {self, 0x08CADAA8u, 0x08A3FCB0u, 0u});
    call(rt, ctx, 0x08B8D51Cu, {self, 0x08CADAB0u, 0x08A3FD58u, 0u});
    call(rt, ctx, 0x08B8D51Cu, {self, 0x08CADAB8u, 0x08A3FE08u, 0u});
    call(rt, ctx, 0x08B86FB0u, {self, 0x08CADAC0u, 0x08A3F6C4u});
    call(rt, ctx, 0x08B86FB0u, {self, 0x08CADAD8u, 0x08A3F258u});
}

// Set-up of the object in a0: replaces its held object (+0x38) and registers one named handler on it.
void func_08A4076C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    replace_held_object_366(rt, ctx, self, 0x08CADA70u, frame.at(0u));
    call(rt, ctx, 0x08B8D51Cu, {self, 0x08CADAF8u, 0x08A3FA58u, 0u});
}

// Set-up of the object in a0: replaces its held object (+0x38) and registers one named handler on it.
void func_08A4085C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    replace_held_object_366(rt, ctx, self, 0x08CADA5Cu, frame.at(0u));
    call(rt, ctx, 0x08B8D51Cu, {self, 0x08CADB00u, 0x08A3F9D8u, 0u});
}

// Handler: when the count in a2 is positive, builds two holders (the second from a3) and passes them to 0x08A4094C.
void func_08A40A54(Runtime &rt, AllegrexContext &ctx) {
    const s32 count = signed_of(argument(ctx, 2));
    const u32 source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (count <= 0) return;
    const u32 target_holder = frame.at(0u);
    const u32 value_holder = frame.at(4u);
    call(rt, ctx, 0x08A3F76Cu, {target_holder});
    call(rt, ctx, 0x08A6C410u, {value_holder, source});
    const u32 object = word(rt, target_holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CADA50u});
    call(rt, ctx, 0x08A4094Cu, {object, value_holder});
    call(rt, ctx, guest::holder_destroy, {value_holder});
    call(rt, ctx, guest::holder_destroy, {target_holder});
}

// Static initialiser dispatch: when a0 is 1 and a1 is 0xFFFF, hands two descriptor sets to 0x08A92114.
void func_08A40B58(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        if (mode != 1u) {
            give(ctx, 1u);
            return;
        }
        give(ctx, 0xFFFFu);
        if (priority != 0xFFFFu) return;
        call(rt, ctx, 0x08A92114u, {0x08CF6864u, 0x08CADB58u, 0x48u, 0x08A40AF0u, 0x08A42210u, 0x08A40B14u});
    }
    tail_call(ctx, 0x08A92114u, {0x08CF684Cu, 0x08CADB64u, 0x20u, 0x08A40B28u, 0x08A42364u, 0x08A40B4Cu});
}

// Whether the lookup 0x08C1B84C on the container at a0 + 0x2C returns something other than a0 + 0x30 (its end).
void func_08A40F7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 end = self + 0x30u;
    const u32 found = call(rt, ctx, 0x08C1B84Cu, {self + 0x2Cu});
    give(ctx, found != end ? 1u : 0u);
}

// When the count in a2 is positive: builds a holder from a3 and one from a1, then links the second's value into the
// first object's member at +0x44.
void func_08A41824(Runtime &rt, AllegrexContext &ctx) {
    const u32 target_source = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 value_source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (count <= 0) return;
    const u32 target_holder = frame.at(0u);
    const u32 value_holder = frame.at(4u);
    call(rt, ctx, 0x08A6C410u, {value_holder, value_source});
    call(rt, ctx, 0x08A40E90u, {target_holder, target_source});
    const u32 target = word(rt, target_holder);
    if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CADBFCu});
    const u32 value_object = word(rt, value_holder);
    if (value_object == 0u) call(rt, ctx, guest::null_object_check, {0x08CADC64u});
    const u32 value = call(rt, ctx, 0x08A6BF80u, {value_object});
    call(rt, ctx, 0x08B855E0u, {target + 0x44u, value});
    call(rt, ctx, guest::holder_destroy, {target_holder});
    call(rt, ctx, guest::holder_destroy, {value_holder});
}

// Links a2 into the member at +0x44 of a new object, then builds a key from a1 and a holder of the object and passes the
// key to the container at a0 + 0x2C (0x08C1C1A8); the temporaries are released.
void func_08A43288(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x50u);
    const u32 object_holder = frame.at(4u);
    const u32 key = frame.at(0x10u);
    const u32 entry_holder = frame.at(0x14u);
    call(rt, ctx, 0x08A431F8u, {object_holder});
    const u32 object = word(rt, object_holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CADBFCu});
    call(rt, ctx, 0x08B855E0u, {object + 0x44u, value});
    call(rt, ctx, 0x08B88F44u, {key, name});
    call(rt, ctx, 0x08A40C24u, {entry_holder, object_holder});
    const u64 answer = call_wide(rt, ctx, 0x08C1C1A8u, {self + 0x2Cu, key});
    const u32 position = static_cast<u32>(answer);
    put(rt, frame.at(0x24u), static_cast<u32>(answer >> 32));
    const u32 inserted = u8_at(rt, frame.at(0x24u));
    put(rt, frame.at(8u), position);
    put8(rt, frame.at(0xCu), inserted);
    put(rt, frame.at(0x20u), position);
    call(rt, ctx, guest::holder_destroy, {entry_holder});
    release_string_366(rt, ctx, word(rt, key), frame.at(0u));
    call(rt, ctx, guest::holder_destroy, {object_holder});
}

// Set-up of the object in a0: replaces its held object (+0x38) and registers two named handlers on it.
void func_08A442DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    replace_held_object_366(rt, ctx, self, 0x08CADD98u, frame.at(0u));
    call(rt, ctx, 0x08B86FB0u, {self, 0x08CADDA0u, 0x08A4412Cu});
    call(rt, ctx, 0x08B86FB0u, {self, 0x08CADDA8u, 0x08A43F60u});
}

// When the count in a2 is positive: makes a holder from a1 and calls its virtual +0xE0 with two values taken from the
// object that a3 points to (its virtuals +0xDC and +0xD8).
void func_08A449F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 node_slot = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (count <= 0) return;
    const u32 holder = frame.at(0u);
    call(rt, ctx, 0x08A449B8u, {holder, source});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CADE28u});
    const u32 table = word(rt, object);
    u32 node = word(rt, node_slot);
    const u32 method = word(rt, table + 0xE0u);
    if (node == 0u) call(rt, ctx, guest::null_object_check, {0x08CADDF4u});
    const u32 first = call_virtual(rt, ctx, node, 0xDCu, {node, 0u});
    node = word(rt, node_slot);
    if (node == 0u) call(rt, ctx, guest::null_object_check, {0x08CADDF4u});
    const u32 second = call_virtual(rt, ctx, node, 0xD8u, {node});
    call(rt, ctx, method, {object, 0u, first, second});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// When the count in a2 is not positive: makes a holder from a1, wraps its object's +0x18 word in a new integer object and
// stores that in the holder at a0.
void func_08A44ADC(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    GuestFrame frame(ctx, 0x20u);
    if (count > 0) return;
    const u32 holder = frame.at(0u);
    const u32 result_holder = frame.at(4u);
    call(rt, ctx, 0x08A449B8u, {holder, source});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CADE28u});
    call(rt, ctx, guest::new_integer_object, {result_holder, word(rt, object + 0x18u)});
    if (destination != result_holder) call(rt, ctx, guest::holder_reset, {destination, word(rt, result_holder)});
    call(rt, ctx, guest::holder_destroy, {result_holder});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// When the count in a2 is positive: allocates and clears a buffer of the size the object at *a3 reports (virtual +0x3C),
// then passes it with the object made from a1 to 0x08A44598.
void func_08A44B64(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 data_slot = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (count <= 0) return;
    const u32 data = word(rt, data_slot);
    if (data == 0u) call(rt, ctx, guest::null_object_check, {0x08CADDF4u});
    const u32 size = call_virtual(rt, ctx, data, 0x3Cu, {data});
    const u32 buffer = call(rt, ctx, 0x08B2B5E0u, {size});
    call(rt, ctx, guest::memset, {buffer, 0u, size});
    const u32 holder = frame.at(0u);
    call(rt, ctx, 0x08A449B8u, {holder, source});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CADE28u});
    call(rt, ctx, 0x08A44598u, {object, buffer, size, 1u});
    call(rt, ctx, guest::holder_destroy, {holder});
}

} // namespace st_08A4037C
} // namespace gt::game

GT_DECOMP(0x08A4037Cu, gt::game::st_08A4037C::func_08A4037C, gt::ReturnKind::Word);
GT_DECOMP(0x08A4076Cu, gt::game::st_08A4037C::func_08A4076C, gt::ReturnKind::Word);
GT_DECOMP(0x08A4085Cu, gt::game::st_08A4037C::func_08A4085C, gt::ReturnKind::Word);
GT_DECOMP(0x08A40A54u, gt::game::st_08A4037C::func_08A40A54, gt::ReturnKind::Word);
GT_DECOMP(0x08A40B58u, gt::game::st_08A4037C::func_08A40B58, gt::ReturnKind::Word);
GT_DECOMP(0x08A40F7Cu, gt::game::st_08A4037C::func_08A40F7C, gt::ReturnKind::Word);
GT_DECOMP(0x08A41824u, gt::game::st_08A4037C::func_08A41824, gt::ReturnKind::Word);
GT_DECOMP(0x08A43288u, gt::game::st_08A4037C::func_08A43288, gt::ReturnKind::Word);
GT_DECOMP(0x08A442DCu, gt::game::st_08A4037C::func_08A442DC, gt::ReturnKind::Word);
GT_DECOMP(0x08A449F8u, gt::game::st_08A4037C::func_08A449F8, gt::ReturnKind::Word);
GT_DECOMP(0x08A44ADCu, gt::game::st_08A4037C::func_08A44ADC, gt::ReturnKind::Word);
GT_DECOMP(0x08A44B64u, gt::game::st_08A4037C::func_08A44B64, gt::ReturnKind::Word);
