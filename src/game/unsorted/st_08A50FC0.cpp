// Structured rewrites of functions from 08A50FC0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A50FC0 {

using namespace gt::game::structured;

// Forwards to 0x08A50F70 with index 0 and priority 0xFFFF (the static ctor/dtor of one script binding).
void func_08A50FC0(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A50F70u, {0u, 0xFFFFu});
}

// Destroys the object at self: takes the heap mutex, releases the two holders at self+0 and self+4, then unlocks.
void func_08A50FCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, guest::heap_lock, {0x08CF6D34u});
        const u32 first = word(rt, self);
        if (first != 0u) call(rt, ctx, 0x08C7AC68u, {first});
        const u32 second = word(rt, self + 4u);
        if (second != 0u) call(rt, ctx, 0x08C7AC68u, {second});
    }
    tail_call(ctx, guest::heap_unlock, {0x08CF6D34u});
}

// Forwards to 0x08A51CCC with index 1 and priority 0xFFFF (the static ctor of one script binding).
void func_08A51D1C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A51CCCu, {1u, 0xFFFFu});
}

// Forwards to 0x08A51FD0 with the global pointer at 0x08CF6D78 (v0 is also loaded with 0x08CF0000 first).
void func_08A520B0(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08A51FD0u, {word(rt, 0x08CF6D78u)});
}

// Forwards to 0x08A5219C with index 1 and priority 0xFFFF (the static ctor of one script binding).
void func_08A521EC(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A5219Cu, {1u, 0xFFFFu});
}

// Forwards to 0x08A52494 with the global pointer at 0x08CF6D94 (v0 is also loaded with 0x08CF0000 first).
void func_08A52574(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08A52494u, {word(rt, 0x08CF6D94u)});
}

// Forwards to 0x08A52868 with index 1 and priority 0xFFFF (the static ctor of one script binding).
void func_08A528B8(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A52868u, {1u, 0xFFFFu});
}

// Forwards to 0x08A52C1C with the global pointer at 0x08CF6DB0 (v0 is also loaded with 0x08CF0000 first).
void func_08A52D30(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08A52C1Cu, {word(rt, 0x08CF6DB0u)});
}

// Forwards to 0x08A530D8 with index 1 and priority 0xFFFF (the static ctor of one script binding).
void func_08A53128(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A530D8u, {1u, 0xFFFFu});
}

// Forwards to 0x08A53D4C with the global pointer at 0x08CF6DCC (v0 is also loaded with 0x08CF0000 first).
void func_08A53EA4(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08A53D4Cu, {word(rt, 0x08CF6DCCu)});
}

