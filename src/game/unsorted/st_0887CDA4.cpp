// Structured rewrites of functions from 0887CDA4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0887CDA4 {

using namespace gt::game::structured;

namespace {

// The string of child `index` of the data node, read through the node handle at `handle` (made, read, released).
static u32 read_child_string_026(Runtime &rt, AllegrexContext &ctx, u32 handle, u32 node, u32 index) {
    call(rt, ctx, 0x08AC2730u, {handle, node, index});
    const u32 text = call(rt, ctx, 0x08AC2900u, {handle});
    call(rt, ctx, 0x08AC26DCu, {handle});
    return text;
}

// Drops one use of the counted string held at `holder`: its header is 0xC before the text, the count 4 before it; the
// shared empty string is left alone. `scratch` is the stack byte the deallocator is given.
static void release_name_026(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 scratch) {
    constexpr u32 empty_header = 0x08D75298u;
    const u32 text = word(rt, holder);
    const u32 header = text - 0xCu;
    give(ctx, empty_header);
    if (header == empty_header) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B93554u, {header, scratch});
}

} // namespace

// Constructor of the object at `object`: runs the initialiser of each member, then writes the default values
// (1000.0, 1.0, 0.9, 200.0, 100.0, 0.7, 0.3, 0.2, 400.0 and zeros) and the flag byte at +0x3F8. Returns 1.
void func_0887CDA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08BA0210u, {object});
    call(rt, ctx, 0x08BA0140u, {object});
    call(rt, ctx, 0x08BA1C34u, {object});
    call(rt, ctx, 0x08BA2360u, {object + 0x4u});
    put_float(rt, object + 0x4u, 1.0f);
    call(rt, ctx, 0x08BA22D4u, {object + 0x8u});
    put_float(rt, object + 0x8u, 0.9f);
    call(rt, ctx, 0x08BA21E4u, {object + 0xCu});
    put_float(rt, object + 0xCu, 1000.0f);
    call(rt, ctx, 0x08BA20F4u, {object + 0x10u});
    put_float(rt, object + 0x10u, 1.0f);
    call(rt, ctx, 0x08BA2004u, {object + 0x14u});
    put(rt, object + 0x14u, 0u);
    call(rt, ctx, 0x08BA1F14u, {object + 0x18u});
    put_float(rt, object + 0x18u, 200.0f);
    call(rt, ctx, 0x08BA1E24u, {object + 0x1Cu});
    put(rt, object + 0x1Cu, 0u);
    call(rt, ctx, 0x08BA1BA8u, {object + 0x4u});
    call(rt, ctx, 0x08BA1704u, {object + 0x20u});
    call(rt, ctx, 0x08BA1678u, {object + 0x30u});
    put_float(rt, object + 0x30u, 100.0f);
    call(rt, ctx, 0x08BA1588u, {object + 0x34u});
    put_float(rt, object + 0x34u, 1000.0f);
    call(rt, ctx, 0x08BA1498u, {object + 0x38u});
    put(rt, object + 0x38u, 0u);
    call(rt, ctx, 0x08BA1AB8u, {object + 0x20u});
    call(rt, ctx, 0x08BA3718u, {object + 0x3Cu});
    call(rt, ctx, 0x08B9FE44u, {object + 0x3DCu});
    call(rt, ctx, 0x08BA1964u, {object + 0x3DCu});
    call(rt, ctx, 0x08B9FC30u, {object + 0x3ECu});
    put(rt, object + 0x3F4u, 0u);
    put(rt, object + 0x3F0u, 0u);
    put(rt, object + 0x3ECu, 0u);
    call(rt, ctx, 0x08B9FB40u, {object + 0x3ECu});
    call(rt, ctx, 0x08B9F960u, {object + 0x3F8u});
    put(rt, object + 0x3ECu, 0u);
    put(rt, object + 0x3F0u, 0u);
    put(rt, object + 0x3F4u, 0u);
    put8(rt, object + 0x3F8u, 1u);
    call(rt, ctx, 0x08B9FA50u, {object + 0x3ECu});

    put(rt, object, 1u);
    put_float(rt, object + 0x40u, 1.0f);
    put_float(rt, object + 0x5Cu, 0.7f);
    put_float(rt, object + 0x64u, 0.7f);
    put_float(rt, object + 0x60u, 0.7f);
    put_float(rt, object + 0x68u, 1.0f);
    put_float(rt, object + 0x6Cu, 1.0f);
    put_float(rt, object + 0x78u, 1.0f);
    put_float(rt, object + 0x70u, 1.0f);
    put_float(rt, object + 0x74u, 1.0f);
    put(rt, object + 0x4Cu, 0u);
    put_float(rt, object + 0x58u, 1.0f);
    put(rt, object + 0x50u, 0u);
    put(rt, object + 0x54u, 0u);
    put_float(rt, object + 0x3DCu, 0.3f);
    put_float(rt, object + 0x3E4u, 0.3f);
    put_float(rt, object + 0x3E8u, 1.0f);
    put_float(rt, object + 0x3E0u, 0.3f);
    put_float(rt, object + 0x4u, 1.0f);
    put_float(rt, object + 0xCu, 400.0f);
    put_float(rt, object + 0x3ECu, 0.2f);
    put_float(rt, object + 0x3F4u, 0.2f);
    put_float(rt, object + 0x3F0u, 0.2f);
    give(ctx, 1u);
}

