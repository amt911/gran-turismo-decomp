// Functions from 08C44000 on, in address order.
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08C44538u, func_08C44538, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08C44540u, func_08C44540, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C44548u, func_08C44548, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C44550u, func_08C44550, Word, (Game &, u32 first)) {
    return first;
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08C44558u, func_08C44558, Word, (Game &game, u32 a0)) {
    return func_08C44560(game, a0 - 0x28u);
}

// Returns `this` adjusted by -0x28 (the jump target is the next two instructions).
GT_FUNCTION(0x08C44560u, func_08C44560, Word, (Game &game, u32 a0)) {
    static_cast<void>(game.rt);
    return a0;
}

GT_FUNCTION(0x08C44568u, func_08C44568, Word, (Game &, u32 first)) {
    return first;
}

// Forwards to virtual slot +0x48 with zeros as fourth and fifth arguments.
GT_FUNCTION(0x08C44570u, func_08C44570, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 vtable = word(game, a0);
    const u32 target = word(game, vtable + 0x48u);
    low_word_before(game, target);
    return call_pointer(game, target, {a0, a1, a2, 0u, 0u}).v0;
}

GT_FUNCTION(0x08C44588u, func_08C44588, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08C44590u, func_08C44590, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08C44598u, func_08C44598, Word, (Game &, u32 first)) {
    return first;
}

// Adjusts this by -0xD4 and jumps to 08C445A8.
GT_FUNCTION(0x08C445A0u, func_08C445A0, Word, (Game &game, u32 a0)) {
    return func_08C445A8(game, a0 - 0xD4u);
}

// Returns its object.
GT_FUNCTION(0x08C445A8u, func_08C445A8, Word, (Game &, u32 a0)) {
    return a0;
}

GT_FUNCTION(0x08C445B0u, func_08C445B0, Void, (Game &game, u32 a0, u32 a1)) {
    func_08AFA974(game, a0 + 0xFFFFFF2Cu, a1);
}

// Function-local static: built on first use.
GT_FUNCTION(0x08C445B8u, func_08C445B8, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (u8_at(game, 0x08D74FC0u) == 0u && static_cast<u32>(func_08B6441C(game, 0x08D74FC0u)) != 0u) {
        put(game, 0x08D7728Cu + 0x8u, 0x08CD7988u);
        put(game, 0x08D7728Cu + 0x4u, 0x08D77298u);
        put(game, 0x08D7728Cu, 0u);
        func_08B64494(game, 0x08D74FC0u);
    }
    return 0x08D7728Cu;
}

GT_FUNCTION(0x08C4462Cu, func_08C4462C, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    {
        if (u8_at(game, 0x08D74FC8u) == 0u && static_cast<u32>(func_08B6441C(game, 0x08D74FC8u)) != 0u) {
            put(game, 0x08D7729Cu + 8u, 0x08CD7988u);
            put(game, 0x08D7729Cu + 4u, 0x08D772A8u);
            put(game, 0x08D7729Cu, 0u);
            func_08B64494(game, 0x08D74FC8u);
        }
        return 0x08D7729Cu;
    }
}

GT_FUNCTION(0x08C446A0u, func_08C446A0, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08AFABF4(game, a0 + 0xFFFFFFD8u, a1);
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08C446A8u, func_08C446A8, Void, (Game &game, u32 a0)) {
    func_08C446B0(game, a0 - 0xD4u);
}

// Thunk from the second base: resets both vtables, runs the base clean-up and frees the object.
GT_FUNCTION(0x08C446B0u, func_08C446B0, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CD78F8u);
        put(game, self + 0xD4u, 0x08CBF428u);
        func_08AFB12C(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C446F0u, func_08C446F0, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBF428u);
    return 0x08CBF428u;
}

GT_FUNCTION(0x08C44700u, func_08C44700, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBF428u);
    func_08B64654(game, self);
}

// func_08C4462C with other constants:
GT_FUNCTION(0x08C44710u, func_08C44710, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    {
        if (u8_at(game, 0x08D74FC8u) == 0u && static_cast<u32>(func_08B6441C(game, 0x08D74FC8u)) != 0u) {
            put(game, 0x08D7729Cu + 8u, 0x08CD7988u);
            put(game, 0x08D7729Cu + 4u, 0x08D772A8u);
            put(game, 0x08D7729Cu, 0u);
            func_08B64494(game, 0x08D74FC8u);
        }
        return 0x08D7729Cu;
    }
}

GT_FUNCTION(0x08C44784u, func_08C44784, Word, (Game &game)) {
    return func_08C44710(game);
}

// Builds two type-information style static objects once, the first one's base before it.
GT_FUNCTION(0x08C4478Cu, func_08C4478C, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (u8_at(game, 0x08D74FA8u) == 0u && static_cast<u32>(func_08B6441C(game, 0x08D74FA8u)) != 0u) {
        if (u8_at(game, 0x08D74FC8u) == 0u && static_cast<u32>(func_08B6441C(game, 0x08D74FC8u)) != 0u) {
            put(game, 0x08D7729Cu + 0x8u, 0x08CD7988u);
            put(game, 0x08D7729Cu + 0x4u, 0x08D772A8u);
            put(game, 0x08D7729Cu, 0u);
            func_08B64494(game, 0x08D74FC8u);
        }
        put(game, 0x08D772B8u, 0x08D7729Cu);
        func_08B64494(game, 0x08D74FA8u);
    }
    if (u8_at(game, 0x08D74FA0u) == 0u && static_cast<u32>(func_08B6441C(game, 0x08D74FA0u)) != 0u) {
        put(game, 0x08D772ACu + 0x8u, 0x08CD7988u);
        put(game, 0x08D772ACu + 0x4u, 0x08D772B8u);
        put(game, 0x08D772ACu, 0u);
        func_08B64494(game, 0x08D74FA0u);
    }
    return 0x08D772ACu;
}

GT_FUNCTION(0x08C448F8u, func_08C448F8, Word, (Game &game)) {
    return func_08C44884(game);
}

// func_08C45B60 with other constants:
GT_FUNCTION(0x08C44900u, func_08C44900, Word, (Game &game)) {
    Frame frame(game, 0x20u);
    if (u8_at(game, 0x08D74FB8u) == 0u && static_cast<u32>(func_08B6441C(game, 0x08D74FB8u)) != 0u) {
        if (u8_at(game, 0x08D74FC8u) == 0u && static_cast<u32>(func_08B6441C(game, 0x08D74FC8u)) != 0u) {
            put(game, 0x08D7729Cu + 0x8u, 0x08CD7988u);
            put(game, 0x08D7729Cu + 0x4u, 0x08D772A8u);
            put(game, 0x08D7729Cu, 0u);
            func_08B64494(game, 0x08D74FC8u);
        }
        const u32 second = u8_at(game, 0x08D74FC0u);
        put(game, 0x08D772CCu, 0x08D7729Cu);
        if (second == 0u && static_cast<u32>(func_08B6441C(game, 0x08D74FC0u)) != 0u) {
            put(game, 0x08D7728Cu + 0x8u, 0x08CD7988u);
            put(game, 0x08D7728Cu + 0x4u, 0x08D77298u);
            put(game, 0x08D7728Cu, 0u);
            func_08B64494(game, 0x08D74FC0u);
        }
        put(game, 0x08D772CCu + 0x4u, 0x08D7728Cu);
        func_08B64494(game, 0x08D74FB8u);
    }
    if (u8_at(game, 0x08D74FB0u) == 0u && static_cast<u32>(func_08B6441C(game, 0x08D74FB0u)) != 0u) {
        put(game, 0x08D772C0u + 0x8u, 0x08CD798Cu);
        put(game, 0x08D772C0u + 0x4u, 0x08D772CCu);
        put(game, 0x08D772C0u, 0u);
        func_08B64494(game, 0x08D74FB0u);
    }
    return 0x08D772C0u;
}

GT_FUNCTION(0x08C44B50u, func_08C44B50, Word, (Game &game)) {
    return func_08C44A58(game);
}

GT_FUNCTION(0x08C44E58u, func_08C44E58, Word, (Game &game)) {
    return func_08C44CD8(game);
}

