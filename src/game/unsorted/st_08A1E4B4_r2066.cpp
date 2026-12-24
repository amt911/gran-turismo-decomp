// Structured rewrites of functions from 08A1E4B4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A1E4B4_r2066 {

using namespace gt::game::structured;

namespace {

// Releases a reference-counted string (`data` points at its characters, the header is 0xC bytes before them); the shared
// empty string is left alone, with its address left in v0.
static void release_string_r2066(Runtime &rt, AllegrexContext &ctx, u32 data, u32 allocator) {
    const u32 header = data - 0xCu;
    if (header == 0x08D74FD0u) {
        give(ctx, 0x08D74FD0u);
        return;
    }
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, allocator});
    }
}

} // namespace

// Script builtin (first, result holder, key, argument count, argument objects): below 4 arguments the result is the integer 0xD;
// otherwise 0x08A1CECC gets the catalog of `key` and the converted arguments (the sixth is a list of names), and result is a pair.
void func_08A1E4B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 key = argument(ctx, 2);
    const s32 count = signed_of(argument(ctx, 3));
    const u32 objects = argument(ctx, 4);
    GuestFrame frame(ctx, 0x90u);
    const u32 holder = frame.at(0x18u);
    call(rt, ctx, 0x08A98C1Cu, {holder, 2u});
    if (count < 4) {
        const u32 status = frame.at(4u);
        call(rt, ctx, guest::new_integer_object, {status, 0xDu});
        if (out != status) call(rt, ctx, guest::holder_reset, {out, word(rt, status)});
        call(rt, ctx, guest::holder_destroy, {status});
        call(rt, ctx, guest::holder_destroy, {holder});
        return;
    }

    const u32 source_holder = frame.at(0x14u);
    call(rt, ctx, 0x08A1D50Cu, {source_holder, key});
    const u32 source = word(rt, source_holder);
    if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CAA370u});
    const u32 catalog = call(rt, ctx, 0x08A1CB14u, {source});
    put(rt, frame.at(0x54u), catalog);
    call(rt, ctx, guest::holder_destroy, {source_holder});

    // The first three arguments as strings, at sp+0x1C, +0x20 and +0x24.
    for (u32 i = 0u; i < 3u; ++i) {
        const u32 object = word(rt, objects + i * 4u);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAA324u});
        call_virtual(rt, ctx, object, 0xCu, {frame.at(0x1Cu + i * 4u), object});
    }
    const u32 switch_object = word(rt, objects + 0xCu);
    if (switch_object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAA324u});
    const u32 flag = call_virtual(rt, ctx, switch_object, 0x3Cu, {switch_object}) != 0u ? 1u : 0u;

    // The record at sp+0x30: the three strings and two values of the fifth argument.
    const u32 record = frame.at(0x30u);
    const u32 name0 = word(rt, frame.at(0x1Cu));
    u32 fifth = word(rt, objects + 0x10u);
    put(rt, record, name0);
    const u32 name2 = word(rt, frame.at(0x24u));
    const u32 name1 = word(rt, frame.at(0x20u));
    put(rt, record + 8u, name2);
    put(rt, record + 4u, name1);
    put(rt, frame.at(0x50u), flag);
    if (fifth == 0u) call(rt, ctx, guest::null_object_check, {0x08CAA324u});
    const u32 value_dc = call_virtual(rt, ctx, fifth, 0xDCu, {fifth, 0u});
    fifth = word(rt, objects + 0x10u);
    put(rt, record + 0xCu, value_dc);
    if (fifth == 0u) call(rt, ctx, guest::null_object_check, {0x08CAA324u});
    put(rt, record + 0x10u, call_virtual(rt, ctx, fifth, 0xD8u, {fifth}));

    u32 names = 0u;
    if (count == 6) {
        const u32 array = word(rt, objects + 0x14u);
        if (array != 0u) {
            // Copy every element's string into a block of 20-byte entries, ended by an empty one.
            put(rt, frame.at(0x58u), objects + 0x14u);
            const s32 length = signed_of(call_virtual(rt, ctx, array, 0x7Cu, {array}));
            names = call(rt, ctx, 0x08B6461Cu, {(static_cast<u32>(length) + 1u) * 20u});
            const u32 element_holder = frame.at(0x10u);
            const u32 text_slot = frame.at(0x2Cu);
            for (s32 i = 0; i < length; ++i) {
                const u32 list = word(rt, word(rt, frame.at(0x58u)));
                if (list == 0u) call(rt, ctx, guest::null_object_check, {0x08CAA324u});
                call_virtual(rt, ctx, list, 0x84u, {element_holder, list, static_cast<u32>(i)});
                const u32 element = word(rt, element_holder);
                if (element == 0u) call(rt, ctx, guest::null_object_check, {0x08CAA324u});
                call_virtual(rt, ctx, element, 0xCu, {text_slot, element});
                call(rt, ctx, guest::holder_destroy, {element_holder});
                call(rt, ctx, 0x08B7C830u, {names + static_cast<u32>(i) * 20u, word(rt, text_slot), 0x14u});
                release_string_r2066(rt, ctx, word(rt, text_slot), frame.at(3u));
            }
            put8(rt, names + static_cast<u32>(length) * 20u, 0u);
        }
    }

    const u32 second_out = frame.at(0x28u);
    const u32 main_value = call(rt, ctx, 0x08A1CECCu, {word(rt, frame.at(0x54u)), first, record, names, second_out, word(rt, frame.at(0x50u))});
    put(rt, second_out, 0u);  // the store sits in the jal's delay slot: it runs after the call returns
    call(rt, ctx, 0x08B64654u, {names});

    // The result holder has a pair: the returned value and the one left at sp+0x28.
    u32 target = word(rt, word(rt, holder) + 0x14u);
    const u32 first_box = frame.at(0xCu);
    call(rt, ctx, guest::new_integer_object, {first_box, main_value});
    if (target != first_box) call(rt, ctx, guest::holder_reset, {target, word(rt, first_box)});
    call(rt, ctx, guest::holder_destroy, {first_box});

    const u32 second = word(rt, second_out);
    target = word(rt, word(rt, holder) + 0x14u) + 4u;
    const u32 second_box = frame.at(8u);
    call(rt, ctx, guest::new_integer_object, {second_box, second});
    if (target != second_box) call(rt, ctx, guest::holder_reset, {target, word(rt, second_box)});
    call(rt, ctx, guest::holder_destroy, {second_box});

    if (out != holder) call(rt, ctx, guest::holder_reset, {out, word(rt, holder)});
    release_string_r2066(rt, ctx, word(rt, frame.at(0x24u)), frame.at(2u));
    release_string_r2066(rt, ctx, word(rt, frame.at(0x20u)), frame.at(1u));
    release_string_r2066(rt, ctx, word(rt, frame.at(0x1Cu)), frame.at(0u));
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Looks up in the list at self + 0x2C (self is argument 0): with *source (argument 2) zero through 0x08C1C5E0, otherwise
// through 0x08C1C1A8 with a temporary string, after building a holder from source.
void func_08A430A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x50u);
    const u32 list = self + 0x2Cu;
    const u32 first = word(rt, source);
    if (first == 0u) {
        call(rt, ctx, 0x08C1C5E0u, {list});
        return;
    }
    const u32 text = frame.at(0xCu);
    call(rt, ctx, 0x08B88F44u, {text});
    const u32 holder = frame.at(0x10u);
    call(rt, ctx, 0x08A40C24u, {holder, source});
    call(rt, ctx, 0x08C1C1A8u, {list, text});
    const u32 data = word(rt, text);
    put(rt, frame.at(0x24u), data);
    put(rt, frame.at(0x4u), data);
    put8(rt, frame.at(0x8u), u8_at(rt, frame.at(0x24u)));
    give(ctx, data);
    call(rt, ctx, guest::holder_destroy, {holder});
    const u32 header = data - 0xCu;
    if (header == 0x08D74FD0u) {
        give(ctx, 0x08D74FD0u);
        return;
    }
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
}

