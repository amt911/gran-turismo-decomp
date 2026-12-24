// Structured rewrites of functions from 08878C78 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08878C78 {

using namespace gt::game::structured;

namespace {

// Drops a string by the address of its text (its header is 0xC below): the shared empty one is left alone, any other loses
// a use through 0x08B60804 and is freed by 0x08B93554 (with a scratch byte) when that answers zero or less.
static void release_string_025(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    if (header == 0x08D75298u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B93554u, {header, scratch});
}

} // namespace

// Script command on self (a0) with the argument list a1: the first argument is converted to a float, clamped to [0, 10]
// and passed with self's first word to 0x0886B0EC.
void func_08878C78(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arguments = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 reader = frame.at(4u);
    call(rt, ctx, 0x08AB85F0u, {reader, arguments});
    const u32 entry = call(rt, ctx, 0x08AB856Cu, {reader});
    const u64 number = call_wide(rt, ctx, 0x08B77BF4u, {entry});
    float value = call_float(rt, ctx, 0x08B71EC8u, {static_cast<u32>(number), static_cast<u32>(number >> 32)});
    if (s32_at(rt, frame.at(0xCu)) > 0) {
        if (value < 0.0f) {
            value = 0.0f;
        } else if (10.0f < value) {
            value = 10.0f;
        }
        call(rt, ctx, 0x0886B0ECu, {word(rt, self)}, {value});
    }
    give(ctx, 0x08D75298u);
    release_string_025(rt, ctx, word(rt, reader), frame.at(0u));
}

// Script command on self (a0) with the argument list a1: with arguments present, builds a new 0x78-byte object from the
// first two and hands it to the object in self's first word.
void func_08878EEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arguments = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 reader = frame.at(4u);
    call(rt, ctx, 0x08AB85F0u, {reader, arguments});
    const u32 first = call(rt, ctx, 0x08AB856Cu, {reader});
    const u32 second = call(rt, ctx, 0x08AB856Cu, {reader});
    if (s32_at(rt, frame.at(0xCu)) > 0) {
        const u32 current = call(rt, ctx, 0x0886B9A4u, {word(rt, self), 0x08CA0090u, 0u});
        if (current != 0u) call(rt, ctx, 0x0886AB7Cu, {current});
        const u32 owner = word(rt, self);
        const u32 object = call(rt, ctx, 0x08B62344u, {0x78u});
        call(rt, ctx, 0x0887EB44u, {object, second, owner});
        call(rt, ctx, 0x0887E8F0u, {object, first});
        call(rt, ctx, 0x0886ADECu, {object, 1u});
        call(rt, ctx, 0x0886B2E8u, {word(rt, self), object});
    }
    give(ctx, 0x08D75298u);
    release_string_025(rt, ctx, word(rt, reader), frame.at(0u));
}

// Script command on self (a0) with the argument list a1: looks an object up by the second argument, converts it and, when
// that succeeds, gives it the first argument through 0x0886F844.
void func_08878FF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arguments = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 reader = frame.at(4u);
    call(rt, ctx, 0x08AB85F0u, {reader, arguments});
    const u32 first = call(rt, ctx, 0x08AB856Cu, {reader});
    const u32 second = call(rt, ctx, 0x08AB856Cu, {reader});
    if (s32_at(rt, frame.at(0xCu)) > 0) {
        const u32 found = call(rt, ctx, 0x088756F0u, {self, 0u, second});
        if (found != 0u) {
            const u32 part = call(rt, ctx, 0x0886A9A0u, {found, 1u});
            const u32 target = call(rt, ctx, 0x08B9A72Cu, {part});
            if (target != 0u) call(rt, ctx, 0x0886F844u, {target, first});
        }
    }
    give(ctx, 0x08D75298u);
    release_string_025(rt, ctx, word(rt, reader), frame.at(0u));
}

// Script command on self (a0) with the argument list a1: the first argument is an index, the second names an object; the
// index is passed to 0x088852DC on that object's part 2.
void func_08879410(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arguments = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 reader = frame.at(4u);
    call(rt, ctx, 0x08AB85F0u, {reader, arguments});
    const u32 entry = call(rt, ctx, 0x08AB856Cu, {reader});
    const u32 index = call(rt, ctx, 0x08B77BFCu, {entry});
    const u32 key = call(rt, ctx, 0x08AB856Cu, {reader});
    if (s32_at(rt, frame.at(0xCu)) > 0) {
        const u32 found = call(rt, ctx, 0x088756F0u, {self, 0x08CA008Cu, key});
        if (found != 0u) {
            const u32 part = call(rt, ctx, 0x0886A9A0u, {found, 2u});
            if (part != 0u) call(rt, ctx, 0x088852DCu, {part, index});
        }
    }
    give(ctx, 0x08D75298u);
    release_string_025(rt, ctx, word(rt, reader), frame.at(0u));
}

