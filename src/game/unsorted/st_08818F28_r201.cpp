// Structured rewrites of functions from 08818F28 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08818F28_r201 {

using namespace gt::game::structured;

namespace {

// `object->vtable[slot / 4](object, second)` that also gives back $a1 as the method leaves it (v0 the method, v1 the table at the call).
static auto method_call_r201(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, u32 second) {
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + slot);
    give_pair(ctx, method, table);
    return call_full(rt, ctx, method, {object, second});
}

} // namespace

// Collects text and values from a record of seven virtual getters (record at a3) and passes them to 0x08818210 with the
// id of a name (a3's list, a2 the count: a2 < 7 returns at once, v0 untouched). Returns what 0x08818210 returns.
void func_08818F28(Runtime &rt, AllegrexContext &ctx) {
    const u32 count = argument(ctx, 2);
    const u32 record = argument(ctx, 3);
    GuestFrame frame(ctx, 0x60u);
    if (signed_of(count) < 7) {
        return;
    }

    // $a1 is handed from each callee to the next one; $a2 is 0 after the test of the count.
    u32 passed = call_full(rt, ctx, 0x08817FCCu, {frame.at(0x18u), argument(ctx, 1), 0u}).a1;
    const u32 name = word(rt, frame.at(0x18u));
    if (name == 0u) passed = call_full(rt, ctx, guest::null_object_check, {0x08C98D6Cu, passed}).a1;
    const GuestResult id = call_full(rt, ctx, 0x08817A54u, {name, passed});
    put(rt, frame.at(0x24u), id.v0);
    passed = call_full(rt, ctx, guest::holder_destroy, {frame.at(0x18u), id.a1}).a1;

    const u32 first = word(rt, record);
    if (first == 0u) passed = call_full(rt, ctx, guest::null_object_check, {0x08C98D34u, passed}).a1;
    const GuestResult first_pair = method_call_r201(rt, ctx, first, 0x50u, passed);
    passed = first_pair.a1;

    const u32 second = word(rt, record + 0x4u);
    if (second == 0u) passed = call_full(rt, ctx, guest::null_object_check, {0x08C98D34u, passed}).a1;
    const GuestResult second_value = method_call_r201(rt, ctx, second, 0x4Cu, passed);
    passed = second_value.a1;
    put(rt, frame.at(0x20u), second_value.v0);

    const u32 third = word(rt, record + 0x8u);
    if (third == 0u) passed = call_full(rt, ctx, guest::null_object_check, {0x08C98D34u, passed}).a1;
    const GuestResult third_pair = method_call_r201(rt, ctx, third, 0x50u, passed);
    passed = third_pair.a1;

    const u32 text_holder = word(rt, record + 0xCu);
    if (text_holder == 0u) call(rt, ctx, guest::null_object_check, {0x08C98D34u, passed});
    const u32 text_table = word(rt, text_holder);
    const u32 text_method = word(rt, text_table + 0xCu);
    give_pair(ctx, text_method, text_table);
    call(rt, ctx, text_method, {frame.at(0x14u), text_holder});
    const GuestResult text_result = call_full(rt, ctx, 0x08B20A54u, {0x08CE2A9Cu, word(rt, frame.at(0x14u)), 0u});
    passed = text_result.a1;
    const u32 text = word(rt, frame.at(0x14u));
    const u32 header = text - 0xCu;
    if (header != 0x08D74FD0u) {
        const GuestResult left = call_full(rt, ctx, 0x08B60804u, {text - 0x4u, 0xFFFFFFFFu});
        passed = left.a1;
        if (signed_of(left.v0) <= 0) passed = call_full(rt, ctx, 0x08B8542Cu, {header, frame.at(0x10u)}).a1;
    }

    const u32 fourth = word(rt, record + 0x10u);
    if (fourth == 0u) passed = call_full(rt, ctx, guest::null_object_check, {0x08C98D34u, passed}).a1;
    const GuestResult fourth_value = method_call_r201(rt, ctx, fourth, 0x44u, passed);
    passed = fourth_value.a1;

    const u32 fifth = word(rt, record + 0x14u);
    u32 fifth_value = 0u;
    if (fifth != 0u) {
        const GuestResult result = method_call_r201(rt, ctx, fifth, 0x44u, passed);
        fifth_value = result.v0;
        passed = result.a1;
    }

    const u32 sixth = word(rt, record + 0x18u);
    if (sixth == 0u) passed = call_full(rt, ctx, guest::null_object_check, {0x08C98D34u, passed}).a1;
    const u32 sixth_value = method_call_r201(rt, ctx, sixth, 0x3Cu, passed).v0;

    const u32 name_id = word(rt, frame.at(0x24u));
    const u32 id_value = word(rt, name_id);
    const u32 flags = word(rt, frame.at(0x20u)) & 0xFFu;
    put(rt, frame.at(0x0u), text_result.v0);
    put(rt, frame.at(0x4u), fourth_value.v0);
    put(rt, frame.at(0x8u), fifth_value);
    put(rt, frame.at(0xCu), sixth_value);
    call(rt, ctx, 0x08818210u, {name_id, id_value, first_pair.v0, first_pair.v1, flags, argument(ctx, 5), third_pair.v0, third_pair.v1});
}

