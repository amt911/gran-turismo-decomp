// Structured rewrites of functions from 0886A13C on, in address order (each was a register-style body before; same address, same behaviour).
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

// Drains the ring of 132-byte messages of the object (a0) until 0x08875090(a0 + 8) answers or the ring is empty:
// tag 0 goes to 0x088750AC, tag 1 to 0x088750C8. Returns 0 if one of those handlers answered 0, else 1.
void func_0886A13C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x420u);
    const u32 channel = self + 8u;
    const u32 ring = self + 0xCu;
    const u32 lock = self + 0x4210u;
    u32 result = 1u;
    call(rt, ctx, 0x08875088u, {channel});
    while (call(rt, ctx, 0x08875090u, {channel}) == 0u) {
        call(rt, ctx, guest::heap_lock, {lock});
        const u32 tail = u16_at(rt, ring + 0x4202u);
        const u32 head = u16_at(rt, ring + 0x4200u);
        s32 tag = -1;
        u32 value = 0u;
        if (head != tail) {
            const u32 entry = ring + tail * 132u;
            call(rt, ctx, 0x08B7C830u, {frame.at(0u), entry + 5u, 0x7Eu});
            const u32 next = (u16_at(rt, ring + 0x4202u) + 1u) & 0x7Fu;
            value = word(rt, entry);
            put16(rt, ring + 0x4202u, next);
            tag = s8_at(rt, entry + 4u);
        }
        call(rt, ctx, guest::heap_unlock, {lock});
        if (tag < 0) break;
        call(rt, ctx, 0x08875108u, {channel, value});
        if (tag == 0) {
            if (call(rt, ctx, 0x088750ACu, {channel, frame.at(0u)}) == 0u) result = 0u;
        } else if (tag == 1) {
            if (call(rt, ctx, 0x088750C8u, {channel, frame.at(0u)}) == 0u) result = 0u;
        }
        call(rt, ctx, 0x08875108u, {channel, 0u});
    }
    give(ctx, result);
}

// Shuts the object (a0) down: clears the flag at +0x20, calls its virtual +8 for indexes 0..2, detaches the pointer at
// +0x1C from the member at +4 and ends in 0x0886B5A4 on that member.
void func_0886AB7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 member = self + 4u;
    {
        GuestFrame frame(ctx, 0x10u);
        put8(rt, self + 0x20u, 0u);
        for (u32 index = 0u; index != 3u; ++index) {
            const u32 table = word(rt, self);
            const u32 method = word(rt, table + 8u);
            give(ctx, table);
            call(rt, ctx, method, {self, index, 0u});
        }
        const u32 child = word(rt, self + 0x1Cu);
        if (child != 0u) {
            if (call(rt, ctx, 0x0886B2F4u, {child}) == self) {
                call(rt, ctx, 0x0886B2E8u, {word(rt, self + 0x1Cu), 0u});
            }
            call(rt, ctx, 0x0886BD00u, {word(rt, self + 0x1Cu), member});
        }
    }
    tail_call(ctx, 0x0886B5A4u, {member});
}

// Constructor (a0 = object, a1 = name or null, a2 = index): clears the fields and copies the name to +0x44, or formats a
// numbered default name from the counter at 0x08CE2E28.
void func_0886AD04(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    const u32 index = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    put(rt, self, 0x08CBF710u);
    give(ctx, 0x08CBF710u);
    call(rt, ctx, 0x08B93A24u, {self + 4u, self});
    put(rt, self + 0x1Cu, index);
    put8(rt, self + 0x20u, 0u);
    call(rt, ctx, 0x0887C7A0u, {self + 0x64u, self});
    for (u32 i = 0u; i < 3u; ++i) put(rt, self + 0x10u + i * 4u, 0u);
    for (u32 i = 0u; i < 8u; ++i) put(rt, self + 0x24u + i * 4u, 0u);
    const u32 counter = 0x08CE2E28u;
    u32 last_value = self + 0x20u;  // where the clearing cursor stopped
    if (name != 0u) {
        const s32 first = s8_at(rt, name);
        last_value = static_cast<u32>(first);
        if (first != 0) {
            give(ctx, last_value);
            call(rt, ctx, 0x08B7C830u, {self + 0x44u, name, 0x1Fu});
            put8(rt, self + 0x63u, 0u);
            return;
        }
    }
    const u32 number = word(rt, counter);
    give(ctx, last_value);
    call(rt, ctx, guest::sprintf, {self + 0x44u, 0x08C9F65Cu, number});
    put(rt, counter, word(rt, counter) + 1u);
}

