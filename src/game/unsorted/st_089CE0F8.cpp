// Structured rewrites of functions from 089CE0F8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089CE0F8 {

using namespace gt::game::structured;

// Count of the object's entries from 0x089CDFC4, plus one when its word at +0x188 is set.
void func_089CE0F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 extra = word(rt, object + 0x188u) != 0u ? 1u : 0u;
    const u32 count = call(rt, ctx, 0x089CDFC4u, {object});
    give(ctx, extra + count);
}

// The entry count (0x089CE0F8) of the object, read under the lock at 0x08CF5134.
void func_089CE124(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, guest::heap_lock, {0x08CF5134u});
    const u32 count = call(rt, ctx, 0x089CE0F8u, {object});
    call(rt, ctx, guest::heap_unlock, {0x08CF5134u});
    give(ctx, count);
}

// Turns (object, index) into a valid entry index or -1. With bit 2 of the flags at +0x14C the index wraps around the
// count; otherwise it must be inside the list.
void func_089CE170(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const s32 index = signed_of(argument(ctx, 1));
    GuestFrame frame(ctx, 0x10u);
    const s32 count = signed_of(call(rt, ctx, 0x089CDFC4u, {object, static_cast<u32>(index)}));
    if (count <= 0) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    if ((word(rt, object + 0x14Cu) & 4u) != 0u) {
        s32 wrapped = remainder(index, count);
        if (wrapped < 0) wrapped += count;
        give(ctx, static_cast<u32>(wrapped));
        return;
    }
    if (index >= 0 && index < signed_of(call(rt, ctx, 0x089CE0F8u, {object}))) {
        give(ctx, static_cast<u32>(index));
        return;
    }
    give(ctx, 0xFFFFFFFFu);
}

// Only in mode 3 (third argument): builds three temporary holders from the argument block (fourth argument) and passes
// their values, with the result of the block object's virtual +0x3C, to 0x089CF330.
void func_089CF6D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 2);
    const u32 block = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    if (mode != 3u) {
        give(ctx, 3u);
        return;
    }
    const u32 first = frame.at(0x8u), second = frame.at(0xCu), third = frame.at(0x10u);
    give(ctx, 3u);
    call(rt, ctx, 0x089CD62Cu, {first});
    put(rt, frame.at(0x4u), word(rt, block + 4u));
    call(rt, ctx, 0x089AB244u, {second, frame.at(0x4u)});
    put(rt, frame.at(0x0u), word(rt, block + 8u));
    call(rt, ctx, 0x08969188u, {third, frame.at(0x0u)});
    const u32 value = word(rt, first);
    if (value == 0u) call(rt, ctx, guest::null_object_check, {0x08CA69B8u});
    const u32 object = word(rt, block);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA697Cu});
    const u32 result = call_virtual(rt, ctx, object, 0x3Cu, {object});
    call(rt, ctx, 0x089CF330u, {value, result, word(rt, second), third});
    call(rt, ctx, guest::holder_destroy, {third});
    call(rt, ctx, guest::holder_destroy, {second});
    call(rt, ctx, guest::holder_destroy, {first});
}

// Steps the object's current index (+0x198) forward by up to `steps` usable entries and moves to the result with
// 0x089CE914. Answers 1 when it moved, 0 otherwise.
void func_089CFAB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const s32 steps = signed_of(argument(ctx, 1));
    GuestFrame frame(ctx, 0x20u);
    u32 index = word(rt, object + 0x198u);
    if (steps <= 0) {
        give(ctx, 0u);
        return;
    }
    s32 taken = 0;
    while (true) {
        const u32 wraps = word(rt, object + 0x14Cu) & 4u;
        ++index;
        if (wraps == 0u) {
            give(ctx, wraps);
            const u32 count = call(rt, ctx, 0x089CE124u, {object});
            if (index == count) {
                if ((word(rt, object + 0x14Cu) & 2u) == 0u) {
                    // Stop on the last entry.
                    index = call(rt, ctx, 0x089CE124u, {object}) - 1u;
                    break;
                }
                index = 0u;
            }
            if (index == word(rt, object + 0x198u)) {
                give(ctx, 0u);
                return;
            }
            give(ctx, 0u);
        } else {
            give(ctx, wraps);
        }
        if (call(rt, ctx, 0x089CF084u, {object, index}) != 0u && call(rt, ctx, 0x089CF978u, {object, index}) == 0u) continue;
        ++taken;
        if (taken == steps) break;
    }
    if (index == word(rt, object + 0x198u)) {
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, 0x089CE914u, {object, index});
    give(ctx, 1u);
}

