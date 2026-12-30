// Structured rewrites of functions from 088B5534 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088B.hpp"
#include "gt/functions/088B.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Copies a transformed set of floats from the source pointer at word(source_slot + 4) into self: +0x28/+0x2C/+0x30 =
// (+0x10, +0x18, -+0x14), +0x34/+0x38/+0x3C = (-+0x28, -+0x30, +0x2C), +0x40/+0x44/+0x48 = (+0x1C, +0x24, -+0x20),
// +0x64..+0x6C = (+0x6CC, +0x6D4, -+0x6D0). Returns the source pointer in v0 and -source[0x6D0] in f0.
GT_FUNCTION(0x088B5534u, copy_transformed_source_floats, Void, (Game &game, Ptr<Object_088B5534> self, Ptr<Object_088B5534_1> source_slot)) {
    self->f28 = source_slot->kind_record->f10;
    self->f2C = source_slot->kind_record->f18;
    self->f30 = -source_slot->kind_record->f14;
    self->f34 = -source_slot->kind_record->f28;
    self->f38 = -source_slot->kind_record->f30;
    self->f3C = source_slot->kind_record->f2C;
    self->f40 = source_slot->kind_record->f1C;
    self->f44 = source_slot->kind_record->f24;
    self->f48 = -source_slot->kind_record->f20;
    self->f64 = source_slot->kind_record->f6CC;
    self->f68 = source_slot->kind_record->f6D4;
    const Ptr<Object_088B46A8_pointer> source = source_slot->kind_record;
    const float last = -source->f6D0;
    self->f6C = last;
}

} // namespace gt::game