// One-time construction of a tree of guarded static objects and their links.
GT_FUNCTION(0x08C44E60u, func_08C44E60, Word, (Game &game)) {
    Frame frame(game, 0x20u);
    if (u8_at(game, 0x08D74F88u) == 0u && static_cast<u32>(func_08B6441C(game, 0x08D74F88u)) != 0u) {
        if (u8_at(game, 0x08D74F98u) == 0u && static_cast<u32>(func_08B6441C(game, 0x08D74F98u)) != 0u) {
            if (u8_at(game, 0x08D74FA8u) == 0u && static_cast<u32>(func_08B6441C(game, 0x08D74FA8u)) != 0u) {
                if (u8_at(game, 0x08D74FC8u) == 0u && static_cast<u32>(func_08B6441C(game, 0x08D74FC8u)) != 0u) {
                    put(game, 0x08D772A4u, 0x08CD7988u);
                    put(game, 0x08D772A0u, 0x08D772A8u);
                    put(game, 0x08D7729Cu, 0u);
                    func_08B64494(game, 0x08D74FC8u);
                }
                put(game, 0x08D772B8u, 0x08D7729Cu);
                func_08B64494(game, 0x08D74FA8u);
            }
            if (u8_at(game, 0x08D74FA0u) == 0u && static_cast<u32>(func_08B6441C(game, 0x08D74FA0u)) != 0u) {
                put(game, 0x08D772B4u, 0x08CD7988u);
                put(game, 0x08D772B0u, 0x08D772B8u);
                put(game, 0x08D772ACu, 0u);
                func_08B64494(game, 0x08D74FA0u);
            }
            put(game, 0x08D772E4u, 0x08D772ACu);
            func_08B64494(game, 0x08D74F98u);
        }
        if (u8_at(game, 0x08D74F90u) == 0u && static_cast<u32>(func_08B6441C(game, 0x08D74F90u)) != 0u) {
            put(game, 0x08D772E0u, 0x08CD7994u);
            put(game, 0x08D772DCu, 0x08D772E4u);
            put(game, 0x08D772D8u, 0u);
            func_08B64494(game, 0x08D74F90u);
        }
        put(game, 0x08D772F8u, 0x08D772D8u);
        func_08B64494(game, 0x08D74F88u);
    }
    if (u8_at(game, 0x08D74F80u) == 0u && static_cast<u32>(func_08B6441C(game, 0x08D74F80u)) != 0u) {
        put(game, 0x08D772F4u, 0x08CD7998u);
        put(game, 0x08D772F0u, 0x08D772F8u);
        put(game, 0x08D772ECu, 0u);
        func_08B64494(game, 0x08D74F80u);
    }
    return 0x08D772ECu;
}

// func_08C45068(): the one-time registration guards of the six typeinfo blocks D_08D74F78, D_08D74F98, D_08D74FA8,
// D_08D74FC8 (inside D_08D74FA8's), D_08D74FA0, D_08D74F90 and D_08D74F70: each byte guard, then func_08B6441C and
// func_08B64494, and the block at D_08D7729C / D_08D772AC / D_08D772D8 / D_08D77300 gets its vtable word (+8), its
// next word (+4) and a zero. v0 = D_08D77300 on the way out.
GT_FUNCTION(0x08C45068u, func_08C45068, Word, (Game &game)) {
    const Frame original_frame(game, 0x20u);
    if (static_cast<s32>(static_cast<s8>(u8_at(game, 0x08D74F78u))) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D74F78u)) != 0u) {
        if (static_cast<s32>(static_cast<s8>(u8_at(game, 0x08D74F98u))) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D74F98u)) != 0u) {
            if (static_cast<s32>(static_cast<s8>(u8_at(game, 0x08D74FA8u))) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D74FA8u)) != 0u) {
                if (static_cast<s32>(static_cast<s8>(u8_at(game, 0x08D74FC8u))) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D74FC8u)) != 0u) {
                    put(game, 0x08D7729Cu, 0u);
                    put(game, 0x08D772A4u, 0x08CD7988u);
                    put(game, 0x08D772A0u, 0x08D772A8u);
                    func_08B64494(game, 0x08D74FC8u);
                }
                put(game, 0x08D772B8u, 0x08D7729Cu);
                func_08B64494(game, 0x08D74FA8u);
            }
            if (static_cast<s32>(static_cast<s8>(u8_at(game, 0x08D74FA0u))) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D74FA0u)) != 0u) {
                put(game, 0x08D772ACu, 0u);
                put(game, 0x08D772B4u, 0x08CD7988u);
                put(game, 0x08D772B0u, 0x08D772B8u);
                func_08B64494(game, 0x08D74FA0u);
            }
            put(game, 0x08D772E4u, 0x08D772ACu);
            func_08B64494(game, 0x08D74F98u);
        }
        if (static_cast<s32>(static_cast<s8>(u8_at(game, 0x08D74F90u))) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D74F90u)) != 0u) {
            put(game, 0x08D772D8u, 0u);
            put(game, 0x08D772E0u, 0x08CD7994u);
            put(game, 0x08D772DCu, 0x08D772E4u);
            func_08B64494(game, 0x08D74F90u);
        }
        put(game, 0x08D7730Cu, 0x08D772D8u);
        func_08B64494(game, 0x08D74F78u);
    }
    if (static_cast<s32>(static_cast<s8>(u8_at(game, 0x08D74F70u))) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D74F70u)) != 0u) {
        put(game, 0x08D77300u, 0u);
        put(game, 0x08D77308u, 0x08CD799Cu);
        put(game, 0x08D77304u, 0x08D7730Cu);
        func_08B64494(game, 0x08D74F70u);
    }
    return 0x08D77300u;
}

// 0x08C45270: the static-initialiser chain — five guarded one-time registrations (0x08B6441C asks, 0x08B64494 registers)
// fill the .data records at 0x08D7728C..0x08D77324 with their vtable, back pointer and zero, in the original's nesting.
// Every path returns 0x08D77314.
GT_FUNCTION(0x08C45270u, func_08C45270, Word, (Game &game)) {
    Frame frame(game, 0x20u);
    const auto guard = [&](u32 address) { return s8_at(game, address); };
    if (guard(0x08D74F58u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D74F58u)) != 0u) {
        if (guard(0x08D74F98u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D74F98u)) != 0u) {
            if (guard(0x08D74FA8u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D74FA8u)) != 0u) {
                if (guard(0x08D74FC8u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D74FC8u)) != 0u) {
                    put(game, 0x08D7729Cu + 8u, 0x08CD7988u);
                    put(game, 0x08D7729Cu + 4u, 0x08D772A8u);
                    put(game, 0x08D7729Cu, 0u);
                    func_08B64494(game, 0x08D74FC8u);
                }
                put(game, 0x08D772B8u, 0x08D7729Cu);
                func_08B64494(game, 0x08D74FA8u);
            }
            if (guard(0x08D74FA0u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D74FA0u)) != 0u) {
                put(game, 0x08D772ACu + 8u, 0x08CD7988u);
                put(game, 0x08D772ACu + 4u, 0x08D772B8u);
                put(game, 0x08D772ACu, 0u);
                func_08B64494(game, 0x08D74FA0u);
            }
            put(game, 0x08D772E4u, 0x08D772ACu);
            func_08B64494(game, 0x08D74F98u);
        }
        if (guard(0x08D74F90u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D74F90u)) != 0u) {
            put(game, 0x08D772D8u + 8u, 0x08CD7994u);
            put(game, 0x08D772D8u + 4u, 0x08D772E4u);
            put(game, 0x08D772D8u, 0u);
            func_08B64494(game, 0x08D74F90u);
        }
        put(game, 0x08D77320u, 0x08D772D8u);
        if (guard(0x08D74FC0u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D74FC0u)) != 0u) {
            put(game, 0x08D7728Cu + 8u, 0x08CD7988u);
            put(game, 0x08D7728Cu + 4u, 0x08D77298u);
            put(game, 0x08D7728Cu, 0u);
            func_08B64494(game, 0x08D74FC0u);
        }
        put(game, 0x08D77320u + 4u, 0x08D7728Cu);
        func_08B64494(game, 0x08D74F58u);
    }
    if (guard(0x08D74F50u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D74F50u)) != 0u) {
        put(game, 0x08D77314u + 8u, 0x08CD79A0u);
        put(game, 0x08D77314u + 4u, 0x08D77320u);
        put(game, 0x08D77314u, 0u);
        func_08B64494(game, 0x08D74F50u);
    }
    return 0x08D77314u;
}

