// Structured rewrites of functions from 0885F938 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0885F938_r2237 {

using namespace gt::game::structured;

namespace {

// The epilogue's reload: the saved registers come back from their frame slots, which a callee may have rewritten.
static void restore_saved_r2237(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame,
                                std::initializer_list<std::pair<unsigned, u32>> slots) {
    for (const auto &[reg, offset] : slots) ctx.gpr[reg] = word(rt, frame.at(offset));
}

// ra as the last `jal` of a function leaves it, when the epilogue loaded ra before that call.
static void leave_return_address_r2237(AllegrexContext &ctx, u32 address) { ctx.gpr[31] = address; }

} // namespace

// Processes two 0x30-byte records starting at a2 for the object self (a0) and index (a1): applies the count from
// 0x088D698C and, for each accepted record (0x088977D4 != -1), marks it (0x0889715C / 0x088975B4) and hands it to
// 0x0885DF24 with the flag chosen by the signed byte at record +4 of the entry table. Tail-calls 0x088F8A84.
void func_0885F938(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    u32 record = argument(ctx, 2);
    const u32 value = argument(ctx, 3);
    const s32 count_input = signed_of(argument(ctx, 4));
    const u32 first_flag = argument(ctx, 5) & 0xFFu;
    const u32 second_flag = argument(ctx, 6) & 0xFFu;
    const u32 negative = count_input < 0 ? 1u : 0u;
    const u32 count = negative != 0u ? 0u : static_cast<u32>(count_input);
    u32 final_count = 0u;
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x40u);
        const Saved saved(rt, ctx, frame,
                          {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u},
                           {21u, 0x24u}, {22u, 0x28u}, {23u, 0x2Cu}, {30u, 0x30u}, {31u, 0x34u}});
        put(rt, frame.at(4u), value);
        put(rt, frame.at(0u), count);
        u32 entry = self + index * 0x50u + 0x4120u;
        for (u32 i = 0u; i != 2u; ++i) {
            const u32 found = call(rt, ctx, 0x088D698Cu, {word(rt, self + 0x5ACu)});
            const bool positive = signed_of(found) > 0;
            if (positive) call(rt, ctx, 0x08897130u, {record, found});
            // a1 is still `found` (0x088977D4 ignores it) and a0 becomes `record` again
            const u32 state = call(rt, ctx, 0x088977D4u, {record, found});
            if (state != 0xFFFFFFFFu) {
                // a0 is reloaded with `record` in the delay slot; a1 takes first_flag
                call(rt, ctx, 0x0889715Cu, {record, first_flag});
                call(rt, ctx, 0x088975B4u, {record, negative});
                if (call(rt, ctx, 0x088D4D9Cu, {word(rt, self + 0x5ACu) + 4u}) == 1u) {
                    if (index == 2u) call(rt, ctx, 0x088975B4u, {record, 1u});
                }
                const s32 selection = s8_at(rt, entry + 4u);
                u32 flag = second_flag;
                if (selection != -1) flag = u8_at(rt, self + static_cast<u32>(selection) * 0x50u + 0x4138u);
                call(rt, ctx, 0x0885DF24u, {self, index, word(rt, frame.at(4u)), record, i, flag});
            }
            ++entry;
            record += 0x30u;
        }
        final_count = word(rt, frame.at(0u));
        target = word(rt, self + 0x5B4u);
        restore_saved_r2237(rt, ctx, frame,
                            {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u},
                             {21u, 0x24u}, {22u, 0x28u}, {23u, 0x2Cu}, {30u, 0x30u}, {31u, 0x34u}});
    }
    tail_call(ctx, 0x088F8A84u, {target, index, final_count});
}

