// Functions from 08B90000 on, in address order.
#include "gt/functions/0886.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08B907C4u, func_08B907C4, Void, (Game &game, u32 base)) {
    for (u32 offset = 0u; offset <= 0x28u; offset += 4u) put(game, base + offset, 0u);
}

GT_FUNCTION(0x08B90D88u, func_08B90D88, Word, (Game &game, u32)) {
    return func_088668F0(game);
}

GT_FUNCTION(0x08B90D90u, func_08B90D90, Void, (Game &game, u32)) {
    func_088668F8(game);
}

GT_FUNCTION(0x08B90D98u, func_08B90D98, Void, (Game &game, u32)) {
    func_08866900(game);
}

GT_FUNCTION(0x08B90DA0u, func_08B90DA0, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x8u;
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08B90E48u, func_08B90E48, Void, (Game &game, u32 a0)) {
    func_08B90E50(game, a0 - 0x64u);
}

// Destructor of a large object, entered through the adjustor thunk of its base at +0x64: stores each member's base vtable,
// drops the shared holders, gives the owned buffers back to their allocators and runs the member and base destructors.
GT_FUNCTION(0x08B90E50u, func_08B90E50, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    // A {data, owner} pair: the owner's first virtual gives the data back.
    const auto free_owned = [&](u32 slot) {
        const u32 owner = word(game, slot + 4u);
        if (owner == 0u) return;
        call_pointer(game, word(game, word(game, owner)), {owner, word(game, slot)});
        put(game, slot + 4u, 0u);
        put(game, slot, 0u);
    };
    // A vector's storage, after its allocator has seen the range.
    const auto delete_block = [&](u32 block) {
        if (block != 0u) gt_libc_free(game, block);
    };

    const u32 first_begin = word(game, self + 0x4270u);
    const u32 first_end = word(game, self + 0x4274u);
    put(game, self, 0x08CBF5E8u);
    put(game, self + 0x64u, 0x08CBF654u);
    func_08B90DB0(game, self + 0x4270u, first_begin, first_end);
    func_08B90DB0(game, self + 0x427Cu, word(game, self + 0x427Cu), word(game, self + 0x4280u));

    const u32 last_holder = word(game, self + 0x469Cu);
    put(game, self + 0x4658u, 0x08CC6850u);
    release_block(game, last_holder);
    put(game, self + 0x4658u, 0x08CC6838u);
    const u32 member_4658 = self + 0x4658u;
    func_08B28DC4(game, member_4658 + 0x18u);
    release_block(game, word(game, member_4658 + 0x10u));
    release_block(game, word(game, member_4658 + 0x8u));

    func_08B8ECAC(game, word(game, self + 0x45DCu), word(game, self + 0x45E0u), frame.at(7u));
    delete_block(word(game, self + 0x45DCu));
    put(game, self + 0x45D4u, 0x08CBF368u);
    func_088F2078(game, self + 0x45C4u);
    put(game, self + 0x45B4u, 0x08CC3F08u);
    free_owned(self + 0x45BCu);
    put(game, self + 0x45A4u, 0x08CC3BF8u);
    put(game, self + 0x45B4u, 0x08CBF518u);
    free_owned(self + 0x45ACu);

    put(game, self + 0x45A4u, 0x08CBF518u);
    const u32 member_458c = self + 0x458Cu;
    put(game, member_458c + 0x8u, 0x08CC4250u);
    put(game, member_458c + 0xCu, 0x08CC4264u);
    const u32 holder_45a0 = word(game, self + 0x45A0u);
    put(game, self + 0x458Cu, 0x08CC4200u);
    release_block(game, holder_45a0);
    put(game, self + 0x458Cu, 0x08CBF518u);
    put(game, member_458c + 0xCu, 0x08CBF560u);
    put(game, member_458c + 0x8u, 0x08CBF548u);
    free_owned(self + 0x4584u);

    const u32 holder_4578 = word(game, self + 0x4578u);
    put(game, self + 0x455Cu, 0x08CC18E0u);
    release_block(game, holder_4578);
    const u32 member_455c = self + 0x455Cu;
    func_08B8E5D8(game, word(game, member_455c + 0x8u), word(game, member_455c + 0xCu), frame.at(6u));
    delete_block(word(game, member_455c + 0x8u));

    put(game, self + 0x455Cu, 0x08CBF518u);
    put(game, self + 0x4558u, 0x08CBF500u);
    const u32 begin_4544 = word(game, self + 0x4544u);
    put(game, self + 0x4554u, 0x08CBF4D0u);
    const u32 end_4544 = word(game, self + 0x4548u);
    put(game, self + 0x4538u, 0x08CC1950u);
    put(game, self + 0x4540u, 0x08CC198Cu);
    func_08B8E594(game, begin_4544, end_4544, frame.at(5u));
    delete_block(word(game, self + 0x4544u));

    const u32 begin_4528 = word(game, self + 0x4528u);
    put(game, self + 0x4540u, 0x08CBF578u);
    const u32 end_4528 = word(game, self + 0x452Cu);
    put(game, self + 0x4538u, 0x08CBF518u);
    put(game, self + 0x4534u, 0x08CBF4A0u);
    put(game, self + 0x4524u, 0x08CD70F8u);
    func_08B8E4D0(game, begin_4528, end_4528);
    delete_block(word(game, self + 0x4528u));

    put(game, self + 0x4524u, 0x08CD7118u);
    func_0890F10C(game, self + 0x4518u);
    const u32 member_4508 = self + 0x4508u;
    release_block(game, word(game, self + 0x4514u));
    release_block(game, word(game, member_4508 + 0x4u));

    func_08B8FE44(game, word(game, self + 0x44FCu), word(game, self + 0x4500u), frame.at(3u));
    delete_block(word(game, self + 0x44FCu));
    const u32 member_44ec = self + 0x44ECu;
    const u32 member_44dc = self + 0x44DCu;
    release_block(game, word(game, self + 0x44F8u));
    release_block(game, word(game, member_44ec + 0x4u));
    release_block(game, word(game, member_44dc + 0xCu));
    release_block(game, word(game, member_44dc + 0x4u));
    const u32 member_44cc = self + 0x44CCu;
    release_block(game, word(game, self + 0x44D8u));
    release_block(game, word(game, member_44cc + 0x4u));
    const u32 member_44bc = self + 0x44BCu;
    release_block(game, word(game, self + 0x44C8u));
    release_block(game, word(game, member_44bc + 0x4u));
    const u32 member_44a0 = self + 0x44A0u;
    const u32 member_44ac = self + 0x44ACu;
    release_block(game, word(game, self + 0x44B8u));
    release_block(game, word(game, member_44ac + 0x4u));

    func_08B8FE44(game, word(game, member_44a0), word(game, member_44a0 + 0x4u), frame.at(2u));
    delete_block(word(game, member_44a0));
    const u32 member_4490 = self + 0x4490u;
    release_block(game, word(game, self + 0x449Cu));
    release_block(game, word(game, member_4490 + 0x4u));

    func_08B8E584(game, word(game, self + 0x427Cu), word(game, self + 0x4280u));
    delete_block(word(game, self + 0x427Cu));
    func_08B8E584(game, word(game, self + 0x4270u), word(game, self + 0x4274u));
    delete_block(word(game, self + 0x4270u));

    func_08866398(game);
    const u32 pairs = self + 0x3FECu;
    if (pairs != 0u) {
        for (u32 slot = self + 0x400Cu; slot != pairs;) {
            slot -= 8u;
            free_owned(slot);
        }
    }
    free_owned(self + 0x3FE4u);
    free_owned(self + 0x3FDCu);
    func_08893CC0(game, self + 0x3F90u);
    func_08894028(game, self + 0x3F88u);
    free_owned(self + 0x3F80u);
    func_08865EE4(game, self + 0x3F58u);
    free_owned(self + 0x600u);
    func_08918998(game, self + 0x5CCu);

    u32 element = self + 0x340u;
    const u32 elements = self + 0xD8u;
    func_08B22540(game, element);
    if (elements != 0u) {
        while (element != elements) {
            element -= 0x268u;
            call_pointer(game, word(game, word(game, element)), {element});
        }
    }
    func_08B22AF0(game, self + 0xA0u);
    put(game, self + 0x64u, 0x08CBF428u);
    func_08ACFFC4(game, self);
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08B91AE8u, func_08B91AE8, Void, (Game &game, u32 a0)) {
    func_08B91AF0(game, a0 - 0x64u);
}

