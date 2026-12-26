// Functions from 08BC0000 on, in address order.
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08BC04A8u, func_08BC04A8, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        const u32 shared = word(game, self + 8u);
        put(game, self, 0x08CC51D0u);
        if (shared != 0u) {
                              const u32 uses = word(game, shared + 4u);
                              put(game, shared + 4u, uses - 1u);
                              if (uses == 1u) {
                                  call_pointer(game, word(game, word(game, shared) + 8u), {shared});
                                  const u32 weak = word(game, shared + 8u);
                                  put(game, shared + 8u, weak - 1u);
                                  if (weak == 1u) call_pointer(game, word(game, word(game, shared) + 0xCu), {shared});
                              }
                          }
        put(game, self, 0x08CC2548u);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BC05FCu, func_08BC05FC, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        const u32 shared = word(game, self + 8u);
        put(game, self, 0x08CC4388u);
        if (shared != 0u) {
                              const u32 uses = word(game, shared + 4u);
                              put(game, shared + 4u, uses - 1u);
                              if (uses == 1u) {
                                  call_pointer(game, word(game, word(game, shared) + 8u), {shared});
                                  const u32 weak = word(game, shared + 8u);
                                  put(game, shared + 8u, weak - 1u);
                                  if (weak == 1u) call_pointer(game, word(game, word(game, shared) + 0xCu), {shared});
                              }
                          }
        put(game, self, 0x08CC2548u);
    }
    func_08B64654(game, self);
}

// func_XXXXXXXX (shared acquire): see shared_acquire.
GT_FUNCTION(0x08BC0DA8u, func_08BC0DA8, Void, (Game &game, u32 dest, u32 source)) {
    const u32 block = word(game, source + 0x24u);
    put(game, dest + 4u, block);
    if (block != 0u) {
        const u32 count = word(game, block + 4u);
        if (count != 0u) put(game, block + 4u, count + 1u);
    }
    const u32 value = word(game, source + 0x20u);
    put(game, dest, value);
}

// 0x08BC1AFC (a0 = registry (word +0 = implementation, 0: v0 = 0), a1 = pointer to a name string, a2 = pointer to a member-function pair
// (function word, adjustment), a3 = object): under the lock (0x08B34888(impl + 0x6C) .. 0x08BBCFA0(registry)) the list at impl + 0x98
// is searched for an entry named like the string (equal lengths, 0x08B36170 on the common part). Found with a flag byte at +0x14:
// the handler (a 0x14-byte node with the vtable 0x08CC52D0, object, function, adjustment, made by 0x08B62344) is appended to the
// entry's list at +0x18 (head, tail, count); found without the flag: the member function is called at once on object + (adjustment >> 1)
// (a virtual one, adjustment bit 0, through the vtable). v0 = 1 when found, else 0.
GT_FUNCTION(0x08BC1AFCu, func_08BC1AFC, Void, (Game &game, u32 registry, u32 name, u32 member, u32 object)) {
    u32 kept_v1 = 0u;
    Frame frame(game, 0x50u);
    put(game, frame.at(0x10u), word(game, member)); // the function word lives on the stack and is reloaded after the calls
    const u32 adjustment = word(game, member + 4u);
    const u32 implementation = word(game, registry);
    if (implementation == 0u) {
        return;
    }
    func_08B34888(game, implementation + 0x6Cu);
    const u32 impl = word(game, registry);
    const u32 sentinel = impl + 0x98u;
    u32 entry = sentinel;
    if (word(game, impl + 0x98u) != sentinel) {
        const u32 key = word(game, name);
        u32 node = word(game, impl + 0x98u);
        for (;;) {
            entry = node;
            const u32 entry_name = word(game, node + 8u);
            const u32 entry_length = word(game, entry_name - 0xCu);
            const u32 key_length = word(game, key - 0xCu);
            const u32 common = key_length < entry_length ? key_length : entry_length;
            put(game, frame.at(0x0u), entry_length);
            put(game, frame.at(0x4u), key_length);
            kept_v1 = key_length < entry_length ? 1u : 0u; // v1 passes through the compare
            const u32 order = gt_libc_memcmp(game, entry_name, key, common);
            if (order == 0u && entry_length == key_length) break;
            node = word(game, entry);
            entry = node;
            if (node == sentinel) break;
        }
    }
    if (entry != sentinel) {
        if (u8_at(game, entry + 0x14u) != 0u) {
            const u32 handler = static_cast<u32>(func_08B62344(game, 0x14u));
            put(game, handler, 0x08CC52D0u);
            put(game, handler + 8u, object);
            put(game, handler + 0x10u, adjustment);
            const u32 function = word(game, frame.at(0x10u));
            put(game, handler + 4u, 0u);
            put(game, handler + 0xCu, function);
            const u32 list = entry + 0x18u;
            const u32 tail = word(game, list + 4u);
            put(game, list + 4u, handler);
            if (tail != 0u) put(game, tail + 4u, handler);
            else put(game, entry + 0x18u, handler);
            put(game, handler + 4u, 0u);
            put(game, list + 8u, word(game, list + 8u) + 1u);
            kept_v1 = handler;
        } else {
            const u32 target_object = object + (static_cast<u32>(static_cast<s32>(adjustment) >> 1));
            u32 target;
            if ((adjustment & 1u) == 0u) {
                kept_v1 = static_cast<u32>(static_cast<s32>(adjustment) >> 1);
                target = word(game, frame.at(0x10u));
            } else {
                const u32 table = word(game, target_object);
                kept_v1 = word(game, frame.at(0x10u));
                target = word(game, table + kept_v1);
            }
            call_address(game, target, {target_object});
        }
    }
    func_08BBCFA0(game, registry);
}

