// Functions from 08898000 on, in address order.
#include "gt/globals/08CC2.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08CDD.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/types/0892.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"
#include "gt/render/drawing.hpp"
#include "gt/render/lights.hpp"
#include "gt/render/lists.hpp"
#include "gt/render/matrices.hpp"
#include "gt/render/meshes.hpp"
#include "gt/render/pixels.hpp"
#include "gt/render/transforms.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// compare_and_discard_member(this) -> compare_and_discard(this + 0x20).
GT_FUNCTION(0x088981E0u, compare_and_discard_member, Void, (Game &game, Ptr<Object_088981E0> self, Ptr<Object_08898110_1> object)) {
    GT_FRAME(0x10u);
    compare_and_discard(game, address_of(self->f20), object);
}

// 0x088981FC: calls is_matching on the object at self + 0x20 with the other arguments unchanged.
GT_FUNCTION(0x088981FCu, is_matching_2, Word, (Game &game, Ptr<Object_088981FC> self, Ptr<Object_088977E4_1> object, u32 first, u32 second, u32 third, u32 fourth, u32 fifth, u32 sixth)) {
    GT_FRAME(0x10u);
    return is_matching(game, address_of(self->matcher), object, first, second, third, fourth, fifth, sixth);
}

GT_FUNCTION(0x08898218u, func_08898218, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08898220u, func_08898220, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08898228u, func_08898228, Void, (Game &)) {
}

// get_aligned_size(...) -> func_088B13C4(...) rounded up to 16.
GT_FUNCTION(0x08898230u, get_aligned_size, Word, (Game &game)) {
    GT_FRAME(0x10u);
    return (func_088B13C4(game) + 15u) & ~15u;
}

GT_FUNCTION(0x08898254u, get_member_value_plus_128, Word, (Game &game, Ptr<Object_08898254> self)) {
    u32 answer = 0u;
    const Ptr<Object_08896FB8> member = address_of(self->member);
    {
        GT_FRAME(0x10u);
        answer = func_08896FB8(game, member);
    }
    return answer + 0x80u;
}

// is_driver_human(this): CarDriverParameter::is_human(&this->member20).
GT_FUNCTION(0x08898274u, is_driver_human, Void, (Game &game, u32 self)) {
    GT_FRAME(0x10u);
    CarDriverParameter_is_human(game, self + 0x20u);
}

GT_FUNCTION(0x08898290u, func_08898290, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08898298u, func_08898298, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x088982A0u, func_088982A0, Word, (Game &)) {
    return 0u;
}

// query_member_2(this): func_08896FB8(&this->member20).
GT_FUNCTION(0x088982A8u, query_member_2, Void, (Game &game, Ptr<Object_088982A8> self)) {
    GT_FRAME(0x10u);
    func_08896FB8(game, address_of(self->f20));
}

// construct_screen_subobject_pair(this): func_088F946C(this), vtable 0x08CC20A8, +0x30..+0x40 = 0, +0x30 = a new 16-byte object (vtable 0x08CC2220,
// +0xC = this), +0x38 = a new 20-byte table of four code pointers.
GT_FUNCTION(0x088982C4u, construct_screen_subobject_pair, Void, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x10u);
    (void)func_088F946C(game, pointer_cast<u32>(self));
    self->replay = pointer_cast<Object_088910E4>(methods_08CC20A8);
    for (const u32 offset : {48u, 52u, 56u, 60u, 64u}) put(game, self + offset, 0u);
    const Ptr<Object_08898FF8> first = static_cast<u32>(operator_new(game, 16u));
    first->method_table = pointer_cast<Object_088983DC_table>(methods_08CC2220);
    first->slot_list = self;
    first->fill_callback = 0u;
    first->f8 = 0u;
    put(game, self + 48u, first);
    const Ptr<Object_088C4D5C> second = static_cast<u32>(operator_new(game, 20u));
    second->method_table = pointer_cast<Object_088983DC_table_v2>(methods_08CC32D0);
    second->second_method_table = methods_08CC3300;
    second->third_method_table = methods_08CC3318;
    second->fourth_method_table = methods_08CC332C;
    second->track = 0u;
    put(game, self + 56u, second);
}

GT_FUNCTION(0x088984C4u, func_088984C4, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 first, u32 index)) {
    return get_slot_object(game, self, first, index);
}

GT_FUNCTION(0x088984CCu, func_088984CC, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 car, u32 slot)) {
    return get_slot_entry_2(game, self, car, slot);
}

GT_FUNCTION(0x088984D4u, func_088984D4, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 value)) {
    return get_selected_slot_object(game, self, value);
}

GT_FUNCTION(0x088984DCu, func_088984DC, Word, (Game &game, Ptr<Object_08865F04_2> base, u32 index)) {
    return find_selected_slot_object(game, base, index);
}

// 0x088984E4 (a0 = the object, a1 = a second argument, a2 = an 8-byte source, a3 = a byte): the bytes 3, 0, 6, 7 and 5 of the source and a3 are
// laid out in the 12-byte structure at sp as three four-byte groups — (source[3], source[3], source[3], 0), (source[0], source[0], source[0], 0)
// and (source[6], source[7], a3, source[5]) — and the object's virtual +0x14 is called with (object, a1, sp, a3).
GT_FUNCTION(0x088984E4u, apply_expanded_byte_groups, Word, (Game &game, Ptr<Object_088984E4> object, u32 second, Ptr<Object_088984E4_2> source, u32 alpha)) {
    GT_FRAME(0x20u);
    // every byte is read before the first store, as the asm does
    const u32 byte3 = source->f3;
    const u32 byte0 = source->f0;
    const u32 byte5 = source->f5;
    const u32 byte6 = source->f6;
    const u32 byte7 = source->f7;
    const u32 built = frame.at(0u);
    for (unsigned group = 0; group < 2u; ++group) {
        const Ptr<Object_088984E4_base> base = built + 0x4u * group;
        const u32 value = group == 0u ? byte3 : byte0;
        base->f0 = value;
        base->f1 = value;
        base->f2 = value;
        base->f3 = 0u;
    }
    put8(game, built + 0x8u, byte6);
    put8(game, built + 0x9u, byte7);
    put8(game, built + 0xAu, alpha);
    put8(game, built + 0xBu, byte5);
    const u32 handler = object->method_table->slot_driver_setter;
    return call_pointer(game, handler, {object, second, built, alpha}).v0;
}

