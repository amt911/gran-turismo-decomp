// Structured rewrites of functions from 0886A13C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0886A13C {

using namespace gt::game::structured;

namespace {

// Drops one reference of a copy-on-write string (`data` points at the characters, the 12-byte header is before them);
// the shared empty one at 0x08D75298 is never counted. 0x08B60804 adds to the count and returns what it was.
static void release_string_022(Runtime &rt, AllegrexContext &ctx, u32 data, u32 allocator) {
    const u32 header = data - 0xCu;
    if (header == 0x08D75298u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B93554u, {header, allocator});
    }
}

} // namespace

// Gives the holder's object (a0+4) the pair at a1: a value into +0xF0 and a shared-pointer control block into +0xF4,
// retaining the new block and releasing the old one.
void func_0886BB40(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = word(rt, self + 4u);
    give(ctx, object);
    const u32 value = word(rt, source);
    const u32 current = word(rt, object + 0xF4u);
    put(rt, object + 0xF0u, value);
    const u32 incoming = word(rt, source + 4u);
    if (incoming == current) return;
    retain_block(rt, ctx, incoming);
    release_block(rt, ctx, word(rt, object + 0xF4u));
    put(rt, object + 0xF4u, incoming);
}

} // namespace st_0886A13C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0886A13C;

// Drains the ring of 132-byte messages of the object (a0) until 0x08875090(a0 + 8) answers or the ring is empty:
// tag 0 goes to 0x088750AC, tag 1 to 0x088750C8. Returns 0 if one of those handlers answered 0, else 1.
GT_FUNCTION(0x0886A13Cu, func_0886A13C, Void, (Game &game, u32 self, float f0)) {
    Frame frame(game, 0x420u);
    const u32 channel = self + 8u;
    const u32 ring = self + 0xCu;
    const u32 lock = self + 0x4210u;
    u32 result = 1u;
    func_08875088(game, channel, f0);
    while (func_08875090(game, channel) == 0u) {
        gt_libc_page_heap_heap_lock(game, lock);
        const u32 tail = u16_at(game, ring + 0x4202u);
        const u32 head = u16_at(game, ring + 0x4200u);
        s32 tag = -1;
        u32 value = 0u;
        if (head != tail) {
            const u32 entry = ring + tail * 132u;
            func_08B7C830(game, frame.at(0u), entry + 5u, 0x7Eu);
            const u32 next = (u16_at(game, ring + 0x4202u) + 1u) & 0x7Fu;
            value = word(game, entry);
            put16(game, ring + 0x4202u, next);
            tag = s8_at(game, entry + 4u);
        }
        gt_libc_page_heap_heap_unlock(game, lock);
        if (tag < 0) break;
        func_08875108(game, channel, value);
        if (tag == 0) {
            if (func_088750AC(game, channel, frame.at(0u)) == 0u) result = 0u;
        } else if (tag == 1) {
            if (func_088750C8(game, channel, frame.at(0u)) == 0u) result = 0u;
        }
        func_08875108(game, channel, 0u);
    }
}

// Shuts the object (a0) down: clears the flag at +0x20, calls its virtual +8 for indexes 0..2, detaches the pointer at
// +0x1C from the member at +4 and ends in 0x0886B5A4 on that member.
GT_FUNCTION(0x0886AB7Cu, func_0886AB7C, Void, (Game &game, u32 self)) {
    const u32 member = self + 4u;
    {
        Frame frame(game, 0x10u);
        put8(game, self + 0x20u, 0u);
        for (u32 index = 0u; index != 3u; ++index) {
            const u32 table = word(game, self);
            const u32 method = word(game, table + 8u);
            low_word_before(game, table);
            call_address(game, method, {self, index, 0u});
        }
        const u32 child = word(game, self + 0x1Cu);
        if (child != 0u) {
            if (func_0886B2F4(game, child) == self) {
                func_0886B2E8(game, word(game, self + 0x1Cu), 0u);
            }
            func_0886BD00(game, word(game, self + 0x1Cu), member);
        }
    }
    func_0886B5A4(game, member);
}

// Constructor (a0 = object, a1 = name or null, a2 = index): clears the fields and copies the name to +0x44, or formats a
// numbered default name from the counter at 0x08CE2E28.
GT_FUNCTION(0x0886AD04u, func_0886AD04, Void, (Game &game, u32 self, u32 name, u32 index)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CBF710u);
    func_08B93A24(game, self + 4u, self);
    put(game, self + 0x1Cu, index);
    put8(game, self + 0x20u, 0u);
    func_0887C7A0(game, self + 0x64u, self);
    for (u32 i = 0u; i < 3u; ++i) put(game, self + 0x10u + i * 4u, 0u);
    for (u32 i = 0u; i < 8u; ++i) put(game, self + 0x24u + i * 4u, 0u);
    const u32 counter = 0x08CE2E28u;
    if (name != 0u) {
        const s32 first = s8_at(game, name);
        if (first != 0) {
            func_08B7C830(game, self + 0x44u, name, 0x1Fu);
            put8(game, self + 0x63u, 0u);
            return;
        }
    }
    const u32 number = word(game, counter);
    gt_libc_sprintf(game, self + 0x44u, 0x08C9F65Cu, number);
    put(game, counter, word(game, counter) + 1u);
}

