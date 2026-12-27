// Functions that share the helpers of this file.
#include "gt/functions/0888.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Initializes a table of 0xA8-byte entries and four slots through func_0888A9B8, passing the caller's fourth argument on;
// returns the last call's result.
GT_FUNCTION(0x0888AB4Cu, func_0888AB4C, Word, (Game &game, u32 object, u32 value)) {
    const u32 fourth = later_argument(game, 3u);
    Frame frame(game, 0x20u);
    const SavedAndReloaded saved(game, frame, {{16u, 0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu},
                                               {20u, 0x10u}, {21u, 0x14u}, {22u, 0x18u}, {31u, 0x1Cu}});
    const u32 masked = value & 0xFFu;
    for (u32 i = 0u; i < 0x14u; ++i) {
        put8(game, object + 0x11u + 0xA8u * i, 0u);
        put(game, object + 0xD20u + 4u * i, i);
    }
    put(game, object + 0xD70u, 0u);
    u32 result = 0u;
    for (u32 i = 0u; i < 4u; ++i) {
        result = func_0888A9B8(game, object, i, 0x08C89A84u, fourth, 0u, 0u, 1u);
        put16(game, object + 0x1C2Au + 2u * i, 0u);
        put16(game, object + 0x1558u + 2u * i, 0xFFFFu);
        put16(game, object + 0x1C20u + 2u * i, 0u);
    }
    put8(game, object + 0x1C35u, masked);
    put16(game, object + 0x1C28u, 0u);
    put16(game, object + 0x1C32u, 0u);
    put8(game, object + 0x1C34u, 0u);
    return result;
}

// Rotates the object's text forms against text; returns 0 when a form matches or the forms run out.
GT_FUNCTION(0x08B51F7Cu, func_08B51F7C, Word, (Game &game, u32 object, u32 text)) {
    VariableFrame frame(game, 0x40u);
    const Frame slots(game, 0u);
    const SavedAndReloaded saved(game, slots, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu},
                                               {20u, 0x20u}, {21u, 0x24u}, {22u, 0x28u}, {23u, 0x2Cu},
                                               {30u, 0x30u}, {31u, 0x34u}});
    const u32 length = gt_libc_strlen(game, text);
    const u32 rotated = frame.alloca_bytes(length, 0x1Fu, 4u);
    const u32 candidate = frame.alloca_bytes(length, 0x1Fu, 4u);
    put8(game, candidate + length, 0u);
    put8(game, rotated + length, 0u);
    u32 round = 0u;
    for (;;) {
        const u32 form = func_08B51F38(game, object);
        if (form == 0u) return 0u;
        const u32 offset = static_cast<u32>(remainder(signed_of(round), signed_of(length)));
        u8 fill = 0u;
        if (u8_at(game, form + 0xCu) != 0u) fill = static_cast<u8>(s8_at(game, form + 4u));
        round += 1u;
        put8(game, rotated + offset, fill);
        const u32 tail = length - offset - 1u;
        (void)func_08B7C830(game, candidate, rotated + offset + 1u, tail);
        (void)func_08B7C830(game, candidate + tail, rotated, offset + 1u);
        if (func_08B7C6BC(game, text, candidate, length) == 0u) return 1u;
    }
}

// Copies differing non-zero words between scene and holder with sizes from 0x08D72BB4; returns 0 if scene+0x74 is set, else
// holder's +0x74 word minus scene's +0x4CC word plus holder's +0x4E4 word.
GT_FUNCTION(0x08B73D9Cu, func_08B73D9C, Word, (Game &game, u32 scene, u32 holder)) {
    const u32 arg2 = later_argument(game, 2u);
    const u32 arg3 = later_argument(game, 3u);
    alignas(VisibleRegisters) unsigned char visible_storage[sizeof(VisibleRegisters)];
    VisibleRegisters &visible = *new (visible_storage) VisibleRegisters(game);
    alignas(Frame) unsigned char frame_storage[sizeof(Frame)];
    Frame &frame = *new (frame_storage) Frame(game, 0x30u);
    const Saved saved(game, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu},
                                    {20u, 0x20u}, {21u, 0x24u}, {22u, 0x28u}});
    const SavedAndReloaded return_address(game, frame, {{31u, 0x2Cu}});
    visible.set(6u, 0x08D70000u);
    visible.set(5u, scene);
    visible.set(4u, holder);
    if (word(game, holder + 0x74u) == 0u) {
        if (u8_at(game, 0x08D72BB4u + 0x1Du) != 4u) {
            (void)func_08B77B04(game);
            const u32 result = func_08B73ED0(game, scene, holder, arg2, arg3);
            put(game, frame.at(0x2Cu), 0x08B73ED0u);
            return result;
        }
        put(game, frame.at(0u), word(game, holder + 0x4CCu));
        put(game, holder + 0x74u, frame.at(0u));
    }
    visible.set(3u, 0x08D72CE6u);
    u32 target = scene;
    u32 source = holder;
    for (u32 size = 0x08D72BB4u; size != 0x08D72CE6u; ++size, target += 4u, source += 4u) {
        const u32 from = word(game, source);
        const u32 to = word(game, target);
        if (from != 0u && to != 0u && to != from) {
            visible.set(0u, source);
            visible.set(1u, target);
            visible.set(2u, size);
            (void)gt_libc_memcpy(game, to, from, u8_at(game, size));
        }
    }
    visible.set(0u, source);
    visible.set(1u, target);
    visible.set(2u, 0x08D72CE6u);
    if (word(game, scene + 0x74u) != 0u) {
        frame.~Frame();
        visible.~VisibleRegisters();
        return 0u;
    }
    if (u8_at(game, 0x08D72BB4u + 0x1Du) != 4u) {
        (void)func_08B77B04(game);
        const u32 result = func_08B73ED0(game, scene, holder, arg2, arg3);
        put(game, frame.at(0x2Cu), 0x08B73ED0u);
        return result;
    }
    const u32 result = word(game, word(game, holder + 0x74u)) - word(game, scene + 0x4CCu) + word(game, holder + 0x4E4u);
    frame.~Frame();
    visible.~VisibleRegisters();
    return result;
}

} // namespace gt::game
