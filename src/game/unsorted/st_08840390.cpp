// Structured rewrites of functions from 08840390 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08840390 {

using namespace gt::game::structured;

namespace {

// Drops one use of the string whose characters start at `text` and frees it through `scratch` after the last one. The
// shared empty string is left alone, and then v0 is its header.
static void release_string_014(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    if (header == 0x08D74FD0u) {
        give(ctx, header);
        return;
    }
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

// Copies the 15 words (0x3C bytes) of a record.
static void copy_record_014(Runtime &rt, u32 from, u32 to) {
    for (u32 offset = 0u; offset < 0x3Cu; offset += 4u) put(rt, to + offset, word(rt, from + offset));
}

} // namespace

// Builds one entry per tuner into the list of a new table and assigns the table to the holder `object`.
void func_08840390(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x50u);
    const u32 scratch = frame.at(0u), flag = frame.at(1u), name = frame.at(4u), entry = frame.at(8u);
    const u32 count = frame.at(0xCu), table = frame.at(0x10u);
    put(rt, count, 0u);
    u32 cursor = call(rt, ctx, guest::get_tuner_size, {count});
    call(rt, ctx, 0x08A98C1Cu, {table, word(rt, count)});
    if (word(rt, count) != 0u) {
        u32 index = 0u;
        do {
            const u32 id = word(rt, cursor);
            cursor += 8u;
            const u32 record = call(rt, ctx, 0x0892C8B8u, {id});
            const u32 list = word(rt, table);
            if (list == 0u) call(rt, ctx, guest::null_object_check, {0x08C9C42Cu});
            call(rt, ctx, 0x08B85EB8u, {name, record, flag});
            call(rt, ctx, 0x08A6D2D4u, {entry, name});
            const u32 slot = word(rt, list + 0x14u) + index * 4u;
            ++index;
            if (slot != entry) call(rt, ctx, guest::holder_reset, {slot, word(rt, entry)});
            call(rt, ctx, guest::holder_destroy, {entry});
            release_string_014(rt, ctx, word(rt, name), scratch);
        } while (index < word(rt, count));
    }
    give(ctx, 0u);
    if (object != table) call(rt, ctx, guest::holder_reset, {object, word(rt, table)});
    call(rt, ctx, guest::holder_destroy, {table});
}

// Like 0x08840390, but each entry of the new list is a pair: the tuner's name and its id. The list goes to the holder `object`.
void func_088404F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x50u);
    const u32 scratch = frame.at(0u), flag = frame.at(1u), id_value = frame.at(4u), name = frame.at(8u);
    const u32 label = frame.at(0xCu), count = frame.at(0x10u), table = frame.at(0x14u), pair = frame.at(0x18u);
    put(rt, count, 0u);
    u32 cursor = call(rt, ctx, guest::get_tuner_size, {count});
    call(rt, ctx, 0x08A98C1Cu, {table, word(rt, count)});
    if (word(rt, count) != 0u) {
        u32 index = 0u;
        do {
            const u32 record = call(rt, ctx, 0x0892C8B8u, {word(rt, cursor)});
            call(rt, ctx, 0x08A98C1Cu, {pair, 2u});
            const u32 label_slot = word(rt, word(rt, pair) + 0x14u);
            call(rt, ctx, 0x08B85EB8u, {name, record, flag});
            call(rt, ctx, 0x08A6D2D4u, {label, name});
            if (label_slot != label) call(rt, ctx, guest::holder_reset, {label_slot, word(rt, label)});
            call(rt, ctx, guest::holder_destroy, {label});
            release_string_014(rt, ctx, word(rt, name), scratch);
            const u32 id_slot = word(rt, word(rt, pair) + 0x14u) + 4u;
            call(rt, ctx, guest::new_integer_object, {id_value, word(rt, cursor)});
            if (id_slot != id_value) call(rt, ctx, guest::holder_reset, {id_slot, word(rt, id_value)});
            call(rt, ctx, guest::holder_destroy, {id_value});
            const u32 list = word(rt, table);
            if (list == 0u) call(rt, ctx, guest::null_object_check, {0x08C9C42Cu});
            const u32 slot = word(rt, list + 0x14u) + index * 4u;
            if (slot != pair) call(rt, ctx, guest::holder_reset, {slot, word(rt, pair)});
            call(rt, ctx, guest::holder_destroy, {pair});
            ++index;
            cursor += 8u;
        } while (index < word(rt, count));
    }
    give(ctx, 0u);
    if (object != table) call(rt, ctx, guest::holder_reset, {object, word(rt, table)});
    call(rt, ctx, guest::holder_destroy, {table});
}

