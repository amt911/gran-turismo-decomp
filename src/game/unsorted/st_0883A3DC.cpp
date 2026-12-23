// Structured rewrites of functions from 0883A3DC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0883A3DC {

using namespace gt::game::structured;

namespace {

// Drops one reference of the string whose characters start at `data` (header 0xC bytes before, count at data - 4);
// the shared empty string is left alone, and `scratch` is the stack byte handed to the deallocator.
static void release_string_707(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    constexpr u32 empty_header = 0x08D74FD0u;
    const u32 header = data - 0xCu;
    give(ctx, empty_header);
    if (header == empty_header) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

// Takes the object out of the temporary holder, converts it with 0x0884177C and destroys the holder.
static u32 unwrap_707(Runtime &rt, AllegrexContext &ctx, u32 holder) {
    const u32 value = word(rt, holder);
    if (value == 0u) call(rt, ctx, guest::null_object_check, {0x08C9C584u});
    const u32 result = call(rt, ctx, 0x0884177Cu, {value});
    call(rt, ctx, guest::holder_destroy, {holder});
    return result;
}

// Stores the temporary holder's object in `target`, then destroys the temporary.
static void move_to_holder_707(Runtime &rt, AllegrexContext &ctx, u32 target, u32 temporary) {
    if (target != temporary) call(rt, ctx, guest::holder_reset, {target, word(rt, temporary)});
    call(rt, ctx, guest::holder_destroy, {temporary});
}

// The four bytes of a word in reverse order.
static u32 reverse_bytes_707(u32 value) {
    return value << 24 | (value & 0x0000FF00u) << 8 | (value >> 8 & 0x0000FF00u) | value >> 24;
}

} // namespace

// Fills a table of 8-byte pairs with 0x08930338 and returns the pair of entry `index` (a3): the one at +0 for selector
// (a2) 0, the one at +0x18 for selector 1 or 2; -1 / -1 for any other selector or when the call fails.
void func_0883A3DC(Runtime &rt, AllegrexContext &ctx) {
    const s32 selector = signed_of(argument(ctx, 2));
    const u32 index = argument(ctx, 3);
    GuestFrame frame(ctx, 0x60u);
    if (call(rt, ctx, 0x08930338u, {argument(ctx, 0), argument(ctx, 1), frame.at(0u), index}) != 0u) {
        const u32 entry = frame.at(0u) + index * 8u;
        if (selector == 0) {
            give_pair(ctx, word(rt, entry), word(rt, entry + 4u));
            return;
        }
        if (selector > 0 && selector < 3) {
            give_pair(ctx, word(rt, entry + 0x18u), word(rt, entry + 0x1Cu));
            return;
        }
    }
    give_pair(ctx, 0xFFFFFFFFu, 0xFFFFFFFFu);
}

// With a positive count (a1), assigns the first entry of the list (a2) to the holder `object` (a0): as it is when it is
// an instance of the 0x08A6BF34 class, otherwise through a new object built from its virtual +0x50 value.
void func_0883EB00(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 list = argument(ctx, 2);
    GuestFrame frame(ctx, 0xB0u);
    if (count <= 0) return;
    const u32 first = word(rt, list);
    if (first == 0u) call(rt, ctx, guest::null_object_check, {0x08C9BD48u});
    const u32 wanted_class = call(rt, ctx, 0x08A6BF34u);
    if (call(rt, ctx, guest::isInstanceOf, {first, wanted_class}) != 0u) {
        if (list != object) call(rt, ctx, guest::holder_reset, {object, word(rt, list)});
        return;
    }
    const u32 element = word(rt, list);
    if (element == 0u) call(rt, ctx, guest::null_object_check, {0x08C9BD48u});
    call_virtual(rt, ctx, element, 0x50u, {element});
    call(rt, ctx, 0x0892FFE0u, {given(ctx), given_high(ctx), frame.at(0xCu), 0x80u});
    call(rt, ctx, 0x08B85EB8u, {frame.at(4u), frame.at(0xCu), frame.at(1u)});
    call(rt, ctx, 0x08A6D2D4u, {frame.at(8u), frame.at(4u)});
    const u32 made = word(rt, frame.at(8u));
    if (object != frame.at(8u)) call(rt, ctx, guest::holder_reset, {object, made});
    call(rt, ctx, guest::holder_destroy, {frame.at(8u)});
    release_string_707(rt, ctx, word(rt, frame.at(4u)), frame.at(0u));
}

// With count (a1) of 2 or more: looks up the value of the first holder of the pair `holders` (a2) and, when found, puts
// into `destination` (a0) the string 0x0883F508 formats with the second holder's virtual +0x3C result.
void func_0883F73C(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 holders = argument(ctx, 2);
    const bool too_few = signed_of(argument(ctx, 1)) < 2;
    GuestFrame frame(ctx, 0x50u);
    if (too_few) return;
    u32 first = word(rt, holders);
    if (first == 0u) call(rt, ctx, guest::null_object_check, {0x08C9BD48u});
    const u32 wanted_class = call(rt, ctx, 0x08A6BF34u);
    const bool is_instance = call(rt, ctx, guest::isInstanceOf, {first, wanted_class}) != 0u;
    first = word(rt, holders);
    if (first == 0u) call(rt, ctx, guest::null_object_check, {0x08C9BD48u});
    u32 key_low, key_high;
    if (is_instance) {
        call_virtual(rt, ctx, first, 0xCu, {frame.at(8u), first});
        const u64 key = call_wide(rt, ctx, 0x08930308u, {word(rt, frame.at(8u))});
        key_low = static_cast<u32>(key);
        key_high = static_cast<u32>(key >> 32);
        release_string_707(rt, ctx, word(rt, frame.at(8u)), frame.at(0u));
    } else {
        key_low = call_virtual(rt, ctx, first, 0x50u, {first});
        key_high = given_high(ctx);
    }
    const u32 state = frame.at(0x10u);
    call(rt, ctx, 0x08931B74u, {state});
    if (call(rt, ctx, 0x08931D70u, {state, 0u, key_low, key_high}) != 0u) {
        const u32 second = word(rt, holders + 4u);
        if (second == 0u) call(rt, ctx, guest::null_object_check, {0x08C9BD48u});
        const u32 value = call_virtual(rt, ctx, second, 0x3Cu, {second});
        const u32 text = frame.at(4u);
        call(rt, ctx, 0x0883F508u, {text, state, value});
        if (destination != text) call(rt, ctx, guest::holder_reset, {destination, word(rt, text)});
        call(rt, ctx, guest::holder_destroy, {text});
    }
    call(rt, ctx, 0x08931C38u, {state});
}

// Calls 0x08841784 with the fixed arguments 1 and 0xFFFF.
void func_088417D4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08841784u, {1u, 0xFFFFu});
}