// Only in mode 1 (third argument): makes a bool object from 0x089CFC00(value, the holder object's virtual +0x3C) and
// stores it in the target holder (first argument). The fourth argument is the holder.
void func_089D1118(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    const u32 mode = argument(ctx, 2);
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (mode != 1u) {
        give(ctx, 1u);
        return;
    }
    const u32 temporary = frame.at(0x0u), source = frame.at(0x4u);
    give(ctx, 1u);
    call(rt, ctx, 0x089CD62Cu, {source});
    const u32 value = word(rt, source);
    if (value == 0u) call(rt, ctx, guest::null_object_check, {0x08CA69B8u});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA697Cu});
    const u32 result = call_virtual(rt, ctx, object, 0x3Cu, {object});
    const u32 flag = call(rt, ctx, 0x089CFC00u, {value, result});
    call(rt, ctx, guest::new_bool_object, {temporary, flag});
    if (target != temporary) call(rt, ctx, guest::holder_reset, {target, word(rt, temporary)});
    call(rt, ctx, guest::holder_destroy, {temporary});
    call(rt, ctx, guest::holder_destroy, {source});
}

// Mode (third argument) 0: formats the current value with 0x089CC8DC into the destination holder (first argument).
// Mode 1: builds a string from the text (fourth argument) and hands it to 0x089D2EA8 with the current value.
void func_089D2EC4(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 mode = argument(ctx, 2);
    const u32 text = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 built = frame.at(0x0u), source = frame.at(0x4u), string = frame.at(0x8u);
    if (mode == 0u) {
        call(rt, ctx, 0x089CD62Cu, {source});
        const u32 value = word(rt, source);
        if (value == 0u) call(rt, ctx, guest::null_object_check, {0x08CA69B8u});
        call(rt, ctx, 0x089CC8DCu, {built, value});
        if (destination != built) call(rt, ctx, guest::holder_reset, {destination, word(rt, built)});
        call(rt, ctx, guest::holder_destroy, {built});
        call(rt, ctx, guest::holder_destroy, {source});
        return;
    }
    give(ctx, 1u);
    if (mode != 1u) return;
    call(rt, ctx, 0x089CD62Cu, {source});
    call(rt, ctx, 0x08A76ABCu, {string, text});
    const u32 value = word(rt, source);
    if (value == 0u) call(rt, ctx, guest::null_object_check, {0x08CA69B8u});
    call(rt, ctx, 0x089D2EA8u, {value, string});
    call(rt, ctx, guest::holder_destroy, {string});
    call(rt, ctx, guest::holder_destroy, {source});
}

// Mode (third argument) 0: formats the current value with 0x089CC908 into the destination holder (first argument).
// Mode 1: builds a string from the text (fourth argument) and hands it to 0x089D2FB0 with the current value.
void func_089D2FCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 mode = argument(ctx, 2);
    const u32 text = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 built = frame.at(0x0u), source = frame.at(0x4u), string = frame.at(0x8u);
    if (mode == 0u) {
        call(rt, ctx, 0x089CD62Cu, {source});
        const u32 value = word(rt, source);
        if (value == 0u) call(rt, ctx, guest::null_object_check, {0x08CA69B8u});
        call(rt, ctx, 0x089CC908u, {built, value});
        if (destination != built) call(rt, ctx, guest::holder_reset, {destination, word(rt, built)});
        call(rt, ctx, guest::holder_destroy, {built});
        call(rt, ctx, guest::holder_destroy, {source});
        return;
    }
    give(ctx, 1u);
    if (mode != 1u) return;
    call(rt, ctx, 0x089CD62Cu, {source});
    call(rt, ctx, 0x08A76ABCu, {string, text});
    const u32 value = word(rt, source);
    if (value == 0u) call(rt, ctx, guest::null_object_check, {0x08CA69B8u});
    call(rt, ctx, 0x089D2FB0u, {value, string});
    call(rt, ctx, guest::holder_destroy, {string});
    call(rt, ctx, guest::holder_destroy, {source});
}

// Sets up the object (first argument): sends it a formatted text through virtual +0x108, keeps a weak reference to the
// handle of 0x08965418 at +0x38 and registers its handlers.
void func_089D64B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 text = frame.at(0x4u);
    const u32 method = word(rt, word(rt, object) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CA6E2Cu, frame.at(0x1u)});
    call_pointer(rt, ctx, method, {object, text});
    const u32 data = word(rt, text);
    const u32 header = data - 0xCu;
    if (header != 0x08D74FD0u) {
        const s32 references = signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu}));
        if (references <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0x0u)});
    }
    const u32 handle = call(rt, ctx, 0x08965418u);
    if (handle != 0u) call(rt, ctx, guest::object_retain_weak, {handle});
    const u32 old = word(rt, object + 0x38u);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});
    put(rt, object + 0x38u, handle);
    call(rt, ctx, 0x08B8A004u, {object, 0x08CF6F24u, 0x089D5E94u});
    call(rt, ctx, 0x08B8D51Cu, {object, 0x08CA6E38u, 0x089D60F4u, 0u});
    call(rt, ctx, 0x08B878E8u, {object, 0x08CA6E44u, 0x089D6190u, 0x089D6190u});
    call(rt, ctx, 0x08B878E8u, {object, 0x08CA6E4Cu, 0x089D6284u, 0x089D6284u});
    call(rt, ctx, 0x08B8D51Cu, {object, 0x08CA6E54u, 0x089D6070u, 0u});
}