// Fills the owner's record (+0x58) from a name string "prefix:middle%suffix", unless bit 0 of the record's +0x26 is set:
// stores the displayed text(s), two values from owner+0x60 and the kind byte. Returns that bit.
void func_0887DF4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 text = argument(ctx, 1);
    const u32 slot = owner + 0x58u;
    GuestFrame frame(ctx, 0x230u);
    if ((u16_at(rt, word(rt, slot) + 0x26u) & 1u) == 0u) {
        const u32 prefix = frame.at(0x0u);
        const u32 suffix = frame.at(0x20u);
        const u32 middle = frame.at(0x40u);
        put8(rt, middle, 0u);
        put8(rt, suffix, 0u);
        put8(rt, prefix, 0u);
        u32 middle_start = 0u;
        u32 middle_length = 0u;
        s32 character = s8_at(rt, text);
        if (character != 0) {
            s32 colon = -1;
            s32 percent = -1;
            u32 length = 0u;
            do {
                if (character == ':') colon = signed_of(length);
                else if (character == '%') percent = signed_of(length);
                ++length;
                character = s8_at(rt, text + length);
            } while (character != 0);
            if (colon >= 0) {
                call(rt, ctx, guest::memcpy, {prefix, text, static_cast<u32>(colon)});
                middle_start = static_cast<u32>(colon) + 1u;
                put8(rt, prefix + static_cast<u32>(colon), 0u);
            }
            middle_length = length - middle_start;
            if (percent >= 0) {
                const u32 suffix_length = length - static_cast<u32>(percent) - 1u;
                call(rt, ctx, guest::memcpy, {suffix, text + static_cast<u32>(percent) + 1u, suffix_length});
                middle_length = static_cast<u32>(percent) - middle_start;
                put8(rt, suffix + suffix_length, 0u);
            }
        }
        call(rt, ctx, guest::memcpy, {middle, text + middle_start, middle_length});
        put8(rt, middle + middle_length, 0u);

        u32 name = text;
        u32 second_name = 0u;
        if (call(rt, ctx, guest::strcmp, {prefix, 0x08CA0338u}) == 0u) {
            name = frame.at(0x100u);
            call(rt, ctx, guest::sprintf, {name, 0x08CA0340u, middle});
            if (call(rt, ctx, 0x0886AF64u, {word(rt, owner + 0x60u)}) != 0u) {
                const u32 buffer = frame.at(0x180u);
                call(rt, ctx, guest::sprintf, {buffer, 0x08CA0354u, middle});
                second_name = buffer;
            }
        }

        const u32 flagged = word(rt, slot);
        put(rt, flagged + 0x24u, word(rt, flagged + 0x24u) | 0x10000u);
        const u32 first_target = word(rt, slot);
        const u32 first_value = call(rt, ctx, 0x0886B0A4u, {word(rt, owner + 0x60u)});
        put(rt, first_target + 0x8u, first_value);
        const u32 second_target = word(rt, slot);
        const u32 second_value = call(rt, ctx, 0x0886B0C8u, {word(rt, owner + 0x60u), 0u});
        put(rt, second_target + 0x4u, second_value);

        const u32 record = word(rt, slot);
        if (second_name != 0u) {
            put8(rt, record + 0x24u, 2u);
            const u32 second_length = call(rt, ctx, guest::strlen, {second_name});
            call(rt, ctx, 0x08B945C4u, {record + 0xCu, second_name, second_length});
            const u32 name_length = call(rt, ctx, guest::strlen, {name});
            call(rt, ctx, 0x08B945C4u, {record + 0x10u, name, name_length});
        } else {
            put8(rt, record + 0x24u, 1u);
            const u32 name_length = call(rt, ctx, guest::strlen, {name});
            call(rt, ctx, 0x08B945C4u, {record + 0xCu, name, name_length});
        }
        call(rt, ctx, 0x08BA42D0u, {slot});
        call(rt, ctx, 0x0886BC14u, {word(rt, owner + 0x60u)});
    }
    give(ctx, u16_at(rt, word(rt, slot) + 0x26u) & 1u);
}

