// Structured rewrites of functions from 08A11180 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A11180 {

using namespace gt::game::structured;

namespace {

// Copies the word pair at `source` (a table that starts at 0x08C8E180) to its mirror slot in the frame; returns the pair.
static std::pair<u32, u32> copy_pair_084(Runtime &rt, const GuestFrame &frame, u32 source) {
    const u32 low = word(rt, source), high = word(rt, source + 4u);
    const u32 slot = frame.at(source - 0x08C8E178u);
    put(rt, slot, low);
    put(rt, slot + 4u, high);
    return {low, high};
}

// Registers a binding that takes two stack copies of consecutive table pairs (`source` and the one below it).
static void bind_two_pairs_084(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 function, u32 object, u32 name,
                               u32 source) {
    const u32 first_high = copy_pair_084(rt, frame, source).second;
    const u32 second_high = copy_pair_084(rt, frame, source - 8u).second;
    call(rt, ctx, function,
         {object, name, frame.at(source - 0x08C8E178u), frame.at(source - 0x08C8E180u), first_high, second_high});
}

} // namespace

// Script-binding setup of the object in a0: asks its virtual +0x108 for a name, swaps the weak handle at +0x38 and
// registers the object's named members and handlers.
void func_08A11180(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x100u);
    const u32 name_slot = frame.at(4u);
    const u32 method = word(rt, word(rt, object) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {name_slot, 0x08CA97A4u, frame.at(1u)});
    call_pointer(rt, ctx, method, {object, name_slot});

    const u32 text = word(rt, name_slot);
    const u32 rep = text - 0xCu;
    if (rep != 0x08D74FD0u) {
        const s32 uses = signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}));
        if (uses <= 0) call(rt, ctx, 0x08B8542Cu, {rep, frame.at(0u)});
    }

    const u32 handle = call(rt, ctx, 0x089BA3DCu);
    if (handle != 0u) call(rt, ctx, guest::object_retain_weak, {handle});
    const u32 previous = word(rt, object + 0x38u);
    if (previous != 0u) call(rt, ctx, guest::object_release_weak, {previous});
    put(rt, object + 0x38u, handle);

    static constexpr u32 value_names[] = {0x08CA97C4u, 0x08CA95FCu, 0x08CA960Cu, 0x08CA97D0u, 0x08CA97D8u,
                                          0x08CA9614u, 0x08CA961Cu, 0x08CA97E0u, 0x08CA97E8u, 0x08CA97F4u};
    u32 source = 0x08C8E260u;
    for (const u32 name : value_names) {
        const auto [low, high] = copy_pair_084(rt, frame, source);
        call(rt, ctx, 0x08C150A4u, {object, name, frame.at(source - 0x08C8E178u), low, high});
        source -= 8u;
    }

    bind_two_pairs_084(rt, ctx, frame, 0x08C14C48u, object, 0x08CA96BCu, 0x08C8E210u);
    bind_two_pairs_084(rt, ctx, frame, 0x08C14C48u, object, 0x08CA96D4u, 0x08C8E200u);
    bind_two_pairs_084(rt, ctx, frame, 0x08C14F40u, object, 0x08CA96E4u, 0x08C8E1F0u);
    bind_two_pairs_084(rt, ctx, frame, 0x08C14F40u, object, 0x08CA96FCu, 0x08C8E1E0u);
    call(rt, ctx, 0x08B8D51Cu, {object, 0x08CA97FCu, 0x08A10358u, 0u});
    call(rt, ctx, 0x08B8D51Cu, {object, 0x08CA9808u, 0x08A103E0u, 0u});
    bind_two_pairs_084(rt, ctx, frame, 0x08C14DC4u, object, 0x08CA9814u, 0x08C8E1D0u);
    bind_two_pairs_084(rt, ctx, frame, 0x08C14DC4u, object, 0x08CA9824u, 0x08C8E1C0u);
    bind_two_pairs_084(rt, ctx, frame, 0x08C14DC4u, object, 0x08CA9834u, 0x08C8E1B0u);
    bind_two_pairs_084(rt, ctx, frame, 0x08C14DC4u, object, 0x08CA9844u, 0x08C8E1A0u);
    call(rt, ctx, 0x08B878E8u, {object, 0x08CA9604u, 0x08A10468u, 0x08A10468u});
    bind_two_pairs_084(rt, ctx, frame, 0x08C14C48u, object, 0x08CA9854u, 0x08C8E190u);
    const auto [low, high] = copy_pair_084(rt, frame, 0x08C8E180u);
    call(rt, ctx, 0x08C15C70u, {object, 0x08CA985Cu, 0u, frame.at(8u), low, high});
}

