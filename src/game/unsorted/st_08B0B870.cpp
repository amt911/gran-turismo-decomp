// Structured rewrites of functions from 08B0B870 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08AC.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Tail-calls guest::strcmp on the byte-reversed word stored at *arg0.
GT_FUNCTION(0x08B0B870u, func_08B0B870, Word, (Game &game, Ptr<u8> a0, Ptr<u32> a1)) {
    const Ptr<u8> value = __builtin_bswap32(*a1);
    return gt_libc_strcmp(game, a0, value);
}

// Calls 0x08B0B34C with a stack out-parameter, then 0x08B0B104 on the returned object; if that fails returns the
// out-parameter, otherwise returns the negated unaligned word at object+4 (0 when the object is null).
GT_FUNCTION(0x08B0B87Cu, func_08B0B87C, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_0880D054_2> answer = func_08B0B34C(game, a0, a1, frame.at(0u));
    const Ptr<Object_0880D054_2> object = answer;
    if (object != 0u) {
        const u32 answer_2 = func_08B0B104(game, object);
        if (answer_2 == 0u) return word(game, frame.at(0u));
        else return 0u - unaligned_word(game, object + 4u);
    }
    return 0u;
}

// Calls 0x08B34D40 and 0x08B34D80 on 0x08D47454; if the flag at self+0x30 was set, takes the pointer at self+0x28
// (clearing the flag and the pointer) and tail-calls 0x08B154C0 on it.
GT_FUNCTION(0x08B0C290u, func_08B0C290, Void, (Game &game, Ptr<Object_08B0C290> self)) {
    bool tail = false;
    u32 pending = 0u;
    {
        Frame frame(game, 0x10u);
        func_08B34D40(game, 0x08D47454u);
        if (self->f30 != 0u) {
            pending = self->f28;
            self->f30 = 0u;
            self->f28 = 0u;
        }
        func_08B34D80(game, 0x08D47454u);
        tail = pending != 0u;
    }
    if (tail) func_08B154C0(game, pending);
}

// Detaches the pointer at self+8 (clearing the slot); if it was non-null, tail-calls 0x08B0EA58 on it.
GT_FUNCTION(0x08B0C358u, func_08B0C358, Void, (Game &game, Ptr<Object_08AC0290_1> self)) {
    const Ptr<Object_08AC0248_1> object = self->f8;
    self->f8 = 0u;
    if (object != 0u) func_08B0EA58(game, object);
}

// Tail-calls 0x08B0C380 with (1, 0xFFFF).
GT_FUNCTION(0x08B0C3C4u, func_08B0C3C4, Void, (Game &game)) {
    func_08B0C380(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08B0C380 with (0, 0xFFFF).
GT_FUNCTION(0x08B0C3D0u, func_08B0C3D0, Void, (Game &game)) {
    func_08B0C380(game, 0u, 0xFFFFu);
}

// If self+0x38 is non-null calls 0x08B0DF0C on self, then tail-calls 0x08B0DEB0 with self.
GT_FUNCTION(0x08B1029Cu, func_08B1029C, Word, (Game &game, Ptr<Object_08AC0248_1> self)) {
    {
        Frame frame(game, 0x10u);
        if (self->f4.f2C.f8.f0 != 0u) func_08B0DF0C(game, self);
    }
    return func_08B0DEB0(game, self);
}

// Calls virtual slot +0x10 of self to get a value, creates the block 0x08B1B900 for self+0x94, stores it at self+0x90
// and links it: back pointer at +8, function pointer 0x08B102D0 at +4 (which is also the return value).
GT_FUNCTION(0x08B1039Cu, func_08B1039C, Void, (Game &game, Ptr<Object_08B1039C> self)) {
    Frame frame(game, 0x10u);
    const u32 answer = call_virtual(game, self, 0x10u, {self}).v0;
    const u32 value = answer;
    const Ptr<Object_08B1BA0C> answer_2 = func_08B1B900(game, self + 0x94u, value);
    const Ptr<Object_08B1BA0C> block = answer_2;
    self->f90 = block;
    block->f8 = self;
    block->f4 = 0x08B102D0u;
}

// Clears holder+0xC; if it held an object, calls the object's virtual slot +0x14 and tail-calls 0x08B18088 on it.
GT_FUNCTION(0x08B104F8u, func_08B104F8, Void, (Game &game, u32, Ptr<Object_08B104F8_1> holder)) {
    bool tail = false;
    Ptr<Object_08B18088> object = 0u;
    {
        Frame frame(game, 0x10u);
        object = holder->fC;
        holder->fC = 0u;
        if (object != 0u) {
            call_virtual(game, object, 0x14u, {object});
            tail = true;
        }
    }
    if (tail) func_08B18088(game, object);
}

// Gets the object at self+0x54; if non-null, calls its virtual slot +8 and, when that returns nonzero, tail-calls
// 0x08B0C290 on the result.
GT_FUNCTION(0x08B106ACu, func_08B106AC, Void, (Game &game, Ptr<Object_08AC0248_1> a0)) {
    bool tail = false;
    Ptr<Object_08B0C290> result = 0u;
    {
        Frame frame(game, 0x10u);
        const Ptr<Object_08C3C65C> object = word(game, a0 + 0x54u);
        if (object != 0u) {
            const Ptr<Object_08B0C290> answer = call_virtual(game, object, 8u, {object}).v0;
            result = answer;
            tail = result != 0u;
        }
    }
    if (tail) func_08B0C290(game, result);
}

} // namespace gt::game