// Deleting-style destructor reached through a secondary base (this = a0 - 0x64): releases the reference-counted
// members, hands the owned buffers back and destroys the sub-objects in reverse order of construction.
GT_FUNCTION(0x08B91AF0u, func_08B91AF0, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x30);

    // Drops a shared control block: strong count at +4, weak count at +8, virtual hooks at +8 and +0xC.
    const auto release = [&](u32 block) {
        if (block == 0) return;
        const u32 strong = word(game, block + 4u);
        put(game, block + 4u, strong - 1u);
        if (strong != 1u) return;
        call_pointer(game, word(game, word(game, block) + 8u), {block});
        const u32 weak = word(game, block + 8u);
        put(game, block + 8u, weak - 1u);
        if (weak != 1u) return;
        call_pointer(game, word(game, word(game, block) + 0xCu), {block});
    };
    // Returns the {data, deleter} pair_value at `pair_value` through the deleter's first virtual and clears it.
    const auto drop = [&](u32 pair_value) {
        const u32 deleter = word(game, pair_value + 4u);
        if (deleter == 0) return;
        call_pointer(game, word(game, word(game, deleter)), {deleter, word(game, pair_value)});
        put(game, pair_value + 4u, 0);
        put(game, pair_value, 0);
    };
    const auto free_if_set = [&](u32 buffer) {
        if (buffer != 0) gt_libc_free(game, buffer);
    };

    const u32 first_a = word(game, self + 0x4270u);
    const u32 last_a = word(game, self + 0x4274u);
    put(game, self, 0x08CBF5E8u);
    put(game, self + 0x64u, 0x08CBF654u);
    func_08B90DB0(game, self + 0x4270u, first_a, last_a);
    const u32 first_b = word(game, self + 0x427Cu);
    const u32 last_b = word(game, self + 0x4280u);
    func_08B90DB0(game, self + 0x427Cu, first_b, last_b);

    const u32 block_469c = word(game, self + 0x469Cu);
    put(game, self + 0x4658u, 0x08CC6850u);
    release(block_469c);
    put(game, self + 0x4658u, 0x08CC6838u);
    func_08B28DC4(game, self + 0x4670u);
    release(word(game, self + 0x4668u));
    release(word(game, self + 0x4660u));

    func_08B8ECAC(game, word(game, self + 0x45DCu), word(game, self + 0x45E0u), frame.at(7));
    free_if_set(word(game, self + 0x45DCu));
    put(game, self + 0x45D4u, 0x08CBF368u);
    func_088F2078(game, self + 0x45C4u);

    put(game, self + 0x45B4u, 0x08CC3F08u);
    drop(self + 0x45BCu);
    put(game, self + 0x45A4u, 0x08CC3BF8u);
    put(game, self + 0x45B4u, 0x08CBF518u);
    drop(self + 0x45ACu);

    put(game, self + 0x45A4u, 0x08CBF518u);
    put(game, self + 0x4594u, 0x08CC4250u);
    put(game, self + 0x4598u, 0x08CC4264u);
    const u32 block_45a0 = word(game, self + 0x45A0u);
    put(game, self + 0x458Cu, 0x08CC4200u);
    release(block_45a0);
    put(game, self + 0x458Cu, 0x08CBF518u);
    put(game, self + 0x4598u, 0x08CBF560u);
    put(game, self + 0x4594u, 0x08CBF548u);
    drop(self + 0x4584u);

    const u32 block_4578 = word(game, self + 0x4578u);
    put(game, self + 0x455Cu, 0x08CC18E0u);
    release(block_4578);
    func_08B8E5D8(game, word(game, self + 0x4564u), word(game, self + 0x4568u), frame.at(6));
    free_if_set(word(game, self + 0x4564u));
    put(game, self + 0x455Cu, 0x08CBF518u);

    put(game, self + 0x4558u, 0x08CBF500u);
    const u32 first_c = word(game, self + 0x4544u);
    put(game, self + 0x4554u, 0x08CBF4D0u);
    const u32 last_c = word(game, self + 0x4548u);
    put(game, self + 0x4538u, 0x08CC1950u);
    put(game, self + 0x4540u, 0x08CC198Cu);
    func_08B8E594(game, first_c, last_c, frame.at(5));
    free_if_set(word(game, self + 0x4544u));

    const u32 first_d = word(game, self + 0x4528u);
    put(game, self + 0x4540u, 0x08CBF578u);
    const u32 last_d = word(game, self + 0x452Cu);
    put(game, self + 0x4538u, 0x08CBF518u);
    put(game, self + 0x4534u, 0x08CBF4A0u);
    put(game, self + 0x4524u, 0x08CD70F8u);
    func_08B8E4D0(game, first_d, last_d);
    free_if_set(word(game, self + 0x4528u));
    put(game, self + 0x4524u, 0x08CD7118u);

    func_0890F10C(game, self + 0x4518u);
    release(word(game, self + 0x4514u));
    release(word(game, self + 0x450Cu));

    func_08B8FE44(game, word(game, self + 0x44FCu), word(game, self + 0x4500u), frame.at(3));
    free_if_set(word(game, self + 0x44FCu));
    release(word(game, self + 0x44F8u));
    release(word(game, self + 0x44F0u));
    release(word(game, self + 0x44E8u));
    release(word(game, self + 0x44E0u));
    release(word(game, self + 0x44D8u));
    release(word(game, self + 0x44D0u));
    release(word(game, self + 0x44C8u));
    release(word(game, self + 0x44C0u));
    release(word(game, self + 0x44B8u));
    release(word(game, self + 0x44B0u));

    func_08B8FE44(game, word(game, self + 0x44A0u), word(game, self + 0x44A4u), frame.at(2));
    free_if_set(word(game, self + 0x44A0u));
    release(word(game, self + 0x449Cu));
    release(word(game, self + 0x4494u));

    func_08B8E584(game, word(game, self + 0x427Cu), word(game, self + 0x4280u));
    free_if_set(word(game, self + 0x427Cu));
    func_08B8E584(game, word(game, self + 0x4270u), word(game, self + 0x4274u));
    free_if_set(word(game, self + 0x4270u));

    func_08866398(game);
    const u32 entries = self + 0x3FECu;
    if (entries != 0) {
        for (u32 entry = self + 0x400Cu; entry != entries;) {
            entry -= 8u;
            const u32 deleter = word(game, entry + 4u);
            if (deleter == 0) continue;
            call_pointer(game, word(game, word(game, deleter)), {deleter, word(game, entry)});
            put(game, entry + 4u, 0);
            put(game, entry, 0);
        }
    }
    drop(self + 0x3FE4u);
    drop(self + 0x3FDCu);

    func_08893CC0(game, self + 0x3F90u);
    func_08894028(game, self + 0x3F88u);
    drop(self + 0x3F80u);
    func_08865EE4(game, self + 0x3F58u);
    drop(self + 0x600u);
    func_08918998(game, self + 0x5CCu);

    func_08B22540(game, self + 0x340u);
    const u32 array = self + 0xD8u;
    if (array != 0) {
        for (u32 element = self + 0x340u; element != array;) {
            element -= 0x268u;
            call_pointer(game, word(game, word(game, element)), {element});
        }
    }
    func_08B22AF0(game, self + 0xA0u);
    put(game, self + 0x64u, 0x08CBF428u);
    func_08ACFFC4(game, self);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B92974u, func_08B92974, Void, (Game &game, u32 dest, u32 end, u32 source)) {
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    while (dest != end) {
        answer = word(game, source);
        kept_v1 = word(game, source + 4u);
        put(game, dest, answer);
        put(game, dest + 4u, kept_v1);
        dest += 8u;
    }
}