// Static constructor / destructor of the four 12-byte objects at 0x08CE2E58 (a0 = 1 builds, 0 destroys; a1 must be
// 0xFFFF, the priority).
GT_FUNCTION(0x0886B6F0u, func_0886B6F0, Word, (Game &game, u32 construct, u32 priority)) {
    u32 result = 0u;
    const u32 begin = 0x08CE2E58u;
    const u32 end = 0x08CE2E88u;
    if (construct == 1u && priority == 0xFFFFu) {
        {
            Frame frame(game, 0x10u);
            for (u32 slot = begin; slot != end; slot += 0xCu) func_08B93A70(game, slot);
        }
        put(game, end, 0u);
        return func_08B28DCC(game, 0x08CE2E30u);
    }
    if (construct != 0u || priority != 0xFFFFu) return 0xFFFFu;
    Frame frame(game, 0x10u);
    func_08B28DC4(game, 0x08CE2E30u);
    u32 slot = end;
    do {
        slot -= 0xCu;
        const u32 table = word(game, slot);
        const u32 destructor = word(game, table);
        low_word_before(game, table);
        result = call_address(game, destructor, {slot}).v0;
    } while (slot != begin);
    return result;
}

// Creates on demand the two children (+0x28 and +0x2C) of the block at a0+4; the first one also gets its layout set up
// from the constants at 0x08C89118. Returns the existing second child, or what the last call left.
GT_FUNCTION(0x0886B7E8u, func_0886B7E8, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    u32 children = word(game, self + 4u);
    if (word(game, children + 0x28u) == 0u) {
        const u32 created = static_cast<u32>(func_08B62344(game, 0x78u));
        func_0886F5FC(game, created, 0x08C9F6B4u, self);
        put(game, children + 0x28u, created);
        const u32 reloaded = word(game, self + 4u);
        const u32 found = func_0886A9A0(game, word(game, reloaded + 0x28u), 2u);
        if (found != 0u) {
            const u32 target = found + 0xCu;
            for (u32 i = 0u; i < 3u; ++i) {
                put(game, frame.at(i * 4u), word(game, 0x08C89130u + i * 4u));
                put(game, frame.at(0xCu + i * 4u), word(game, 0x08C89124u + i * 4u));
            }
            func_08AF4408(game, target, 0x08C89118u, frame.at(0u), frame.at(0xCu));
            func_08AF4458(game, target, 60.0f);
        }
        const u32 current = word(game, self + 4u);
        func_0886ADEC(game, word(game, current + 0x28u), 1u);
        children = word(game, self + 4u);
    }
    const u32 second = word(game, children + 0x2Cu);
    if (second != 0u) {
        return;
    }
    const u32 created = static_cast<u32>(func_08B62344(game, 0x78u));
    func_0886E7A8(game, created, 0x08C9F6B4u, self);
    put(game, children + 0x2Cu, created);
    const u32 current = word(game, self + 4u);
    func_0886ADEC(game, word(game, current + 0x2Cu), 1u);
}

// First item of the list held by a0+4 that passes both filters (a1 for 0x0886AE8C, a2 for 0x0886AEDC; a null filter
// accepts). Returns the item, or 0.
GT_FUNCTION(0x0886B920u, func_0886B920, Word, (Game &game, u32 self, u32 first_filter, u32 second_filter)) {
    Frame frame(game, 0x10u);
    for (u32 node = word(game, word(game, self + 4u) + 4u); node != 0u; node = word(game, node + 8u)) {
        if (first_filter != 0u && func_0886AE8C(game, word(game, node), first_filter) == 0u) continue;
        if (second_filter != 0u && func_0886AEDC(game, word(game, node), second_filter) == 0u) continue;
        return word(game, node);
    }
    return 0u;
}

