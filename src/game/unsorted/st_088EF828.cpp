// Structured rewrites of functions from 088EF828 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8A.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08CDD.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088EF828 {

using namespace gt::game::structured;

} // namespace st_088EF828
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088EF828;

// Copies the 0x90-byte halfword table at 0x08CDD650 to a0 (16-byte word blocks when both are 4-aligned, else 8-byte
// halfword blocks), then writes the halfword just past the table at a0 + 0x90 and returns it.
GT_FUNCTION(0x088EF828u, copy_default_table, Word, (Game &game, u32 dst)) {
    const Ptr<Object_088EF828_in> table = &g_default_block_table;
    const Ptr<u16> end = address_of(table->f90);
    u32 out = dst;
    if (((dst | table) & 3u) != 0u) {
        for (u32 in = table; in != end; in += 8u, out += 8u) {
            put16(game, out, u16_at(game, in));
            put16(game, out + 2u, u16_at(game, in + 2u));
            put16(game, out + 4u, u16_at(game, in + 4u));
            put16(game, out + 6u, u16_at(game, in + 6u));
        }
    } else {
        for (u32 in = table; in != end; in += 0x10u, out += 0x10u) {
            put(game, out, word(game, in));
            put(game, out + 4u, word(game, in + 4u));
            put(game, out + 8u, word(game, in + 8u));
            put(game, out + 0xCu, word(game, in + 0xCu));
        }
    }
    const u32 tail = *end;
    put16(game, out, tail);
    return tail;
}

// Forwards to 0x088DA6A8, with only the low byte of the last argument.
GT_FUNCTION(0x088F0F24u, forward_to_listener_3, Void, (Game &game, Ptr<Object_088F0EF4>, Ptr<Object_08865F04_2> object, u32 index, u32 value, u32 flag)) {
    GT_FRAME(0x10u);
    forward_to_listener(game, object, index, value, flag & 0xFFu);
}

// a0 = object: installs the vtable 0x08CC3B48, calls 0x088F1C98(object), destroys the held member at +0xC through its
// first virtual slot (passing +8) and clears +8/+0xC, then installs 0x08CBF518 and tail-calls 0x08B64654(object).
GT_FUNCTION(0x088F1CC0u, Class_08CC3B48_destroy_and_free, Void, (Game &game, Ptr<Object_088F1C40> self)) {
    {
        GT_FRAME(0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        self->method_table = methods_08CC3B48;
        release_array_if_active(game, pointer_cast<Object_088F1C98>(self));
        const u32 held = self->handler;
        if (held != 0u) {
            call_virtual(game, held, 0u, {held, self->renderer.lock_base});
            self->handler = 0u;
            self->renderer.lock_base = 0u;
        }
        self->method_table = methods_08CBF518;
    }
    operator_delete(game, self);
}

// a0 = object: installs the vtable 0x08CC3B48, calls 0x088F1C98(object), destroys the held member at +0xC through its
// first virtual slot (passing +8) and clears +8/+0xC, then installs 0x08CBF518 (also the result).
GT_FUNCTION(0x088F200Cu, func_088F200C, Word, (Game &game, Ptr<Object_088F200C> self)) {
    GT_FRAME(0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    self->method_table = methods_08CC3B48;
    release_array_if_active(game, pointer_cast<Object_088F1C98>(self));
    const u32 held = self->third_method_table;
    if (held != 0u) {
        call_virtual(game, held, 0u, {held, self->second_method_table});
        self->second_method_table = 0u;
        self->third_method_table = 0u;
    }
    self->method_table = methods_08CBF518;
    return methods_08CBF518;
}

// a1 = record: rotates its six floats at +0x18..+0x2C back by two, then tail-calls 0x088F2F90(owner, a1, 0x08C8A2A0 +
// (index << 5), a2, a2, 4) with index as the new table base.
GT_FUNCTION(0x088F3254u, rotate_corners_and_draw, Void, (Game &game, Ptr<Object_088F2BA8> owner, Ptr<Object_088F2F90_1> record, u32 material, u32 index)) {
    const Ptr<Object_088F2F90_2> table = data_particle_corner_frames + (index << 5);
    const float at_18 = record->f18;
    const float at_1c = record->f1C;
    const float at_20 = record->f20;
    const float at_24 = record->f24;
    const float at_28 = record->f28;
    const float at_2c = record->f2C;
    record->f2C = at_20;
    record->f18 = at_24;
    record->f1C = at_28;
    record->f20 = at_2c;
    record->f24 = at_18;
    record->f28 = at_1c;
    draw_colored_vertices(game, owner, record, table, material, material, 4u);
}

// (a0, a1, a2, a3, t0): calls 0x088F4AB8(a0, a1, a2, a3, t0), then tail-calls 0x088F4C70(a0, a1, a2, t0).
GT_FUNCTION(0x088F553Cu, Class_08CC3DF0_fill_table_entries_and_continue, Void, (Game &game, Ptr<Object_088F4AB8> self, Ptr<Car> first, Ptr<Object_088A4218> second, u32 third, Ptr<Object_088AA698> fourth)) {
    {
        GT_FRAME(0x20u);
        const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
        fill_table_entries_2(game, self, first);
    }
    write_list_entry_commands(game, self, first, second, fourth);
}

// a0 = out (two words): allocates a 0x828-byte object with 0x08B62344, initialises its vtable and self-pointers, stores
// it at out[0] and its static companion at out[1] (initialising the guarded static once), then tail-calls 0x088F574C.
GT_FUNCTION(0x088F5670u, func_088F5670, Void, (Game &game, Ptr<Object_088F5670> out)) {
    const Ptr<u8> guard = table_08D76128;
    const Ptr<u32> holder = table_08D76130;
    {
        GT_FRAME(0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
        const Ptr<Object_08BB8EAC> p = static_cast<u32>(operator_new(game, 0x828u));
        p->entry_count = 0u;
        p->f80C = 0u;
        p->secondary_method_table = methods_08CC3DF0;
        p->subobject_method_table = methods_08CC3BA8;
        p->method_table = methods_08CC3BA8;
        p->magic = 0x12345678u;
        p->subobject = p + 0x408u;
        p->f820 = 0u;
        p->self = p;
        p->f824 = 1u;
        out->f0 = p;
        if (*guard == 0u) {
            if (static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(guard))) != 0u) {
                *holder = methods_08CC3E20;
                cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
            }
        }
        out->holder = holder;
    }
    init_suspension_records(game);
}

} // namespace gt::game