// 0x08B92B58: copies 8-byte elements from [a0, a1) to a2, skipping a null destination; v0 = a2 + (a1 - a0).
GT_FUNCTION(0x08B92B58u, func_08B92B58, Word, (Game &game, u32 src, u32 end, u32 dst)) {
    while (src != end) {
        const u32 next = src + 8u;
        if (dst != 0u) {
            const u32 high = word(game, src + 4u);
            const u32 low = word(game, src);
            put(game, dst + 4u, high);
            put(game, dst, low);
        }
        src = next;
        dst += 8u;
    }
    return dst;
}

// 0x08B92BC0: same 8-byte copy as 0x08B92B58 (from [a0, a1) to a2, null destination skipped).
GT_FUNCTION(0x08B92BC0u, func_08B92BC0, Void, (Game &game, u32 src, u32 end, u32 dst)) {
    while (src != end) {
        const u32 next = src + 8u;
        if (dst != 0u) {
            const u32 high = word(game, src + 4u);
            const u32 low = word(game, src);
            put(game, dst + 4u, high);
            put(game, dst, low);
        }
        src = next;
        dst += 8u;
    }
}

GT_FUNCTION(0x08B934E0u, func_08B934E0, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    {
        if (u8_at(game, 0x08D750F0u) == 0u && static_cast<u32>(func_08B6441C(game, 0x08D750F0u)) != 0u) {
            put(game, 0x08D752A8u + 8u, 0x08CBF670u);
            put(game, 0x08D752A8u + 4u, 0x08D752B4u);
            put(game, 0x08D752A8u, 0u);
            func_08B64494(game, 0x08D750F0u);
        }
        return 0x08D752A8u;
    }
}