// Destructor: stamps vtable 0x08CC1058, releases the member at +0x70 through the allocator at +0x74, then runs the
// base destructors.
void func_0887E360(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, object, 0x08CC1058u);
        give(ctx, 0x08CC1058u);
        const u32 allocator = word(rt, object + 0x74u);
        if (allocator != 0u) {
            call_virtual(rt, ctx, allocator, 0u, {allocator, word(rt, object + 0x70u)});
            put(rt, object + 0x74u, 0u);
            put(rt, object + 0x70u, 0u);
        }
        call(rt, ctx, 0x0886A858u, {object});
    }
    tail_call(ctx, 0x08B64654u, {object});
}

// Constructor: vtable 0x08CC10C8, a new 0x14-byte member at +0x70 and at +0x74 the address of a static table that is set
// up on first use.
void func_0887EB44(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 guard = 0x08D75DE8u;
    constexpr u32 table = 0x08D75DF0u;
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x0886AD04u, {object});
        put(rt, object, 0x08CC10C8u);
        const u32 member = call(rt, ctx, 0x08B62344u, {0x14u});
        call(rt, ctx, 0x08881248u, {member});
        put(rt, object + 0x70u, member);
        give(ctx, 0x08D70000u);
        if (s8_at(rt, guard) == 0) {
            if (call(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {
                put(rt, table, 0x08CC1100u);
                give(ctx, 0x08CC1100u);
                call(rt, ctx, 0x08B64494u, {guard});
            }
        }
    }
    const u32 member = word(rt, object + 0x70u);
    put(rt, object + 0x74u, table);
    tail_call(ctx, 0x0886AAA4u, {object, member});
}

// Constructor: two vtables (+0, +0x70), a new 0x54-byte block of four members at +0x74, the address of a lazily set up
// static at +0x78, then registers the members at +0x3C, +0 and +0x28 of the block with 0x0886AAA4.
void func_0887F4FC(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 guard = 0x08D75DF8u;
    constexpr u32 holder = 0x08D75E00u;
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x0886AD04u, {object});
        put(rt, object, 0x08CC1130u);
        put(rt, object + 0x70u, 0x08CC116Cu);
        const u32 block = call(rt, ctx, 0x08B62344u, {0x54u});
        call(rt, ctx, 0x08884420u, {block});
        call(rt, ctx, 0x0886FC04u, {block + 0x14u});
        call(rt, ctx, 0x088710DCu, {block + 0x28u});
        call(rt, ctx, 0x08884AC8u, {block + 0x3Cu});
        put(rt, object + 0x74u, block);
        give(ctx, 0x08D70000u);
        if (s8_at(rt, guard) == 0) {
            if (call(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {
                put(rt, holder, 0x08CC1198u);
                give(ctx, 0x08CC1198u);
                call(rt, ctx, 0x08B64494u, {guard});
            }
        }
        const u32 last_member = word(rt, object + 0x74u);
        put(rt, object + 0x78u, holder);
        call(rt, ctx, 0x0886AAA4u, {object, last_member + 0x3Cu});
        call(rt, ctx, 0x0886AAA4u, {object, word(rt, object + 0x74u)});
    }
    tail_call(ctx, 0x0886AAA4u, {object, word(rt, object + 0x74u) + 0x28u});
}

// Hands (name, number) to the list at +0x50 of the object's block (+0x74), registering the list first if 0x0886A9A0(object, 5)
// says it is not. Returns 1 on success, otherwise calls 0x0886AA0C(object, 5) and returns 0.
void func_0887F7E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    const u32 number = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    if (call(rt, ctx, 0x0886A9A0u, {object, 5u}) == 0u) {
        call(rt, ctx, 0x0886AAA4u, {object, word(rt, object + 0x74u) + 0x50u});
    }
    u32 success = 1u;
    if (call(rt, ctx, 0x0886F874u, {word(rt, object + 0x74u) + 0x50u, name, number}) == 0u) {
        call(rt, ctx, 0x0886AA0Cu, {object, 5u});
        success = 0u;
    }
    give(ctx, success);
}