// Looks `key` (a1) up in the map at self+8 (0x08C31D6C), inserts a new node when absent or ordered before the node found,
// then hands the word at +4 of the node's value and the holder self+4 to 0x08A71B00; returns the value and releases the key.
void func_08AAAB6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 holder = word(rt, self + 4u);
    if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB30B0u});
    const u32 name = frame.at(4u);
    const u32 map = self + 8u;
    call(rt, ctx, 0x08B85EB8u, {name, key, frame.at(2u)});
    const u32 found = call(rt, ctx, 0x08C31D6Cu, {map, name});

    u32 node = found;
    bool insert = self + 0xCu == found;
    if (!insert) {
        const u32 name_data = word(rt, name);
        const u32 name_length = word(rt, name_data - 0xCu);
        const u32 node_data = word(rt, found + 0x10u);
        const u32 node_length = word(rt, node_data - 0xCu);
        put(rt, frame.at(8u), name_length);
        put(rt, frame.at(0xCu), node_length);
        const u32 shorter = node_length < name_length ? node_length : name_length;
        u32 difference = name_length - node_length;
        const u32 order = call(rt, ctx, 0x08B36170u, {name_data, node_data, shorter});
        if (order != 0u) difference = order;
        if (signed_of(difference) < 0) insert = true;
    }
    if (insert) {
        const u32 entry = frame.at(0x10u);
        call(rt, ctx, 0x08B88F44u, {entry, name});
        node = call(rt, ctx, 0x08C335FCu, {map, found, entry});
        put(rt, frame.at(0x14u), 0u);
        const u32 entry_string = word(rt, entry);
        const u32 entry_rep = entry_string - 0xCu;
        if (entry_rep != 0x08D74FD0u &&
            signed_of(call(rt, ctx, 0x08B60804u, {entry_string - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B8542Cu, {entry_rep, frame.at(1u)});
        }
    }

    const u32 value = word(rt, node + 0x14u);
    call(rt, ctx, 0x08A71B00u, {holder, word(rt, value + 4u)});
    const u32 name_string = word(rt, name);
    const u32 name_rep = name_string - 0xCu;
    if (name_rep != 0x08D74FD0u &&
        signed_of(call(rt, ctx, 0x08B60804u, {name_string - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {name_rep, frame.at(0u)});
    }
}

} // namespace st_08A1E4B4_r2066
} // namespace gt::game

GT_DECOMP(0x08A1E4B4u, gt::game::st_08A1E4B4_r2066::func_08A1E4B4, gt::ReturnKind::Word);
GT_DECOMP(0x08A430A8u, gt::game::st_08A1E4B4_r2066::func_08A430A8, gt::ReturnKind::Word);
GT_DECOMP(0x08AAAB6Cu, gt::game::st_08A1E4B4_r2066::func_08AAAB6C, gt::ReturnKind::Word);