GT_FUNCTION(0x08B93554u, func_08B93554, Void, (Game &game, u32 a0)) {
    gt_libc_free(game, a0);
}

GT_FUNCTION(0x08B93888u, func_08B93888, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBF6E8u);
    return 0x08CBF6E8u;
}

GT_FUNCTION(0x08B93898u, func_08B93898, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBF6E8u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B938A8u, func_08B938A8, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBF6E8u);
    return 0x08CBF6E8u;
}

GT_FUNCTION(0x08B938B8u, func_08B938B8, Void, (Game &)) {
}

GT_FUNCTION(0x08B938C0u, func_08B938C0, Void, (Game &)) {
}

GT_FUNCTION(0x08B938C8u, func_08B938C8, Void, (Game &)) {
}

GT_FUNCTION(0x08B938D0u, func_08B938D0, Void, (Game &)) {
}

GT_FUNCTION(0x08B938D8u, func_08B938D8, Void, (Game &)) {
}

GT_FUNCTION(0x08B938E0u, func_08B938E0, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBF6A8u);
    return 0x08CBF6A8u;
}

GT_FUNCTION(0x08B938F0u, func_08B938F0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBF6A8u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B93978u, func_08B93978, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBF6E8u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B93988u, func_08B93988, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBF6A8u);
    return 0x08CBF6A8u;
}

