// Structured rewrites of functions from 0887CDA4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_0887CDA4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0887CDA4;

// Constructor of the object at `object`: runs the initialiser of each member, then writes the default values
// (1000.0, 1.0, 0.9, 200.0, 100.0, 0.7, 0.3, 0.2, 400.0 and zeros) and the flag byte at +0x3F8. Returns 1.
GT_FUNCTION(0x0887CDA4u, func_0887CDA4, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x30u);
    func_08BA0210(game);
    func_08BA0140(game);
    func_08BA1C34(game);
    func_08BA2360(game);
    put_float(game, object + 0x4u, 1.0f);
    func_08BA22D4(game);
    put_float(game, object + 0x8u, 0.9f);
    func_08BA21E4(game);
    put_float(game, object + 0xCu, 1000.0f);
    func_08BA20F4(game);
    put_float(game, object + 0x10u, 1.0f);
    func_08BA2004(game);
    put(game, object + 0x14u, 0u);
    func_08BA1F14(game);
    put_float(game, object + 0x18u, 200.0f);
    func_08BA1E24(game);
    put(game, object + 0x1Cu, 0u);
    func_08BA1BA8(game);
    func_08BA1704(game);
    func_08BA1678(game);
    put_float(game, object + 0x30u, 100.0f);
    func_08BA1588(game);
    put_float(game, object + 0x34u, 1000.0f);
    func_08BA1498(game);
    put(game, object + 0x38u, 0u);
    func_08BA1AB8(game);
    func_08BA3718(game, object + 0x3Cu);
    func_08B9FE44(game);
    func_08BA1964(game);
    func_08B9FC30(game);
    put(game, object + 0x3F4u, 0u);
    put(game, object + 0x3F0u, 0u);
    put(game, object + 0x3ECu, 0u);
    func_08B9FB40(game);
    func_08B9F960(game);
    put(game, object + 0x3ECu, 0u);
    put(game, object + 0x3F0u, 0u);
    put(game, object + 0x3F4u, 0u);
    put8(game, object + 0x3F8u, 1u);
    func_08B9FA50(game);

    put(game, object, 1u);
    put_float(game, object + 0x40u, 1.0f);
    put_float(game, object + 0x5Cu, 0.7f);
    put_float(game, object + 0x64u, 0.7f);
    put_float(game, object + 0x60u, 0.7f);
    put_float(game, object + 0x68u, 1.0f);
    put_float(game, object + 0x6Cu, 1.0f);
    put_float(game, object + 0x78u, 1.0f);
    put_float(game, object + 0x70u, 1.0f);
    put_float(game, object + 0x74u, 1.0f);
    put(game, object + 0x4Cu, 0u);
    put_float(game, object + 0x58u, 1.0f);
    put(game, object + 0x50u, 0u);
    put(game, object + 0x54u, 0u);
    put_float(game, object + 0x3DCu, 0.3f);
    put_float(game, object + 0x3E4u, 0.3f);
    put_float(game, object + 0x3E8u, 1.0f);
    put_float(game, object + 0x3E0u, 0.3f);
    put_float(game, object + 0x4u, 1.0f);
    put_float(game, object + 0xCu, 400.0f);
    put_float(game, object + 0x3ECu, 0.2f);
    put_float(game, object + 0x3F4u, 0.2f);
    put_float(game, object + 0x3F0u, 0.2f);
    return 1u;
}