// Update: passes the time step (f12) to the member at +0x64 and to three members of the block at +0x74, then ends with a
// second call on the +0x64 member.
void func_0887F9E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const float step = float_argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x0887C5A4u, {object + 0x64u}, {step});
        call(rt, ctx, 0x0886F82Cu, {word(rt, object + 0x74u) + 0x14u}, {step});
        call(rt, ctx, 0x08885B50u, {word(rt, object + 0x74u) + 0x4u}, {step});
        call(rt, ctx, 0x0886F86Cu, {word(rt, object + 0x74u) + 0x50u}, {step});
    }
    tail_call(ctx, 0x0887C5A4u, {object + 0x64u});
}

// Constructor of a shared pointer: a new 0x60-byte block at +0 and its control block at +4, then stores in the block
// (+0x50) the 64-bit value 0x088854A8 gives for `value` on the owner's list. Returns the object.
void func_0887FA54(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 owner = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    const u32 created = call(rt, ctx, 0x08B62344u, {0x60u});
    put(rt, created, 0x08CC1218u);
    put(rt, object, created);
    const u32 control = call(rt, ctx, 0x08B62344u, {0x10u});
    put(rt, control + 0x4u, 1u);
    put(rt, control + 0x8u, 1u);
    put(rt, control + 0xCu, created);
    put(rt, control, 0x08CC1258u);
    put(rt, object + 0x4u, control);
    call(rt, ctx, 0x08B8E380u, {object + 0x4u, created, created, 1u});
    const u32 block = word(rt, object);
    const u64 entry = call_wide(rt, ctx, 0x088854A8u, {word(rt, owner + 0x74u) + 0x4u, value});
    put(rt, block + 0x50u, static_cast<u32>(entry));
    put(rt, block + 0x54u, static_cast<u32>(entry >> 32));
    call(rt, ctx, 0x08B4E648u, {block + 0x10u});
    give(ctx, object);
}

// Destructor: unregisters entries 5, 2, 4, 6 and 3, releases the member at +0x74 through the allocator at +0x78, then
// runs the base destructor.
void func_0887FBE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, object, 0x08CC11C8u);
        put(rt, object + 0x70u, 0x08CC1204u);
        for (const u32 entry : {5u, 2u, 4u, 6u, 3u}) call(rt, ctx, 0x0886AA0Cu, {object, entry});
        const u32 allocator = word(rt, object + 0x78u);
        if (allocator != 0u) {
            call_virtual(rt, ctx, allocator, 0u, {allocator, word(rt, object + 0x74u)});
            put(rt, object + 0x78u, 0u);
            put(rt, object + 0x74u, 0u);
        }
        put(rt, object + 0x70u, 0x08CC1180u);
        give(ctx, 0x08CC1180u);
    }
    tail_call(ctx, 0x0886A858u, {object});
}

