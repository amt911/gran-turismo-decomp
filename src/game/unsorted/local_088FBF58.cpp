// Functions that share the helpers of this file.
#include "gt/functions/088F.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 atomic_add(Runtime &rt, u32 address, u32 delta) {
    const u32 old = word(rt, address);
    put(rt, address, old + delta);
    return old;
}

} // namespace

// Takes the next pool slot's shared pointer into the ring of the member at +0x10, then continues.
GT_FUNCTION(0x088FBF58u, func_088FBF58, Void, (Game &game, u32 self, u32 argument_value, u32 extra)) {
    {
        Frame frame(game, 0x30u);
        const u32 pool = self + 0x10u;
        const u32 index = func_08B1BE48(game, word(game, argument_value + 0x10u));
        const u32 source = word(game, pool + 0x18u);
        const u32 slot = pool + (index << 3);
        const u32 value = word(game, source);
        const u32 held = word(game, slot + 4u);
        put(game, slot, value);
        const u32 incoming = word(game, source + 4u);
        if (incoming != held) {
            const u32 target = slot + 4u;
            if (incoming != 0u) atomic_add(game, incoming + 4u, 1u);
            const u32 old = word(game, target);
            if (old != 0u && atomic_add(game, old + 4u, 0xFFFFFFFFu) == 1u) {
                call_pointer(game, word(game, word(game, old) + 8u), {old});
                if (atomic_add(game, old + 8u, 0xFFFFFFFFu) == 1u) call_pointer(game, word(game, word(game, old) + 0xCu), {old});
            }
            put(game, target, incoming);
        }
        put(game, pool + 0x18u, slot);
    }
    func_088FBC98(game, self, argument_value, extra);
}

// Destructor (through the this-adjusting entry at -0xC): releases three shared pointers and frees the object.
GT_FUNCTION(0x08BC1048u, func_08BC1048, Void, (Game &game, u32 a0)) {
    const u32 self = a0 - 0xCu;
    {
        Frame frame(game, 0x20u);
        const u32 begin = self + 0x10u;
        u32 cursor = self + 0x28u;
        put(game, self, 0x08CC4280u);
        put(game, self + 8u, 0x08CC42D0u);
        put(game, self + 0xCu, 0x08CC42E4u);
        if (begin != 0u) {
            while (cursor != begin) {
                cursor -= 8u;
                const u32 block = word(game, cursor + 4u);
                if (block == 0u) continue;
                if (atomic_add(game, block + 4u, 0xFFFFFFFFu) != 1u) continue;
                call_pointer(game, word(game, word(game, block) + 8u), {block});
                if (atomic_add(game, block + 8u, 0xFFFFFFFFu) != 1u) continue;
                call_pointer(game, word(game, word(game, block) + 0xCu), {block});
            }
        }
        put(game, self + 0xCu, 0x08CBF560u);
        put(game, self + 8u, 0x08CBF548u);
        put(game, self, 0x08CBF518u);
    }
    func_08B64654(game, self);
}

// Destructor (through the this-adjusting entry at -0xC): releases three shared pointers, restores the base vtables.
GT_FUNCTION(0x08BC23E8u, func_08BC23E8, Word, (Game &game, u32 a0)) {
    const u32 self = a0 - 0xCu;
    Frame frame(game, 0x20u);
    const u32 begin = self + 0x10u;
    u32 cursor = self + 0x28u;
    put(game, self, 0x08CC4280u);
    put(game, self + 8u, 0x08CC42D0u);
    put(game, self + 0xCu, 0x08CC42E4u);
    if (begin != 0u) {
        while (cursor != begin) {
            cursor -= 8u;
            const u32 block = word(game, cursor + 4u);
            if (block == 0u) continue;
            if (atomic_add(game, block + 4u, 0xFFFFFFFFu) != 1u) continue;
            call_pointer(game, word(game, word(game, block) + 8u), {block});
            if (atomic_add(game, block + 8u, 0xFFFFFFFFu) != 1u) continue;
            call_pointer(game, word(game, word(game, block) + 0xCu), {block});
        }
    }
    put(game, self, 0x08CBF518u);
    put(game, self + 0xCu, 0x08CBF560u);
    put(game, self + 8u, 0x08CBF548u);
    return 0x08CBF548u;
}

// Destroys an object: releases its twelve-slot pointer array, deletes both child lists and frees it.
GT_FUNCTION(0x08C3F200u, func_08C3F200, Void, (Game &game, u32, u32 self)) {
    {
        Frame frame(game, 0x20u);
        if (self == 0u) return;
        const u32 begin = self + 0x18u;
        u32 cursor = self + 0x298u;
        if (begin != 0u) {
            while (cursor != begin) {
                cursor -= 0x14u;
                const u32 block = word(game, cursor + 4u);
                if (block == 0u) continue;
                if (atomic_add(game, block + 4u, 0xFFFFFFFFu) != 1u) continue;
                call_pointer(game, word(game, word(game, block) + 8u), {block});
                if (atomic_add(game, block + 8u, 0xFFFFFFFFu) != 1u) continue;
                call_pointer(game, word(game, word(game, block) + 0xCu), {block});
            }
        }
        u32 root = word(game, self + 4u);
        const u32 spare = word(game, self + 8u);
        put(game, self + 0x14u, 0u);
        put(game, self + 0x10u, spare);
        put(game, self + 0xCu, root);
        if (root != 0u) {
            u32 node = word(game, root + 0x80u);
            if (node != 0u) {
                do {
                    const u32 next = word(game, node + 0x80u);
                    gt_libc_free(game, node);
                    node = next;
                } while (node != 0u);
                root = word(game, self + 4u);
            }
            if (root != 0u) {
                node = root;
                do {
                    const u32 next = word(game, node + 0x84u);
                    gt_libc_free(game, node);
                    node = next;
                } while (node != 0u);
            }
        }
    }
    func_08B64654(game, self);
}

} // namespace gt::game
