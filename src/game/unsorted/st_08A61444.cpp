// Structured rewrites of functions from 08A61444 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A61444 {

using namespace gt::game::structured;

// Builds a 12-byte entry for the object at owner+0x18 (0x08A5BC20(0xC, 4)): 0x08A61BD0 initialises the smart pointer at
// entry+8 from owner, then tail-calls 0x08B5C078(entry, target). owner = a1, target = a0 + 0x18.
void func_08A61444(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0) + 0x18u;
    const u32 owner = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 entry = call(rt, ctx, 0x08A5BC20u, {0xCu, 4u});
    const u32 slot = entry + 8u;
    give(ctx, slot);
    if (slot != 0u) call(rt, ctx, 0x08A61BD0u, {slot, owner});
    give(ctx, slot);
    tail_call(ctx, 0x08B5C078u, {entry, target});
}

// Registration by (selector a0, mode a1): only (1, 0xFFFF) acts, calling 0x08A92114 with the class record and
// tail-calling 0x08B1A8E4(0x08CFF1FC, 0x08A61614, 0). Otherwise returns v0 = 1 and v1 = a1.
void func_08A619FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 selector = argument(ctx, 0);
    const u32 mode = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        give(ctx, 1u);
        give_pair(ctx, 1u, mode);
        if (selector != 1u) return;
        give(ctx, 0xFFFFu);
        if (mode != 0xFFFFu) return;
        call(rt, ctx, 0x08A92114u, {0x08CFF1E0u, 0x08CB0214u, 0x5Cu, 0x08A615E4u, 0x08A62170u, 0x08A61608u});
    }
    tail_call(ctx, 0x08B1A8E4u, {0x08CFF1FCu, 0x08A61614u, 0u});
}

// Appends a 12-byte node {vtable 0x08CD3660, value a1, this[0x3C][0x1C]} to the vector at this+0x24 (0x08C22ED8
// grows it when full), calls 0x08A615D4(this, 3) and returns the number of entries before the append. a0 = this.
void func_08A62D08(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 owner = word(rt, self + 0x3Cu);
    give(ctx, owner);
    const u32 shared = word(rt, owner + 0x1Cu);
    const u32 node = call(rt, ctx, 0x08A5BC20u, {0xCu, 4u});
    put(rt, node + 4u, value);
    put(rt, node, 0x08CD3660u);
    put(rt, node + 8u, shared);
    const u32 vector = self + 0x24u;
    const u32 begin = word(rt, self + 0x24u);
    u32 end = word(rt, vector + 4u);
    const u32 capacity = word(rt, vector + 8u);
    const s32 count = signed_of(end - begin) >> 2;
    put(rt, frame.at(0u), node);
    if (end == capacity) {
        call(rt, ctx, 0x08C22ED8u, {vector, end, frame.at(0u)});
    } else {
        if (end != 0u) {
            put(rt, end, node);
            end = word(rt, vector + 4u);
        }
        put(rt, vector + 4u, end + 4u);
    }
    call(rt, ctx, 0x08A615D4u, {self, 3u});
    give(ctx, static_cast<u32>(count));
}

