// Functions that share the helpers of this file.
#include "gt/globals/08C9C.hpp"
#include "gt/globals/08C9D.hpp"
#include "gt/globals/08CAC.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/0899.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/089B.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/089E.hpp"
#include "gt/types/08A0.hpp"
#include "gt/types/08A1.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

struct StreamSlots {
    u32 value;
    u32 descriptor;
    u32 text;
};

constexpr StreamSlots kByteSlots{1u, 4u, 8u};

// Builds two string temporaries from the same range through `build`, looks each one up with `text_of` and combines the two
// results. Nothing happens for a count of zero or less.
void convert_pair(Game &game, u32 second_argument, u32 count, u32 third_argument, u32 build, u32 message, u32 text_of, u32 combine) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, first_temporary, 4u);
    GT_LOCAL(u32, second_temporary, 0u);
    if (static_cast<s32>(count) <= 0) return;
    call_address(game, build, {address_of(first_temporary), second_argument, count, third_argument});
    u32 object = first_temporary;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 first = call_address(game, text_of, {object}).v0;
    gt_core_holder_destroy(game, &first_temporary);
    call_address(game, build, {address_of(second_temporary), third_argument, count, third_argument});
    object = second_temporary;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 second = call_address(game, text_of, {object}).v0;
    gt_core_holder_destroy(game, &second_temporary);
    call_address(game, combine, {first, second});
}

// Reads a string temporary through the 0x08AB85F0 / 0x08AB856C / 0x08B77BFC chain and, when the object at frame + 0xC holds
// more than nothing, applies `apply` (via 0x088756F0) to a0; the temporary's shared representation is released afterwards.
void apply_text(Game &game, u32 self, u32 text_source, u32 apply) {
    u32 answer = 0u;
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08AB85F0, text, 4u);
    Tokenizer_start(game, &text, text_source);
    const u32 first = Tokenizer_next_word(game, pointer_cast<Object_088755E4_2>(&text));
    const u32 converted = func_08B77BFC(game, first);
    const u32 length = Tokenizer_next_word(game, pointer_cast<Object_088755E4_2>(&text));
    answer = text.count;
    if (static_cast<s32>(answer) > 0) {
        const u32 value = find_by_name_and_qualifier(game, self, 0u, length);
        call_address(game, apply, {self, value, converted});
    }
    const u32 data = text.f0;
    {
        const u32 representation = data - 0xCu;
        if (representation != data_shared_empty_cell) {
            const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) free_memory_3(game, representation);
        }
    }
}

// Pair copy of 0x0892A1F4 / 0x0892A2C0 (they differ only in the two range helpers they call): the range at a1 is split
// first, by `split_low` when its value is below the half of the span from word(a0) to word(a0+4), else by `split_high`;
// then `count` byte pairs are copied from word(a1+4) to word(a0), the count being read again after every pair.
u32 copy_pairs(Game &game, u32 self, u32 range, u32 split_low, u32 split_high) {
    GT_FRAME(0x20u);
    GT_LOCAL(u16, local_0, 0u);
    const u32 begin = word(game, self);
    const u32 end = word(game, self + 4u);
    const u32 value = word(game, range);
    const u32 half = static_cast<u32>(static_cast<s32>((end - begin)) >> 1);
    local_0 = static_cast<u16>(0u);
    if (value < half) {
        const u32 split_position = begin + (value << 1);
        {
            const u32 result = call_address(game, split_low, {self, split_position, end, end}).v0;
        }
    } else {
        const u32 excess_count = value - half;
        const u32 zero_pair = frame.at(0u);
        {
            const u32 result = call_address(game, split_high, {self, end, excess_count, zero_pair}).v0;
        }
    }
    if (word(game, range) != 0u) {
        u32 offset = 0u;
        u32 copied = 0u;
        u32 last_high = 0u;
        do {
            const u32 source = word(game, range + 4u) + offset;
            const u32 destination = word(game, self) + offset;
            const u32 low = u8_at(game, source);
            put8(game, destination, static_cast<u8>(low));
            last_high = u8_at(game, source + 1u);
            put8(game, destination + 1u, static_cast<u8>(last_high));
            copied += 1u;
            offset += 2u;
        } while (copied < word(game, range));
    }
    return 0u;
}

} // namespace

GT_FUNCTION(0x08844828u, MGadgetCondition_deepCopy, Void, (Game &game, u32, u32 second_argument, u32 count, u32 third_argument)) {
    convert_pair(game, second_argument, count, third_argument, 0x088447E8u, text_08C9C948, 0x08844634u, 0x08893C40u);
}

GT_FUNCTION(0x08845910u, MGameCondition_deepCopy, Void, (Game &game, u32, u32 second_argument, u32 count, u32 third_argument)) {
    convert_pair(game, second_argument, count, third_argument, 0x088458D0u, text_08C9CA90, 0x08845798u, 0x08894098u);
}

GT_FUNCTION(0x0884DA48u, MCarDriverParameter_deepCopy, Void, (Game &game, u32, u32 second_argument, u32 count, u32 third_argument)) {
    convert_pair(game, second_argument, count, third_argument, 0x0884D660u, text_08C9D198, 0x0884D3D8u, 0x08897470u);
}

GT_FUNCTION(0x08879354u, apply_text_with_first_handler, Void, (Game &game, Ptr<Object_088756F0> self, u32 text_source)) {
    apply_text(game, self, text_source, 0x088753A0u);
}

// Reads a string temporary, sums its lengths and applies 0x088758FC to self (the apply_text family).
GT_FUNCTION(0x088795B4u, apply_text_with_second_handler, Void, (Game &game, Ptr<Object_088756F0> self, u32 text_source)) {
    apply_text(game, self, text_source, 0x088758FCu);
}

// Copies the byte pairs of a range (see copy_pairs); the callees are 0x08BDDAD8 / 0x08BDDD68.
GT_FUNCTION(0x0892A1F4u, copy_range_byte_pairs, Word, (Game &game, Ptr<Object_0892A1F4> self, Ptr<Object_0892A1F4_1> range)) {
    return copy_pairs(game, self, range, 0x08BDDAD8u, 0x08BDDD68u);
}