// For a non-empty C string a1: 0x0886C798 builds a string from it for self (a0), 0x08876850 uses it and it is dropped.
void func_08879D98(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    if (s8_at(rt, source) == 0) {
        give(ctx, 0u);
        return;
    }
    const u32 text = frame.at(4u);
    call(rt, ctx, 0x0886C798u, {text, word(rt, self), source});
    call(rt, ctx, 0x08876850u, {self, word(rt, text)});
    give(ctx, 0x08D75298u);
    release_string_025(rt, ctx, word(rt, text), frame.at(0u));
}

// Script command on self (a0) with the argument list a1: finds an object by the second argument and calls 0x0887F7E8 on it
// with a string made from the first.
void func_0887A400(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arguments = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 reader = frame.at(8u);
    call(rt, ctx, 0x08AB85F0u, {reader, arguments});
    const u32 first = call(rt, ctx, 0x08AB856Cu, {reader});
    const u32 second = call(rt, ctx, 0x08AB856Cu, {reader});
    if (s32_at(rt, frame.at(0x10u)) > 0) {
        const u32 object = call(rt, ctx, 0x08875860u, {self, second});
        if (object != 0u) {
            const u32 text = frame.at(4u);
            call(rt, ctx, 0x0886C798u, {text, word(rt, self), first});
            call(rt, ctx, 0x0887F7E8u, {object, word(rt, text), 0u});
            give(ctx, 0x08D70000u);
            release_string_025(rt, ctx, word(rt, text), frame.at(1u));
            release_string_025(rt, ctx, word(rt, reader), frame.at(0u));
            return;
        }
    }
    give(ctx, 0x08D75298u);
    release_string_025(rt, ctx, word(rt, reader), frame.at(0u));
}

// Script command on self (a0) with the argument list a1: makes a string from the first argument and passes it to
// 0x0886B180 on the object in self's first word.
void func_0887A518(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arguments = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 reader = frame.at(8u);
    call(rt, ctx, 0x08AB85F0u, {reader, arguments});
    const u32 key = call(rt, ctx, 0x08AB856Cu, {reader});
    if (s32_at(rt, frame.at(0x10u)) > 0) {
        const u32 text = frame.at(4u);
        call(rt, ctx, 0x0886C798u, {text, word(rt, self), key});
        call(rt, ctx, 0x0886B180u, {word(rt, self), word(rt, text)});
        give(ctx, 0x08D70000u);
        release_string_025(rt, ctx, word(rt, text), frame.at(1u));
    } else {
        give(ctx, 0x08D75298u);
    }
    release_string_025(rt, ctx, word(rt, reader), frame.at(0u));
}

// Script command on self (a0) with the argument list a1: finds an object by the second argument (null if it is empty) and
// calls 0x0887EE68 on it with a string made from the first.
void func_0887A600(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arguments = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 reader = frame.at(8u);
    call(rt, ctx, 0x08AB85F0u, {reader, arguments});
    const u32 first = call(rt, ctx, 0x08AB856Cu, {reader});
    u32 name = call(rt, ctx, 0x08AB856Cu, {reader});
    if (name != 0u && s8_at(rt, name) == 0) name = 0u;
    const u32 object = call(rt, ctx, 0x088756F0u, {self, 0x08CA0088u, name});
    if (object != 0u) {
        const u32 text = frame.at(4u);
        call(rt, ctx, 0x0886C798u, {text, word(rt, self), first});
        call(rt, ctx, 0x0887EE68u, {object, word(rt, text), 0u});
        give(ctx, 0x08D70000u);
        release_string_025(rt, ctx, word(rt, text), frame.at(1u));
    } else {
        give(ctx, 0x08D70000u);
    }
    release_string_025(rt, ctx, word(rt, reader), frame.at(0u));
}

// Script command on self (a0) with the argument list a1: finds the object named by 0x08CA0084 / 0x08CA0074 and calls
// 0x0886DF08 on it with a string made from the first argument.
void func_0887A70C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arguments = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 reader = frame.at(8u);
    call(rt, ctx, 0x08AB85F0u, {reader, arguments});
    const u32 key = call(rt, ctx, 0x08AB856Cu, {reader});
    if (s32_at(rt, frame.at(0x10u)) > 0) {
        const u32 object = call(rt, ctx, 0x088756F0u, {self, 0x08CA0084u, 0x08CA0074u});
        if (object != 0u) {
            const u32 text = frame.at(4u);
            call(rt, ctx, 0x0886C798u, {text, word(rt, self), key});
            call(rt, ctx, 0x0886DF08u, {object, word(rt, text), 0u});
            give(ctx, 0x08D70000u);
            release_string_025(rt, ctx, word(rt, text), frame.at(1u));
        } else {
            give(ctx, 0x08D70000u);
        }
    } else {
        give(ctx, 0x08D75298u);
    }
    release_string_025(rt, ctx, word(rt, reader), frame.at(0u));
}