// ---------------------------------------------------------------------------------------------------------------
// 0x08BC1FE8 (a0 = the object): s0 = object->+0x10, lock = s0 + 0x6C, table = s0 + 8. Lock (0x08B34888), refill
// the table with object->+0xC (0x08B2CE7C), and when 0x08B2D1A8(table) equals s0->+0x68 run 0x08B34CA0(lock);
// unlock (0x08B34B24). Then a tail jump to 0x08BBEA18(object->+0x10 + 0x98, s0).
// Branches: the equality (0x08B34CA0 is not run when they differ).
GT_FUNCTION(0x08BC1FE8u, func_08BC1FE8, Void, (Game &game, u32 self)) {
    u32 owner;
    {
        Frame frame(game, 0x20u);
        owner = word(game, self + 0x10u);
        const u32 source = word(game, self + 0xCu);  // s2: loaded before the lock call
        const u32 lock = owner + 0x6Cu;
        func_08B34888(game, lock);
        func_08B2CE7C(game, owner + 8u, source);
        const u32 table_answer = func_08B2D1A8(game, owner + 8u);
        if (table_answer == word(game, owner + 0x68u)) {  // the asm loads owner->+0x68 after the call returns
            func_08B34CA0(game, lock);
        }
        func_08B34B24(game, lock);
    }
    func_08BBEA18(game, word(game, self + 0x10u) + 0x98u);
}

GT_FUNCTION(0x08BC21B4u, func_08BC21B4, Word, (Game &game, u32 out, u32, u32 a2)) {
    Frame frame(game, 0x10u);
    const u32 found = func_08BBE2D0(game, a2);
    put(game, out, 0u);
    put(game, out + 4u, 0u);
    put8(game, out + 8u, 0u);
    if (found != 0u) func_08BBD0E4(game, out, found, 0u);
    return out;
}