// Script VM call: vm = a0, holder = a1 (its word is the function), self_value = a2, argc = a3, argv = t0. Saves the
// VM state in a 0x24-byte call frame, sets up the function's code and locals, binds the parameters (or their defaults,
// or an array of the remaining arguments for a varargs function), pushes the frame on vm+0x24, runs 0x08A615D4(vm, 3)
// and returns the frame's index.
void func_08A62DC8(Runtime &rt, AllegrexContext &ctx) {
    const u32 vm = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    const u32 self_value = argument(ctx, 2);
    const s32 argc = signed_of(argument(ctx, 3));
    const u32 argv = argument(ctx, 4);
    GuestFrame frame(ctx, 0xB0u);
    const auto checked = [&](u32 object, u32 message) {
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {message});
        return object;
    };
    constexpr u32 kFunctionMessage = 0x08CB02F0u;
    constexpr u32 kCodeMessage = 0x08CB02A4u;
    const auto function = [&] { return checked(word(rt, holder), kFunctionMessage); };
    const auto code_of = [&](u32 object) { return checked(word(rt, object + 0x30u), kCodeMessage); };
    const u32 saved = call(rt, ctx, 0x08A5BC20u, {0x24u, 4u});
    put(rt, frame.at(0x5Cu), saved);
    put(rt, saved, 0x08CD36C0u);
    put(rt, saved + 4u, word(rt, vm + 0x30u));
    put(rt, saved + 8u, word(rt, vm + 0x34u));
    put(rt, saved + 0xCu, word(rt, vm + 0x38u));
    put(rt, saved + 0x10u, word(rt, vm + 0x3Cu));
    put(rt, saved + 0x14u, word(rt, vm + 0x48u));
    put(rt, saved + 0x18u, 0x08D74FDCu);
    put(rt, saved + 0x1Cu, 0x08D74FDCu);
    put(rt, saved + 0x20u, word(rt, vm + 0x18u));
    {
        const u32 entry = word(rt, function() + 0x14u);
        put(rt, vm + 0x30u, entry != 0u && word(rt, entry + 4u) != 0u ? entry : 0u);
    }
    {
        const u32 taken = function();
        call(rt, ctx, 0x08A5BA28u, {taken});
        put(rt, vm + 0x34u, taken);
    }
    call(rt, ctx, 0x08A61DD4u, {vm, 0u});
    const u32 captures = function() + 0x24u;
    put(rt, frame.at(0x58u), captures);
    {
        const u32 count = static_cast<u32>(signed_of(word(rt, captures + 4u) - word(rt, captures)) >> 2) * 0xAAAAAAABu;
        const u32 code_a = code_of(word(rt, vm + 0x34u));
        const u32 code_b = code_of(word(rt, vm + 0x34u));
        const u32 code_c = code_of(word(rt, vm + 0x34u));
        const u32 locals = call(rt, ctx, 0x08A72818u, {word(rt, code_a + 0x18u), count, word(rt, code_b + 0x14u), word(rt, code_c + 0x10u)});
        put(rt, vm + 0x3Cu, locals);
    }
    put(rt, vm + 0x40u, word(rt, vm + 0x40u) + 1u);
    const u32 stack = vm + 0x24u;
    put(rt, frame.at(0x60u), stack);
    put(rt, vm + 0x48u, static_cast<u32>(signed_of(word(rt, stack + 4u) - word(rt, vm + 0x24u)) >> 2) + 1u);
    call(rt, ctx, 0x08A76AA0u, {frame.at(0x44u)});
    if (vm + 0x4Cu != frame.at(0x44u)) call(rt, ctx, guest::holder_reset, {vm + 0x4Cu, word(rt, frame.at(0x44u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0x44u)});
    // Assigns the local `index` of the parameter's entry the value func_08A84910(parameter, source, scratch) built in
    // `value`.
    const auto bind = [&](u32 parameter, u32 source, u32 value, u32 scratch) {
        const u32 locals = word(rt, vm + 0x3Cu);
        const u32 index = word(rt, parameter + 4u);
        call(rt, ctx, 0x08A76AA0u, {scratch});
        call(rt, ctx, 0x08A84910u, {value, parameter, source, scratch});
        call(rt, ctx, 0x08A729A4u, {locals, index, value});
    };
    const u32 parameters = word(rt, vm + 0x34u) + 0x18u;
    put(rt, frame.at(0x54u), parameters);
    if (word(rt, parameters) != word(rt, parameters + 4u)) {
        const s32 count = signed_of(static_cast<u32>(signed_of(word(rt, parameters + 4u) - word(rt, parameters)) >> 2) * 0xAAAAAAABu);
        const s32 last = count - 1;
        put(rt, frame.at(0x50u), static_cast<u32>(last));
        const auto parameter = [&](s32 i) { return word(rt, parameters) + static_cast<u32>(i) * 12u; };
        const auto varargs = [&] {
            const u32 fn = function();
            return u8_at(rt, checked(word(rt, fn + 0x30u), kCodeMessage) + 0x39u) != 0u;
        };
        if (argc < count) {
            for (s32 i = 0; i < argc; ++i) {
                bind(parameter(i), argv + static_cast<u32>(i) * 4u, frame.at(0x28u), frame.at(0x24u));
                call(rt, ctx, guest::holder_destroy, {frame.at(0x28u)});
                call(rt, ctx, guest::holder_destroy, {frame.at(0x24u)});
            }
            for (s32 i = argc; i < last; ++i) {
                bind(parameter(i), parameter(i) + 8u, frame.at(0x20u), frame.at(0x1Cu));
                call(rt, ctx, guest::holder_destroy, {frame.at(0x20u)});
                call(rt, ctx, guest::holder_destroy, {frame.at(0x1Cu)});
            }
            if (varargs()) {
                call(rt, ctx, 0x08A98A70u, {frame.at(0xCu)});
                bind(parameter(last), frame.at(0xCu), frame.at(0x10u), frame.at(8u));
                call(rt, ctx, guest::holder_destroy, {frame.at(0x10u)});
                call(rt, ctx, guest::holder_destroy, {frame.at(8u)});
                call(rt, ctx, guest::holder_destroy, {frame.at(0xCu)});
            } else {
                bind(parameter(last), parameter(last) + 8u, frame.at(0x18u), frame.at(0x14u));
                call(rt, ctx, guest::holder_destroy, {frame.at(0x18u)});
                call(rt, ctx, guest::holder_destroy, {frame.at(0x14u)});
            }
        } else {
            for (s32 i = 0; i < last; ++i) {
                bind(parameter(i), argv + static_cast<u32>(i) * 4u, frame.at(0x40u), frame.at(0x3Cu));
                call(rt, ctx, guest::holder_destroy, {frame.at(0x40u)});
                call(rt, ctx, guest::holder_destroy, {frame.at(0x3Cu)});
            }
            if (varargs()) {
                const s32 extra = argc - last;
                call(rt, ctx, 0x08A98C1Cu, {frame.at(0x48u), static_cast<u32>(extra)});
                for (s32 k = 0; extra > 0 && k != extra; ++k) {
                    const u32 slot = word(rt, word(rt, frame.at(0x48u)) + 0x14u) + static_cast<u32>(k) * 4u;
                    const u32 source = argv + static_cast<u32>(last) * 4u + static_cast<u32>(k) * 4u;
                    if (source != slot) call(rt, ctx, guest::holder_reset, {slot, word(rt, source)});
                }
                bind(parameter(last), frame.at(0x48u), frame.at(0x30u), frame.at(0x2Cu));
                call(rt, ctx, guest::holder_destroy, {frame.at(0x30u)});
                call(rt, ctx, guest::holder_destroy, {frame.at(0x2Cu)});
                call(rt, ctx, guest::holder_destroy, {frame.at(0x48u)});
            } else {
                bind(parameter(last), argv + static_cast<u32>(last) * 4u, frame.at(0x38u), frame.at(0x34u));
                call(rt, ctx, guest::holder_destroy, {frame.at(0x38u)});
                call(rt, ctx, guest::holder_destroy, {frame.at(0x34u)});
            }
        }
    }
    {
        const u32 locals = word(rt, vm + 0x3Cu);
        const u32 self_index = word(rt, code_of(word(rt, vm + 0x34u)) + 0xCu);
        call(rt, ctx, 0x08A729A4u, {locals, self_index, self_value});
    }
    if (word(rt, captures) != word(rt, captures + 4u)) {
        const s32 count = signed_of(static_cast<u32>(signed_of(word(rt, captures + 4u) - word(rt, captures)) >> 2) * 0xAAAAAAABu);
        for (s32 k = 0; k < count; ++k) {
            const u32 capture = word(rt, captures) + static_cast<u32>(k) * 12u;
            bind(capture, capture + 8u, frame.at(4u), frame.at(0u));
            call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
            call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
        }
    }
    put(rt, vm + 0x14u, word(rt, code_of(word(rt, vm + 0x34u)) + 0x28u));
    put(rt, frame.at(0x4Cu), saved);
    const u32 end = word(rt, stack + 4u);
    const u32 index = static_cast<u32>(signed_of(end - word(rt, stack)) >> 2);
    if (end == word(rt, stack + 8u)) {
        call(rt, ctx, 0x08C22ED8u, {stack, end, frame.at(0x4Cu)});
        give(ctx, index);
    } else {
        if (end != 0u) put(rt, end, saved);
        const u32 next = word(rt, stack + 4u) + 4u;
        give(ctx, next);
        put(rt, stack + 4u, next);
        give(ctx, index);
    }
    call(rt, ctx, 0x08A615D4u, {vm, 3u});
    give(ctx, index);
}

