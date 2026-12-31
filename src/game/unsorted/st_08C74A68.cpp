// Structured rewrites of functions from 08C74A68 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDB.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08C7.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Calls 0x08C7488C(text, end of text, third argument, text) and stores the result in *a0. a1 = C string; when it is null the end is -1.
GT_FUNCTION(0x08C74A68u, construct_string_from_c_string_2, Word, (Game &game, Ptr<u32> result_slot, Ptr<u8> text, u32 third)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    u32 end = 0xFFFFFFFFu;
    if (text != 0u) end = text + gt_libc_strlen(game, text);
    *result_slot = (result = create_string_from_buffer_range(game, text, end));
    return result;
}

// Calls 0x08C7488C with the second to fourth arguments (the fourth passed twice) and stores the result in *a0.
GT_FUNCTION(0x08C74ACCu, func_08C74ACC, Word, (Game &game, Ptr<u32> result_slot, Ptr<u8> first, u32 second, u32 third)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    *result_slot = (result = create_string_from_buffer_range(game, first, second));
    return result;
}

// Tail call of 0x08C74B68(string, 0, length, 0): a0 = string object (data pointer at +0, length at data - 0xC).
GT_FUNCTION(0x08C75510u, func_08C75510, Word, (Game &game, Ptr<Object_08C75510> self)) {
    const u32 data = self->f0;
    return replace_with_gap(game, pointer_cast<Object_08C74B68>(self), 0u, word(game, data - 0xCu), 0u);
}

// Address of the character at offset a1 of the string at a0; when the count at data - 4 is not negative, 0x08C75524 is called first.
GT_FUNCTION(0x08C756C4u, get_mutable_char_address, Word, (Game &game, Ptr<Object_08C756C4> self, u32 offset)) {
    u32 data = self->char_address;
    GT_FRAME(0x10u);
    const s32 references = s32_at(game, data - 4u);
    if (references >= 0) {
        mark_string_unshareable_2(game, pointer_cast<Object_08C75524>(self));
        data = self->char_address;
    }
    return data + offset;
}

// Appends the character in raw_character to the string at a0 (length at data - 0xC, capacity at data - 8, reference count at data - 4),
// making room with 0x08C75840 when it is too small or shared. Returns the string.
GT_FUNCTION(0x08C75E68u, push_back_character_2, Word, (Game &game, Ptr<Object_08C75E68> self, u32 raw_character)) {
    const u32 character = static_cast<u32>(static_cast<s8>(raw_character));
    GT_FRAME(0x10u);
    Ptr<u8> data = self->f0;
    u32 length = word(game, data - 0xCu);
    const u32 capacity = word(game, data - 8u);
    const u32 new_length = length + 1u;
    if (capacity < new_length || s32_at(game, data - 4u) > 0) {
        reserve_string_capacity_2(game, pointer_cast<Object_08C75840>(self), new_length);
        data = self->f0;
        length = word(game, data - 0xCu);
    }
    data[length] = character;
    const Ptr<u8> buffer = self->f0;
    put(game, buffer - 4u, 0u);
    put(game, buffer - 0xCu, new_length);
    buffer[new_length] = g_text_terminator;
    return self;
}

// a0 = string object, [a1, a2) = a range of it, a3 = C string: tail call of 0x08C75FF8(string, offset of a1, range length, a3,
// strlen(a3)).
GT_FUNCTION(0x08C76340u, replace_range_with_c_string, Word, (Game &game, Ptr<u32> self, u32 first, u32 last, u32 text)) {
    u32 offset;
    u32 text_length;
    {
        GT_FRAME(0x20u);
        offset = first - *self;
        text_length = gt_libc_strlen(game, text);
    }
    return replace_characters(game, pointer_cast<Object_08C75FF8>(self), offset, last - first, text, text_length);
}

// Constructor at a0 from a C string (a1) followed by the string object a2: sets the vtable, makes room for both lengths with
// 0x08C75840, then 0x08C75AF8 takes the C string and 0x08C75D90 the object. Returns a0.
GT_FUNCTION(0x08C763A4u, construct_string_c_string_suffix, Word, (Game &game, Ptr<u32> self, u32 text, Ptr<u32> suffix)) {
    GT_FRAME(0x30u);
    const u32 text_length = gt_libc_strlen(game, text);
    *self = table_shared_empty_string;
    const u32 suffix_length = word(game, *suffix - 0xCu);
    reserve_string_capacity_2(game, pointer_cast<Object_08C75840>(self), text_length + suffix_length);
    func_08C75AF8(game, self, text, text_length);
    append_string_object(game, pointer_cast<Object_08C75D90>(self), pointer_cast<Object_08C75D90_1>(suffix));
    return self;
}

// Constructor at a0 from the character raw_character followed by the string object a2: sets the vtable, makes room with 0x08C75840, then
// 0x08C7598C adds the one character and 0x08C75D90 the object. Returns a0.
GT_FUNCTION(0x08C76488u, construct_string_character_suffix, Word, (Game &game, Ptr<u32> self, u32 raw_character, Ptr<u32> suffix)) {
    const u32 character = static_cast<u32>(static_cast<s8>(raw_character));
    GT_FRAME(0x30u);
    *self = table_shared_empty_string;
    reserve_string_capacity_2(game, pointer_cast<Object_08C75840>(self), word(game, *suffix - 0xCu) + 1u);
    func_08C7598C(game, self, 1u, character);
    append_string_object(game, pointer_cast<Object_08C75D90>(self), pointer_cast<Object_08C75D90_1>(suffix));
    return self;
}

// Calls 0x08C765E8 with the second to fourth arguments (the fourth passed twice) and stores the result in *a0.
GT_FUNCTION(0x08C7671Cu, func_08C7671C, Word, (Game &game, Ptr<u32> result_slot, Ptr<u8> first, u32 second, u32 third)) {
    Ptr<Object_0880D054_2> result = 0u;
    GT_FRAME(0x10u);
    put(game, result_slot, (result = construct_string_storage_from_range(game, first, second)));
    return result;
}

// Calls 0x08C76750 with the second to fourth arguments (the fourth passed twice) and stores the result in *a0.
GT_FUNCTION(0x08C7682Cu, func_08C7682C, Word, (Game &game, Ptr<u32> result_slot, Ptr<u8> first, u32 second, u32 third)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    *result_slot = (result = func_08C76750(game, first, second));
    return result;
}

} // namespace gt::game
