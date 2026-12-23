// Structured rewrites of functions from 0883E6B0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0883E6B0 {

using namespace gt::game::structured;

namespace {

// Releases a library string by its text pointer: the header is 0xC below, the use count 4 below; the shared empty one stays.
static void release_string_013(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    constexpr u32 empty_header = 0x08D74FD0u;
    const u32 header = text - 0xCu;
    give(ctx, empty_header);
    if (header == empty_header) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, scratch});
    }
}

// Asks an object through its virtual +0x3C, after the release build's null check.
static u32 ask_object_013(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9BD48u});
    return call_virtual(rt, ctx, object, 0x3Cu, {object});
}

} // namespace

// Fills the holder `target` with a new list of long objects, one for each of the 0x08931098() entries that has a name.
void func_0883E6B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    GuestFrame frame(ctx, 0x80u);
    const u32 holder = frame.at(0u);
    const u32 list = frame.at(4u);
    const u32 name = frame.at(8u);
    const s32 count = signed_of(call(rt, ctx, 0x08931098u));
    call(rt, ctx, 0x08A98C1Cu, {list, static_cast<u32>(count)});
    for (s32 index = 0; index < count; ++index) {
        if (signed_of(call(rt, ctx, 0x089311B4u, {static_cast<u32>(index), name, 0x40u})) < 0) continue;
        const u64 value = call_wide(rt, ctx, 0x08931014u, {name});
        const u32 entries = word(rt, list);
        if (entries == 0u) call(rt, ctx, guest::null_object_check, {0x08C9C42Cu});
        call(rt, ctx, guest::new_long_object, {holder, 0u, static_cast<u32>(value), static_cast<u32>(value >> 32)});
        const u32 entry = word(rt, entries + 0x14u) + static_cast<u32>(index) * 4u;
        give(ctx, entry);
        if (entry != holder) call(rt, ctx, guest::holder_reset, {entry, word(rt, holder)});
        call(rt, ctx, guest::holder_destroy, {holder});
    }
    if (target != list) call(rt, ctx, guest::holder_reset, {target, word(rt, list)});
    call(rt, ctx, guest::holder_destroy, {list});
}

// With a positive count, builds an object from `source` (its key and the two objects at +4 / +8) and assigns it to the holder `target`.
void func_0883EC3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    if (count <= 0) return;
    const u32 holder = frame.at(0u);
    const u64 key = call_wide(rt, ctx, 0x0883B848u, {source});
    const u32 first = ask_object_013(rt, ctx, word(rt, source + 4u));
    const u32 second = ask_object_013(rt, ctx, word(rt, source + 8u));
    const u64 id = call_wide(rt, ctx, 0x0883A3DCu, {static_cast<u32>(key), static_cast<u32>(key >> 32), first, second});
    call(rt, ctx, 0x0883A2F4u, {holder});
    const u32 factory = word(rt, holder);
    if (factory == 0u) call(rt, ctx, guest::null_object_check, {0x08C9C4C8u});
    if (call(rt, ctx, 0x08838E68u, {factory, 0u, static_cast<u32>(id), static_cast<u32>(id >> 32)}) != 0u) {
        if (target != holder) call(rt, ctx, guest::holder_reset, {target, word(rt, holder)});
    }
    call(rt, ctx, guest::holder_destroy, {holder});
}

