// Structured rewrites of functions from 088040AC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0880.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Registers the pair (0x08C7C430, 0x08CE1404) with 0x08B7684C and returns 0; when the word at 0x08C7C42C is set, the
// jump target a0 becomes that address (its upper half otherwise). The jump through t9 itself is the original `lui 0x0`.
GT_FUNCTION(0x088040ACu, func_088040AC, Word, (Game &game)) {
    {
        Frame frame(game, 0x10u);
        func_08B7684C(game, 0x08C7C430u, 0x08CE1404u);
    }
    const u32 flag = word(game, 0x08C7C42Cu);
    if (flag != 0u) return call_address(game, 0x08C7C42Cu, {0x08C7C42Cu}).v0;
    // else: the target is 0 (lui 0x0), so no call is made.
    return 0u;
}

// Teardown chain: runs the cleanup functions in order with the object and the extra argument, then tail-calls 0x08AC4398.
GT_FUNCTION(0x088056F8u, func_088056F8, Void, (Game &game, u32 self, u32 value)) {
    {
        Frame frame(game, 0x10u);
        func_088057CC(game);
        func_08805B1C(game, self, value);
        func_08805774(game);
        func_08805B88(game);
        func_08805B90(game);
        func_08AC2BD8(game);
        func_088057A8(game);
        func_08805578(game);
        func_088057F8(game);
        func_08ABCE2C(game);
    }
    func_08AC4398(game);
}

// Sends the object and an argument to 0x08B2E434 and the object's word to 0x08B36264, then runs 0x08805C70 and passes a
// state with two cleared words to 0x08B19F10. Returns that last call's result.
GT_FUNCTION(0x08805B1Cu, func_08805B1C, Void, (Game &game, u32 self, u32 value)) {
    Frame frame(game, 0x20u);
    func_08B2E434(game);
    func_08B36264(game, word(game, self), value);
    func_08805C70(game);
    const u32 state = func_08B19FA4(game);
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    func_08B19F10(game, state, frame.at(0u), 0u);
}

// One-time setup of the entry at 0x08CE28D8 gated by the byte at 0x08CE28D0: while the byte is 0, 0x08B6441C(flag)
// decides and, when it answers nonzero, 0x08AA3034(entry), 0x08B64494(flag) and 0x08B77B1C(0x08805CEC) run. Returns entry.
GT_FUNCTION(0x08805CF4u, func_08805CF4, Word, (Game &game)) {
    const u32 flag = 0x08CE28D0u;
    const u32 entry = 0x08CE28D8u;
    {
        Frame frame(game, 0x10u);
        if (s8_at(game, flag) == 0) {
            if (static_cast<u32>(func_08B6441C(game, flag)) != 0u) {
                func_08AA3034(game, entry);
                func_08B64494(game, flag);
                func_08B77B1C(game, 0x08805CECu);
            }
        }
    }
    return entry;
}

