// Structured rewrites of functions from 088040AC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088040AC {

using namespace gt::game::structured;

// Registers the pair (0x08C7C430, 0x08CE1404) with 0x08B7684C and returns 0; when the word at 0x08C7C42C is set, the
// jump target a0 becomes that address (its upper half otherwise). The jump through t9 itself is the original `lui 0x0`.
void func_088040AC(Runtime &rt, AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B7684Cu, {0x08C7C430u, 0x08CE1404u});
    }
    const u32 flag = word(rt, 0x08C7C42Cu);
    give(ctx, 0u);
    if (flag != 0u) tail_call(ctx, 0x08C7C42Cu, {0x08C7C42Cu});
    // else: the target is 0 (lui 0x0), so no call is made.
}

// Sizes the module's memory (0x08C7A940, 0x08C7A958), creates a thread at 0x08C87C78 starting at 0x08804220 with the
// configured stack size, priority and attributes, and starts it with a0 and a1. Returns 0.
void func_0880410C(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08C7A940u, {0x05050010u});
    call(rt, ctx, 0x08C7A958u, {0x00030306u});
    const u32 stack_size = word(rt, 0x08CDC59Cu);
    const u32 priority = word(rt, 0x08CDC598u) << 10;
    const u32 attributes = word(rt, 0x08CDC594u) | 0x80000000u;
    const u32 thread = call(rt, ctx, 0x08C7AA18u, {0x08C87C78u, 0x08804220u, stack_size, priority, attributes, 0u});
    call(rt, ctx, 0x08C7A9D0u, {thread, first, second});
    give(ctx, 0u);
}

// Teardown chain: runs the cleanup functions in order with the object and the extra argument, then tail-calls 0x08AC4398.
void func_088056F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x088057CCu, {self, value});
        call(rt, ctx, 0x08805B1Cu, {self, value});
        call(rt, ctx, 0x08805774u, {});
        call(rt, ctx, 0x08805B88u, {});
        call(rt, ctx, 0x08805B90u, {});
        call(rt, ctx, 0x08AC2BD8u, {});
        call(rt, ctx, 0x088057A8u, {});
        call(rt, ctx, 0x08805578u, {});
        call(rt, ctx, 0x088057F8u, {});
        call(rt, ctx, 0x08ABCE2Cu, {});
    }
    tail_call(ctx, 0x08AC4398u, {self, value});
}

// Sends the object and an argument to 0x08B2E434 and the object's word to 0x08B36264, then runs 0x08805C70 and passes a
// state with two cleared words to 0x08B19F10. Returns that last call's result.
void func_08805B1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08B2E434u, {self, value});
    call(rt, ctx, 0x08B36264u, {word(rt, self), value});
    call(rt, ctx, 0x08805C70u, {});
    const u32 state = call(rt, ctx, 0x08B19FA4u, {});
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    call(rt, ctx, 0x08B19F10u, {state, frame.at(0u), 0u});
}

// One-time setup of the entry at 0x08CE28D8 gated by the byte at 0x08CE28D0: while the byte is 0, 0x08B6441C(flag)
// decides and, when it answers nonzero, 0x08AA3034(entry), 0x08B64494(flag) and 0x08B77B1C(0x08805CEC) run. Returns entry.
void func_08805CF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 flag = 0x08CE28D0u;
    const u32 entry = 0x08CE28D8u;
    {
        GuestFrame frame(ctx, 0x10u);
        if (s8_at(rt, flag) == 0) {
            if (call(rt, ctx, 0x08B6441Cu, {flag}) != 0u) {
                call(rt, ctx, 0x08AA3034u, {entry});
                call(rt, ctx, 0x08B64494u, {flag});
                call(rt, ctx, 0x08B77B1Cu, {0x08805CECu});
            }
        }
    }
    give(ctx, entry);
}

// Clears the object (0x08B36018(object, 0, 0x10488)), then fills 90 blocks of 10 records each at +0x5550 and +0x10050
// with -1 and the flag 0x481907FF, 90 counter entries at +0x5550's block list and 102 (-1, flag) pairs at +0xFD20.
void func_08805D9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08B36018u, {object, 0u, 0x00010488u});
    const u32 flag = 0x481907FFu;
    u32 cursor = object + 0x10050u;
    u32 list_base = 0u;
    u32 record_base = 0u;
    for (u32 block = 0; block < 0x5Au; ++block) {
        u32 cell = object + list_base;
        u32 row = object + record_base + 0x5550u;
        for (u32 k = 0; k < 10u; ++k) {
            put(rt, cell, 0xFFFFFFFFu);
            put(rt, cell + 0x4u, 0xFFFFFFFFu);
            put(rt, cell + 0x8u, flag);
            put8(rt, cell + 0xCu, 0xFFu);
            put8(rt, cell + 0xDu, 0xFFu);
            put8(rt, cell + 0xEu, 0xFFu);
            put8(rt, cell + 0xFu, 0xFFu);
            put(rt, cell + 0x10u, 0u);
            put(rt, cell + 0x14u, 0u);
            cell += 0x18u;
            put(rt, row - 0xF0u, 0xFFFFFFFFu);
            put(rt, row - 0xECu, 0xFFFFFFFFu);
            put(rt, row - 0xE8u, 0xFFFFFFFFu);
            put8(rt, row - 0xE4u, 0xFFu);
            put8(rt, row - 0xE3u, 0xFFu);
            put8(rt, row - 0xE2u, 0xFFu);
            put8(rt, row - 0xE1u, 0xFFu);
            put(rt, row - 0xE0u, 0u);
            put(rt, row - 0xDCu, 0u);
            put(rt, row, 0xFFFFFFFFu);
            put(rt, row + 0x4u, 0xFFFFFFFFu);
            put(rt, row + 0x8u, 0xFFFFFFFFu);
            put8(rt, row + 0xCu, 0xFFu);
            put8(rt, row + 0xDu, 0xFFu);
            put8(rt, row + 0xEu, 0xFFu);
            put8(rt, row + 0xFu, 0xFFu);
            put(rt, row + 0x10u, 0u);
            put(rt, row + 0x14u, 0u);
            row += 0x18u;
        }
        put(rt, cursor, 4u);
        put(rt, cursor + 0x4u, 0u);
        put(rt, cursor + 0x8u, 0u);
        cursor += 0xCu;
        list_base += 0xF0u;
        record_base += 0x1E0u;
    }
    u32 entry = object + 0xFD20u;
    for (u32 k = 0; k < 0x66u; ++k) {
        put(rt, entry, 0xFFFFFFFFu);
        put(rt, entry + 0x4u, flag);
        entry += 0x8u;
    }
    give_pair(ctx, flag, 0x66u);
}