// Destructor thunk entry (this - 0xC): drops the shared count, then restores the base vtables.
GT_FUNCTION(0x08BC2214u, func_08BC2214, Word, (Game &game, u32 a0)) {
    const u32 self = a0 - 0xCu;
    Frame frame(game, 0x10u);
    const u32 shared = word(game, self + 0x14u);
    put(game, self, 0x08CC4200u);
    put(game, self + 8u, 0x08CC4250u);
    put(game, self + 0xCu, 0x08CC4264u);
    if (shared != 0u) {
        const u32 uses = word(game, shared + 4u);
        put(game, shared + 4u, uses - 1u);
        if (uses == 1u) {
            const u32 table = word(game, shared);
            call_pointer(game, word(game, table + 8u), {shared});
            const u32 weaks = word(game, shared + 8u);
            put(game, shared + 8u, weaks - 1u);
            if (weaks == 1u) {
                const u32 again = word(game, shared);
                call_pointer(game, word(game, again + 0xCu), {shared});
            }
        }
    }
    put(game, self, 0x08CBF518u);
    put(game, self + 0xCu, 0x08CBF560u);
    put(game, self + 8u, 0x08CBF548u);
    return 0x08CBF548u;
}

// Deleting form of the destructor thunk (this - 0xC): as above, then frees the object.
GT_FUNCTION(0x08BC22FCu, func_08BC22FC, Void, (Game &game, u32 a0)) {
    const u32 self = a0 - 0xCu;
    {
        Frame frame(game, 0x10u);
        const u32 shared = word(game, self + 0x14u);
        put(game, self, 0x08CC4200u);
        put(game, self + 8u, 0x08CC4250u);
        put(game, self + 0xCu, 0x08CC4264u);
        if (shared != 0u) {
            const u32 uses = word(game, shared + 4u);
            put(game, shared + 4u, uses - 1u);
            if (uses == 1u) {
                const u32 table = word(game, shared);
                call_pointer(game, word(game, table + 8u), {shared});
                const u32 weaks = word(game, shared + 8u);
                put(game, shared + 8u, weaks - 1u);
                if (weaks == 1u) {
                    const u32 again = word(game, shared);
                    call_pointer(game, word(game, again + 0xCu), {shared});
                }
            }
        }
        put(game, self + 0xCu, 0x08CBF560u);
        put(game, self + 8u, 0x08CBF548u);
        put(game, self, 0x08CBF518u);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BC250Cu, func_08BC250C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC00C0u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BC251Cu, func_08BC251C, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC00C0u);
    return 0x08CC00C0u;
}

GT_FUNCTION(0x08BC252Cu, func_08BC252C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC00C0u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BC253Cu, func_08BC253C, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC00C0u);
    return 0x08CC00C0u;
}

GT_FUNCTION(0x08BC254Cu, func_08BC254C, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC00C0u);
    return 0x08CC00C0u;
}

GT_FUNCTION(0x08BC255Cu, func_08BC255C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC00C0u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BC256Cu, func_08BC256C, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC00C0u);
    return 0x08CC00C0u;
}

GT_FUNCTION(0x08BC257Cu, func_08BC257C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC00C0u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BC258Cu, func_08BC258C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC00C0u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BC259Cu, func_08BC259C, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC00C0u);
    return 0x08CC00C0u;
}

GT_FUNCTION(0x08BC25ACu, func_08BC25AC, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC00C0u);
    return 0x08CC00C0u;
}

GT_FUNCTION(0x08BC25BCu, func_08BC25BC, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC00C0u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BC25CCu, func_08BC25CC, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC00C0u);
    return 0x08CC00C0u;
}

GT_FUNCTION(0x08BC25DCu, func_08BC25DC, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC00C0u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BC25ECu, func_08BC25EC, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC00C0u);
    return 0x08CC00C0u;
}

GT_FUNCTION(0x08BC25FCu, func_08BC25FC, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC00C0u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BC260Cu, func_08BC260C, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC00C0u);
    return 0x08CC00C0u;
}

