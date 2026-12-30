// Functions that share the helpers of this file.
#include "gt/types/08AF.hpp"
#include "gt/types/08C4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void clear_mark(Runtime &rt, u32 base, u32 offset) {
    put16(rt, base + offset + 2u, 0xFFFFu);
    put(rt, base + offset + 4u, 0u);
}

} // namespace

// Resets the six sub-lists of the object *self; the last reset is a tail call.
GT_FUNCTION(0x08B043D8u, clear_all_lists, Void, (Game &game, Ptr<Object_0887ACD0_1> self)) {
    Ptr<Object_08AFD994_1> object = 0u;
    {
        GT_FRAME(0x10u);
        object = self->f0;
        clear_mark(game, object, 0x98u);
        put16(game, object + 0x98u, 0xFFFFu);
        put16(game, object + 0x1Cu, 0xFFFFu);
        clear_mark(game, object, 0x1Cu);
        Ptr<Object_08C46E38_1> extra = object->f0.f30;
        erase_halfword_range_2(game, object + 0x2Cu, object->f0.f2C, pointer_cast<u8>(extra));

        extra = object->f0.f3C;
        erase_byte_range_by_memmove(game, object + 0x38u, object->f0.f38, pointer_cast<u8>(extra));

        clear_mark(game, object, 0x0Cu);
        const Ptr<Object_08AFD524> first = pointer_cast<Object_08AFD524>(object->f0.f0);
        extra = pointer_cast<Object_08C46E38_1>(object->f0.f4);
        put16(game, object + 0x0Cu, 0xFFFFu);
        copy_240_byte_records_and_shrink(game, object, first, extra);

        clear_mark(game, object, 0x50u);
        put16(game, object + 0x50u, 0xFFFFu);
        extra = word(game, object + 0x48u);
        erase_eight_byte_range(game, object + 0x44u, bits(object->f0.f44), extra);

        clear_mark(game, object, 0x6Cu);
        put16(game, object + 0x6Cu, 0xFFFFu);
        extra = pointer_cast<Object_08C46E38_1>(object->f60.f4);
        erase_large_record_range(game, address_of(object->f60), pointer_cast<Object_08C49C28_1>(object->f60.f0), extra);

        clear_mark(game, object, 0x88u);
        put16(game, object + 0x88u, 0xFFFFu);
    }
    const Ptr<Object_08C470A4> first = object->f60.f1C;
    const u32 extra = word(game, object + 0x80u);
    erase_six_byte_range(game, object + 0x7Cu, first, extra);
}

} // namespace gt::game