// Puts into the holder `target` (a0) a new integer object with the value 0x0888FC14 gives for the object that
// 0x088418B4 reads from a1.
void func_08841BD4(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x088418B4u, {frame.at(4u), argument(ctx, 1)});
    const u32 object = unwrap_707(rt, ctx, frame.at(4u));
    const u32 record = call(rt, ctx, 0x0888EB9Cu, {object});
    const u32 value = call(rt, ctx, 0x0888FC14u, {record});
    call(rt, ctx, guest::new_integer_object, {frame.at(0u), value});
    move_to_holder_707(rt, ctx, target, frame.at(0u));
}

// Puts into the holder `target` (a0) a new integer object with the byte-reversed word at +0xE0 of the record of the
// object that 0x088418B4 reads from a1.
void func_08842018(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x088418B4u, {frame.at(4u), argument(ctx, 1)});
    const u32 object = unwrap_707(rt, ctx, frame.at(4u));
    const u32 record = call(rt, ctx, 0x0888EB9Cu, {object});
    call(rt, ctx, guest::new_integer_object, {frame.at(0u), reverse_bytes_707(word(rt, record + 0xE0u))});
    move_to_holder_707(rt, ctx, target, frame.at(0u));
}

// Puts into the holder `target` (a0) a new integer object with one entry of the word table at +0x78 of the object's
// record: the index is 0x0888EB74's, or with a positive count (a2) the virtual +0x3C of the holder a3; never below 0.
void func_08842604(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x088418B4u, {frame.at(4u), argument(ctx, 1)});
    const u32 object = unwrap_707(rt, ctx, frame.at(4u));
    const u32 record = call(rt, ctx, 0x0888EB9Cu, {object});
    s32 index = signed_of(call(rt, ctx, 0x0888EB74u, {object}));
    if (count > 0) {
        const u32 subject = word(rt, holder);
        if (subject == 0u) call(rt, ctx, guest::null_object_check, {0x08C9C520u});
        index = signed_of(call_virtual(rt, ctx, subject, 0x3Cu, {subject}));
    }
    if (index < 0) index = 0;
    const u32 value = reverse_bytes_707(word(rt, record + static_cast<u32>(index) * 4u + 0x78u));
    give(ctx, 0u);
    call(rt, ctx, guest::new_integer_object, {frame.at(0u), value});
    move_to_holder_707(rt, ctx, target, frame.at(0u));
}

// Like 0x08842604 with the halfword table at +0x70: the entry is byte-reversed as a word and then shifted down 16
// (arithmetic).
void func_08842804(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x088418B4u, {frame.at(4u), argument(ctx, 1)});
    const u32 object = unwrap_707(rt, ctx, frame.at(4u));
    const u32 record = call(rt, ctx, 0x0888EB9Cu, {object});
    s32 index = signed_of(call(rt, ctx, 0x0888EB74u, {object}));
    if (count > 0) {
        const u32 subject = word(rt, holder);
        if (subject == 0u) call(rt, ctx, guest::null_object_check, {0x08C9C520u});
        index = signed_of(call_virtual(rt, ctx, subject, 0x3Cu, {subject}));
    }
    if (index < 0) index = 0;
    const u32 entry = u16_at(rt, record + static_cast<u32>(index) * 2u + 0x70u);
    const s32 value = signed_of(reverse_bytes_707(entry)) >> 16;
    give(ctx, 0u);
    call(rt, ctx, guest::new_integer_object, {frame.at(0u), static_cast<u32>(value)});
    move_to_holder_707(rt, ctx, target, frame.at(0u));
}