// Looks up an entry by name (a0 = owner, a1 = index, a2 = name or null for the default), stores its block in the owner's
// table at index and attaches it. Returns 1 on success, 0 otherwise.
GT_FUNCTION(0x0886B9ACu, func_0886B9AC, Word, (Game &game, u32 owner, u32 index, u32 name)) {
    Frame frame(game, 0x10u);
    if (name == 0u) name = 0x08C9F6B4u;
    const u32 entry = func_0886B9A4(game, owner, 0x08C9F6BCu, name);
    if (entry != 0u) {
        const u32 block = func_0886A9A0(game, entry, 2u);
        if (block != 0u) {
            const u32 slot = index * 4u + word(game, owner + 4u);
            put(game, slot + 0x48u, block);
            const u32 resource = func_088723E8(game, block);
            func_0886AFC8(game, owner, index, block + 0xCu, resource);
            return 1u;
        }
    }
    return 0u;
}

// Map lookup by the signed key a1 in the map at +0x1C4 of the block at a0+4, inserting an entry with an empty string
// when the key is missing. Returns the entry's value (+0x14).
GT_FUNCTION(0x0886C638u, func_0886C638, Word, (Game &game, u32 self, u32 wanted)) {
    Frame frame(game, 0x40u);
    put(game, frame.at(0x10u), wanted);
    const u32 block = word(game, self + 4u);
    const u32 map = block + 0x1C4u;
    const u32 header = block + 0x1C8u;
    const u32 position = func_08B93AB0(game, map, frame.at(0x10u));
    if (position != header && signed_of(word(game, frame.at(0x10u))) >= s32_at(game, position + 0x10u)) {
        return word(game, position + 0x14u);
    }
    const u32 key = word(game, frame.at(0x10u));
    put(game, frame.at(4u), 0x08D75298u + 0xCu);
    put(game, frame.at(8u), key);
    func_08B9432C(game, frame.at(0xCu), frame.at(4u));
    const u32 inserted = func_08B94ED0(game, map, position, frame.at(8u));
    release_string_022(game.rt, game.ctx, word(game, frame.at(0xCu)), frame.at(1u));
    release_string_022(game.rt, game.ctx, word(game, frame.at(4u)), frame.at(0u));
    return word(game, inserted + 0x14u);
}

// Destructor of the object (a0): stops its three slots and resources 2, 5 and 6, hands the handle at +0x70 back to the
// object at +0x74 and ends in 0x08B64654.
GT_FUNCTION(0x0886DE00u, func_0886DE00, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CBF770u);
        for (u32 index = 0u; index != 3u; ++index) func_0886A8B8(game, self, index, 0u);
        func_0886AA0C(game, self, 2u);
        func_0886AA0C(game, self, 5u);
        func_0886AA0C(game, self, 6u);
        const u32 owner = word(game, self + 0x74u);
        if (owner != 0u) {
            call_virtual(game, owner, 0u, {owner, word(game, self + 0x70u)});
            put(game, self + 0x74u, 0u);
            put(game, self + 0x70u, 0u);
        }
        func_0886A858(game, self);
    }
    func_08B64654(game, self);
}

// Forwards a1 and a2 to the part of the object (a0) at +0x70, making sure resource 5 is running; if the request fails,
// stops resource 5. Returns whether it succeeded.
GT_FUNCTION(0x0886DF08u, func_0886DF08, Void, (Game &game, u32 self, u32 first, u32 second)) {
    Frame frame(game, 0x10u);
    if (func_0886A9A0(game, self, 5u) == 0u) {
        func_0886AAA4(game, self, word(game, self + 0x70u) + 0x14u);
    }
    if (func_0886F874(game) != 0u) {
        return;
    }
    func_0886AA0C(game, self, 5u);
}

// Derived constructor (a0 = object, a1 = name, a2 = index): builds the 0x3C-byte part at +0x70, points +0x74 at the
// guarded static at 0x08D752E8 and ends in 0x0886AAA4(object, part).
GT_FUNCTION(0x0886E7A8u, func_0886E7A8, Void, (Game &game, u32 self, u32 name, u32 index)) {
    const u32 guard = 0x08D752E0u;
    const u32 holder = 0x08D752E8u;
    {
        Frame frame(game, 0x20u);
        func_0886AD04(game, self, name, index);
        put(game, self, 0x08CBF770u);
        const u32 part = static_cast<u32>(func_08B62344(game, 0x3Cu));
        func_08871908(game, part);
        func_0886FC04(game, part + 0x14u);
        func_088744FC(game, part + 0x28u);
        func_0886F8B4(game);
        put(game, self + 0x70u, part);
        const s32 initialised = s8_at(game, guard);
        if (initialised == 0 && static_cast<u32>(func_08B6441C(game, guard)) != 0u) {
            put(game, holder, 0x08CBF7A8u);
            func_08B64494(game, guard);
        }
    }
    const u32 part = word(game, self + 0x70u);
    put(game, self + 0x74u, holder);
    func_0886AAA4(game, self, part);
}

} // namespace gt::game

GT_DECOMP(0x0886BB40u, gt::game::st_0886A13C::func_0886BB40, gt::ReturnKind::Word);
