// Structured rewrites of functions from 08AFAF44 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD7.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/08C4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "gt/render/pictures.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AFAF44 {

using namespace gt::game::structured;

namespace {

// The caller's stack pointer (the word at entry sp holds the caller's first stack argument).
static u32 stack_pointer_400(AllegrexContext &ctx) {
    return ctx.gpr[29];
}

} // namespace

} // namespace st_08AFAF44
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AFAF44;

// Prepares the object self: runs virtual +0x14 with the caller's arguments, stores the config fields, calls the
// preparer at self+0x2C with 0x08B52B70, and on success stores a1/a2 and runs virtual +0x34. Returns 1 when prepared.
GT_FUNCTION(0x08AFAF44u, prepare_textured_picture, Word, (Game &game, Ptr<Object_08AFA874> self, Ptr<Object_08AFA874> first, u32 second, u32 third, u32 arg4, u32 arg5, u32 arg6)) {
    Frame frame(game, 0x30u);
    call_virtual(game, self, 0x14u, {self, first, second, third, arg4, arg5, arg6});
    self->f28 = static_cast<s32>(arg5) < 2 ? 0u : arg5;
    self->fC = arg4;
    put(game, frame.at(0u), arg6);
    const u32 result = render::make_textured_picture(game, address_of(self->part), first, second, third, arg4, arg5, 0u, 0u);
    const u32 prepared = result != 0u ? 1u : 0u;
    if (prepared != 0u) {
        self->width = first;
        self->height = second;
        call_virtual(game, self, 0x34u, {self, 0u, 0u, first, second});
    }
    return prepared;
}

// Constructor for self: runs 0x08AFB360(self), sets the vtable to 0x08CD77F0 and tail-calls 0x08B52B48(self + 0x2C).
GT_FUNCTION(0x08AFB4E8u, Class_08CD77F0_construct_2, Void, (Game &game, Ptr<Object_08AFA5C0> self)) {
    {
        GT_FRAME(0x10u);
        Class_08CD7798_construct_2(game, pointer_cast<Object_08AFB068>(self));
        self->picture[0u].f0 = methods_08CD77F0;
    }
    render::reset_textured_picture(game, self + 0x2Cu);
}

// Walks the linked list starting at the halfword index in self + 0xEC (table at list + 0x44, 8 bytes per link),
// calling 0x08B016F4(list, link) for each link, then sets self + 0xEC to -1.
GT_FUNCTION(0x08AFD994u, clear_element_chain, Void, (Game &game, Ptr<Object_08AFD524> self, Ptr<Object_08AFD994_1> list)) {
    GT_FRAME(0x50u);
    const s32 index = self->chain_head;
    if (index < 0) return;
    const Ptr<Object_089AFA10_2> table_slot = list + 0x44u;
    Ptr<Object_08B01070> link = table_slot->begin + (static_cast<u32>(index) << 3);
    while (link != 0u) {
        const s32 halfword = link->next;
        Ptr<Object_08B01070> next = 0u;
        if (halfword >= 0) next = table_slot->begin + (static_cast<u32>(halfword) << 3);
        register_target_index(game, list, link);
        link = next;
    }
    self->chain_head = 0xFFFFu;
}