// Fills the owner's record (+0x58) from a name string "prefix:middle%suffix", unless bit 0 of the record's +0x26 is set:
// stores the displayed text(s), two values from owner+0x60 and the kind byte. Returns that bit.
GT_FUNCTION(0x0887DF4Cu, func_0887DF4C, Void, (Game &game, u32 owner, u32 text)) {
    const u32 slot = owner + 0x58u;
    Frame frame(game, 0x230u);
    if ((u16_at(game, word(game, slot) + 0x26u) & 1u) == 0u) {
        const u32 prefix = frame.at(0x0u);
        const u32 suffix = frame.at(0x20u);
        const u32 middle = frame.at(0x40u);
        put8(game, middle, 0u);
        put8(game, suffix, 0u);
        put8(game, prefix, 0u);
        u32 middle_start = 0u;
        u32 middle_length = 0u;
        s32 character = s8_at(game, text);
        if (character != 0) {
            s32 colon = -1;
            s32 percent = -1;
            u32 length = 0u;
            do {
                if (character == ':') colon = signed_of(length);
                else if (character == '%') percent = signed_of(length);
                ++length;
                character = s8_at(game, text + length);
            } while (character != 0);
            if (colon >= 0) {
                gt_libc_memcpy(game, prefix, text, static_cast<u32>(colon));
                middle_start = static_cast<u32>(colon) + 1u;
                put8(game, prefix + static_cast<u32>(colon), 0u);
            }
            middle_length = length - middle_start;
            if (percent >= 0) {
                const u32 suffix_length = length - static_cast<u32>(percent) - 1u;
                gt_libc_memcpy(game, suffix, text + static_cast<u32>(percent) + 1u, suffix_length);
                middle_length = static_cast<u32>(percent) - middle_start;
                put8(game, suffix + suffix_length, 0u);
            }
        }
        gt_libc_memcpy(game, middle, text + middle_start, middle_length);
        put8(game, middle + middle_length, 0u);

        u32 name = text;
        u32 second_name = 0u;
        if (gt_libc_strcmp(game, prefix, 0x08CA0338u) == 0u) {
            name = frame.at(0x100u);
            gt_libc_sprintf(game, name, 0x08CA0340u, middle);
            if (func_0886AF64(game, word(game, owner + 0x60u)) != 0u) {
                const u32 buffer = frame.at(0x180u);
                gt_libc_sprintf(game, buffer, 0x08CA0354u, middle);
                second_name = buffer;
            }
        }

        const u32 flagged = word(game, slot);
        put(game, flagged + 0x24u, word(game, flagged + 0x24u) | 0x10000u);
        const u32 first_target = word(game, slot);
        const u32 first_value = func_0886B0A4(game, word(game, owner + 0x60u));
        put(game, first_target + 0x8u, first_value);
        const u32 second_target = word(game, slot);
        const u32 second_value = func_0886B0C8(game, word(game, owner + 0x60u));
        put(game, second_target + 0x4u, second_value);

        const u32 record = word(game, slot);
        if (second_name != 0u) {
            put8(game, record + 0x24u, 2u);
            const u32 second_length = gt_libc_strlen(game, second_name);
            func_08B945C4(game, record + 0xCu, second_name, second_length);
            const u32 name_length = gt_libc_strlen(game, name);
            func_08B945C4(game, record + 0x10u, name, name_length);
        } else {
            put8(game, record + 0x24u, 1u);
            const u32 name_length = gt_libc_strlen(game, name);
            func_08B945C4(game, record + 0xCu, name, name_length);
        }
        func_08BA42D0(game, slot);
        func_0886BC14(game, word(game, owner + 0x60u));
    }
}

// Destructor: stamps vtable 0x08CC1058, releases the member at +0x70 through the allocator at +0x74, then runs the
// base destructors.
GT_FUNCTION(0x0887E360u, func_0887E360, Void, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        put(game, object, 0x08CC1058u);
        const u32 allocator = word(game, object + 0x74u);
        if (allocator != 0u) {
            call_virtual(game, allocator, 0u, {allocator, word(game, object + 0x70u)});
            put(game, object + 0x74u, 0u);
            put(game, object + 0x70u, 0u);
        }
        func_0886A858(game, object);
    }
    func_08B64654(game, object);
}