// Destructor of the object: sets its vtables, drops the reference of the string at +0x78 (unless it is the shared empty
// one) and runs the base destructor 0x08A101F8.
void func_089D8CB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 data = word(rt, object + 0x78u);
    put(rt, object, 0x08CBCDE0u);
    const u32 header = data - 0xCu;
    put(rt, object + 0x38u, 0x08CBCFCCu);
    if (header != 0x08D74FD0u) {
        const s32 references = signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu}));
        if (references <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0x0u)});
    } else {
        give(ctx, 0x08D74FD0u);
    }
    call(rt, ctx, 0x08A101F8u, {object});
}

// Value (+8) of the item at `index` (virtual +0x1D0). With the byte at +0x8C set the index counts from the end
// (virtual +0x1C8 is the count) and the answer is whether the value is zero.
void func_089DA370(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    u32 index = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 table = word(rt, object);
    const u32 reversed = u8_at(rt, object + 0x8Cu);
    const u32 getter = word(rt, table + 0x1D0u);
    if (reversed != 0u) {
        const u32 count = call_pointer(rt, ctx, word(rt, table + 0x1C8u), {object, index});
        index = count - index - 1u;
        give(ctx, index);
    } else {
        give(ctx, reversed);
    }
    const u32 item = call(rt, ctx, getter, {object, index});
    const u32 value = word(rt, item + 8u);
    if (u8_at(rt, object + 0x8Cu) != 0u) {
        give(ctx, value == 0u ? 1u : 0u);
    } else {
        give(ctx, value);
    }
}

// Under the lock at 0x08CF5428, rebuilds the holder at +0x13C from the text at +0x134 when forced (second argument) or
// still empty, then sets the word at +0x1B8.
void func_089DB454(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 force = argument(ctx, 1) & 0xFFu;
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, guest::heap_lock, {0x08CF5428u});
    if (force != 0u || word(rt, object + 0x13Cu) == 0u) {
        const u32 text = word(rt, object + 0x134u);
        const u32 length = word(rt, text - 0xCu);
        const u32 target = object + 0x13Cu;
        if (length != 0u) {
            const u32 built = frame.at(0x4u);
            const u32 made = call(rt, ctx, 0x089BD4DCu, {object, 0x08CF6ED8u});
            const u32 flags = word(rt, object + 0x140u);
            call(rt, ctx, 0x089A50A0u,
                 {built, made, object + 0x134u, bit_field(flags, 2u, 1u), bit_field(flags, 1u, 1u), flags & 1u});
            if (target != built) call(rt, ctx, guest::holder_reset, {target, word(rt, built)});
            call(rt, ctx, guest::holder_destroy, {built});
        } else {
            const u32 empty = frame.at(0x0u);
            call(rt, ctx, 0x089E4C14u, {empty, 0x08CF6ED8u});
            if (target != empty) call(rt, ctx, guest::holder_reset, {target, word(rt, empty)});
            call(rt, ctx, guest::holder_destroy, {empty});
        }
    }
    put(rt, object + 0x1B8u, 1u);
    give(ctx, 1u);
    call(rt, ctx, guest::heap_unlock, {0x08CF5428u});
}

} // namespace st_089CE0F8
} // namespace gt::game

GT_DECOMP(0x089CE0F8u, gt::game::st_089CE0F8::func_089CE0F8, gt::ReturnKind::Word);
GT_DECOMP(0x089CE124u, gt::game::st_089CE0F8::func_089CE124, gt::ReturnKind::Word);
GT_DECOMP(0x089CE170u, gt::game::st_089CE0F8::func_089CE170, gt::ReturnKind::Word);
GT_DECOMP(0x089CF6D4u, gt::game::st_089CE0F8::func_089CF6D4, gt::ReturnKind::Word);
GT_DECOMP(0x089CFAB8u, gt::game::st_089CE0F8::func_089CFAB8, gt::ReturnKind::Word);
GT_DECOMP(0x089D1118u, gt::game::st_089CE0F8::func_089D1118, gt::ReturnKind::Word);
GT_DECOMP(0x089D2EC4u, gt::game::st_089CE0F8::func_089D2EC4, gt::ReturnKind::Word);
GT_DECOMP(0x089D2FCCu, gt::game::st_089CE0F8::func_089D2FCC, gt::ReturnKind::Word);
GT_DECOMP(0x089D64B8u, gt::game::st_089CE0F8::func_089D64B8, gt::ReturnKind::Word);
GT_DECOMP(0x089D8CB0u, gt::game::st_089CE0F8::func_089D8CB0, gt::ReturnKind::Word);
GT_DECOMP(0x089DA370u, gt::game::st_089CE0F8::func_089DA370, gt::ReturnKind::Word);
GT_DECOMP(0x089DB454u, gt::game::st_089CE0F8::func_089DB454, gt::ReturnKind::Word);