// Builds count 16-byte entries at list from the table at self + 0xD8 (slice a3); returns the stack word at 0xE8.
// a0 = self, a1 = destination, a2 = index, a3 = slice, t0 = list, t1 = count, t2 = kind, t3 = other; stack: +0xE0..+0xEC.
GT_FUNCTION(0x08AFDA58u, add_point_plane_contacts, Word,
            (Game &game, Ptr<Object_08AFD524> self, Ptr<Object_08AFD994_1> arg1, u32 arg2, u32 slice, Ptr<Vector4> list, s32 count, u32 kind, Ptr<Object_08AFD524> other)) {
    Frame frame(game, 0xE0u);
    const u32 sp = frame.at(0u);
    put(game, sp + 0x98u, slice);
    put(game, sp + 0x90u, arg1);
    put(game, sp + 0x94u, arg2);
    put(game, sp + 0x9Cu, kind);
    const Ptr<Object_08B03170> base = self->collision_shape + slice * 0x200u + 0x80u;
    if (count > 0) {
        for (u32 i = 0u;; ++i) {
            const u32 slot = find_closest_facing_plane(game, base, word(game, sp + 0x9Cu), list, sp + 0x18u);
            if (static_cast<s32>(slot) >= 0) {
                put(game, sp + 0x14u, list);
                const u64 object = func_08C46034(game, self, sp + 0x14u);
                put(game, sp + 0x84u, static_cast<u32>(object >> 32));
                put(game, sp + 0x38u, static_cast<u32>(object >> 32));
                put(game, sp + 0x80u, static_cast<u32>(object));
                put(game, sp + 0x34u, static_cast<u32>(object));
                const Ptr<Vector3> vector = word(game, static_cast<u32>(object >> 32));
                put_float(game, sp + 0x6Cu, vector->x);
                put_float(game, sp + 0x70u, vector->y);
                put_float(game, sp + 0x74u, vector->z);
                rotate_vector_by_quaternion(game, sp + 0x48u, static_cast<u32>(object), sp + 0x6Cu);
                const u64 placed = func_08BDCCB8(game, sp + 0x48u, self + 0x20u);
                put(game, sp + 0x84u, static_cast<u32>(placed >> 32));
                put(game, sp + 0x30u, static_cast<u32>(placed >> 32));
                put(game, sp + 0x80u, static_cast<u32>(placed));
                put(game, sp + 0x2Cu, static_cast<u32>(placed));
                add_vector3_2(game, sp + 0x54u, static_cast<u32>(placed), static_cast<u32>(placed >> 32));
                const u32 item = func_08C45D8C(game, base + (slot << 4) + 0xE0u);
                const u64 located = func_08BAE278(game, self, item);
                put(game, sp + 0x28u, static_cast<u32>(located >> 32));
                put(game, sp + 0x84u, static_cast<u32>(located >> 32));
                put(game, sp + 0x24u, static_cast<u32>(located));
                put(game, sp + 0x80u, static_cast<u32>(located));
                const Ptr<Object_08AFDA58_source> source = func_08BAE28C(game, sp + 0x24u);
                put(game, sp + 0x10u, source);
                rotate_vector_by_quaternion(game, sp + 0x6Cu, source->f0, source->f4);
                negate_vector3(game, sp + 0x60u, sp + 0x6Cu);
                const u64 oriented = func_08BAC270(game, sp + 0x54u, other + 0x20u);
                put(game, sp + 0x80u, static_cast<u32>(oriented));
                put(game, sp + 0x84u, static_cast<u32>(oriented >> 32));
                put(game, sp + 0x1Cu, static_cast<u32>(oriented));
                put(game, sp + 0x20u, static_cast<u32>(oriented >> 32));
                subtract_vectors(game, sp + 0x3Cu, static_cast<u32>(oriented), static_cast<u32>(oriented >> 32));
                put(game, sp + 0x00u, word(game, sp + 0xE4u));
                put(game, sp + 0x04u, i);
                put(game, sp + 0x08u, sp + 0x3Cu);
                put(game, sp + 0x0Cu, sp + 0x60u);
                const Ptr<Object_08B011F0_result> made = set_element_vectors_in_group_order(game, word(game, sp + 0x90u), sp + 0xE8u, 1u, word(game, sp + 0x94u), word(game, sp + 0x98u), slot, sp + 0x48u, word(game, sp + 0xE0u));
                if (made == 0u) break;
                made->angle = float_at(game, sp + 0x18u);
                const Ptr<Object_088A82F8_2> first = self->collision_shape;
                const Ptr<Object_088A82F8_2> second = other->collision_shape;
                const float sum_y = first->y_coordinate + second->y_coordinate;
                const float sum_x = first->x_coordinate + second->x_coordinate;
                made->f24 = sum_y * 0.5f;
                made->f28 = sum_x * 0.5f;
                const Ptr<Object_088A82F8_2> first2 = self->collision_shape;
                const Ptr<Object_088A82F8_2> second2 = other->collision_shape;
                made->f2C = first2->z_coordinate * second2->z_coordinate;
                const Ptr<u32> flags = word(game, sp + 0xECu);
                *flags |= (1u << (i & 31u));
            }
            ++list;
            if (static_cast<u32>(count) == i + 1u) break;
        }
    }
    return word(game, sp + 0xE8u);
}