// Initialises the object held at word(holder): formats a 0x64-length text with 0x08B86E98, releases it, then registers the
// three handlers 0x08806408, 0x08806558 and 0x08806628 under names 0x08C97DFC, 0x08C97E08 and 0x08C97E10.
void func_088061D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C97DCCu});
    call(rt, ctx, 0x08A85B1Cu, {frame.at(0u), 0x64u});
    call(rt, ctx, 0x08B86E98u, {object, 0x08C97DF0u, frame.at(0u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    struct Registration {
        u32 name, handler;
    };
    const Registration registrations[3] = {{0x08C97DFCu, 0x08806408u}, {0x08C97E08u, 0x08806558u}, {0x08C97E10u, 0x08806628u}};
    for (const Registration &entry : registrations) {
        const u32 current = word(rt, holder);
        if (current == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C97DCCu});
        call(rt, ctx, 0x08B87108u, {current, entry.name, entry.handler});
    }
}

// Builds a counted string and a 0x38-byte block on the frame, makes a handle for the block (frame +8), registers six
// (name, function) pairs on the handle, attaches it to the object's word with 0x08A7CE50(0x08C9803C) and releases the handle.
void func_088089D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 handle_slot = frame.at(0x8u);
    const u32 text = frame.at(0u);
    call(rt, ctx, 0x08A69B3Cu, {text, 0x08C9802Cu});
    const u32 block = call(rt, ctx, 0x08A5BC20u, {0x38u, 0x4u});
    call(rt, ctx, 0x08A7E914u, {block, text});
    put(rt, frame.at(0x4u), block);
    call(rt, ctx, 0x08A76AB4u, {handle_slot, frame.at(0x4u)});
    call(rt, ctx, 0x08A69D68u, {text});
    u32 handle = word(rt, handle_slot);
    if (handle == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C98034u});
    const u32 created = call(rt, ctx, 0x08808518u, {});
    call(rt, ctx, 0x08A7CAD4u, {handle, 0x08C9803Cu, created});
    constexpr u32 kMethods[6][2] = {{0x08C98048u, 0x08808E60u}, {0x08C98050u, 0x08809608u},
                                    {0x08C98064u, 0x088095C0u}, {0x08C98070u, 0x08809574u},
                                    {0x08C9807Cu, 0x08809528u}, {0x08C9808Cu, 0x088094DCu}};
    for (const auto &method : kMethods) {
        const u32 current = word(rt, handle_slot);
        if (current == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C98034u});
        call(rt, ctx, 0x08B86FB0u, {current, method[0], method[1]});
    }
    const u32 target = word(rt, object);
    if (target == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C98034u});
    call(rt, ctx, 0x08A7CE50u, {target, handle_slot});
    call(rt, ctx, 0x08A5B9ECu, {handle_slot});
}

} // namespace st_088040AC
} // namespace gt::game

GT_DECOMP(0x088040ACu, gt::game::st_088040AC::func_088040AC, gt::ReturnKind::Word);
GT_DECOMP(0x0880410Cu, gt::game::st_088040AC::func_0880410C, gt::ReturnKind::Word);
GT_DECOMP(0x088056F8u, gt::game::st_088040AC::func_088056F8, gt::ReturnKind::Word);
GT_DECOMP(0x08805B1Cu, gt::game::st_088040AC::func_08805B1C, gt::ReturnKind::Word);
GT_DECOMP(0x08805CF4u, gt::game::st_088040AC::func_08805CF4, gt::ReturnKind::Word);
GT_DECOMP(0x08805D9Cu, gt::game::st_088040AC::func_08805D9C, gt::ReturnKind::Word);
GT_DECOMP(0x088061D8u, gt::game::st_088040AC::func_088061D8, gt::ReturnKind::Word);
GT_DECOMP(0x088089D4u, gt::game::st_088040AC::func_088089D4, gt::ReturnKind::Word);