GT_FUNCTION(0x08BC261Cu, func_08BC261C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC00C0u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BC262Cu, func_08BC262C, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC00C0u);
    return 0x08CC00C0u;
}

GT_FUNCTION(0x08BC263Cu, func_08BC263C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC00C0u);
    func_08B64654(game, self);
}

// func_08BC264C(object = a0, a1, a2): object[0] = 0x08CC44E8 (a vtable), object[8] = a1, object[0xC] = a2, object[4] = 0; then the tail jump func_08B18DC4(func_08BBD034(), object, a2). v0 is func_08BBD034's answer (the vtable address when it sets none).
GT_FUNCTION(0x08BC264Cu, func_08BC264C, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    const Frame original_frame(game, 0x10u);
    put(game, object + 8u, a1);
    put(game, object, 0x08CC44E8u);
    put(game, object + 0xCu, a2);
    put(game, object + 4u, 0u);  // the delay slot of the jal
    const u32 answer = static_cast<u32>(func_08BBD034(game));
    func_08B18DC4(game, answer, object);
}

GT_FUNCTION(0x08BC2690u, func_08BC2690, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC00C0u);
    return 0x08CC00C0u;
}

GT_FUNCTION(0x08BC26A0u, func_08BC26A0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC00C0u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BC2F74u, func_08BC2F74, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC00C0u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BC2F84u, func_08BC2F84, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC00C0u);
    return 0x08CC00C0u;
}

GT_FUNCTION(0x08BC2F94u, func_08BC2F94, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC00C0u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BC2FA4u, func_08BC2FA4, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC00C0u);
    return 0x08CC00C0u;
}

GT_FUNCTION(0x08BC2FB4u, func_08BC2FB4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC00C0u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BC2FC4u, func_08BC2FC4, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC00C0u);
    return 0x08CC00C0u;
}

GT_FUNCTION(0x08BC2FD4u, func_08BC2FD4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC00C0u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BC2FE4u, func_08BC2FE4, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC00C0u);
    return 0x08CC00C0u;
}

GT_FUNCTION(0x08BC2FF4u, func_08BC2FF4, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC00C0u);
    return 0x08CC00C0u;
}

GT_FUNCTION(0x08BC3004u, func_08BC3004, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC00C0u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BC3014u, func_08BC3014, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC00C0u);
    return 0x08CC00C0u;
}

GT_FUNCTION(0x08BC3024u, func_08BC3024, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC00C0u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BC3034u, func_08BC3034, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC00C0u);
    return 0x08CC00C0u;
}

GT_FUNCTION(0x08BC3044u, func_08BC3044, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC00C0u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BC3054u, func_08BC3054, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC00C0u);
    return 0x08CC00C0u;
}

GT_FUNCTION(0x08BC3064u, func_08BC3064, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC00C0u);
    func_08B64654(game, self);
}

