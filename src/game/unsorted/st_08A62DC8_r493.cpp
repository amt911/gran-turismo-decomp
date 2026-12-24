// Structured rewrites of functions from 08A62DC8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A62DC8_r493 {

using namespace gt::game::structured;

// Script VM call: vm = a0, holder = a1 (its word is the function), self_value = a2, argc = a3, argv = t0. Saves the VM state in a
// call frame, binds captures, self and parameters (defaults, or an array for varargs), pushes the frame and returns its index.
void func_08A62DC8(Runtime &rt, AllegrexContext &ctx) {
    const u32 vm = argument(ctx, 0);
    GuestFrame frame(ctx, 0xB0u);
    // The original keeps these in its frame and reads them back each time, so they are read from there here too.
    const u32 holder_slot = frame.at(0x64u);
    const u32 self_slot = frame.at(0x68u);
    const u32 argc_slot = frame.at(0x6Cu);
    const u32 argv_slot = frame.at(0x70u);
    const u32 block_slot = frame.at(0x5Cu);
    const u32 captures_slot = frame.at(0x58u);
    const u32 parameters_slot = frame.at(0x54u);
    const u32 last_slot = frame.at(0x50u);
    const u32 stack_slot = frame.at(0x60u);
    put(rt, holder_slot, argument(ctx, 1));
    put(rt, self_slot, argument(ctx, 2));
    put(rt, argc_slot, argument(ctx, 3));
    put(rt, argv_slot, argument(ctx, 4));
    constexpr u32 kFunctionMessage = 0x08CB02F0u;
    constexpr u32 kCodeMessage = 0x08CB02A4u;
    const auto check = [&](u32 object, u32 message) {
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {message});
    };
    const auto function = [&] {
        const u32 object = word(rt, word(rt, holder_slot));
        check(object, kFunctionMessage);
        return object;
    };
    const auto destroy = [&](u32 slot) { call(rt, ctx, guest::holder_destroy, {slot}); };

    put(rt, block_slot, call(rt, ctx, 0x08A5BC20u, {0x24u, 4u}));
    put(rt, word(rt, block_slot), 0x08CD36C0u);
    {
        const u32 old_30 = word(rt, vm + 0x30u);
        const u32 block = word(rt, block_slot);
        put(rt, block + 4u, old_30);
        put(rt, block + 8u, word(rt, vm + 0x34u));
        put(rt, block + 0xCu, word(rt, vm + 0x38u));
        put(rt, block + 0x10u, word(rt, vm + 0x3Cu));
        const u32 old_48 = word(rt, vm + 0x48u);
        put(rt, block + 0x1Cu, 0x08D74FDCu);
        put(rt, block + 0x14u, old_48);
        put(rt, block + 0x18u, 0x08D74FDCu);
        put(rt, block + 0x20u, word(rt, vm + 0x18u));
    }
    {
        const u32 entry = word(rt, function() + 0x14u);
        put(rt, vm + 0x30u, entry != 0u && word(rt, entry + 4u) != 0u ? entry : 0u);
    }
    {
        const u32 taken = function();
        put(rt, vm + 0x34u, taken);
        call(rt, ctx, 0x08A5BA28u, {taken});
    }
    call(rt, ctx, 0x08A61DD4u, {vm, 0u});
    {
        const u32 object = function();
        u32 owner = word(rt, vm + 0x34u);
        put(rt, captures_slot, object + 0x24u);
        const u32 code_a = word(rt, owner + 0x30u);
        u32 captures = word(rt, captures_slot);
        if (code_a == 0u) {
            call(rt, ctx, 0x08A5BB7Cu, {kCodeMessage});
            owner = word(rt, vm + 0x34u);
            captures = word(rt, captures_slot);
        }
        const u32 begin = word(rt, object + 0x24u);
        const u32 code_b = word(rt, owner + 0x30u);
        const u32 end = word(rt, captures + 4u);
        const u32 field_18 = word(rt, code_a + 0x18u);
        const u32 count = static_cast<u32>(signed_of(end - begin) >> 2) * 0xAAAAAAABu;
        if (code_b == 0u) {
            call(rt, ctx, 0x08A5BB7Cu, {kCodeMessage});
            owner = word(rt, vm + 0x34u);
        }
        const u32 code_c = word(rt, owner + 0x30u);
        const u32 field_14 = word(rt, code_b + 0x14u);
        check(code_c, kCodeMessage);
        const u32 locals = call(rt, ctx, 0x08A72818u, {field_18, count, field_14, word(rt, code_c + 0x10u)});
        const u32 depth = word(rt, vm + 0x40u);
        put(rt, vm + 0x3Cu, locals);
        put(rt, stack_slot, vm + 0x24u);
        put(rt, vm + 0x40u, depth + 1u);
    }
    {
        const u32 end = word(rt, word(rt, stack_slot) + 4u);
        put(rt, vm + 0x48u, static_cast<u32>(signed_of(end - word(rt, vm + 0x24u)) >> 2) + 1u);
        call(rt, ctx, 0x08A76AA0u, {frame.at(0x44u)});
        const u32 value = word(rt, frame.at(0x44u));
        if (vm + 0x4Cu != frame.at(0x44u)) call(rt, ctx, guest::holder_reset, {vm + 0x4Cu, value});
        destroy(frame.at(0x44u));
    }
    // Binds the local `index`: func_08A84910(value, entry, source, scratch) builds what is assigned.
    const auto bind = [&](u32 locals, u32 index, u32 entry, u32 source, u32 value, u32 scratch) {
        call(rt, ctx, 0x08A84910u, {value, entry, source, scratch});
        call(rt, ctx, 0x08A729A4u, {locals, index, value});
    };

    u32 owner = word(rt, vm + 0x34u);
    put(rt, parameters_slot, owner + 0x18u);
    const u32 first_parameter = word(rt, owner + 0x18u);
    const u32 end_parameter = word(rt, owner + 0x18u + 4u);
    if (first_parameter != end_parameter) {
        const s32 count = signed_of(static_cast<u32>(signed_of(end_parameter - first_parameter) >> 2) * 0xAAAAAAABu);
        const s32 argc = s32_at(rt, argc_slot);
        put(rt, last_slot, static_cast<u32>(count - 1));
        const auto varargs = [&] {
            u32 code = word(rt, function() + 0x30u);
            check(code, kCodeMessage);
            return u8_at(rt, code + 0x39u) != 0u;
        };
        if (argc < count) {
            const s32 given_count = s32_at(rt, argc_slot);
            if (given_count > 0) {
                u32 source = word(rt, argv_slot);
                u32 i = 0u;
                do {
                    const u32 locals = word(rt, vm + 0x3Cu);
                    const u32 entry = word(rt, word(rt, parameters_slot)) + i * 12u;
                    ++i;
                    const u32 index = word(rt, entry + 4u);
                    call(rt, ctx, 0x08A76AA0u, {frame.at(0x24u)});
                    bind(locals, index, entry, source, frame.at(0x28u), frame.at(0x24u));
                    destroy(frame.at(0x28u));
                    destroy(frame.at(0x24u));
                    source += 4u;
                } while (word(rt, argc_slot) != i);
            }
            const s32 passed = s32_at(rt, argc_slot);
            const s32 last = s32_at(rt, last_slot);
            if (passed < last) {
                const u32 start = word(rt, argc_slot);
                u32 offset = start * 12u;
                const u32 remaining = static_cast<u32>(last) - start;
                u32 done = 0u;
                do {
                    const u32 locals = word(rt, vm + 0x3Cu);
                    const u32 entry = word(rt, word(rt, parameters_slot)) + offset;
                    ++done;
                    const u32 index = word(rt, entry + 4u);
                    call(rt, ctx, 0x08A76AA0u, {frame.at(0x1Cu)});
                    bind(locals, index, entry, entry + 8u, frame.at(0x20u), frame.at(0x1Cu));
                    destroy(frame.at(0x20u));
                    destroy(frame.at(0x1Cu));
                    offset += 12u;
                } while (remaining != done);
            }
            if (varargs()) {
                const u32 table = word(rt, parameters_slot);
                const u32 rest = word(rt, last_slot);
                const u32 entry = word(rt, table) + rest * 12u;
                const u32 locals = word(rt, vm + 0x3Cu);
                const u32 index = word(rt, entry + 4u);
                call(rt, ctx, 0x08A98A70u, {frame.at(0xCu)});
                call(rt, ctx, 0x08A76AA0u, {frame.at(8u)});
                bind(locals, index, entry, frame.at(0xCu), frame.at(0x10u), frame.at(8u));
                destroy(frame.at(0x10u));
                destroy(frame.at(8u));
                destroy(frame.at(0xCu));
            } else {
                const u32 table = word(rt, parameters_slot);
                const u32 rest = word(rt, last_slot);
                const u32 entry = word(rt, table) + rest * 12u;
                const u32 locals = word(rt, vm + 0x3Cu);
                const u32 index = word(rt, entry + 4u);
                call(rt, ctx, 0x08A76AA0u, {frame.at(0x14u)});
                bind(locals, index, entry, entry + 8u, frame.at(0x18u), frame.at(0x14u));
                destroy(frame.at(0x18u));
                destroy(frame.at(0x14u));
            }
        } else {
            if (s32_at(rt, last_slot) > 0) {
                u32 source = word(rt, argv_slot);
                u32 i = 0u;
                do {
                    const u32 locals = word(rt, vm + 0x3Cu);
                    const u32 entry = word(rt, word(rt, parameters_slot)) + i * 12u;
                    ++i;
                    const u32 index = word(rt, entry + 4u);
                    call(rt, ctx, 0x08A76AA0u, {frame.at(0x3Cu)});
                    bind(locals, index, entry, source, frame.at(0x40u), frame.at(0x3Cu));
                    destroy(frame.at(0x40u));
                    destroy(frame.at(0x3Cu));
                    source += 4u;
                } while (word(rt, last_slot) != i);
            }
            if (varargs()) {
                const u32 last = word(rt, last_slot);
                const u32 extra = word(rt, argc_slot) - last;
                call(rt, ctx, 0x08A98C1Cu, {frame.at(0x48u), extra});
                const u32 skipped = word(rt, last_slot) * 4u;
                if (signed_of(extra) > 0) {
                    u32 source = skipped + word(rt, argv_slot);
                    u32 k = 0u;
                    do {
                        const u32 array = word(rt, frame.at(0x48u));
                        const u32 slot = k * 4u + word(rt, array + 0x14u);
                        ++k;
                        if (source != slot) call(rt, ctx, guest::holder_reset, {slot, word(rt, source)});
                        source += 4u;
                    } while (extra != k);
                }
                const u32 table = word(rt, parameters_slot);
                const u32 rest = word(rt, last_slot);
                const u32 entry = word(rt, table) + (rest * 16u - skipped);
                const u32 locals = word(rt, vm + 0x3Cu);
                const u32 index = word(rt, entry + 4u);
                call(rt, ctx, 0x08A76AA0u, {frame.at(0x2Cu)});
                bind(locals, index, entry, frame.at(0x48u), frame.at(0x30u), frame.at(0x2Cu));
                destroy(frame.at(0x30u));
                destroy(frame.at(0x2Cu));
                destroy(frame.at(0x48u));
            } else {
                const u32 table = word(rt, parameters_slot);
                const u32 rest = word(rt, last_slot);
                const u32 entry = word(rt, table) + rest * 12u;
                const u32 locals = word(rt, vm + 0x3Cu);
                const u32 index = word(rt, entry + 4u);
                call(rt, ctx, 0x08A76AA0u, {frame.at(0x34u)});
                bind(locals, index, entry, word(rt, argv_slot) + rest * 4u, frame.at(0x38u), frame.at(0x34u));
                destroy(frame.at(0x38u));
                destroy(frame.at(0x34u));
            }
        }
        owner = word(rt, vm + 0x34u);
    }
    {
        const u32 code = word(rt, owner + 0x30u);
        const u32 locals = word(rt, vm + 0x3Cu);
        check(code, kCodeMessage);
        const u32 self_index = word(rt, code + 0xCu);
        call(rt, ctx, 0x08A729A4u, {locals, self_index, word(rt, self_slot)});
    }
    {
        const u32 captures = word(rt, captures_slot);
        u32 capture = word(rt, captures);
        const u32 end = word(rt, captures + 4u);
        if (capture != end) {
            const s32 count = signed_of(static_cast<u32>(signed_of(end - capture) >> 2) * 0xAAAAAAABu);
            if (count > 0) {
                u32 offset = 0u;
                u32 done = 0u;
                while (true) {
                    const u32 locals = word(rt, vm + 0x3Cu);
                    const u32 index = word(rt, capture + 4u);
                    call(rt, ctx, 0x08A76AA0u, {frame.at(0u)});
                    bind(locals, index, capture, capture + 8u, frame.at(4u), frame.at(0u));
                    destroy(frame.at(4u));
                    ++done;
                    destroy(frame.at(0u));
                    offset += 12u;
                    if (signed_of(done) == count) break;
                    capture = word(rt, word(rt, captures_slot)) + offset;
                }
            }
        }
    }
    {
        const u32 code = word(rt, word(rt, vm + 0x34u) + 0x30u);
        check(code, kCodeMessage);
        const u32 field_28 = word(rt, code + 0x28u);
        put(rt, frame.at(0x4Cu), word(rt, block_slot));
        put(rt, vm + 0x14u, field_28);
    }
    const u32 stack = word(rt, stack_slot);
    u32 end = word(rt, stack + 4u);
    const u32 begin = word(rt, stack);
    const u32 capacity = word(rt, stack + 8u);
    const s32 index = signed_of(end - begin) >> 2;
    if (end == capacity) {
        call(rt, ctx, 0x08C22ED8u, {stack, end, frame.at(0x4Cu)});
    } else {
        const u32 block = word(rt, block_slot);
        give(ctx, block);
        if (end != 0u) {
            put(rt, end, block);
            end = word(rt, stack + 4u);
        }
        put(rt, word(rt, stack_slot) + 4u, end + 4u);
    }
    call(rt, ctx, 0x08A615D4u, {vm, 3u});
    give(ctx, static_cast<u32>(index));
}

