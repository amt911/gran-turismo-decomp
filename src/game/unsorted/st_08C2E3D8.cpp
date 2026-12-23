// Structured rewrites of functions from 08C2E3D8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C2E3D8 {

using namespace gt::game::structured;

namespace {

// Drops one reference of a library string (its header is the 0xC bytes before the text); the shared empty one is left alone.
static void release_text_203(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

// The object held at `holder`, reporting to the null-object check when there is none.
static u32 checked_container_203(Runtime &rt, AllegrexContext &ctx, u32 holder) {
    const u32 container = word(rt, holder);
    if (container == 0u) call(rt, ctx, guest::null_object_check, {0x08CB30B8u});
    return container;
}

} // namespace

// Calls the member pointer at holder+0x14 on the object word(block), passes its answer and a built string to the member
// pointer at holder+0x1C, and stores the converted result in `output`. Arguments: holder, output, block, a3, t0.
void func_08C2E3D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 output = argument(ctx, 1);
    const u32 block = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 text_slot = frame.at(0xCu);
    call(rt, ctx, 0x08AA27A4u, {text_slot, argument(ctx, 4), block, argument(ctx, 3)});

    const u32 first_step = word(rt, holder + 0x18u);
    const u32 base = word(rt, block);
    const u32 first_method = word(rt, holder + 0x14u);
    const u32 first_object = base + static_cast<u32>(signed_of(first_step) >> 1);
    u32 first_target = first_method;
    if ((first_step & 1u) != 0u) first_target = word(rt, word(rt, first_object) + first_method);
    const u32 answer = call_pointer(rt, ctx, first_target, {first_object, first_method});

    const u32 second_step = word(rt, holder + 0x20u);
    const u32 second_object = answer + static_cast<u32>(signed_of(second_step) >> 1);
    u32 second_target;
    u32 value_at_call = 0u;
    if ((second_step & 1u) != 0u) {
        const u32 table = word(rt, second_object);
        second_target = word(rt, table + word(rt, holder + 0x1Cu));
        value_at_call = second_object;
    } else {
        second_target = word(rt, holder + 0x1Cu);
    }
    const u32 raw_slot = frame.at(4u);
    const u32 converted_slot = frame.at(8u);
    give(ctx, value_at_call);
    call(rt, ctx, second_target, {raw_slot, second_object, text_slot});

    call(rt, ctx, 0x08C2DC0Cu, {converted_slot, raw_slot});
    const u32 converted = word(rt, converted_slot);
    if (output != converted_slot) call(rt, ctx, guest::holder_reset, {output, converted});
    call(rt, ctx, guest::holder_destroy, {converted_slot});
    call(rt, ctx, guest::holder_destroy, {raw_slot});

    const u32 text = word(rt, text_slot);
    give(ctx, 0x08D74FD0u);
    release_text_203(rt, ctx, text, frame.at(0u));
}

// Insertion sort of the 4-byte holders in [first, last); the owner's virtual +8 says whether an element goes before the
// first one. Arguments: first, last, owner.
void func_08C2E7C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 last = argument(ctx, 1);
    const u32 owner = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    if (last == first) return;
    const u32 held = frame.at(4u);
    for (u32 current = first + 4u; current != last; current += 4u) {
        call(rt, ctx, 0x08A76ABCu, {held, current});
        const u32 goes_first = call_virtual(rt, ctx, owner, 8u, {owner, held, first});
        give(ctx, current - first);
        if (goes_first != 0u) {
            const s32 count = signed_of(current - first) >> 2;
            u32 target = current;
            u32 source = current;
            for (s32 moved = 0; moved < count; ++moved) {
                source -= 4u;
                if (target != source) call(rt, ctx, guest::holder_reset, {target, word(rt, source)});
                target -= 4u;
            }
            if (first != held) call(rt, ctx, guest::holder_reset, {first, word(rt, held)});
        } else {
            const u32 copy = frame.at(0u);
            call(rt, ctx, 0x08A76ABCu, {copy, held});
            call(rt, ctx, 0x08C2E724u, {current, copy, owner});
            call(rt, ctx, guest::holder_destroy, {copy});
        }
        call(rt, ctx, guest::holder_destroy, {held});
    }
}

