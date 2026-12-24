// Structured rewrites of functions from 08C74A68 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C74A68 {

using namespace gt::game::structured;

// Calls 0x08C7488C(text, end of text, third argument, text) and stores the result in *a0. a1 = C string; when it is null the end is -1.
void func_08C74A68(Runtime &rt, AllegrexContext &ctx) {
    const u32 result_slot = argument(ctx, 0);
    const u32 text = argument(ctx, 1);
    const u32 third = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    u32 end = 0xFFFFFFFFu;
    if (text != 0u) end = text + call(rt, ctx, guest::strlen, {text, end});
    put(rt, result_slot, call(rt, ctx, 0x08C7488Cu, {text, end, third, text}));
}

// Calls 0x08C7488C with the second to fourth arguments (the fourth passed twice) and stores the result in *a0.
void func_08C74ACC(Runtime &rt, AllegrexContext &ctx) {
    const u32 result_slot = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    GuestFrame frame(ctx, 0x10u);
    put(rt, result_slot, call(rt, ctx, 0x08C7488Cu, {first, second, third, third}));
}

// Tail call of 0x08C74B68(string, 0, length, 0): a0 = string object (data pointer at +0, length at data - 0xC).
void func_08C75510(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 data = word(rt, self);
    give(ctx, data);
    tail_call(ctx, 0x08C74B68u, {self, 0u, word(rt, data - 0xCu), 0u});
}

// Address of the character at offset a1 of the string at a0; when the count at data - 4 is not negative, 0x08C75524 is called first.
void func_08C756C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 offset = argument(ctx, 1);
    u32 data = word(rt, self);
    GuestFrame frame(ctx, 0x10u);
    const s32 references = s32_at(rt, data - 4u);
    if (references >= 0) {
        give(ctx, static_cast<u32>(references));
        call(rt, ctx, 0x08C75524u, {self, offset});
        data = word(rt, self);
    }
    give(ctx, data + offset);
}

// Appends the character in a1 to the string at a0 (length at data - 0xC, capacity at data - 8, reference count at data - 4),
// making room with 0x08C75840 when it is too small or shared. Returns the string.
void func_08C75E68(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 character = static_cast<u32>(static_cast<s8>(argument(ctx, 1)));
    GuestFrame frame(ctx, 0x10u);
    u32 data = word(rt, self);
    u32 length = word(rt, data - 0xCu);
    const u32 capacity = word(rt, data - 8u);
    const u32 new_length = length + 1u;
    if (capacity < new_length || s32_at(rt, data - 4u) > 0) {
        call(rt, ctx, 0x08C75840u, {self, new_length, data});
        data = word(rt, self);
        length = word(rt, data - 0xCu);
    }
    put8(rt, data + length, character);
    const u32 buffer = word(rt, self);
    put(rt, buffer - 4u, 0u);
    put(rt, buffer - 0xCu, new_length);
    put8(rt, buffer + new_length, u8_at(rt, 0x08CDBE28u));
    give(ctx, self);
}

// a0 = string object, [a1, a2) = a range of it, a3 = C string: tail call of 0x08C75FF8(string, offset of a1, range length, a3,
// strlen(a3)).
void func_08C76340(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 last = argument(ctx, 2);
    const u32 text = argument(ctx, 3);
    u32 offset, text_length;
    {
        GuestFrame frame(ctx, 0x20u);
        offset = first - word(rt, self);
        text_length = call(rt, ctx, guest::strlen, {text, first, last, text});
    }
    tail_call(ctx, 0x08C75FF8u, {self, offset, last - first, text, text_length});
}

// Constructor at a0 from a C string (a1) followed by the string object a2: sets the vtable, makes room for both lengths with
// 0x08C75840, then 0x08C75AF8 takes the C string and 0x08C75D90 the object. Returns a0.
void func_08C763A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 text = argument(ctx, 1);
    const u32 suffix = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 text_length = call(rt, ctx, guest::strlen, {text});
    put(rt, self, 0x08D77498u + 0xCu);
    const u32 suffix_length = word(rt, word(rt, suffix) - 0xCu);
    call(rt, ctx, 0x08C75840u, {self, text_length + suffix_length});
    call(rt, ctx, 0x08C75AF8u, {self, text, text_length});
    call(rt, ctx, 0x08C75D90u, {self, suffix});
    give(ctx, self);
}

// Constructor at a0 from the character a1 followed by the string object a2: sets the vtable, makes room with 0x08C75840, then
// 0x08C7598C adds the one character and 0x08C75D90 the object. Returns a0.
void func_08C76488(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 character = static_cast<u32>(static_cast<s8>(argument(ctx, 1)));
    const u32 suffix = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    put(rt, self, 0x08D77498u + 0xCu);
    call(rt, ctx, 0x08C75840u, {self, word(rt, word(rt, suffix) - 0xCu) + 1u});
    call(rt, ctx, 0x08C7598Cu, {self, 1u, character});
    call(rt, ctx, 0x08C75D90u, {self, suffix});
    give(ctx, self);
}

// Calls 0x08C765E8 with the second to fourth arguments (the fourth passed twice) and stores the result in *a0.
void func_08C7671C(Runtime &rt, AllegrexContext &ctx) {
    const u32 result_slot = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    GuestFrame frame(ctx, 0x10u);
    put(rt, result_slot, call(rt, ctx, 0x08C765E8u, {first, second, third, third}));
}

// Calls 0x08C76750 with the second to fourth arguments (the fourth passed twice) and stores the result in *a0.
void func_08C7682C(Runtime &rt, AllegrexContext &ctx) {
    const u32 result_slot = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    GuestFrame frame(ctx, 0x10u);
    put(rt, result_slot, call(rt, ctx, 0x08C76750u, {first, second, third, third}));
}

} // namespace st_08C74A68
} // namespace gt::game

GT_DECOMP(0x08C74A68u, gt::game::st_08C74A68::func_08C74A68, gt::ReturnKind::Word);
GT_DECOMP(0x08C74ACCu, gt::game::st_08C74A68::func_08C74ACC, gt::ReturnKind::Word);
GT_DECOMP(0x08C75510u, gt::game::st_08C74A68::func_08C75510, gt::ReturnKind::Word);
GT_DECOMP(0x08C756C4u, gt::game::st_08C74A68::func_08C756C4, gt::ReturnKind::Word);
GT_DECOMP(0x08C75E68u, gt::game::st_08C74A68::func_08C75E68, gt::ReturnKind::Word);
GT_DECOMP(0x08C76340u, gt::game::st_08C74A68::func_08C76340, gt::ReturnKind::Word);
GT_DECOMP(0x08C763A4u, gt::game::st_08C74A68::func_08C763A4, gt::ReturnKind::Word);
GT_DECOMP(0x08C76488u, gt::game::st_08C74A68::func_08C76488, gt::ReturnKind::Word);
GT_DECOMP(0x08C7671Cu, gt::game::st_08C74A68::func_08C7671C, gt::ReturnKind::Word);
GT_DECOMP(0x08C7682Cu, gt::game::st_08C74A68::func_08C7682C, gt::ReturnKind::Word);
