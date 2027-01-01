// Structured rewrites of functions from 089B994C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08CA5.hpp"
#include "gt/globals/08CB8.hpp"
#include "gt/globals/08CB9.hpp"
#include "gt/globals/08CCA.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/089B.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Installs the vtables 0x08CCA7C8 at self and 0x08CCA978 at self+0x38, calls 0x089B8884(self+0x64), then tail-calls 0x089BBAC8 with self.
GT_FUNCTION(0x089B994Cu, mNodeGroup_destroy, Word, (Game &game, Ptr<mNodeGroup> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mNodeGroup;
        self->secondary_method_table = methods_08CCA978;
        Class_08CCEF10_destroy(game, address_of(self->child_list));
    }
    return mNode_destroy_2(game, pointer_cast<mNode>(self));
}

// // a0 = 1 and a1 = 0xFFFF registers a static object: two setup calls, then six 8-byte table entries copied to
// the frame and each registered with 0x08BFE6E0. Otherwise v0 is the tested argument's 1 or 0xFFFF.
GT_FUNCTION(0x089BA75Cu, mNode_enlist_class, Word, (Game &game, u32 first, u32 second)) {
    GT_FRAME(0x40u);
    if (first != 1u) {
        return 1u;
    }
    if (second != 0xFFFFu) {
        return 0xFFFFu;
    }
    ClassRecord_enlist(game, &g_node_class_record, text_08CA5C28, 0x64u, 0x089BA3F0u, 0x089BE7E4u, 0x089BA414u);
    u32 result = func_0897D534(game, &g_node_class_info, text_08CA5C28, 0x089BCE00u, 0x089BCC98u);
    struct Entry {
        u32 table;
        u32 slot;
        u32 name;
        u32 offset;
    };
    const Entry entries[6] = {
        {method_08C8CA30, data_08CF4D3C, text_08CA5C30, 0x28u}, {method_08C8CA28, data_08CF4D2C, text_08CA5C38, 0x20u},
        {method_08C8CA20, data_08CF4D1C, text_08CA5C44, 0x18u}, {method_08C8CA18, data_08CF4D0C, text_08CA5C50, 0x10u},
        {method_08C8CA10, data_08CF4CFC, text_08CA5C60, 0x08u}, {method_08C8CA08, data_08CF4CEC, text_08CA5C70, 0x00u},
    };
    for (const Entry &entry : entries) {
        const u32 low = word(game, entry.table);
        const u32 high = word(game, entry.table + 4u);
        put(game, frame.at(entry.offset), low);
        put(game, frame.at(entry.offset) + 4u, high);
        result = init_mnode_global_node(game, entry.slot, entry.name, frame.at(entry.offset));
    }
    return result;
}

// // a0 = self, a1 = 0x08CF6FDC: builds the subobject 0x08A7E88C(self, 0x08CF6FDC), installs vtables at +0 and
// +0x38, clears +0x3C..+0x54, initializes +0x58 via 0x08A696E4, clears +0x5C and the low ten bits of the word at
// +0x60 (v0 = that word).
GT_FUNCTION(0x089BB87Cu, mNode_construct_returning_flags, Word, (Game &game, Ptr<mNode> self)) {
    GT_FRAME(0x10u);
    hModule_construct_2(game, pointer_cast<hModule>(self), &g_empty_symbol);
    self->method_table = pointer_cast<Object_0896BA38_0>(methods_of_mNode);
    self->second_method_table = methods_08CB90F4;
    self->second_weak_ref = 0u;
    self->first_weak_ref = 0u;
    self->f44 = 0u;
    self->f48 = 0u;
    self->f4C = 0u;
    self->f50 = 0u;
    self->f54 = 0u;
    get_global_reference(game, address_of(self->alias_name));
    self->f5C = 0u;
    const u32 flags = self->flags & ~((1u << 10) - 1u);
    self->flags = flags;
    return flags;
}

// // a0 = self: installs vtables at +0 and +0x38, calls 0x08A69D68(self+0x58), releases the objects at +0x40 and
// +0x3C (0x08A5B930), calls 0x0897D548(self+0x38), then tail-calls 0x08A7D4E4(self).
GT_FUNCTION(0x089BBB3Cu, mNode_destroy, Word, (Game &game, Ptr<mNode> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = pointer_cast<Object_0896BA38_0>(methods_of_mNode);
        self->second_method_table = methods_08CB90F4;
        Symbol_release(game, address_of(self->alias_name));
        const u32 first = self->first_weak_ref;
        if (first != 0u) gt_core_object_release_weak(game, first);
        const Ptr<Object_089BBB3C_second> second = self->second_weak_ref;
        if (second != 0u) gt_core_object_release_weak(game, second);
        func_0897D548(game, address_of(self->second_method_table));
    }
    return hModule_destroy_2(game, pointer_cast<hModule>(self));
}

// // a0 = self: installs vtables at +0 and +0x38, calls 0x08A69D68(self+0x58), releases +0x40 and +0x3C
// (0x08A5B930), calls 0x0897D548(self+0x38) and 0x08A7D4E4(self), then tail-calls 0x08A5BC54(self, 100, 4).
GT_FUNCTION(0x089BBBB0u, mNode_destroy_and_free, Void, (Game &game, Ptr<mNode> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = pointer_cast<Object_0896BA38_0>(methods_of_mNode);
        self->second_method_table = methods_08CB90F4;
        Symbol_release(game, address_of(self->alias_name));
        const u32 first = self->first_weak_ref;
        if (first != 0u) gt_core_object_release_weak(game, first);
        const Ptr<Object_089BBB3C_second> second = self->second_weak_ref;
        if (second != 0u) gt_core_object_release_weak(game, second);
        func_0897D548(game, address_of(self->second_method_table));
        hModule_destroy_2(game, pointer_cast<hModule>(self));
    }
    free_memory(game, self);
}

