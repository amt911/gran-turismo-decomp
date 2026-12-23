// Structured rewrites of functions from 08B826A0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B826A0 {

using namespace gt::game::structured;

// In state 3: resets eight entries, frees the handle and moves to state 1; answers 0 on success, 0x80440004 otherwise.
void func_08B826A0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    if (word(rt, 0x08D72E4Cu) != 3u) {
        give(ctx, 0x80440004u);
        return;
    }
    for (u32 index = 0u; index < 8u; ++index) call(rt, ctx, 0x08B82DD4u, {index});
    const u32 handle = word(rt, 0x08D740E8u);
    put(rt, 0x08D72E50u, 1u);
    call(rt, ctx, 0x08C7A9A0u, {handle, 1u});
    call(rt, ctx, 0x08C7A9D8u, {word(rt, 0x08D740D4u), 0u});
    call(rt, ctx, 0x08C7AAA0u, {word(rt, 0x08D740D4u)});
    const u32 last = word(rt, 0x08D740E8u);
    put(rt, 0x08D72E50u, 0u);
    call(rt, ctx, 0x08C7A9C8u, {last});
    put(rt, 0x08D72E4Cu, 1u);
    put(rt, 0x08D740E8u, 0xFFFFFFFFu);
    give(ctx, 0u);
}

// Stores an 8-entry record (index 0..7, 0x40 bytes each, table 0x08D73CD4) from two pointers (or one shared handle when
// flags & 0x400) and flags; answers a 0x8044000x status on failure, 0 after writing the record.
void func_08B82764(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 flags = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (index >= 8u) {
        give(ctx, 0x80440005u);
        return;
    }
    if (second > 0x01800000u) {
        give(ctx, 0x80440007u);
        return;
    }
    if (call(rt, ctx, 0x08B82B28u, {index, first, second, flags}) != 0u) {
        give(ctx, 0x80440009u);
        return;
    }
    const bool shared = (flags & 0x400u) != 0u;
    if (shared ? first != 0u : first == 0u) {
        give(ctx, 0x80440006u);
        return;
    }
    if (shared ? second != 0u : second == 0u) {
        give(ctx, 0x80440007u);
        return;
    }
    const u32 record = 0x08D73CD4u + index * 0x40u;
    put(rt, record + 0x00u, shared ? 0u : first);
    put(rt, record + 0x04u, shared ? 0u : second);
    put(rt, record + 0x08u, 0x1000u);
    put(rt, record + 0x0Cu, 0x1000u);
    put(rt, record + 0x10u, 0u);
    put(rt, record + 0x14u, 0u);
    put(rt, record + 0x18u, flags);
    put(rt, record + 0x1Cu, 0u);
    put(rt, record + 0x20u, 0u);
    put(rt, record + 0x24u, 0u);
    put(rt, record + 0x28u, 0u);
    put(rt, record + 0x2Cu, 0u);
    put16(rt, record + 0x30u, 0u);
    put16(rt, record + 0x32u, 0u);
    put(rt, record + 0x38u, 0x70u);
    put(rt, record + 0x3Cu, 0u);
    give(ctx, 0u);
}

// When the word at 0x08D72E4C is 1, frees the handle at 0x08D740D8 and the three at 0x08D740EC with 0x08C7ABB8(handle, 1),
// then clears three words; answers 0x80440002 unless it ran, then 0.
void func_08B82FFC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 result = 0x80440002u;
    if (word(rt, 0x08D72E4Cu) == 1u) {
        call(rt, ctx, 0x08C7ABB8u, {word(rt, 0x08D740D8u), 1u});
        const u32 table = 0x08D740ECu;
        call(rt, ctx, 0x08C7ABB8u, {word(rt, table), 1u});
        call(rt, ctx, 0x08C7ABB8u, {word(rt, table + 4u), 1u});
        call(rt, ctx, 0x08C7ABB8u, {word(rt, table + 8u), 1u});
        put(rt, 0x08D740E4u, 0u);
        put(rt, 0x08D72E4Cu, 0u);
        put(rt, 0x08D740E0u, 0u);
        result = 0u;
    }
    give(ctx, result);
}

// Answers 0x80420100 while 0x08D740F8 is 0, 0x80420005 when `address` is 0 or not 64-aligned, else the result of
// 0x08C7B058(0x08D74100, address, size, flags).
void func_08B83C84(Runtime &rt, AllegrexContext &ctx) {
    const u32 address = argument(ctx, 0);
    const u32 size = argument(ctx, 1);
    const u32 flags = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    if (word(rt, 0x08D740F8u) == 0u) {
        give(ctx, 0x80420100u);
        return;
    }
    if (address == 0u || (address & 0x3Fu) != 0u) {
        give(ctx, 0x80420005u);
        return;
    }
    call(rt, ctx, 0x08C7B058u, {0x08D74100u, address, size, flags});
}

// Releases the object at holder+0x14 (checking it is there with 0x08A5BB7C(0x08C97B80)) by tail-calling its vtable +0x18.
void func_08B853DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0x14u);
    u32 target;
    {
        GuestFrame frame(ctx, 0x10u);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C97B80u});
        target = word(rt, word(rt, object) + 0x18u);
    }
    tail_call(ctx, target, {object});
}