// Builds two stack keys and writes the 16-byte key of each record of the block at word(self+0xD8) + index*0x200 + 0x80
// into destination. a0 = self, a1 = destination, a2 = index, a3 = second, t0 = argument. Returns the record count.
GT_FUNCTION(0x08B0066Cu, transform_block_vertices, Word, (Game &game, Ptr<Object_08AFD524> self, Ptr<Object_08B0066C_1> destination, u32 index, Ptr<Object_08AFD524> second, u32 argument_value)) {
    GT_FRAME(0x90u);
    const u64 key = func_08C45F08(game, second, argument_value);
    put(game, frame.at(0x60u), static_cast<u32>(key));
    put(game, frame.at(0x64u), static_cast<u32>(key >> 32));
    put(game, frame.at(0xCu), static_cast<u32>(key));
    put(game, frame.at(0x10u), static_cast<u32>(key >> 32));
    build_transform_matrix(game, frame.at(0x14u), static_cast<u32>(key), static_cast<u32>(key >> 32));
    const Ptr<Object_08B03170> record = self->collision_shape + index * 0x200u + 0x80u;
    const u32 end = record + bit_field(record->packed_counts, 8, 4) * 16u;
    put(game, frame.at(0u), record);
    if (end != record) {
        Ptr<Object_08B03170> current = record;
        while (current != end) {
            const u32 item = func_08C45D84(game, frame.at(0u));
            const u64 copy = func_08C45F1C(game, frame.at(0x14u), item);
            put(game, frame.at(4u), static_cast<u32>(copy));
            put(game, frame.at(8u), static_cast<u32>(copy >> 32));
            put(game, frame.at(0x60u), static_cast<u32>(copy));
            put(game, frame.at(0x64u), static_cast<u32>(copy >> 32));
            transform_vector4(game, address_of(destination->f0), static_cast<u32>(copy), static_cast<u32>(copy >> 32));
            ++destination;
            current = word(game, frame.at(0u)) + 0x10u;
            put(game, frame.at(0u), current);
        }
    }
    return bit_field(record->packed_counts, 8, 4);
}

// Runs 0x08B01070(target, self), sets the target's half +6 to self's half +0x50, records the target's index in the
// table at self + 0x58 into self's +0x50 (and +0x52 when +0x50 was -1) and bumps the counter at +0x54. Returns the count.
GT_FUNCTION(0x08B016F4u, register_target_index, Void, (Game &game, Ptr<Object_08AFD994_1> self, Ptr<Object_08B01070> target)) {
    GT_FRAME(0x10u);
    release_node_chain_2(game, target, self);
    const Ptr<Object_08C46CB0_1> slot = self + 0x50u;
    target->next = static_cast<u32>(slot->next);
    u32 index = 0xFFFFFFFFu;
    if (target != 0u) {
        const u32 difference = target - word(game, word(game, self + 0x58u));
        index = static_cast<u32>(static_cast<s16>(static_cast<s32>(difference) >> 3));
    }
    if (slot->next == -1) slot->index = index;
    slot->next = index;
    const u32 count = slot->count + 1u;
    slot->count = count;
}

// Sets bit 0x80 of the entry's halfword at +0xE2 (entries of 0xF0 bytes from word(self)); when the bit was clear it
// resolves the entry through 0x08C46E38 and updates self+0x2C with 0x08C46DDC if it changed. Returns the halfword.
GT_FUNCTION(0x08B01778u, set_entry_flag_and_unlist, Word, (Game &game, Ptr<Object_08AFD994_1> self, u32 index)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    local_0 = index;
    const Ptr<Object_08AFD524> entry = self->record_array.begin + index * 0xF0u;
    u32 result = entry->flags & 0x80u;
    if (result == 0u) {
        const Ptr<Object_08C46DDC_1> value = find_halfword_3(game, self->record_array.f2C, self->record_array.max_count, address_of(local_0));
        if (value != self->record_array.max_count) {
            erase_halfword_at(game, self + 0x2Cu, value);
        }
        result = entry->flags | 0x80u;
        entry->flags = result;
    }
    return result;
}

} // namespace gt::game
