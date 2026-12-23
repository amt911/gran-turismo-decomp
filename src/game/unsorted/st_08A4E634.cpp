// Structured rewrites of functions from 08A4E634 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A4E634 {

using namespace gt::game::structured;

namespace {

// The position both string lookups below compute: the offset at +0x10 of the entry in `cell`, plus the word at strings+0x1C or,
// when that is 0, the word at +0xC of the object at strings+0x18.
static u32 string_position_094(Runtime &rt, AllegrexContext &ctx, u32 cell, u32 strings) {
    u32 entry = word(rt, cell);
    if (entry == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF594u});
    const u32 offset = word(rt, entry + 0x10u);
    u32 start = word(rt, strings + 0x1Cu);
    if (start == 0u) {
        const u32 fallback = word(rt, strings + 0x18u);
        if (fallback == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF540u});
        start = word(rt, fallback + 0xCu);
    }
    return start + offset;
}

} // namespace

// Formats argument 1 into the object (a0) through a 0x50-byte temporary: with bit 0x1000 of +0x58 set by 0x08B36358, else as a
// string with its length. Argument 2 goes to 0x08B36358; argument 3 is a byte flag. Returns what the writer returned.
void func_08A4E634(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 text = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    const u32 flag = argument(ctx, 3) & 0xFFu;
    const u32 inverted = flag ^ 1u;
    GuestFrame frame(ctx, 0x50u);
    call(rt, ctx, 0x08A4DEC8u, {frame.at(0u), object, inverted, flag});
    const u32 flags = word(rt, object + 0x58u);
    put(rt, object + 0x70u, 0xFFFFFFFFu);
    u32 result;
    if ((flags & 0x1000u) != 0u) {
        result = call(rt, ctx, 0x08B36358u, {frame.at(0u), text, value});
    } else {
        const u32 length = call(rt, ctx, guest::strlen, {text});
        result = call(rt, ctx, 0x08A4E084u, {frame.at(0u), text, length});
    }
    call(rt, ctx, 0x08A4E6F4u, {object, 0u, inverted});
    call(rt, ctx, 0x08A4DF28u, {frame.at(0u)});
    give(ctx, result);
}

// a0 = object, a1 = handle, a2 = option. A non-zero option makes one call; else a parameter block is filled from the first table
// entry whose key 0x08C1CDCC accepts (returns 0) and passed on. Returns the last call's result, or 0 when the status is set.
void func_08A4F8B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 handle = argument(ctx, 1);
    const u32 option = argument(ctx, 2);
    GuestFrame frame(ctx, 0xD0u);
    const u32 status = frame.at(0u);
    const u32 block = frame.at(4u);
    u32 result = 0u;
    if (option != 0u) {
        result = call(rt, ctx, 0x08C7AC90u, {handle, option, 0u, status});
        if (word(rt, status) != 0u) result = 0u;
    } else {
        constexpr u32 table = 0x08CDF64Cu;  // entries of 0x14 bytes, the key at +0x10
        call(rt, ctx, guest::memset, {block, 0u, 0xA8u});
        u32 key = word(rt, table + 0x10u);
        put(rt, block, 0x41200000u);  // 10.0f
        put16(rt, frame.at(0x1Eu), 2u);
        put16(rt, frame.at(0x18u), 0u);
        put16(rt, frame.at(0x1Au), 0u);
        for (u32 entry = table; key != 0u;) {
            if (call(rt, ctx, 0x08C1CDCCu, {object, key}) == 0u) {
                const u32 field_C = word(rt, entry + 0xCu);
                const u32 scale = word(rt, entry + 4u);
                const u32 field_0 = word(rt, entry);
                const u32 field_8 = word(rt, entry + 8u);
                put(rt, block, scale);
                put16(rt, frame.at(0x1Eu), field_0);
                put16(rt, frame.at(0x18u), field_8);
                put16(rt, frame.at(0x1Au), field_C);
                break;
            }
            entry += 0x14u;
            key = word(rt, entry + 0x10u);
        }
        const u32 prepared = call(rt, ctx, 0x08C7AC70u, {handle, block, status});
        if (word(rt, status) == 0u) {
            result = call(rt, ctx, 0x08C7ACA0u, {handle, prepared, 0u, status});
            if (word(rt, status) != 0u) result = 0u;
        }
    }
    give(ctx, result);
}