// Unless virtual +0x10C of `self` refuses or there is no target at +0x24, builds a temporary array (self + 0x1C, then the elements of
// the container at +0x28), passes it to the target's virtual +0xCC and frees it. Always returns 1.
void func_0899CB44(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x50u);
    const GuestResult accepted = method_call_r201(rt, ctx, self, 0x10Cu, argument(ctx, 1));
    if (accepted.v0 == 0u || word(rt, self + 0x24u) == 0u) {
        give(ctx, 1u);
        return;
    }
    // $a1 as the last callee (or the asm) left it: the calls that do not set it pass it on.
    u32 passed = accepted.a1;
    const u32 source = self + 0x28u;
    const u32 container = word(rt, source);
    if (container == 0u) call(rt, ctx, guest::null_object_check, {0x08CA483Cu, passed});
    const u32 elements_begin = word(rt, container + 0x14u);
    const u32 elements_end = word(rt, container + 0x18u);
    const s32 elements = signed_of(elements_end - elements_begin) >> 2;
    const u32 count = static_cast<u32>(elements) + 1u;
    const u32 bytes = count * 4u;

    const u32 name = frame.at(4u);
    const u32 begin_slot = frame.at(0x14u);
    const u32 end_slot = frame.at(0x18u);
    const u32 capacity_slot = frame.at(0x1Cu);
    put(rt, begin_slot, 0u);
    put(rt, end_slot, 0u);
    put(rt, capacity_slot, 0u);
    const GuestResult allocation = call_full(rt, ctx, 0x08A5BC20u, {bytes, 4u});
    const u32 block = allocation.v0;
    put(rt, capacity_slot, block + bytes);
    put(rt, begin_slot, block);
    put(rt, end_slot, block);
    call(rt, ctx, 0x08A76AA0u, {name, allocation.a1});
    passed = call_full(rt, ctx, 0x08B85AF4u, {block, count, name, frame.at(1u)}).a1;
    call(rt, ctx, guest::holder_destroy, {name, passed});

    const u32 begin = word(rt, begin_slot);
    const u32 head = frame.at(0xCu);
    const u32 head_source = frame.at(8u);
    const u32 value = word(rt, self + 0x1Cu);
    put(rt, end_slot, bytes + begin);
    put(rt, head_source, value);
    call(rt, ctx, 0x08A76AACu, {head, head_source});
    passed = word(rt, head);
    if (begin != head) passed = call_full(rt, ctx, guest::holder_reset, {begin, passed}).a1;
    passed = call_full(rt, ctx, guest::holder_destroy, {head, passed}).a1;

    for (u32 index = 0u; index < static_cast<u32>(elements); ++index) {
        const u32 current = word(rt, source);
        const u32 to = word(rt, begin_slot) + (index + 1u) * 4u;
        const u32 from = index * 4u + word(rt, current + 0x14u);
        passed = from;
        if (to != from) passed = call_full(rt, ctx, guest::holder_reset, {to, word(rt, from)}).a1;
    }

    const u32 array = frame.at(0x10u);
    passed = call_full(rt, ctx, 0x08A76AA0u, {array, passed}).a1;
    const u32 target = word(rt, self + 0x24u);
    if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CA47D4u, passed});
    const u32 table = word(rt, target);
    const u32 first = word(rt, begin_slot);
    const u32 last = word(rt, end_slot);
    const u32 method = word(rt, table + 0xCCu);
    passed = call_full(rt, ctx, method, {target, array, static_cast<u32>(signed_of(last - first) >> 2), first}).a1;
    call(rt, ctx, guest::holder_destroy, {array, passed});
    const u32 destroy_begin = word(rt, begin_slot);
    const u32 destroy_end = word(rt, end_slot);
    call(rt, ctx, 0x08B856B0u, {destroy_begin, destroy_end, frame.at(0u)});

    const u32 storage = word(rt, begin_slot);
    const s32 capacity = signed_of(word(rt, capacity_slot) - storage) >> 2;
    if (storage != 0u) call(rt, ctx, 0x08A5BC54u, {storage, static_cast<u32>(capacity) * 4u, 4u});
    give(ctx, 1u);
}

// Calls virtual slot 2 (+8) of `self`, then tail-calls virtual slot 5 (+0x14) of the same object; v0 is left as the table.
void func_08B10598(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        call_virtual(rt, ctx, self, 8u, {self});
        const u32 table = word(rt, self);
        give(ctx, table);
        target = word(rt, table + 0x14u);
    }
    tail_call(ctx, target, {self});
}

} // namespace st_08818F28_r201
} // namespace gt::game

GT_DECOMP(0x08818F28u, gt::game::st_08818F28_r201::func_08818F28, gt::ReturnKind::Word);
GT_DECOMP(0x0899CB44u, gt::game::st_08818F28_r201::func_0899CB44, gt::ReturnKind::Word);
GT_DECOMP(0x08B10598u, gt::game::st_08818F28_r201::func_08B10598, gt::ReturnKind::Word);
