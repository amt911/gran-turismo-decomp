// Functions that share the helpers of this file.
#include "gt/globals/08CB7.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// Four wrappers share this body. With count > 0: 0x088297A8 fills the text pointer at frame + 0 (0x088294D0 converts the pointer it
// holds, 0x08A5B9EC releases the temporary), `convert` makes an argument of the conversion; the object a3 points at (checked)
// answers its virtual at `slot`, and `forward` gets both. With count <= 0 nothing happens and v0 is what it was on entry.
void forward_converted_text(Game &game, u32 text_source, u32 count, u32 holder, u32 convert, u32 slot, u32 forward) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, text, 0u);
    if (static_cast<s32>(count) > 0) {
        mOrganizer_holder_from(game, &text, text_source);
        const u32 source = text;
        {
            if (source == 0u) {
                                  gt_core_null_object_check(game);
                              }
        }
        const u32 converted = func_088294D0(game, source);
        gt_core_holder_destroy(game, &text);
        const u32 argument_value = call_address(game, convert, {converted}).v0;
        const u32 target = word(game, holder);
        {
            if (target == 0u) {
                                  gt_core_null_object_check(game);
                              }
        }
        const u32 result = call_pointer(game, word(game, word(game, target) + slot), {target}).v0;
        call_address(game, forward, {argument_value, result});
    }
}

u32 make_counted_string(Game &game, u32 begin, u32 end, u32 empty_rep, u32 allocate, u32 terminator) {
    GT_FRAME(0x20u);
    const u32 length = end - begin;
    u32 text = empty_rep + 0xCu;
    if (begin != end) {
        const u32 representation = call_address(game, allocate, {length, 0u}).v0;
        text = representation + 0xCu;
          // v0 holds the constant 1 the length is compared with
        if (length != 1u) gt_libc_memcpy(game, text, begin, length);
        else put8(game, text, u8_at(game, begin));
        put(game, representation, length);
        put(game, representation + 8u, 0u);
        put8(game, text + length, u8_at(game, terminator));
    }
    return text;
}

// `count` (a1) records of 12 bytes at value, each built from the same range at a2 (begin at +0, end at +4): a block of the range's length
// rounded down to 32 bytes from 0x08B35840 (16, size), then 0x08C0D7F8 (begin, end, block, frame + 0) fills it. The range pointer
// does not move between records, as in the original.
void build_blocks(Game &game, u32 value, u32 count, u32 range) {
    GT_FRAME(0x30u);
    if (count != 0u) {
        u32 record = value;
        u32 done = 0u;
        do {
            const u32 size = (word(game, range + 4u) - word(game, range)) & ~0x1Fu;
            put(game, record + 4u, 0u);
            put(game, record, 0u);
            ++done;
            put(game, record + 8u, 0u);
            const u32 block = static_cast<u32>(gt_libc_memalign(game, 0x10u, size));
            put(game, record, block);
            put(game, record + 4u, block);
            put(game, record + 8u, block + size);
            const u32 filled = copy_20_byte_record_range(game, word(game, range), word(game, range + 4u), block);
            put(game, record + 4u, filled);
            record += 0xCu;
        } while (count != done);
    }
}

// Asks the object a0 (virtual +0x108) for 8 bytes at frame + 0 and joins them into a 64-bit value (v1:v0): byte i shifted by 8 * i,
// or by 8 * (7 - i) when the object's flag at +0x24 is set; 0 when it did not deliver 8 bytes.
u64 read_eight_bytes(Game &game, u32 self) {
    GT_FRAME(0x20u);
    const u32 buffer = frame.at(0u);
    const u32 delivered = call_pointer(game, word(game, word(game, self) + 0x108u), {self, buffer, 8u}).v0;
    u64 value = 0u;
    if (delivered == 8u) {
        const bool swapped = word(game, self + 0x24u) != 0u;
        for (u32 i = 0u; i < 8u; ++i) {
            const u64 byte = u8_at(game, buffer + i);
            value |= byte << ((swapped ? 7u - i : i) * 8u);
        }
    }
    return pair(static_cast<u32>(value), static_cast<u32>(value >> 32));
}

} // namespace

GT_FUNCTION(0x0882AD6Cu, MOrganizer_setUseAutoInCarReplay, Void, (Game &game, u32, u32 text_source, u32 count, u32 holder)) {
    forward_converted_text(game, text_source, count, holder, 0x0885E710u, 0x30u, 0x08917ACCu);
}

GT_FUNCTION(0x0882AEB8u, MOrganizer_noDispBackMirror, Void, (Game &game, u32, u32 text_source, u32 count, u32 holder)) {
    forward_converted_text(game, text_source, count, holder, 0x0885E710u, 0x30u, 0x08917970u);
}

GT_FUNCTION(0x0882B090u, MOrganizer_setCameraTargetV, Void, (Game &game, u32, u32 text_source, u32 count, u32 holder)) {
    forward_converted_text(game, text_source, count, holder, 0x0885E710u, 0x3Cu, 0x08917AC0u);
}

GT_FUNCTION(0x0882BBBCu, MOrganizer_removeCourseGadget, Void, (Game &game, u32, u32 text_source, u32 count, u32 holder)) {
    forward_converted_text(game, text_source, count, holder, 0x0885EDF8u, 0x3Cu, 0x088E0B78u);
}

GT_FUNCTION(0x08B956D8u, make_counted_string_range, Word, (Game &game, Ptr<u8> begin, u32 end)) {
    return make_counted_string(game, begin, end, data_shared_empty_cell, 0x08B93B20u, &g_counted_string_terminator);
}

GT_FUNCTION(0x08BEEC3Cu, make_string_from_range, Word, (Game &game, Ptr<u8> begin, u32 end)) {
    return make_counted_string(game, begin, end, &g_empty_string_sentinel, 0x08B8543Cu, &g_narrow_string_terminator);
}

GT_FUNCTION(0x08C0E1ACu, fill_construct_blocks, Void, (Game &game, Ptr<Object_08C0DCF0> inserted, u32 count, Ptr<Object_08C0E1AC_2> range)) {
    build_blocks(game, inserted, count, range);
}

GT_FUNCTION(0x08C0E30Cu, fill_construct_blocks_2, Void, (Game &game, Ptr<Object_08C0DCF0> end, u32 count, u32 range)) {
    build_blocks(game, end, count, range);
}

GT_FUNCTION(0x08C39C2Cu, read_int64, DoubleWord, (Game &game, Ptr<Object_08AB5F5C> self)) {
    return read_eight_bytes(game, self);
}

GT_FUNCTION(0x08C39E0Cu, read_unsigned_long_via_eight_bytes, DoubleWord, (Game &game, Ptr<Object_08AB5F5C> self)) {
    return read_eight_bytes(game, self);
}

} // namespace gt::game
