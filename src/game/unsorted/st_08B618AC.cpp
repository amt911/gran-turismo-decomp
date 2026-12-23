// Structured rewrites of functions from 08B618AC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B618AC {

using namespace gt::game::structured;

namespace {

// What the search of the language-specific data found for the frame.
struct Handler_646 {
    u32 kind;     // 1 terminate, 2 cleanup only, 3 handler
    s32 selector; // the type filter of the matching action
    u32 landing;  // the landing pad address
    u32 action;   // the action record that matched
};

// Looks up the call site that covers the current instruction and walks its actions. False: nothing for this frame.
// `work` is the 0x80-byte frame of 0x08B63BEC: +0 the thrown object, +4..+0x10 the decoded values, +0x14 the parsed header.
static bool find_handler_646(Runtime &rt, AllegrexContext &ctx, u32 work, u32 context, u32 lsda, u32 exception, u32 actions,
                             bool native, Handler_646 &found) {
    const u32 header = work + 0x14u;
    const u32 call_start = work + 4u, call_action = work + 8u, call_landing = work + 0xCu, call_length = work + 0x10u;
    u32 position = call(rt, ctx, 0x08B637DCu, {context, lsda, header});
    put(rt, work + 0x1Cu, call(rt, ctx, 0x08B63574u, {u8_at(rt, work + 0x28u), context}));
    const u32 ip = call(rt, ctx, 0x08B72A14u, {context}) - 1u;

    bool covered = false;
    while (position < word(rt, work + 0x24u)) {
        for (const u32 out : {call_start, call_length, call_landing}) {
            const u32 encoding = u8_at(rt, work + 0x29u);
            const u32 base = call(rt, ctx, 0x08B63574u, {encoding, 0u});
            position = call(rt, ctx, 0x08B636A0u, {encoding, base, position, out});
        }
        position = call(rt, ctx, 0x08B63614u, {position, call_action});
        const u32 start = word(rt, header) + word(rt, call_start);
        if (ip < start) break;  // the table is sorted: no later entry covers it
        if (ip < start + word(rt, call_length)) {
            covered = true;
            break;
        }
    }
    if (!covered) {
        found = {1u, 0, 0u, 0u};
        return true;
    }

    found.landing = word(rt, call_landing) != 0u ? word(rt, call_landing) + word(rt, work + 0x18u) : 0u;
    u32 action = word(rt, call_action) != 0u ? word(rt, work + 0x24u) + word(rt, call_action) - 1u : 0u;
    if (found.landing == 0u) return false;
    found.kind = 2u;
    found.selector = 0;
    found.action = action;
    if (action == 0u) return true;

    const u32 thrown = (actions & 8u) == 0u && native ? word(rt, exception) : 0u;
    bool cleanup = false;
    for (;;) {
        const u32 after_filter = call(rt, ctx, 0x08B63648u, {action, work + 8u});
        call(rt, ctx, 0x08B63648u, {after_filter, work + 0xCu});
        const s32 filter = s32_at(rt, work + 8u);
        bool matches = false;
        if (filter == 0) {
            cleanup = true;
        } else if (filter > 0) {
            const u32 type = call(rt, ctx, 0x08B63924u, {header, static_cast<u32>(filter)});
            matches = type == 0u || (thrown != 0u && call(rt, ctx, 0x08B639D8u, {type, thrown, work}) != 0u);
        } else if (thrown == 0u) {
            call(rt, ctx, 0x08B63614u, {word(rt, work + 0x20u) - static_cast<u32>(filter) - 1u, work + 0x10u});
            matches = word(rt, work + 0x10u) == 0u;
        } else {
            const u32 allowed = call(rt, ctx, 0x08B63A70u, {header, thrown, word(rt, work), static_cast<u32>(filter)});
            matches = ((allowed ^ 1u) & 0xFFu) != 0u;
        }
        if (matches) {
            found.kind = 3u;
            found.selector = s32_at(rt, work + 8u);
            found.action = action;
            return true;
        }
        const u32 next = word(rt, work + 0xCu);
        if (next == 0u) {
            found.action = action;
            return cleanup;
        }
        action = after_filter + next;
    }
}

} // namespace

// 64-bit result (sign-extended) of 0x08B7E88C on what 0x08B61664 gives for `object`, when the 64-bit value (a2 low, a3 high) is
// 0..0x7FFFFFFF or 0xFFFFFFFF80000000..-1; otherwise -1. t0 goes on to 0x08B7E88C.
void func_08B618AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 low = argument(ctx, 2);
    const s32 high = signed_of(argument(ctx, 3));
    const u32 extra = argument(ctx, 4);
    GuestFrame frame(ctx, 0x10u);
    const bool in_range = (high == 0 && signed_of(low) >= 0) || (high == -1 && low >= 0x80000000u);
    if (!in_range) {
        give_pair(ctx, 0xFFFFFFFFu, 0xFFFFFFFFu);
        return;
    }
    const u32 source = call(rt, ctx, 0x08B61664u, {object, argument(ctx, 1), 0xFFFFFFFFu, 0xFFFFFFFFu});
    const u32 value = call(rt, ctx, 0x08B7E88Cu, {source, low, extra});
    give_pair(ctx, value, static_cast<u32>(signed_of(value) >> 31));
}