// Destructor: stores vtable 0x08CCB980, releases the objects of the pointer vector at +0x24 from the back (virtual
// +0xC and +4), frees the vector, releases member +0x1C weakly and calls 0x08A780B0(this).
void func_08A6397C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 vector = self + 0x24u;
    put(rt, self, 0x08CCB980u);
    while ((signed_of(word(rt, vector + 4u) - word(rt, self + 0x24u)) >> 2) != 0) {
        const u32 object = word(rt, word(rt, vector + 4u) - 4u);
        call_virtual(rt, ctx, object, 0xCu, {object, self});
        call_virtual(rt, ctx, object, 4u, {object});
        const u32 end = word(rt, vector + 4u) - 4u;
        put(rt, vector + 4u, end);
        give(ctx, end);
    }
    call(rt, ctx, 0x08A72B94u, {word(rt, self + 0x3Cu), self});
    call(rt, ctx, 0x08A5B9ECu, {self + 0x54u});
    call(rt, ctx, 0x08A5B9ECu, {self + 0x4Cu});
    call(rt, ctx, 0x08C1FBC4u, {word(rt, self + 0x24u), word(rt, vector + 4u), frame.at(0u)});
    const u32 begin = word(rt, self + 0x24u);
    const s32 capacity = signed_of(word(rt, vector + 8u) - begin) >> 2;
    if (begin != 0u) call(rt, ctx, 0x08A5BC54u, {begin, static_cast<u32>(capacity) << 2, 4u});
    const u32 member = word(rt, self + 0x1Cu);
    if (member != 0u) call(rt, ctx, 0x08A5B930u, {member});
    call(rt, ctx, 0x08A780B0u, {self});
}