// Insertion sort of [first, last): up to 16 holders in one call of 0x08C2E7C4, else the first 16 that way and each later
// one placed with 0x08C2E724. Arguments: first, last, owner.
void func_08C2E8F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 last = argument(ctx, 1);
    const u32 owner = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    if ((signed_of(last - first) >> 2) < 17) {
        give(ctx, 1u);
        call(rt, ctx, 0x08C2E7C4u, {first, last, owner});
        return;
    }
    u32 current = first + 0x40u;
    give(ctx, 0u);
    call(rt, ctx, 0x08C2E7C4u, {first, current, owner});
    const u32 copy = frame.at(0u);
    while (current != last) {
        call(rt, ctx, 0x08A76ABCu, {copy, current});
        call(rt, ctx, 0x08C2E724u, {current, copy, owner});
        current += 4u;
        call(rt, ctx, guest::holder_destroy, {copy});
    }
}

// Sifts `holder` up the heap of 4-byte holders at `array` from slot `size` while it is above `top`; the comparator's
// virtual +8 decides. Arguments: array, size, top, holder, comparator.
void func_08C2EA68(Runtime &rt, AllegrexContext &ctx) {
    const u32 array = argument(ctx, 0);
    const u32 size = argument(ctx, 1);
    const s32 top = signed_of(argument(ctx, 2));
    const u32 holder = argument(ctx, 3);
    const u32 comparator = argument(ctx, 4);
    u32 slot = array + size * 4u;
    {
        GuestFrame frame(ctx, 0x20u);
        u32 parent = static_cast<u32>(signed_of(size - 1u) / 2);
        u32 hole = size;
        u32 result = (size - 1u) + ((size - 1u) >> 31);
        if (top < signed_of(size)) {
            for (;;) {
                slot = array + parent * 4u;
                const u32 goes_down = call_virtual(rt, ctx, comparator, 8u, {comparator, slot, holder});
                const u32 hole_slot = array + hole * 4u;
                if (goes_down == 0u) {
                    slot = hole_slot;
                    result = 0u;
                    break;
                }
                if (hole_slot != slot) call(rt, ctx, guest::holder_reset, {hole_slot, word(rt, slot)});
                hole = parent;
                result = static_cast<u32>(signed_of(parent - 1u) / 2);
                if (top >= signed_of(hole)) break;
                parent = result;
            }
        }
        give(ctx, result);
    }
    if (holder != slot) tail_call(ctx, guest::holder_reset, {slot, word(rt, holder)});
}

// Heap sort of the holders in [first, last): the top goes to the end and 0x08C2EB94 sifts the displaced one into the
// smaller heap. Arguments: first, last, comparator. Returns 1.
void func_08C2ECE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    u32 last = argument(ctx, 1);
    const u32 comparator = argument(ctx, 2);
    const u32 bytes = last - first;
    GuestFrame frame(ctx, 0x30u);
    if ((signed_of(bytes) >> 2) >= 2) {
        const u32 value = frame.at(0u);
        const u32 held = frame.at(4u);
        u32 remaining = bytes - 4u;
        s32 count;
        do {
            last -= 4u;
            count = signed_of(remaining) >> 2;
            call(rt, ctx, 0x08A76ABCu, {held, last});
            remaining -= 4u;
            if (last != first) call(rt, ctx, guest::holder_reset, {last, word(rt, first)});
            call(rt, ctx, 0x08A76ABCu, {value, held});
            call(rt, ctx, 0x08C2EB94u, {first, 0u, static_cast<u32>(count), value, comparator});
            call(rt, ctx, guest::holder_destroy, {value});
            call(rt, ctx, guest::holder_destroy, {held});
        } while (count >= 2);
    }
    give(ctx, 1u);
}

