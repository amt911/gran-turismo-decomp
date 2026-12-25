// Structured rewrites of functions from 089B7A08 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089B7A08 {

using namespace gt::game::structured;

// Takes a handle for (object, value) from 0x089B5E10 (zero ends it). With byte +0x15A of the object set,
// builds and configures a child item, hands it to the object's virtuals +0x234/+0x230, releases temporaries
// and ends with 0x089B5C4C(object, handle).
void func_089B7A08(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    VisibleRegisters registers(ctx);
    GuestFrame frame(ctx, 0x50u);
    const Saved callers(rt, ctx, frame, {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {19u, 0x2Cu}, {20u, 0x30u},
                                          {21u, 0x34u}, {22u, 0x38u}, {23u, 0x3Cu}, {30u, 0x40u}, {31u, 0x44u}});
    registers.set(3, object);
    registers.set(6, value);
    const u32 handle = call(rt, ctx, 0x089B5E10u, {object, value});
    registers.set(4, handle);
    if (handle == 0u) return;

    if (u8_at(rt, object + 0x15Au) != 0u) {
        const u32 text = frame.at(4u), item = frame.at(8u), name = frame.at(0xCu);
        const u32 holder = frame.at(0x10u), child_slot = frame.at(0x14u);
        registers.set(7, holder);
        registers.set(1, name);
        registers.set(5, 0x08CA0000u);
        call(rt, ctx, 0x08969160u, {holder});
        call(rt, ctx, 0x08A69B3Cu, {name, 0x08CA59BCu});
        call(rt, ctx, 0x08A7BFD0u, {object, holder, name});
        registers.set(0, item);
        call(rt, ctx, 0x08A69D68u, {name});
        registers.set(8, child_slot);
        call(rt, ctx, 0x08A77444u, {item, handle});
        call(rt, ctx, 0x08969244u, {child_slot, item});
        call(rt, ctx, guest::holder_destroy, {item});

        const u32 labelled = word(rt, child_slot);
        registers.set(2, labelled);
        if (labelled == 0u) call(rt, ctx, guest::null_object_check, {0x08CA59E4u});
        const u32 label_table = word(rt, labelled);
        const u32 set_text = word(rt, label_table + 0x108u);
        registers.set(0, text);
        registers.set(1, set_text);
        give(ctx, label_table);
        call(rt, ctx, 0x08B85EB8u, {text, 0x08CA59BCu, frame.at(1u)});
        call(rt, ctx, set_text, {labelled, text});

        const u32 characters = word(rt, text);
        const u32 block = characters - 0xCu;
        registers.set(0, block);
        give(ctx, 0x08D74FD0u);
        if (block != 0x08D74FD0u) {
            if (signed_of(call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu})) <= 0) {
                call(rt, ctx, 0x08B8542Cu, {block, frame.at(0u)});
            }
        }

        auto child_of_slot = [&]() -> u32 {
            const u32 child = word(rt, child_slot);
            registers.set(0, child);
            if (child == 0u) call(rt, ctx, guest::null_object_check, {0x08CA59E4u});
            return child;
        };

        u32 child = child_of_slot();
        put(rt, frame.at(0x1Cu), 0u);
        put(rt, frame.at(0x18u), 0u);
        call(rt, ctx, 0x0896A9C4u, {child, frame.at(0x1Cu), frame.at(0x18u), 0u, 0u});
        child = child_of_slot();
        call(rt, ctx, 0x089687D8u, {child, 0u});
        child = child_of_slot();
        const u32 flags = with_bit_field(word(rt, child + 0xE0u), 0u, 17u, 1u);
        put(rt, child + 0xE0u, flags);
        give(ctx, flags);
        child = child_of_slot();
        call(rt, ctx, 0x0896A824u, {child, 1u});
        child = child_of_slot();
        call(rt, ctx, 0x089663BCu, {child, 1u});

        const u32 pending = word(rt, holder);
        if (pending != 0u) call_virtual(rt, ctx, object, 0x234u, {object, value, pending});
        const u32 table = word(rt, object);
        const u32 set_child = word(rt, table + 0x230u);
        give_pair(ctx, table, set_child);
        call(rt, ctx, set_child, {object, value, word(rt, child_slot), word(rt, object + 0x120u)});
        call(rt, ctx, 0x089B6344u, {word(rt, child_slot)});
        call(rt, ctx, guest::holder_destroy, {child_slot});
        call(rt, ctx, guest::holder_destroy, {holder});
    }
    call(rt, ctx, 0x089B5C4Cu, {object, handle});
}

} // namespace st_089B7A08
} // namespace gt::game

GT_DECOMP(0x089B7A08u, gt::game::st_089B7A08::func_089B7A08, gt::ReturnKind::Word);