// Destroys a list: 0x08B733F0 on the payload (+0x30) of every node from the head at list+0 (next at +0x10), then frees the list.
void func_08B61FC8(Runtime &rt, AllegrexContext &ctx) {
    const u32 list = argument(ctx, 0);
    if (list == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        Saved saved(rt, ctx, frame, {{31u, 0x8u}, {16u, 0x0u}, {17u, 0x4u}});
        u32 node = word(rt, list);
        while (node != 0u) {
            const u32 next = word(rt, node + 0x10u);
            call(rt, ctx, 0x08B733F0u, {node + 0x30u});
            node = next;
        }
    }
    tail_call(ctx, guest::free, {list});
}

// If the state word at 0x08CE0E04 is set (a negative one is first handled by 0x08B62038), allocates 8 bytes and calls 0x08B6459C.
// Returns 0x08D721A8.
void func_08B62100(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    s32 state = s32_at(rt, 0x08CE0E04u);
    if (state < 0) {
        give(ctx, static_cast<u32>(state));
        call(rt, ctx, 0x08B62038u);
        state = s32_at(rt, 0x08CE0E04u);
    }
    if (state != 0) {
        give(ctx, static_cast<u32>(state));
        call(rt, ctx, guest::malloc, {8u});
        call(rt, ctx, 0x08B6459Cu);
    }
    give(ctx, 0x08D721A8u);
}

// Returns 1 when the third and fifth arguments differ, else 6.
void func_08B62778(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, argument(ctx, 4) != argument(ctx, 2) ? 1u : 6u);
}

// Returns 6 when the fifth argument equals the third and other+4 matches object+4; otherwise forwards to slot 0x20 of the
// inner object at object+8, passing the object itself last.
void func_08B62804(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 kind = argument(ctx, 2);
    const u32 other = argument(ctx, 3);
    const u32 wanted = argument(ctx, 4);
    if (wanted == kind) {
        const u32 theirs = word(rt, other + 4u);
        if (word(rt, object + 4u) == theirs) {
            give(ctx, 6u);
            return;
        }
    }
    const u32 inner = word(rt, object + 8u);
    const u32 method = word(rt, word(rt, inner) + 0x20u);
    give(ctx, method);
    tail_call(ctx, method, {inner, argument(ctx, 1), kind, other, wanted, object});
}

// The C++ exception personality routine: (version, actions, class low, class high, exception header, unwind context).
// Returns 3 bad version, 6 handler found, 7 install context, 8 continue unwinding; a handler that may not run terminates.
void func_08B63BEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 version = argument(ctx, 0);
    const u32 actions = argument(ctx, 1);
    const u32 class_low = argument(ctx, 2);
    const u32 class_high = argument(ctx, 3);
    const u32 header = argument(ctx, 4);
    const u32 context = argument(ctx, 5);
    GuestFrame frame(ctx, 0x80u);
    const u32 work = frame.at(0u);
    const u32 exception = header - 0x30u;
    put(rt, work, header + 0x20u);
    if (version != 1u) {
        give(ctx, 3u);
        return;
    }
    const bool native = class_low == 0x432B2B00u && class_high == 0x474E5543u;

    Handler_646 found{};
    u32 lsda = 0u;
    if (actions == 6u && native) {
        // The handler frame, on the second pass: what the search saved in the exception.
        lsda = word(rt, exception + 0x20u);
        found.landing = word(rt, exception + 0x24u);
        found.selector = s32_at(rt, exception + 0x18u);
        found.kind = found.landing != 0u ? 3u : 1u;
    } else {
        lsda = call(rt, ctx, 0x08B72A24u, {context});
        if (lsda == 0u || !find_handler_646(rt, ctx, work, context, lsda, exception, actions, native, found)) {
            give(ctx, 8u);
            return;
        }
        if ((actions & 1u) != 0u) {  // search phase
            if (found.kind == 2u) {
                give(ctx, 8u);
                return;
            }
            if (!native) {
                give(ctx, 6u);
                return;
            }
            put(rt, exception + 0x18u, static_cast<u32>(found.selector));
            put(rt, exception + 0x20u, lsda);
            put(rt, exception + 0x24u, found.landing);
            put(rt, exception + 0x1Cu, found.action);
            put(rt, exception + 0x28u, word(rt, work));
            give(ctx, 6u);
            return;
        }
    }

    const bool catchable = (actions & 8u) == 0u && native;
    bool fatal = found.kind == 1u;
    if (catchable) {
        if (!fatal && found.selector < 0) {
            call(rt, ctx, 0x08B637DCu, {context, lsda, work + 0x14u});
            put(rt, exception + 0x24u, call(rt, ctx, 0x08B63574u, {u8_at(rt, work + 0x28u), context}));
        }
    } else {
        if (!fatal && found.selector < 0) {
            call(rt, ctx, 0x08B645CCu);
            fatal = true;
        }
        if (fatal) call(rt, ctx, 0x08B6459Cu);
    }
    if (!fatal) {
        call(rt, ctx, 0x08B729C4u, {context, 4u, exception + 0x30u});
        call(rt, ctx, 0x08B729C4u, {context, 5u, static_cast<u32>(found.selector)});
        call(rt, ctx, 0x08B72A1Cu, {context, found.landing});
        give(ctx, 7u);
        return;
    }
    call(rt, ctx, 0x08B62198u, {exception + 0x30u});
    call(rt, ctx, 0x08B64564u, {word(rt, exception + 0x0Cu)});
    call(rt, ctx, 0x08B62198u);
    call(rt, ctx, 0x08B6459Cu);
    const u32 object = argument(ctx, 0);
    call(rt, ctx, 0x08B62260u);
    gt::throw_call(frame, ctx, 0x08B75710u, 0x08B640F4u, {object});
}