// With `count` above 0, loads the two records named after the number of `value` and assigns to the holder `destination` an
// integer object taken from the second one (0 when either record reports an error).
void func_08840A0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x230u);
    if (count <= 0) return;
    const u64 key = call_wide(rt, ctx, 0x0883B950u, {value});
    const u32 number = call(rt, ctx, 0x089312DCu, {static_cast<u32>(key), static_cast<u32>(key >> 32)});
    const u32 small = frame.at(0x88u), text = frame.at(0xC8u), first = frame.at(0x108u), second = frame.at(0x148u);
    call(rt, ctx, guest::snprintf, {small, 0x40u, 0x08C9C478u, number});
    call(rt, ctx, guest::sprintf, {text, 0x08C9C4ECu, small});
    call(rt, ctx, 0x08B0CE58u, {first});
    call(rt, ctx, 0x08B0CE58u, {second});
    const u32 first_built = frame.at(0x190u), first_copy = frame.at(0x48u);
    call(rt, ctx, 0x08B0EC60u, {first_built, text});
    copy_record_014(rt, first_built, first_copy);
    copy_record_014(rt, first_copy, first);
    u32 result = 0u;
    if (word(rt, first) == 0u) {
        const u32 second_built = frame.at(0x1D0u), second_copy = frame.at(0x8u);
        call(rt, ctx, 0x08B10204u, {second_built, text, 1u});
        copy_record_014(rt, second_built, second_copy);
        copy_record_014(rt, second_copy, second);
        if (word(rt, second) == 0u) {
            const u32 data = word(rt, second + 0x20u);
            call(rt, ctx, 0x088FDDF8u, {data});
            result = call(rt, ctx, 0x088FDA54u, {data});
            call(rt, ctx, guest::free, {data});
        }
    }
    const u32 holder = frame.at(0u);
    call(rt, ctx, guest::new_integer_object, {holder, result});
    if (destination != holder) call(rt, ctx, guest::holder_reset, {destination, word(rt, holder)});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// With `count` above 0, counts the car labels that equal the name the object in `*source` gives, and assigns that number to
// the holder `object`.
void func_08840D84(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x80u);
    if (count <= 0) return;
    const u32 scratch = frame.at(0u), result = frame.at(4u), name = frame.at(8u);
    const u32 list = frame.at(0xCu), value = frame.at(0x10u), key = frame.at(0x14u);
    const u32 provider = word(rt, source);
    if (provider == 0u) call(rt, ctx, guest::null_object_check, {0x08C9BD48u});
    call_virtual(rt, ctx, provider, 0xCu, {name, provider});
    const u32 labels = call(rt, ctx, guest::get_car_label_count);
    call(rt, ctx, 0x08A98C1Cu, {list, labels});
    u32 matches = 0u;
    if (signed_of(labels) > 0) {
        u32 index = 0u;
        do {
            const s32 found = signed_of(call(rt, ctx, 0x0893119Cu, {index, key, 0x40u}));
            ++index;
            if (found >= 0) {
                const u64 id = call_wide(rt, ctx, 0x08930170u, {key});
                call(rt, ctx, guest::new_long_object, {value, 0u, static_cast<u32>(id), static_cast<u32>(id >> 32)});
                const u32 label = call(rt, ctx, 0x0883B7F8u, {1u, value});
                if (call(rt, ctx, guest::strcmp, {word(rt, name), label}) == 0u) ++matches;
                call(rt, ctx, guest::holder_destroy, {value});
            }
        } while (labels != index);
    }
    call(rt, ctx, guest::new_integer_object, {result, matches});
    if (object != result) call(rt, ctx, guest::holder_reset, {object, word(rt, result)});
    call(rt, ctx, guest::holder_destroy, {result});
    call(rt, ctx, guest::holder_destroy, {list});
    release_string_014(rt, ctx, word(rt, name), scratch);
}