// With a positive count, looks up the name given by the object in `*slot`; if found, puts its long value in the holder `target`.
void func_0883F10C(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 slot = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    if (count <= 0) return;
    const u32 scratch = frame.at(0u);
    const u32 holder = frame.at(4u);
    const u32 name = frame.at(8u);
    const u32 lookup = frame.at(0x10u);
    call(rt, ctx, 0x08931B74u, {lookup});
    const u32 source = word(rt, slot);
    if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08C9BD48u});
    call_virtual(rt, ctx, source, 0xCu, {name, source});
    if (call(rt, ctx, 0x08931E54u, {lookup, word(rt, name)}) != 0u) {
        const u64 value = call_wide(rt, ctx, 0x08931970u, {lookup});
        call(rt, ctx, guest::new_long_object, {holder, 0u, static_cast<u32>(value), static_cast<u32>(value >> 32)});
        if (target != holder) call(rt, ctx, guest::holder_reset, {target, word(rt, holder)});
        call(rt, ctx, guest::holder_destroy, {holder});
    }
    release_string_013(rt, ctx, word(rt, name), scratch);
    call(rt, ctx, 0x08931C38u, {lookup});
}

// With a positive count, looks up the name given by the object in `*slot`; if found, puts its integer value in the holder `target`.
void func_0883F1FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 slot = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    if (count <= 0) return;
    const u32 scratch = frame.at(0u);
    const u32 holder = frame.at(4u);
    const u32 name = frame.at(8u);
    const u32 lookup = frame.at(0x10u);
    call(rt, ctx, 0x08931B74u, {lookup});
    const u32 source = word(rt, slot);
    if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08C9BD48u});
    call_virtual(rt, ctx, source, 0xCu, {name, source});
    if (call(rt, ctx, 0x08931E54u, {lookup, word(rt, name)}) != 0u) {
        const u32 value = call(rt, ctx, 0x08931790u, {lookup});
        call(rt, ctx, guest::new_integer_object, {holder, value});
        if (target != holder) call(rt, ctx, guest::holder_reset, {target, word(rt, holder)});
        call(rt, ctx, guest::holder_destroy, {holder});
    }
    release_string_013(rt, ctx, word(rt, name), scratch);
    call(rt, ctx, 0x08931C38u, {lookup});
}

// With two or more arguments in `slots`, looks up the name from the first and puts in `target` the integer found for the second.
void func_0883F2E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 slots = argument(ctx, 2);
    GuestFrame frame(ctx, 0x50u);
    if (count < 2) return;
    const u32 scratch = frame.at(0u);
    const u32 holder = frame.at(4u);
    const u32 name = frame.at(8u);
    const u32 lookup = frame.at(0x10u);
    call(rt, ctx, 0x08931B74u, {lookup});
    const u32 source = word(rt, slots);
    if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08C9BD48u});
    call_virtual(rt, ctx, source, 0xCu, {name, source});
    if (call(rt, ctx, 0x08931E54u, {lookup, word(rt, name)}) != 0u) {
        const u32 key = ask_object_013(rt, ctx, word(rt, slots + 4u));
        const u32 value = call(rt, ctx, 0x08931990u, {lookup, key});
        call(rt, ctx, guest::new_integer_object, {holder, value});
        if (target != holder) call(rt, ctx, guest::holder_reset, {target, word(rt, holder)});
        call(rt, ctx, guest::holder_destroy, {holder});
    }
    release_string_013(rt, ctx, word(rt, name), scratch);
    call(rt, ctx, 0x08931C38u, {lookup});
}