// func_08BC30C4 with other constants:
GT_FUNCTION(0x08BC3074u, func_08BC3074, Word, (Game &game, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 block = static_cast<u32>(func_08B62344(game, 8u));
    put(game, block, 0x08CC4F08u);
    func_08B9432C(game, block + 4u, source + 4u);
    return block;
}

// Makes an 8-byte block (0x08B62344), sets its first word to 0x08CC4F50 and initialises its part at +4 with 0x08C7464C,
// with a1 = the caller's a0 + 4. Returns the block.
GT_FUNCTION(0x08BC30C4u, func_08BC30C4, Word, (Game &game, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 block = static_cast<u32>(func_08B62344(game, 8u));
    put(game, block, 0x08CC4F50u);
    func_08C7464C(game, block + 4u, source + 4u);
    return block;
}

GT_FUNCTION(0x08BC33B0u, func_08BC33B0, Word, (Game &game, u32 a0)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    {
        const u32 self = a0;
        const u32 object = static_cast<u32>(func_08B62344(game, 8u)); result = object;
        put(game, object, 0x08CC4F98u);
        if (true) put8(game, object + 4u, u8_at(game, self + 4u));
        else put(game, object + 4u, word(game, self + 4u));
    }
    return result;
}

GT_FUNCTION(0x08BC33ECu, func_08BC33EC, Word, (Game &game, u32 a0)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    {
        const u32 self = a0;
        const u32 object = static_cast<u32>(func_08B62344(game, 8u)); result = object;
        put(game, object, 0x08CC5100u);
        if (false) put8(game, object + 4u, u8_at(game, self + 4u));
        else put(game, object + 4u, word(game, self + 4u));
    }
    return result;
}

GT_FUNCTION(0x08BC3518u, func_08BC3518, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBFF70u);
    return 0x08CBFF70u;
}

GT_FUNCTION(0x08BC3528u, func_08BC3528, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBFF70u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BC3538u, func_08BC3538, Word, (Game &game, u32, u32 slot, u32 source)) {
    // Allocates a holder object, fills it from the source and puts it in the slot; the previous one is released.
    Frame frame(game, 0x10);
    const u32 object = static_cast<u32>(func_08B62344(game, 0x10));
    put(game, object, 0x08CC5190u);
    const u32 first = word(game, source);
    const u32 second = word(game, source + 0x4);
    put(game, object + 0x8, first);
    put(game, object + 0xC, second);
    const u32 previous = word(game, slot);
    put(game, slot, object);
    if (previous != 0) {
        const u32 table = word(game, previous);
        low_word_before(game, table);
        frame.close();
        return call_address(game, word(game, table + 0x4), {previous}).v0;
    }
    return object;
}

GT_FUNCTION(0x08BC35B4u, func_08BC35B4, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBFF70u);
    return 0x08CBFF70u;
}

GT_FUNCTION(0x08BC35C4u, func_08BC35C4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBFF70u);
    func_08B64654(game, self);
}

// func_08BC3538 with other constants:
GT_FUNCTION(0x08BC35D4u, func_08BC35D4, Word, (Game &game, u32, u32 slot, u32 source)) {
    // Allocates a holder object, fills it from the source and puts it in the slot; the previous one is released.
    Frame frame(game, 0x10);
    const u32 object = static_cast<u32>(func_08B62344(game, 0x10));
    put(game, object, 0x08CC5148u);
    const u32 first = word(game, source);
    const u32 second = word(game, source + 0x4);
    put(game, object + 0x8, first);
    put(game, object + 0xC, second);
    const u32 previous = word(game, slot);
    put(game, slot, object);
    if (previous != 0) {
        const u32 table = word(game, previous);
        low_word_before(game, table);
        frame.close();
        return call_address(game, word(game, table + 0x4), {previous}).v0;
    }
    return object;
}

GT_FUNCTION(0x08BC3650u, func_08BC3650, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBFF70u);
    return 0x08CBFF70u;
}

GT_FUNCTION(0x08BC3660u, func_08BC3660, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBFF70u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BC3670u, func_08BC3670, Word, (Game &game, u32, u32 slot, u32 source)) {
    u32 previous;
    u32 table;
    u32 destructor;
    {
        Frame frame(game, 0x10u);
        const u32 object = static_cast<u32>(func_08B62344(game, 0x8u));
        put(game, object, 0x08CC5100u);
        put(game, object + 0x4u, word(game, source));
        previous = word(game, slot);
        put(game, slot, object);
        if (previous == 0u) return object;
        table = word(game, previous);
        destructor = word(game, table + 0x4u);
    }
    low_word_before(game, table);
    return call_address(game, destructor, {previous}).v0;
}

GT_FUNCTION(0x08BC36E4u, func_08BC36E4, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBFF70u);
    return 0x08CBFF70u;
}