GT_FUNCTION(0x08C454D0u, func_08C454D0, Word, (Game &game)) {
    Frame frame(game, 0x20u);
    if (u8_at(game, 0x08D74F78u) == 0u && static_cast<u32>(func_08B6441C(game, 0x08D74F78u)) != 0u) {
        if (u8_at(game, 0x08D74F98u) == 0u && static_cast<u32>(func_08B6441C(game, 0x08D74F98u)) != 0u) {
            if (u8_at(game, 0x08D74FA8u) == 0u) {
                if (static_cast<u32>(func_08B6441C(game, 0x08D74FA8u)) != 0u) {
                    if (u8_at(game, 0x08D74FC8u) == 0u &&
                        static_cast<u32>(func_08B6441C(game, 0x08D74FC8u)) != 0u) {
                        put(game, 0x08D7729Cu + 8u, 0x08CD7988u);
                        put(game, 0x08D7729Cu + 4u, 0x08D772A8u);
                        put(game, 0x08D7729Cu, 0u);
                        func_08B64494(game, 0x08D74FC8u);
                    }
                    put(game, 0x08D772B8u, 0x08D7729Cu);
                    func_08B64494(game, 0x08D74FA8u);
                    {
                        if (u8_at(game, 0x08D74FA0u) == 0u && static_cast<u32>(func_08B6441C(game, 0x08D74FA0u)) != 0u) {
                            put(game, 0x08D772B4u, 0x08CD7988u);
                            put(game, 0x08D772B0u, 0x08D772B8u);
                            put(game, 0x08D772ACu, 0u);
                            func_08B64494(game, 0x08D74FA0u);
                        }
                        put(game, 0x08D772E4u, 0x08D772ACu);
                        func_08B64494(game, 0x08D74F98u);
                    }
                } else {
                    // The asm's skip branch lands on the next guard's load, so a0 still holds the pair's %hi half.
                    {
                        u32 guard_argument = ((0x08D74FA0u + 0x8000u) & 0xFFFF0000u);
                        if (u8_at(game, 0x08D74FA0u) == 0u && static_cast<u32>(func_08B6441C(game, guard_argument)) != 0u) {
                            put(game, 0x08D772B4u, 0x08CD7988u);
                            put(game, 0x08D772B0u, 0x08D772B8u);
                            put(game, 0x08D772ACu, 0u);
                            func_08B64494(game, 0x08D74FA0u);
                        }
                        put(game, 0x08D772E4u, 0x08D772ACu);
                        func_08B64494(game, 0x08D74F98u);
                    }
                }
            } else {
                {
                    if (u8_at(game, 0x08D74FA0u) == 0u && static_cast<u32>(func_08B6441C(game, 0x08D74FA0u)) != 0u) {
                        put(game, 0x08D772B4u, 0x08CD7988u);
                        put(game, 0x08D772B0u, 0x08D772B8u);
                        put(game, 0x08D772ACu, 0u);
                        func_08B64494(game, 0x08D74FA0u);
                    }
                    put(game, 0x08D772E4u, 0x08D772ACu);
                    func_08B64494(game, 0x08D74F98u);
                }
            }
            if (u8_at(game, 0x08D74F90u) == 0u && static_cast<u32>(func_08B6441C(game, 0x08D74F90u)) != 0u) {
        put(game, 0x08D772E0u, 0x08CD7994u);
        put(game, 0x08D772DCu, 0x08D772E4u);
        put(game, 0x08D772D8u, 0u);
        func_08B64494(game, 0x08D74F90u);
    }
        } else {
            {
                u32 guard_argument = ((0x08D74F90u + 0x8000u) & 0xFFFF0000u);
                if (u8_at(game, 0x08D74F90u) == 0u && static_cast<u32>(func_08B6441C(game, guard_argument)) != 0u) {
                    put(game, 0x08D772E0u, 0x08CD7994u);
                    put(game, 0x08D772DCu, 0x08D772E4u);
                    put(game, 0x08D772D8u, 0u);
                    func_08B64494(game, 0x08D74F90u);
                }
            }
        }
        put(game, 0x08D7730Cu, 0x08D772D8u);
        func_08B64494(game, 0x08D74F78u);
        {
            if (u8_at(game, 0x08D74F70u) == 0u && static_cast<u32>(func_08B6441C(game, 0x08D74F70u)) != 0u) {
                put(game, 0x08D77308u, 0x08CD799Cu);
                put(game, 0x08D77304u, 0x08D7730Cu);
                put(game, 0x08D77300u, 0u);
                func_08B64494(game, 0x08D74F70u);
            }
            return 0x08D77300u;
        }
    }
    // The guard was already set (or refused): straight to the last object, with the %hi half left in a0.
    {
        u32 guard_argument = ((0x08D74F78u + 0x8000u) & 0xFFFF0000u);
        if (u8_at(game, 0x08D74F70u) == 0u && static_cast<u32>(func_08B6441C(game, guard_argument)) != 0u) {
            put(game, 0x08D77308u, 0x08CD799Cu);
            put(game, 0x08D77304u, 0x08D7730Cu);
            put(game, 0x08D77300u, 0u);
            func_08B64494(game, 0x08D74F70u);
        }
        return 0x08D77300u;
    }
}

GT_FUNCTION(0x08C456D8u, func_08C456D8, Word, (Game &game)) {
    return func_08C454D0(game);
}

// One-time construction of a tree of guarded static objects and their links.
GT_FUNCTION(0x08C456E0u, func_08C456E0, Word, (Game &game)) {
    Frame frame(game, 0x20u);
    if (u8_at(game, 0x08D74F88u) == 0u && static_cast<u32>(func_08B6441C(game, 0x08D74F88u)) != 0u) {
        if (u8_at(game, 0x08D74F98u) == 0u && static_cast<u32>(func_08B6441C(game, 0x08D74F98u)) != 0u) {
            if (u8_at(game, 0x08D74FA8u) == 0u && static_cast<u32>(func_08B6441C(game, 0x08D74FA8u)) != 0u) {
                if (u8_at(game, 0x08D74FC8u) == 0u && static_cast<u32>(func_08B6441C(game, 0x08D74FC8u)) != 0u) {
                    put(game, 0x08D772A4u, 0x08CD7988u);
                    put(game, 0x08D772A0u, 0x08D772A8u);
                    put(game, 0x08D7729Cu, 0u);
                    func_08B64494(game, 0x08D74FC8u);
                }
                put(game, 0x08D772B8u, 0x08D7729Cu);
                func_08B64494(game, 0x08D74FA8u);
            }
            if (u8_at(game, 0x08D74FA0u) == 0u && static_cast<u32>(func_08B6441C(game, 0x08D74FA0u)) != 0u) {
                put(game, 0x08D772B4u, 0x08CD7988u);
                put(game, 0x08D772B0u, 0x08D772B8u);
                put(game, 0x08D772ACu, 0u);
                func_08B64494(game, 0x08D74FA0u);
            }
            put(game, 0x08D772E4u, 0x08D772ACu);
            func_08B64494(game, 0x08D74F98u);
        }
        if (u8_at(game, 0x08D74F90u) == 0u && static_cast<u32>(func_08B6441C(game, 0x08D74F90u)) != 0u) {
            put(game, 0x08D772E0u, 0x08CD7994u);
            put(game, 0x08D772DCu, 0x08D772E4u);
            put(game, 0x08D772D8u, 0u);
            func_08B64494(game, 0x08D74F90u);
        }
        put(game, 0x08D772F8u, 0x08D772D8u);
        func_08B64494(game, 0x08D74F88u);
    }
    if (u8_at(game, 0x08D74F80u) == 0u && static_cast<u32>(func_08B6441C(game, 0x08D74F80u)) != 0u) {
        put(game, 0x08D772F4u, 0x08CD7998u);
        put(game, 0x08D772F0u, 0x08D772F8u);
        put(game, 0x08D772ECu, 0u);
        func_08B64494(game, 0x08D74F80u);
    }
    return 0x08D772ECu;
}

GT_FUNCTION(0x08C458E8u, func_08C458E8, Word, (Game &game)) {
    return func_08C456E0(game);
}

