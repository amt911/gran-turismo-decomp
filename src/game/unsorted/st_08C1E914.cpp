// Structured rewrites of functions from 08C1E914 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C1E914 {

using namespace gt::game::structured;

namespace {

// Resolves a pointer to member {function or vtable offset, this offset << 1 | virtual} against base.
static u32 member_target_202(Runtime &rt, u32 base, u32 function, u32 encoded, u32 &adjusted) {
    adjusted = base + static_cast<u32>(signed_of(encoded) >> 1);
    if ((encoded & 1u) == 0u) return function;
    return word(rt, word(rt, adjusted) + function);
}

// Drops one use of the string whose characters start at data (header 0xC bytes below); the shared empty string is left alone.
static void release_string_202(Runtime &rt, AllegrexContext &ctx, u32 data, u32 tag) {
    const u32 header = data - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {header, tag});
}

} // namespace

// Calls the object's pointer to member at +0x14 on base (argument 1), then the one at +0x1C on what the first returns.
void func_08C1E914(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 base = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 encoded = word(rt, object + 0x18u);
    const u32 function = word(rt, object + 0x14u);
    u32 adjusted = 0u;
    const u32 target = member_target_202(rt, base, function, encoded, adjusted);
    give(ctx, (encoded & 1u) != 0u ? word(rt, adjusted) + function : 0u);
    const u32 result = call(rt, ctx, target, {adjusted, base, function, target});

    const u32 next_encoded = word(rt, object + 0x20u);
    const u32 next_function = word(rt, object + 0x1Cu);
    u32 next_adjusted = 0u;
    const u32 next_target = member_target_202(rt, result, next_function, next_encoded, next_adjusted);
    call_pointer(rt, ctx, next_target, {next_adjusted, result});
}

// Inserts a copy of the 0xC-byte value at position in the vector {begin, end, capacity end}, doubling the storage when full.
void func_08C1FC90(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    u32 end = word(rt, vector + 4u);
    if (end != word(rt, vector + 8u)) {
        if (end != 0u) {
            const u32 third = word(rt, end - 4u);
            const u32 second = word(rt, end - 8u);
            const u32 first = word(rt, end - 0xCu);
            put(rt, end + 8u, third);
            put(rt, end, first);
            put(rt, end + 4u, second);
            end = word(rt, vector + 4u);
        }
        const u32 last = end - 0xCu;
        const s32 moves = signed_of(last - position) / 12;
        put(rt, vector + 4u, end + 0xCu);
        const u32 third = word(rt, value + 8u);
        const u32 first = word(rt, value);
        const u32 second = word(rt, value + 4u);
        u32 destination = last;
        for (s32 i = 0; i < moves; ++i) {
            const u32 source = destination - 0xCu;
            const u32 moved_first = word(rt, source);
            const u32 moved_second = word(rt, source + 4u);
            const u32 moved_third = word(rt, source + 8u);
            put(rt, destination, moved_first);
            put(rt, destination + 4u, moved_second);
            put(rt, destination + 8u, moved_third);
            destination = source;
        }
        put(rt, position + 4u, second);
        put(rt, position, first);
        put(rt, position + 8u, third);
        give(ctx, first);
        return;
    }

    u32 size = static_cast<u32>(signed_of(end - word(rt, vector)) / 12);
    give(ctx, size);
    if (size == 0x15555555u) {
        call(rt, ctx, 0x08B5ADDCu, {0x08CB026Cu});
        size = given(ctx);
    }
    const u32 capacity = size == 0u ? 1u : size * 2u;
    const u32 bytes = size != 0u && capacity < size ? 0xFFFFFFFCu : capacity * 12u;
    const u32 storage = call(rt, ctx, 0x08A5BC20u, {bytes, 4u});
    const u32 slot = call(rt, ctx, 0x08C1FC50u, {word(rt, vector), position, storage, frame.at(2u)});
    if (slot != 0u) {
        const u32 third = word(rt, value + 8u);
        const u32 first = word(rt, value);
        const u32 second = word(rt, value + 4u);
        put(rt, slot + 8u, third);
        put(rt, slot, first);
        put(rt, slot + 4u, second);
    }
    const u32 new_end = call(rt, ctx, 0x08C1FC50u, {position, word(rt, vector + 4u), slot + 0xCu, frame.at(1u)});
    call(rt, ctx, 0x08C1FC40u, {word(rt, vector), word(rt, vector + 4u), frame.at(0u)});
    const u32 begin = word(rt, vector);
    const s32 words = signed_of(word(rt, vector + 8u) - begin) >> 2;
    if (begin != 0u) call(rt, ctx, 0x08A5BC54u, {begin, static_cast<u32>(words) * 4u, 4u});
    put(rt, vector + 8u, storage + bytes);
    put(rt, vector + 4u, new_end);
    put(rt, vector, storage);
    give(ctx, storage + bytes);
}