// Event handler: when a2 is 2, builds three holders from a3, stores the first field into the target's +0x1C and swaps
// the target's weak handle at +0x20.
void func_08A11A98(Runtime &rt, AllegrexContext &ctx) {
    const u32 kind = argument(ctx, 2);
    const u32 source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (kind != 2u) {
        give(ctx, 2u);
        return;
    }
    const u32 target_holder = frame.at(0u), value_holder = frame.at(4u), handle_holder = frame.at(8u);
    call(rt, ctx, 0x08A11A58u, {target_holder, argument(ctx, 1), kind, source});
    call(rt, ctx, 0x089AB370u, {value_holder, source});
    call(rt, ctx, 0x08969244u, {handle_holder, source + 4u});

    u32 target = word(rt, target_holder);
    u32 value = word(rt, value_holder);
    if (target == 0u) {
        call(rt, ctx, guest::null_object_check, {0x08CA98D8u});
        value = word(rt, value_holder);
    }
    put(rt, target + 0x1Cu, value);

    target = word(rt, target_holder);
    u32 handle = word(rt, handle_holder);
    if (target == 0u) {
        call(rt, ctx, guest::null_object_check, {0x08CA98D8u});
        handle = word(rt, handle_holder);
    }
    give(ctx, handle);
    if (handle != 0u) call(rt, ctx, guest::object_retain_weak, {handle});
    const u32 previous = word(rt, target + 0x20u);
    if (previous != 0u) call(rt, ctx, guest::object_release_weak, {previous});
    put(rt, target + 0x20u, handle);
    call(rt, ctx, guest::holder_destroy, {handle_holder});
    call(rt, ctx, guest::holder_destroy, {value_holder});
    call(rt, ctx, guest::holder_destroy, {target_holder});
}

// Script-binding setup of the object in a0: asks its virtual +0x108 for a name, replaces the weak handle at +0x38 and
// installs two (name, getter, setter) bindings.
void func_08A123E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 name_slot = frame.at(4u);
    const u32 method = word(rt, word(rt, object) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {name_slot, 0x08CA9930u, frame.at(1u)});
    call_pointer(rt, ctx, method, {object, name_slot});

    const u32 text = word(rt, name_slot);
    const u32 rep = text - 0xCu;
    if (rep != 0x08D74FD0u) {
        const s32 uses = signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}));
        if (uses <= 0) call(rt, ctx, 0x08B8542Cu, {rep, frame.at(0u)});
    }

    const u32 handle = call(rt, ctx, 0x08A76A94u);
    if (handle != 0u) call(rt, ctx, guest::object_retain_weak, {handle});
    const u32 previous = word(rt, object + 0x38u);
    give(ctx, previous);
    if (previous != 0u) call(rt, ctx, guest::object_release_weak, {previous});
    put(rt, object + 0x38u, handle);
    call(rt, ctx, 0x08B878E8u, {object, 0x08CA997Cu, 0x08A122E0u, 0x08A12218u});
    call(rt, ctx, 0x08B878E8u, {object, 0x08CA9988u, 0x08A12364u, 0x08A12190u});
}