GT_FUNCTION(0x089724D8u, mWidget_load_is_mask, Word, (Game &game, Ptr<mWidget> self, Ptr<Object_089724D8_1> source_stream)) {
    constexpr u32 kEmptyRepresentation = &g_empty_string_sentinel;
    GT_FRAME(0x30u);
    {
        const Ptr<Object_089724D8_1> stream = source_stream;
        const u32 descriptor = frame.at(kByteSlots.descriptor);
        const Ptr<Object_089724D8_vtable> vtable = stream->vtable;
        put(game, frame.at(kByteSlots.text), kEmptyRepresentation + 0xCu);
        put(game, frame.at(kByteSlots.text + 4u), 0xFFFFFFFFu);
        put(game, frame.at(kByteSlots.text + 8u), frame.at(kByteSlots.value));
        put(game, descriptor, methods_08CCD9C0);
        call_pointer(game, vtable->callback, {stream, descriptor, vtable});
        const u32 data = word(game, frame.at(kByteSlots.text));
        put(game, descriptor, methods_08CCD990);
        {
            const u32 representation = data - 0xCu;
            if (representation != kEmptyRepresentation) {
                const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
                if (remaining <= 0) String_free_block(game, representation);
            }
        }
    }
    const u32 flags = self->fE0;
    const u32 value = u8_at(game, frame.at(1u));
    self->fE0 = ((flags & ~(1u << 13u)) | ((value & 1u) << 13u));
    return (flags & ~(1u << 13u)) | ((value & 1u) << 13u);
}

GT_FUNCTION(0x08984A40u, MTextSetting_load_alpha_proportional, Word, (Game &game, Ptr<Object_08984A40> self, Ptr<Object_08984A40_1> value)) {
    constexpr u32 kEmptyRepresentation = &g_empty_string_sentinel;
    GT_FRAME(0x30u);
    {
        const Ptr<Object_08984A40_1> stream = value;
        const u32 descriptor = frame.at(kByteSlots.descriptor);
        const Ptr<Object_08984A40_vtable> vtable = stream->method_table;
        put(game, frame.at(kByteSlots.text), kEmptyRepresentation + 0xCu);
        put(game, frame.at(kByteSlots.text + 4u), 0xFFFFFFFFu);
        put(game, frame.at(kByteSlots.text + 8u), frame.at(kByteSlots.value));
        put(game, descriptor, methods_08CCD9C0);
        call_pointer(game, vtable->f8, {stream, descriptor, vtable});
        const u32 data = word(game, frame.at(kByteSlots.text));
        put(game, descriptor, methods_08CCD990);
        {
            const u32 representation = data - 0xCu;
            if (representation != kEmptyRepresentation) {
                const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
                if (remaining <= 0) String_free_block(game, representation);
            }
        }
    }
    const u32 loaded = u8_at(game, frame.at(1u));
    self->fC4 = 1u;
    self->f34 = static_cast<u8>(loaded);
    return 1u;
}

GT_FUNCTION(0x08984BBCu, MTextSetting_load_parse_enable, Word, (Game &game, Ptr<Object_08984BBC> self, Ptr<Object_08984BBC_1> value)) {
    constexpr u32 kEmptyRepresentation = &g_empty_string_sentinel;
    GT_FRAME(0x30u);
    {
        const Ptr<Object_08984BBC_1> stream = value;
        const u32 descriptor = frame.at(kByteSlots.descriptor);
        const Ptr<Object_08984BBC_vtable> vtable = stream->method_table;
        put(game, frame.at(kByteSlots.text), kEmptyRepresentation + 0xCu);
        put(game, frame.at(kByteSlots.text + 4u), 0xFFFFFFFFu);
        put(game, frame.at(kByteSlots.text + 8u), frame.at(kByteSlots.value));
        put(game, descriptor, methods_08CCD9C0);
        call_pointer(game, vtable->load_method, {stream, descriptor, vtable});
        const u32 data = word(game, frame.at(kByteSlots.text));
        put(game, descriptor, methods_08CCD990);
        {
            const u32 representation = data - 0xCu;
            if (representation != kEmptyRepresentation) {
                const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
                if (remaining <= 0) String_free_block(game, representation);
            }
        }
    }
    const u32 loaded = u8_at(game, frame.at(1u));
    self->fC4 = 1u;
    self->fA8 = static_cast<u8>(loaded);
    return 1u;
}

// Reads a byte from the stream value: it goes to self + 0x37, and the byte at self + 0xC4 becomes 1.
GT_FUNCTION(0x08984DE0u, MTextSetting_load_equalized, Word, (Game &game, Ptr<Object_08984DE0> self, Ptr<Object_08984DE0_1> value)) {
    constexpr u32 kEmptyRepresentation = &g_empty_string_sentinel;
    GT_FRAME(0x30u);
    {
        const Ptr<Object_08984DE0_1> stream = value;
        const u32 descriptor = frame.at(kByteSlots.descriptor);
        const Ptr<Object_08984DE0_vtable> vtable = stream->method_table;
        put(game, frame.at(kByteSlots.text), kEmptyRepresentation + 0xCu);
        put(game, frame.at(kByteSlots.text + 4u), 0xFFFFFFFFu);
        put(game, frame.at(kByteSlots.text + 8u), frame.at(kByteSlots.value));
        put(game, descriptor, methods_08CCD9C0);
        call_pointer(game, vtable->load_method, {stream, descriptor, vtable});
        const u32 data = word(game, frame.at(kByteSlots.text));
        put(game, descriptor, methods_08CCD990);
        {
            const u32 representation = data - 0xCu;
            if (representation != kEmptyRepresentation) {
                const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
                if (remaining <= 0) String_free_block(game, representation);
            }
        }
    }
    const u32 loaded = u8_at(game, frame.at(1u));
    self->fC4 = 1u;
    self->f37 = static_cast<u8>(loaded);
    return 1u;
}

