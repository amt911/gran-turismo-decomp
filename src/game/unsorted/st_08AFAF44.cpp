// Structured rewrites of functions from 08AFAF44 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AFAF44 {

using namespace gt::game::structured;

namespace {

// The caller's stack pointer (the word at entry sp holds the caller's first stack argument).
static u32 stack_pointer_400(AllegrexContext &ctx) {
    return ctx.gpr[29];
}

} // namespace

} // namespace st_08AFAF44
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AFAF44;

// Prepares the object self: runs virtual +0x14 with the caller's arguments, stores the config fields, calls the
// preparer at self+0x2C with 0x08B52B70, and on success stores a1/a2 and runs virtual +0x34. Returns 1 when prepared.
GT_FUNCTION(0x08AFAF44u, func_08AFAF44, Word, (Game &game, u32 self, u32 first, u32 second, u32 third, u32 arg4, u32 arg5, u32 arg6)) {
    Frame frame(game, 0x30u);
    call_virtual(game, self, 0x14u, {self, first, second, third, arg4, arg5, arg6});
    put(game, self + 0x28u, static_cast<s32>(arg5) < 2 ? 0u : arg5);
    put(game, self + 0xCu, arg4);
    put(game, frame.at(0u), arg6);
    const u32 result = func_08B52B70(game, self + 0x2Cu, first, second, third, arg4, arg5, 0u, 0u);
    const u32 prepared = result != 0u ? 1u : 0u;
    if (prepared != 0u) {
        put(game, self + 4u, first);
        put(game, self + 8u, second);
        call_virtual(game, self, 0x34u, {self, 0u, 0u, first, second});
    }
    return prepared;
}

// Constructor for self: runs 0x08AFB360(self), sets the vtable to 0x08CD77F0 and tail-calls 0x08B52B48(self + 0x2C).
GT_FUNCTION(0x08AFB4E8u, func_08AFB4E8, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        func_08AFB360(game, self);
        put(game, self, 0x08CD77F0u);
    }
    func_08B52B48(game, self + 0x2Cu);
}

// Walks the linked list starting at the halfword index in self + 0xEC (table at list + 0x44, 8 bytes per link),
// calling 0x08B016F4(list, link) for each link, then sets self + 0xEC to -1.
GT_FUNCTION(0x08AFD994u, func_08AFD994, Void, (Game &game, u32 self, u32 list)) {
    Frame frame(game, 0x50u);
    const s32 index = s16_at(game, self + 0xECu);
    if (index < 0) return;
    const u32 table_slot = list + 0x44u;
    u32 link = word(game, table_slot) + (static_cast<u32>(index) << 3);
    while (link != 0u) {
        const s32 halfword = s16_at(game, link + 6u);
        u32 next = 0u;
        if (halfword >= 0) next = word(game, table_slot) + (static_cast<u32>(halfword) << 3);
        func_08B016F4(game, list, link);
        link = next;
    }
    put16(game, self + 0xECu, 0xFFFFu);
}