// func_08C45270 with other constants:
GT_FUNCTION(0x08C458F0u, func_08C458F0, Word, (Game &game)) {
    Frame frame(game, 0x20u);
    const auto guard = [&](u32 address) { return s8_at(game, address); };
    if (guard(0x08D74F58u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D74F58u)) != 0u) {
        if (guard(0x08D74F98u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D74F98u)) != 0u) {
            if (guard(0x08D74FA8u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D74FA8u)) != 0u) {
                if (guard(0x08D74FC8u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D74FC8u)) != 0u) {
                    put(game, 0x08D7729Cu + 8u, 0x08CD7988u);
                    put(game, 0x08D7729Cu + 4u, 0x08D772A8u);
                    put(game, 0x08D7729Cu, 0u);
                    func_08B64494(game, 0x08D74FC8u);
                }
                put(game, 0x08D772B8u, 0x08D7729Cu);
                func_08B64494(game, 0x08D74FA8u);
            }
            if (guard(0x08D74FA0u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D74FA0u)) != 0u) {
                put(game, 0x08D772ACu + 8u, 0x08CD7988u);
                put(game, 0x08D772ACu + 4u, 0x08D772B8u);
                put(game, 0x08D772ACu, 0u);
                func_08B64494(game, 0x08D74FA0u);
            }
            put(game, 0x08D772E4u, 0x08D772ACu);
            func_08B64494(game, 0x08D74F98u);
        }
        if (guard(0x08D74F90u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D74F90u)) != 0u) {
            put(game, 0x08D772D8u + 8u, 0x08CD7994u);
            put(game, 0x08D772D8u + 4u, 0x08D772E4u);
            put(game, 0x08D772D8u, 0u);
            func_08B64494(game, 0x08D74F90u);
        }
        put(game, 0x08D77320u, 0x08D772D8u);
        if (guard(0x08D74FC0u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D74FC0u)) != 0u) {
            put(game, 0x08D7728Cu + 8u, 0x08CD7988u);
            put(game, 0x08D7728Cu + 4u, 0x08D77298u);
            put(game, 0x08D7728Cu, 0u);
            func_08B64494(game, 0x08D74FC0u);
        }
        put(game, 0x08D77320u + 4u, 0x08D7728Cu);
        func_08B64494(game, 0x08D74F58u);
    }
    if (guard(0x08D74F50u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D74F50u)) != 0u) {
        put(game, 0x08D77314u + 8u, 0x08CD79A0u);
        put(game, 0x08D77314u + 4u, 0x08D77320u);
        put(game, 0x08D77314u, 0u);
        func_08B64494(game, 0x08D74F50u);
    }
    return 0x08D77314u;
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08C45B50u, func_08C45B50, Word, (Game &game, u32)) {
    static_cast<void>(game.rt);
    return func_08C45B58(game);
}

// The same as 08C458F0.
GT_FUNCTION(0x08C45B58u, func_08C45B58, Word, (Game &game)) {
    return func_08C458F0(game);
}

// One-time initialisation of the guarded static objects.
GT_FUNCTION(0x08C45B60u, func_08C45B60, Word, (Game &game)) {
    Frame frame(game, 0x20u);
    if (u8_at(game, 0x08D74FB8u) == 0u && static_cast<u32>(func_08B6441C(game, 0x08D74FB8u)) != 0u) {
        if (u8_at(game, 0x08D74FC8u) == 0u && static_cast<u32>(func_08B6441C(game, 0x08D74FC8u)) != 0u) {
            put(game, 0x08D7729Cu + 0x8u, 0x08CD7988u);
            put(game, 0x08D7729Cu + 0x4u, 0x08D772A8u);
            put(game, 0x08D7729Cu, 0u);
            func_08B64494(game, 0x08D74FC8u);
        }
        const u32 second = u8_at(game, 0x08D74FC0u);
        put(game, 0x08D772CCu, 0x08D7729Cu);
        if (second == 0u && static_cast<u32>(func_08B6441C(game, 0x08D74FC0u)) != 0u) {
            put(game, 0x08D7728Cu + 0x8u, 0x08CD7988u);
            put(game, 0x08D7728Cu + 0x4u, 0x08D77298u);
            put(game, 0x08D7728Cu, 0u);
            func_08B64494(game, 0x08D74FC0u);
        }
        put(game, 0x08D772CCu + 0x4u, 0x08D7728Cu);
        func_08B64494(game, 0x08D74FB8u);
    }
    if (u8_at(game, 0x08D74FB0u) == 0u && static_cast<u32>(func_08B6441C(game, 0x08D74FB0u)) != 0u) {
        put(game, 0x08D772C0u + 0x8u, 0x08CD798Cu);
        put(game, 0x08D772C0u + 0x4u, 0x08D772CCu);
        put(game, 0x08D772C0u, 0u);
        func_08B64494(game, 0x08D74FB0u);
    }
    return 0x08D772C0u;
}

// Adjusts this by -0x28 and jumps to 08C45CC0.
GT_FUNCTION(0x08C45CB8u, func_08C45CB8, Word, (Game &game, u32)) {
    return func_08C45CC0(game);
}

// The same as 08C45B60.
GT_FUNCTION(0x08C45CC0u, func_08C45CC0, Word, (Game &game)) {
    return func_08C45B60(game);
}

GT_FUNCTION(0x08C45CC8u, func_08C45CC8, Word, (Game &game, u32 a0)) {
    return func_08AFBAB0(game, a0 + 0xFFFFFFD8u);
}

GT_FUNCTION(0x08C45CD0u, func_08C45CD0, Void, (Game &game, u32 a0)) {
    func_08AFBAFC(game, a0 + 0xFFFFFFD8u);
}

// Thunk: adjusts this by -0xD4.
GT_FUNCTION(0x08C45CD8u, func_08C45CD8, Word, (Game &game, u32 a0)) {
    return func_08C45CE0(game, a0 - 0xD4u);
}

// Destructor: leaves the base's tables and destroys the base.
GT_FUNCTION(0x08C45CE0u, func_08C45CE0, Word, (Game &game, u32 self)) {
    put(game, self + 0xD4u, 0x08CBF428u);
    put(game, self, 0x08CD78F8u);
    return func_08AFB12C(game, self);
}

GT_FUNCTION(0x08C45CFCu, func_08C45CFC, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0xCu;
}

GT_FUNCTION(0x08C45D74u, func_08C45D74, Word, (Game &, u32 a0)) {
    return a0;
}

// field_getter rows
GT_FUNCTION(0x08C45D7Cu, func_08C45D7C, Word, (Game &game, u32 a0)) {
    return word(game, a0 + 0x00000000u);
}

GT_FUNCTION(0x08C45D84u, func_08C45D84, Word, (Game &game, u32 self)) {
    return word(game, self);
}

GT_FUNCTION(0x08C45D8Cu, func_08C45D8C, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08C45D94u, func_08C45D94, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08C45D9Cu, func_08C45D9C, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08C45DA4u, func_08C45DA4, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08C45DACu, func_08C45DAC, DoubleWord, (Game &, u32 a0, u32 a1)) {
    return pair(a0, a1);
}

// func_08C45DC0(a0, f12) -> the pair (the float's bits, a0) in v0 / v1.
GT_FUNCTION(0x08C45DC0u, func_08C45DC0, DoubleWord, (Game &, u32 a0, float f0)) {
    return pair(std::bit_cast<u32>(f0), a0);
}

GT_FUNCTION(0x08C45DD8u, func_08C45DD8, Word, (Game &, u32 a0)) {
    return a0;
}

GT_FUNCTION(0x08C45DE0u, func_08C45DE0, DoubleWord, (Game &, u32 a0, float f0)) {
    return pair(std::bit_cast<u32>(f0), a0);
}

GT_FUNCTION(0x08C45DF8u, func_08C45DF8, Word, (Game &, u32 a0)) {
    return a0;
}

GT_FUNCTION(0x08C45E00u, func_08C45E00, DoubleWord, (Game &, u32 a0, float f0)) {
    return pair(a0, bits_of(f0));
}

GT_FUNCTION(0x08C45E18u, func_08C45E18, DoubleWord, (Game &, u32 a0, u32 a1)) {
    return pair(a0, a1);
}

GT_FUNCTION(0x08C45E2Cu, func_08C45E2C, DoubleWord, (Game &, u32 a0, u32 a1)) {
    return pair(a0, a1);
}

// func_08C45E40 / func_08C45DE0(a, x): the pair (the bits of x, a).
GT_FUNCTION(0x08C45E40u, func_08C45E40, DoubleWord, (Game &, u32 a0, float f0)) {
    return pair(std::bit_cast<u32>(f0), a0);
}

GT_FUNCTION(0x08C45E58u, func_08C45E58, DoubleWord, (Game &, u32 a0, u32 a1)) {
    return pair(a0, a1);
}

GT_FUNCTION(0x08C45E6Cu, func_08C45E6C, DoubleWord, (Game &, u32 a0, u32 a1)) {
    return pair(a0, a1);
}

GT_FUNCTION(0x08C45E80u, func_08C45E80, DoubleWord, (Game &, u32 a0, u32 a1)) {
    return pair(a0, a1);
}

GT_FUNCTION(0x08C45E94u, func_08C45E94, DoubleWord, (Game &, u32 a0, u32 a1)) {
    return pair(a0, a1);
}