// From level 3 on, finds the long id for `source` (its key and the two objects at +4 / +8) and, unless -1, boxes it into `target`.
void func_0883F40C(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    const s32 level = signed_of(argument(ctx, 1));
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    if (level < 3) return;
    const u32 holder = frame.at(0u);
    const u64 key = call_wide(rt, ctx, 0x0883B848u, {source});
    const u32 first = ask_object_013(rt, ctx, word(rt, source + 4u));
    const u32 second = ask_object_013(rt, ctx, word(rt, source + 8u));
    const u64 id = call_wide(rt, ctx, 0x0883A3DCu, {static_cast<u32>(key), static_cast<u32>(key >> 32), first, second});
    if (id == ~u64{0}) return;
    call(rt, ctx, guest::new_long_object, {holder, 0u, static_cast<u32>(id), static_cast<u32>(id >> 32)});
    if (target != holder) call(rt, ctx, guest::holder_reset, {target, word(rt, holder)});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// With a positive count, puts in `target` a new list of the car labels whose maker matches the one given by the object in `*slot`.
void func_0883FD7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    const s32 argument_count = signed_of(argument(ctx, 1));
    const u32 slot = argument(ctx, 2);
    GuestFrame frame(ctx, 0x250u);
    if (argument_count <= 0) return;
    const u32 scratch = frame.at(0u);
    const u32 allocator = frame.at(1u);
    const u32 name = frame.at(4u);
    const u32 item = frame.at(8u);
    const u32 list = frame.at(0xCu);
    const u32 label = frame.at(0x10u);
    const u32 record = frame.at(0x90u);
    call(rt, ctx, 0x08A98A70u, {list});
    call(rt, ctx, 0x0893600Cu, {record});
    const u32 maker = ask_object_013(rt, ctx, word(rt, slot));
    const s32 count = signed_of(call(rt, ctx, guest::get_car_label_count));
    for (s32 index = 0; index < count; ++index) {
        call(rt, ctx, 0x0893119Cu, {static_cast<u32>(index), label, 0x80u});
        call(rt, ctx, 0x08935B88u, {record, label});
        if (call(rt, ctx, 0x08935C2Cu, {record}) != maker) continue;
        const u32 entries = word(rt, list);
        if (entries == 0u) call(rt, ctx, guest::null_object_check, {0x08C9C42Cu});
        call(rt, ctx, 0x08B85EB8u, {name, label, allocator});
        const u32 vector = entries + 0x14u;
        call(rt, ctx, 0x08A6D2D4u, {item, name});
        u32 end = word(rt, vector + 4u);
        if (end == word(rt, vector + 8u)) {
            call(rt, ctx, 0x08B8A03Cu, {vector, word(rt, entries + 0x18u), item});
        } else {
            if (end != 0u) {
                call(rt, ctx, 0x08A76ABCu, {end, item});
                end = word(rt, vector + 4u);
            }
            put(rt, vector + 4u, end + 4u);
        }
        call(rt, ctx, guest::holder_destroy, {item});
        release_string_013(rt, ctx, word(rt, name), scratch);
    }
    give(ctx, target);
    if (target != list) call(rt, ctx, guest::holder_reset, {target, word(rt, list)});
    call(rt, ctx, 0x08932448u, {record});
    call(rt, ctx, guest::holder_destroy, {list});
}

// Puts in the holder `target` a new list with one string object for each maker record.
void func_0883FF50(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    GuestFrame frame(ctx, 0x50u);
    const u32 scratch = frame.at(0u);
    const u32 allocator = frame.at(1u);
    const u32 name = frame.at(4u);
    const u32 item = frame.at(8u);
    const u32 count = frame.at(0xCu);
    const u32 list = frame.at(0x10u);
    put(rt, count, 0u);
    const u32 records = call(rt, ctx, guest::get_maker_size, {count});
    call(rt, ctx, 0x08A98C1Cu, {list, word(rt, count)});
    for (u32 index = 0u; index < word(rt, count); ++index) {
        const u32 text = call(rt, ctx, 0x0892C880u, {word(rt, records + index * 8u)});
        const u32 entries = word(rt, list);
        if (entries == 0u) call(rt, ctx, guest::null_object_check, {0x08C9C42Cu});
        call(rt, ctx, 0x08B85EB8u, {name, text, allocator});
        call(rt, ctx, 0x08A6D2D4u, {item, name});
        const u32 entry = word(rt, entries + 0x14u) + index * 4u;
        give(ctx, entry);
        if (entry != item) call(rt, ctx, guest::holder_reset, {entry, word(rt, item)});
        call(rt, ctx, guest::holder_destroy, {item});
        release_string_013(rt, ctx, word(rt, name), scratch);
    }
    give(ctx, 0u);  // the failed `index < count` test
    if (target != list) call(rt, ctx, guest::holder_reset, {target, word(rt, list)});
    call(rt, ctx, guest::holder_destroy, {list});
}