GT_FUNCTION(0x0889854Cu, is_key_result_one, Word, (Game &game, Ptr<Object_08865F04_2> object, u32 key)) {
    u32 answer = 0u;
    {
        GT_FRAME(0x10u);
        answer = func_088F8A14(game, object, key);
    }
    return (answer ^ 1u) == 0u ? 1u : 0u;
}

// 0x08898570 (a0 = object, a1, a2, a3): 0x088F8D58 makes the base whose +0x20 0x08897470 fills from a3; with an object
// at +0x40 and a non-null a3, a kind of 1 runs 0x0889854C and 0x088970E0 / 0x088984E4, anything else the object's
// virtual +0x14 with a zeroed three-word record at sp.
GT_FUNCTION(0x08898570u, set_slot_driver_parameter, Void, (Game &game, Ptr<Object_08865F04_2> self, u32 arg1, u32, Ptr<Object_0885C1D0_3> arg3)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08898570_base> base = get_selected_slot_object(game, self, arg1);
    assign_from(game, address_of(base->driver_parameter), arg3);
    const Ptr<Object_088984E4> present = word(game, self + 0x40u);
    ;  // v1 still holds it on the early exits
    if (present == 0u || arg3 == 0u) return;
    const u32 kind = CarDriverParameter_type(game, arg3);
    if (kind == 1u) {
        const u32 record = is_key_result_one(game, self, arg1);
        const Ptr<Object_088984E4> owner = word(game, self + 0x40u);
        const Ptr<Object_088984E4_2> value = func_088970E0(game, arg3);
        apply_expanded_byte_groups(game, owner, arg1, value, record);
        return;
    }
    const Ptr<Object_088984E4> object = word(game, self + 0x40u);
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    put(game, frame.at(8u), 0u);
    const Ptr<Object_08898570_vtable> vtable = object->method_table;
    const u32 target = vtable->slot_driver_setter;
    call_address(game, target, {object, arg1, frame.at(0u), target});
}

// Sets the two words of the attached object, when there is one.
GT_FUNCTION(0x08898648u, set_attached_pair, Word, (Game &game, Ptr<Object_08898648> self, u32 first, u32 second)) {
    const Ptr<Object_08898648_result> attached = self->attached;
    if (attached != 0u) {
        attached->f8 = second;
        attached->f4 = first;
    }
    return attached;
}

// func_08898664(this, x): +0x34 = x; x's +0x10 = +0x30 when x is set.
GT_FUNCTION(0x08898664u, func_08898664, Void, (Game &game, Ptr<Object_08865F04_2> self, Ptr<World> x)) {
    put(game, self + 52u, x);
    if (x != 0u) x->manager = word(game, self + 48u);
}

GT_FUNCTION(0x0889867Cu, func_0889867C, Void, (Game &game, Ptr<Object_08865F04_2> self, Ptr<Object_0889867C_1> value)) {
    put(game, self + 60u, value);
}

GT_FUNCTION(0x08898684u, func_08898684, Void, (Game &game, Ptr<Object_08865F04_2> self, Ptr<Object_088984E4> value)) {
    put(game, self + 64u, value);
}

GT_FUNCTION(0x088987B4u, func_088987B4, Void, (Game &)) {
}

GT_FUNCTION(0x0889886Cu, func_0889886C, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 value)) {
    return Class_08CC3EC8_forward_value_to_all_objects(game, pointer_cast<u32>(self), value);
}

// compute_aligned_total_size() -> (func_088F8A9C() + 16 + func_088B1348(func_088B1340())) rounded up to 16.
GT_FUNCTION(0x08898874u, compute_aligned_total_size, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 base = func_088F8A9C(game) + 16u;
    const u32 extra = func_088B1348(game, func_088B1340(game));
    return (base + extra + 15u) & ~15u;
}

// load_selection_from_buffer(self, base, third) -> base + compute_aligned_total_size(third), after self->+0x40's virtual slot 0x44 runs with
// set_selection_bytes(self, base + 0x10).
GT_FUNCTION(0x088988B4u, load_selection_from_buffer, Void, (Game &game, Ptr<Object_088988B4> self, Ptr<Object_088988B4_1> base, u32 third)) {
    GT_FRAME(0x10u);
    const u32 value = set_selection_bytes(game, self, base + 0x10u);
    const u32 object = self->f40;
    call_virtual(game, object, 0x44u, {object, value});
    (void)(base + compute_aligned_total_size(game));
}

GT_FUNCTION(0x08898E5Cu, func_08898E5C, Void, (Game &)) {
}