// mListBox_load_repeat with other constants:
GT_FUNCTION(0x08999214u, read_second_flag_bit, Word, (Game &game, Ptr<Object_08999214> self, Ptr<Object_08999214_1> source_stream)) {
    constexpr u32 kEmptyRepresentation = &g_empty_string_sentinel;
    GT_FRAME(0x30u);
    {
        const Ptr<Object_08999214_1> stream = source_stream;
        const u32 descriptor = frame.at(kByteSlots.descriptor);
        const Ptr<Object_08999214_vtable> vtable = stream->f0;
        put(game, frame.at(kByteSlots.text), kEmptyRepresentation + 0xCu);
        put(game, frame.at(kByteSlots.text + 4u), 0xFFFFFFFFu);
        put(game, frame.at(kByteSlots.text + 8u), frame.at(kByteSlots.value));
        put(game, descriptor, methods_08CCD9C0);
        call_pointer(game, vtable->method, {stream, descriptor, vtable});
        const u32 data = word(game, frame.at(kByteSlots.text));
        put(game, descriptor, methods_08CCD990);
        {
            const u32 representation = data - 0xCu;
            if (representation != kEmptyRepresentation) {
                const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
                if (remaining <= 0) String_free_block(game, representation);
            }
        }
    }
    const u32 flags = self->flags;
    const u32 value = u8_at(game, frame.at(1u));
    self->flags = ((flags & ~(1u << 1u)) | ((value & 1u) << 1u));
    return (flags & ~(1u << 1u)) | ((value & 1u) << 1u);
}

GT_FUNCTION(0x08999370u, mScrollClip_load_edge_scroll_x, Word, (Game &game, Ptr<mScrollClip> self, Ptr<Object_08999370_1> source_stream)) {
    constexpr u32 kEmptyRepresentation = &g_empty_string_sentinel;
    GT_FRAME(0x30u);
    {
        const Ptr<Object_08999370_1> stream = source_stream;
        const u32 descriptor = frame.at(kByteSlots.descriptor);
        const Ptr<Object_08999370_vtable> vtable = stream->method_table;
        put(game, frame.at(kByteSlots.text), kEmptyRepresentation + 0xCu);
        put(game, frame.at(kByteSlots.text + 4u), 0xFFFFFFFFu);
        put(game, frame.at(kByteSlots.text + 8u), frame.at(kByteSlots.value));
        put(game, descriptor, methods_08CCD9C0);
        call_pointer(game, vtable->method, {stream, descriptor, vtable});
        const u32 data = word(game, frame.at(kByteSlots.text));
        put(game, descriptor, methods_08CCD990);
        {
            const u32 representation = data - 0xCu;
            if (representation != kEmptyRepresentation) {
                const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
                if (remaining <= 0) String_free_block(game, representation);
            }
        }
    }
    const u32 flags = self->flags;
    const u32 value = u8_at(game, frame.at(1u));
    self->flags = ((flags & ~(1u << 0u)) | ((value & 1u) << 0u));
    return (flags & ~(1u << 0u)) | ((value & 1u) << 0u);
}

GT_FUNCTION(0x089A6160u, mRootWindow_load_free_cursor_mode, Word, (Game &game, Ptr<Object_089A6160> self, Ptr<Object_089A6160_1> source_stream)) {
    constexpr u32 kEmptyRepresentation = &g_empty_string_sentinel;
    GT_FRAME(0x30u);
    {
        const Ptr<Object_089A6160_1> stream = source_stream;
        const u32 descriptor = frame.at(kByteSlots.descriptor);
        const Ptr<Object_089A6160_vtable> vtable = stream->method_table;
        put(game, frame.at(kByteSlots.text), kEmptyRepresentation + 0xCu);
        put(game, frame.at(kByteSlots.text + 4u), 0xFFFFFFFFu);
        put(game, frame.at(kByteSlots.text + 8u), frame.at(kByteSlots.value));
        put(game, descriptor, methods_08CCD9C0);
        call_pointer(game, vtable->method, {stream, descriptor, vtable});
        const u32 data = word(game, frame.at(kByteSlots.text));
        put(game, descriptor, methods_08CCD990);
        {
            const u32 representation = data - 0xCu;
            if (representation != kEmptyRepresentation) {
                const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
                if (remaining <= 0) String_free_block(game, representation);
            }
        }
    }
    const u32 flags = self->flags;
    const u32 value = u8_at(game, frame.at(1u));
    self->flags = ((flags & ~(1u << 7u)) | ((value & 1u) << 7u));
    return (flags & ~(1u << 7u)) | ((value & 1u) << 7u);
}

GT_FUNCTION(0x089A62D8u, mRootWindow_load_navigate_slant_move, Word, (Game &game, Ptr<Object_089A62D8> self, Ptr<Object_089A62D8_1> source_stream)) {
    constexpr u32 kEmptyRepresentation = &g_empty_string_sentinel;
    GT_FRAME(0x30u);
    {
        const Ptr<Object_089A62D8_1> stream = source_stream;
        const u32 descriptor = frame.at(kByteSlots.descriptor);
        const Ptr<Object_089A62D8_vtable> vtable = stream->method_table;
        put(game, frame.at(kByteSlots.text), kEmptyRepresentation + 0xCu);
        put(game, frame.at(kByteSlots.text + 4u), 0xFFFFFFFFu);
        put(game, frame.at(kByteSlots.text + 8u), frame.at(kByteSlots.value));
        put(game, descriptor, methods_08CCD9C0);
        call_pointer(game, vtable->method, {stream, descriptor, vtable});
        const u32 data = word(game, frame.at(kByteSlots.text));
        put(game, descriptor, methods_08CCD990);
        {
            const u32 representation = data - 0xCu;
            if (representation != kEmptyRepresentation) {
                const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
                if (remaining <= 0) String_free_block(game, representation);
            }
        }
    }
    const u32 flags = self->flags;
    const u32 value = u8_at(game, frame.at(1u));
    self->flags = ((flags & ~(1u << 5u)) | ((value & 1u) << 5u));
    return (flags & ~(1u << 5u)) | ((value & 1u) << 5u);
}