// a0 = self. If word +0 is set: reads the entries of the object at +0x94 into a stack array, hands each with its two
// companions to 0x08896040, notifies the object (virtual +0x1C), sets byte +0xA0 and returns 1; else returns 0.
void func_08891F04(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const Saved saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u},
                                       {21u, 0x24u}, {22u, 0x28u}, {30u, 0x2Cu}, {31u, 0x30u}});
    const auto restore = [&] {
        restore_saved_r2237(rt, ctx, frame,
                            {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u},
                             {21u, 0x24u}, {22u, 0x28u}, {30u, 0x2Cu}, {31u, 0x30u}});
    };
    if (word(rt, self) == 0u) {
        restore();
        give(ctx, 0u);
        return;
    }
    const u32 count = call(rt, ctx, 0x088F8BACu, {word(rt, self + 0x94u), 0u, 0u});
    const u32 stream = self + 8u;
    call(rt, ctx, 0x0888F53Cu, {stream, word(rt, self), word(rt, self + 4u)});
    const u32 last = u8_at(rt, self + 0x10u) != 0u ? 0u : 0xFFFFFFFFu;
    call(rt, ctx, 0x0888FBF8u,
         {stream, word(rt, self + 0x8Cu), word(rt, self + 0x90u), word(rt, self + 0x94u), word(rt, self + 0x98u),
          word(rt, self + 0x9Cu), count, last});
    // variable-size stack array: the stack stays lowered until the function returns
    GuestFrame array(ctx, (count * 4u + 0x1Eu) & ~0xFu);
    const u32 entries = array.at(0u);
    call(rt, ctx, 0x088F8BACu, {word(rt, self + 0x94u), entries, count});
    if (signed_of(count) > 0) {
        u32 index = 0u;
        do {
            const u32 entry = word(rt, entries + index * 4u);
            const u32 first = call(rt, ctx, 0x08890C5Cu, {stream, index});
            const u32 second = call(rt, ctx, 0x08890B20u, {stream, index});
            call(rt, ctx, 0x08896040u, {entry, first, second});
            ++index;
        } while (index != count);
    }
    const u32 object = word(rt, self + 0x94u);
    call_virtual(rt, ctx, object, 0x1Cu, {object});
    put8(rt, self + 0xA0u, 1u);
    call(rt, ctx, 0x088910B8u, {self + 0x14u});
    restore();
    give(ctx, 1u);
}

// Draws the list item `index` of this with a state chosen from `forced` (low byte of a2) and the object `object`, calls
// 0x0894D9D0 with `record` (t0) passed as the extra argument, then calls 0x088A24D0 and tail-calls 0x088A258C.
void func_088A25A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 forced = argument(ctx, 2) & 0xFFu;
    const u32 object = argument(ctx, 3);
    const u32 first = argument(ctx, 4);
    const u32 second = argument(ctx, 5);
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {21u, 0x14u}, {31u, 0x18u}});
        const auto restore = [&] {
            restore_saved_r2237(rt, ctx, frame,
                                {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {21u, 0x14u}, {31u, 0x18u}});
        };
        u32 state = 0u;
        u32 extra = 0u;
        if (forced != 0u) {
            state = 4u;
            if (object != 0u) extra = call(rt, ctx, 0x088970D4u, {object + 0x20u});
        } else if (object != 0u) {
            if (call_virtual(rt, ctx, object, 0x60u, {object}) != 0u) state = 2u;
            extra = call(rt, ctx, 0x088970D4u, {object + 0x20u});
        }
        const s32 kind = s16_at(rt, word(rt, self + 0x10u) + index * 2u);
        const u32 record = word(rt, self + 0x4Cu) + static_cast<u32>(kind) * 0x690u;
        call(rt, ctx, 0x0894D9D0u, {word(rt, self + 0x54u), index, state, extra, record});
        if (u8_at(rt, self + 0x18u) == 0u) {
            restore();
            return;
        }
        call(rt, ctx, 0x088A24D0u, {word(rt, self + 0x3Cu), index, first});
        if (second == 0u) {
            restore();
            return;
        }
        target = word(rt, self + 0x3Cu);
        restore();
    }
    tail_call(ctx, 0x088A258Cu, {target, first, second});
}

