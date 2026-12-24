// Structured rewrites of functions from 08B907F8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B907F8 {

using namespace gt::game::structured;

namespace {

// 0x08B04D98 saves the caller's s0 / s1 / s6 deep in its stack, below what later calls overwrite, and the test sees that residue.
// This calls it with the three registers as the original holds them, then gives the caller's values back.
static void call_with_saved_r539(Runtime &rt, AllegrexContext &ctx, u32 function, std::initializer_list<u32> arguments, u32 s0, u32 s1, u32 s6) {
    const u32 caller_s0 = ctx.gpr[16], caller_s1 = ctx.gpr[17], caller_s6 = ctx.gpr[22];
    ctx.gpr[16] = s0;
    ctx.gpr[17] = s1;
    ctx.gpr[22] = s6;
    call(rt, ctx, function, arguments);
    ctx.gpr[16] = caller_s0;
    ctx.gpr[17] = caller_s1;
    ctx.gpr[22] = caller_s6;
}

} // namespace

// Constructor of a large object at `self` (a0): sets its tables and default values, builds its members and registers the
// scheduler sources in the list at +0x4584. v0 is what the last call (0x08B8E998) leaves.
void func_08B907F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    call(rt, ctx, 0x08AD023Cu, {self});
    put(rt, self, 0x08CBF5E8u);
    put(rt, self + 0x64u, 0x08CBF654u);
    put(rt, self + 0x68u, 0x00996000u);
    put(rt, self + 0x6Cu, 0x00065800u);
    put(rt, self + 0x70u, 0x00010000u);
    put(rt, self + 0x74u, 0x80u);
    put(rt, self + 0x78u, 0x000F0000u);
    put(rt, self + 0x8Cu, 0x00020000u);
    put(rt, self + 0x7Cu, 0u);
    put(rt, self + 0x80u, 0u);
    put(rt, self + 0x84u, 0u);
    put(rt, self + 0x88u, 0u);
    put(rt, self + 0x90u, 0u);
    put(rt, self + 0x94u, 0u);
    put(rt, self + 0x98u, 0u);
    put8(rt, self + 0x9Cu, 0u);
    call(rt, ctx, 0x08B22A74u, {self + 0xA0u});
    call(rt, ctx, 0x0892BE4Cu, {self + 0xD8u});
    call(rt, ctx, 0x08B225C8u, {self + 0x340u});
    put(rt, self + 0x5A0u, 0u);
    put(rt, self + 0x5A4u, 0u);
    put8(rt, self + 0x5A8u, 0u);
    put8(rt, self + 0x5A9u, 0u);
    put8(rt, self + 0x5AAu, 0u);
    put(rt, self + 0x5ACu, 0u);
    put(rt, self + 0x5B0u, 0u);
    put(rt, self + 0x5B8u, 0u);
    call(rt, ctx, 0x08896CB0u, {self + 0x5BCu});
    call(rt, ctx, 0x089187BCu, {self + 0x5CCu});
    put(rt, self + 0x5F0u, 0u);
    put(rt, self + 0x5F4u, 0u);
    put(rt, self + 0x5F8u, 0u);
    put(rt, self + 0x5FCu, 0u);
    call(rt, ctx, 0x08893A2Cu, {self + 0x600u});
    for (u32 unit = 0u; unit < 2u; ++unit) call(rt, ctx, 0x0888AC24u, {self + 0x608u + unit * 0x1C38u});
    put(rt, self + 0x3E78u, 0u);
    put(rt, self + 0x3F50u, 0u);
    put(rt, self + 0x3F54u, 0u);
    call(rt, ctx, 0x08865E94u, {self + 0x3F58u});
    call(rt, ctx, 0x08892A7Cu, {self + 0x3F80u});
    call(rt, ctx, 0x08894444u, {self + 0x3F88u});
    call(rt, ctx, 0x08893F7Cu, {self + 0x3F90u});
    put8(rt, self + 0x3FB9u, 1u);
    put(rt, self + 0x3FC8u, 1u);
    put_float(rt, self + 0x3FC4u, 1.0f);
    put_float(rt, self + 0x3FACu, 1.0f);
    put_float(rt, self + 0x3FB0u, 1.0f);
    put_float(rt, self + 0x3FBCu, 1.0f);
    put_float(rt, self + 0x3FC0u, 1.0f);
    put(rt, self + 0x3F98u, 0u);
    put(rt, self + 0x3F9Cu, 0u);
    put(rt, self + 0x3FA0u, 0u);
    put(rt, self + 0x3FA4u, 0u);
    put8(rt, self + 0x3FA8u, 0u);
    put(rt, self + 0x3FB4u, 0u);
    put8(rt, self + 0x3FB8u, 0u);
    put8(rt, self + 0x3FCCu, 0u);
    put(rt, self + 0x3FD0u, 0u);
    put8(rt, self + 0x3FD8u, 0u);
    put8(rt, self + 0x3FD9u, 0u);
    put8(rt, self + 0x3FDAu, 0u);
    put8(rt, self + 0x3FDBu, 0u);
    call_with_saved_r539(rt, ctx, 0x08B04D98u, {self + 0x3FDCu, 0u, 0u, 0u}, self + 0x3FDCu, 0u, self);
    call(rt, ctx, 0x088FA158u, {self + 0x3FE4u, self + 0x3FDCu});
    for (u32 record = 0u; record < 4u; ++record) {
        put(rt, self + 0x3FECu + record * 8u, 0u);
        put(rt, self + 0x3FF0u + record * 8u, 0u);
    }
    put(rt, self + 0x400Cu, 0u);
    put(rt, self + 0x4010u, 0u);
    put8(rt, frame.at(0u), 0u);
    call(rt, ctx, 0x08B8E4E0u, {self + 0x4014u, self + 0x4018u, frame.at(0u)});
    put8(rt, self + 0x4018u, 0u);
    put8(rt, self + 0x4019u, 0u);
    call(rt, ctx, 0x08866388u, {self + 0x401Cu});
    put(rt, self + 0x4274u, 0u);
    put(rt, self + 0x4278u, 0u);
    put(rt, self + 0x4270u, 0u);
    put(rt, self + 0x427Cu, 0u);
    put(rt, self + 0x4280u, 0u);
    put(rt, self + 0x4284u, 0u);
    call(rt, ctx, 0x08B8ED84u, {self + 0x4490u});
    put(rt, self + 0x44A8u, 0u);
    put(rt, self + 0x44A4u, 0u);
    put(rt, self + 0x44A0u, 0u);
    call(rt, ctx, 0x08B8ED84u, {self + 0x44ACu});
    call(rt, ctx, 0x08B8ED84u, {self + 0x44BCu});
    call(rt, ctx, 0x08B8ED84u, {self + 0x44CCu});
    call(rt, ctx, 0x08B907C4u, {self + 0x44DCu});
    call(rt, ctx, 0x08B8ED84u, {self + 0x4508u});
    call(rt, ctx, 0x0890F1B0u, {self + 0x4518u});
    put(rt, self + 0x4524u, 0x08CD70F8u);
    put(rt, self + 0x452Cu, 0u);
    put(rt, self + 0x4530u, 0u);
    put(rt, self + 0x4528u, 0u);
    call(rt, ctx, 0x08B8EA8Cu, {self + 0x4528u, 8u});
    put(rt, self + 0x4534u, 0x08CBF440u);
    call(rt, ctx, 0x08889A14u, {self + 0x4538u, self + 0x4534u});
    put(rt, self + 0x4554u, 0x08CBF4B8u);
    put(rt, self + 0x4558u, 0x08CBF4E8u);
    call(rt, ctx, 0x08888370u, {self + 0x455Cu, self + 0x4554u, self + 0x4558u, self + 0x4540u});
    const u32 list = self + 0x4584u;
    call(rt, ctx, 0x0888A600u, {list});
    put(rt, self + 0x4594u, 0x08CC4250u);
    put(rt, self + 0x4598u, 0x08CC4264u);
    put(rt, self + 0x4590u, 0u);
    put(rt, self + 0x458Cu, 0x08CC4200u);
    put(rt, self + 0x459Cu, 0u);
    put(rt, self + 0x45A0u, 0u);
    call(rt, ctx, 0x088F2AF8u, {self + 0x45A4u});
    call(rt, ctx, 0x088F9970u, {self + 0x45B4u, self + 0x4598u});
    call(rt, ctx, 0x088F2728u, {self + 0x45C4u});
    put(rt, self + 0x45D4u, 0x08CC3660u);
    put(rt, self + 0x45D8u, 0u);
    call(rt, ctx, 0x089170E0u, {self + 0x45DCu, 1u});
    put8(rt, self + 0x4620u, 1u);
    put_float(rt, self + 0x4624u, 52.0f);
    put_float(rt, self + 0x462Cu, float_of(0x3FE38E39u));  // 16/9
    put(rt, self + 0x4658u, 0x08CC6838u);
    put8(rt, self + 0x45F8u, 0u);
    put8(rt, self + 0x45F9u, 0u);
    put8(rt, self + 0x45FAu, 0u);
    put(rt, self + 0x460Cu, 0u);
    put(rt, self + 0x4610u, 0u);
    put(rt, self + 0x4614u, 0u);
    put8(rt, self + 0x4618u, 0u);
    put(rt, self + 0x461Cu, 0u);
    put8(rt, self + 0x4628u, 0u);
    put(rt, self + 0x4630u, 0u);
    put(rt, self + 0x4634u, 0u);
    put(rt, self + 0x4638u, 0u);
    put8(rt, self + 0x463Cu, 0u);
    put(rt, self + 0x4640u, 0u);
    put(rt, self + 0x4644u, 0u);
    put(rt, self + 0x4648u, 0u);
    put(rt, self + 0x464Cu, 0u);
    put8(rt, self + 0x4650u, 0u);
    put8(rt, self + 0x4651u, 0u);
    put8(rt, self + 0x4652u, 0u);
    put8(rt, self + 0x4653u, 0u);
    put8(rt, self + 0x4654u, 0u);
    put(rt, self + 0x465Cu, 0u);
    put(rt, self + 0x4660u, 0u);
    put(rt, self + 0x4664u, 0u);
    put(rt, self + 0x4668u, 0u);
    call(rt, ctx, 0x08B28DCCu, {self + 0x4670u});
    put(rt, self + 0x4658u, 0x08CC6850u);
    put(rt, self + 0x4698u, 0u);
    put(rt, self + 0x469Cu, 0u);
    put(rt, self + 0x46A4u, 0u);
    call(rt, ctx, 0x08889BB4u, {list, self + 0x4594u});
    for (const u32 member : {0x458Cu, 0x4538u, 0x45B4u, 0x45A4u, 0x45C4u}) call(rt, ctx, 0x08889D4Cu, {list, self + member});
    for (const u32 getter : {0x088CBFD4u, 0x088CA548u, 0x088C7F64u, 0x08916474u}) {
        const u32 source = call(rt, ctx, getter);
        call(rt, ctx, 0x08889D4Cu, {list, source});
    }
    call(rt, ctx, guest::memset, {self + 0x4120u, 0u, 0x140u});
    put8(rt, self + 0x45FBu, 0u);
    for (u32 index = 0u; index < 4u; ++index) {
        put(rt, self + 0x4260u + index * 4u, 0u);
        put16(rt, self + 0x3E7Cu + index * 2u, 0u);
        put16(rt, self + 0x3E84u + index * 2u, 0xFFFFFFFFu);
        put8(rt, self + 0x3E8Cu + index, 0u);
    }
    call(rt, ctx, 0x0885DD70u, {self, 4u, 4u, 0xFFFFFFFFu});
    call(rt, ctx, 0x08B8E998u, {self + 0x4270u, 4u});
    call(rt, ctx, 0x08B8E998u, {self + 0x427Cu, 4u});
}

