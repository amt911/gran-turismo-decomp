// Functions that share the helpers of this file.
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void release_string(Game &game, u32 slot, u32 empty, u32 release, u32 frame_base) {
    const u32 text = word(game, slot);
    const u32 rep = text - 0xCu;
    if (rep == empty) return;
    if (signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    call_address(game, release, {rep, frame_base});
}

} // namespace

// load_from_stream(function, stream): loads a script function from a bytecode stream (version at stream+0x28; the code
// object is function+0x30, gt_core_null_object_check("...") when null). Version < 8: the code gets that version (+0x34) and its name
// (+0x28, read_versioned_string), and the parameters (12-byte entries at function+0x18: name, index, value) are read as names
// only (index = position), their count at code+0xC. Version >= 8: a flag byte (+0x38), the real version (+0x34, also
// stream+0x28 until the end), the name (from v9 a stream string when +0x38 is set, before v9 a C string), from v12
// the varargs flag (+0x39), the parameters with their indices, the captures (function+0x24) the same way, then
// code+0xC. Before v11 code+0x14 / +0x10 are read and +0x18 copies +0x14; from v11 +0x10 / +0x14 / +0x18. Then
// reset_code_and_release_owner(function), the instruction count (vector code+0x1C reserved, reserve_code_instruction_vector) and each instruction: an
// opcode (with a 32-bit line in a 5-byte header when +0x38 is set), create_value_by_selector(opcode) makes it, slot 8 takes the
// line, slot 0x18 reads its operands and append_entry_get_index(function, instruction) appends it. The stream's version is
// restored and the scratch string released.
GT_FUNCTION(0x08A9109Cu, load_from_stream, Void, (Game &game, Ptr<hCode> function, Ptr<Object_08A616DC_1> stream)) {
    GT_FRAME(0x100u);
    const auto sp = [&](u32 offset) { return frame.at(offset); };
    constexpr u32 kEmpty = &g_empty_string_sentinel;
    const auto code = [&] {
        const Ptr<Object_08A907CC_object> object = function->holder;
        if (object == 0u) (void)gt_core_null_object_check(game);
        return object;
    };
    const auto read_u32 = [&](Ptr<Object_08AA6404_1> to) { (void)func_08AA6404(game, stream, to); };
    const auto read_u8 = [&] { return func_08AA64DC(game, stream); };
    const auto read_string = [&](Ptr<u32> to) { (void)read_versioned_string(game, stream, to); };
    const u32 original_version = stream->version;
    put(game, sp(0x1Cu), kEmpty + 0xCu);
    // resize the vector at `list` (12-byte entries) to `count` entries, new ones copied from a {"", -1, nil} template
    // built at sp+name / +4 / +8 from a nil value at sp+value
    const auto resize = [&](Ptr<Object_08C2C1FC> list, u32 count, u32 name, u32 value) {
        Holder_make_empty(game, sp(value));
        Symbol_copy(game, sp(name), &g_empty_symbol);
        put(game, sp(name + 4u), 0xFFFFFFFFu);
        Holder_copy_3(game, sp(name + 8u), sp(value));
        const Ptr<u32> begin = pointer_cast<u32>(list->begin);
        const u32 size = static_cast<u32>(signed_of(list->end - begin) >> 2) * 0xAAAAAAABu;
        if (count < size) {
            erase_record_range_by_moving(game, list, begin + count * 12u, pointer_cast<u32>(list->end));
        } else {
            insert_record_copies_3(game, list, pointer_cast<u32>(list->end), count - size, sp(name));
        }
        gt_core_holder_destroy(game, sp(name + 8u));
        Symbol_release(game, sp(name));
        gt_core_holder_destroy(game, sp(value));
    };
    // entry i of the vector at `list` gets the name read from the stream (and, with `indexed`, the index after it)
    const auto read_names = [&](Ptr<Object_08C2C1FC> list, u32 symbol, bool indexed) {
        for (s32 i = 0; i < signed_of(word(game, sp(0x20u))); ++i) {
            read_string(sp(0x1Cu));
            const Ptr<u32> entry = list->begin + static_cast<u32>(i) * 12u;
            set_interned_name(game, sp(symbol), sp(0x1Cu));
            assign_reference_2(game, entry, sp(symbol));
            Symbol_release(game, sp(symbol));
            if (indexed) read_u32(sp(0x24u));
            list->begin[i].tail = indexed ? word(game, sp(0x24u)) : static_cast<u32>(i);
        }
    };
    if (signed_of(original_version) < 8) {
        put(game, code() + 0x34u, stream->version);
        read_string(code() + 0x28u);
        read_u32(sp(0x20u));
        resize(address_of(function->f18), word(game, sp(0x20u)), 0x40u, 0xCu);
        read_names(address_of(function->f18), 0x18u, false);
        put(game, code() + 0xCu, word(game, sp(0x20u)));
    } else {
        {
            const Ptr<Object_08A9109C_object> object = pointer_cast<Object_08A9109C_object>(code());
            object->f38 = read_u8() == 1u ? 1u : 0u;
        }
        {
            const Ptr<Object_08A9109C_object_v2> object = pointer_cast<Object_08A9109C_object_v2>(code());
            object->f34 = read_u8();
        }
        stream->version = word(game, code() + 0x34u);
        {
            const Ptr<Object_08A9109C_object_v3> object = pointer_cast<Object_08A9109C_object_v3>(code());
            if (signed_of(object->f34) >= 9) {
                if (object->f38 != 0u) read_string(code() + 0x28u);
            } else {
                const Ptr<Object_08A9109C_target> target = pointer_cast<Object_08A9109C_target>(code());
                const u32 length = gt_libc_strlen(game, sp(0x4Cu));
                assign_chars(game, address_of(target->chars), sp(0x4Cu), length);
            }
        }
        if (signed_of(word(game, code() + 0x34u)) >= 12) {
            const Ptr<Object_08A9109C_object_v4> object = pointer_cast<Object_08A9109C_object_v4>(code());
            object->f39 = read_u8() == 1u ? 1u : 0u;
        }
        read_u32(sp(0x20u));
        resize(address_of(function->f18), word(game, sp(0x20u)), 0x34u, 8u);
        read_names(address_of(function->f18), 0x14u, true);
        read_u32(sp(0x20u));
        resize(address_of(function->f24), word(game, sp(0x20u)), 0x28u, 4u);
        read_names(address_of(function->f24), 0x10u, true);
        read_u32(code() + 0xCu);
    }
    if (signed_of(stream->version) < 11) {
        read_u32(code() + 0x14u);
        read_u32(code() + 0x10u);
        const Ptr<Object_08A9109C_to> to = pointer_cast<Object_08A9109C_to>(code());
        const Ptr<Object_08A9109C_from> from = pointer_cast<Object_08A9109C_from>(code());
        to->f18 = from->f14;
    } else {
        read_u32(code() + 0x10u);
        read_u32(code() + 0x14u);
        read_u32(code() + 0x18u);
    }
    read_u32(sp(0x20u));
    reset_code_and_release_owner(game, function);
    reserve_code_instruction_vector(game, code() + 0x1Cu, word(game, sp(0x20u)));
    for (s32 i = 0; i < signed_of(word(game, sp(0x20u))); ++i) {
        u32 line = 0u;
        u32 opcode;
        if (u8_at(game, code() + 0x38u) != 0u) {
            read_bytes_from_held_object(game, pointer_cast<Object_08AA61D8>(stream), sp(0x4Cu), 5u);
            line = u8_at(game, sp(0x4Cu)) | u8_at(game, sp(0x4Du)) << 8 | u8_at(game, sp(0x4Eu)) << 16 | u8_at(game, sp(0x4Fu)) << 24;
            opcode = u8_at(game, sp(0x50u));
        } else {
            opcode = read_u8();
        }
        const Ptr<Object_08A63714> instruction = create_value_by_selector(game, opcode);
        call_pointer(game, instruction->method_table->f8, {instruction, line});
        call_pointer(game, instruction->method_table->f18, {instruction, stream});
        append_entry_get_index(game, function, instruction);
    }
    stream->version = original_version;
    if (word(game, sp(0x1Cu)) - 0xCu == kEmpty) {}  // the asm's v0 when nothing is released
    release_string(game, sp(0x1Cu), kEmpty, 0x08B8542Cu, sp(0u));
}

} // namespace gt::game
