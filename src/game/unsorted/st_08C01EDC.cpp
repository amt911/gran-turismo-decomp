// Structured rewrites of functions from 08C01EDC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08C0.hpp"
#include "gt/types/08C1.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Fills [dest, end) with the signed byte at *source; dest is a0, end a1, source a2. v0 ends as the last dest + 1 (or dest when empty).
GT_FUNCTION(0x08C01EDCu, func_08C01EDC, Void, (Game &game, Ptr<u8> dest, u32 end, Ptr<s8> source)) {
    const u32 value = static_cast<u32>(*source);
    if (end == dest) return;
    Ptr<u8> cursor = dest;
    do {
        *cursor = value;
        ++cursor;
    } while (end != cursor);
}

// Copies the word at src+0x10 into the sub-object at self+0x1C0 after 0x089641C4(sub) when the two differ; a0 is the outer object.
GT_FUNCTION(0x08C0810Cu, func_08C0810C, Void, (Game &game, Ptr<Object_08C0810C> a0, Ptr<Object_08C0810C_1> src)) {
    const Ptr<Object_08C0810C_sub> sub = address_of(a0->f1C0);
    Frame frame(game, 0x10u);
    if (src != sub) {
        func_089641C4(game, sub, src);
        sub->f10 = src->f10;
    }
}

// Tail-calls 0x08A0AE60 with a0 = object + 0x20 and a1 = 0.
GT_FUNCTION(0x08C10128u, func_08C10128, Float, (Game &game, u32 a0)) {
    return func_08A0AE60(game, a0 + 0x20u);
}

// If a1 (object) is non-null, calls 0x08A1B380(object) and then tail-calls 0x08B64654(object); a0 is set to it either way.
GT_FUNCTION(0x08C190A0u, func_08C190A0, Void, (Game &game, Ptr<u32>, u32 object)) {
    if (object == 0u) return;
    {
        Frame frame(game, 0x10u);
        func_08A1B380(game, object);
    }
    func_08B64654(game, object);
}

// Tail-calls 0x08B64654(a1) when a1 is non-null; a0 is set to a1 either way.
GT_FUNCTION(0x08C1919Cu, func_08C1919C, Void, (Game &game, Ptr<Object_08C1919C>, u32 object)) {
    if (object == 0u) return;
    func_08B64654(game, object);
}

// If a1 (object) is non-null, calls 0x08ACB500(object) and then tail-calls 0x08B64654(object).
GT_FUNCTION(0x08C1926Cu, func_08C1926C, Void, (Game &game, Ptr<Object_08C1926C>, Ptr<Object_08A1CB1C> object)) {
    if (object == 0u) return;
    {
        Frame frame(game, 0x10u);
        func_08ACB500(game, object);
    }
    func_08B64654(game, object);
}

// If a1 (object) is non-null, calls 0x08A24B9C(object) and then tail-calls 0x08B64654(object).
GT_FUNCTION(0x08C19BA8u, func_08C19BA8, Void, (Game &game, Ptr<u32>, Ptr<Object_08A237A8> object)) {
    if (object == 0u) return;
    {
        Frame frame(game, 0x10u);
        func_08A24B9C(game, object);
    }
    func_08B64654(game, object);
}

// Allocates a 0x14-byte object with 0x08B62344 and builds it with 0x08C19CEC(object, source->+0xC, 0); returns the object in v0.
GT_FUNCTION(0x08C19D2Cu, func_08C19D2C, Word, (Game &game, Ptr<Object_08C19C20> source)) {
    Frame frame(game, 0x10u);
    const u32 member = source->fC;
    const Ptr<Object_08C19CEC> object = static_cast<u32>(func_08B62344(game, 0x14u));
    func_08C19CEC(game, object, member, 0u);
    return object;
}

// If a1 (object) is non-null, calls 0x08B09290(object) and then tail-calls 0x08B64654(object).
GT_FUNCTION(0x08C1A8ACu, func_08C1A8AC, Void, (Game &game, Ptr<u32>, u32 object)) {
    if (object == 0u) return;
    {
        Frame frame(game, 0x10u);
        func_08B09290(game);
    }
    func_08B64654(game, object);
}

// If a1 (object) is non-null, calls 0x08B0B0FC(object) and then tail-calls 0x08B64654(object).
GT_FUNCTION(0x08C1B6D0u, func_08C1B6D0, Void, (Game &game, Ptr<Object_08C1B6D0>, u32 object)) {
    if (object == 0u) return;
    {
        Frame frame(game, 0x10u);
        func_08B0B0FC(game);
    }
    func_08B64654(game, object);
}

} // namespace gt::game