// Loads something for `this` (a0) from the request in a1: builds or looks up a buffer and hands it to virtual +0x1C.
// Returns 1 when accepted (or when the work is only started), 0 otherwise.
void func_08A12658(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 request = argument(ctx, 1);
    GuestFrame frame(ctx, 0xA0u);
    const u32 owned_flag = frame.at(0u), size_slot = frame.at(4u);
    u32 buffer;
    if (u8_at(rt, self + 0x10u) != 0u) {
        if (u8_at(rt, self + 0x11u) == 0u) {
            call(rt, ctx, 0x08A17710u, {request, self});
            call(rt, ctx, 0x08A17818u);
            give(ctx, 1u);
            return;
        }
        const u32 built = frame.at(0x50u), record = frame.at(8u);
        call(rt, ctx, 0x08B10204u, {built, word(rt, request), 1u});
        for (u32 offset = 0u; offset < 0x3Cu; offset += 4u) put(rt, record + offset, word(rt, built + offset));
        if (word(rt, record) != 0u) {
            give(ctx, 0u);
            return;
        }
        buffer = word(rt, record + 0x20u);
        put(rt, size_slot, word(rt, record + 0x10u));
        put8(rt, owned_flag, 1u);
    } else {
        const u32 archive = word(rt, self + 0xCu);
        if (archive == 0u) {
            give(ctx, 0u);
            return;
        }
        buffer = call(rt, ctx, 0x089A3348u, {archive, request, owned_flag, size_slot});
        if (buffer == 0u) {
            give(ctx, 0u);
            return;
        }
    }
    if (call_virtual(rt, ctx, self, 0x1Cu, {self, buffer, word(rt, size_slot), u8_at(rt, owned_flag)}) != 0u) {
        give(ctx, 1u);
        return;
    }
    if (u8_at(rt, owned_flag) != 0u) call(rt, ctx, guest::free, {buffer});
    give(ctx, 0u);
}

// Orders two records (a0, a1): by the word at +4, then by the ratios (+8 * +0xC) / +0x10, cross-multiplied. Returns 0
// when a0 comes first, 1 otherwise. 0x08A128FC first works on a stack copy of a1.
void func_08A129EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    const u32 other = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 copy = frame.at(0u);
    const u32 field_0 = word(rt, other), field_4 = word(rt, other + 4u), field_C = word(rt, other + 0xCu);
    const u32 field_10 = word(rt, other + 0x10u), field_8 = word(rt, other + 8u);
    put(rt, copy, field_0);
    put(rt, copy + 4u, field_4);
    put(rt, copy + 0xCu, field_C);
    put(rt, copy + 8u, field_8);
    put(rt, copy + 0x10u, field_10);
    call(rt, ctx, 0x08A128FCu, {copy, other, field_8, field_C, field_10});

    const u32 key = word(rt, record + 4u), other_key = word(rt, copy + 4u);
    if (key < other_key) {
        give(ctx, 0u);
        return;
    }
    if (other_key < key) {
        give(ctx, 1u);
        return;
    }
    const u64 product = static_cast<u64>(word(rt, record + 8u)) * word(rt, record + 0xCu);
    const u64 other_product = static_cast<u64>(word(rt, copy + 8u)) * word(rt, copy + 0xCu);
    const u64 left = product * word(rt, copy + 0x10u);
    const u64 right = other_product * word(rt, record + 0x10u);
    give(ctx, left < right ? 0u : 1u);
}