// Fills out[0..3] (two shared pointers, owner, request) from the request {size, name}: allocates size bytes under
// owner into out[0..1] (0x08BE476C), and when name != 0 creates the named text record into out[2..3] (0x08BE449C).
void func_08963814(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kPoolOwner = 0x089624ECu;
    constexpr u32 kAllocate = 0x08BE476Cu;
    constexpr u32 kHolderAt8 = 0x089624F4u;
    constexpr u32 kAllocateText = 0x089625E0u;
    constexpr u32 kOperatorNew = 0x08B62344u;
    constexpr u32 kControlVtable = 0x08CC2FA8u;
    constexpr u32 kFreeText = 0x0896264Cu;
    constexpr u32 kLink = 0x08B8E380u;
    constexpr u32 kCreate = 0x08BE449Cu;
    const u32 out = argument(ctx, 0);
    const u32 owner = argument(ctx, 1);
    const u32 request = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    const Saved saved(rt, ctx, frame,
                      {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {19u, 0x2Cu}, {20u, 0x30u}, {21u, 0x34u}, {31u, 0x38u}});
    const auto restore = [&] {
        restore_saved_r2237(rt, ctx, frame,
                            {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {19u, 0x2Cu}, {20u, 0x30u}, {21u, 0x34u}, {31u, 0x38u}});
    };
    const u32 size = word(rt, request);
    const u32 name = word(rt, request + 4u);
    put(rt, out, 0u);
    put(rt, out + 4u, 0u);
    put(rt, out + 8u, 0u);
    put(rt, out + 12u, 0u);
    if (size != 0u) {
        call(rt, ctx, kPoolOwner, {owner});
        const u32 pool = given(ctx);
        call(rt, ctx, kAllocate, {frame.at(0x10u), pool, size, 0x80u});
        const u32 pointer = word(rt, frame.at(0x10u));
        const u32 holder = word(rt, frame.at(0x14u));
        put(rt, out, pointer);
        give(ctx, pointer);
        if (holder != word(rt, out + 4u)) {
            retain_block(rt, ctx, holder);
            release_block(rt, ctx, word(rt, out + 4u));
            put(rt, out + 4u, holder);
        }
        release_block(rt, ctx, word(rt, frame.at(0x14u)));
    }
    if (name == 0u) {
        restore();
        return;
    }
    call(rt, ctx, kHolderAt8, {owner});
    const u32 holder = given(ctx);
    const u32 owner_base = word(rt, holder);
    if (owner_base == 0u) {
        put(rt, frame.at(0x00u), 0u);
        put(rt, frame.at(0x04u), 0u);
    } else {
        call(rt, ctx, kAllocateText, {owner_base, name, 0x80u});
        const u32 text = given(ctx);
        const u32 base = word(rt, holder);  // read again after the call
        const u32 weak = word(rt, holder + 4u);
        retain_block(rt, ctx, weak);
        put(rt, frame.at(0x00u), text);
        retain_block(rt, ctx, weak);
        retain_block(rt, ctx, weak);
        call(rt, ctx, kOperatorNew, {0x18u});
        const u32 block = given(ctx);
        put(rt, block + 4u, 1u);
        put(rt, block, kControlVtable);
        put(rt, block + 8u, 1u);
        put(rt, block + 12u, text);
        put(rt, block + 16u, base);
        put(rt, block + 20u, weak);
        retain_block(rt, ctx, weak);
        put(rt, frame.at(0x04u), block);
        release_block(rt, ctx, weak);
        give(ctx, word(rt, frame.at(0x04u)));
        if (given(ctx) == 0u) call(rt, ctx, kFreeText, {base, text});
        release_block(rt, ctx, weak);
        call(rt, ctx, kLink, {frame.at(0x04u), text, text});
        release_block(rt, ctx, weak);
    }
    const u32 record_base = word(rt, holder);
    give(ctx, record_base);
    call(rt, ctx, kCreate, {frame.at(0x08u), frame.at(0x00u), name, record_base == 0u ? 0u : record_base + 8u});
    release_block(rt, ctx, word(rt, frame.at(0x04u)));
    give(ctx, word(rt, frame.at(0x08u)));
    const u32 created_holder = word(rt, frame.at(0x0Cu));
    put(rt, out + 8u, word(rt, frame.at(0x08u)));
    if (created_holder != word(rt, out + 12u)) {
        retain_block(rt, ctx, created_holder);
        release_block(rt, ctx, word(rt, out + 12u));
        put(rt, out + 12u, created_holder);
    }
    release_block(rt, ctx, word(rt, frame.at(0x0Cu)));
    restore();
}

// Dispatches on the mode (a1): 0 calls 0x08B77D5C(0); 1 calls the object at *a2's vtable slot 0x3C and passes its
// result to 0x08B77D5C. v0 is 1 unless the last call left another value.
void func_08AA0CAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 1);
    const u32 slot = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    if (mode == 0u) call(rt, ctx, 0x08B77D5Cu, {0u});
    if (mode != 1u) {
        restore_saved_r2237(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        give(ctx, 1u);
        return;
    }
    const u32 object = word(rt, slot);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB28D0u});
    const u32 result = call_virtual(rt, ctx, object, 0x3Cu, {object});
    call(rt, ctx, 0x08B77D5Cu, {result});
    // ra was loaded before the calls on this path, so it ends as the last `jal` set it
    restore_saved_r2237(rt, ctx, frame, {{16u, 0x0u}});
    leave_return_address_r2237(ctx, 0x08AA0D00u);
}

} // namespace st_0885F938_r2237
} // namespace gt::game

GT_DECOMP(0x0885F938u, gt::game::st_0885F938_r2237::func_0885F938, gt::ReturnKind::Word);
GT_DECOMP(0x08891F04u, gt::game::st_0885F938_r2237::func_08891F04, gt::ReturnKind::Word);
GT_DECOMP(0x088A25A8u, gt::game::st_0885F938_r2237::func_088A25A8, gt::ReturnKind::Word);
GT_DECOMP(0x08963814u, gt::game::st_0885F938_r2237::func_08963814, gt::ReturnKind::Word);
GT_DECOMP(0x08AA0CACu, gt::game::st_0885F938_r2237::func_08AA0CAC, gt::ReturnKind::Word);