// func_08C45EA8(a0, f12) -> the pair (a0, the float's bits) in v0 / v1 (through a stack word).
GT_FUNCTION(0x08C45EA8u, func_08C45EA8, DoubleWord, (Game &, u32 a0, float f0)) {
    return pair(a0, std::bit_cast<u32>(f0));
}

GT_FUNCTION(0x08C45EC0u, func_08C45EC0, Word, (Game &, u32 a0)) {
    return a0;
}

GT_FUNCTION(0x08C45EC8u, func_08C45EC8, DoubleWord, (Game &, u32 a0, u32 a1)) {
    return pair(a0, a1);
}

GT_FUNCTION(0x08C45EDCu, func_08C45EDC, DoubleWord, (Game &, u32 a0, u32 a1)) {
    return pair(a0, a1);
}

// func_08C45EF0 / func_08C45FE0(a, x): the pair (the bits of x, a) — x goes through the stack as a float.
GT_FUNCTION(0x08C45EF0u, func_08C45EF0, DoubleWord, (Game &, u32 a0, float f0)) {
    return pair(std::bit_cast<u32>(f0), a0);
}

GT_FUNCTION(0x08C45F08u, func_08C45F08, DoubleWord, (Game &, u32 a0, u32 a1)) {
    return pair(a0, a1);
}

GT_FUNCTION(0x08C45F1Cu, func_08C45F1C, DoubleWord, (Game &, u32 a0, u32 a1)) {
    return pair(a0, a1);
}

GT_FUNCTION(0x08C45F30u, func_08C45F30, DoubleWord, (Game &, u32 low, u32 high)) {
    return pair(low, high);
}

GT_FUNCTION(0x08C45F44u, func_08C45F44, DoubleWord, (Game &, u32 a0, u32 a1)) {
    return pair(a0, a1);
}

GT_FUNCTION(0x08C45F58u, func_08C45F58, DoubleWord, (Game &, u32 low, u32 high)) {
    return pair(low, high);
}

GT_FUNCTION(0x08C45F6Cu, func_08C45F6C, DoubleWord, (Game &, u32 a0, u32 a1)) {
    return pair(a0, a1);
}

GT_FUNCTION(0x08C45F80u, func_08C45F80, DoubleWord, (Game &, u32 low, u32 high)) {
    return pair(low, high);
}

GT_FUNCTION(0x08C45F94u, func_08C45F94, Word, (Game &, u32 a0)) {
    return a0;
}

GT_FUNCTION(0x08C45F9Cu, func_08C45F9C, Word, (Game &, u32 a0)) {
    return a0;
}

GT_FUNCTION(0x08C45FA4u, func_08C45FA4, DoubleWord, (Game &, u32 a0, u32 a1)) {
    return pair(a0, a1);
}

GT_FUNCTION(0x08C45FB8u, func_08C45FB8, DoubleWord, (Game &, u32 low, u32 high)) {
    return pair(low, high);
}

GT_FUNCTION(0x08C45FCCu, func_08C45FCC, DoubleWord, (Game &, u32 a0, u32 a1)) {
    return pair(a0, a1);
}

GT_FUNCTION(0x08C45FE0u, func_08C45FE0, DoubleWord, (Game &, u32 a0, float f0)) {
    return pair(std::bit_cast<u32>(f0), a0);
}

GT_FUNCTION(0x08C45FF8u, func_08C45FF8, DoubleWord, (Game &, u32 a0, u32 a1)) {
    return pair(a0, a1);
}

GT_FUNCTION(0x08C4600Cu, func_08C4600C, DoubleWord, (Game &, u32 a0, u32 a1)) {
    return pair(a0, a1);
}

GT_FUNCTION(0x08C46020u, func_08C46020, DoubleWord, (Game &, u32 low, u32 high)) {
    return pair(low, high);
}

GT_FUNCTION(0x08C46034u, func_08C46034, DoubleWord, (Game &, u32 low, u32 high)) {
    return pair(low, high);
}

GT_FUNCTION(0x08C46048u, func_08C46048, DoubleWord, (Game &, u32 low, u32 high)) {
    return pair(low, high);
}

GT_FUNCTION(0x08C4605Cu, func_08C4605C, Word, (Game &game, u32 a0)) {
    float kept_f0 = 0.0f;
    float kept_f1 = 0.0f;
    kept_f1 = 0.0f;
    kept_f0 = float_at(game, a0);
    if (kept_f0 == kept_f1) { kept_f0 = float_at(game, a0 + 4u);  if (!(kept_f0 == kept_f1)) return 1u; else { kept_f0 = float_at(game, a0 + 8u); return kept_f0 == kept_f1 ? 0u : 1u; } }
    return 1u;
}

GT_FUNCTION(0x08C460A8u, func_08C460A8, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    return func_08C4605C(game, a0);
}

// func_08C460C4(a0) -> sqrt of func_08BBBEC4(a0, a0) (f0).
GT_FUNCTION(0x08C460C4u, func_08C460C4, Float, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const float answer = func_08BBBEC4(game, a0, a0);
    return std::sqrt(answer);
}

// func_08C460E4(out, q): the 3x3 rotation matrix of the quaternion q = {x, y, z, w} (a1[0..3]), rows written to out in the order of the original. Plain float
// adds, subtracts and multiplies in the order of the original.
// Branches: none, the function is straight-line.
GT_FUNCTION(0x08C460E4u, func_08C460E4, Void, (Game &game, u32 out, u32 q)) {
    const float z = float_at(game, q + 8u), y = float_at(game, q + 4u), x = float_at(game, q), w = float_at(game, q + 0xCu);
    float f7 = z + z, f6 = y + y, f1 = x + x;
    const float f12 = hot::psp_mul(z, f7), f10 = hot::psp_mul(y, f6), f5 = hot::psp_mul(x, f1);
    const float f11 = hot::psp_mul(w, f1);
    f7 = hot::psp_mul(w, f7);
    float f2 = hot::psp_mul(y, f1);
    const float f4 = hot::psp_mul(w, f6);
    f1 = hot::psp_mul(z, f1);
    float f8 = 1.0f - f5;
    float f3 = hot::psp_mul(z, f6);
    float f9 = 1.0f - f12;
    float f0 = 1.0f - f10;
    f6 = f2 + f7;
    const float f13 = f1 - f4;
    const float f14 = f11 + f3;
    f8 = f8 - f10;
    f0 = f0 - f12;
    f9 = f9 - f5;
    f2 = f2 - f7;
    f1 = f1 + f4;
    f3 = f3 - f11;
    put_float(game, out + 0x20u, f8);
    put_float(game, out, f0);
    put_float(game, out + 0xCu, f2);
    put_float(game, out + 0x18u, f1);
    put_float(game, out + 4u, f6);
    put_float(game, out + 0x10u, f9);
    put_float(game, out + 0x1Cu, f3);
    put_float(game, out + 8u, f13);
    put_float(game, out + 0x14u, f14);
}

// func_08C46184(out = a0, quaternion = a1, translation = a2): the 4x4 matrix of the quaternion {x, y, z, w} with the translation {tx, ty, tz} (a2[0..2]) in the last row, written to out in the order of the
// original (the fourth column is 0, 0, 0, 1). The temporaries keep the asm's register names.
// Branches: none, the function is straight-line.
GT_FUNCTION(0x08C46184u, func_08C46184, Void, (Game &game, u32 out, u32 quaternion, u32 translation)) {
    float f2 = float_at(game, quaternion + 8u), f1 = float_at(game, quaternion + 4u), f4 = float_at(game, quaternion);
    float f6 = f2 + f2;
    const float f5 = f1 + f1;
    float f0 = f4 + f4;
    float f3 = float_at(game, quaternion + 0xCu);
    const float f13 = hot::psp_mul(f2, f6);
    const float f11 = hot::psp_mul(f1, f5);
    f4 = hot::psp_mul(f4, f0);
    const float f8 = 1.0f;
    const float f12 = hot::psp_mul(f3, f0);
    f6 = hot::psp_mul(f3, f6);
    f1 = hot::psp_mul(f1, f0);
    f3 = hot::psp_mul(f3, f5);
    f0 = hot::psp_mul(f2, f0);
    float f10 = f8 - f4;
    f2 = hot::psp_mul(f2, f5);
    float f9 = f8 - f13;
    float f7 = f8 - f11;
    const float f15 = f0 - f3;
    const float f14 = f1 + f6;
    const float f16 = f12 + f2;
    f9 = f9 - f4;
    f0 = f0 + f3;
    f10 = f10 - f11;
    f7 = f7 - f13;
    f1 = f1 - f6;
    f2 = f2 - f12;
    const float tz = float_at(game, translation + 8u), tx = float_at(game, translation), ty = float_at(game, translation + 4u);
    put_float(game, out + 0x3Cu, f8);
    put_float(game, out, f7);
    put_float(game, out + 0x10u, f1);
    put_float(game, out + 0x20u, f0);
    put_float(game, out + 0x30u, tx);
    put_float(game, out + 4u, f14);
    put_float(game, out + 0x14u, f9);
    put_float(game, out + 0x24u, f2);
    put_float(game, out + 0x34u, ty);
    put_float(game, out + 8u, f15);
    put_float(game, out + 0x18u, f16);
    put_float(game, out + 0x28u, f10);
    put_float(game, out + 0x38u, tz);
    put(game, out + 0xCu, 0u);
    put(game, out + 0x1Cu, 0u);
    put(game, out + 0x2Cu, 0u);
}

