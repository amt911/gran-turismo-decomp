// Structured rewrites of functions from 08A63C5C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A63C5C {

using namespace gt::game::structured;

namespace {

// Takes the top entry off the stack of pointers: its virtual +0xC (given the owner) and then +4 run on it.
static void retire_top_entry_811(Runtime &rt, AllegrexContext &ctx, u32 stack, u32 owner) {
    const u32 entry = word(rt, word(rt, stack + 4u) - 4u);
    call_virtual(rt, ctx, entry, 0xCu, {entry, owner});
    call_virtual(rt, ctx, entry, 4u, {entry});
}

// Writes the tag byte at +4 (clearing the upper bits of that word), a byte value at +8 and the vtable at +0.
static void init_byte_value_811(Runtime &rt, AllegrexContext &ctx, u32 tag, u32 vtable) {
    const u32 object = argument(ctx, 0);
    put8(rt, object + 4u, tag);
    const u32 header = word(rt, object + 4u) & 0xFFu;
    put8(rt, object + 8u, argument(ctx, 1));
    put(rt, object + 4u, header);
    put(rt, object, vtable);
    give(ctx, vtable);
}

// Writes the tag byte at +4 (clearing the upper bits of that word), a word at +8 and the vtable at +0.
static void init_word_value_811(Runtime &rt, AllegrexContext &ctx, u32 tag, u32 value, u32 vtable) {
    const u32 object = argument(ctx, 0);
    put8(rt, object + 4u, tag);
    const u32 header = word(rt, object + 4u) & 0xFFu;
    put(rt, object + 8u, value);
    put(rt, object + 4u, header);
    put(rt, object, vtable);
    give(ctx, vtable);
}

} // namespace

// Runs the script of `self` while its stack (at +0x24) is deeper than `limit`: executes items, pops finished entries or
// expands one, as the state at +0x50 selects through a jump table in memory. Returns that state.
void func_08A63C5C(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 state_table = 0x08CFF278u;
    constexpr u32 run_item = 0x08A63CE8u;
    constexpr u32 pop_entry = 0x08A63D90u;
    constexpr u32 drain_entry = 0x08A63DE4u;
    constexpr u32 finish = 0x08A63EF4u;
    const u32 self = argument(ctx, 0);
    const u32 limit = argument(ctx, 1);
    const u32 stack = self + 0x24u;
    GuestFrame frame(ctx, 0x30u);
    const auto deeper = [&] { return limit < static_cast<u32>(signed_of(word(rt, stack + 4u) - word(rt, stack)) >> 2); };
    // Drops the top slot and tells whether the stack is still deeper than the limit.
    const auto drop_top = [&] {
        const u32 end = word(rt, stack + 4u) - 4u;
        const u32 depth = static_cast<u32>(signed_of(end - word(rt, stack)) >> 2);
        put(rt, stack + 4u, end);
        return limit < depth;
    };

    u32 step = finish;
    if (deeper()) {
        if (word(rt, state_table) == 0u) {
            put(rt, state_table + 0xCu, run_item);
            put(rt, state_table, pop_entry);
            put(rt, state_table + 4u, drain_entry);
            put(rt, state_table + 8u, finish);
        }
        call(rt, ctx, 0x08A615D4u, {self, 3u});
        step = run_item;
    }

    while (step != finish) {
        switch (step) {
        case run_item: {
            const u32 guard = word(rt, self + 0x54u);
            if (guard != 0u && call_virtual(rt, ctx, guard, 0x18u, {guard}) != 0u) {
                call(rt, ctx, 0x08A615D4u, {self, 2u});
                step = finish;
                break;
            }
            const u32 cursor = word(rt, self + 0x38u);
            const u32 item = word(rt, cursor);
            const u32 tag = word(rt, item + 4u) >> 8;
            if (tag != 0u) put(rt, self + 0x18u, tag);
            if (u8_at(rt, 0x08CFF20Cu) != 0u && u8_at(rt, self + 0x58u) == 0u) put8(rt, self + 0x58u, 1u);
            put(rt, self + 0x38u, cursor + 4u);
            call_virtual(rt, ctx, item, 0x14u, {item, self, item});
            step = word(rt, state_table + word(rt, self + 0x50u) * 4u);
            break;
        }
        case pop_entry:
            retire_top_entry_811(rt, ctx, stack, self);
            if (drop_top()) {
                call(rt, ctx, 0x08A615D4u, {self, 3u});
                step = run_item;
            } else {
                step = finish;
            }
            break;
        case drain_entry: {
            // Pop entries whose virtual +8 answers non-zero; the first that answers zero gets expanded.
            bool expand = false;
            step = finish;
            do {
                const u32 entry = word(rt, word(rt, self + 0x28u) - 4u);
                if (call_virtual(rt, ctx, entry, 8u, {entry}) == 0u) {
                    expand = true;
                    break;
                }
                retire_top_entry_811(rt, ctx, stack, self);
            } while (drop_top());
            if (!expand) break;

            const u32 child = self + 0x4Cu;
            retire_top_entry_811(rt, ctx, stack, self);
            put(rt, stack + 4u, word(rt, stack + 4u) - 4u);
            call(rt, ctx, 0x08A61584u, {self, child});
            call(rt, ctx, 0x08A76AA0u, {frame.at(0u)});
            const u32 held = word(rt, frame.at(0u));
            if (child != frame.at(0u)) call(rt, ctx, guest::holder_reset, {child, held});
            call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
            if (deeper()) {
                call(rt, ctx, 0x08A615D4u, {self, 3u});
                step = run_item;
            }
            break;
        }
        default:
            rt.unsupported(0x08A63D88u, 0x00600008u, "jr outside the state table");
            return;
        }
    }
    give(ctx, word(rt, self + 0x50u));
}