// Builds count 16-byte entries at list from the table at self + 0xD8 (slice a3); returns the stack word at 0xE8.
// a0 = self, a1 = destination, a2 = index, a3 = slice, t0 = list, t1 = count, t2 = kind, t3 = other; stack: +0xE0..+0xEC.
GT_FUNCTION(0x08AFDA58u, func_08AFDA58, Word,
            (Game &game, u32 self, u32 arg1, u32 arg2, u32 slice, u32 list, s32 count, u32 kind, u32 other)) {
    Frame frame(game, 0xE0u);
    const u32 sp = frame.at(0u);
    put(game, sp + 0x98u, slice);
    put(game, sp + 0x90u, arg1);
    put(game, sp + 0x94u, arg2);
    put(game, sp + 0x9Cu, kind);
    const u32 base = word(game, self + 0xD8u) + slice * 0x200u + 0x80u;
    if (count > 0) {
        for (u32 i = 0u;; ++i) {
            const u32 slot = func_08B03170(game, base, word(game, sp + 0x9Cu), list, sp + 0x18u);
            if (static_cast<s32>(slot) >= 0) {
                put(game, sp + 0x14u, list);
                const u64 object = func_08C46034(game, self, sp + 0x14u);
                put(game, sp + 0x84u, static_cast<u32>(object >> 32));
                put(game, sp + 0x38u, static_cast<u32>(object >> 32));
                put(game, sp + 0x80u, static_cast<u32>(object));
                put(game, sp + 0x34u, static_cast<u32>(object));
                const u32 vector = word(game, static_cast<u32>(object >> 32));
                put_float(game, sp + 0x6Cu, float_at(game, vector));
                put_float(game, sp + 0x70u, float_at(game, vector + 4u));
                put_float(game, sp + 0x74u, float_at(game, vector + 8u));
                func_08BAC284(game, sp + 0x48u, static_cast<u32>(object), sp + 0x6Cu);
                const u64 placed = func_08BDCCB8(game, sp + 0x48u, self + 0x20u);
                put(game, sp + 0x84u, static_cast<u32>(placed >> 32));
                put(game, sp + 0x30u, static_cast<u32>(placed >> 32));
                put(game, sp + 0x80u, static_cast<u32>(placed));
                put(game, sp + 0x2Cu, static_cast<u32>(placed));
                func_08BAE2FC(game, sp + 0x54u, static_cast<u32>(placed), static_cast<u32>(placed >> 32));
                const u32 item = func_08C45D8C(game, base + (slot << 4) + 0xE0u);
                const u64 located = func_08BAE278(game, self, item);
                put(game, sp + 0x28u, static_cast<u32>(located >> 32));
                put(game, sp + 0x84u, static_cast<u32>(located >> 32));
                put(game, sp + 0x24u, static_cast<u32>(located));
                put(game, sp + 0x80u, static_cast<u32>(located));
                const u32 source = func_08BAE28C(game, sp + 0x24u);
                put(game, sp + 0x10u, source);
                func_08BAC284(game, sp + 0x6Cu, word(game, source), word(game, source + 4u));
                func_08BAE364(game, sp + 0x60u, sp + 0x6Cu);
                const u64 oriented = func_08BAC270(game, sp + 0x54u, other + 0x20u);
                put(game, sp + 0x80u, static_cast<u32>(oriented));
                put(game, sp + 0x84u, static_cast<u32>(oriented >> 32));
                put(game, sp + 0x1Cu, static_cast<u32>(oriented));
                put(game, sp + 0x20u, static_cast<u32>(oriented >> 32));
                func_08BAC428(game, sp + 0x3Cu, static_cast<u32>(oriented), static_cast<u32>(oriented >> 32));
                put(game, sp + 0x00u, word(game, sp + 0xE4u));
                put(game, sp + 0x04u, i);
                put(game, sp + 0x08u, sp + 0x3Cu);
                put(game, sp + 0x0Cu, sp + 0x60u);
                const u32 made = func_08B01F0C(game, word(game, sp + 0x90u), sp + 0xE8u, 1u, word(game, sp + 0x94u), word(game, sp + 0x98u), slot, sp + 0x48u, word(game, sp + 0xE0u));
                if (made == 0u) break;
                put_float(game, made + 0x30u, float_at(game, sp + 0x18u));
                const u32 first = word(game, self + 0xD8u);
                const u32 second = word(game, other + 0xD8u);
                const float sum_y = float_at(game, first + 0x68u) + float_at(game, second + 0x68u);
                const float sum_x = float_at(game, first + 0x64u) + float_at(game, second + 0x64u);
                put_float(game, made + 0x24u, sum_y * 0.5f);
                put_float(game, made + 0x28u, sum_x * 0.5f);
                const u32 first2 = word(game, self + 0xD8u);
                const u32 second2 = word(game, other + 0xD8u);
                put_float(game, made + 0x2Cu, float_at(game, first2 + 0x6Cu) * float_at(game, second2 + 0x6Cu));
                const u32 flags = word(game, sp + 0xECu);
                put(game, flags, word(game, flags) | (1u << (i & 31u)));
            }
            list += 0x10u;
            if (static_cast<u32>(count) == i + 1u) break;
        }
    }
    return word(game, sp + 0xE8u);
}