// func_08C4624C(out, q, v) (a leaf): out->xyz = v->xyz rotated by the quaternion q (x, y, z, w), written as 2 x the products
// with the (0.5 - ...) matrix terms in the asm's order; out->+0xC = v->+0xC.
GT_FUNCTION(0x08C4624Cu, func_08C4624C, Void, (Game &game, u32 out, u32 q, u32 v)) {
    const float z = float_at(game, q + 8u);
    const float y = float_at(game, q + 4u);
    const float x = float_at(game, q);
    const float w = float_at(game, q + 0xCu);
    const float half = 0.5f;
    const float zz = hot::psp_mul(z, z), yy = hot::psp_mul(y, y), xx = hot::psp_mul(x, x);
    const float zw = hot::psp_mul(z, w), xw = hot::psp_mul(x, w), xy = hot::psp_mul(x, y), yw = hot::psp_mul(y, w), xz = hot::psp_mul(x, z), yz = hot::psp_mul(y, z);
    const float r11 = (half - zz) - xx;
    const float r22 = (half - yy) - zz;
    const float xy_plus = xy + zw;
    const float xz_minus = xz - yw;
    const float xw_plus = xw + yz;
    const float r00 = (half - xx) - yy;
    const float xy_minus = xy - zw;
    const float vx = float_at(game, v);
    const float vy = float_at(game, v + 4u);
    const float vz = float_at(game, v + 8u);
    float third = hot::psp_mul(vx, xz_minus);
    const float third_y = hot::psp_mul(vy, xw_plus);
    float first = hot::psp_mul(vx, r22);
    const float first_y = hot::psp_mul(vy, xy_minus);
    float second = hot::psp_mul(vx, xy_plus);
    const float second_y = hot::psp_mul(vy, r11);
    const float xz_plus = xz + yw;
    const float yz_minus = yz - xw;
    first = first + first_y;
    second = second + second_y;
    const float third_z = hot::psp_mul(vz, r00);
    const float first_z = hot::psp_mul(vz, xz_plus);
    third = third + third_y;
    const float second_z = hot::psp_mul(vz, yz_minus);
    first = first + first_z;
    third = third + third_z;
    second = second + second_z;
    put_float(game, out, first + first);
    put_float(game, out + 8u, third + third);
    put_float(game, out + 4u, second + second);
    put(game, out + 0xCu, word(game, v + 0xCu));
}

// Dot product of two 4-float vectors at a0 and a1: f0 = ((x0*y0 + x1*y1) + x2*y2) + x3*y3, summed in that order.
GT_FUNCTION(0x08C46324u, func_08C46324, Float, (Game &game, u32 a, u32 b)) {
    const float p0 = hot::psp_mul(float_at(game, a), float_at(game, b));
    const float p1 = hot::psp_mul(float_at(game, a + 4u), float_at(game, b + 4u));
    const float p2 = hot::psp_mul(float_at(game, a + 8u), float_at(game, b + 8u));
    const float p3 = hot::psp_mul(float_at(game, a + 0xCu), float_at(game, b + 0xCu));
    return ((p0 + p1) + p2) + p3;
}

GT_FUNCTION(0x08C46364u, func_08C46364, Float, (Game &game, u32 a0, u32 a1)) {
    return func_08C46324(game, a0, a1);
}

// 0x08C4636C (a0 = out float[9], a1 = float[9]): inverse of a 3x3 matrix (m0..m8 row-major): the determinant m0(m4 m8 - m5 m7) ... computed in the original's
// operation order; a determinant of exactly 0 leaves the output untouched, else each cofactor is multiplied by 1 / det.
GT_FUNCTION(0x08C4636Cu, func_08C4636C, Void, (Game &game, u32 out, u32 in)) {
    const float m6 = float_at(game, in + 0x18u);
    const float m3 = float_at(game, in + 0xCu);
    const float m4 = float_at(game, in + 0x10u);
    const float neg_m6 = -m6;
    const float m7 = float_at(game, in + 0x1Cu);
    const float f18 = hot::psp_mul(m3, m7);
    float f21 = hot::psp_mul(m4, neg_m6);
    const float m2 = float_at(game, in + 0x8u);
    const float m1 = float_at(game, in + 0x4u);
    const float m5 = float_at(game, in + 0x14u);
    float f1 = hot::psp_mul(m2, f21);
    float f17 = hot::psp_mul(m1, m6);
    float f0 = hot::psp_mul(m2, f18);
    const float m0 = float_at(game, in + 0x0u);
    float f11 = hot::psp_mul(m1, m3);
    float f9 = hot::psp_mul(m5, f17);
    const float f15 = hot::psp_mul(m0, m7);
    f1 = f1 + f0;
    const float m8 = float_at(game, in + 0x20u);
    float f16 = hot::psp_mul(m0, m4);
    float f6 = hot::psp_mul(m5, f15);
    f1 = f1 + f9;
    f11 = hot::psp_mul(m8, f11);
    f9 = hot::psp_mul(m2, m7);
    const float f14 = hot::psp_mul(m4, m2);
    f1 = f1 - f6;
    const float f19 = hot::psp_mul(m0, m5);
    f6 = hot::psp_mul(m1, m8);
    float f13 = hot::psp_mul(m2, neg_m6);
    const float f7 = hot::psp_mul(m0, m8);
    float f2 = hot::psp_mul(m2, m3);
    float f10 = hot::psp_mul(m4, m8);
    f1 = f1 - f11;
    const float f20 = hot::psp_mul(m3, m1);
    float f4 = hot::psp_mul(m3, m8);
    f0 = hot::psp_mul(m8, f16);
    float f8 = hot::psp_mul(m7, m5);
    float f12 = hot::psp_mul(m5, m6);
    float f3 = hot::psp_mul(m1, m5);
    f1 = f1 + f0;
    f10 = f10 - f8;
    f12 = f12 - f4;
    f21 = f21 + f18;
    f9 = f9 - f6;
    f13 = f13 + f7;
    f17 = f17 - f15;
    f8 = f3 - f14;
    const float f11b = f2 - f19;
    f16 = f16 - f20;
    if (f1 == 0.0f) return;
    const float inverse = 1.0f / f1;
    put_float(game, out + 0x20u, hot::psp_mul(inverse, f16));
    put_float(game, out + 0x0u, hot::psp_mul(inverse, f10));
    put_float(game, out + 0xCu, hot::psp_mul(inverse, f12));
    put_float(game, out + 0x18u, hot::psp_mul(inverse, f21));
    put_float(game, out + 0x4u, hot::psp_mul(inverse, f9));
    put_float(game, out + 0x10u, hot::psp_mul(inverse, f13));
    put_float(game, out + 0x1Cu, hot::psp_mul(inverse, f17));
    put_float(game, out + 0x8u, hot::psp_mul(inverse, f8));
    put_float(game, out + 0x14u, hot::psp_mul(inverse, f11b));
}

GT_FUNCTION(0x08C464ACu, func_08C464AC, Void, (Game &game, u32 a0, u32 a1)) {
    func_08C4636C(game, a0, a1);
}

// func_08C464B4: a plain jump to 0x08C464AC.
GT_FUNCTION(0x08C464B4u, func_08C464B4, Void, (Game &game, u32 a0, u32 a1)) {
    func_08C464AC(game, a0, a1);
}

// func_08C46508(a, b): a vector of three floats: a[i] += b[i] (a[0] first, then a[1], then a[2]).
// Branches: none (a straight line).
GT_FUNCTION(0x08C46508u, func_08C46508, Void, (Game &game, u32 a, u32 b)) {
    const float f1 = float_at(game, b);
    const float f0 = float_at(game, a);
    float f2 = float_at(game, a + 4u);
    float f3 = float_at(game, a + 8u);
    put_float(game, a, f0 + f1);
    const float g1 = float_at(game, b + 4u);
    f2 += g1;
    put_float(game, a + 4u, f2);
    const float g0 = float_at(game, b + 8u);
    f3 += g0;
    put_float(game, a + 8u, f3);
}