// With a2 == 1: 0x08A82F70 fills the frame slot with a handle; the object *a3 gets its vtable +0x40 method called and
// 0x08A82C24(handle, -, its 64-bit result) follows; the slot is released. Otherwise v0 = 1.
void func_08A82FB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 2);
    const u32 cell = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 scratch = frame.at(0u);
    give(ctx, 1u);
    if (mode == 1u) {
        call(rt, ctx, 0x08A82F70u, {scratch});
        const u32 handle = word(rt, scratch);
        if (handle == 0u) call(rt, ctx, guest::null_object_check, {0x08CB16C0u});
        const u32 object = word(rt, cell);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB168Cu});
        const u32 low = call_virtual(rt, ctx, object, 0x40u, {object});
        const u32 high = given_high(ctx);
        call(rt, ctx, 0x08A82C24u, {handle, 0u, low, high});
        call(rt, ctx, guest::holder_destroy, {scratch});
    }
}

} // namespace st_08A62DC8_r493
} // namespace gt::game

GT_DECOMP(0x08A62DC8u, gt::game::st_08A62DC8_r493::func_08A62DC8, gt::ReturnKind::Word);
GT_DECOMP(0x08A82FB0u, gt::game::st_08A62DC8_r493::func_08A82FB0, gt::ReturnKind::Word);