GT_FUNCTION(0x089BE400u, mNode_load_me_component, Word, (Game &game, Ptr<mNode> self, Ptr<Object_089BE400_1> source_stream)) {
    constexpr u32 kEmptyRepresentation = &g_empty_string_sentinel;
    GT_FRAME(0x30u);
    {
        const Ptr<Object_089BE400_1> stream = source_stream;
        const u32 descriptor = frame.at(kByteSlots.descriptor);
        const Ptr<Object_089BE400_vtable> vtable = stream->f0;
        put(game, frame.at(kByteSlots.text), kEmptyRepresentation + 0xCu);
        put(game, frame.at(kByteSlots.text + 4u), 0xFFFFFFFFu);
        put(game, frame.at(kByteSlots.text + 8u), frame.at(kByteSlots.value));
        put(game, descriptor, methods_08CCD9C0);
        call_pointer(game, vtable->method, {stream, descriptor, vtable});
        const u32 data = word(game, frame.at(kByteSlots.text));
        put(game, descriptor, methods_08CCD990);
        {
            const u32 representation = data - 0xCu;
            if (representation != kEmptyRepresentation) {
                const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
                if (remaining <= 0) String_free_block(game, representation);
            }
        }
    }
    const u32 flags = self->flags;
    const u32 value = u8_at(game, frame.at(1u));
    self->flags = ((flags & ~(1u << 3u)) | ((value & 1u) << 3u));
    return (flags & ~(1u << 3u)) | ((value & 1u) << 3u);
}

// Reads a byte from the stream source_stream into bit 5 of the word at self + 0x14C.
GT_FUNCTION(0x089D3EF0u, mListBox_load_linear_interpolate, Word, (Game &game, Ptr<mListBox> self, Ptr<Object_089D3EF0_1> source_stream)) {
    constexpr u32 kEmptyRepresentation = &g_empty_string_sentinel;
    GT_FRAME(0x30u);
    {
        const Ptr<Object_089D3EF0_1> stream = source_stream;
        const u32 descriptor = frame.at(kByteSlots.descriptor);
        const Ptr<Object_089D3EF0_vtable> vtable = stream->f0;
        put(game, frame.at(kByteSlots.text), kEmptyRepresentation + 0xCu);
        put(game, frame.at(kByteSlots.text + 4u), 0xFFFFFFFFu);
        put(game, frame.at(kByteSlots.text + 8u), frame.at(kByteSlots.value));
        put(game, descriptor, methods_08CCD9C0);
        call_pointer(game, vtable->method, {stream, descriptor, vtable});
        const u32 data = word(game, frame.at(kByteSlots.text));
        put(game, descriptor, methods_08CCD990);
        {
            const u32 representation = data - 0xCu;
            if (representation != kEmptyRepresentation) {
                const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
                if (remaining <= 0) String_free_block(game, representation);
            }
        }
    }
    const u32 flags = self->flags;
    const u32 value = u8_at(game, frame.at(1u));
    self->flags = ((flags & ~(1u << 5u)) | ((value & 1u) << 5u));
    return (flags & ~(1u << 5u)) | ((value & 1u) << 5u);
}

GT_FUNCTION(0x089D3FACu, mListBox_load_adjust_scale, Word, (Game &game, Ptr<mListBox> self, Ptr<Object_089D3FAC_1> source_stream)) {
    constexpr u32 kEmptyRepresentation = &g_empty_string_sentinel;
    GT_FRAME(0x30u);
    {
        const Ptr<Object_089D3FAC_1> stream = source_stream;
        const u32 descriptor = frame.at(kByteSlots.descriptor);
        const Ptr<Object_089D3FAC_vtable> vtable = stream->method_table;
        put(game, frame.at(kByteSlots.text), kEmptyRepresentation + 0xCu);
        put(game, frame.at(kByteSlots.text + 4u), 0xFFFFFFFFu);
        put(game, frame.at(kByteSlots.text + 8u), frame.at(kByteSlots.value));
        put(game, descriptor, methods_08CCD9C0);
        call_pointer(game, vtable->method, {stream, descriptor, vtable});
        const u32 data = word(game, frame.at(kByteSlots.text));
        put(game, descriptor, methods_08CCD990);
        {
            const u32 representation = data - 0xCu;
            if (representation != kEmptyRepresentation) {
                const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
                if (remaining <= 0) String_free_block(game, representation);
            }
        }
    }
    const u32 flags = self->flags;
    const u32 value = u8_at(game, frame.at(1u));
    self->flags = ((flags & ~(1u << 4u)) | ((value & 1u) << 4u));
    return (flags & ~(1u << 4u)) | ((value & 1u) << 4u);
}

GT_FUNCTION(0x089D41E0u, mListBox_load_repeat, Word, (Game &game, Ptr<mListBox> self, Ptr<Object_089D41E0_1> source_stream)) {
    constexpr u32 kEmptyRepresentation = &g_empty_string_sentinel;
    GT_FRAME(0x30u);
    {
        const Ptr<Object_089D41E0_1> stream = source_stream;
        const u32 descriptor = frame.at(kByteSlots.descriptor);
        const Ptr<Object_089D41E0_vtable> vtable = stream->method_table;
        put(game, frame.at(kByteSlots.text), kEmptyRepresentation + 0xCu);
        put(game, frame.at(kByteSlots.text + 4u), 0xFFFFFFFFu);
        put(game, frame.at(kByteSlots.text + 8u), frame.at(kByteSlots.value));
        put(game, descriptor, methods_08CCD9C0);
        call_pointer(game, vtable->method, {stream, descriptor, vtable});
        const u32 data = word(game, frame.at(kByteSlots.text));
        put(game, descriptor, methods_08CCD990);
        {
            const u32 representation = data - 0xCu;
            if (representation != kEmptyRepresentation) {
                const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
                if (remaining <= 0) String_free_block(game, representation);
            }
        }
    }
    const u32 flags = self->flags;
    const u32 value = u8_at(game, frame.at(1u));
    self->flags = ((flags & ~(1u << 1u)) | ((value & 1u) << 1u));
    return (flags & ~(1u << 1u)) | ((value & 1u) << 1u);
}