// Constructor: vtable 0x08CC10C8, a new 0x14-byte member at +0x70 and at +0x74 the address of a static table that is set
// up on first use.
GT_FUNCTION(0x0887EB44u, func_0887EB44, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    constexpr u32 guard = 0x08D75DE8u;
    constexpr u32 table = 0x08D75DF0u;
    {
        Frame frame(game, 0x20u);
        func_0886AD04(game, object, a1, a2);
        put(game, object, 0x08CC10C8u);
        const u32 member = static_cast<u32>(func_08B62344(game, 0x14u));
        func_08881248(game, member);
        put(game, object + 0x70u, member);
        if (s8_at(game, guard) == 0) {
            if (static_cast<u32>(func_08B6441C(game, guard)) != 0u) {
                put(game, table, 0x08CC1100u);
                func_08B64494(game, guard);
            }
        }
    }
    const u32 member = word(game, object + 0x70u);
    put(game, object + 0x74u, table);
    func_0886AAA4(game, object, member);
}

// Constructor: two vtables (+0, +0x70), a new 0x54-byte block of four members at +0x74, the address of a lazily set up
// static at +0x78, then registers the members at +0x3C, +0 and +0x28 of the block with 0x0886AAA4.
GT_FUNCTION(0x0887F4FCu, func_0887F4FC, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    constexpr u32 guard = 0x08D75DF8u;
    constexpr u32 holder = 0x08D75E00u;
    {
        Frame frame(game, 0x20u);
        func_0886AD04(game, object, a1, a2);
        put(game, object, 0x08CC1130u);
        put(game, object + 0x70u, 0x08CC116Cu);
        const u32 block = static_cast<u32>(func_08B62344(game, 0x54u));
        func_08884420(game, block);
        func_0886FC04(game, block + 0x14u);
        func_088710DC(game, block + 0x28u);
        func_08884AC8(game, block + 0x3Cu);
        put(game, object + 0x74u, block);
        if (s8_at(game, guard) == 0) {
            if (static_cast<u32>(func_08B6441C(game, guard)) != 0u) {
                put(game, holder, 0x08CC1198u);
                func_08B64494(game, guard);
            }
        }
        const u32 last_member = word(game, object + 0x74u);
        put(game, object + 0x78u, holder);
        func_0886AAA4(game, object, last_member + 0x3Cu);
        func_0886AAA4(game, object, word(game, object + 0x74u));
    }
    func_0886AAA4(game, object, word(game, object + 0x74u) + 0x28u);
}

// Hands (name, number) to the list at +0x50 of the object's block (+0x74), registering the list first if 0x0886A9A0(object, 5)
// says it is not. Returns 1 on success, otherwise calls 0x0886AA0C(object, 5) and returns 0.
GT_FUNCTION(0x0887F7E8u, func_0887F7E8, Void, (Game &game, u32 object, u32 name, u32 number)) {
    Frame frame(game, 0x10u);
    if (func_0886A9A0(game, object, 5u) == 0u) {
        func_0886AAA4(game, object, word(game, object + 0x74u) + 0x50u);
    }
    if (func_0886F874(game) == 0u) {
        func_0886AA0C(game, object, 5u);
    }
}

// Update: passes the time step (f12) to the member at +0x64 and to three members of the block at +0x74, then ends with a
// second call on the +0x64 member.
GT_FUNCTION(0x0887F9E0u, func_0887F9E0, Word, (Game &game, u32 object, float step)) {
    {
        Frame frame(game, 0x20u);
        func_0887C5A4(game, object + 0x64u);
        func_0886F82C(game);
        func_08885B50(game, word(game, object + 0x74u) + 0x4u, step);
        func_0886F86C(game);
    }
    return func_0887C5A4(game, object + 0x64u);
}