// With `count` above 0, gathers the ids of the car labels that equal the name the object in `*source` gives, resizes a new
// list to the ids kept and assigns it to the holder `output`.
void func_0884100C(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0xA0u);
    if (count <= 0) return;
    const u32 scratch = frame.at(0u), filler = frame.at(4u), item = frame.at(8u), name = frame.at(0xCu);
    const u32 list = frame.at(0x10u), value = frame.at(0x14u), key = frame.at(0x18u);
    const u32 provider = word(rt, source);
    if (provider == 0u) call(rt, ctx, guest::null_object_check, {0x08C9BD48u});
    call_virtual(rt, ctx, provider, 0xCu, {name, provider});
    const u32 labels = call(rt, ctx, guest::get_car_label_count);
    call(rt, ctx, 0x08A98C1Cu, {list, labels});
    u32 collected = 0u;
    if (signed_of(labels) > 0) {
        u32 index = 0u;
        do {
            const s32 found = signed_of(call(rt, ctx, 0x0893119Cu, {index, key, 0x40u}));
            ++index;
            if (found >= 0) {
                const u64 id = call_wide(rt, ctx, 0x08930170u, {key});
                const u32 low = static_cast<u32>(id), high = static_cast<u32>(id >> 32);
                call(rt, ctx, guest::new_long_object, {value, 0u, low, high});
                const u32 label = call(rt, ctx, 0x0883B820u, {1u, value});
                const u32 difference = call(rt, ctx, guest::strcmp, {word(rt, name), label});
                const u32 table = word(rt, list);
                if (difference == 0u) {
                    if (table == 0u) call(rt, ctx, guest::null_object_check, {0x08C9C42Cu});
                    call(rt, ctx, guest::new_long_object, {item, 0u, low, high});
                    const u32 slot = word(rt, table + 0x14u) + collected * 4u;
                    ++collected;
                    if (slot != item) call(rt, ctx, guest::holder_reset, {slot, word(rt, item)});
                    call(rt, ctx, guest::holder_destroy, {item});
                }
                call(rt, ctx, guest::holder_destroy, {value});
            }
        } while (labels != index);
    }
    const u32 table = word(rt, list);
    if (table == 0u) call(rt, ctx, guest::null_object_check, {0x08C9C42Cu});
    call(rt, ctx, 0x08A76AA0u, {filler});
    const u32 elements = table + 0x14u;
    const u32 end = word(rt, elements + 4u);
    const u32 begin = word(rt, table + 0x14u);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 2);
    if (collected < size) {
        call(rt, ctx, 0x08B85798u, {elements, begin + collected * 4u, word(rt, table + 0x18u)});
    } else {
        call(rt, ctx, 0x08B85F30u, {elements, word(rt, table + 0x18u), collected - size, filler});
    }
    call(rt, ctx, guest::holder_destroy, {filler});
    if (output != list) call(rt, ctx, guest::holder_reset, {output, word(rt, list)});
    call(rt, ctx, guest::holder_destroy, {list});
    release_string_014(rt, ctx, word(rt, name), scratch);
}

