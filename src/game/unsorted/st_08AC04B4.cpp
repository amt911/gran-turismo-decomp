// Structured rewrites of functions from 08AC04B4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088A.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Prepares a request for (kind, key) on this (self) with handler flag and extra x; returns whether it has a handler.
GT_FUNCTION(0x08AC04B4u, func_08AC04B4, Void, (Game &game, Ptr<Object_08AC032C> self, u32 a1, u32 a2, u32 a3, Ptr<Object_08AC04B4_4> a4)) {
    const u32 kind = a1;
    const u32 key = a2;
    const u32 flag = a3 & 0xFFu;
    const Ptr<Object_08AC04B4_4> x = a4;
    self->fC = 0u;
    self->fD = 0u;
    Frame frame(game, 0x20u);
    const Ptr<Object_08AC0248_1> request = func_08B0EA48(game, 0u, key);
    if (request == 0u) {
        self->f8 = request;
        return;
    }
    self->f8 = request;
    const Ptr<Object_08C3C65C> handler = word(game, request + 84u);
    if (handler == 0u) {
        func_08B0EA58(game, request);
        self->f8 = 0u;
        return;
    }
    handler->f14 = flag;
    put8(game, self->f8 + 104u, 1u);
    put(game, self->f8 + 124u, kind);
    func_08B0DE84(game, self->f8, x);
    call_virtual(game, self, 0x8u, {self, 1u});
    self->fE = 1u;
}

// Stores the request value from first/flag at this+0x1C (via 08B1554C or 08B0C650) and returns whether it is non-negative.
GT_FUNCTION(0x08AC0584u, func_08AC0584, Void, (Game &game, Ptr<Object_08AC032C> self, Ptr<u32> first, u32 a2)) {
    const u32 flag = a2 & 0xFFu;
    Frame frame(game, 0x20u);
    const Ptr<Object_08AC0584_object> object = self->f18;
    const u32 field = object->f14->fC;
    if (flag != 0u) {
        self->f1C = func_08B1554C(game, object->f0, first, field);
    } else {
        put(game, frame.at(0u), first);
        put(game, frame.at(4u), field);
        self->f1C = func_08B0C650(game, object->f0, frame.at(0u));
    }
}

// Opens a voice for (a, key) on this (self) with handler b, c, d; sets it up or releases it, then tail-calls the stream's +8.
GT_FUNCTION(0x08AC0764u, func_08AC0764, Word, (Game &game, Ptr<Object_088AFBA4> self, u32 a1, u32 a2, u32 a3, Ptr<Object_08AC04B4_4> a4, u32 a5)) {
    Ptr<Object_08AC0248_1> result = 0u;
    const u32 a = a1;
    const u32 key = a2;
    const u32 b = a3 & 0xFFu;
    const Ptr<Object_08AC04B4_4> c = a4;
    const u32 d = a5;
    self->fC = 0u;
    self->fD = 0u;
    {
        Frame frame(game, 0x20u);
        const u32 source = call_virtual(game, self, 0x14u, {self, a, key, a3}).v0;
        const Ptr<Object_08AC0248_1> stream = func_08AC0674(game, key, source, self); result = stream;
        if (stream == 0u) {
            self->f8 = stream;
            return result;
        }
        self->f8 = stream;
        const Ptr<Object_08C3C65C> voice = word(game, stream + 84u);
        if (voice == 0u) {
            result = func_08B0EA58(game, stream);
            self->f8 = 0u;
            return result;
        }
        voice->f14 = b;
        put(game, self->f8 + 124u, a);
        func_08B0DE84(game, self->f8, c);
        call_virtual(game, self, 0x8u, {self, 0u});
        self->fE = 1u;
        call_virtual(game, self, 0xCu, {self, d});
    }
    const Ptr<Object_08AC0248_1> stream = self->f8;
    return call_slot(game, stream, 8u, {stream}).v0;
}

// Builds a 16-byte block at sp from the pair at a3 (at +8/+0xC, zeros at +0/+4) and calls 08AC0A14(a0, a1, a2, block, t0).
GT_FUNCTION(0x08AC0A44u, func_08AC0A44, Word, (Game &game, u32 a0, Ptr<Object_08AC04B4_4> a1, u32 a2, Ptr<Object_08AC0A44_3> pair, u32 a4)) {
    Frame frame(game, 0x20u);
    const u32 flags = a4 & 0xFFu;
    put(game, frame.at(0xCu), pair->f4);
    put(game, frame.at(8u), pair->f0);
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    return func_08AC0A14(game, a0, a1, a2, frame.at(0u), flags);
}

// Tail-calls 08AC0A14(a0, 0, a1, a2, a3 & 0xFF).
GT_FUNCTION(0x08AC0AACu, func_08AC0AAC, Word, (Game &game, u32 a0, u32 a1, Ptr<Object_08AC0880_2> a2, u32 a3)) {
    return func_08AC0A14(game, a0, 0u, a1, a2, a3 & 0xFFu);
}