// Runs the script machine set up by 0x08A62DC8 and stepped by 0x08A63F1C (state 2 pushes a new value 0x08A61E3C;
// 1 returns 0x08A6158C's result, 0 returns 0x08A615C4's) and stores the result in the holder `out` (a0), which it
// returns. a1 = machine, a2..t1 = arguments passed to 0x08A62DC8.
void func_08A64008(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 machine = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08A62DC8u, {machine, argument(ctx, 2), argument(ctx, 3), argument(ctx, 4), argument(ctx, 5)});
    call(rt, ctx, 0x08A76AA0u, {out});
    u32 state;
    while (true) {
        state = call(rt, ctx, 0x08A63F1Cu, {machine, 0u});
        if (state == 2u) {
            call(rt, ctx, 0x08A76AA0u, {frame.at(0u)});
            call(rt, ctx, 0x08A61E3Cu, {machine, frame.at(0u)});
            call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
            continue;
        }
        if (state == 1u || state == 0u) break;
    }
    const u32 result = call(rt, ctx, state == 1u ? 0x08A6158Cu : 0x08A615C4u, {machine});
    if (out != result) call(rt, ctx, guest::holder_reset, {out, word(rt, result)});
    give(ctx, out);
}

// Constructor: runs 0x08A644FC(self, 0x1C, second) and stores vtable 0x08CD2CF0 at self+0 (a0 = self, a1 = second).
void func_08A64668(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A644FCu, {self, 0x1Cu, second});
    put(rt, self, 0x08CD2CF0u);
    give(ctx, 0x08CD2CF0u);
}

// One-time setup of the static object at 0x08CFF288 guarded by the byte at 0x08CFF270 (0x08B6441C checks the guard,
// 0x08A64D64 builds, 0x08B64494 takes the guard, 0x08B77B1C registers destructor 0x08A64E14); returns 0x08CFF288.
void func_08A64D88(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 once_flag = 0x08CFF270u;
    const u32 object = 0x08CFF288u;
    if (s8_at(rt, once_flag) == 0) {
        if (call(rt, ctx, 0x08B6441Cu, {once_flag}) == 0u) {
            give(ctx, object);
            return;
        }
        call(rt, ctx, 0x08A64D64u, {object});
        call(rt, ctx, 0x08B64494u, {once_flag});
        call(rt, ctx, 0x08B77B1Cu, {0x08A64E14u});
    }
    give(ctx, object);
}

} // namespace st_08A61444
} // namespace gt::game

GT_DECOMP(0x08A61444u, gt::game::st_08A61444::func_08A61444, gt::ReturnKind::Word);
GT_DECOMP(0x08A619FCu, gt::game::st_08A61444::func_08A619FC, gt::ReturnKind::Word);
GT_DECOMP(0x08A62D08u, gt::game::st_08A61444::func_08A62D08, gt::ReturnKind::Word);
GT_DECOMP(0x08A62DC8u, gt::game::st_08A61444::func_08A62DC8, gt::ReturnKind::Word);
GT_DECOMP(0x08A6397Cu, gt::game::st_08A61444::func_08A6397C, gt::ReturnKind::Word);
GT_DECOMP(0x08A64008u, gt::game::st_08A61444::func_08A64008, gt::ReturnKind::Word);
GT_DECOMP(0x08A64668u, gt::game::st_08A61444::func_08A64668, gt::ReturnKind::Word);
GT_DECOMP(0x08A64D88u, gt::game::st_08A61444::func_08A64D88, gt::ReturnKind::Word);