GT_FUNCTION(0x08BC36F4u, func_08BC36F4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBFF70u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BC3704u, func_08BC3704, Word, (Game &game, u32, u32 slot, u32 source)) {
    // Allocates a holder object, fills it from the source and puts it in the slot; the previous one is released.
    Frame frame(game, 0x10);
    const u32 object = static_cast<u32>(func_08B62344(game, 8));
    put(game, object, 0x08CC50B8u);
    put16(game, object + 0x4, u16_at(game, source));
    const u32 previous = word(game, slot);
    put(game, slot, object);
    if (previous != 0) {
        const u32 table = word(game, previous);
        low_word_before(game, table);
        frame.close();
        return call_address(game, word(game, table + 0x4), {previous}).v0;
    }
    return object;
}

GT_FUNCTION(0x08BC3778u, func_08BC3778, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBFF70u);
    return 0x08CBFF70u;
}

GT_FUNCTION(0x08BC3788u, func_08BC3788, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBFF70u);
    func_08B64654(game, self);
}

// func_08BC3704 with other constants:
GT_FUNCTION(0x08BC3798u, func_08BC3798, Word, (Game &game, u32, u32 slot, u32 source)) {
    // Allocates a holder object, fills it from the source and puts it in the slot; the previous one is released.
    Frame frame(game, 0x10);
    const u32 object = static_cast<u32>(func_08B62344(game, 8));
    put(game, object, 0x08CC5070u);
    put16(game, object + 0x4, u16_at(game, source));
    const u32 previous = word(game, slot);
    put(game, slot, object);
    if (previous != 0) {
        const u32 table = word(game, previous);
        low_word_before(game, table);
        frame.close();
        return call_address(game, word(game, table + 0x4), {previous}).v0;
    }
    return object;
}

GT_FUNCTION(0x08BC380Cu, func_08BC380C, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBFF70u);
    return 0x08CBFF70u;
}

GT_FUNCTION(0x08BC381Cu, func_08BC381C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBFF70u);
    func_08B64654(game, self);
}

// func_08B9EF54 with other constants:
GT_FUNCTION(0x08BC382Cu, func_08BC382C, Word, (Game &game, u32, u32 slot, u32 source)) {
    u32 previous;
    u32 table;
    u32 destructor;
    {
        Frame frame(game, 0x10u);
        const u32 object = static_cast<u32>(func_08B62344(game, 0x8u));
        put(game, object, 0x08CC5028u);
        put8(game, object + 0x4u, u8_at(game, source));
        previous = word(game, slot);
        put(game, slot, object);
        if (previous == 0u) return object;
        table = word(game, previous);
        destructor = word(game, table + 0x4u);
    }
    low_word_before(game, table);
    return call_address(game, destructor, {previous}).v0;
}

GT_FUNCTION(0x08BC38A0u, func_08BC38A0, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBFF70u);
    return 0x08CBFF70u;
}

GT_FUNCTION(0x08BC38B0u, func_08BC38B0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBFF70u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BC38C0u, func_08BC38C0, Word, (Game &game, u32, u32 slot, u32 source)) {
    u32 previous;
    u32 table;
    u32 destructor;
    {
        Frame frame(game, 0x10u);
        const u32 object = static_cast<u32>(func_08B62344(game, 0x8u));
        put(game, object, 0x08CC4FE0u);
        put8(game, object + 0x4u, u8_at(game, source));
        previous = word(game, slot);
        put(game, slot, object);
        if (previous == 0u) return object;
        table = word(game, previous);
        destructor = word(game, table + 0x4u);
    }
    low_word_before(game, table);
    return call_address(game, destructor, {previous}).v0;
}

GT_FUNCTION(0x08BC3934u, func_08BC3934, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBFF70u);
    return 0x08CBFF70u;
}