// Static constructor / destructor of the four 12-byte objects at 0x08CE2E58 (a0 = 1 builds, 0 destroys; a1 must be
// 0xFFFF, the priority).
void func_0886B6F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 construct = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    const u32 begin = 0x08CE2E58u;
    const u32 end = 0x08CE2E88u;
    if (construct == 1u && priority == 0xFFFFu) {
        {
            GuestFrame frame(ctx, 0x10u);
            for (u32 slot = begin; slot != end; slot += 0xCu) call(rt, ctx, 0x08B93A70u, {slot});
        }
        put(rt, end, 0u);
        give(ctx, begin);
        tail_call(ctx, 0x08B28DCCu, {0x08CE2E30u});
        return;
    }
    give(ctx, 0xFFFFu);
    if (construct != 0u || priority != 0xFFFFu) return;
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B28DC4u, {0x08CE2E30u});
    u32 slot = end;
    do {
        slot -= 0xCu;
        const u32 table = word(rt, slot);
        const u32 destructor = word(rt, table);
        give(ctx, table);
        call(rt, ctx, destructor, {slot});
    } while (slot != begin);
}

// Creates on demand the two children (+0x28 and +0x2C) of the block at a0+4; the first one also gets its layout set up
// from the constants at 0x08C89118. Returns the existing second child, or what the last call left.
void func_0886B7E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    u32 children = word(rt, self + 4u);
    if (word(rt, children + 0x28u) == 0u) {
        const u32 created = call(rt, ctx, 0x08B62344u, {0x78u});
        call(rt, ctx, 0x0886F5FCu, {created, 0x08C9F6B4u, self});
        put(rt, children + 0x28u, created);
        const u32 reloaded = word(rt, self + 4u);
        give(ctx, reloaded);
        const u32 found = call(rt, ctx, 0x0886A9A0u, {word(rt, reloaded + 0x28u), 2u});
        if (found != 0u) {
            const u32 target = found + 0xCu;
            for (u32 i = 0u; i < 3u; ++i) {
                put(rt, frame.at(i * 4u), word(rt, 0x08C89130u + i * 4u));
                put(rt, frame.at(0xCu + i * 4u), word(rt, 0x08C89124u + i * 4u));
            }
            call(rt, ctx, 0x08AF4408u, {target, 0x08C89118u, frame.at(0u), frame.at(0xCu)});
            call(rt, ctx, 0x08AF4458u, {target}, {60.0f});
        }
        const u32 current = word(rt, self + 4u);
        give(ctx, current);
        call(rt, ctx, 0x0886ADECu, {word(rt, current + 0x28u), 1u});
        children = word(rt, self + 4u);
    }
    const u32 second = word(rt, children + 0x2Cu);
    if (second != 0u) {
        give(ctx, second);
        return;
    }
    const u32 created = call(rt, ctx, 0x08B62344u, {0x78u});
    call(rt, ctx, 0x0886E7A8u, {created, 0x08C9F6B4u, self});
    put(rt, children + 0x2Cu, created);
    const u32 current = word(rt, self + 4u);
    give(ctx, current);
    call(rt, ctx, 0x0886ADECu, {word(rt, current + 0x2Cu), 1u});
}

