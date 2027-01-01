// Structured rewrites of functions from 08A905B4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A905B4 {

using namespace gt::game::structured;

namespace {

// Builds the entry for `key` from the node held in `seed`, through the holders `temporary` and `result`, and stores it in `out`.
static void build_entry_819(Runtime &rt, AllegrexContext &ctx, u32 out, u32 key, u32 seed, u32 temporary, u32 result) {
    call(rt, ctx, 0x08A924F0u, {temporary, seed});
    call(rt, ctx, 0x08A91A38u, {result, key, temporary});
    if (out != result) call(rt, ctx, guest::holder_reset, {out, word(rt, result)});
    call(rt, ctx, guest::holder_destroy, {result});
    call(rt, ctx, guest::holder_destroy, {temporary});
}

} // namespace

} // namespace st_08A905B4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A905B4;

// Walks the owner's table (owner at self+0x30, table at owner+0x1C) downward from entry `steps`: stops at the first node whose
// key (+4) >> 8 is not 0, or after `steps` steps, and returns that value.
GT_FUNCTION(0x08A905B4u, find_nonzero_key_backward, Word, (Game &game, Ptr<Object_08A905B4> self, u32 steps)) {
    GT_FRAME(0x20u);
    u32 offset = steps * 4u;
    u32 count = 0u;
    u32 value = 0u;
    do {
        const Ptr<Object_08A61DD4_object> owner = self->code_object;
        if (owner == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08A905B4_node> node = word(game, owner->slots + offset);
        offset -= 4u;
        value = node->key >> 8;
        if (steps == count) break;
        ++count;
    } while (value == 0u);
    return value;
}

// Calls 0x08A906F8 on the global object at 0x08CFF600.
GT_FUNCTION(0x08A907C0u, hCode_fill_class, Word, (Game &game)) {
    return hCode_register_members(game, g_code_class_handle);
}

// Assigns the pointer held at self+0x14 to the holder `destination`, unless that is the same holder.
GT_FUNCTION(0x08A91914u, Class_08CD43D8_copy_held_pointer_to, Word, (Game &game, Ptr<Object_08A91914> self, u32 destination)) {
    const Ptr<u32> source = address_of(self->held_class);
    if (source != destination) return gt_core_holder_reset(game, destination, *source);
    return source;
}

// Calls 0x08A921E0 with (1, 0xFFFF).
GT_FUNCTION(0x08A92230u, hClass_enlist_at_start, Word, (Game &game)) {
    return hClass_enlist_class(game, 1u, 0xFFFFu);
}

// Calls 0x08A92DF8 on the global object at 0x08CFF628.
GT_FUNCTION(0x08A92F54u, hClass_fill_class, Word, (Game &game)) {
    return hClass_register_members(game, g_class_class_handle);
}

// Calls 0x08A936A8 with (1, 0xFFFF).
GT_FUNCTION(0x08A936F8u, hByteStream_enlist_at_start, Word, (Game &game)) {
    return hByteStream_enlist_class(game, 1u, 0xFFFFu);
}

// Calls 0x08A94338 on the global object at 0x08CFF648.
GT_FUNCTION(0x08A94448u, hByteStream_fill_class, Word, (Game &game)) {
    return hByteStream_register_members(game, g_byte_stream_class_handle);
}

// Copy assignment: self takes a fresh aligned copy of other's buffer (data +0x14, size +0x18/+0x1C, alignment +0x20).
// Returns self; nothing is done when both are the same object.
GT_FUNCTION(0x08A94758u, assign_aligned_buffer_copy, Word, (Game &game, Ptr<Object_08A94758> self, Ptr<Object_08A5D888_1> other)) {
    GT_FRAME(0x10u);
    if (self != other) {
        assign_tree(game, pointer_cast<Object_08A5B8B0>(self), other);
        const Ptr<Object_0880D054_2> old_data = self->f14;
        if (old_data != 0u) gt_libc_free(game, old_data);
        const u32 size = word(game, other + 0x1Cu);
        const u32 alignment = other->alignment;
        self->f14 = 0u;
        self->size = size;
        self->f1C = size;
        self->alignment = alignment;
        if (size != 0u) {
            const Ptr<Object_0880D054_2> data = static_cast<u32>(gt_libc_memalign(game, alignment, size));
            self->f14 = data;
            const Ptr<u8> source = pointer_cast<u8>(other->string_vector.source);
            if (source != 0u) gt_libc_memcpy(game, data, source, word(game, other + 0x1Cu));
        }
    }
    return self;
}

// Calls 0x08A94AC8 with (1, 0xFFFF).
GT_FUNCTION(0x08A94B18u, hByteData_enlist_at_start, Word, (Game &game)) {
    return hByteData_enlist_class(game, 1u, 0xFFFFu);
}

// Destructor: sets the vtable 0x08CBE0E0, frees the buffer at +0x14 and goes on to 0x08A780B0 with the object.
GT_FUNCTION(0x08A95680u, hByteData_destroy, Word, (Game &game, Ptr<hByteData> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_0880D054_2> data = self->buffer;
        self->method_table = pointer_cast<Object_08A93794_answer>(methods_of_hByteData);
        if (data != 0u) gt_libc_free(game, data);
    }
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

// Calls 0x08A957C4 on the global object at 0x08CFF664.
GT_FUNCTION(0x08A95A1Cu, hByteData_fill_class, Word, (Game &game)) {
    return hByteData_register_members(game, g_byte_data_class_handle);
}

} // namespace gt::game