// a0 = object, a1 = a reference whose halfword at +4 picks the target: 0 the list at +0x10 (else +8), otherwise the one at +0xC,
// or, when that is null, the list at +8 with a new reference made by 0x08A4F5C0.
void func_08A50328(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 reference = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    if (u16_at(rt, reference + 4u) == 0u) {
        u32 target = word(rt, object + 0x10u);
        give(ctx, target);
        if (target == 0u) target = word(rt, object + 8u);
        call(rt, ctx, 0x08A4F750u, {target, reference});
        return;
    }
    const u32 child = word(rt, object + 0xCu);
    give(ctx, child);
    if (child != 0u) {
        call(rt, ctx, 0x08A510B4u, {child, reference});
        return;
    }
    const u32 list = word(rt, object + 8u);
    const u64 made = call_wide(rt, ctx, 0x08A4F5C0u, {0x20u, reference});
    const u32 low = static_cast<u32>(made);
    const u32 high = static_cast<u32>(made >> 32) & 0xFFFFu;
    put(rt, frame.at(0u), low);
    put16(rt, frame.at(4u), high);
    give(ctx, high);
    call(rt, ctx, 0x08A4F750u, {list, frame.at(0u), low});
}

// Releases the four children the container (a0) keeps at +0xC, +8, +4 and +0; the last one by a tail call.
void func_08A5058C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    u32 last;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 first = word(rt, object + 0xCu);
        give(ctx, first);
        if (first != 0u) {
            call(rt, ctx, 0x08A514DCu, {first});
            const u32 current = word(rt, object + 0xCu);
            if (current != 0u) {
                call(rt, ctx, 0x08B28BE0u, {current + 0x30u});
                call(rt, ctx, 0x08B64654u, {current});
            }
        }
        const u32 second = word(rt, object + 8u);
        if (second != 0u) {
            call(rt, ctx, 0x08A4FC60u, {second});
            call(rt, ctx, 0x08B64654u, {second});
        }
        const u32 third = word(rt, object + 4u);
        give(ctx, third);
        if (third != 0u) call(rt, ctx, 0x08C7AC88u, {third});
        last = word(rt, object);
        give(ctx, last);
    }
    if (last != 0u) tail_call(ctx, 0x08C7AC88u, {last});
}

// The map at a0+0x14: with a name (a1) erases the first node whose value has that name; with a null name destroys every value
// and empties the map.
void func_08A508E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 map = owner + 0x14u;
    const u32 header = map + 4u;
    const u32 size = word(rt, map + 0x14u);
    give(ctx, size);
    if (size == 0u) return;
    if (name != 0u) {
        for (u32 node = word(rt, map + 0xCu); node != header; node = call(rt, ctx, 0x08B5F16Cu, {node})) {
            const u32 value = word(rt, node + 0x10u);
            if (call(rt, ctx, guest::strcmp, {word(rt, value), name}) != 0u) continue;
            if (value != 0u) {
                call(rt, ctx, 0x08A4FC60u, {value});
                call(rt, ctx, 0x08B64654u, {value});
            }
            const u32 unlinked = call(rt, ctx, 0x08B5F444u, {node, header});
            call(rt, ctx, guest::free, {unlinked});
            const u32 remaining = word(rt, map + 0x14u) - 1u;
            put(rt, map + 0x14u, remaining);
            give(ctx, remaining);
            return;
        }
        return;
    }
    for (u32 node = word(rt, map + 0xCu); node != header; node = call(rt, ctx, 0x08B5F16Cu, {node})) {
        const u32 value = word(rt, node + 0x10u);
        if (value != 0u) {
            call(rt, ctx, 0x08A4FC60u, {value});
            call(rt, ctx, 0x08B64654u, {value});
        }
    }
    call(rt, ctx, 0x08C1CC2Cu, {map, word(rt, map + 8u)});
    put(rt, map + 0x10u, header);
    put(rt, map + 0xCu, header);
    put(rt, map + 8u, 0u);
    put(rt, map + 0x14u, 0u);
    // An empty map on the stack, exchanged with this one and then destroyed.
    put(rt, frame.at(0x10u), frame.at(4u));
    put(rt, frame.at(0x14u), 0u);
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(8u), 0u);
    put(rt, frame.at(0xCu), frame.at(4u));
    give(ctx, frame.at(4u));
    call(rt, ctx, 0x08C1CE44u, {map, frame.at(0u)});
    call(rt, ctx, 0x08C1CC2Cu, {frame.at(0u), word(rt, frame.at(8u))});
}

