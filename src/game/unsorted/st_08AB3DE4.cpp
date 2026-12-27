// Structured rewrites of functions from 08AB3DE4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0887.hpp"
#include "gt/types/08AB.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Tail-calls 0x08AB3D94 with a0 = 1 and a1 = 0xFFFF; no arguments read.
GT_FUNCTION(0x08AB3DE4u, func_08AB3DE4, Word, (Game &game)) {
    return func_08AB3D94(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08AB4248 with a0 = word at 0x08CFF90C (the address is left in v0).
GT_FUNCTION(0x08AB43A8u, func_08AB43A8, Word, (Game &game)) {
    return func_08AB4248(game, word(game, 0x08CFF90Cu));
}

// Tail-calls 0x08AB4B78 with a0 = 1 and a1 = 0xFFFF; no arguments read.
GT_FUNCTION(0x08AB4BC8u, func_08AB4BC8, Word, (Game &game)) {
    return func_08AB4B78(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08AB4EE8 with a0 = word at 0x08CFF928 (the address is left in v0).
GT_FUNCTION(0x08AB4FE0u, func_08AB4FE0, Word, (Game &game)) {
    return func_08AB4EE8(game, word(game, 0x08CFF928u));
}

// Tail-calls 0x08C37B00(a0, (s16)a1).
GT_FUNCTION(0x08AB5510u, func_08AB5510, Word, (Game &game, Ptr<Object_08AB5510> a0, u32 a1)) {
    return func_08C37B00(game, a0, static_cast<u32>(static_cast<s32>(static_cast<s16>(a1))));
}

// Tail-calls 0x08AB5558 with a0 = 1 and a1 = 0xFFFF; no arguments read.
GT_FUNCTION(0x08AB55A8u, func_08AB55A8, Word, (Game &game)) {
    return func_08AB5558(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08AB5B2C with a0 = word at 0x08CFF948 (the address is left in v0).
GT_FUNCTION(0x08AB5E44u, func_08AB5E44, Word, (Game &game)) {
    return func_08AB5B2C(game, word(game, 0x08CFF948u));
}

// Tail-calls 0x08AB5FE8 with a0 = 1 and a1 = 0xFFFF; no arguments read.
GT_FUNCTION(0x08AB6038u, func_08AB6038, Word, (Game &game)) {
    return func_08AB5FE8(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08AB6654 with a0 = word at 0x08CFF964 (the address is left in v0).
GT_FUNCTION(0x08AB6958u, func_08AB6958, Word, (Game &game)) {
    return func_08AB6654(game, word(game, 0x08CFF964u));
}

// String scanner (leaf): the cursor at *(self+4) is advanced past blanks; returns 0x3B at NUL, 0x20 at ';', 9 at ' ',
// 0xA at '\t', 0xD at '\n' (cursor not advanced), 0xD at '\r' (advanced). A null cursor returns with v0 unchanged.
GT_FUNCTION(0x08AB83CCu, func_08AB83CC, Void, (Game &game, Ptr<Object_088755E4_2> self)) {
    u32 cursor = self->f4;
    if (cursor == 0u) return;
    s32 ch = s8_at(game, cursor);
    for (;;) {
        if (ch == 0) {  return; }
        if (ch == 0x3B) {  return; }
        if (ch == 0x20) {  return; }
        if (ch == 0x9) {  return; }
        if (ch == 0xA) {  return; }
        if (ch == 0xD) return;
        cursor += 1u;
        self->f4 = cursor;
        ch = s8_at(game, cursor);
    }
}

// Calls 0x08B93CD8(self, a1, sp), clears *(self+8), sets *(self+4) to *self (refreshing *self through 0x08BAFF30 when
// *(v1-4) >= 0), then calls 0x08AB836C(self).
GT_FUNCTION(0x08AB859Cu, func_08AB859C, Void, (Game &game, Ptr<Object_08AB859C> self, Ptr<u8> arg1)) {
    Frame frame(game, 0x20u);
    func_08B93CD8(game, pointer_cast<Object_08B93CD8>(self), arg1, frame.at(0u));
    self->f8 = 0u;
    u32 object = self->f0;
    if (s32_at(game, object - 4u) >= 0) {
        func_08BAFF30(game, pointer_cast<Object_08BAFF30>(self));
        object = self->f0;
    }
    self->f4 = object;
    func_08AB836C(game, pointer_cast<Object_08AB836C>(self));
}

} // namespace gt::game