// Partial sort of holders: heaps [first, middle), lets every later element that compares before the top replace it, then
// heap sorts the range. Arguments: first, middle, last, comparator (virtual +8).
void func_08C2EDC4(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 middle = argument(ctx, 1);
    const u32 last = argument(ctx, 2);
    const u32 comparator = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    const s32 count = signed_of(middle - first) >> 2;
    const u32 size = static_cast<u32>(count);
    if (count >= 2) {
        const u32 parent = (size - 2u) / 2u;
        const u32 value = frame.at(4u);
        u32 slot = first + parent * 4u;
        for (u32 done = 0u;; ++done) {
            call(rt, ctx, 0x08A76ABCu, {value, slot});
            call(rt, ctx, 0x08C2EB94u, {first, parent - done, size, value, comparator});
            call(rt, ctx, guest::holder_destroy, {value});
            if (parent == done) break;
            slot -= 4u;
        }
    }
    if (middle < last) {
        const u32 held = frame.at(8u);
        u32 current = middle;
        do {
            if (call_virtual(rt, ctx, comparator, 8u, {comparator, current, first}) != 0u) {
                const u32 value = frame.at(0u);
                call(rt, ctx, 0x08A76ABCu, {held, current});
                if (current != first) call(rt, ctx, guest::holder_reset, {current, word(rt, first)});
                call(rt, ctx, 0x08A76ABCu, {value, held});
                call(rt, ctx, 0x08C2EB94u, {first, 0u, size, value, comparator});
                call(rt, ctx, guest::holder_destroy, {value});
                call(rt, ctx, guest::holder_destroy, {held});
            }
            current += 4u;
        } while (current < last);
    }
    call(rt, ctx, 0x08C2ECE8u, {first, middle, comparator});
}

// Builds a 0x24-byte object from a tag and two word pairs, wraps it in a holder and hands it to `self`.
// Arguments: self, tag, first pair, second pair.
void func_08C2F6A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 tag = argument(ctx, 1);
    const u32 first_pair = argument(ctx, 2);
    const u32 second_pair = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    const u32 name = frame.at(8u);
    const u32 shared = frame.at(4u);
    const u32 first_low = word(rt, first_pair);
    const u32 first_high = word(rt, first_pair + 4u);
    const u32 second_low = word(rt, second_pair);
    const u32 second_high = word(rt, second_pair + 4u);
    call(rt, ctx, 0x08A69B3Cu, {name, tag, first_pair, second_pair});
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x24u, 4u});
    call(rt, ctx, 0x08A80214u, {object, name});
    put(rt, object, 0x08CD47B8u);
    put(rt, object + 0x18u, first_high);
    put(rt, object + 0x14u, first_low);
    put(rt, object + 0x20u, second_high);
    put(rt, object + 0x1Cu, second_low);
    give(ctx, first_high);
    call(rt, ctx, 0x08A69D68u, {name, first_low, 0x08B80000u});
    put(rt, frame.at(0u), object);
    call(rt, ctx, 0x08A5D414u, {shared, frame.at(0u)});
    call(rt, ctx, 0x08A7C5C8u, {self, shared});
    call(rt, ctx, guest::holder_destroy, {shared});
}

// Inserts a new node with the text of `holder` next to `node` in the list of `owner` and returns it. `left` is forced by
// `force`, by the end node, or by the text comparing lower. Arguments: owner, force, node, holder.
void func_08C2FC7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 force = argument(ctx, 1);
    const u32 node = argument(ctx, 2);
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 end = owner + 4u;
    u32 left = 1u;
    if (force == 0u && node != end) {
        const u32 text = word(rt, holder);
        const u32 other = word(rt, node + 0x10u);
        const u32 length = word(rt, text - 0xCu);
        const u32 other_length = word(rt, other - 0xCu);
        const u32 shorter = other_length < length ? other_length : length;
        u32 order = call(rt, ctx, guest::memcmp, {text, other, shorter});
        if (order == 0u) order = length - other_length;
        if (signed_of(order) >= 0) left = 0u;
    }
    const u32 made = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    const u32 value = made + 0x10u;
    if (value != 0u) {
        call(rt, ctx, 0x08B88F44u, {value, holder});
        put(rt, value + 4u, word(rt, holder + 4u));
    }
    call(rt, ctx, 0x08B5F2B8u, {left, made, node, end});
    put(rt, owner + 0x14u, word(rt, owner + 0x14u) + 1u);
    give(ctx, made);
}

// Releases the library strings held in the 4-byte entries [first, last).
void func_08C309E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 last = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    for (u32 entry = first; entry != last; entry += 4u) {
        const u32 text = word(rt, entry);
        give(ctx, text);
        release_text_203(rt, ctx, text, frame.at(0u));
    }
}