// First item of the list held by a0+4 that passes both filters (a1 for 0x0886AE8C, a2 for 0x0886AEDC; a null filter
// accepts). Returns the item, or 0.
void func_0886B920(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first_filter = argument(ctx, 1);
    const u32 second_filter = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    for (u32 node = word(rt, word(rt, self + 4u) + 4u); node != 0u; node = word(rt, node + 8u)) {
        if (first_filter != 0u && call(rt, ctx, 0x0886AE8Cu, {word(rt, node), first_filter}) == 0u) continue;
        if (second_filter != 0u && call(rt, ctx, 0x0886AEDCu, {word(rt, node), second_filter}) == 0u) continue;
        give(ctx, word(rt, node));
        return;
    }
    give(ctx, 0u);
}

// Looks up an entry by name (a0 = owner, a1 = index, a2 = name or null for the default), stores its block in the owner's
// table at index and attaches it. Returns 1 on success, 0 otherwise.
void func_0886B9AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    u32 name = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    if (name == 0u) name = 0x08C9F6B4u;
    const u32 entry = call(rt, ctx, 0x0886B9A4u, {owner, 0x08C9F6BCu, name});
    if (entry != 0u) {
        const u32 block = call(rt, ctx, 0x0886A9A0u, {entry, 2u});
        if (block != 0u) {
            const u32 slot = index * 4u + word(rt, owner + 4u);
            put(rt, slot + 0x48u, block);
            give(ctx, slot);
            const u32 resource = call(rt, ctx, 0x088723E8u, {block});
            call(rt, ctx, 0x0886AFC8u, {owner, index, block + 0xCu, resource});
            give(ctx, 1u);
            return;
        }
    }
    give(ctx, 0u);
}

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

// Map lookup by the signed key a1 in the map at +0x1C4 of the block at a0+4, inserting an entry with an empty string
// when the key is missing. Returns the entry's value (+0x14).
void func_0886C638(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 wanted = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    put(rt, frame.at(0x10u), wanted);
    const u32 block = word(rt, self + 4u);
    const u32 map = block + 0x1C4u;
    const u32 header = block + 0x1C8u;
    const u32 position = call(rt, ctx, 0x08B93AB0u, {map, frame.at(0x10u)});
    if (position != header && signed_of(word(rt, frame.at(0x10u))) >= s32_at(rt, position + 0x10u)) {
        give(ctx, word(rt, position + 0x14u));
        return;
    }
    const u32 key = word(rt, frame.at(0x10u));
    put(rt, frame.at(4u), 0x08D75298u + 0xCu);
    put(rt, frame.at(8u), key);
    call(rt, ctx, 0x08B9432Cu, {frame.at(0xCu), frame.at(4u), key});
    const u32 inserted = call(rt, ctx, 0x08B94ED0u, {map, position, frame.at(8u)});
    release_string_022(rt, ctx, word(rt, frame.at(0xCu)), frame.at(1u));
    release_string_022(rt, ctx, word(rt, frame.at(4u)), frame.at(0u));
    give(ctx, word(rt, inserted + 0x14u));
}

// Destructor of the object (a0): stops its three slots and resources 2, 5 and 6, hands the handle at +0x70 back to the
// object at +0x74 and ends in 0x08B64654.
void func_0886DE00(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CBF770u);
        give(ctx, 0x08CBF770u);
        for (u32 index = 0u; index != 3u; ++index) call(rt, ctx, 0x0886A8B8u, {self, index, 0u});
        call(rt, ctx, 0x0886AA0Cu, {self, 2u});
        call(rt, ctx, 0x0886AA0Cu, {self, 5u});
        call(rt, ctx, 0x0886AA0Cu, {self, 6u});
        const u32 owner = word(rt, self + 0x74u);
        if (owner != 0u) {
            call_virtual(rt, ctx, owner, 0u, {owner, word(rt, self + 0x70u)});
            put(rt, self + 0x74u, 0u);
            put(rt, self + 0x70u, 0u);
        }
        call(rt, ctx, 0x0886A858u, {self});
    }
    tail_call(ctx, 0x08B64654u, {self});
}