GT_FUNCTION(0x08C4653Cu, func_08C4653C, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    for (u32 i = 0; i < 3u; ++i) {
        const float a = float_at(game, a1 + 4u * i);
        const float b = float_at(game, a2 + 4u * i);
        put_float(game, a0 + 4u * i, b < a ? a : b);
    }
}

// func_08C46594(d3, a3, b3): d3[i] = a[i] < b[i] ? a[i] : b[i]; func_08C4653C: d3[i] = b[i] < a[i] ? a[i] : b[i].
GT_FUNCTION(0x08C46594u, func_08C46594, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    for (u32 i = 0; i < 3u; ++i) {
        const float a = float_at(game, a1 + 4u * i);
        const float b = float_at(game, a2 + 4u * i);
        put_float(game, a0 + 4u * i, a < b ? a : b);
    }
}

GT_FUNCTION(0x08C46658u, func_08C46658, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    for (u32 i = 0; i < 4u; ++i) put_float(game, a0 + 4u * i, float_at(game, a1 + 4u * i) - float_at(game, a2 + 4u * i));
}

GT_FUNCTION(0x08C4669Cu, func_08C4669C, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    for (u32 i = 0; i < 4u; ++i) put_float(game, a0 + 4u * i, float_at(game, a1 + 4u * i) + float_at(game, a2 + 4u * i));
}

// func_08C466E0(d4, s*, v4): d4[i] = *s * v4[i].
GT_FUNCTION(0x08C466E0u, func_08C466E0, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const float s = float_at(game, a1);
    for (u32 i = 0; i < 4u; ++i) put_float(game, a0 + 4u * i, hot::psp_mul(s, float_at(game, a2 + 4u * i)));
}

// func_08C46718(d3, s*, v3): d[i] = *s * v[i].
GT_FUNCTION(0x08C46718u, func_08C46718, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const float s = float_at(game, a1);
    for (u32 i = 0; i < 3u; ++i) put_float(game, a0 + 4u * i, hot::psp_mul(s, float_at(game, a2 + 4u * i)));
}

// 0x08C46744: scales the four floats at a1 by the float at a2's address into a0; f0 keeps the last factor read.
GT_FUNCTION(0x08C46744u, func_08C46744, Void, (Game &game, u32 out, u32 in, u32 a2)) {
    float kept_f0 = 0.0f;
    float kept_f2 = 0.0f;
    float kept_f1 = 0.0f;
    const float scale = float_at(game, a2);
    kept_f1 = hot::psp_mul(scale, float_at(game, in));
    put_float(game, out, kept_f1);
    kept_f0 = hot::psp_mul(scale, float_at(game, in + 4u));
    put_float(game, out + 4u, kept_f0);
    kept_f1 = hot::psp_mul(scale, float_at(game, in + 8u));
    put_float(game, out + 8u, kept_f1);
    kept_f0 = float_at(game, in + 0xCu);
    kept_f2 = hot::psp_mul(scale, kept_f0);
    put_float(game, out + 0xCu, kept_f2);
}

// func_08C4677C(this, q): n = sqrt(func_08C46364(q)) (a float); the frame holds 1 / n and func_08C46744(this, q, &frame) ends the function. v0 / v1 / f0 are
// that call's.
// Branches: none, the function is straight-line.
GT_FUNCTION(0x08C4677Cu, func_08C4677C, Void, (Game &game, u32 self, u32 other)) {
    Frame frame(game, 0x20u);
    const float length = func_08C46364(game, other, other);
    const float root = std::sqrt(length);
    put_float(game, frame.at(0u), 1.0f / root);
    func_08C46744(game, self, other, frame.at(0u));
}

GT_FUNCTION(0x08C467D4u, func_08C467D4, Word, (Game &, u32 first)) {
    return first;
}

// func_08C467DC(this, other): when this == other the result matrix is built in a temporary (func_08C464BC(&temp, other), nine words) and copied over this
// (four words at a time, then the last one); otherwise func_08C464BC(this, other) writes it directly. v0 / v1 are the callee's when the arguments differ;
// when they are the same v0 = the last word copied and v1 = the sixth word of the temporary.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): this == other, the whole temporary-and-copy path (the `bne` falls through into the call with a0 = sp
// from its delay slot; the loop copies four words per round for two rounds, then the ninth word). The routes only call it with two different matrices.
GT_FUNCTION(0x08C467DCu, func_08C467DC, Void, (Game &game, u32 self, u32 other)) {
    Frame frame(game, 0x40u);
    if (self != other) {
        func_08C464BC(game, self, other);
        return;
    }
    func_08C464BC(game, frame.at(0u), other);
    u32 source = frame.at(0u), destination = self, v1 = 0u;
    do {
        const u32 w0 = word(game, source), w1 = word(game, source + 4u), w2 = word(game, source + 8u), w3 = word(game, source + 0xCu);
        put(game, destination, w0);
        put(game, destination + 4u, w1);
        put(game, destination + 8u, w2);
        put(game, destination + 0xCu, w3);
        v1 = w1;
        source += 0x10u;
        destination += 0x10u;
    } while (source != frame.at(0x20u));
    const u32 last = word(game, source);
    put(game, destination, last);
}

// func_08C46854(out, list, it) -> out (a leaf): steps the iterator past it->+0xC: the list's count (+4) goes down; the
// next index n is the signed halfword at it->+8->+6. With a node c = it->+0xC, c->+6 = n, and when n is -1 the list's
// +2 becomes c's index (from list->+8->+0, 8-byte nodes); without one the list's +0 = n, and its +2 = n when n is -1.
// out = {+4: it->+4, +8: the node at index n (0 when n < 0), +0xC: c}.
GT_FUNCTION(0x08C46854u, func_08C46854, Void, (Game &game, u32 out, u32 list, u32 it)) {
    const u32 next = static_cast<u32>(static_cast<s32>(static_cast<s16>((u16_at(game, word(game, it + 8u) + 6u)))));
    const u32 current = word(game, it + 0xCu);
    put(game, list + 4u, word(game, list + 4u) - 1u);
    if (current != 0u) {
        put16(game, current + 6u, next);
        if (next == 0xFFFFFFFFu) put16(game, list + 2u, static_cast<u32>(signed_of(current - word(game, word(game, list + 8u))) >> 3));
    } else {
        put16(game, list, next);
        if (next == 0xFFFFFFFFu) put16(game, list + 2u, next);
    }
    const u32 node = signed_of(next) < 0 ? 0u : word(game, word(game, list + 8u)) + (next << 3);
    const u32 link = word(game, it + 4u);
    put(game, out + 0xCu, current);
    put(game, out + 4u, link);
    put(game, out + 8u, node);
}

// func_08C46CB0(out, list, it) -> out (a leaf): func_08C46854's iterator step for 0x54-byte nodes linked at +0x52: the
// list's count (+4) goes down; n = it->+8->+0x52; with a node c = it->+0xC, c->+0x52 = n and when n is -1 the list's +2
// becomes c's index ((c - list->+8->+0) / 4, divided exactly by 21 as the low word of the multiply by 0x3CF3CF3D); without
// one the list's +0 = n, and its +2 = n when n is -1. out = {+4: it->+4, +8: node n (0 when n < 0), +0xC: c}.
GT_FUNCTION(0x08C46CB0u, func_08C46CB0, Void, (Game &game, u32 out, u32 list, u32 it)) {
    const u32 next = static_cast<u32>(static_cast<s32>(static_cast<s16>((u16_at(game, word(game, it + 8u) + 0x52u)))));
    const u32 current = word(game, it + 0xCu);
    put(game, list + 4u, word(game, list + 4u) - 1u);
    if (current != 0u) {
        put16(game, current + 0x52u, next);
        if (next == 0xFFFFFFFFu) {
            const u32 quarters = static_cast<u32>(signed_of(current - word(game, word(game, list + 8u))) >> 2);
            put16(game, list + 2u, quarters * 0x3CF3CF3Du);
        }
    } else {
        put16(game, list, next);
        if (next == 0xFFFFFFFFu) put16(game, list + 2u, next);
    }
    const u32 node = signed_of(next) < 0 ? 0u : word(game, word(game, list + 8u)) + next * 0x54u;
    const u32 link = word(game, it + 4u);
    put(game, out + 0xCu, current);
    put(game, out + 4u, link);
    put(game, out + 8u, node);
}