// Sets the tag byte (a1) and vtable 0x08CD2868 of the object in a0, then continues in 0x08A6972C on object+8 with a2.
void func_08A644FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    put8(rt, object + 4u, argument(ctx, 1));
    const u32 header = word(rt, object + 4u) & 0xFFu;
    put(rt, object, 0x08CD2868u);
    put(rt, object + 4u, header);
    give(ctx, object);
    tail_call(ctx, 0x08A6972Cu, {object + 8u, argument(ctx, 2)});
}

// Sets the tag byte (a1) and vtable 0x08CD2868 of the object in a0, then continues in 0x08A6972C on object+8 with a2.
void func_08A64528(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    put8(rt, object + 4u, argument(ctx, 1));
    const u32 header = word(rt, object + 4u) & 0xFFu;
    put(rt, object, 0x08CD2868u);
    put(rt, object + 4u, header);
    give(ctx, object);
    tail_call(ctx, 0x08A6972Cu, {object + 8u, argument(ctx, 2)});
}

// Constructs the value object in a0: tag 0, the word a1 at +8, vtable 0x08CD2890.
void func_08A64C80(Runtime &rt, AllegrexContext &ctx) {
    init_word_value_811(rt, ctx, 0u, argument(ctx, 1), 0x08CD2890u);
}

// Constructs the value object in a0: tag 0, the word a1 at +8, vtable 0x08CD2890.
void func_08A64CA4(Runtime &rt, AllegrexContext &ctx) {
    init_word_value_811(rt, ctx, 0u, argument(ctx, 1), 0x08CD2890u);
}

// Constructs the value object in a0: tag 9, the float f12 at +8, vtable 0x08CD29F8.
void func_08A65630(Runtime &rt, AllegrexContext &ctx) {
    init_word_value_811(rt, ctx, 9u, bits_of(float_argument(ctx, 0)), 0x08CD29F8u);
}

// Constructs the value object in a0: tag 9, the float f12 at +8, vtable 0x08CD29F8.
void func_08A65658(Runtime &rt, AllegrexContext &ctx) {
    init_word_value_811(rt, ctx, 9u, bits_of(float_argument(ctx, 0)), 0x08CD29F8u);
}

// Sets tag 0x22 and vtable 0x08CD2DE0 of the object in a0, then continues in 0x08A6972C on object+8.
void func_08A66AD0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    put8(rt, object + 4u, 0x22u);
    const u32 header = word(rt, object + 4u) & 0xFFu;
    put(rt, object, 0x08CD2DE0u);
    put(rt, object + 4u, header);
    give(ctx, 0x08CD2DE0u);
    tail_call(ctx, 0x08A6972Cu, {object + 8u, argument(ctx, 1), header});
}

// Constructs the value object in a0: tag 0x41, the byte a1 at +8, vtable 0x08CD35E8.
void func_08A68B2C(Runtime &rt, AllegrexContext &ctx) {
    init_byte_value_811(rt, ctx, 0x41u, 0x08CD35E8u);
}

// Constructs the value object in a0: tag 0x41, the byte a1 at +8, vtable 0x08CD35E8.
void func_08A68B54(Runtime &rt, AllegrexContext &ctx) {
    init_byte_value_811(rt, ctx, 0x41u, 0x08CD35E8u);
}

// Calls 0x08A68DA4 with the fixed arguments 1 and 0xFFFF.
void func_08A68DF4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A68DA4u, {1u, 0xFFFFu});
}

// Calls 0x08A69208 on the object whose pointer is in the global at 0x08CFF304.
void func_08A69330(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08D00000u);
    tail_call(ctx, 0x08A69208u, {word(rt, 0x08CFF304u)});
}

} // namespace st_08A63C5C
} // namespace gt::game

GT_DECOMP(0x08A63C5Cu, gt::game::st_08A63C5C::func_08A63C5C, gt::ReturnKind::Word);
GT_DECOMP(0x08A644FCu, gt::game::st_08A63C5C::func_08A644FC, gt::ReturnKind::Word);
GT_DECOMP(0x08A64528u, gt::game::st_08A63C5C::func_08A64528, gt::ReturnKind::Word);
GT_DECOMP(0x08A64C80u, gt::game::st_08A63C5C::func_08A64C80, gt::ReturnKind::Word);
GT_DECOMP(0x08A64CA4u, gt::game::st_08A63C5C::func_08A64CA4, gt::ReturnKind::Word);
GT_DECOMP(0x08A65630u, gt::game::st_08A63C5C::func_08A65630, gt::ReturnKind::Word);
GT_DECOMP(0x08A65658u, gt::game::st_08A63C5C::func_08A65658, gt::ReturnKind::Word);
GT_DECOMP(0x08A66AD0u, gt::game::st_08A63C5C::func_08A66AD0, gt::ReturnKind::Word);
GT_DECOMP(0x08A68B2Cu, gt::game::st_08A63C5C::func_08A68B2C, gt::ReturnKind::Word);
GT_DECOMP(0x08A68B54u, gt::game::st_08A63C5C::func_08A68B54, gt::ReturnKind::Word);
GT_DECOMP(0x08A68DF4u, gt::game::st_08A63C5C::func_08A68DF4, gt::ReturnKind::Word);
GT_DECOMP(0x08A69330u, gt::game::st_08A63C5C::func_08A69330, gt::ReturnKind::Word);