// Forwards a1 and a2 to the part of the object (a0) at +0x70, making sure resource 5 is running; if the request fails,
// stops resource 5. Returns whether it succeeded.
void func_0886DF08(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    if (call(rt, ctx, 0x0886A9A0u, {self, 5u}) == 0u) {
        call(rt, ctx, 0x0886AAA4u, {self, word(rt, self + 0x70u) + 0x14u});
    }
    if (call(rt, ctx, 0x0886F874u, {word(rt, self + 0x70u) + 0x14u, first, second}) != 0u) {
        give(ctx, 1u);
        return;
    }
    call(rt, ctx, 0x0886AA0Cu, {self, 5u});
    give(ctx, 0u);
}

// Derived constructor (a0 = object, a1 = name, a2 = index): builds the 0x3C-byte part at +0x70, points +0x74 at the
// guarded static at 0x08D752E8 and ends in 0x0886AAA4(object, part).
void func_0886E7A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    const u32 index = argument(ctx, 2);
    const u32 guard = 0x08D752E0u;
    const u32 holder = 0x08D752E8u;
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x0886AD04u, {self, name, index});
        put(rt, self, 0x08CBF770u);
        give(ctx, 0x08CBF770u);
        const u32 part = call(rt, ctx, 0x08B62344u, {0x3Cu});
        call(rt, ctx, 0x08871908u, {part});
        call(rt, ctx, 0x0886FC04u, {part + 0x14u});
        call(rt, ctx, 0x088744FCu, {part + 0x28u});
        call(rt, ctx, 0x0886F8B4u, {part + 0x14u, 1u});
        put(rt, self + 0x70u, part);
        const s32 initialised = s8_at(rt, guard);
        give(ctx, 0x08D70000u);
        if (initialised == 0 && call(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {
            put(rt, holder, 0x08CBF7A8u);
            give(ctx, 0x08CBF7A8u);
            call(rt, ctx, 0x08B64494u, {guard});
        }
    }
    const u32 part = word(rt, self + 0x70u);
    put(rt, self + 0x74u, holder);
    tail_call(ctx, 0x0886AAA4u, {self, part});
}

} // namespace st_0886A13C
} // namespace gt::game

GT_DECOMP(0x0886A13Cu, gt::game::st_0886A13C::func_0886A13C, gt::ReturnKind::Word);
GT_DECOMP(0x0886AB7Cu, gt::game::st_0886A13C::func_0886AB7C, gt::ReturnKind::Word);
GT_DECOMP(0x0886AD04u, gt::game::st_0886A13C::func_0886AD04, gt::ReturnKind::Word);
GT_DECOMP(0x0886B6F0u, gt::game::st_0886A13C::func_0886B6F0, gt::ReturnKind::Word);
GT_DECOMP(0x0886B7E8u, gt::game::st_0886A13C::func_0886B7E8, gt::ReturnKind::Word);
GT_DECOMP(0x0886B920u, gt::game::st_0886A13C::func_0886B920, gt::ReturnKind::Word);
GT_DECOMP(0x0886B9ACu, gt::game::st_0886A13C::func_0886B9AC, gt::ReturnKind::Word);
GT_DECOMP(0x0886BB40u, gt::game::st_0886A13C::func_0886BB40, gt::ReturnKind::Word);
GT_DECOMP(0x0886C638u, gt::game::st_0886A13C::func_0886C638, gt::ReturnKind::Word);
GT_DECOMP(0x0886DE00u, gt::game::st_0886A13C::func_0886DE00, gt::ReturnKind::Word);
GT_DECOMP(0x0886DF08u, gt::game::st_0886A13C::func_0886DF08, gt::ReturnKind::Word);
GT_DECOMP(0x0886E7A8u, gt::game::st_0886A13C::func_0886E7A8, gt::ReturnKind::Word);