// Destructor: unregisters entries 5, 2, 4, 6 and 3, releases the member at +0x74 through the allocator at +0x78, then
// runs the base destructor.
GT_FUNCTION(0x0887FBE0u, func_0887FBE0, Word, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        put(game, object, 0x08CC11C8u);
        put(game, object + 0x70u, 0x08CC1204u);
        for (const u32 entry : {5u, 2u, 4u, 6u, 3u}) func_0886AA0C(game, object, entry);
        const u32 allocator = word(game, object + 0x78u);
        if (allocator != 0u) {
            call_virtual(game, allocator, 0u, {allocator, word(game, object + 0x74u)});
            put(game, object + 0x78u, 0u);
            put(game, object + 0x74u, 0u);
        }
        put(game, object + 0x70u, 0x08CC1180u);
    }
    return func_0886A858(game, object);
}

// Reads one tagged chunk (data node `node`) for `owner`: 'ITMF' creates the owner's item from a value and a name if it
// has none; 'RESF' adds a named entry, with or without an integer, according to its kind string.
GT_FUNCTION(0x0887FC90u, func_0887FC90, Void, (Game &game, u32 owner, u32 node)) {
    constexpr u32 tag_itmf = 0x49544D46u;
    constexpr u32 tag_resf = 0x52455346u;
    Frame frame(game, 0x40u);
    const u32 payload = frame.at(0x18u);
    const u32 name = frame.at(0x1Cu);
    func_08AC26D4(game, payload, 0u);
    const u32 tag = func_08AC2690(game, node);
    if (tag == tag_itmf) {
        const u32 value = read_child_string_026(game.rt, game.ctx, frame.at(0x8u), node, 0u);
        const u32 label = read_child_string_026(game.rt, game.ctx, frame.at(0x4u), node, 1u);
        if (value != 0u && label != 0u) {
            const u32 slot = word(game, owner + 0x74u);
            const u32 current = word(game, slot);
            if (current == 0u) {
                const u32 context = word(game, owner + 0x1Cu);
                const u32 item = static_cast<u32>(func_08B62344(game, 0x78u));
                func_0887E880(game, item, 0u, context);
                put(game, slot, item);
                const u32 holder = word(game, owner + 0x74u);
                if (word(game, holder) != 0u) {
                    func_0886C798(game, name, word(game, owner + 0x1Cu), label);
                    func_0887E270(game);
                    func_0887E260(game);
                    release_name_026(game.rt, game.ctx, name, frame.at(0x0u));
                }
            }
        }
    } else if (tag == tag_resf) {
        const u32 kind = read_child_string_026(game.rt, game.ctx, frame.at(0x14u), node, 0u);
        const u32 handle = frame.at(0x10u);
        func_08AC2730(game, handle, node, 2u);
        const u32 child = word(game, handle);
        put(game, payload, child);
        func_08AC26DC(game);
        if (kind != 0u) {
            if (static_cast<u32>(func_08B7B8C4(game, kind, 0x08CA03B8u)) == 0u) {
                func_08884720(game, word(game, owner + 0x74u) + 0x28u);
                const u32 context = word(game, owner + 0x1Cu);
                const u32 string = func_08AC2900(game, payload);
                func_0886C798(game, name, context, string);
                func_0887F7C8(game, owner, word(game, name));
                release_name_026(game.rt, game.ctx, name, frame.at(0x2u));
            } else if (static_cast<u32>(func_08B7B8C4(game, kind, 0x08CA03BCu)) == 0u) {
                const u32 context = word(game, owner + 0x1Cu);
                const u32 string = func_08AC2900(game, payload);
                func_0886C798(game, name, context, string);
                const u32 extra = frame.at(0xCu);
                const u32 entry_name = word(game, name);
                func_08AC2730(game, extra, node, 1u);
                const u32 number = func_08AC28B8(game, extra);
                func_0887F7E8(game, owner, entry_name, number);
                func_08AC26DC(game);
                release_name_026(game.rt, game.ctx, name, frame.at(0x1u));
            } else if (static_cast<u32>(func_08B7B8C4(game, kind, 0x08CA03C0u)) != 0u) {
                func_08B7B8C4(game, kind, 0x08CA03C4u);
            }
        }
    }
    func_08AC26DC(game);
}

} // namespace gt::game