GT_FUNCTION(0x08898E64u, Class_08CC2190_destroy_and_free, Void, (Game &game, Ptr<Object_08898E64> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CC2020;
        release_held_object_2(game, address_of(self->f20));
        self->method_table = methods_08CC3E60;
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08898EA8u, func_08898EA8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08898EB0u, func_08898EB0, Void, (Game &)) {
}

GT_FUNCTION(0x08898EB8u, func_08898EB8, Void, (Game &)) {
}

GT_FUNCTION(0x08898EC0u, func_08898EC0, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08898EC8u, func_08898EC8, Void, (Game &)) {
}

GT_FUNCTION(0x08898ED0u, func_08898ED0, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08898ED8u, func_08898ED8, Void, (Game &)) {
}

GT_FUNCTION(0x08898EE0u, func_08898EE0, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08898EE8u, func_08898EE8, Void, (Game &game, Ptr<Object_08898E64> self)) {
    GT_FRAME(0x10u);
    Class_08CC3E60_construct(game, self);
    self->method_table = methods_08CC2020;
    Class_08CC1FF0_construct(game, address_of(self->f20));
    self->method_table = methods_08CC2190;
    self->f50 = 0u;
}

GT_FUNCTION(0x08898F78u, release_base_member_and_vtable, Word, (Game &game, Ptr<Object_08898F78> self)) {
    self->method_table = methods_08CC2020;
    {
        GT_FRAME(0x10u);
        release_held_object_2(game, address_of(self->f20));
    }
    self->method_table = methods_08CC3E60;
    return methods_08CC3E60;
}

GT_FUNCTION(0x08898FB8u, Class_08CC2190_destroy, Word, (Game &game, Ptr<Object_08898E64> self)) {
    self->method_table = methods_08CC2020;
    {
        GT_FRAME(0x10u);
        release_held_object_2(game, address_of(self->f20));
    }
    self->method_table = methods_08CC3E60;
    return methods_08CC3E60;
}

// Class_08CC2220_get_entry_state(this, i) -> the state of entry i (get_selected_slot_object on +0xC): 2 when its virtual +0x38 holds,
// 1 when +0x60 holds, the byte +0x8 is set or +0x74 holds, else 0.
GT_FUNCTION(0x08898FF8u, Class_08CC2220_get_entry_state, Word, (Game &game, Ptr<Object_08898FF8> self, u32 value)) {
    const Ptr<Object_08865F04_2> list = self->slot_list;
    if (list == 0u) return 0u;
    GT_FRAME(0x10u);
    const Ptr<Object_08898FF8_entry> entry = get_selected_slot_object(game, list, value);
    u32 result = 0u;
    if (entry != 0u) {
        if (call_pointer(game, entry->method_table->f38, {entry}).v0 != 0u) result = 2u;
        else if (call_pointer(game, entry->method_table->f60, {entry}).v0 != 0u || entry->f8 != 0u ||
                 call_pointer(game, entry->method_table->f74, {entry}).v0 != 0u)
            result = 1u;
    }
    return result;
}

// Class_08CC2220_get_entry_record(this, i, record *out) -> whether entry i was described: by its virtual +0x64(&r, i), the
// fill hook +0x4(i, &r, +0x8), or a default record (clear_input_state, kind 16, scale 4096); copied to out.
GT_FUNCTION(0x08899094u, Class_08CC2220_get_entry_record, Word, (Game &game, Ptr<Object_08898FF8> self, u32 i, Ptr<u8> out)) {
    GT_FRAME(0x40u);
    const Ptr<Object_08899094_entry> entry = get_selected_slot_object(game, self->slot_list, i);
    u32 result = 1u;
    if (entry != 0u) {
        result = call_pointer(game, entry->method_table->f64, {entry, frame.at(0u), i}).v0;
    } else if (const u32 fill = self->fill_callback; fill != 0u) {
        (void)call_pointer(game, fill, {i, frame.at(0u), self->f8});
    } else {
        (void)clear_input_state(game, frame.at(0u));
        put8(game, frame.at(0u), 16u);
        put16(game, frame.at(14u), 4096u);
    }
    (void)copy_32_byte_record(game, frame.at(0u), out);
    return result;
}

// Class_08CC2220_is_entry_flagged(this, i) -> 1 when this->ptrC exists and get_selected_slot_object(ptrC, i)'s byte at +9 is set.
GT_FUNCTION(0x088993A0u, Class_08CC2220_is_entry_flagged, Word, (Game &game, Ptr<Object_08898FF8> self, u32 value)) {
    const Ptr<Object_08865F04_2> owner = self->slot_list;
    u32 result = 0u;
    if (owner != 0u) {
        GT_FRAME(0x10u);
        const Ptr<Object_088993A0_picked> picked = get_selected_slot_object(game, owner, value);
        if (picked != 0u && picked->is_flagged != 0u) result = 1u;
    }
    return result;
}

// Class_08CC2220_get_entry_word(this, i) -> the word at +0x10 of get_selected_slot_object(this->ptrC, i), or 0.
GT_FUNCTION(0x088993E4u, Class_08CC2220_get_entry_word, Word, (Game &game, Ptr<Object_08898FF8> self, u32 value)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088993E4_picked> picked = get_selected_slot_object(game, self->slot_list, value);
    return picked != 0u ? u32(picked->f10) : 0u;
}

// Class_08CC2220_set_entry_record(this, i, src): a copy of the record src (copy_and_unpack_record) handed to the virtual +0x68 of
// get_selected_slot_object(+0xC, i).
GT_FUNCTION(0x088994F8u, Class_08CC2220_set_entry_record, Void, (Game &game, Ptr<Object_08898FF8> self, u32 i, Ptr<Object_088994F8_2> src)) {
    if (self->slot_list == 0u) return;
    GT_FRAME(0x20u);
    GT_LOCAL(Object_0892B6B0, local_0, 0u);
    (void)copy_and_unpack_record(game, &local_0, src);
    const u32 target = get_selected_slot_object(game, self->slot_list, i);
    if (target != 0u) call_slot(game, target, 0x68u, {target, address_of(local_0)});
}

// Through the object at +0x40 of the record at +0xC (its virtual +0x1C gives r): Class_08CC2220_apply_value_to_child(this, _,
// x) -> r's virtual +0xC (r, x) when x; func_08899564 -> r's virtual +0x8 (r, x), else 0;
// Class_08CC2220_get_child_float -> r's virtual +0x10, else 0.0.
GT_FUNCTION(0x088995CCu, Class_08CC2220_apply_value_to_child, Void, (Game &game, Ptr<Object_08898FF8> self, u32 lookup_key, u32 x)) {
    const Ptr<Object_088984E4> object = word(game, self->slot_list + 0x40u);
    if (object == 0u || x == 0u) return;
    u32 r;
    {
        GT_FRAME(0x10u);
        r = call_pointer(game, object->method_table->f1C, {object, lookup_key}).v0;
    }
    if (r == 0u) return;
    const Ptr<Object_088995CC_answer> answer = Ptr<Object_088995CC_r>(r)->f0;
    call_address(game, answer->fC, {r, x});
}

// evaluate_plane_at_point with other constants:
GT_FUNCTION(0x08899634u, get_plane_distance, Float, (Game &game, Ptr<Vector4> self, Ptr<Vector3> object)) {
    float product_x = object->x;
    float term_w = object->y;
    const float answer = self->x;
    float product_y = self->y;
    const float point_z = object->z;
    const float answer_2 = hot::psp_mul(answer, product_x);
    product_y = hot::psp_mul(product_y, term_w);
    product_x = self->z;
    term_w = self->w;
    const float answer_3 = answer_2 + product_y;
    product_x = hot::psp_mul(product_x, point_z);
    const float answer_4 = answer_3 + product_x;
    return answer_4 + term_w;
}

// Constructors that only set a vtable and one member +0x4: func_0889966C (0x08CC22B0), func_0889B088
// (0x08CC2288).
GT_FUNCTION(0x0889966Cu, func_0889966C, Void, (Game &game, Ptr<Object_0889966C> self, Ptr<Object_088737EC> value)) {
    self->f4 = value;
    self->method_table = methods_08CC22B0;
}

// func_08884B80 with other constants:
GT_FUNCTION(0x08899680u, func_08899680, Word, (Game &game, Ptr<Object_08899680> self, Ptr<Object_08899680_1> object)) {
    const u32 value = object->f74;
    self->f0 = value;
    return value;
}

GT_FUNCTION(0x088996C8u, func_088996C8, Void, (Game &)) {
}

GT_FUNCTION(0x088996D0u, func_088996D0, Void, (Game &)) {
}

// Leaf: cross product of the three-float vectors at a1 (a) and a2 (b) stored at a0: x = a.y*b.z - a.z*b.y, y = a.z*b.x - a.x*b.z,
// z = a.x*b.y - a.y*b.x, with the multiplications and subtractions as the single-precision ops of the asm (f0 = z on exit).
GT_FUNCTION(0x088996D8u, cross_product, Void, (Game &game, Ptr<Vector3> out, Ptr<Vector3> a, Ptr<Vector3> b)) {
    const float ax = a->x;
    const float ay = a->y;
    const float az = a->z;
    const float bx = b->x;
    const float by = b->y;
    const float bz = b->z;
    const float x = hot::psp_mul(ay, bz) - hot::psp_mul(az, by);
    const float y = hot::psp_mul(az, bx) - hot::psp_mul(ax, bz);
    const float z = hot::psp_mul(ax, by) - hot::psp_mul(ay, bx);
    out->x = x;
    out->y = y;
    out->z = z;
}

GT_FUNCTION(0x08899AA0u, func_08899AA0, Void, (Game &)) {
}

GT_FUNCTION(0x08899AA8u, func_08899AA8, Void, (Game &)) {
}

GT_FUNCTION(0x08899B18u, func_08899B18, Word, (Game &)) {
    return 0u;
}

// Virtual call (slot +0x10) on the object at +0xB04 of the one at +4.
GT_FUNCTION(0x08899B20u, func_08899B20, Word, (Game &game, Ptr<Object_08899B20> self)) {
    const Ptr<Object_08899B20_owner> owner = self->owner;
    const Ptr<Object_08899B20_object> object = owner->fB04;
    const Ptr<Object_08899B20_table> table = object->table;
    const u32 method = table->f10;
    low_word_before(game, owner);
    return call_address(game, method, {object}).v0;
}

GT_FUNCTION(0x08899BB0u, func_08899BB0, Void, (Game &)) {
}

// render::set_colour with other constants:
GT_FUNCTION(0x08899BB8u, func_08899BB8, Void, (Game &game, u32 value)) {
    g_08CDD090 = value;
}

GT_FUNCTION(0x08899BC4u, func_08899BC4, Void, (Game &)) {
}

GT_FUNCTION(0x08899BCCu, func_08899BCC, Void, (Game &)) {
}

GT_FUNCTION(0x08899BD4u, func_08899BD4, Void, (Game &)) {
}

GT_FUNCTION(0x08899BDCu, func_08899BDC, Void, (Game &)) {
}

GT_FUNCTION(0x08899D58u, func_08899D58, Word, (Game &game, Ptr<Object_08899D58> self, Ptr<Object_0889973C_1> graphics)) {
    return draw_widget_in_top_box(game, self->widget, graphics);
}

GT_FUNCTION(0x08899D60u, get_nested_value, Word, (Game &game, Ptr<Object_08899D60> self)) {
    const Ptr<Object_08899D60_answer> answer = self->f0->entries[1u].f8;
    u32 value = 0u;
    if (answer != 0u) value = answer->f10;
    return value;
}

GT_FUNCTION(0x08899D7Cu, func_08899D7C, Void, (Game &)) {
}

// Static constructor entry: for (1, 0xFFFF) sets the four floats at 0x08CE2FE0.
GT_FUNCTION(0x08899DDCu, init_static_floats, Word, (Game &game, u32 phase, u32 priority)) {
    if (phase != 1u) {
        return 1u;
    }
    if (priority != 0xFFFFu) return 0xFFFFu;
    g_lit_list_scale_b = 1.0f;
    g_small_on_screen_scale = 5.0f;
    bits(g_depth_offset_scale) = 0x3E19999Au;
    g_lit_list_scale_a = 1.0f;
    return 0xFFFFu;
}

// func_08899E34(holder) -> the byte at +0x70 of the object it points to.
GT_FUNCTION(0x08899E34u, func_08899E34, Word, (Game &game, Ptr<Object_08899E34> self)) {
    return u8_at(game, self->f0 + 0x70u);
}

GT_FUNCTION(0x08899E44u, func_08899E44, Word, (Game &game, Ptr<Object_08899E34> self, u32 value)) {
    const Ptr<Object_088737EC> inner = self->f0;
    inner->fB80 = value;
    return self->f0;
}

GT_FUNCTION(0x08899E88u, get_holder_float_d, Float, (Game &game, Ptr<u32> out, Ptr<Object_08899E88_1> owner)) {
    const Ptr<Object_08899E88_object> object = owner->fB04;
    const Ptr<Object_08899E88_table> table = object->table;
    GT_FRAME(0x10u);
    const float result = call_pointer(game, table->get_float_method, {object, table}).f0;
    *out = std::bit_cast<u32>(result);
    return result;
}

GT_FUNCTION(0x08899EC0u, func_08899EC0, Void, (Game &game, Ptr<u32> self)) {
    *self = 0u;
}

GT_FUNCTION(0x08899EC8u, get_holder_float_g, Float, (Game &game, Ptr<u32> out, Ptr<Object_08899EC8_1> owner)) {
    const Ptr<Object_08899EC8_object> object = owner->fB04;
    const Ptr<Object_08899EC8_table> table = object->table;
    GT_FRAME(0x10u);
    const float result = call_pointer(game, table->get_float_method, {object, table}).f0;
    *out = std::bit_cast<u32>(result);
    return result;
}

GT_FUNCTION(0x08899F00u, get_holder_float_h, Float, (Game &game, Ptr<u32> out, Ptr<Object_08899F00_1> owner)) {
    const Ptr<Object_08899F00_object> object = owner->fB04;
    const Ptr<Object_08899F00_table> table = object->table;
    GT_FRAME(0x10u);
    const float result = call_pointer(game, table->get_float_method, {object, table}).f0;
    *out = std::bit_cast<u32>(result);
    return result;
}

GT_FUNCTION(0x08899F38u, get_holder_float_a, Float, (Game &game, Ptr<u32> out, Ptr<Object_08899F38_1> owner)) {
    const Ptr<Object_08899F38_object> object = owner->fB04;
    const Ptr<Object_08899F38_table> table = object->table;
    GT_FRAME(0x10u);
    const float result = call_pointer(game, table->get_float_method, {object, table}).f0;
    *out = std::bit_cast<u32>(result);
    return result;
}

GT_FUNCTION(0x08899F70u, get_holder_float_b, Float, (Game &game, Ptr<u32> out, Ptr<Object_08899F70_1> owner)) {
    const Ptr<Object_08899F70_object> object = owner->fB04;
    const Ptr<Object_08899F70_table> table = object->table;
    GT_FRAME(0x10u);
    const float result = call_pointer(game, table->get_float_method, {object, table}).f0;
    *out = std::bit_cast<u32>(result);
    return result;
}

GT_FUNCTION(0x08899FE4u, get_holder_float_d_copy, Float, (Game &game, Ptr<u32> out, Ptr<Object_08899FE4_1> owner)) {
    const Ptr<Object_08899FE4_object> object = owner->fB04;
    const Ptr<Object_08899FE4_table> table = object->table;
    GT_FRAME(0x10u);
    const float result = call_pointer(game, table->get_float_method, {object, table}).f0;
    *out = std::bit_cast<u32>(result);
    return result;
}

// is_entry_allowed_for_kind with other constants:
GT_FUNCTION(0x0889A090u, is_entry_kind_unflagged, Word, (Game &game, Ptr<Object_0889A090> self, u32 kind, u32 index)) {
    const Ptr<Object_0889A090_entry> entry = self->entries + ((index << 6) - (index << 4));
    if (kind == 2u) {
        return (entry->flags & 0x4u) == 0u ? 1u : 0u;
    } else if (kind == 1u) {
        return (entry->flags & 0x8u) == 0u ? 1u : 0u;
    } else {
        return 1u;
    }
}

GT_FUNCTION(0x0889A0F4u, func_0889A0F4, Word, (Game &game, Ptr<Object_0889A0F4> self, Ptr<Object_0889A0F4_1> object)) {
    const u32 value = object->fB00;
    self->f0 = value;
    return value;
}

// 0x0889A2A4 (a0 = this): 0x08B569A0() starts it. Two passes (index 0 / 1) each take the object at this + 0x40 (the
// second at this + 0x50); when it and its +0x68 answer, 0x08AF8904(*(+0x68), +0x68) runs and two 0xD4-byte rows from
// this + 0x70 + pass * 0x1A8: the object at +0xB04 is asked through +0x40 with 2 * pass + row, and when the row's
// +0xD8 byte is set and the answer's +0x24 virtual is nonzero, 0x08B568DC(row + 0x14) and
// 0x08AF9E88(*(+0x68), row, +0x68, 0) run. 0x08AF8434(*(+0x68)) closes each pass; 0x08B56940() is the tail call.
GT_FUNCTION(0x0889A2A4u, render_track_rows_for_passes, Word, (Game &game, Ptr<Object_0889A2A4> self)) {
    {
        GT_FRAME(0x30u);
        render::push_matrix(game);
        for (u32 pass = 0u; pass != 2u; ++pass) {
            const Ptr<Object_0889A2A4_object> object = word(game, self + (pass != 0u ? 0x10u : 0u) + 0x40u);
            if (object == 0u) continue;
            const Ptr<Object_08AF7FF8_1> state = object->state;
            if (state == 0u) continue;
            set_current_track(game, state->header, state);
            const Ptr<Object_0889A2A4_row_base> row_base = self + pass * 0x1A8u + 0x70u;
            for (u32 row = 0u; row != 2u; ++row) {
                const Ptr<Object_0889A2A4_holder> holder = self->holder;
                const Ptr<Object_0889A2A4_answer> answer = call_pointer(game, holder->table->f40, {holder, pass * 2u + row}).v0;
                const u32 at = row_base + row * 0xD4u;
                if (row_base->row_data[row].f0 == 0u) continue;
                if (call_pointer(game, answer->table->f24, {answer}).v0 == 0u) continue;
                render::load_matrix(game, at + 0x14u);
                run_track_entry_for_mode(game, state->header, row, state, 0u);
            }
            reset_pending_object(game, state->header);
        }
    }
    return render::pop_matrix(game);
}

// draw_visible_layers(this): draws the four layers (212-byte records from +0x70) the model (+0x30's +0x68) has
// visible (+0xD9 of each, the layer's virtual +0x24): blend (render::set_culled_side of +0xD4), texture
// (render::load_matrix), current layer +0xB0C, run_track_entry_for_mode — between set_current_track and reset_pending_object, with the
// GU state saved (render::push_matrix / render::pop_matrix) and the blend restored.
GT_FUNCTION(0x0889A3C0u, draw_visible_layers, Void, (Game &game, Ptr<Object_0889A3C0> self)) {
    const Ptr<Object_0889A3C0_owner> owner = self->owner;
    if (owner == 0u) return;
    const Ptr<Object_08AF7FF8_1> model = owner->model;
    if (model == 0u) return;
    u32 blend;
    {
        GT_FRAME(0x20u);
        (void)render::push_matrix(game);
        blend = render::culled_side(game);
        (void)set_current_track(game, model->header, model);
        for (u32 layer = 0u, record = self + 112u; layer < 4u; ++layer, record += 212u) {
            const Ptr<Object_0889A3C0_source> source = self->source;
            const Ptr<Object_0889A3C0_item> item = call_pointer(game, source->table->f40, {source, layer}).v0;
            if (u8_at(game, record + 217u) == 0u) continue;
            if (call_pointer(game, item->table->f24, {item}).v0 == 0u) continue;
            if (const u32 mode = word(game, record + 212u); static_cast<s32>(mode) >= 0)
                (void)render::set_culled_side(game, mode);
            (void)render::load_matrix(game, record + 84u);
            self->layer = layer;
            (void)run_track_entry_for_mode(game, model->header, layer, model, 0u);
        }
        (void)reset_pending_object(game, model->header);
        (void)render::set_culled_side(game, blend);
    }
    render::pop_matrix(game);
}

// x = (float +8) * 6: render::set_morph gets its fraction (x minus its truncation) in f12, and the truncation is returned.
GT_FUNCTION(0x0889A57Cu, Class_08CC2260_set_morph_from_value, Word, (Game &game, Ptr<Object_0889A57C> self)) {
    GT_FRAME(0x20u);
    const float six = std::bit_cast<float>(0x40C00000u);
    const float scaled = hot::psp_mul(self->morph_value, six);
    const u32 whole = truncated_word(scaled);
    const float fraction = scaled - static_cast<float>(static_cast<s32>(whole));
    render::set_morph(game, fraction);
    return whole;
}

// advance_clock_if_allowed(this, x, t): advance_clock_and_notify(this's +0x0, x, t) when func_08899E34(this, x) holds.
GT_FUNCTION(0x0889AB24u, advance_clock_if_allowed, Void, (Game &game, Ptr<Object_08899E34> self, Ptr<Object_08899D84> x, float t)) {
    {
        GT_FRAME(0x20u);
        const u32 answer = func_08899E34(game, self);
        if (answer == 0u) return;
    }
    advance_clock_and_notify(game, self->f0, x, t);
}

// Command dispatch over `op` (0..0x45) on the object at self[4][0xB04], returning the value the original leaves in a0.
GT_FUNCTION(0x0889AD18u, Class_08CC2288_dispatch_render_command, Word, (Game &game, Ptr<Object_0889AD18> self, u32 op)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088737EC> owner = self->owner;
    const Ptr<Object_08899D84> t = owner->painter;
    if (t == 0u) return 0u;
    if (op >= 0x46u) return 0u;
    switch (op) {
    case 0: {
        const GuestResult r = call_virtual(game, t, 0x64u, {t});
        return (std::bit_cast<float>(0x3DCCCCCDu) < r.f0) ? 1u : 0u;
    }
    case 1: case 2: case 3: case 4: {
        const GuestResult r = call_virtual(game, t, 0xA4u, {t, op - 1u});
        render::set_morph(game, r.f0);
        return 0u;
    }
    case 5: {
        const GuestResult r = call_virtual(game, t, 0x5Cu, {t});
        render::set_morph(game, r.f0);
        return 0u;
    }
    case 6: {
        const GuestResult r = call_virtual(game, t, 0x9Cu, {t, 0u});
        render::set_morph(game, r.f0);
        return 0u;
    }
    case 42: case 43: case 44: case 45: {
        const GuestResult r = call_virtual(game, t, 0x9Cu, {t, op - 0x2Au});
        render::set_morph(game, r.f0);
        return 0u;
    }
    case 7:
        return word(game, owner + 0x74u);
    case 8: {
        const GuestResult r = call_virtual(game, t, 0x60u, {t});
        (void)render::rotate_z(game, psp_mul(r.f0, std::bit_cast<float>(0x42652EE0u)));
        return 0u;
    }
    case 9:
        (void)render::multiply_matrix(game, owner + 0x8A0u);
        return 0u;
    case 10:
        return 0u;
    case 11: case 12: case 13: case 14: {
        const Ptr<Object_0889AD18_o> o = word(game, owner + 0x58u);
        const u32 third = o == 0u ? 0u : u32(o->f10);
        aim_through_virtuals_2(game, t, op - 0xBu, third);
        return 0u;
    }
    case 15: case 16: case 17: case 18: {
        const u32 k = op - 0xFu;
        const Ptr<Object_0889AD18_r> r = owner + k * 0xD4u + 0x70u;
        rotate_x_by_child_angle(game, t, k);
        if ((k & 1u) != 0u) (void)render::rotate_y(game, std::bit_cast<float>(0x43340000u));
        r->fD8 = 1u;
        render::select_matrices(game, 3u);
        (void)render::load_matrix(game, r + 0x94u);
        (void)render::multiply_matrix(game, r + 0x14u);
        render::select_matrices(game, 0u);
        return 0u;
    }
    case 36: case 37: case 38: case 39: {
        const Ptr<Object_0889AD18_e> e = owner + op * 0xD4u - 0x1D58u;
        const u32 lit = e->lit;
        const u32 r = render::culled_side(game);
        u32 flag = ((r ^ 2u) == 0u) ? 1u : 0u;
        flag ^= lit;
        e->state = flag == 0u ? 1u : 2u;
        e->fD1 = 1u;
        return 0u;
    }
    case 52: case 53: {
        const GuestResult r = call_virtual(game, t, op == 0x34u ? 0x68u : 0x6Cu, {t});
        render::set_morph(game, r.f0);
        return 0u;
    }
    case 56: case 57: {
        const GuestResult r = call_virtual(game, t, 0x74u, {t, op - 0x38u});
        render::set_morph(game, r.f0);
        return 0u;
    }
    case 67: case 68: case 69: {
        const Ptr<Object_0889AD18_s> s = owner + op * 0xA4u - 0x21FCu;
        if (s->f28 == 0u) return 0u;
        (void)render::rotate_x(game, s->x_angle);
        (void)render::rotate_y(game, s->y_angle);
        const Ptr<Object_08AF8590> group = self->owner->second_node.f8[0u];
        if (group == 0u) return 0u;
        store_object_matrix(game, group, s + 0x58u, static_cast<s32>(s->f4));
        (void)render::push_matrix(game);
        (void)render::load_matrix(game, s + 0x58u);
        const Ptr<Object_08AF8590> base = self->owner->second_node.f8[0u];
        const Ptr<Object_08AF8750> entry = base->entries + s->entry_index * 48u;
        const u32 found = is_object_visible(game, entry);
        s->found = found;
        (void)render::pop_matrix(game);
        return s->found != 0u ? 0u : 1u;
    }
    default:
        if (op - 0x14u < 0x10u)
            (void)render::multiply_matrix(game, owner + 0x4A0u + ((op - 0x14u) << 6u));
        return 0u;
    }
}

GT_FUNCTION(0x0889B074u, func_0889B074, Word, (Game &game, Ptr<Object_0889AD18> self, Ptr<Object_088737EC> value)) {
    self->owner = value;
    self->method_table = methods_08CC2288;
    return methods_08CC2288;
}

GT_FUNCTION(0x0889B088u, func_0889B088, Void, (Game &game, Ptr<Object_0889AD18> self, Ptr<Object_088737EC> value)) {
    self->owner = value;
    self->method_table = methods_08CC2288;
}

GT_FUNCTION(0x0889B09Cu, func_0889B09C, Word, (Game &game, Ptr<Object_0889966C> self, Ptr<Object_088737EC> value)) {
    self->f4 = value;
    self->method_table = methods_08CC22B0;
    return methods_08CC22B0;
}

// prepare_held_object(holder) -> 1: the object it holds (+0x0) is prepared (resize_list_and_rebind, attach_node_entry) and
// flagged ready (+0x70).
GT_FUNCTION(0x0889B5E8u, prepare_held_object, Void, (Game &game, Ptr<Object_08899D60> holder)) {
    GT_FRAME(0x10u);
    (void)resize_list_and_rebind(game, holder->f0);
    (void)attach_node_entry(game, holder->f0);
    holder->f0->f70 = 1u;
}

// Draws the car model self+4 for `scene`: body and shadow on the ground plane, then the final pass (with the environment passes when
// self+8 is set and the car has a reflection list). The result is what the original leaves in v0 on each path.
GT_FUNCTION(0x0889BAB0u, Class_08CC2378_draw_car_model, Word, (Game &game, Ptr<Object_0889BAB0> self, Ptr<Object_0889BAB0_1> scene)) {
    GT_FRAME(0x180u);
    GT_LOCAL(Object_08BAC0D0_3, local_4, 4u);
    GT_LOCAL(Object_08BAC0D0_2, local_8, 8u);
    GT_LOCAL(Object_08BAC0D0_1, local_C, 0xCu);
    GT_LOCAL(Object_08BAC0D0_4, local_10, 0x10u);
    GT_LOCAL(Object_08BAC0D0_3, local_14, 0x14u);
    GT_LOCAL(Object_08BAC0D0_2, local_18, 0x18u);
    const auto car = [&] { return u32(self->car); };
    const auto car_virtual = [&](u32 slot) {
        const u32 object = word(game, car() + 0xB04u);
        return call_virtual(game, object, slot, {object});
    };
    const u32 allowed = is_object_box_visible(game, word(game, car() + 0xB04u));
    if (allowed == 0u) return 0u;
    const Ptr<Object_0889BAB0_body_owner> body_owner = word(game, car() + 0x20u);
    if (body_owner == 0u) return 0u;
    const Ptr<Object_0889BAB0_body> body = body_owner->body;
    if (body == 0u) return body_owner;
    const Ptr<Object_08AF7FF8_1> list = body->list;
    if (list == 0u) return body_owner;
    const GuestResult visibility = car_virtual(0x48u);
    if (visibility.f0 <= 0.0f) return visibility.v0;
    if (car_virtual(0x48u).f0 < 0.9f) set_up_screen_state_2(game);
    const u32 transform = frame.at(0x28u);
    call_virtual(game, self, 0x10u, {self, transform});
    const bool lit = query_found_object(game, scene) != 0u;
    const u32 light = query_found_object(game, scene);
    put(game, frame.at(0x130u), 0u);
    const GuestResult tint = car_virtual(0x4Cu);
    const u32 colour = frame.at(0x70u);
    GT_LOCAL(Object_08BAC0D0, white, 0x88u);
    put(game, frame.at(0x20u), tint.v0);
    put(game, frame.at(0x120u), tint.v0);
    put(game, frame.at(0x24u), tint.v1);
    put(game, frame.at(0x124u), tint.v1);
    local_14.third_float = bits_of(0.0f);
    put_float(game, frame.at(0x1Cu), 0.0f);
    local_18.second_float = bits_of(0.0f);
    local_10.fourth_float = bits_of(1.0f);
    set_four_floats_2(game, colour, frame.at(0x1Cu), &local_18, &local_14, &local_10);
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put_float(game, frame.at(offset), 1.0f);
    set_four_floats_2(game, &white, &local_C, &local_8, &local_4, frame.at(0u));
    const float tint_level = float_at(game, frame.at(0x20u));
    GT_LOCAL(u32[4], light_object, 0x40u);
    put_float(game, frame.at(0x84u), 1.0f);
    light_object[0] = methods_08CC23D0;
    light_object[2] = word(game, frame.at(0x24u));
    light_object[3] = colour;
    put_float(game, frame.at(0x80u), 1.0f);
    light_object[1] = word(game, frame.at(0x20u));
    if (light != 0u) {
        put(game, frame.at(0x130u), 1u);
        call_virtual(game, light, 8u, {light, scene, address_of(light_object[0])});
    }
    GT_LOCAL(Object_08AF4504_1, projection, 0x98u);
    light_object[0] = methods_08CC23E0;
    render::get_matrix(game, 1u, address_of(projection), 0u, 0u);
    GT_LOCAL(Vector4, plane, 0x50u);
    const u32 ground_owner = word(game, car() + 0xB04u);
    call_virtual(game, ground_owner, 0x20u, {ground_owner, address_of(plane)});
    const u32 point = frame.at(0x34u);
    put_float(game, point + 8u, float_at(game, frame.at(0x30u)));
    put_float(game, point, float_at(game, transform));
    put_float(game, point + 4u, -((psp_mul(plane.x, float_at(game, transform)) + psp_mul(plane.z, float_at(game, frame.at(0x30u)))) + plane.w) / plane.y);
    const float depth = compute_projected_ratio(game, &plane, point, pointer_cast<Object_08AF52E4_2>(&projection));
    const u32 matrix = frame.at(0xD8u);
    if (0.0f < depth && !(plane.y == 0.0f)) {
        render::set_depth_offset(game, psp_mul(-depth, g_depth_offset_scale));
        if (!(tint_level == 0.0f)) {
            render::push_matrix(game);
            render::translate(game, 0.0f, float_of(0x3C23D70Au), 0.0f);
            GT_LOCAL(Object_08B55140_2, flat, 0x60u);
            render::get_light(game, 0x65u, 0xDu, &flat);
            build_oblique_projection_matrix(game, matrix, pointer_cast<Vector3>(&flat), &plane.x);
            render::multiply_matrix(game, matrix);
            render::multiply_matrix(game, car() + 0x460u);
            render::set_mesh_ambient_low(game, float_at(game, colour), float_at(game, colour + 4u), float_at(game, colour + 8u), float_at(game, colour + 0xCu));
            run_one_or_all_track_entries(game, list->header, 1u, list, 0u);
            render::pop_matrix(game);
        }
        render::push_matrix(game);
        render::translate(game, 0.0f, float_of(0x3C23D70Au), 0.0f);
        for (u32 offset = 0u; offset < 0x40u; offset += 4u) put(game, matrix + offset, word(game, data_car_model_matrix + offset));
        const float height = plane.y;
        put_float(game, frame.at(0x10Cu), -plane.w / height);
        put_float(game, frame.at(0xDCu), -plane.x / height);
        put_float(game, frame.at(0xFCu), -plane.z / height);
        render::multiply_matrix(game, matrix);
        render::multiply_matrix(game, car() + 0x460u);
        const float fade = car_virtual(0xECu).f0;
        render::set_mesh_ambient_low(game, float_at(game, colour), float_at(game, colour + 4u), float_at(game, colour + 8u), psp_mul(fade, float_at(game, colour + 0x14u)));
        run_one_or_all_track_entries(game, list->header, 2u, list, 0u);
        render::set_mesh_ambient_low(game, float_of(white.red), float_of(white.green), float_of(white.blue), float_of(white.alpha));
        draw_lit_list_elements(game, car(), 1u);
        render::set_mesh_ambient_low(game, 1.0f, 1.0f, 1.0f, 1.0f);
        render::pop_matrix(game);
        render::set_depth_offset(game, 0.0f);
    }
    render::push_matrix(game);
    render::multiply_matrix(game, car() + 0x460u);
    bool foggy = true;
    if (func_08AF2924(game, pointer_cast<Object_08AF2924>(scene)) == 0u) {
        const Ptr<Object_0889A19C> target = car();
        const float distance = func_08AF2B64(game, scene);
        foggy = update_small_on_screen_flag(game, target, 1u, distance) != 0u;
    }
    prepare_four_slots(game, car(), word(game, car() + 0xB04u));
    if (lit) render::set_mesh_ambient(game, float_at(game, frame.at(0x80u)), float_at(game, frame.at(0x80u)), float_at(game, frame.at(0x80u)), 1.0f);
    const Ptr<Object_0889BAB0_wheels> wheels = word(game, car() + 0x58u);
    const Ptr<u16> flags = wheels != 0u ? Ptr<u16>(wheels->flags) : nullptr;
    put8(game, car() + 0x149u, 1u);
    put8(game, car() + 0x21Du, 1u);
    put8(game, car() + 0x2F1u, 1u);
    put8(game, car() + 0x3C5u, 1u);
    if (self->f8 != 0u && word(game, car() + 0x68u) != 0u) {
        render::select_matrices(game, 1u);
        render::push_matrix(game);
        set_depth_planes(game, &projection, 0.1f, 100.0f);
        render::load_matrix(game, address_of(projection));
        render::select_matrices(game, 0u);
        render::set_depth_range(game, 0.0f, float_of(0x3C23D70Au));
        run_one_or_all_track_entries(game, word(game, car() + 0x68u), 0u, list, 0u);
        render::set_colour_from(game, 1.0f, 1.0f, 1.0f, 1.0f);
        constexpr u32 states[][2] = {{3u, 1u}, {4u, 1u}, {5u, 1u}, {6u, 1u}, {0u, 0u}, {8u, 0u}, {9u, 0u}};
        for (const auto &state : states) render::set_texture_option(game, state[0], state[1]);
        const u32 texture = render::drawn_picture(game);
        render::set_texture(game, 0u, texture, 1u, 0x200u);
        render::set_texture_size(game, 0u, 0x200u, 0x200u);
        render::set_texture_scale(game, float_of(0x3D72FC95u), float_of(0xBD651EB8u));
        for (u32 pass = 0u; pass < 2u; ++pass) {
            render::set_texture_offset(game, pass == 0u ? float_of(0x3E9E0000u) : float_of(0x3F210000u), float_of(0x3CE51EB8u));
            run_one_or_all_track_entries(game, word(game, car() + 0x68u), pass + 3u, list, 0u);
        }
        if (flags != 0u && (*flags & 0x40u) != 0u) draw_visible_layers(game, car());
        render::set_depth_range(game, 0.0f, 1.0f);
        render::select_matrices(game, 1u);
        render::pop_matrix(game);
        render::select_matrices(game, 0u);
    } else {
        run_one_or_all_track_entries(game, list->header, foggy ? 5u : 0u, list, 0u);
        draw_visible_layers(game, car());
        render::set_mesh_ambient_low(game, float_of(white.red), float_of(white.green), float_of(white.blue), float_of(white.alpha));
        draw_lit_list_elements(game, car(), 0u);
    }
    render::pop_matrix(game);
    if (lit) render::set_mesh_ambient(game, 1.0f, 1.0f, 1.0f, 1.0f);
    func_08AF7DE8(game, 0u);
    render::disable(game, 0x71u);
    if (word(game, frame.at(0x130u)) == 0u) return 0u;
    return call_virtual(game, light, 0xCu, {light, scene}).v0;
}

} // namespace gt::game
