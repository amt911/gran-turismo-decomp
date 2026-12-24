// Structured rewrites of functions from 08A62DC8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A62DC8 {

using namespace gt::game::structured;

namespace {

// Drops one reference of the string whose characters start at `data` (header 0xC bytes below, count at data - 4); the shared
// empty string 0x08D74FD0 is left alone. `scratch` is a stack byte handed to the deallocator.
static void release_string_r294(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 header = data - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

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
    put(rt, frame.at(0x64u), holder);
    put(rt, frame.at(0x68u), self_value);
    put(rt, frame.at(0x6Cu), static_cast<u32>(argc));
    put(rt, frame.at(0x70u), argv);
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
        put(rt, vm + 0x34u, taken);
        call(rt, ctx, 0x08A5BA28u, {taken});
    }
    call(rt, ctx, 0x08A61DD4u, {vm, 0u});
    const u32 captures = function() + 0x24u;
    put(rt, frame.at(0x58u), captures);
    {
        const u32 code_a = code_of(word(rt, vm + 0x34u));
        const u32 count = static_cast<u32>(signed_of(word(rt, captures + 4u) - word(rt, captures)) >> 2) * 0xAAAAAAABu;
        const u32 field_18 = word(rt, code_a + 0x18u);
        const u32 code_b = code_of(word(rt, vm + 0x34u));
        const u32 code_c_word = word(rt, vm + 0x34u);
        const u32 code_c_object = word(rt, code_c_word + 0x30u);
        const u32 field_14 = word(rt, code_b + 0x14u);
        const u32 code_c = checked(code_c_object, kCodeMessage);
        const u32 locals = call(rt, ctx, 0x08A72818u, {field_18, count, field_14, word(rt, code_c + 0x10u)});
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
    const auto assign = [&](u32 locals, u32 index, u32 parameter, u32 source, u32 value, u32 scratch) {
        call(rt, ctx, 0x08A76AA0u, {scratch});
        call(rt, ctx, 0x08A84910u, {value, parameter, source, scratch});
        call(rt, ctx, 0x08A729A4u, {locals, index, value});
    };
    const auto bind = [&](u32 parameter, u32 source, u32 value, u32 scratch) {
        const u32 locals = word(rt, vm + 0x3Cu);
        assign(locals, word(rt, parameter + 4u), parameter, source, value, scratch);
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
                // The parameter, the locals and the index are read before the array is made.
                const u32 rest = parameter(last);
                const u32 locals = word(rt, vm + 0x3Cu);
                const u32 index = word(rt, rest + 4u);
                call(rt, ctx, 0x08A98A70u, {frame.at(0xCu)});
                assign(locals, index, rest, frame.at(0xCu), frame.at(0x10u), frame.at(8u));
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

// Appends to the string `out` an escaped copy of the text that `source` (virtual +0xC) hands out: bytes 7..0xD as
// two-character escapes, printable ASCII as is, anything else formatted; returns `out`.
void func_08A6A6F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    call_virtual(rt, ctx, source, 0xCu, {frame.at(4u), source});
    u32 cursor = word(rt, frame.at(4u));
    // The two-character escape of each byte 7..0xD (\a \b \t \n \v \f \r): the strings are stored in the order \a \b \f \n \r \t \v.
    static constexpr u32 kEscapes[7] = {0x08CB04D0u, 0x08CB04D4u, 0x08CB04E4u, 0x08CB04DCu, 0x08CB04E8u, 0x08CB04D8u, 0x08CB04E0u};
    call(rt, ctx, 0x08B85EB8u, {out, 0x08CB04CCu, frame.at(1u)});
    for (; u8_at(rt, cursor) != 0u; ++cursor) {
        const s32 character = s8_at(rt, cursor);
        const u32 escape = static_cast<u32>(character - 7);
        if (escape < 7u) {
            call(rt, ctx, 0x08BEED1Cu, {out, kEscapes[escape], 2u});
        } else if (static_cast<u32>(character - 0x20) < 0x5Fu) {
            u32 data = word(rt, out);
            const u32 header = data - 0xCu;
            const u32 length = word(rt, data - 0xCu) + 1u;
            if (word(rt, header + 4u) < length || s32_at(rt, header + 8u) > 0) {
                call(rt, ctx, 0x08B864ECu, {out, length, header, static_cast<u32>(character)});
                data = word(rt, out);
            }
            put8(rt, data + word(rt, data - 0xCu), static_cast<u32>(character));
            data = word(rt, out);
            put(rt, data - 4u, 0u);
            put(rt, data - 0xCu, length);
            put8(rt, data + length, 0u);
        } else {
            call(rt, ctx, guest::snprintf, {frame.at(8u), 0xAu, 0x08CB04ECu, static_cast<u32>(character)});
            const u32 formatted = call(rt, ctx, guest::strlen, {frame.at(8u)});
            call(rt, ctx, 0x08BEED1Cu, {out, frame.at(8u), formatted});
        }
    }
    call(rt, ctx, 0x08BEED1Cu, {out, 0x08CB04CCu, 1u});
    release_string_r294(rt, ctx, word(rt, frame.at(4u)), frame.at(0u));
    give(ctx, out);
}

} // namespace st_08A62DC8
} // namespace gt::game

GT_DECOMP(0x08A62DC8u, gt::game::st_08A62DC8::func_08A62DC8, gt::ReturnKind::Word);
GT_DECOMP(0x08A6A6F0u, gt::game::st_08A62DC8::func_08A6A6F0, gt::ReturnKind::Word);