GT_FUNCTION(0x089D44ECu, mListBox_load_keep_alignment, Word, (Game &game, Ptr<mListBox> self, Ptr<Object_089D44EC_1> source_stream)) {
    constexpr u32 kEmptyRepresentation = &g_empty_string_sentinel;
    GT_FRAME(0x30u);
    {
        const Ptr<Object_089D44EC_1> stream = source_stream;
        const u32 descriptor = frame.at(kByteSlots.descriptor);
        const Ptr<Object_089D44EC_vtable> vtable = stream->method_table;
        put(game, frame.at(kByteSlots.text), kEmptyRepresentation + 0xCu);
        put(game, frame.at(kByteSlots.text + 4u), 0xFFFFFFFFu);
        put(game, frame.at(kByteSlots.text + 8u), frame.at(kByteSlots.value));
        put(game, descriptor, methods_08CCD9C0);
        call_pointer(game, vtable->method, {stream, descriptor, vtable});
        const u32 data = word(game, frame.at(kByteSlots.text));
        put(game, descriptor, methods_08CCD990);
        {
            const u32 representation = data - 0xCu;
            if (representation != kEmptyRepresentation) {
                const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
                if (remaining <= 0) String_free_block(game, representation);
            }
        }
    }
    const u32 flags = self->flags;
    const u32 value = u8_at(game, frame.at(1u));
    self->flags = ((flags & ~(1u << 3u)) | ((value & 1u) << 3u));
    return (flags & ~(1u << 3u)) | ((value & 1u) << 3u);
}

// Reads a byte from the stream source_stream into bit 2 of the word at self + 0x140 (the flag setter family).
GT_FUNCTION(0x089DF454u, mImageShape_load_from_disk, Word, (Game &game, Ptr<mImageShape> self, Ptr<Object_089DF454_1> source_stream)) {
    constexpr u32 kEmptyRepresentation = &g_empty_string_sentinel;
    GT_FRAME(0x30u);
    {
        const Ptr<Object_089DF454_1> stream = source_stream;
        const u32 descriptor = frame.at(kByteSlots.descriptor);
        const Ptr<Object_089DF454_vtable> vtable = stream->method_table;
        put(game, frame.at(kByteSlots.text), kEmptyRepresentation + 0xCu);
        put(game, frame.at(kByteSlots.text + 4u), 0xFFFFFFFFu);
        put(game, frame.at(kByteSlots.text + 8u), frame.at(kByteSlots.value));
        put(game, descriptor, methods_08CCD9C0);
        call_pointer(game, vtable->f8, {stream, descriptor, vtable});
        const u32 data = word(game, frame.at(kByteSlots.text));
        put(game, descriptor, methods_08CCD990);
        {
            const u32 representation = data - 0xCu;
            if (representation != kEmptyRepresentation) {
                const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
                if (remaining <= 0) String_free_block(game, representation);
            }
        }
    }
    const u32 flags = self->render_flags;
    const u32 value = u8_at(game, frame.at(1u));
    self->render_flags = ((flags & ~(1u << 2u)) | ((value & 1u) << 2u));
    return (flags & ~(1u << 2u)) | ((value & 1u) << 2u);
}

// Reads a byte from the stream source_stream into bit 1 of the word at self + 0x140.
GT_FUNCTION(0x089DF510u, mImageShape_load_block, Word, (Game &game, Ptr<mImageShape> self, Ptr<Object_089DF510_1> source_stream)) {
    constexpr u32 kEmptyRepresentation = &g_empty_string_sentinel;
    GT_FRAME(0x30u);
    {
        const Ptr<Object_089DF510_1> stream = source_stream;
        const u32 descriptor = frame.at(kByteSlots.descriptor);
        const Ptr<Object_089DF510_vtable> vtable = stream->f0;
        put(game, frame.at(kByteSlots.text), kEmptyRepresentation + 0xCu);
        put(game, frame.at(kByteSlots.text + 4u), 0xFFFFFFFFu);
        put(game, frame.at(kByteSlots.text + 8u), frame.at(kByteSlots.value));
        put(game, descriptor, methods_08CCD9C0);
        call_pointer(game, vtable->f8, {stream, descriptor, vtable});
        const u32 data = word(game, frame.at(kByteSlots.text));
        put(game, descriptor, methods_08CCD990);
        {
            const u32 representation = data - 0xCu;
            if (representation != kEmptyRepresentation) {
                const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
                if (remaining <= 0) String_free_block(game, representation);
            }
        }
    }
    const u32 flags = self->render_flags;
    const u32 value = u8_at(game, frame.at(1u));
    self->render_flags = ((flags & ~(1u << 1u)) | ((value & 1u) << 1u));
    return (flags & ~(1u << 1u)) | ((value & 1u) << 1u);
}

// Reads a byte from the stream source_stream into bit 0 of the word at self + 0x140.
GT_FUNCTION(0x089DF5CCu, mImageShape_load_cache, Word, (Game &game, Ptr<mImageShape> self, Ptr<Object_089DF5CC_1> source_stream)) {
    constexpr u32 kEmptyRepresentation = &g_empty_string_sentinel;
    GT_FRAME(0x30u);
    {
        const Ptr<Object_089DF5CC_1> stream = source_stream;
        const u32 descriptor = frame.at(kByteSlots.descriptor);
        const Ptr<Object_089DF5CC_vtable> vtable = stream->method_table;
        put(game, frame.at(kByteSlots.text), kEmptyRepresentation + 0xCu);
        put(game, frame.at(kByteSlots.text + 4u), 0xFFFFFFFFu);
        put(game, frame.at(kByteSlots.text + 8u), frame.at(kByteSlots.value));
        put(game, descriptor, methods_08CCD9C0);
        call_pointer(game, vtable->f8, {stream, descriptor, vtable});
        const u32 data = word(game, frame.at(kByteSlots.text));
        put(game, descriptor, methods_08CCD990);
        {
            const u32 representation = data - 0xCu;
            if (representation != kEmptyRepresentation) {
                const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
                if (remaining <= 0) String_free_block(game, representation);
            }
        }
    }
    const u32 flags = self->render_flags;
    const u32 value = u8_at(game, frame.at(1u));
    self->render_flags = ((flags & ~(1u << 0u)) | ((value & 1u) << 0u));
    return (flags & ~(1u << 0u)) | ((value & 1u) << 0u);
}