// Allocates a string block for `wanted` characters with `old` capacity: doubles old when wanted exceeds it, rounds page-size
// blocks to a page, calls 0x08A5BC20(size + 0xD, 4) and stores the capacity at +4; answers the block.
void func_08B8543C(Runtime &rt, AllegrexContext &ctx) {
    const u32 wanted = argument(ctx, 0);
    const u32 old = argument(ctx, 1);
    constexpr u32 kLimit = 0x3FFFFFFCu;
    GuestFrame frame(ctx, 0x10u);
    if (wanted > kLimit) call(rt, ctx, 0x08B5ADDCu, {0x08C97B8Cu, wanted, old});
    u32 capacity = wanted;
    u32 padded = capacity + 0x1Du;
    if (old < wanted) {
        const u32 doubled = old << 1;
        if (wanted < doubled) capacity = doubled;
        padded = capacity + 0x1Du;
    }
    u32 size = capacity + 0xDu;
    if (padded >= 0x1001u && old < capacity) {
        capacity += 0x1000u - (padded & 0xFFFu);
        size = capacity + 0xDu;
        if (capacity > kLimit) {
            capacity = kLimit;
            size = 0x40000009u;
        }
    }
    const u32 block = call(rt, ctx, 0x08A5BC20u, {size, 4u});
    put(rt, block + 4u, capacity);
    give(ctx, block);
}

// Deleting destructor of `object`: installs the vtable 0x08CB6FE0, releases the 26 pointers object+0xA0..+0x3C and the one at
// +0x38 with 0x08A5B930 when non-zero, calls 0x08A7D4E4(object), then tail-calls 0x08A5BC54(object, 0xA4, 4).
void func_08B85D54(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, object, 0x08CB6FE0u);
        if (object + 0x3Cu != 0u && object + 0x3Cu != object + 0xA4u) {
            for (u32 i = 0u, cursor = object + 0xA0u; i < 0x1Au; ++i, cursor -= 4u) {
                const u32 pointer = word(rt, cursor);
                if (pointer != 0u) call(rt, ctx, guest::object_release_weak, {pointer});
            }
        }
        const u32 last = word(rt, object + 0x38u);
        if (last != 0u) call(rt, ctx, guest::object_release_weak, {last});
        call(rt, ctx, 0x08A7D4E4u, {object});
    }
    tail_call(ctx, 0x08A5BC54u, {object, 0xA4u, 4u});
}

// basic_string::resize(self, size, fill): answers 1 and tail-calls 0x08B86598(self, size - length, fill) when size exceeds
// the length, 0 and tail-calls 0x08B8634C(self, size, length - size, 0) when smaller, else 0.
void func_08B86674(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 size = argument(ctx, 1);
    const u32 fill = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 2))));
    u32 length;
    {
        GuestFrame frame(ctx, 0x10u);
        length = word(rt, word(rt, self) - 0xCu);
        if (size > 0x3FFFFFFCu) call(rt, ctx, 0x08B5ADDCu, {0x08C97C18u, size, length});
    }
    if (length < size) {
        give(ctx, 1u);
        tail_call(ctx, 0x08B86598u, {self, size - length, fill});
        return;
    }
    give(ctx, 0u);
    if (size < length) tail_call(ctx, 0x08B8634Cu, {self, size, length - size, 0u});
}

// Resizes the string embedded at self+0x14 to `size` with fill byte 0 (tail call to 0x08B86674).
void func_08B866FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 size = argument(ctx, 1);
    tail_call(ctx, 0x08B86674u, {argument(ctx, 0) + 0x14u, size, 0u});
}

// Calls virtual slot 0x160 of the object at holder+0x14 (checking it with 0x08A5BB7C(0x08C97DC4)).
void func_08B86CEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0x14u);
    GuestFrame frame(ctx, 0x10u);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C97DC4u});
    call_virtual(rt, ctx, object, 0x160u, {object});
}

// Calls virtual slot 0x164 of the object at holder+0x14 (checking it with 0x08A5BB7C(0x08C97DC4)).
void func_08B86D30(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0x14u);
    GuestFrame frame(ctx, 0x10u);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C97DC4u});
    call_virtual(rt, ctx, object, 0x164u, {object});
}

} // namespace st_08B826A0
} // namespace gt::game

GT_DECOMP(0x08B826A0u, gt::game::st_08B826A0::func_08B826A0, gt::ReturnKind::Word);
GT_DECOMP(0x08B82764u, gt::game::st_08B826A0::func_08B82764, gt::ReturnKind::Word);
GT_DECOMP(0x08B82FFCu, gt::game::st_08B826A0::func_08B82FFC, gt::ReturnKind::Word);
GT_DECOMP(0x08B83C84u, gt::game::st_08B826A0::func_08B83C84, gt::ReturnKind::Word);
GT_DECOMP(0x08B853DCu, gt::game::st_08B826A0::func_08B853DC, gt::ReturnKind::Word);
GT_DECOMP(0x08B8543Cu, gt::game::st_08B826A0::func_08B8543C, gt::ReturnKind::Word);
GT_DECOMP(0x08B85D54u, gt::game::st_08B826A0::func_08B85D54, gt::ReturnKind::Word);
GT_DECOMP(0x08B86674u, gt::game::st_08B826A0::func_08B86674, gt::ReturnKind::Word);
GT_DECOMP(0x08B866FCu, gt::game::st_08B826A0::func_08B866FC, gt::ReturnKind::Word);
GT_DECOMP(0x08B86CECu, gt::game::st_08B826A0::func_08B86CEC, gt::ReturnKind::Word);
GT_DECOMP(0x08B86D30u, gt::game::st_08B826A0::func_08B86D30, gt::ReturnKind::Word);