// Puts in the holder `target` a new list with one (name, number) pair for each maker record.
void func_088400B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    GuestFrame frame(ctx, 0x50u);
    const u32 scratch = frame.at(0u);
    const u32 allocator = frame.at(1u);
    const u32 number = frame.at(4u);
    const u32 name = frame.at(8u);
    const u32 string_item = frame.at(0xCu);
    const u32 count = frame.at(0x10u);
    const u32 list = frame.at(0x14u);
    const u32 pair = frame.at(0x18u);
    put(rt, count, 0u);
    const u32 records = call(rt, ctx, guest::get_maker_size, {count});
    call(rt, ctx, 0x08A98C1Cu, {list, word(rt, count)});
    for (u32 index = 0u; index < word(rt, count); ++index) {
        const u32 record = records + index * 8u;
        const u32 text = call(rt, ctx, 0x0892C880u, {word(rt, record)});
        call(rt, ctx, 0x08A98C1Cu, {pair, 2u});
        const u32 first = word(rt, word(rt, pair) + 0x14u);
        call(rt, ctx, 0x08B85EB8u, {name, text, allocator});
        call(rt, ctx, 0x08A6D2D4u, {string_item, name});
        if (first != string_item) call(rt, ctx, guest::holder_reset, {first, word(rt, string_item)});
        call(rt, ctx, guest::holder_destroy, {string_item});
        release_string_013(rt, ctx, word(rt, name), scratch);
        const u32 second = word(rt, word(rt, pair) + 0x14u) + 4u;
        call(rt, ctx, guest::new_integer_object, {number, word(rt, record)});
        if (second != number) call(rt, ctx, guest::holder_reset, {second, word(rt, number)});
        call(rt, ctx, guest::holder_destroy, {number});
        const u32 entries = word(rt, list);
        if (entries == 0u) call(rt, ctx, guest::null_object_check, {0x08C9C42Cu});
        const u32 entry = word(rt, entries + 0x14u) + index * 4u;
        give(ctx, index * 4u);
        if (entry != pair) call(rt, ctx, guest::holder_reset, {entry, word(rt, pair)});
        call(rt, ctx, guest::holder_destroy, {pair});
    }
    give(ctx, 0u);  // the failed `index < count` test
    if (target != list) call(rt, ctx, guest::holder_reset, {target, word(rt, list)});
    call(rt, ctx, guest::holder_destroy, {list});
}

} // namespace st_0883E6B0
} // namespace gt::game

GT_DECOMP(0x0883E6B0u, gt::game::st_0883E6B0::func_0883E6B0, gt::ReturnKind::Word);
GT_DECOMP(0x0883EC3Cu, gt::game::st_0883E6B0::func_0883EC3C, gt::ReturnKind::Word);
GT_DECOMP(0x0883F10Cu, gt::game::st_0883E6B0::func_0883F10C, gt::ReturnKind::Word);
GT_DECOMP(0x0883F1FCu, gt::game::st_0883E6B0::func_0883F1FC, gt::ReturnKind::Word);
GT_DECOMP(0x0883F2E8u, gt::game::st_0883E6B0::func_0883F2E8, gt::ReturnKind::Word);
GT_DECOMP(0x0883F40Cu, gt::game::st_0883E6B0::func_0883F40C, gt::ReturnKind::Word);
GT_DECOMP(0x0883FD7Cu, gt::game::st_0883E6B0::func_0883FD7C, gt::ReturnKind::Word);
GT_DECOMP(0x0883FF50u, gt::game::st_0883E6B0::func_0883FF50, gt::ReturnKind::Word);
GT_DECOMP(0x088400B4u, gt::game::st_0883E6B0::func_088400B4, gt::ReturnKind::Word);
