// Functions that share the helpers of this file.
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
    if (signed_of(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    call_address(game, release, {rep, frame_base});
}

} // namespace

// func_08A9109C(function, stream): loads a script function from a bytecode stream (version at stream+0x28; the code
// object is function+0x30, func_08A5BB7C("...") when null). Version < 8: the code gets that version (+0x34) and its name
// (+0x28, func_08AA69A0), and the parameters (12-byte entries at function+0x18: name, index, value) are read as names
// only (index = position), their count at code+0xC. Version >= 8: a flag byte (+0x38), the real version (+0x34, also
// stream+0x28 until the end), the name (from v9 a stream string when +0x38 is set, before v9 a C string), from v12
// the varargs flag (+0x39), the parameters with their indices, the captures (function+0x24) the same way, then
// code+0xC. Before v11 code+0x14 / +0x10 are read and +0x18 copies +0x14; from v11 +0x10 / +0x14 / +0x18. Then
// func_08A90888(function), the instruction count (vector code+0x1C reserved, func_08C2BFA0) and each instruction: an
// opcode (with a 32-bit line in a 5-byte header when +0x38 is set), func_08AADB10(opcode) makes it, slot 8 takes the
// line, slot 0x18 reads its operands and func_08A907CC(function, instruction) appends it. The stream's version is
// restored and the scratch string released.
GT_FUNCTION(0x08A9109Cu, func_08A9109C, Void, (Game &game, u32 function, u32 stream)) {
    Frame frame(game, 0x100u);
    const auto sp = [&](u32 offset) { return frame.at(offset); };
    constexpr u32 kEmpty = 0x08D74FD0u;
    const auto code = [&] {
        const u32 object = word(game, function + 0x30u);
        if (object == 0u) (void)gt_core_null_object_check(game);
        return object;
    };
    const auto read_u32 = [&](u32 to) { (void)func_08AA6404(game, stream, to); };
    const auto read_u8 = [&] { return func_08AA64DC(game, stream); };
    const auto read_string = [&](u32 to) { (void)func_08AA69A0(game, stream, to); };
    const u32 original_version = word(game, stream + 0x28u);
    put(game, sp(0x1Cu), kEmpty + 0xCu);
    // resize the vector at `list` (12-byte entries) to `count` entries, new ones copied from a {"", -1, nil} template
    // built at sp+name / +4 / +8 from a nil value at sp+value
    const auto resize = [&](u32 list, u32 count, u32 name, u32 value) {
        func_08A76AA0(game, sp(value));
        func_08A6972C(game, sp(name), 0x08CF6FDCu);
        put(game, sp(name + 4u), 0xFFFFFFFFu);
        func_08A76ABC(game, sp(name + 8u), sp(value));
        const u32 begin = word(game, list);
        const u32 size = static_cast<u32>(signed_of(word(game, list + 4u) - begin) >> 2) * 0xAAAAAAABu;
        if (count < size) {
            func_08C2C1FC(game, list, begin + count * 12u, word(game, list + 4u));
        } else {
            func_08C2C56C(game, list, word(game, list + 4u), count - size, sp(name));
        }
        gt_core_holder_destroy(game, sp(name + 8u));
        func_08A69D68(game, sp(name));
        gt_core_holder_destroy(game, sp(value));
    };
    // entry i of the vector at `list` gets the name read from the stream (and, with `indexed`, the index after it)
    const auto read_names = [&](u32 list, u32 symbol, bool indexed) {
        for (s32 i = 0; i < signed_of(word(game, sp(0x20u))); ++i) {
            read_string(sp(0x1Cu));
            const u32 entry = word(game, list) + static_cast<u32>(i) * 12u;
            func_08A69654(game, sp(symbol), sp(0x1Cu));
            func_08A6A23C(game, entry, sp(symbol));
            func_08A69D68(game, sp(symbol));
            if (indexed) read_u32(sp(0x24u));
            put(game, word(game, list) + static_cast<u32>(i) * 12u + 4u, indexed ? word(game, sp(0x24u)) : static_cast<u32>(i));
        }
    };
    if (signed_of(original_version) < 8) {
        put(game, code() + 0x34u, word(game, stream + 0x28u));
        read_string(code() + 0x28u);
        read_u32(sp(0x20u));
        resize(function + 0x18u, word(game, sp(0x20u)), 0x40u, 0xCu);
        read_names(function + 0x18u, 0x18u, false);
        put(game, code() + 0xCu, word(game, sp(0x20u)));
    } else {
        {
            const u32 object = code();
            put8(game, object + 0x38u, read_u8() == 1u ? 1u : 0u);
        }
        {
            const u32 object = code();
            put(game, object + 0x34u, read_u8());
        }
        put(game, stream + 0x28u, word(game, code() + 0x34u));
        {
            const u32 object = code();
            if (signed_of(word(game, object + 0x34u)) >= 9) {
                if (u8_at(game, object + 0x38u) != 0u) read_string(code() + 0x28u);
            } else {
                const u32 target = code();
                const u32 length = gt_libc_strlen(game, sp(0x4Cu));
                func_08B8A4C0(game, target + 0x28u, sp(0x4Cu), length);
            }
        }
        if (signed_of(word(game, code() + 0x34u)) >= 12) {
            const u32 object = code();
            put8(game, object + 0x39u, read_u8() == 1u ? 1u : 0u);
        }
        read_u32(sp(0x20u));
        resize(function + 0x18u, word(game, sp(0x20u)), 0x34u, 8u);
        read_names(function + 0x18u, 0x14u, true);
        read_u32(sp(0x20u));
        resize(function + 0x24u, word(game, sp(0x20u)), 0x28u, 4u);
        read_names(function + 0x24u, 0x10u, true);
        read_u32(code() + 0xCu);
    }
    if (signed_of(word(game, stream + 0x28u)) < 11) {
        read_u32(code() + 0x14u);
        read_u32(code() + 0x10u);
        const u32 to = code();
        const u32 from = code();
        put(game, to + 0x18u, word(game, from + 0x14u));
    } else {
        read_u32(code() + 0x10u);
        read_u32(code() + 0x14u);
        read_u32(code() + 0x18u);
    }
    read_u32(sp(0x20u));
    func_08A90888(game, function);
    func_08C2BFA0(game, code() + 0x1Cu, word(game, sp(0x20u)));
    for (s32 i = 0; i < signed_of(word(game, sp(0x20u))); ++i) {
        u32 line = 0u;
        u32 opcode;
        if (u8_at(game, code() + 0x38u) != 0u) {
            func_08AA61D8(game, stream, sp(0x4Cu), 5u);
            line = u8_at(game, sp(0x4Cu)) | u8_at(game, sp(0x4Du)) << 8 | u8_at(game, sp(0x4Eu)) << 16 | u8_at(game, sp(0x4Fu)) << 24;
            opcode = u8_at(game, sp(0x50u));
        } else {
            opcode = read_u8();
        }
        const u32 instruction = func_08AADB10(game, opcode);
        call_pointer(game, word(game, word(game, instruction) + 8u), {instruction, line});
        call_pointer(game, word(game, word(game, instruction) + 0x18u), {instruction, stream});
        func_08A907CC(game, function, instruction);
    }
    put(game, stream + 0x28u, original_version);
    if (word(game, sp(0x1Cu)) - 0xCu == kEmpty) {}  // the asm's v0 when nothing is released
    release_string(game, sp(0x1Cu), kEmpty, 0x08B8542Cu, sp(0u));
}

} // namespace gt::game