// Script command on self (a0) with the argument list a1: finds the object named by 0x08CA0070 / 0x08CA0074 and calls
// 0x0886EB48 on it with a string made from the first argument.
void func_0887A950(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arguments = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 reader = frame.at(8u);
    call(rt, ctx, 0x08AB85F0u, {reader, arguments});
    const u32 key = call(rt, ctx, 0x08AB856Cu, {reader});
    if (s32_at(rt, frame.at(0x10u)) > 0) {
        const u32 object = call(rt, ctx, 0x088756F0u, {self, 0x08CA0070u, 0x08CA0074u});
        if (object != 0u) {
            const u32 text = frame.at(4u);
            call(rt, ctx, 0x0886C798u, {text, word(rt, self), key});
            call(rt, ctx, 0x0886EB48u, {object, word(rt, text), 0u});
            give(ctx, 0x08D70000u);
            release_string_025(rt, ctx, word(rt, text), frame.at(1u));
        } else {
            give(ctx, 0x08D70000u);
        }
    } else {
        give(ctx, 0x08D75298u);
    }
    release_string_025(rt, ctx, word(rt, reader), frame.at(0u));
}

// Constructor of the holder a0: a new 0x368-byte table (word 0 = a1, two runs of 12-byte slots, two halfwords) goes to
// +4, and the static object at 0x08D75400, set up on first use, to +8.
void func_0887C6AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, 0x08CBFE88u);
    const u32 table = call(rt, ctx, 0x08B62344u, {0x368u});
    put(rt, table, value);
    u32 slot = table + 4u;
    for (u32 i = 0u; i < 0x18u; ++i, slot += 0xCu) call(rt, ctx, 0x08AC26A4u, {slot + 8u, 0u});
    slot = table + 0x124u;
    for (u32 i = 0u; i < 0x30u; ++i, slot += 0xCu) call(rt, ctx, 0x08AC26A4u, {slot + 8u, 0u});
    put16(rt, table + 0x364u, 0u);
    put16(rt, table + 0x366u, 0u);
    put(rt, self + 4u, table);
    const u32 guard = 0x08D753F8u;
    if (s8_at(rt, guard) == 0 && call(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {
        put(rt, 0x08D75400u, 0x08CBFED8u);
        give(ctx, 0x08CBFED8u);
        call(rt, ctx, 0x08B64494u, {guard});
    } else {
        give(ctx, 0x08D70000u);
    }
    put(rt, self + 8u, 0x08D75400u);
}

// Returns 1 when 0x08B19E4C accepts each of the a1 floats at a2 for the entry of the same index that 0x08B196B8 looks up in
// table a3 (through the object at a0 + 4); 0 at the first missing entry or rejected value.
void func_0887CCA8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    u32 values = argument(ctx, 2);
    const u32 table = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    const u32 scratch = frame.at(0u);
    const u32 outer = frame.at(0xCu);
    const u32 holder = frame.at(0x18u);
    call(rt, ctx, 0x08B9CC58u, {outer, word(rt, self + 4u)});
    u32 result = 1u;
    if (count > 0) {
        s32 index = 0;
        do {
            call(rt, ctx, 0x08B18A58u, {scratch, outer});
            call(rt, ctx, 0x08B196B8u, {holder, scratch, table, static_cast<u32>(index)});
            call(rt, ctx, 0x08B18A98u, {scratch});
            const u32 found = word(rt, holder);
            ++index;
            bool accepted = false;
            if (found != 0u) {
                const float value = float_at(rt, values);
                values += 4u;
                accepted = call(rt, ctx, 0x08B19E4Cu, {holder}, {value}) != 0u;
            }
            call(rt, ctx, 0x08B18A98u, {holder});
            if (!accepted) {
                result = 0u;
                break;
            }
        } while (count != index);
    }
    call(rt, ctx, 0x08B18A98u, {outer});
    give(ctx, result);
}

} // namespace st_08878C78
} // namespace gt::game

GT_DECOMP(0x08878C78u, gt::game::st_08878C78::func_08878C78, gt::ReturnKind::Word);
GT_DECOMP(0x08878EECu, gt::game::st_08878C78::func_08878EEC, gt::ReturnKind::Word);
GT_DECOMP(0x08878FF8u, gt::game::st_08878C78::func_08878FF8, gt::ReturnKind::Word);
GT_DECOMP(0x08879410u, gt::game::st_08878C78::func_08879410, gt::ReturnKind::Word);
GT_DECOMP(0x08879D98u, gt::game::st_08878C78::func_08879D98, gt::ReturnKind::Word);
GT_DECOMP(0x0887A400u, gt::game::st_08878C78::func_0887A400, gt::ReturnKind::Word);
GT_DECOMP(0x0887A518u, gt::game::st_08878C78::func_0887A518, gt::ReturnKind::Word);
GT_DECOMP(0x0887A600u, gt::game::st_08878C78::func_0887A600, gt::ReturnKind::Word);
GT_DECOMP(0x0887A70Cu, gt::game::st_08878C78::func_0887A70C, gt::ReturnKind::Word);
GT_DECOMP(0x0887A950u, gt::game::st_08878C78::func_0887A950, gt::ReturnKind::Word);
GT_DECOMP(0x0887C6ACu, gt::game::st_08878C78::func_0887C6AC, gt::ReturnKind::Word);
GT_DECOMP(0x0887CCA8u, gt::game::st_08878C78::func_0887CCA8, gt::ReturnKind::Word);