// Allocates and clears the work memory of the object in a0, sized by the rate at +0x1B8, splits it into three areas and
// initialises the queues and the device that use them.
void func_08A12E88(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    u32 ring_area;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 rate = word(rt, object + 0x1B8u);
        put(rt, object + 0x54u, 0x110u);
        const u32 first_size = (rate * 20u + 0x3Fu) & ~0x3Fu;
        const u32 second_size = rate * 0x88000u;
        const u32 total = first_size + second_size + 0x00100400u;
        put(rt, object + 0x48u, 0x1E0u);
        put(rt, object + 0x50u, 0x200u);
        put(rt, object + 0x4Cu, 0x110u);
        put(rt, object + 0x1BCu, 0x00088000u);
        const u32 allocated = call(rt, ctx, 0x08B2B4D8u, {0x40u, total});
        put(rt, object + 0x44u, allocated);
        call(rt, ctx, guest::memset, {allocated, 0u, total});

        const u32 block = word(rt, object + 0x44u);
        const u32 count = word(rt, object + 0x1B8u);
        const u32 second_area = block + first_size;
        ring_area = second_area + second_size;
        call(rt, ctx, 0x08B24D20u, {object + 0x5Cu, block, 0x14u, count});
        put(rt, object + 0x58u, second_area);
        call(rt, ctx, 0x08B24D20u, {object + 0xA0u, ring_area, 0x2008u, 0x80u});
        call(rt, ctx, 0x08ACCF00u,
             {block, word(rt, object + 0x1B8u), word(rt, object + 0x58u), word(rt, object + 0x1BCu)});
    }
    tail_call(ctx, 0x08ACCF90u, {ring_area, 0x80u, 0u, 0x2000u});
}

// Sets the flag byte (a1) at +0x1F4 of the object in a0, clearing +0x1F5 with it, between 0x08B34888 and 0x08B34B24 on
// its member at +0x10.
void func_08A13604(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flag = argument(ctx, 1) & 0xFFu;
    const u32 guard = self + 0x10u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B34888u, {guard});
        put8(rt, self + 0x1F4u, flag);
        if (flag == 0u) put8(rt, self + 0x1F5u, 0u);
    }
    tail_call(ctx, 0x08B34B24u, {guard});
}

// Returns the byte at +0x1F7 of the object in a0, read between 0x08B34888 and 0x08B34B24 on its member at +0x10.
void func_08A13A30(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 guard = self + 0x10u;
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B34888u, {guard});
    const u32 value = u8_at(rt, self + 0x1F7u);
    call(rt, ctx, 0x08B34B24u, {guard});
    give(ctx, value);
}

// Passes the amount in f12 to 0x08ACD174 for the member at +0x240 when the byte at +0x1F6 is set, between 0x08B34888
// and 0x08B34B24 on the member at +0x10.
void func_08A13A7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float amount = float_argument(ctx, 0);
    const u32 guard = self + 0x10u;
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x08B34888u, {guard}, {amount});
        const u32 enabled = u8_at(rt, self + 0x1F6u);
        give(ctx, enabled);
        if (enabled != 0u) call(rt, ctx, 0x08ACD174u, {self + 0x240u}, {amount});
    }
    tail_call(ctx, 0x08B34B24u, {guard});
}

} // namespace st_08A11180
} // namespace gt::game

GT_DECOMP(0x08A11180u, gt::game::st_08A11180::func_08A11180, gt::ReturnKind::Word);
GT_DECOMP(0x08A11A98u, gt::game::st_08A11180::func_08A11A98, gt::ReturnKind::Word);
GT_DECOMP(0x08A123E8u, gt::game::st_08A11180::func_08A123E8, gt::ReturnKind::Word);
GT_DECOMP(0x08A12658u, gt::game::st_08A11180::func_08A12658, gt::ReturnKind::Word);
GT_DECOMP(0x08A129ECu, gt::game::st_08A11180::func_08A129EC, gt::ReturnKind::Word);
GT_DECOMP(0x08A12E88u, gt::game::st_08A11180::func_08A12E88, gt::ReturnKind::Word);
GT_DECOMP(0x08A13604u, gt::game::st_08A11180::func_08A13604, gt::ReturnKind::Word);
GT_DECOMP(0x08A13A30u, gt::game::st_08A11180::func_08A13A30, gt::ReturnKind::Word);
GT_DECOMP(0x08A13A7Cu, gt::game::st_08A11180::func_08A13A7C, gt::ReturnKind::Word);