// Builds a 16-byte block at sp from the pair at a3 (at +0/+4, zeros at +8/+0xC) and calls 08AC0A14(a0, a1, a2, block, t0).
GT_FUNCTION(0x08AC0BB8u, func_08AC0BB8, Word, (Game &game, u32 a0, Ptr<Object_08AC04B4_4> a1, u32 a2, Ptr<Object_08AC0BB8_3> pair, u32 a4)) {
    Frame frame(game, 0x20u);
    const u32 flags = a4 & 0xFFu;
    const u32 block = frame.at(0u);
    put(game, block + 4u, pair->f4);
    put(game, block, pair->f0);
    put(game, block + 8u, 0u);
    put(game, block + 0xCu, 0u);
    return func_08AC0A14(game, a0, a1, a2, block, flags);
}

// Builds a 16-byte block at sp from the pair at t0 (at +8/+0xC, zeros at +0/+4) and calls 08AC0F08(a0..a3, block, t1).
GT_FUNCTION(0x08AC1028u, func_08AC1028, Word, (Game &game, Ptr<Object_08AC0248_1> a0, u32 a1, Ptr<Object_08AC04B4_4> a2, u32 a3, Ptr<Object_08AC1028_4> source, u32 a5)) {
    Frame frame(game, 0x20u);
    const u32 block = frame.at(0u);
    put(game, block + 0xCu, source->f4);
    put(game, block + 8u, source->f0);
    put(game, block, 0u);
    put(game, block + 4u, 0u);
    return func_08AC0F08(game, a0, a1, a2, a3, block, a5 & 0xFFu);
}

// Tail-calls 08AC0F08(a0, a1, 0, a2, a3, t0 & 0xFF).
GT_FUNCTION(0x08AC1060u, func_08AC1060, Word, (Game &game, Ptr<Object_08AC0248_1> a0, u32 a1, u32 a2, Ptr<Object_08AC0880_2> a3, u32 a4)) {
    return func_08AC0F08(game, a0, a1, 0u, a2, a3, a4 & 0xFFu);
}

// Builds a zero 16-byte block at sp and calls 08AC0F08(a0, a1, a2, a3, block, t0).
GT_FUNCTION(0x08AC10FCu, func_08AC10FC, Word, (Game &game, Ptr<Object_08AC0248_1> a0, u32 a1, Ptr<Object_08AC04B4_4> a2, u32 a3, u32 a4)) {
    Frame frame(game, 0x20u);
    const u32 flag = a4 & 0xFFu;
    const u32 block = frame.at(0u);
    put(game, block, 0u);
    put(game, block + 4u, 0u);
    put(game, block + 8u, 0u);
    put(game, block + 0xCu, 0u);
    return func_08AC0F08(game, a0, a1, a2, a3, block, flag);
}

// Builds a 16-byte block at sp from the pair at t0 (at +0/+4, zeros at +8/+0xC) and calls 08AC0F08(a0..a3, block, t1).
GT_FUNCTION(0x08AC1164u, func_08AC1164, Word, (Game &game, Ptr<Object_08AC0248_1> a0, u32 a1, Ptr<Object_08AC04B4_4> a2, u32 a3, Ptr<Object_08AC1164_4> source, u32 a5)) {
    Frame frame(game, 0x20u);
    const u32 flag = a5 & 0xFFu;
    const u32 block = frame.at(0u);
    put(game, block + 4u, source->f4);
    put(game, block, source->f0);
    put(game, block + 8u, 0u);
    put(game, block + 0xCu, 0u);
    return func_08AC0F08(game, a0, a1, a2, a3, block, flag);
}

// Builds a 16-byte block at sp from the pair at a3 (at +8/+0xC, zeros at +0/+4) and calls 08AC1060(a0, a1, a2, block, t0).
GT_FUNCTION(0x08AC11E4u, func_08AC11E4, Word, (Game &game, Ptr<Object_08AC0248_1> a0, u32 a1, u32 a2, Ptr<Object_08AC11E4_3> pair, u32 a4)) {
    Frame frame(game, 0x20u);
    const u32 flags = a4 & 0xFFu;
    const u32 block = frame.at(0u);
    put(game, block + 0xCu, pair->f4);
    put(game, block + 8u, pair->f0);
    put(game, block, 0u);
    put(game, block + 4u, 0u);
    return func_08AC1060(game, a0, a1, a2, block, flags);
}

// Builds a zero block at sp and the pair at a3 at sp+0x10, then calls 08AC0F08(a0, a1, a2, sp, sp+8, t0).
GT_FUNCTION(0x08AC121Cu, func_08AC121C, Word, (Game &game, Ptr<Object_08AC0248_1> a0, u32 a1, Ptr<Object_08AC04B4_4> a2, Ptr<Object_08AC121C_3> pair, u32 a4)) {
    Frame frame(game, 0x30u);
    const u32 flag = a4 & 0xFFu;
    put(game, frame.at(0x10u), pair->f0);
    put(game, frame.at(0x14u), pair->f4);
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    put(game, frame.at(8u), 0u);
    put(game, frame.at(0xCu), 0u);
    return func_08AC0F08(game, a0, a1, a2, frame.at(0u), frame.at(8u), flag);
}

} // namespace gt::game