// Builds holders from the cell of the second argument through its object's virtuals (+0xC0, +0x60, +0xC4) and the data at this + 8.
void func_08C20540(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 cell = call(rt, ctx, 0x08A6158Cu, {source});
    call(rt, ctx, 0x08A76AA0u, {frame.at(0u)});
    u32 object = word(rt, cell);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB0284u});
    call_virtual(rt, ctx, object, 0xC0u, {object, frame.at(0u)});
    const u32 held = word(rt, frame.at(0u));
    if (held == 0u) call(rt, ctx, guest::null_object_check, {0x08CB0284u});
    call_virtual(rt, ctx, held, 0x60u, {frame.at(4u), held});
    call(rt, ctx, 0x08A76AA0u, {frame.at(8u)});
    call(rt, ctx, 0x08A7858Cu, {frame.at(8u), self + 8u, 1u, frame.at(4u)});
    object = word(rt, cell);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB0284u});
    call_virtual(rt, ctx, object, 0xC4u, {object, frame.at(4u)});
    call(rt, ctx, 0x08A61584u, {source, frame.at(8u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(8u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Appends to a string, once per element counted at this + 8, the text of the object in the second argument's cell, then stores it there.
void func_08C22B54(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    const s32 count = s32_at(rt, self + 8u);
    give(ctx, static_cast<u32>(count));
    put(rt, frame.at(0x10u), 0x08D74FD0u + 0xCu);
    if (count > 0) {
        s32 index = 0;
        do {
            const u32 cell = call(rt, ctx, 0x08A6158Cu, {target});
            const u32 object = word(rt, cell);
            ++index;
            if (object != 0u) {
                call_virtual(rt, ctx, object, 0xCu, {frame.at(8u), object});
                call(rt, ctx, 0x08B89124u, {frame.at(0xCu), frame.at(8u), frame.at(0x10u)});
                call(rt, ctx, 0x08B855E0u, {frame.at(0x10u), frame.at(0xCu)});
                release_string_202(rt, ctx, word(rt, frame.at(0xCu)), frame.at(2u));
                release_string_202(rt, ctx, word(rt, frame.at(8u)), frame.at(1u));
            }
        } while (index < s32_at(rt, self + 8u));
    }
    call(rt, ctx, 0x08A6D2D4u, {frame.at(4u), frame.at(0x10u)});
    call(rt, ctx, 0x08A61584u, {target, frame.at(4u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
    release_string_202(rt, ctx, word(rt, frame.at(0x10u)), frame.at(0u));
}

// Looks up an object from the key and this + 8, has its virtual +0x1C fill a holder for a default name, and stores that under the key.
void func_08C23080(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08A5D438u, {frame.at(4u)});
    call(rt, ctx, 0x08A76AB4u, {frame.at(8u), 0x08CF6ED8u});
    const u32 converted = call(rt, ctx, 0x08A61624u, {key});
    call(rt, ctx, 0x08A7FD4Cu, {converted, frame.at(4u), self + 8u});
    const u32 object = word(rt, frame.at(4u));
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB028Cu});
    const u32 vtable = word(rt, object);
    const u32 method = word(rt, vtable + 0x1Cu);
    give(ctx, vtable);
    call(rt, ctx, 0x08A76AA0u, {frame.at(0u)});
    call(rt, ctx, method, {object, frame.at(8u), frame.at(0u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    call(rt, ctx, 0x08A62C54u, {key, word(rt, frame.at(8u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(8u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
}

// Inserts a copy of value at position in the vector {begin, end, capacity end} of 4-byte holders, doubling the storage when full.
void func_08C25730(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    u32 end = word(rt, vector + 4u);
    if (end != word(rt, vector + 8u)) {
        if (end != 0u) {
            call(rt, ctx, 0x08A6972Cu, {end, end - 4u});
            end = word(rt, vector + 4u);
        }
        put(rt, vector + 4u, end + 4u);
        call(rt, ctx, 0x08A6972Cu, {frame.at(4u), value});
        const u32 top = word(rt, vector + 4u);
        const s32 moves = signed_of(top - 8u - position) >> 2;
        give(ctx, top - 8u - position);
        u32 destination = top - 8u;
        for (s32 i = 0; i < moves; ++i) {
            call(rt, ctx, 0x08A6A23Cu, {destination, destination - 4u});
            destination -= 4u;
        }
        call(rt, ctx, 0x08A6A23Cu, {position, frame.at(4u)});
        call(rt, ctx, 0x08A69D68u, {frame.at(4u)});
        return;
    }

    u32 size = static_cast<u32>(signed_of(end - word(rt, vector)) >> 2);
    give(ctx, size);
    if (size == 0x3FFFFFFFu) {
        call(rt, ctx, 0x08B5ADDCu, {0x08CB0DECu});
        size = given(ctx);
    }
    const u32 capacity = size == 0u ? 1u : size * 2u;
    const u32 bytes = size != 0u && capacity < size ? 0xFFFFFFFCu : capacity * 4u;
    const u32 storage = call(rt, ctx, 0x08A5BC20u, {bytes, 4u});
    const u32 slot = call(rt, ctx, 0x08C25298u, {word(rt, vector), position, storage, frame.at(2u)});
    if (slot != 0u) call(rt, ctx, 0x08A6972Cu, {slot, value});
    const u32 new_end = call(rt, ctx, 0x08C25298u, {position, word(rt, vector + 4u), slot + 4u, frame.at(1u)});
    call(rt, ctx, 0x08C24F98u, {word(rt, vector), word(rt, vector + 4u), frame.at(0u)});
    const u32 begin = word(rt, vector);
    const s32 words = signed_of(word(rt, vector + 8u) - begin) >> 2;
    if (begin != 0u) call(rt, ctx, 0x08A5BC54u, {begin, static_cast<u32>(words) * 4u, 4u});
    put(rt, vector + 8u, storage + bytes);
    put(rt, vector + 4u, new_end);
    put(rt, vector, storage);
    give(ctx, storage + bytes);
}

// Runs the two chained pointers to member (+0x14, +0x1C) from *source into a temporary holder, converts it and stores it in out.
void func_08C267E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 encoded = word(rt, self + 0x18u);
    const u32 base = word(rt, source);
    const u32 function = word(rt, self + 0x14u);
    u32 adjusted = 0u;
    const u32 target = member_target_202(rt, base, function, encoded, adjusted);
    const u32 result = call_pointer(rt, ctx, target, {adjusted, function, base, encoded});

    const u32 next_encoded = word(rt, self + 0x20u);
    const u32 next_function = word(rt, self + 0x1Cu);
    u32 next_adjusted = 0u;
    const u32 next_target = member_target_202(rt, result, next_function, next_encoded, next_adjusted);
    call_pointer(rt, ctx, next_target, {frame.at(0u), next_adjusted});
    call(rt, ctx, 0x08C25D4Cu, {frame.at(4u), frame.at(0u)});
    if (out != frame.at(4u)) call(rt, ctx, guest::holder_reset, {out, word(rt, frame.at(4u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Like 08C267E8, with a third holder built from argument 4 that the second member takes; the result is converted and stored in out.
void func_08C268C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    const u32 input = argument(ctx, 4);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08A76ABCu, {frame.at(8u), input});
    const u32 encoded = word(rt, self + 0x18u);
    const u32 base = word(rt, source);
    const u32 function = word(rt, self + 0x14u);
    u32 adjusted = 0u;
    const u32 target = member_target_202(rt, base, function, encoded, adjusted);
    if ((encoded & 1u) != 0u) give(ctx, word(rt, adjusted) + function);
    const u32 result = call(rt, ctx, target, {adjusted, encoded, function, target});

    const u32 next_encoded = word(rt, self + 0x20u);
    const u32 next_function = word(rt, self + 0x1Cu);
    u32 next_adjusted = 0u;
    const u32 next_target = member_target_202(rt, result, next_function, next_encoded, next_adjusted);
    call_pointer(rt, ctx, next_target, {frame.at(0u), next_adjusted, frame.at(8u)});
    call(rt, ctx, 0x08BF7C60u, {frame.at(4u), frame.at(0u)});
    if (out != frame.at(4u)) call(rt, ctx, guest::holder_reset, {out, word(rt, frame.at(4u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(8u)});
}

// Runs the two chained pointers to member from *source, the second taking a holder built from argument 4; converts and stores in out.
void func_08C269C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    const u32 input = argument(ctx, 4);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08A76ABCu, {frame.at(4u), input});
    const u32 encoded = word(rt, self + 0x18u);
    const u32 base = word(rt, source);
    const u32 function = word(rt, self + 0x14u);
    u32 adjusted = 0u;
    const u32 target = member_target_202(rt, base, function, encoded, adjusted);
    if ((encoded & 1u) != 0u) give(ctx, word(rt, adjusted) + function);
    const u32 result = call(rt, ctx, target, {adjusted, encoded, function, target});

    const u32 next_encoded = word(rt, self + 0x20u);
    const u32 next_function = word(rt, self + 0x1Cu);
    u32 next_adjusted = 0u;
    const u32 next_target = member_target_202(rt, result, next_function, next_encoded, next_adjusted);
    const u32 produced = call_pointer(rt, ctx, next_target, {next_adjusted, frame.at(4u)});
    call(rt, ctx, 0x08B8C564u, {frame.at(0u), produced});
    if (out != frame.at(0u)) call(rt, ctx, guest::holder_reset, {out, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
}

// Tree assignment: empties this (header at +4, root +8, leftmost +0xC, rightmost +0x10, count +0x14) and copies other into it. Returns this.
void func_08C280A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 other = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    if (self != other) {
        call(rt, ctx, 0x08C00860u, {self, word(rt, self + 8u)});
        const u32 header = self + 4u;
        put(rt, self + 0xCu, header);
        put(rt, self + 8u, 0u);
        put(rt, self + 0x10u, header);
        const u32 other_root = word(rt, other + 8u);
        put(rt, self + 0x14u, 0u);
        if (other_root != 0u) {
            u32 node = call(rt, ctx, 0x08C27F70u, {self, other_root, header});
            put(rt, self + 8u, node);
            while (word(rt, node + 8u) != 0u) node = word(rt, node + 8u);
            put(rt, self + 0xCu, node);
            node = word(rt, self + 8u);
            while (word(rt, node + 0xCu) != 0u) node = word(rt, node + 0xCu);
            put(rt, self + 0x10u, node);
            put(rt, self + 0x14u, word(rt, other + 0x14u));
        }
    }
    give(ctx, self);
}

// Erases the nodes [first, last) of the tree (header +4, root +8, leftmost +0xC, count +0x14); the whole range clears it at once.
void func_08C286C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 last = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 header = self + 4u;
    const u32 leftmost = word(rt, self + 0xCu);
    give(ctx, leftmost);
    if (leftmost == first && last == header) {
        call(rt, ctx, 0x08C28648u, {self, word(rt, self + 8u)});
        put(rt, self + 0x10u, header);
        put(rt, self + 0x14u, 0u);
        put(rt, self + 0xCu, header);
        put(rt, self + 8u, 0u);
        return;
    }
    u32 current = first;
    while (current != last) {
        const u32 next = call(rt, ctx, 0x08B5F100u, {current});
        const u32 erased = call(rt, ctx, 0x08B5F444u, {current, header});
        call(rt, ctx, guest::holder_destroy, {erased + 0x14u});
        call(rt, ctx, guest::holder_destroy, {erased + 0x10u});
        call(rt, ctx, 0x08A5BC54u, {erased, 0x18u, 4u});
        const u32 count = word(rt, self + 0x14u) - 1u;
        give(ctx, count);
        put(rt, self + 0x14u, count);
        current = next;
    }
}

} // namespace st_08C1E914
} // namespace gt::game

GT_DECOMP(0x08C1E914u, gt::game::st_08C1E914::func_08C1E914, gt::ReturnKind::Word);
GT_DECOMP(0x08C1FC90u, gt::game::st_08C1E914::func_08C1FC90, gt::ReturnKind::Word);
GT_DECOMP(0x08C20540u, gt::game::st_08C1E914::func_08C20540, gt::ReturnKind::Word);
GT_DECOMP(0x08C22B54u, gt::game::st_08C1E914::func_08C22B54, gt::ReturnKind::Word);
GT_DECOMP(0x08C23080u, gt::game::st_08C1E914::func_08C23080, gt::ReturnKind::Word);
GT_DECOMP(0x08C25730u, gt::game::st_08C1E914::func_08C25730, gt::ReturnKind::Word);
GT_DECOMP(0x08C267E8u, gt::game::st_08C1E914::func_08C267E8, gt::ReturnKind::Word);
GT_DECOMP(0x08C268C0u, gt::game::st_08C1E914::func_08C268C0, gt::ReturnKind::Word);
GT_DECOMP(0x08C269C8u, gt::game::st_08C1E914::func_08C269C8, gt::ReturnKind::Word);
GT_DECOMP(0x08C280A0u, gt::game::st_08C1E914::func_08C280A0, gt::ReturnKind::Word);
GT_DECOMP(0x08C286C4u, gt::game::st_08C1E914::func_08C286C4, gt::ReturnKind::Word);