// Inserts `count` copies of the 8-byte value at `value` before `position` of the vector (begin, end, end of storage at +0, +4, +8).
// The tail moves up in place when there is room; otherwise everything goes to a new block and the old one is freed.
void func_08B931BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 value = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    const u32 count_slot = frame.at(0x20u);
    put(rt, count_slot, count);
    if (count == 0u) return;
    const u32 finish = word(rt, vector + 4u);
    const u32 room = static_cast<u32>(signed_of(word(rt, vector + 8u) - finish) >> 3);
    if (room >= count) {
        const u32 value_copy = frame.at(0xCu);
        const u32 value_low = word(rt, value);
        const u32 value_high = word(rt, value + 4u);
        const u32 after = static_cast<u32>(signed_of(finish - position) >> 3);
        put(rt, value_copy, value_low);
        put(rt, value_copy + 4u, value_high);
        if (count < after) {
            call(rt, ctx, 0x08B8E770u, {finish - count * 8u, finish, finish, frame.at(6u)});
            u32 inserted = word(rt, count_slot);
            const u32 tail_start = finish - inserted * 8u;
            const u32 new_finish = word(rt, vector + 4u) + inserted * 8u;
            const s32 moved = signed_of(tail_start - position) >> 3;
            put(rt, vector + 4u, new_finish);
            give(ctx, new_finish);
            u32 from = tail_start;
            u32 to = finish;
            for (s32 i = 0; i < moved; ++i) {
                from -= 8u;
                const u32 low = word(rt, from);
                const u32 high = word(rt, from + 4u);
                to -= 8u;
                put(rt, to, low);
                put(rt, to + 4u, high);
                give(ctx, low);
            }
            // Read again only when the loop ran: its stores are the last thing that may have changed the slot.
            if (moved > 0) inserted = word(rt, count_slot);
            call(rt, ctx, 0x08B92974u, {position, position + inserted * 8u, value_copy});
        } else {
            call(rt, ctx, 0x08B92BF8u, {finish, count - after, value_copy, frame.at(5u)});
            const u32 added = (word(rt, count_slot) - after) * 8u;
            const u32 new_finish = word(rt, vector + 4u) + added;
            put(rt, vector + 4u, new_finish);
            give(ctx, added);
            call(rt, ctx, 0x08B92BC0u, {position, finish, new_finish, frame.at(4u)});
            put(rt, vector + 4u, word(rt, vector + 4u) + after * 8u);
            give(ctx, after * 8u);
            call(rt, ctx, 0x08B92974u, {position, finish, value_copy});
        }
        return;
    }
    const u32 start = word(rt, vector);
    const u32 size = static_cast<u32>(signed_of(finish - start) >> 3);
    const u32 size_slot = frame.at(8u);
    put(rt, size_slot, size);
    if (0x1FFFFFFFu - size < count) call(rt, ctx, 0x08B5ADDCu, {0x08C9F600u});
    // Grow by the larger of the current size and the count.
    const u32 length = size + word(rt, size < count ? count_slot : size_slot);
    u32 bytes = 0u;
    u32 block = 0u;
    u32 old_start = start;
    if (length < size || length != 0u) {
        bytes = length < size ? 0xFFFFFFF8u : length * 8u;
        block = call(rt, ctx, guest::malloc, {bytes});
        old_start = word(rt, vector);
    }
    give(ctx, block);
    const u32 copied = call(rt, ctx, 0x08B92B58u, {old_start, position, block, frame.at(3u)});
    call(rt, ctx, 0x08B92B90u, {copied, word(rt, count_slot), value, frame.at(2u)});
    const u32 inserted_end = word(rt, count_slot) * 8u + copied;
    const u32 new_finish = call(rt, ctx, 0x08B92B58u, {position, word(rt, vector + 4u), inserted_end, frame.at(1u)});
    call(rt, ctx, 0x08B8E584u, {word(rt, vector), word(rt, vector + 4u), frame.at(0u)});
    const u32 old_block = word(rt, vector);
    const u32 storage_end = block + bytes;
    give(ctx, storage_end);
    if (old_block != 0u) {
        call(rt, ctx, guest::free, {old_block});
        give(ctx, storage_end);
    }
    put(rt, vector + 8u, storage_end);
    put(rt, vector + 4u, new_finish);
    put(rt, vector, block);
}