GT_FUNCTION(0x08B93998u, func_08B93998, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBF6A8u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B939ECu, func_08B939EC, Void, (Game &)) {
}

GT_FUNCTION(0x08B939F4u, func_08B939F4, Void, (Game &)) {
}

GT_FUNCTION(0x08B939FCu, func_08B939FC, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B93A04u, func_08B93A04, Void, (Game &)) {
}

GT_FUNCTION(0x08B93A0Cu, func_08B93A0C, Void, (Game &)) {
}

GT_FUNCTION(0x08B93A14u, func_08B93A14, Void, (Game &)) {
}

GT_FUNCTION(0x08B93A1Cu, func_08B93A1C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B93A24u, func_08B93A24, Void, (Game &game, u32 a0, u32 a1)) {
    func_08B1FD24(game, a0, a1);
}

GT_FUNCTION(0x08B93A2Cu, func_08B93A2C, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBF758u);
    return func_08B1FD74(game, self);
}

GT_FUNCTION(0x08B93A3Cu, func_08B93A3C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBF758u);
    {
        Frame frame(game, 0x10u);
        func_08B1FD74(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B93A70u, func_08B93A70, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08B1FD44(game, self);
    put(game, self, 0x08CBF758u);
}

GT_FUNCTION(0x08B93AA0u, func_08B93AA0, Void, (Game &game, u32 a0, u32 a1)) {
    func_0886BD50(game, a0, a1);
}

GT_FUNCTION(0x08B93AA8u, func_08B93AA8, Word, (Game &game, u32 a0, u32 a1)) {
    return func_0886BA50(game, a0, a1);
}

// 0x08B93AB0: signed binary-tree lookup: walks the tree at a0+8 comparing the node key at +0x10 with [a1];
// v0 = the last node it moved left from, or 0 when the tree is empty.
GT_FUNCTION(0x08B93AB0u, func_08B93AB0, Word, (Game &game, u32 a0, u32 a1)) {
    u32 node = word(game, a0 + 8u);
    u32 result = a0 + 4u;
    if (node != 0u) {
        const u32 key = word(game, a1);
        for (;;) {
            if (static_cast<s32>(word(game, node + 0x10u)) < static_cast<s32>(key)) {
                node = word(game, node + 0xCu);
            } else {
                result = node;
                node = word(game, node + 8u);
            }
            if (node == 0u) break;
        }
    }
    return result;
}

// 0x08B93AE8 (a0 = a tree header, a1 = a pointer to the key): the lower-bound walk of a binary tree (the key at node + 0x10,
// children at +8 and +0xC) and the address of the first node not below the key (a0 + 4 when the tree is empty). v0 = that.
GT_FUNCTION(0x08B93AE8u, func_08B93AE8, Word, (Game &game, u32 self, u32 a1)) {
    u32 position = self + 4u;
    u32 node = word(game, self + 8u);
    if (node != 0u) {
        const s32 key = static_cast<s32>(word(game, a1));
        while (node != 0u) {
            if (static_cast<s32>(word(game, node + 0x10u)) < key) {
                node = word(game, node + 0xCu);
            } else {
                position = node;
                node = word(game, node + 8u);
            }
        }
    }
    return position;
}

// func_08B93CD8(out, s, n): as func_08B85EB8 with func_08B93C20: out = func_08B93C20(s, end, n, s), end = s + func_08B35F60(s, -1) or -1 for a null
// s. Branches the routes do not take (checked against the asm by hand, reading the branch targets): a null string (end = -1).
GT_FUNCTION(0x08B93CD8u, func_08B93CD8, Void, (Game &game, u32 out, u32 s, u32 n)) {
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    u32 end = 0xFFFFFFFFu;
    if (s != 0u) end = s + gt_libc_strlen(game, s);
    answer = func_08B93C20(game, s, end);
    put(game, out, answer);
}

// func_08B93D3C(tree, node) / func_08C1CC2C(tree, node): see erase_tree (each calls itself).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a null node (returns at once, v0 untouched).
GT_FUNCTION(0x08B93D3Cu, func_08B93D3C, Void, (Game &game, u32 tree, u32 node)) {
    if (node == 0u) return;
    Frame frame(game, 0x10u);
    do {
        (void)func_08B93D3C(game, tree, word(game, node + 0xCu));
        const u32 next = word(game, node + 8u);
        gt_libc_free(game, node);
        node = next;
    } while (node != 0u);
}

} // namespace gt::game