// Sets the renderer's default state and clears the object's (a0) fields +0x84..+0x90. Unless the table at 0x08CF68E8 has +0x6C
// set, stores the third and fourth words 0x08B551D0 returns, divided by the table's floats +8 and +0xC, at +0x7C and +0x80.
void func_08A50B8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put(rt, object + 0x84u, 0u);
    put(rt, object + 0x88u, 0u);
    put(rt, object + 0x8Cu, 0u);
    put16(rt, object + 0x90u, 0u);
    call(rt, ctx, 0x08B58874u, {0x8002u});
    call(rt, ctx, 0x08B58874u, {2u});
    call(rt, ctx, 0x08B54FB8u, {0x6Du});
    call(rt, ctx, 0x08B58718u, {0x44u}, {1.0f});
    call(rt, ctx, 0x08B55AACu, {2u, 0x8000u});
    call(rt, ctx, 0x08B55AACu, {0u, 1u});
    call(rt, ctx, 0x08B55AACu, {1u, 0u});
    call(rt, ctx, 0x08B55AACu, {5u, 1u});
    call(rt, ctx, 0x08B55AACu, {6u, 1u});
    call(rt, ctx, 0x08B55AACu, {4u, 1u});
    call(rt, ctx, 0x08B55AACu, {3u, 1u});
    call(rt, ctx, 0x08B55B90u);
    const u32 table = word(rt, 0x08CF68E8u);
    give(ctx, table);
    if (word(rt, table + 0x6Cu) != 0u) {
        call(rt, ctx, 0x08B569A0u, {frame.at(0u), frame.at(4u), frame.at(8u), frame.at(0xCu)});
        return;
    }
    call(rt, ctx, 0x08B551D0u, {frame.at(0u), frame.at(4u), frame.at(8u), frame.at(0xCu)});
    const float width = static_cast<float>(s32_at(rt, frame.at(8u)));
    const float divisor_x = float_at(rt, word(rt, 0x08CF68E8u) + 8u);
    const float height = static_cast<float>(s32_at(rt, frame.at(0xCu)));
    put_float(rt, object + 0x7Cu, width / divisor_x);
    const u32 current = word(rt, 0x08CF68E8u);
    put_float(rt, object + 0x80u, height / float_at(rt, current + 0xCu));
    give(ctx, current);
}

// Sets up the object at a0: makes a temporary string, passes it to the object's virtual +0x108, releases it, replaces the
// weakly held object at +0x38 with a new one and registers three handlers.
void func_08A52C1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 method = word(rt, word(rt, self) + 0x108u);
    const u32 string = frame.at(4u);
    call(rt, ctx, 0x08B85EB8u, {string, 0x08CAF4A8u, frame.at(1u)});
    call_pointer(rt, ctx, method, {self, string});
    const u32 characters = word(rt, string);
    const u32 header = characters - 0xCu;
    if (header != 0x08D74FD0u) {  // not the shared empty string
        if (signed_of(call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
        }
    }
    const u32 created = call(rt, ctx, 0x08A7BC7Cu);
    if (created != 0u) call(rt, ctx, guest::object_retain_weak, {created});
    const u32 old = word(rt, self + 0x38u);
    give(ctx, old);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});
    put(rt, self + 0x38u, created);
    call(rt, ctx, 0x08B8A004u, {self, 0x08CF6FE0u, 0x08A52F9Cu});
    call(rt, ctx, 0x08B8A004u, {self, 0x08CF6F34u, 0x08A52F9Cu});
    call(rt, ctx, 0x08B87108u, {self, 0x08CAF518u, 0x08A52EC4u});
}

// Builds into a0 from the source a1: a2 is a size (negative: skip the sized copy), a3 and t0 go to the second object's
// constructor. Returns a0.
void func_08A52D3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const s32 size = signed_of(argument(ctx, 2));
    const u32 option = argument(ctx, 3);
    const u32 extra = argument(ctx, 4);
    GuestFrame frame(ctx, 0x50u);
    const u32 record_holder = frame.at(0x14u);
    put(rt, frame.at(0x10u), source);
    call(rt, ctx, 0x08A52AA8u, {record_holder, frame.at(0x10u)});
    if (size >= 0) {
        const u32 block = call(rt, ctx, 0x08A5BC20u, {0x44u, 4u});
        call(rt, ctx, 0x08A5B70Cu, {block, record_holder, static_cast<u32>(size)});
        put(rt, frame.at(4u), block);
        call(rt, ctx, 0x08A52AB0u, {frame.at(0xCu), frame.at(4u)});
        call(rt, ctx, guest::holder_reset, {record_holder, word(rt, frame.at(0xCu))});
        call(rt, ctx, guest::holder_destroy, {frame.at(0xCu)});
    }
    const u32 record = word(rt, record_holder);
    if (record == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF4A8u});
    call_virtual(rt, ctx, record, 0x15Cu, {record, 0u});
    const u32 other = word(rt, record_holder);
    if (other == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF4A8u});
    const u32 answer = call_virtual(rt, ctx, other, 0x120u, {other});
    const u32 wrapper = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    call(rt, ctx, 0x08A56018u, {wrapper, 0u, answer, option, extra});
    put(rt, frame.at(0u), wrapper);
    call(rt, ctx, guest::holder_copy_2, {frame.at(8u), frame.at(0u)});
    call(rt, ctx, 0x08A57B54u, {destination, record_holder, frame.at(8u), 0u});
    call(rt, ctx, guest::holder_destroy, {frame.at(8u)});
    call(rt, ctx, guest::holder_destroy, {record_holder});
    give(ctx, destination);
}