// Builds the Ref answered in a0 = result from object (a1) and description (a2): when the flag byte +0x58 of the
// object is set, a buffer (0x08A950D0) is made from the description's data and length and its virtual +0xDC/+0xD8
// pieces fill a new record (0x08A56018) that goes with the object into a wrapper (0x08A57B54, run by 0x08A56974);
// otherwise a Dictionary (0x08A813F4) receives one entry per node of the tree at object+0x3C, each keyed by the
// node's member object and stored through the wrapper's +0xF0 and the dictionary's +0xA0. Returns result (a0).
void func_08A54B50(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x70u);
    const u32 result = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    const u32 description = argument(ctx, 2);
    if (u8_at(rt, object + 0x58u) != 0u) {
        u32 data = word(rt, description + 0x1Cu);
        if (data == 0u) {
            const u32 source = word(rt, description + 0x18u);
            if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF540u});
            data = word(rt, source + 0x0Cu);
        }
        u32 owner = word(rt, description + 0x14u);
        if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF548u});
        const u32 length = call_virtual(rt, ctx, owner, 0x120u, {owner, object, description});
        const u32 buffer = frame.at(0x20u);
        call(rt, ctx, 0x08A950D0u, {buffer, data, length, 0x10u});

        u32 held = word(rt, buffer);
        if (held == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF5F8u});
        const u32 head = call_virtual(rt, ctx, held, 0xDCu, {held, 0u});

        held = word(rt, buffer);
        if (held == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF5F8u});
        const u32 size = call_virtual(rt, ctx, held, 0xD8u, {held});

        const u32 record = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
        call(rt, ctx, 0x08A56018u, {record, head, size, 0u, 0u});
        put(rt, frame.at(4u), record);
        call(rt, ctx, guest::holder_copy_2, {frame.at(0x1Cu), frame.at(4u)});
        put(rt, frame.at(0x14u), object);
        call(rt, ctx, 0x08A52AA8u, {frame.at(0x18u), frame.at(0x14u)});
        call(rt, ctx, 0x08A57B54u, {frame.at(0x10u), frame.at(0x18u), frame.at(0x1Cu), description});
        const u32 wrapper = word(rt, frame.at(0x10u));
        if (wrapper == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF5E0u});
        call(rt, ctx, 0x08A56974u, {wrapper});
        call(rt, ctx, guest::holder_destroy, {frame.at(0x10u)});
        call(rt, ctx, 0x08A76ABCu, {result, buffer});
        call(rt, ctx, guest::holder_destroy, {frame.at(0x18u)});
        call(rt, ctx, guest::holder_destroy, {frame.at(0x1Cu)});
        call(rt, ctx, guest::holder_destroy, {buffer});
        give(ctx, result);
        return;
    }

    const u32 dictionary = frame.at(0x18u);
    call(rt, ctx, 0x08A813F4u, {dictionary});
    const u32 header = object + 0x3Cu;
    u32 node = word(rt, object + 0x44u);
    put(rt, frame.at(0x30u), header);
    if (header != node) {
        const u32 description_tail = description + 0x18u;
        put(rt, frame.at(0x34u), description_tail);
        const u32 key_ref = frame.at(0x1Cu);
        const u32 value_ref = frame.at(0x20u);
        do {
            const u32 entry = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
            call(rt, ctx, 0x08A76ACCu, {entry});
            put(rt, entry, 0x08CB6B88u);
            call(rt, ctx, 0x08A6972Cu, {entry + 0x14u, node + 0x10u});
            put(rt, frame.at(0u), entry);
            call(rt, ctx, 0x08A76AB4u, {frame.at(0x0Cu), frame.at(0u)});
            call(rt, ctx, 0x08A76ABCu, {key_ref, frame.at(0x0Cu)});
            call(rt, ctx, guest::holder_destroy, {frame.at(0x0Cu)});

            u32 member = word(rt, node + 0x14u);
            if (member == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF594u});
            const u32 offset = word(rt, member + 0x10u);
            u32 base = word(rt, description + 0x1Cu);
            if (base == 0u) {
                const u32 source = word(rt, description + 0x18u);
                if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF540u});
                base = word(rt, source + 0x0Cu);
            }
            const u32 address = base + offset;
            member = word(rt, node + 0x14u);
            if (member == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF594u});
            call(rt, ctx, 0x08A57B54u, {frame.at(8u), member + 0x0Cu, word(rt, frame.at(0x34u)), address});

            const u32 wrapper = word(rt, frame.at(8u));
            if (wrapper == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF5E0u});
            call_virtual(rt, ctx, wrapper, 0xF0u, {value_ref, wrapper});
            call(rt, ctx, guest::holder_destroy, {frame.at(8u)});

            const u32 target = word(rt, dictionary);
            if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF604u});
            call_virtual(rt, ctx, target, 0xA0u, {target, key_ref, value_ref});

            node = call(rt, ctx, 0x08B5F16Cu, {node});
            call(rt, ctx, guest::holder_destroy, {value_ref});
            call(rt, ctx, guest::holder_destroy, {key_ref});
        } while (word(rt, frame.at(0x30u)) != node);
    }
    call(rt, ctx, 0x08A76ABCu, {result, dictionary});
    call(rt, ctx, guest::holder_destroy, {dictionary});
    give(ctx, result);
}

// Forwards to 0x08A55184 with index 1 and priority 0xFFFF (the static ctor of one script binding).
void func_08A551D4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A55184u, {1u, 0xFFFFu});
}

} // namespace st_08A50FC0
} // namespace gt::game

GT_DECOMP(0x08A50FC0u, gt::game::st_08A50FC0::func_08A50FC0, gt::ReturnKind::Word);
GT_DECOMP(0x08A50FCCu, gt::game::st_08A50FC0::func_08A50FCC, gt::ReturnKind::Word);
GT_DECOMP(0x08A51D1Cu, gt::game::st_08A50FC0::func_08A51D1C, gt::ReturnKind::Word);
GT_DECOMP(0x08A520B0u, gt::game::st_08A50FC0::func_08A520B0, gt::ReturnKind::Word);
GT_DECOMP(0x08A521ECu, gt::game::st_08A50FC0::func_08A521EC, gt::ReturnKind::Word);
GT_DECOMP(0x08A52574u, gt::game::st_08A50FC0::func_08A52574, gt::ReturnKind::Word);
GT_DECOMP(0x08A528B8u, gt::game::st_08A50FC0::func_08A528B8, gt::ReturnKind::Word);
GT_DECOMP(0x08A52D30u, gt::game::st_08A50FC0::func_08A52D30, gt::ReturnKind::Word);
GT_DECOMP(0x08A53128u, gt::game::st_08A50FC0::func_08A53128, gt::ReturnKind::Word);
GT_DECOMP(0x08A53EA4u, gt::game::st_08A50FC0::func_08A53EA4, gt::ReturnKind::Word);
GT_DECOMP(0x08A54B50u, gt::game::st_08A50FC0::func_08A54B50, gt::ReturnKind::Word);
GT_DECOMP(0x08A551D4u, gt::game::st_08A50FC0::func_08A551D4, gt::ReturnKind::Word);