// Reads a count and that many key/value string pairs from `stream` into the container held at `holder`, creating it when
// there is none; an existing one may refuse them (virtual +0x90). Arguments: unused, stream, holder. Returns 0.
void func_08C32D1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 stream = argument(ctx, 1);
    const u32 holder = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    const u32 count_slot = frame.at(8u);
    call(rt, ctx, 0x08C319D8u, {stream, count_slot});
    const u32 existing = word(rt, holder);
    if (existing == 0u) {
        const u32 made = frame.at(4u);
        call(rt, ctx, 0x08A813F4u, {made});
        if (holder != made) call(rt, ctx, guest::holder_reset, {holder, word(rt, made)});
        call(rt, ctx, guest::holder_destroy, {made});
        const u32 key = frame.at(0xCu);
        const u32 value = frame.at(0x10u);
        for (u32 index = 0u; index < word(rt, count_slot); ++index) {
            call(rt, ctx, 0x08A76AA0u, {key});
            call(rt, ctx, 0x08A76AA0u, {value});
            call(rt, ctx, 0x08C32AD4u, {stream, key});
            call(rt, ctx, 0x08C32AD4u, {stream, value});
            const u32 container = checked_container_203(rt, ctx, holder);
            call_virtual(rt, ctx, container, 0xA0u, {container, key, value});
            call(rt, ctx, guest::holder_destroy, {value});
            call(rt, ctx, guest::holder_destroy, {key});
        }
    } else if (call_virtual(rt, ctx, existing, 0x90u, {existing}) == 0u) {
        const u32 key = frame.at(0xCu);
        const u32 value = frame.at(0x10u);
        for (u32 index = 0u; index < word(rt, count_slot); ++index) {
            call(rt, ctx, 0x08A76AA0u, {key});
            call(rt, ctx, 0x08A76AA0u, {value});
            call(rt, ctx, 0x08C32AD4u, {stream, key});
            call(rt, ctx, 0x08C32AD4u, {stream, value});
            call(rt, ctx, guest::holder_destroy, {value});
            call(rt, ctx, guest::holder_destroy, {key});
        }
    } else {
        const u32 found = frame.at(0u);
        const u32 value = frame.at(0xCu);
        const u32 key = frame.at(0x10u);
        for (u32 index = 0u; index < word(rt, count_slot); ++index) {
            call(rt, ctx, 0x08A76AA0u, {key});
            call(rt, ctx, 0x08A76AA0u, {value});
            call(rt, ctx, 0x08C32AD4u, {stream, key});
            const u32 container = checked_container_203(rt, ctx, holder);
            call_virtual(rt, ctx, container, 0xA4u, {found, container, key});
            call(rt, ctx, guest::holder_reset, {value, word(rt, found)});
            call(rt, ctx, guest::holder_destroy, {found});
            if (word(rt, value) != 0u) {
                call(rt, ctx, 0x08C32AD4u, {stream, value});
            } else {
                call(rt, ctx, 0x08C32AD4u, {stream, value});
                const u32 target = checked_container_203(rt, ctx, holder);
                call_virtual(rt, ctx, target, 0xA0u, {target, key, value});
            }
            call(rt, ctx, guest::holder_destroy, {value});
            call(rt, ctx, guest::holder_destroy, {key});
        }
    }
    give(ctx, 0u);
}

} // namespace st_08C2E3D8
} // namespace gt::game

GT_DECOMP(0x08C2E3D8u, gt::game::st_08C2E3D8::func_08C2E3D8, gt::ReturnKind::Word);
GT_DECOMP(0x08C2E7C4u, gt::game::st_08C2E3D8::func_08C2E7C4, gt::ReturnKind::Word);
GT_DECOMP(0x08C2E8F4u, gt::game::st_08C2E3D8::func_08C2E8F4, gt::ReturnKind::Word);
GT_DECOMP(0x08C2EA68u, gt::game::st_08C2E3D8::func_08C2EA68, gt::ReturnKind::Word);
GT_DECOMP(0x08C2ECE8u, gt::game::st_08C2E3D8::func_08C2ECE8, gt::ReturnKind::Word);
GT_DECOMP(0x08C2EDC4u, gt::game::st_08C2E3D8::func_08C2EDC4, gt::ReturnKind::Word);
GT_DECOMP(0x08C2F6A4u, gt::game::st_08C2E3D8::func_08C2F6A4, gt::ReturnKind::Word);
GT_DECOMP(0x08C2FC7Cu, gt::game::st_08C2E3D8::func_08C2FC7C, gt::ReturnKind::Word);
GT_DECOMP(0x08C309E8u, gt::game::st_08C2E3D8::func_08C309E8, gt::ReturnKind::Word);
GT_DECOMP(0x08C32D1Cu, gt::game::st_08C2E3D8::func_08C32D1C, gt::ReturnKind::Word);