GT_FUNCTION(0x089DF928u, mImageShape_load_outline, Word, (Game &game, Ptr<mImageShape> self, Ptr<Object_089DF928_1> source_stream)) {
    constexpr u32 kEmptyRepresentation = &g_empty_string_sentinel;
    GT_FRAME(0x30u);
    {
        const Ptr<Object_089DF928_1> stream = source_stream;
        const u32 descriptor = frame.at(kByteSlots.descriptor);
        const Ptr<Object_089DF928_vtable> vtable = stream->f0;
        put(game, frame.at(kByteSlots.text), kEmptyRepresentation + 0xCu);
        put(game, frame.at(kByteSlots.text + 4u), 0xFFFFFFFFu);
        put(game, frame.at(kByteSlots.text + 8u), frame.at(kByteSlots.value));
        put(game, descriptor, methods_08CCD9C0);
        call_pointer(game, vtable->f8, {stream, descriptor, vtable});
        const u32 data = word(game, frame.at(kByteSlots.text));
        put(game, descriptor, methods_08CCD990);
        {
            const u32 representation = data - 0xCu;
            if (representation != kEmptyRepresentation) {
                const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
                if (remaining <= 0) String_free_block(game, representation);
            }
        }
    }
    const u32 flags = self->render_flags;
    const u32 value = u8_at(game, frame.at(1u));
    self->render_flags = ((flags & ~(1u << 3u)) | ((value & 1u) << 3u));
    return (flags & ~(1u << 3u)) | ((value & 1u) << 3u);
}

// Reads a byte from the stream source_stream into bit 4 of the word at self + 0x1B0.
GT_FUNCTION(0x089E403Cu, mImageFace_load_image_emission, Word, (Game &game, Ptr<mImageFace> self, Ptr<Object_089E403C_1> source_stream)) {
    constexpr u32 kEmptyRepresentation = &g_empty_string_sentinel;
    GT_FRAME(0x30u);
    {
        const Ptr<Object_089E403C_1> stream = source_stream;
        const u32 descriptor = frame.at(kByteSlots.descriptor);
        const Ptr<Object_089E403C_vtable> vtable = stream->method_table;
        put(game, frame.at(kByteSlots.text), kEmptyRepresentation + 0xCu);
        put(game, frame.at(kByteSlots.text + 4u), 0xFFFFFFFFu);
        put(game, frame.at(kByteSlots.text + 8u), frame.at(kByteSlots.value));
        put(game, descriptor, methods_08CCD9C0);
        call_pointer(game, vtable->f8, {stream, descriptor, vtable});
        const u32 data = word(game, frame.at(kByteSlots.text));
        put(game, descriptor, methods_08CCD990);
        {
            const u32 representation = data - 0xCu;
            if (representation != kEmptyRepresentation) {
                const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
                if (remaining <= 0) String_free_block(game, representation);
            }
        }
    }
    const u32 flags = self->flags;
    const u32 value = u8_at(game, frame.at(1u));
    self->flags = ((flags & ~(1u << 4u)) | ((value & 1u) << 4u));
    return (flags & ~(1u << 4u)) | ((value & 1u) << 4u);
}

GT_FUNCTION(0x089E40F8u, mImageFace_load_has_shadow, Word, (Game &game, Ptr<mImageFace> self, Ptr<Object_089E40F8_1> source_stream)) {
    constexpr u32 kEmptyRepresentation = &g_empty_string_sentinel;
    GT_FRAME(0x30u);
    {
        const Ptr<Object_089E40F8_1> stream = source_stream;
        const u32 descriptor = frame.at(kByteSlots.descriptor);
        const Ptr<Object_089E40F8_vtable> vtable = stream->method_table;
        put(game, frame.at(kByteSlots.text), kEmptyRepresentation + 0xCu);
        put(game, frame.at(kByteSlots.text + 4u), 0xFFFFFFFFu);
        put(game, frame.at(kByteSlots.text + 8u), frame.at(kByteSlots.value));
        put(game, descriptor, methods_08CCD9C0);
        call_pointer(game, vtable->f8, {stream, descriptor, vtable});
        const u32 data = word(game, frame.at(kByteSlots.text));
        put(game, descriptor, methods_08CCD990);
        {
            const u32 representation = data - 0xCu;
            if (representation != kEmptyRepresentation) {
                const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
                if (remaining <= 0) String_free_block(game, representation);
            }
        }
    }
    const u32 flags = self->flags;
    const u32 value = u8_at(game, frame.at(1u));
    self->flags = ((flags & ~(1u << 5u)) | ((value & 1u) << 5u));
    return (flags & ~(1u << 5u)) | ((value & 1u) << 5u);
}

// Reads a byte from the stream source_stream into bit 4 of the word at self + 0x1B0.
GT_FUNCTION(0x089E41B4u, mImageFace_load_has_emission, Word, (Game &game, Ptr<mImageFace> self, Ptr<Object_089E41B4_1> source_stream)) {
    constexpr u32 kEmptyRepresentation = &g_empty_string_sentinel;
    GT_FRAME(0x30u);
    {
        const Ptr<Object_089E41B4_1> stream = source_stream;
        const u32 descriptor = frame.at(kByteSlots.descriptor);
        const Ptr<Object_089E41B4_vtable> vtable = stream->method_table;
        put(game, frame.at(kByteSlots.text), kEmptyRepresentation + 0xCu);
        put(game, frame.at(kByteSlots.text + 4u), 0xFFFFFFFFu);
        put(game, frame.at(kByteSlots.text + 8u), frame.at(kByteSlots.value));
        put(game, descriptor, methods_08CCD9C0);
        call_pointer(game, vtable->f8, {stream, descriptor, vtable});
        const u32 data = word(game, frame.at(kByteSlots.text));
        put(game, descriptor, methods_08CCD990);
        {
            const u32 representation = data - 0xCu;
            if (representation != kEmptyRepresentation) {
                const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
                if (remaining <= 0) String_free_block(game, representation);
            }
        }
    }
    const u32 flags = self->flags;
    const u32 value = u8_at(game, frame.at(1u));
    self->flags = ((flags & ~(1u << 4u)) | ((value & 1u) << 4u));
    return (flags & ~(1u << 4u)) | ((value & 1u) << 4u);
}