// Allocates a string representation for `length` characters (argument 0), given the old capacity (argument 1): the capacity
// at least doubles when it grows, and large blocks are rounded up to whole pages. Returns the block.
void func_08B93B20(Runtime &rt, AllegrexContext &ctx) {
    u32 length = argument(ctx, 0);
    u32 old_capacity = argument(ctx, 1);
    constexpr u32 max_length = 0x3FFFFFFCu;
    GuestFrame frame(ctx, 0x10u);
    // The call throws. Should it return, the original goes on with the a1 it leaves.
    if (max_length < length) old_capacity = call_full(rt, ctx, 0x08B5ADDCu, {0x08C9F670u}).a1;
    if (old_capacity < length && length < old_capacity * 2u) length = old_capacity * 2u;
    const u32 size = length + 0x1Du;
    u32 request = length + 0xDu;
    if (size >= 0x1001u && old_capacity < length) {
        length += 0x1000u - (size & 0xFFFu);
        request = length + 0xDu;
        if (max_length < length) {
            length = max_length;
            request = 0x40000009u;
        }
    }
    u32 block = 0u;
    give(ctx, 0u);
    if (request != 0u) block = call(rt, ctx, guest::malloc, {request});
    put(rt, block + 4u, length);
}

} // namespace st_08B907F8
} // namespace gt::game

GT_DECOMP(0x08B907F8u, gt::game::st_08B907F8::func_08B907F8, gt::ReturnKind::Word);
GT_DECOMP(0x08B931BCu, gt::game::st_08B907F8::func_08B931BC, gt::ReturnKind::Word);
GT_DECOMP(0x08B93B20u, gt::game::st_08B907F8::func_08B93B20, gt::ReturnKind::Word);
