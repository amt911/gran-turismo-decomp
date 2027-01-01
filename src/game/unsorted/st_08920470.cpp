// Structured rewrites of functions from 08920470 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08CC6.hpp"
#include "gt/types/0892.hpp"
#include "gt/functions/0892.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08920470 {

using namespace gt::game::structured;

} // namespace st_08920470
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08920470;

// Constructor (a0 = object, a1 = word, a2 = word): runs the base constructor 0x08925FE4(object, a1), installs the
// vtable 0x08CC5F20, stores a2 at +8 and tail-calls 0x089211A0(object).
GT_FUNCTION(0x08921218u, Class_08CC5F20_construct_2, Word, (Game &game, Ptr<Object_089211A0> self, u32 second, Ptr<Object_0891FC34_3> third)) {
    {
        GT_FRAME(0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        func_08925FE4(game, pointer_cast<Object_08925FE4>(self), second);
        self->method_table = methods_08CC5F20;
        self->f8 = third;
    }
    return Class_08CC5F20_clear_blocks_and_set_flag(game, self);
}

// Constructor (a0 = object, a1 = word, a2 = word): runs the base constructor 0x08925FE4(object, a1), installs the
// vtable 0x08CC5F40, stores a2 at +8 and tail-calls 0x0892125C(object).
GT_FUNCTION(0x08921290u, Class_08CC5F40_construct, Word, (Game &game, Ptr<Object_0892125C> self, u32 second, u32 third)) {
    {
        GT_FRAME(0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        func_08925FE4(game, pointer_cast<Object_08925FE4>(self), second);
        self->method_table = methods_08CC5F40;
        self->f8 = third;
    }
    return Class_08CC5F40_initialize_default_object_fields(game, self);
}

// Same constructor as 0x08921290: base 0x08925FE4(object, a1), vtable 0x08CC5F40, a2 at +8, tail call 0x0892125C(object).
GT_FUNCTION(0x089212D4u, Class_08CC5F40_construct_2, Word, (Game &game, Ptr<Object_0892125C> self, u32 second, u32 third)) {
    {
        GT_FRAME(0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        func_08925FE4(game, pointer_cast<Object_08925FE4>(self), second);
        self->method_table = methods_08CC5F40;
        self->f8 = third;
    }
    return Class_08CC5F40_initialize_default_object_fields(game, self);
}

// Constructor (a0 = object, a2 = word, flag_word = flag byte): base 0x08925FE4(object), vtable 0x08CC6000, a2 at +8, zeroed
// words at +0xC..+0x28, the flag at +0x35, zero byte at +0x34 and floats 5.0 at +0x2C and 50.0 at +0x30; returns the vtable.
GT_FUNCTION(0x0892145Cu, Class_08CC6000_construct, Word, (Game &game, Ptr<Object_08920468> self, u32 value, Ptr<Object_0891FC34_3> word_arg, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{31u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    func_08925FE4(game, pointer_cast<Object_08925FE4>(self), value);
    self->method_table = methods_08CC6000;
    self->f8 = word_arg;
    self->yaw = 0.0f;
    self->pitch = 0.0f;
    self->drift = 0.0f;
    self->f18 = 0u;
    self->translation_x = 0.0f;
    self->translation_y = 0.0f;
    self->f24 = 0u;
    self->f28 = 0u;
    self->animated = flag;
    self->speed = 5.0f;
    self->f30 = 50.0f;
    self->f34 = 0u;
    return methods_08CC6000;
}

// 0x089277B4() answers an object; tail-calls its virtual slot +0x2C with the object.
GT_FUNCTION(0x089279E0u, query_looked_up_object, Word, (Game &game, Ptr<Object_0891FC34_3> self)) {
    GT_FRAME(0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{31u, 0x0u}});
    const Ptr<Object_089279E0_answer> object = func_089277B4(game, self);
    const Ptr<Object_089279E0_table> table = object->method_table;
    frame.close();
    return call_pointer(game, table->method_address, {object}).v0;
}

} // namespace gt::game