// Reads one tagged chunk (data node `node`) for `owner`: 'ITMF' creates the owner's item from a value and a name if it
// has none; 'RESF' adds a named entry, with or without an integer, according to its kind string.
void func_0887FC90(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 tag_itmf = 0x49544D46u;
    constexpr u32 tag_resf = 0x52455346u;
    const u32 owner = argument(ctx, 0);
    const u32 node = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 payload = frame.at(0x18u);
    const u32 name = frame.at(0x1Cu);
    call(rt, ctx, 0x08AC26D4u, {payload, 0u});
    const u32 tag = call(rt, ctx, 0x08AC2690u, {node});
    give(ctx, tag_resf);
    if (tag == tag_itmf) {
        give(ctx, 0x52450000u);
        const u32 value = read_child_string_026(rt, ctx, frame.at(0x8u), node, 0u);
        const u32 label = read_child_string_026(rt, ctx, frame.at(0x4u), node, 1u);
        if (value != 0u && label != 0u) {
            const u32 slot = word(rt, owner + 0x74u);
            const u32 current = word(rt, slot);
            give(ctx, current);
            if (current == 0u) {
                const u32 context = word(rt, owner + 0x1Cu);
                const u32 item = call(rt, ctx, 0x08B62344u, {0x78u});
                call(rt, ctx, 0x0887E880u, {item, 0u, context});
                put(rt, slot, item);
                const u32 holder = word(rt, owner + 0x74u);
                give(ctx, holder);
                if (word(rt, holder) != 0u) {
                    call(rt, ctx, 0x0886C798u, {name, word(rt, owner + 0x1Cu), label});
                    const u32 named = word(rt, owner + 0x74u);
                    give(ctx, named);
                    call(rt, ctx, 0x0887E270u, {word(rt, named), word(rt, name)});
                    call(rt, ctx, 0x0887E260u, {word(rt, word(rt, owner + 0x74u)), value});
                    release_name_026(rt, ctx, name, frame.at(0x0u));
                }
            }
        }
    } else if (tag == tag_resf) {
        const u32 kind = read_child_string_026(rt, ctx, frame.at(0x14u), node, 0u);
        const u32 handle = frame.at(0x10u);
        call(rt, ctx, 0x08AC2730u, {handle, node, 2u});
        const u32 child = word(rt, handle);
        put(rt, payload, child);
        give(ctx, child);
        call(rt, ctx, 0x08AC26DCu, {handle});
        if (kind != 0u) {
            if (call(rt, ctx, 0x08B7B8C4u, {kind, 0x08CA03B8u}) == 0u) {
                call(rt, ctx, 0x08884720u, {word(rt, owner + 0x74u) + 0x28u});
                const u32 context = word(rt, owner + 0x1Cu);
                const u32 string = call(rt, ctx, 0x08AC2900u, {payload});
                call(rt, ctx, 0x0886C798u, {name, context, string});
                call(rt, ctx, 0x0887F7C8u, {owner, word(rt, name)});
                release_name_026(rt, ctx, name, frame.at(0x2u));
            } else if (call(rt, ctx, 0x08B7B8C4u, {kind, 0x08CA03BCu}) == 0u) {
                const u32 context = word(rt, owner + 0x1Cu);
                const u32 string = call(rt, ctx, 0x08AC2900u, {payload});
                call(rt, ctx, 0x0886C798u, {name, context, string});
                const u32 extra = frame.at(0xCu);
                const u32 entry_name = word(rt, name);
                call(rt, ctx, 0x08AC2730u, {extra, node, 1u});
                const u32 number = call(rt, ctx, 0x08AC28B8u, {extra});
                call(rt, ctx, 0x0887F7E8u, {owner, entry_name, number});
                call(rt, ctx, 0x08AC26DCu, {extra});
                release_name_026(rt, ctx, name, frame.at(0x1u));
            } else if (call(rt, ctx, 0x08B7B8C4u, {kind, 0x08CA03C0u}) != 0u) {
                call(rt, ctx, 0x08B7B8C4u, {kind, 0x08CA03C4u});
            }
        }
    }
    call(rt, ctx, 0x08AC26DCu, {payload});
}

} // namespace st_0887CDA4
} // namespace gt::game

GT_DECOMP(0x0887CDA4u, gt::game::st_0887CDA4::func_0887CDA4, gt::ReturnKind::Word);
GT_DECOMP(0x0887DF4Cu, gt::game::st_0887CDA4::func_0887DF4C, gt::ReturnKind::Word);
GT_DECOMP(0x0887E360u, gt::game::st_0887CDA4::func_0887E360, gt::ReturnKind::Word);
GT_DECOMP(0x0887EB44u, gt::game::st_0887CDA4::func_0887EB44, gt::ReturnKind::Word);
GT_DECOMP(0x0887F4FCu, gt::game::st_0887CDA4::func_0887F4FC, gt::ReturnKind::Word);
GT_DECOMP(0x0887F7E8u, gt::game::st_0887CDA4::func_0887F7E8, gt::ReturnKind::Word);
GT_DECOMP(0x0887F9E0u, gt::game::st_0887CDA4::func_0887F9E0, gt::ReturnKind::Word);
GT_DECOMP(0x0887FA54u, gt::game::st_0887CDA4::func_0887FA54, gt::ReturnKind::Word);
GT_DECOMP(0x0887FBE0u, gt::game::st_0887CDA4::func_0887FBE0, gt::ReturnKind::Word);
GT_DECOMP(0x0887FC90u, gt::game::st_0887CDA4::func_0887FC90, gt::ReturnKind::Word);
