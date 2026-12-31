// Structured rewrites of functions from 08B11988 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C93.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/globals/08CD9.hpp"
#include "gt/globals/08D47.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/08B2.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Resets the object at `self`: 0x08CD7CA8 vtable, then the sub-objects at +0x64, +0x58, +0x4C, +0x40 and (tail call) +0x14.
GT_FUNCTION(0x08B11988u, Class_08CD7CA8_destroy, Void, (Game &game, Ptr<Object_08B11830> self)) {
    constexpr u32 kVtable = methods_08CD7CA8;
    constexpr u32 kMemberVtable = methods_08CD7C98;
    {
        GT_FRAME(0x10u);
        self->method_table = kVtable;
        remove_from_global_list(game, pointer_cast<Object_08B10F7C>(self));
        func_08B28BE0(game);
        for (const u32 offset : {0x58u, 0x4Cu, 0x40u}) {
            put(game, self + offset, kMemberVtable);
            func_08B1FD74(game, self + offset);
        }
    }
    func_08B28BE0(game);
}

// With phase (a0) 1 and priority (a1) 0xFFFF tail-calls 0x08B28DCC on 0x08D47840; with phase 0 and the same priority
// tail-calls 0x08B28DC4 on it. Otherwise returns 0xFFFF.
GT_FUNCTION(0x08B154D4u, init_or_delete_mutex, Word, (Game &game, u32 phase, u32 priority)) {
    if (phase == 1u) {
        if (priority == 0xFFFFu) return LightMutex_create(game, &g_aligned_read_mutex);
        return 0xFFFFu;
    }
    if (phase == 0u && priority == 0xFFFFu) return LightMutex_delete_mutex(game, &g_aligned_read_mutex);
    return 0xFFFFu;
}

// Walks the chain of nodes from the first word of a0 (next link at +0x30), storing the running sum of each node's word at
// +0x14 into a0+4. A zero sum clears a0+8; else a0+8 takes the last node and a0+0xC..+0x18 the two words of its +0xC block.
GT_FUNCTION(0x08B18D64u, total_sizes_and_set_cursor, Word, (Game &game, Ptr<Object_08B18D64> self)) {
    Ptr<Object_08B1913C_1> node = self->head;
    self->count = 0u;
    u32 total = 0u;
    Ptr<Object_08B18D64_block> block = 0u;
    for (;;) {
        block = address_of(node->block);
        total = total + block->third_size;
        self->count = total;
        const Ptr<Object_08B1913C_1> next = node->next;
        if (next == 0u) break;
        node = next;
    }
    if (total == 0u) {
        self->f8 = 0u;
        return 0u;
    } else {
        self->f8 = node;
        const u32 first = block->first_size;
        self->f10 = 0u;
        self->fC = first;
        const u32 second = block->second_size;
        self->f14 = 0u;
        self->f18 = second;
        return first;
    }
}

// Constructor: calls 0x08B22C04(self, arg), sets vtable 0x08CD94F8 at +0, 0x08C9376C at +8 and stores arg at +0xC.
GT_FUNCTION(0x08B20D10u, Class_08CD94F8_construct, Word, (Game &game, Ptr<Object_08B20D10> self, u32 arg)) {
    GT_FRAME(0x10u);
    Class_08CD95C0_construct(game, pointer_cast<Object_08B22C04>(self));
    self->f8 = data_08C9376C;
    self->method_table = methods_08CD94F8;
    self->fC = arg;
    return data_08C9376C;
}

// Constructor: calls 0x08B22C04(self, arg), sets vtable 0x08CD94F8 at +0, 0x08C9376C at +8 and stores arg at +0xC.
GT_FUNCTION(0x08B213ACu, Class_08CD94F8_construct_2, Word, (Game &game, Ptr<Object_08B20D10> self, u32 arg)) {
    GT_FRAME(0x10u);
    Class_08CD95C0_construct(game, pointer_cast<Object_08B22C04>(self));
    self->f8 = data_08C9376C;
    self->method_table = methods_08CD94F8;
    self->fC = arg;
    return data_08C9376C;
}

// strcmp(word(self), name (a1)); returns word(self + 4) on a match, else 0.
GT_FUNCTION(0x08B218F0u, get_value_if_name_matches_2, Word, (Game &game, Ptr<Object_08B218F0> self, Ptr<u8> name)) {
    GT_FRAME(0x10u);
    const u32 compared = gt_libc_strcmp(game, self->name, name);
    return compared == 0u ? u32(self->f4) : 0u;
}

} // namespace gt::game