GT_FUNCTION(0x08C46D64u, func_08C46D64, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08C46DA4u, func_08C46DA4, Void, (Game &game, u32 a0, u32 a1)) {
    put16(game, a0 + 238u, static_cast<u16>(a1));
}

GT_FUNCTION(0x08C46F94u, func_08C46F94, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x2u;
}

GT_FUNCTION(0x08C46FD4u, func_08C46FD4, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x4u;
}

GT_FUNCTION(0x08C47014u, func_08C47014, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0xF0u;
}

GT_FUNCTION(0x08C47024u, func_08C47024, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x54u;
}

GT_FUNCTION(0x08C47034u, func_08C47034, Word, (Game &game, u32 begin, u32 end, u32 dest)) {
    // Copies the records of [begin, end) to `dest` — 0x54 bytes each, written as five groups of four words and the
    // word at +0x50 — skipping the stores while `dest` is null; returns the destination after the last record.
    for (u32 source = begin; source != end; source += 0x54u, dest += 0x54u) {
        if (dest == 0u) continue;
        for (u32 offset = 0u; offset != 0x50u; offset += 0x10u) {
            const u32 w0 = word(game, source + offset);
            const u32 w1 = word(game, source + offset + 4u);
            const u32 w2 = word(game, source + offset + 8u);
            const u32 w3 = word(game, source + offset + 0xCu);
            put(game, dest + offset, w0);
            put(game, dest + offset + 4u, w1);
            put(game, dest + offset + 8u, w2);
            put(game, dest + offset + 0xCu, w3);
        }
        put(game, dest + 0x50u, word(game, source + 0x50u));
    }
    return dest;
}

GT_FUNCTION(0x08C470A4u, func_08C470A4, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x6u;
}

// Copies the 6-byte records from a0 up to a1 to the destination a2 (skipped when it is null), both advancing; v0 is the destination's end.
GT_FUNCTION(0x08C470B4u, func_08C470B4, Word, (Game &game, u32 source, u32 end, u32 destination)) {
    if (source != end) {
        do {
            const u32 next = source + 6u;
            if (destination != 0u) {
                const u32 half_at_4 = u16_at(game, source + 4u);
                const u32 half_at_0 = u16_at(game, source);
                const u32 half_at_2 = u16_at(game, source + 2u);
                put16(game, destination + 4u, half_at_4);
                put16(game, destination, half_at_0);
                put16(game, destination + 2u, half_at_2);
            }
            source = next;
            destination += 6u;
        } while (source != end);
    }
    return destination;
}

GT_FUNCTION(0x08C470F4u, func_08C470F4, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x8u;
}

// Copies the 8-byte records from a0 up to a1 to a2, four halfwords each; with a null destination the record is skipped but the
// destination still advances. v0 is the destination after the last record.
GT_FUNCTION(0x08C47104u, func_08C47104, Word, (Game &game, u32 a0, u32 end, u32 destination)) {
    for (u32 source = a0; source != end; source += 8u) {
        if (destination != 0u) {
            const u16 h0 = u16_at(game, source);
            const u16 h1 = u16_at(game, source + 2u);
            const u16 h2 = u16_at(game, source + 4u);
            const u16 h3 = u16_at(game, source + 6u);
            put16(game, destination, h0);
            put16(game, destination + 2u, h1);
            put16(game, destination + 4u, h2);
            put16(game, destination + 6u, h3);
        }
        destination += 8u;
    }
    return destination;
}

// --- 0x08C47728 ---
// A vector of 6-byte elements (1.5 words: two halfwords and a halfword, copied with lwl/lwr): a0 = the vector
// (begin/end/capacity at +0/+4/+8), a1 = the insertion position, a2 = the element. With room it copies the last
// element over the end, shifts the tail right and stores the element; without, it reallocates at twice the count
// (or 1) and copies through 08C470B4 / 08C470A4. v0 is the value's first word in place, the new capacity in the
// grow path.
GT_FUNCTION(0x08C47728u, func_08C47728, Void, (Game &game, u32 self, u32 position, u32 value)) {
    Frame frame(game, 0x30u);
    const u32 end = word(game, self + 4u);
    if (end == word(game, self + 8u)) {
        const u32 begin = word(game, self);
        const u32 count = static_cast<u32>(static_cast<s64>((static_cast<s32>((static_cast<s32>((end - begin))) >> 1))) * static_cast<s64>((-1431655765)));
        if (count == 0x2AAAAAAAu) func_08B5ADDC(game, 0x08CB4AD4u);
        u32 length = 1u;
        u32 bytes = 6u;
        if (count != 0u) {
            length = count * 2u;
            bytes = length < count ? 0xFFFFFFFCu : 6u * length;  // the overflow arm allocates 0xFFFFFFFC
        }
        const u32 buffer = static_cast<u32>(gt_libc_malloc(game, bytes));
        const u32 middle = func_08C470B4(game, word(game, self), position, buffer);
        if (middle != 0u) {
            put16(game, middle + 4u, u16_at(game, value + 4u));
            put16(game, middle, u16_at(game, value));
            put16(game, middle + 2u, u16_at(game, value + 2u));
        }
        const u32 new_end = func_08C470B4(game, position, word(game, self + 4u), middle + 6u);
        func_08C470A4(game, word(game, self), word(game, self + 4u));
        if (word(game, self) != 0u) gt_libc_free(game, word(game, self));
        put(game, self + 8u, buffer + bytes);
        put(game, self + 4u, new_end);
        put(game, self, buffer);
        return;
    }

    // Room left: the last element is copied over the end, then the tail moves right and the element goes in.
    if (end != 0u) {
        const u32 last = end - 6u;
        put16(game, end + 4u, u16_at(game, last + 4u));
        put16(game, end, u16_at(game, last));
        put16(game, end + 2u, u16_at(game, last + 2u));
    }
    const u32 destination = word(game, self + 4u) - 6u;
    const u32 shifts = static_cast<u32>(static_cast<s64>((static_cast<s32>((static_cast<s32>((destination - position))) >> 1))) * static_cast<s64>((-1431655765)));
    put(game, self + 4u, word(game, self + 4u) + 6u);  // the asm bumps the end before reading the value
    put(game, frame.at(0x04u), word(game, value));
    put16(game, frame.at(0x08u), u16_at(game, value + 4u));
    if (static_cast<s32>(shifts) > 0) {
        u32 source = destination;
        u32 target = destination;
        for (u32 moved = 0u; moved != shifts; moved += 1u) {
            source -= 6u;
            put16(game, target, u16_at(game, source));
            put16(game, target + 2u, u16_at(game, source + 2u));
            put16(game, target + 4u, u16_at(game, source + 4u));
            target -= 6u;
        }
    }
    put(game, position, word(game, frame.at(0x04u)));
    put16(game, position + 4u, u16_at(game, frame.at(0x08u)));
}

// func_08C47DFC(out, state, args) -> out, after: state[1] (count) decremented; v = the halfword at args[2] + 4 is recorded (as state's halfword +0
// and, when v is -1, +2 when args[3] is null; else in the halfword args[3] + 4 and, when v is -1, the index (args[3] - *state[2]) / 6 in state's
// halfword +2); out = {+4: args[1], +8: *state[2] + 6 v (0 when v is negative), +12: args[3]}.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): args[3] set (the halfword args[3] + 4 and, for v == -1, the index (args[3] - *state[2]) / 6).
GT_FUNCTION(0x08C47DFCu, func_08C47DFC, Void, (Game &game, u32 out, u32 state, u32 args)) {
    const u32 source = word(game, args + 8u);
    const u32 count = word(game, state + 4u);
    const u32 end = word(game, args + 12u);
    const s32 value = s16_at(game, source + 4u);
    put(game, state + 4u, count - 1u);
    if (end == 0u) {
        put16(game, state, static_cast<u32>(value));
        if (value == -1) put16(game, state + 2u, static_cast<u32>(value));
    } else {
        put16(game, end + 4u, static_cast<u32>(value));
        if (value == -1) {
            const u32 begin = word(game, word(game, state + 8u));
            const s32 halves = static_cast<s32>(end - begin) >> 1;
            put16(game, state + 2u, static_cast<u32>(halves) * 0xAAAAAAABu);
        }
    }
    u32 element = 0u;
    if (value >= 0) element = word(game, word(game, state + 8u)) + static_cast<u32>(value) * 6u;
    put(game, out + 12u, end);
    put(game, out + 4u, word(game, args + 4u));
    put(game, out + 8u, element);
}

} // namespace gt::game