GT_FUNCTION(0x089E4908u, mImageFace_load_image_shadow, Word, (Game &game, Ptr<mImageFace> self, Ptr<Object_089E4908_1> source_stream)) {
    constexpr u32 kEmptyRepresentation = &g_empty_string_sentinel;
    GT_FRAME(0x30u);
    {
        const Ptr<Object_089E4908_1> stream = source_stream;
        const u32 descriptor = frame.at(kByteSlots.descriptor);
        const Ptr<Object_089E4908_vtable> vtable = stream->method_table;
        put(game, frame.at(kByteSlots.text), kEmptyRepresentation + 0xCu);
        put(game, frame.at(kByteSlots.text + 4u), 0xFFFFFFFFu);
        put(game, frame.at(kByteSlots.text + 8u), frame.at(kByteSlots.value));
        put(game, descriptor, methods_08CCD9C0);
        call_pointer(game, vtable->f8, {stream, descriptor, vtable});
        const u32 data = word(game, frame.at(kByteSlots.text));
        put(game, descriptor, methods_08CCD990);
        {
            const u32 representation = data - 0xCu;
            if (representation != kEmptyRepresentation) {
                const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
                if (remaining <= 0) String_free_block(game, representation);
            }
        }
    }
    const u32 flags = self->flags;
    const u32 value = u8_at(game, frame.at(1u));
    self->flags = ((flags & ~(1u << 5u)) | ((value & 1u) << 5u));
    return (flags & ~(1u << 5u)) | ((value & 1u) << 5u);
}

// Reads a byte from the stream source_stream into bit 2 of the word at self + 0x110.
GT_FUNCTION(0x08A0311Cu, mComposite_load_mask_block, Word, (Game &game, Ptr<Object_08A0311C> self, Ptr<Object_08A0311C_1> source_stream)) {
    constexpr u32 kEmptyRepresentation = &g_empty_string_sentinel;
    GT_FRAME(0x30u);
    {
        const Ptr<Object_08A0311C_1> stream = source_stream;
        const u32 descriptor = frame.at(kByteSlots.descriptor);
        const Ptr<Object_08A0311C_vtable> vtable = stream->method_table;
        put(game, frame.at(kByteSlots.text), kEmptyRepresentation + 0xCu);
        put(game, frame.at(kByteSlots.text + 4u), 0xFFFFFFFFu);
        put(game, frame.at(kByteSlots.text + 8u), frame.at(kByteSlots.value));
        put(game, descriptor, methods_08CCD9C0);
        call_pointer(game, vtable->f8, {stream, descriptor, vtable});
        const u32 data = word(game, frame.at(kByteSlots.text));
        put(game, descriptor, methods_08CCD990);
        {
            const u32 representation = data - 0xCu;
            if (representation != kEmptyRepresentation) {
                const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
                if (remaining <= 0) String_free_block(game, representation);
            }
        }
    }
    const u32 flags = self->flags;
    const u32 value = u8_at(game, frame.at(1u));
    self->flags = ((flags & ~(1u << 2u)) | ((value & 1u) << 2u));
    return (flags & ~(1u << 2u)) | ((value & 1u) << 2u);
}

GT_FUNCTION(0x08A031D8u, mComposite_load_mask_cache, Word, (Game &game, Ptr<Object_08A031D8> self, Ptr<Object_08A031D8_1> source_stream)) {
    constexpr u32 kEmptyRepresentation = &g_empty_string_sentinel;
    GT_FRAME(0x30u);
    {
        const Ptr<Object_08A031D8_1> stream = source_stream;
        const u32 descriptor = frame.at(kByteSlots.descriptor);
        const Ptr<Object_08A031D8_vtable> vtable = stream->method_table;
        put(game, frame.at(kByteSlots.text), kEmptyRepresentation + 0xCu);
        put(game, frame.at(kByteSlots.text + 4u), 0xFFFFFFFFu);
        put(game, frame.at(kByteSlots.text + 8u), frame.at(kByteSlots.value));
        put(game, descriptor, methods_08CCD9C0);
        call_pointer(game, vtable->method, {stream, descriptor, vtable});
        const u32 data = word(game, frame.at(kByteSlots.text));
        put(game, descriptor, methods_08CCD990);
        {
            const u32 representation = data - 0xCu;
            if (representation != kEmptyRepresentation) {
                const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
                if (remaining <= 0) String_free_block(game, representation);
            }
        }
    }
    const u32 flags = self->f110;
    const u32 value = u8_at(game, frame.at(1u));
    self->f110 = ((flags & ~(1u << 1u)) | ((value & 1u) << 1u));
    return (flags & ~(1u << 1u)) | ((value & 1u) << 1u);
}

// Reads a byte from the stream source_stream into bit 3 of the word at self + 0x110.
GT_FUNCTION(0x08A034A0u, mComposite_load_mask_from_disk, Word, (Game &game, Ptr<Object_08A034A0> self, Ptr<Object_08A034A0_1> source_stream)) {
    constexpr u32 kEmptyRepresentation = &g_empty_string_sentinel;
    GT_FRAME(0x30u);
    {
        const Ptr<Object_08A034A0_1> stream = source_stream;
        const u32 descriptor = frame.at(kByteSlots.descriptor);
        const Ptr<Object_08A034A0_vtable> vtable = stream->f0;
        put(game, frame.at(kByteSlots.text), kEmptyRepresentation + 0xCu);
        put(game, frame.at(kByteSlots.text + 4u), 0xFFFFFFFFu);
        put(game, frame.at(kByteSlots.text + 8u), frame.at(kByteSlots.value));
        put(game, descriptor, methods_08CCD9C0);
        call_pointer(game, vtable->f8, {stream, descriptor, vtable});
        const u32 data = word(game, frame.at(kByteSlots.text));
        put(game, descriptor, methods_08CCD990);
        {
            const u32 representation = data - 0xCu;
            if (representation != kEmptyRepresentation) {
                const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
                if (remaining <= 0) String_free_block(game, representation);
            }
        }
    }
    const u32 flags = self->flags;
    const u32 value = u8_at(game, frame.at(1u));
    self->flags = ((flags & ~(1u << 3u)) | ((value & 1u) << 3u));
    return (flags & ~(1u << 3u)) | ((value & 1u) << 3u);
}