GT_FUNCTION(0x08BC3944u, func_08BC3944, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBFF70u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BC3954u, func_08BC3954, Word, (Game &game, u32, u32 slot, u32 source)) {
    u32 previous;
    u32 table;
    u32 destructor;
    {
        Frame frame(game, 0x10u);
        const u32 object = static_cast<u32>(func_08B62344(game, 0x8u));
        put(game, object, 0x08CC4F98u);
        put8(game, object + 0x4u, u8_at(game, source));
        previous = word(game, slot);
        put(game, slot, object);
        if (previous == 0u) return object;
        table = word(game, previous);
        destructor = word(game, table + 0x4u);
    }
    low_word_before(game, table);
    return call_address(game, destructor, {previous}).v0;
}

// func_08BC3C40(unused, holder, value): func_08B62344(8) allocates the node, vtable 0x08CC4F08 at +0, its +4 is placed
// from `value` by func_08B9432C, the node is pushed at *holder and the previous head is released through its second
// virtual slot (a tail jump). v0 = the previous head.
GT_FUNCTION(0x08BC3C40u, func_08BC3C40, Word, (Game &game, u32, u32 holder, u32 value)) {
    Frame frame(game, 0x10u);
    const u32 node = static_cast<u32>(func_08B62344(game, 8u));
    put(game, node, 0x08CC4F08u);
    func_08B9432C(game, node + 4u, value);
    const u32 previous = word(game, holder);
    put(game, holder, node);
    low_word_before(game, previous);
    if (previous != 0u) { frame.close(); return call_address(game, word(game, word(game, previous) + 4u), {previous, value}).v0; }
    return previous;
}

GT_FUNCTION(0x08BC3CC8u, func_08BC3CC8, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBFF70u);
    return 0x08CBFF70u;
}

GT_FUNCTION(0x08BC3CD8u, func_08BC3CD8, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBFF70u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BC3D74u, func_08BC3D74, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBFF70u);
    return 0x08CBFF70u;
}

GT_FUNCTION(0x08BC3D84u, func_08BC3D84, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBFF70u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BC3E28u, func_08BC3E28, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBFF70u);
    return 0x08CBFF70u;
}

GT_FUNCTION(0x08BC3E38u, func_08BC3E38, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBFF70u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BC3E48u, func_08BC3E48, Void, (Game &game, u32, u32 slot, u32 from)) {
    // Boxes a copy of the structure in a2 and swaps the box into the slot at a1, deleting the old one.
    u32 old = 0u;
    u32 last = 0u;
    {
        Frame frame(game, 0x10u);
        const u32 box = static_cast<u32>(func_08B62344(game, 0x2Cu));
        put(game, box, 0x08CC4590u);
        u32 to = box + 4u;
        const u32 end = from + 0x20u;
        do {
            const u32 w0 = word(game, from);
            const u32 w1 = word(game, from + 4u);
            const u32 w2 = word(game, from + 8u);
            const u32 w3 = word(game, from + 0xCu);
            put(game, to, w0);
            put(game, to + 4u, w1);
            put(game, to + 8u, w2);
            put(game, to + 0xCu, w3);
            from += 0x10u;
            to += 0x10u;
        } while (from != end);
        last = word(game, from + 4u);
        const u32 head = word(game, from);
        put(game, to + 4u, last);
        put(game, to, head);
        old = word(game, slot);
        put(game, slot, box);
    }
    if (old != 0u) {
        const u32 table = word(game, old);
        call_address(game, word(game, table + 4u), {old});
    }
}

GT_FUNCTION(0x08BC3EF8u, func_08BC3EF8, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBFF70u);
    return 0x08CBFF70u;
}

GT_FUNCTION(0x08BC3F08u, func_08BC3F08, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBFF70u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BC3FA4u, func_08BC3FA4, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBFF70u);
    return 0x08CBFF70u;
}

GT_FUNCTION(0x08BC3FB4u, func_08BC3FB4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBFF70u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BC3FC4u, func_08BC3FC4, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBFF88u);
    return 0x08CBFF88u;
}

GT_FUNCTION(0x08BC3FD4u, func_08BC3FD4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBFF88u);
    func_08B64654(game, self);
}

} // namespace gt::game