// // a0 = self, a1 = value: locks self+0x2B0 (0x08B344E0), calls virtual +0x7C of the object at self+0x264 with
// value when present, unlocks self+0x2B0 (0x08B3457C).
GT_FUNCTION(0x089BEA14u, set_audio_index, Word, (Game &game, Ptr<Object_089BEA14> self, u32 value)) {
    const u32 base = self + 0x2B0u;
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, base);
        const u32 object = self->f264;
        if (object != 0u) call_virtual(game, object, 0x7Cu, {object, value});
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, base));
}

// // a0 = self: calls 0x089E20D0(self), installs vtables at +0 and +0x38, calls 0x08A19CC0(self+0x22C) and
// 0x089C15FC(self+0x264, 0x08CF6ED8), sets +0x2A8 to -1 and byte +0x2AC to 0, calls 0x08B28DCC(self+0x2B0),
// clears byte +0x268 and words +0x2D8/+0x2DC.
GT_FUNCTION(0x089BEC50u, mMovieFace_construct, Void, (Game &game, Ptr<Object_089BE884> self)) {
    GT_FRAME(0x10u);
    mImageFace_construct_2(game, pointer_cast<mImageFace>(self));
    self->method_table = methods_of_mMovieFace;
    self->f38.method_table = pointer_cast<Object_0897D5D0_0>(methods_08CCA7A8);
    Class_08CD0658_construct_2(game, self + 0x22Cu);
    func_089C15FC(game, self + 0x264u, &g_empty_holder);
    put(game, self + 0x2A8u, 0xFFFFFFFFu);
    put8(game, self + 0x2ACu, 0u);
    LightMutex_create(game, self + 0x2B0u);
    put8(game, self + 0x268u, 0u);
    self->movie_data.fAC = 0u;
    self->movie_data.fB0 = 0u;
}

// a0 = self: locks and unlocks self+0x2B0 (0x08B344E0, 0x08B3457C); returns self+0x264 in v0.
GT_FUNCTION(0x089BF170u, get_held_object_slot, Word, (Game &game, Ptr<Object_089BF170> self)) {
    const u32 member = self + 0x2B0u;
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, member);
    gt_libc_page_heap_heap_unlock(game, member);
    return self + 0x264u;
}

// // a0 = self, flag = value (low byte kept): locks self+0x2B0 (0x08B344E0), calls virtual +0x60 of the object at
// self+0x264 with value when present, unlocks self+0x2B0 (0x08B3457C).
GT_FUNCTION(0x089BF39Cu, set_paused, Void, (Game &game, Ptr<Object_089BF39C> self, u32 flag)) {
    const u32 value = flag & 0xFFu;
    const u32 base = self + 0x2B0u;
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, base);
        const u32 object = self->f264;
        if (object != 0u) call_virtual(game, object, 0x60u, {object, value});
    }
    gt_libc_page_heap_heap_unlock(game, base);
}

// // a0 = self, f12 = scale: locks self+0x2B0 (0x08B344E0), stores scale at self+0x244, calls virtual +0x6C of
// the object at self+0x264 with f12 = scale when present, unlocks self+0x2B0 (0x08B3457C).
GT_FUNCTION(0x089BF568u, set_audio_level, Void, (Game &game, Ptr<Object_089BF568> self, float scale)) {
    const u32 base = self + 0x2B0u;
    {
        GT_FRAME(0x20u);
        gt_libc_page_heap_heap_lock(game, base);
        self->audio_level = scale;
        const u32 held = self->f264;
        if (held != 0u) call_virtual(game, held, 0x6Cu, {held}, {scale});
    }
    gt_libc_page_heap_heap_unlock(game, base);
}

// // a0 = self, f12 = value: locks self+0x2B0 (0x08B344E0), calls virtual +0x70 of the object at self+0x264 with
// f12 = value when present, unlocks self+0x2B0 (0x08B3457C).
GT_FUNCTION(0x089BF5D0u, set_audio_fade_out, Void, (Game &game, Ptr<Object_089BF5D0> self, float value)) {
    const u32 base = self + 0x2B0u;
    {
        GT_FRAME(0x20u);
        gt_libc_page_heap_heap_lock(game, base);
        const u32 object = self->f264;
        if (object != 0u) call_virtual(game, object, 0x70u, {object}, {value});
    }
    gt_libc_page_heap_heap_unlock(game, base);
}

// // a0 = self: calls 0x089E0288(self), locks self+0x2B0 (0x08B344E0); when self+0x264 is zero, moves the record
// at self+0x22C to the stack (0x089C5680), updates self+0x264 via 0x08A5BAD8 when it is not the temporary,
// releases the temporary (0x08A5B9EC); then unlocks self+0x2B0 (0x08B3457C).
GT_FUNCTION(0x089BFB70u, mMovieFace_set_owner_and_fill_holder, Word, (Game &game, Ptr<Object_089BE884> self, u32 a1)) {
    const Ptr<Object_08ACD7F4_1> base = self + 0x2B0u;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    mImageFace_set_owner_value_and_mark_dirty(game, pointer_cast<mImageFace>(self), a1);
    gt_libc_page_heap_heap_lock(game, base);
    if (word(game, self + 0x264u) == 0u) {
        build_and_report_held_value(game, address_of(local_0), self + 0x22Cu);
        const Ptr<u32> slot = self + 0x264u;
        if (slot != address_of(local_0)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(slot), local_0);
        gt_core_holder_destroy(game, &local_0);
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, base));
}

} // namespace gt::game