// Runs a handler function (given itself as argument), then 0x08B77B04, which does not return.
void func_08B64564(Runtime &rt, AllegrexContext &ctx) {
    const u32 function = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
    call(rt, ctx, function, {function});
    gt::throw_call(frame, ctx, 0x08B77B04u, 0x08B6457Cu, {});
}

// Stores the third argument through the fifth and the sixth through the eighth; returns 3.
void func_08B6466C(Runtime &rt, AllegrexContext &ctx) {
    put(rt, argument(ctx, 4), argument(ctx, 2));
    put(rt, argument(ctx, 7), argument(ctx, 5));
    give(ctx, 3u);
}

// Stores the third argument through the fifth; returns 3.
void func_08B6467C(Runtime &rt, AllegrexContext &ctx) {
    put(rt, argument(ctx, 4), argument(ctx, 2));
    give(ctx, 3u);
}

// Stores the third argument through the fifth and the sixth through the eighth; returns 3.
void func_08B64688(Runtime &rt, AllegrexContext &ctx) {
    put(rt, argument(ctx, 4), argument(ctx, 2));
    put(rt, argument(ctx, 7), argument(ctx, 5));
    give(ctx, 3u);
}

// Returns the smaller (unsigned) of a3 - a2 and the fifth argument.
void func_08B646A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 span = argument(ctx, 3) - argument(ctx, 2);
    const u32 limit = argument(ctx, 4);
    give(ctx, span < limit ? span : limit);
}

// Constructor (vtable 0x08CDC170): object, -, buffer (null: taken from 0x08B64CC0), byte flag, enabled. Clears two 256-byte areas.
void func_08B650AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 buffer = argument(ctx, 2);
    const u32 byte_flag = argument(ctx, 3) & 0xFFu;
    const u32 enabled = argument(ctx, 4) != 0u ? 1u : 0u;
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    put(rt, object + 4u, enabled);
    put(rt, object, 0x08CDC170u);
    put8(rt, object + 0xCu, buffer != 0u && byte_flag != 0u ? 1u : 0u);
    put(rt, object + 0x10u, 0u);
    put(rt, object + 0x14u, 0u);
    if (buffer != 0u) {
        put(rt, object + 0x18u, buffer);
    } else {
        give(ctx, 0x08CDC170u);
        put(rt, object + 0x18u, call(rt, ctx, 0x08B64CC0u, {object, argument(ctx, 1), 0u, byte_flag, enabled}));
    }
    call(rt, ctx, guest::memset, {object + 0x1Du, 0u, 0x100u});
    put8(rt, object + 0x1Cu, 0u);
    call(rt, ctx, guest::memset, {object + 0x11Du, 0u, 0x100u});
    put8(rt, object + 0x21Du, 0u);
}

} // namespace st_08B618AC
} // namespace gt::game

GT_DECOMP(0x08B618ACu, gt::game::st_08B618AC::func_08B618AC, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08B61FC8u, gt::game::st_08B618AC::func_08B61FC8, gt::ReturnKind::Word);
GT_DECOMP(0x08B62100u, gt::game::st_08B618AC::func_08B62100, gt::ReturnKind::Word);
GT_DECOMP(0x08B62778u, gt::game::st_08B618AC::func_08B62778, gt::ReturnKind::Word);
GT_DECOMP(0x08B62804u, gt::game::st_08B618AC::func_08B62804, gt::ReturnKind::Word);
GT_DECOMP(0x08B63BECu, gt::game::st_08B618AC::func_08B63BEC, gt::ReturnKind::Word);
GT_DECOMP(0x08B64564u, gt::game::st_08B618AC::func_08B64564, gt::ReturnKind::Word);
GT_DECOMP(0x08B6466Cu, gt::game::st_08B618AC::func_08B6466C, gt::ReturnKind::Word);
GT_DECOMP(0x08B6467Cu, gt::game::st_08B618AC::func_08B6467C, gt::ReturnKind::Word);
GT_DECOMP(0x08B64688u, gt::game::st_08B618AC::func_08B64688, gt::ReturnKind::Word);
GT_DECOMP(0x08B646A8u, gt::game::st_08B618AC::func_08B646A8, gt::ReturnKind::Word);
GT_DECOMP(0x08B650ACu, gt::game::st_08B618AC::func_08B650AC, gt::ReturnKind::Void);