// With `count` above 0, combines a key made from `request` with what the first one or two objects of `items` answer, and
// assigns what 0x08857EE4 makes of it to the holder `output`.
void func_088423B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    const u32 request = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 items = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (count <= 0) return;
    const u32 holder = frame.at(0u), source = frame.at(4u);
    call(rt, ctx, 0x088418B4u, {source, request});
    const u32 handle = word(rt, source);
    if (handle == 0u) call(rt, ctx, guest::null_object_check, {0x08C9C584u});
    const u32 key = call(rt, ctx, 0x0884177Cu, {handle});
    call(rt, ctx, guest::holder_destroy, {source});
    const u32 first = word(rt, items);
    if (first == 0u) call(rt, ctx, guest::null_object_check, {0x08C9C520u});
    const u32 first_value = call_virtual(rt, ctx, first, 0x3Cu, {first});
    const u32 combined = call(rt, ctx, 0x0888EBE0u, {key, first_value});
    u32 second_value = 0u;
    if (count < 2) {
        give(ctx, 1u);
    } else {
        const u32 second = word(rt, items + 4u);
        if (second == 0u) call(rt, ctx, guest::null_object_check, {0x08C9C520u});
        second_value = call_virtual(rt, ctx, second, 0x30u, {second});
    }
    if (combined == 0u) return;
    call(rt, ctx, 0x08857EE4u, {holder, combined, second_value});
    if (output != holder) call(rt, ctx, guest::holder_reset, {output, word(rt, holder)});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// With `count` above 0, looks `key` up and assigns to the holder `result` a bool object: true only when the match was
// absent from the key's data and `name` was applied to it.
void func_08843BD0(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 key = argument(ctx, 3);
    GuestFrame frame(ctx, 0x60u);
    if (count <= 0) return;
    const u32 holder = frame.at(0x10u), table = frame.at(0x14u);
    call(rt, ctx, 0x08A2D338u, {holder, key});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9C80Cu});
    const u32 data = call(rt, ctx, 0x08A2D1B8u, {object});
    call(rt, ctx, 0x08B09F98u, {table});
    const u32 start = call(rt, ctx, 0x08B0979Cu);
    const u32 found = call(rt, ctx, 0x08B09438u, {start, table});
    u32 answer;
    u32 flag = 0u;
    if (found == 0u) {
        answer = frame.at(0xCu);
    } else if (call(rt, ctx, 0x08B096DCu, {data, table}) != 0u) {
        answer = frame.at(8u);
    } else {
        const u32 source = frame.at(4u);
        call(rt, ctx, 0x088435A8u, {source, name});
        const u32 entry = word(rt, source);
        if (entry == 0u) call(rt, ctx, guest::null_object_check, {0x08C9C7CCu});
        const u32 target = call(rt, ctx, 0x08843404u, {entry});
        call(rt, ctx, 0x088D45D8u, {target, data});
        call(rt, ctx, guest::holder_destroy, {source});
        answer = frame.at(0u);
        flag = 1u;
    }
    call(rt, ctx, guest::new_bool_object, {answer, flag});
    if (result != answer) call(rt, ctx, guest::holder_reset, {result, word(rt, answer)});
    call(rt, ctx, guest::holder_destroy, {answer});
    call(rt, ctx, 0x08B09290u, {table});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Makes a 0x1C-byte object from `value` with 0x08844478 and hands it to the holder `output` through 0x08A76AB4.
void func_08844530(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 block = call(rt, ctx, 0x08A5BC20u, {0x1Cu, 4u});
    call(rt, ctx, 0x08844478u, {block, value});
    put(rt, frame.at(0u), block);
    call(rt, ctx, 0x08A76AB4u, {output, frame.at(0u)});
}

} // namespace st_08840390
} // namespace gt::game

GT_DECOMP(0x08840390u, gt::game::st_08840390::func_08840390, gt::ReturnKind::Word);
GT_DECOMP(0x088404F4u, gt::game::st_08840390::func_088404F4, gt::ReturnKind::Word);
GT_DECOMP(0x08840A0Cu, gt::game::st_08840390::func_08840A0C, gt::ReturnKind::Word);
GT_DECOMP(0x08840D84u, gt::game::st_08840390::func_08840D84, gt::ReturnKind::Word);
GT_DECOMP(0x0884100Cu, gt::game::st_08840390::func_0884100C, gt::ReturnKind::Word);
GT_DECOMP(0x088423B8u, gt::game::st_08840390::func_088423B8, gt::ReturnKind::Word);
GT_DECOMP(0x08843BD0u, gt::game::st_08840390::func_08843BD0, gt::ReturnKind::Word);
GT_DECOMP(0x08844530u, gt::game::st_08840390::func_08844530, gt::ReturnKind::Word);