// Stores in the holder a0 an object made by 0x08A52D3C from the source a1; its size is the virtual +0x3C of *a3 when a2 > 0,
// else -1.
void func_08A52F9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 reference = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    u32 size = 0xFFFFFFFFu;
    if (count > 0) {
        const u32 object = word(rt, reference);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF4B8u});
        size = call_virtual(rt, ctx, object, 0x3Cu, {object});
    }
    call(rt, ctx, 0x08A52A18u, {frame.at(0u), source});
    const u32 text = word(rt, frame.at(0u));
    if (text == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF4A8u});
    const u32 result = frame.at(4u);
    call(rt, ctx, 0x08A52D3Cu, {result, text, size, 0u, 0u});
    if (out != result) call(rt, ctx, guest::holder_reset, {out, word(rt, result)});
    call(rt, ctx, guest::holder_destroy, {result});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Looks up a3 in the tree at a1+0x38 and, when found, puts into the holder a0 the object built from that entry and the strings
// a2. Returns a0.
void func_08A54830(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 tree = argument(ctx, 1);
    const u32 strings = argument(ctx, 2);
    const u32 key = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08A76AA0u, {self});
    const u32 node = call(rt, ctx, 0x08C1D1ACu, {tree + 0x38u, key});
    if (node == tree + 0x3Cu) {
        give(ctx, self);
        return;
    }
    const u32 cell = node + 0x14u;
    const u32 position = string_position_094(rt, ctx, cell, strings);
    const u32 entry = word(rt, cell);
    if (entry == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF594u});
    call(rt, ctx, 0x08A57B54u, {frame.at(0u), entry + 0xCu, strings + 0x18u, position});
    const u32 list = word(rt, frame.at(0u));
    if (list == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF5E0u});
    const u32 copy = frame.at(4u);
    call(rt, ctx, 0x08A56884u, {copy, list});
    if (self != copy) call(rt, ctx, guest::holder_reset, {self, word(rt, copy)});
    call(rt, ctx, guest::holder_destroy, {copy});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    give(ctx, self);
}

// Looks up a2 in the tree at a0+0x38 and, when found, builds an object from that entry and the strings a1 and passes it with a3
// to 0x08A56824.
void func_08A54958(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 strings = argument(ctx, 1);
    const u32 key = argument(ctx, 2);
    const u32 output = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 node = call(rt, ctx, 0x08C1D1ACu, {self + 0x38u, key});
    if (node == self + 0x3Cu) return;
    const u32 cell = node + 0x14u;
    const u32 position = string_position_094(rt, ctx, cell, strings);
    const u32 entry = word(rt, cell);
    if (entry == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF594u});
    call(rt, ctx, 0x08A57B54u, {frame.at(0u), entry + 0xCu, strings + 0x18u, position});
    const u32 list = word(rt, frame.at(0u));
    if (list == 0u) call(rt, ctx, guest::null_object_check, {0x08CAF5E0u});
    call(rt, ctx, 0x08A56824u, {list, output});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

} // namespace st_08A4E634
} // namespace gt::game

GT_DECOMP(0x08A4E634u, gt::game::st_08A4E634::func_08A4E634, gt::ReturnKind::Word);
GT_DECOMP(0x08A4F8B4u, gt::game::st_08A4E634::func_08A4F8B4, gt::ReturnKind::Word);
GT_DECOMP(0x08A50328u, gt::game::st_08A4E634::func_08A50328, gt::ReturnKind::Word);
GT_DECOMP(0x08A5058Cu, gt::game::st_08A4E634::func_08A5058C, gt::ReturnKind::Word);
GT_DECOMP(0x08A508E0u, gt::game::st_08A4E634::func_08A508E0, gt::ReturnKind::Word);
GT_DECOMP(0x08A50B8Cu, gt::game::st_08A4E634::func_08A50B8C, gt::ReturnKind::Word);
GT_DECOMP(0x08A52C1Cu, gt::game::st_08A4E634::func_08A52C1C, gt::ReturnKind::Word);
GT_DECOMP(0x08A52D3Cu, gt::game::st_08A4E634::func_08A52D3C, gt::ReturnKind::Word);
GT_DECOMP(0x08A52F9Cu, gt::game::st_08A4E634::func_08A52F9C, gt::ReturnKind::Word);
GT_DECOMP(0x08A54830u, gt::game::st_08A4E634::func_08A54830, gt::ReturnKind::Word);
GT_DECOMP(0x08A54958u, gt::game::st_08A4E634::func_08A54958, gt::ReturnKind::Word);
