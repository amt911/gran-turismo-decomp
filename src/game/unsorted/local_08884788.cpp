// Functions that share the helpers of this file.
#include "gt/types/08AC.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 read_field(Game &game, u32 slot, u32 chunk, u32 index) {
    lookup_variable_stride_entry(game, slot, chunk, index);
    const u32 value = has_nonzero_target_word(game, slot);
    func_08AC26DC(game);
    return value;
}

} // namespace

GT_FUNCTION(0x08884788u, read_tagged_chunk, Word, (Game &game, Ptr<Object_0886AAA4_1> self, u32, u32 chunk)) {
    GT_FRAME(0x70u);
    GT_LOCAL(Object_08AC2900, local_0, 0u);
    const u32 tag = func_08AC2690(game, chunk);
    if (tag == 0x4C505242u) {
        lookup_variable_stride_entry(game, address_of(local_0), chunk, 0u);
        const u32 value = func_08AC2900(game, &local_0);
        func_08AC26DC(game);
        update_halfword_from_lookup(game, pointer_cast<Object_08884758>(self));
    } else if (tag == 0x52454E44u) {
        const u32 field0 = read_field(game, frame.at(0x24u), chunk, 0u);
        put(game, frame.at(0x38u), field0);
        const u32 field1 = read_field(game, frame.at(0x20u), chunk, 1u);
        const u32 field2 = read_field(game, frame.at(0x1Cu), chunk, 2u);
        put(game, frame.at(0x34u), field2);
        const u32 field3 = read_field(game, frame.at(0x18u), chunk, 3u);
        put(game, frame.at(0x30u), field3);
        const u32 field4 = read_field(game, frame.at(0x14u), chunk, 4u);
        const u32 field5 = read_field(game, frame.at(0x10u), chunk, 5u);
        const u32 field6 = read_field(game, frame.at(0xCu), chunk, 6u);
        const u32 field7 = read_field(game, frame.at(8u), chunk, 7u);
        const u32 field8 = read_field(game, frame.at(4u), chunk, 8u);
        u32 flags = self->flags;
        flags = (flags & ~1u) | (word(game, frame.at(0x38u)) & 1u);
        flags = (flags & ~2u) | ((field1 & 1u) << 1);
        flags = (flags & ~4u) | ((field6 & 1u) << 2);
        self->flags = flags;
        const u32 f3 = word(game, frame.at(0x30u));
        const u32 f2 = word(game, frame.at(0x34u));
        u32 bits;
        if (field5 != 0u) {
            bits = (f3 != 0u) ? 0u : 0x20u;
            if (field4 == 0u) bits |= 4u;
            self->target = pointer_cast<Object_08880D70>(Ptr<Object_088737EC>(bits));
        } else if (field8 != 0u) {
            bits = (f2 != 0u) ? 0u : 0x80u;
            if (f3 == 0u) bits |= 0x10u;
            if (field4 == 0u) bits |= 2u;
            self->target = pointer_cast<Object_08880D70>(Ptr<Object_088737EC>(bits));
        } else if (field7 != 0u) {
            self->target = (f2 != 0u) ? 0x10000u : 0x10080u;
        } else {
            bits = (f2 != 0u) ? 0u : 0x80u;
            if (f3 == 0u) bits |= 8u;
            if (field4 == 0u) bits |= 1u;
            self->target = pointer_cast<Object_08880D70>(Ptr<Object_088737EC>(bits));
        }
    } else if (tag == 0x44495350u) {
        const u32 value = read_field(game, frame.at(0x28u), chunk, 0u);
        const u32 flags = self->flags;
        self->flags = (flags & ~8u) | ((value & 1u) << 3);
    }
    return 0u;
}

} // namespace gt::game