// Clears the object (0x08B36018(object, 0, 0x10488)), then fills 90 blocks of 10 records each at +0x5550 and +0x10050
// with -1 and the flag 0x481907FF, 90 counter entries at +0x5550's block list and 102 (-1, flag) pairs at +0xFD20.
GT_FUNCTION(0x08805D9Cu, func_08805D9C, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    gt_libc_memset(game, object, 0u, 0x00010488u);
    const u32 flag = 0x481907FFu;
    u32 cursor = object + 0x10050u;
    u32 list_base = 0u;
    u32 record_base = 0u;
    for (u32 block = 0; block < 0x5Au; ++block) {
        u32 cell = object + list_base;
        u32 row = object + record_base + 0x5550u;
        for (u32 k = 0; k < 10u; ++k) {
            put(game, cell, 0xFFFFFFFFu);
            put(game, cell + 0x4u, 0xFFFFFFFFu);
            put(game, cell + 0x8u, flag);
            put8(game, cell + 0xCu, 0xFFu);
            put8(game, cell + 0xDu, 0xFFu);
            put8(game, cell + 0xEu, 0xFFu);
            put8(game, cell + 0xFu, 0xFFu);
            put(game, cell + 0x10u, 0u);
            put(game, cell + 0x14u, 0u);
            cell += 0x18u;
            put(game, row - 0xF0u, 0xFFFFFFFFu);
            put(game, row - 0xECu, 0xFFFFFFFFu);
            put(game, row - 0xE8u, 0xFFFFFFFFu);
            put8(game, row - 0xE4u, 0xFFu);
            put8(game, row - 0xE3u, 0xFFu);
            put8(game, row - 0xE2u, 0xFFu);
            put8(game, row - 0xE1u, 0xFFu);
            put(game, row - 0xE0u, 0u);
            put(game, row - 0xDCu, 0u);
            put(game, row, 0xFFFFFFFFu);
            put(game, row + 0x4u, 0xFFFFFFFFu);
            put(game, row + 0x8u, 0xFFFFFFFFu);
            put8(game, row + 0xCu, 0xFFu);
            put8(game, row + 0xDu, 0xFFu);
            put8(game, row + 0xEu, 0xFFu);
            put8(game, row + 0xFu, 0xFFu);
            put(game, row + 0x10u, 0u);
            put(game, row + 0x14u, 0u);
            row += 0x18u;
        }
        put(game, cursor, 4u);
        put(game, cursor + 0x4u, 0u);
        put(game, cursor + 0x8u, 0u);
        cursor += 0xCu;
        list_base += 0xF0u;
        record_base += 0x1E0u;
    }
    u32 entry = object + 0xFD20u;
    for (u32 k = 0; k < 0x66u; ++k) {
        put(game, entry, 0xFFFFFFFFu);
        put(game, entry + 0x4u, flag);
        entry += 0x8u;
    }
}

// Initialises the object held at word(holder): formats a 0x64-length text with 0x08B86E98, releases it, then registers the
// three handlers 0x08806408, 0x08806558 and 0x08806628 under names 0x08C97DFC, 0x08C97E08 and 0x08C97E10.
GT_FUNCTION(0x088061D8u, func_088061D8, Void, (Game &game, u32 holder)) {
    Frame frame(game, 0x20u);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    adhoc_new_integer_object(game, frame.at(0u), 0x64u);
    func_08B86E98(game, object, 0x08C97DF0u, frame.at(0u));
    gt_core_holder_destroy(game, frame.at(0u));
    struct Registration {
        u32 name, handler;
    };
    const Registration registrations[3] = {{0x08C97DFCu, 0x08806408u}, {0x08C97E08u, 0x08806558u}, {0x08C97E10u, 0x08806628u}};
    for (const Registration &entry : registrations) {
        const u32 current = word(game, holder);
        if (current == 0u) gt_core_null_object_check(game);
        func_08B87108(game, current, entry.name, entry.handler);
    }
}

// Builds a counted string and a 0x38-byte block on the frame, makes a handle for the block (frame +8), registers six
// (name, function) pairs on the handle, attaches it to the object's word with 0x08A7CE50(0x08C9803C) and releases the handle.
GT_FUNCTION(0x088089D4u, func_088089D4, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    const u32 handle_slot = frame.at(0x8u);
    const u32 text = frame.at(0u);
    func_08A69B3C(game, text, 0x08C9802Cu);
    const u32 block = func_08A5BC20(game, 0x38u, 0x4u);
    func_08A7E914(game, block, text);
    put(game, frame.at(0x4u), block);
    func_08A76AB4(game, handle_slot, frame.at(0x4u));
    func_08A69D68(game, text);
    u32 handle = word(game, handle_slot);
    if (handle == 0u) gt_core_null_object_check(game);
    const u32 created = func_08808518(game);
    func_08A7CAD4(game, handle, 0x08C9803Cu, created);
    constexpr u32 kMethods[6][2] = {{0x08C98048u, 0x08808E60u}, {0x08C98050u, 0x08809608u},
                                    {0x08C98064u, 0x088095C0u}, {0x08C98070u, 0x08809574u},
                                    {0x08C9807Cu, 0x08809528u}, {0x08C9808Cu, 0x088094DCu}};
    for (const auto &method : kMethods) {
        const u32 current = word(game, handle_slot);
        if (current == 0u) gt_core_null_object_check(game);
        func_08B86FB0(game, current, method[0], method[1]);
    }
    const u32 target = word(game, object);
    if (target == 0u) gt_core_null_object_check(game);
    func_08A7CE50(game, target, handle_slot);
    gt_core_holder_destroy(game, handle_slot);
}

} // namespace gt::game