// Calls 0x088429A0 on the object held in the global at 0x08CE2C38.
void func_08842CAC(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CE0000u);
    tail_call(ctx, 0x088429A0u, {word(rt, 0x08CE2C38u)});
}

// Calls 0x08843414 with the fixed arguments 1 and 0xFFFF.
void func_08843464(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08843414u, {1u, 0xFFFFu});
}

// Registers the script class `self` (a0): names it through its virtual +0x108, takes a weak reference of the
// 0x08A76A94 object into +0x38 and registers its constants, methods and attributes.
void func_08843F8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 name = frame.at(4u);
    const u32 table = word(rt, self);
    const u32 set_name = word(rt, table + 0x108u);
    give(ctx, table);
    call(rt, ctx, 0x08B85EB8u, {name, 0x08C9C7CCu, frame.at(1u)});
    call_pointer(rt, ctx, set_name, {self, name});
    release_string_707(rt, ctx, word(rt, name), frame.at(0u));
    const u32 made = call(rt, ctx, 0x08A76A94u);
    if (made != 0u) call(rt, ctx, guest::object_retain_weak, {made});
    const u32 previous = word(rt, self + 0x38u);
    if (previous != 0u) call(rt, ctx, guest::object_release_weak, {previous});
    put(rt, self + 0x38u, made);
    call(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x08844338u});
    call(rt, ctx, 0x08B8A004u, {self, 0x08CF6F24u, 0x0884340Cu});
    call(rt, ctx, 0x08B87108u, {self, 0x08C9C820u, 0x08843978u});
    call(rt, ctx, 0x08B87108u, {self, 0x08C9C82Cu, 0x08843924u});
    call(rt, ctx, 0x08B87108u, {self, 0x08C9C838u, 0x088438D0u});
    call(rt, ctx, 0x08B87108u, {self, 0x08C9C850u, 0x08843BD0u});
    call(rt, ctx, 0x08B878E8u, {self, 0x08C9C864u, 0x08843D64u, 0x08843D64u});
    call(rt, ctx, 0x08B878E8u, {self, 0x08C9C878u, 0x08843DF4u, 0x08843838u});
    call(rt, ctx, 0x08B878E8u, {self, 0x08C9C890u, 0x08843E7Cu, 0x088437A0u});
    call(rt, ctx, 0x08B878E8u, {self, 0x08C9C8A0u, 0x08843F04u, 0x08843708u});
    call(rt, ctx, 0x08B878E8u, {self, 0x08C9C8B4u, 0x08843680u, 0x088435E8u});
}

// Registers (0x08843F8C) the class object held in the global at 0x08CE2C54.
void func_08844174(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CE0000u);
    tail_call(ctx, 0x08843F8Cu, {word(rt, 0x08CE2C54u)});
}

} // namespace st_0883A3DC
} // namespace gt::game

GT_DECOMP(0x0883A3DCu, gt::game::st_0883A3DC::func_0883A3DC, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x0883EB00u, gt::game::st_0883A3DC::func_0883EB00, gt::ReturnKind::Word);
GT_DECOMP(0x0883F73Cu, gt::game::st_0883A3DC::func_0883F73C, gt::ReturnKind::Word);
GT_DECOMP(0x088417D4u, gt::game::st_0883A3DC::func_088417D4, gt::ReturnKind::Word);
GT_DECOMP(0x08841BD4u, gt::game::st_0883A3DC::func_08841BD4, gt::ReturnKind::Word);
GT_DECOMP(0x08842018u, gt::game::st_0883A3DC::func_08842018, gt::ReturnKind::Word);
GT_DECOMP(0x08842604u, gt::game::st_0883A3DC::func_08842604, gt::ReturnKind::Word);
GT_DECOMP(0x08842804u, gt::game::st_0883A3DC::func_08842804, gt::ReturnKind::Word);
GT_DECOMP(0x08842CACu, gt::game::st_0883A3DC::func_08842CAC, gt::ReturnKind::Word);
GT_DECOMP(0x08843464u, gt::game::st_0883A3DC::func_08843464, gt::ReturnKind::Word);
GT_DECOMP(0x08843F8Cu, gt::game::st_0883A3DC::func_08843F8C, gt::ReturnKind::Word);
GT_DECOMP(0x08844174u, gt::game::st_0883A3DC::func_08844174, gt::ReturnKind::Word);