// Bits 6-7 of the word at self + 0x1A0 take the low two bits of the word that the stream source_stream yields (tag 0x08CCD978).
GT_FUNCTION(0x08A0AA60u, mColorFace_load_blend, Word, (Game &game, Ptr<Object_08A0AA60> self, Ptr<Object_08A0AA60_1> source_stream)) {
    constexpr u32 kEmptyRepresentation = &g_empty_string_sentinel;
    constexpr StreamSlots kWordSlots{4u, 8u, 0xCu};
    GT_FRAME(0x30u);
    {
        const Ptr<Object_08A0AA60_1> stream = source_stream;
        const u32 descriptor = frame.at(kWordSlots.descriptor);
        const Ptr<Object_08A0AA60_vtable> vtable = stream->method_table;
        put(game, frame.at(kWordSlots.text), kEmptyRepresentation + 0xCu);
        put(game, frame.at(kWordSlots.text + 4u), 0xFFFFFFFFu);
        put(game, frame.at(kWordSlots.text + 8u), frame.at(kWordSlots.value));
        put(game, descriptor, methods_08CCD978);
        call_pointer(game, vtable->load_method, {stream, descriptor, vtable});
        const u32 data = word(game, frame.at(kWordSlots.text));
        put(game, descriptor, methods_08CCD990);
        {
            const u32 representation = data - 0xCu;
            if (representation != kEmptyRepresentation) {
                const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
                if (remaining <= 0) String_free_block(game, representation);
            }
        }
    }
    const u32 value = word(game, frame.at(4u));
    const u32 result = (self->blend_flags & 0xFFFFFF3Fu) | ((value & 3u) << 6);
    self->blend_flags = result;
    return result;
}

// Bit 16 of the word at self + 0x60 takes the low bit of the byte that the stream source_stream yields.
GT_FUNCTION(0x08A10F4Cu, mActor_load_playing, Word, (Game &game, Ptr<mActor> self, Ptr<Object_08A10F4C_1> source_stream)) {
    constexpr u32 kEmptyRepresentation = &g_empty_string_sentinel;
    GT_FRAME(0x30u);
    {
        const Ptr<Object_08A10F4C_1> stream = source_stream;
        const u32 descriptor = frame.at(kByteSlots.descriptor);
        const Ptr<Object_08A10F4C_vtable> vtable = stream->method_table;
        put(game, frame.at(kByteSlots.text), kEmptyRepresentation + 0xCu);
        put(game, frame.at(kByteSlots.text + 4u), 0xFFFFFFFFu);
        put(game, frame.at(kByteSlots.text + 8u), frame.at(kByteSlots.value));
        put(game, descriptor, methods_08CCD9C0);
        call_pointer(game, vtable->load_playing, {stream, descriptor, vtable});
        const u32 data = word(game, frame.at(kByteSlots.text));
        put(game, descriptor, methods_08CCD990);
        {
            const u32 representation = data - 0xCu;
            if (representation != kEmptyRepresentation) {
                const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
                if (remaining <= 0) String_free_block(game, representation);
            }
        }
    }
    const u32 flags = self->flags;
    const u32 value = u8_at(game, frame.at(1u));
    self->flags = ((flags & ~(1u << 16u)) | ((value & 1u) << 16u));
    return (flags & ~(1u << 16u)) | ((value & 1u) << 16u);
}

// Bit 17 of the word at self + 0x60 takes the low bit of the byte that the stream source_stream yields.
GT_FUNCTION(0x08A110C4u, mActor_load_pause, Word, (Game &game, Ptr<mActor> self, Ptr<Object_08A110C4_1> source_stream)) {
    constexpr u32 kEmptyRepresentation = &g_empty_string_sentinel;
    GT_FRAME(0x30u);
    {
        const Ptr<Object_08A110C4_1> stream = source_stream;
        const u32 descriptor = frame.at(kByteSlots.descriptor);
        const Ptr<Object_08A110C4_vtable> vtable = stream->method_table;
        put(game, frame.at(kByteSlots.text), kEmptyRepresentation + 0xCu);
        put(game, frame.at(kByteSlots.text + 4u), 0xFFFFFFFFu);
        put(game, frame.at(kByteSlots.text + 8u), frame.at(kByteSlots.value));
        put(game, descriptor, methods_08CCD9C0);
        call_pointer(game, vtable->load_pause, {stream, descriptor, vtable});
        const u32 data = word(game, frame.at(kByteSlots.text));
        put(game, descriptor, methods_08CCD990);
        {
            const u32 representation = data - 0xCu;
            if (representation != kEmptyRepresentation) {
                const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
                if (remaining <= 0) String_free_block(game, representation);
            }
        }
    }
    const u32 flags = self->flags;
    const u32 value = u8_at(game, frame.at(1u));
    self->flags = ((flags & ~(1u << 17u)) | ((value & 1u) << 17u));
    return (flags & ~(1u << 17u)) | ((value & 1u) << 17u);
}

GT_FUNCTION(0x08A2D378u, MPDINetworkUserId_deepCopy, Void, (Game &game, u32, u32 second_argument, u32 count, u32 third_argument)) {
    convert_pair(game, second_argument, count, third_argument, 0x08A2D338u, text_08CAC2A8, 0x08A2D1B8u, 0x08B09298u);
}

} // namespace gt::game
