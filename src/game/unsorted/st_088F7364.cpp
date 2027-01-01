// Structured rewrites of functions from 088F7364 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB3.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/0892.hpp"
#include "gt/types/08BD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088F7364 {

using namespace gt::game::structured;

} // namespace st_088F7364
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088F7364;

// Copies the 16 bytes src -> dst, writes dst+0x10..+0x18 from pair and dst+0x1C..+0x2C from ext, clears word dst+0x30
// and bytes dst+0xFC/+0xFD, sets bit 8 / clears bit 9 of word dst+0x100, and returns that word.
GT_FUNCTION(0x088F7364u, initialize_record_2, Void, (Game &game, Ptr<Object_088F5BB8_2> dst, u32 src, Ptr<Vector3> pair, Ptr<Object_088F7364_3> ext)) {
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put_float(game, dst + offset, float_at(game, src + offset));
    const float ext0 = ext->ext0;  // all five are read before any is stored (the ranges may overlap)
    const float ext1 = ext->f4;
    const float ext2 = ext->ext2;
    const float ext3 = ext->ext3;
    const float ext4 = ext->ext4;
    dst->ext4 = ext4;
    dst->ext2 = ext2;
    dst->ext1 = ext1;
    dst->ext3 = ext3;
    dst->ext0 = ext0;
    dst->x = pair->x;
    dst->y = pair->y;
    dst->z = pair->z;
    const u32 old_flags = dst->flags;
    dst->f30 = 0u;
    const u32 flags = with_bit_field(old_flags | 0x100u, 0u, 9u, 1u);
    dst->flags = flags;
    dst->fFC = 0u;
    dst->fFD = 0u;
}

// a0 = vector of 28-byte elements, a1 = record {count, list}: resizes the vector to `count` elements (erasing the tail or
// appending copies of a temporary built from the record), then hands element i the i-th word of the list.
GT_FUNCTION(0x0892A454u, resize_and_assign_elements, Word, (Game &game, Ptr<Object_0892A454> vector, Ptr<Object_0892A454_1> record)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_0892A424, prototype, 4u);
    const u32 wanted = record->wanted_count;  // read before the call (its delay slot)
    construct_record_prototype(game, &prototype);
    const u32 end = vector->end;
    const Ptr<Object_08BDE18C_2> begin = vector->begin;
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 2) * 0xB6DB6DB7u;  // / 28, exact
    if (wanted < size) {
        erase_records(game, vector, begin + wanted * 28u, end);
    } else {
        insert_28byte_record_copies(game, vector, pointer_cast<Object_08BDE44C>(Ptr<Object_08BDE44C_1>(end)), wanted - size, pointer_cast<Object_08BDF434_3>(&prototype));
    }
    func_08BDD7C8(game, prototype.f10.f0, prototype.f10.f4);
    const u32 second_buffer = prototype.f10.f0;
    if (second_buffer != 0u) gt_libc_free(game, second_buffer);
    func_08BDD7B8(game, prototype.f4.f0, prototype.f4.f4);
    const u32 first_buffer = prototype.f4.f0;
    if (first_buffer != 0u) gt_libc_free(game, first_buffer);
    const u32 count = record->wanted_count;
    if (count == 0u) {
        return count;
    }
    u32 index = 0u;
    u32 offset = 0u;
    do {
        const Ptr<Object_0892A37C_1> value = record->f4[index];
        assign_record_fields(game, vector->begin + offset, value);
        ++index;
        offset += 28u;
    } while (index < record->wanted_count);
    return 0u;  // the failed `index < count` test
}

// Initialiser for the object at self: formats 0x08CB3E70 into a text, passes it to the object's virtual +0x108, releases the
// text, stores a fresh handle at +0x38 (retaining it, releasing the old one), then registers two callbacks (0x08B87108).
// Returns what the last 0x08B87108 call returns.
GT_FUNCTION(0x08AB4EE8u, hNumeric_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x20u);
    const u32 text = frame.at(4u);
    const u32 method = self->method_table->registration_method;  // read before the first call
    String_from_text(game, text, text_08CB3E70, frame.at(1u));
    call_pointer(game, method, {self, text});
    const u32 data = word(game, frame.at(4u));
    if (data - 0xCu != &g_empty_string_sentinel && signed_of(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0) {
        String_free_block(game, data - 0xCu);
    }
    const Ptr<Object_08808D54> handle = hObject_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> old = word(game, self + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, self + 0x38u, handle);
    register_native_method(game, self, text_08CB3E78, 0x08AB4E18u);
    return register_native_method(game, self, text_08CB3E80, 0x08AB4CECu);
}

} // namespace gt::game