// Builds two stack keys and writes the 16-byte key of each record of the block at word(self+0xD8) + index*0x200 + 0x80
// into destination. a0 = self, a1 = destination, a2 = index, a3 = second, t0 = argument. Returns the record count.
GT_FUNCTION(0x08B0066Cu, func_08B0066C, Word, (Game &game, u32 self, u32 destination, u32 index, u32 second, u32 argument_value)) {
    Frame frame(game, 0x90u);
    const u64 key = func_08C45F08(game, second, argument_value);
    put(game, frame.at(0x60u), static_cast<u32>(key));
    put(game, frame.at(0x64u), static_cast<u32>(key >> 32));
    put(game, frame.at(0xCu), static_cast<u32>(key));
    put(game, frame.at(0x10u), static_cast<u32>(key >> 32));
    func_08C46184(game, frame.at(0x14u), static_cast<u32>(key), static_cast<u32>(key >> 32));
    const u32 record = word(game, self + 0xD8u) + index * 0x200u + 0x80u;
    const u32 end = record + bit_field(word(game, record + 0x1FCu), 8, 4) * 16u;
    put(game, frame.at(0u), record);
    if (end != record) {
        u32 current = record;
        while (current != end) {
            const u32 item = func_08C45D84(game, frame.at(0u));
            const u64 copy = func_08C45F1C(game, frame.at(0x14u), item);
            put(game, frame.at(4u), static_cast<u32>(copy));
            put(game, frame.at(8u), static_cast<u32>(copy >> 32));
            put(game, frame.at(0x60u), static_cast<u32>(copy));
            put(game, frame.at(0x64u), static_cast<u32>(copy >> 32));
            func_08C46A5C(game, destination, static_cast<u32>(copy), static_cast<u32>(copy >> 32));
            destination += 0x10u;
            current = word(game, frame.at(0u)) + 0x10u;
            put(game, frame.at(0u), current);
        }
    }
    return bit_field(word(game, record + 0x1FCu), 8, 4);
}

// Runs 0x08B01070(target, self), sets the target's half +6 to self's half +0x50, records the target's index in the
// table at self + 0x58 into self's +0x50 (and +0x52 when +0x50 was -1) and bumps the counter at +0x54. Returns the count.
GT_FUNCTION(0x08B016F4u, func_08B016F4, Void, (Game &game, u32 self, u32 target)) {
    Frame frame(game, 0x10u);
    func_08B01070(game, target, self);
    const u32 slot = self + 0x50u;
    put16(game, target + 6u, static_cast<u32>(s16_at(game, slot)));
    u32 index = 0xFFFFFFFFu;
    if (target != 0u) {
        const u32 difference = target - word(game, word(game, self + 0x58u));
        index = static_cast<u32>(static_cast<s16>(static_cast<s32>(difference) >> 3));
    }
    if (s16_at(game, slot) == -1) put16(game, slot + 2u, index);
    put16(game, slot, index);
    const u32 count = word(game, slot + 4u) + 1u;
    put(game, slot + 4u, count);
}

// Sets bit 0x80 of the entry's halfword at +0xE2 (entries of 0xF0 bytes from word(self)); when the bit was clear it
// resolves the entry through 0x08C46E38 and updates self+0x2C with 0x08C46DDC if it changed. Returns the halfword.
GT_FUNCTION(0x08B01778u, func_08B01778, Word, (Game &game, u32 self, u32 index)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), index);
    const u32 entry = word(game, self) + index * 0xF0u;
    u32 result = u16_at(game, entry + 0xE2u) & 0x80u;
    if (result == 0u) {
        const u32 value = func_08C46E38(game, word(game, self + 0x2Cu), word(game, self + 0x30u), frame.at(0u));
        if (value != word(game, self + 0x30u)) {
            func_08C46DDC(game, self + 0x2Cu, value);
        }
        result = u16_at(game, entry + 0xE2u) | 0x80u;
        put16(game, entry + 0xE2u, result);
    }
    return result;
}

} // namespace gt::game
