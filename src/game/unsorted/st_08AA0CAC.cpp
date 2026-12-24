// Structured rewrites of functions from 08AA0CAC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AA0CAC {

using namespace gt::game::structured;

namespace {

// The epilogue of the original loads ra and the s-registers back from the frame, so a callee that writes over those slots changes
// what the caller gets: this stores them where the prologue does and reads them back when it goes out of scope.
class FrameRegisters_r2146 {
public:
    FrameRegisters_r2146(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame,
                         std::initializer_list<std::pair<unsigned, u32>> slots)
        : rt_(rt), ctx_(ctx) {
        for (const auto &[reg, offset] : slots) {
            regs_[count_] = reg;
            addresses_[count_] = frame.at(offset);
            put(rt, addresses_[count_], ctx.gpr[reg]);
            ++count_;
        }
    }
    ~FrameRegisters_r2146() {
        for (unsigned i = 0u; i < count_; ++i) ctx_.gpr[regs_[i]] = word(rt_, addresses_[i]);
    }
    FrameRegisters_r2146(const FrameRegisters_r2146 &) = delete;
    FrameRegisters_r2146 &operator=(const FrameRegisters_r2146 &) = delete;

private:
    Runtime &rt_;
    AllegrexContext &ctx_;
    unsigned regs_[10] = {};
    u32 addresses_[10] = {};
    unsigned count_ = 0u;
};

// Drops one reference to the string whose characters are at `data` (header 0xC bytes before; the shared empty string is
// never freed). `allocator` is the scratch address the free helper gets.
static void release_string_r2146(Runtime &rt, AllegrexContext &ctx, u32 data, u32 allocator) {
    const u32 header = data - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, allocator});
}

} // namespace

// Dispatches on the mode (a1): 0 calls 0x08B77D5C(0); 1 calls the object at *a2's vtable slot 0x3C and passes its
// result to 0x08B77D5C. v0 is 1 unless the last call left another value.
void func_08AA0CAC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const FrameRegisters_r2146 saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    if (argument(ctx, 1) == 0u) call(rt, ctx, 0x08B77D5Cu, {0u});
    give(ctx, 1u);
    if (argument(ctx, 1) != 1u) return;
    const u32 object = word(rt, argument(ctx, 2));
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB28D0u});
    const u32 result = call_virtual(rt, ctx, object, 0x3Cu, {object});
    call(rt, ctx, 0x08B77D5Cu, {result});
}

// `self` (a0) and `ref` (a1, a pointer to an object): with a null *ref tail-calls 0x08AAAB6C(self, word(0x08CDF804)).
// Otherwise gets r = (*ref)->vtable[0xEC](*ref), handler = 0x08AA9AC8(self, r), calls *ref's vtable +0xEC again
// (reporting a null *ref through 0x08A5BB7C with 0x08CB30B8), hands that to 0x08AAAB6C(self, r2), and tail-calls
// handler->vtable[8](handler, self, ref).
void func_08AAACF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 ref = argument(ctx, 1);
    if (word(rt, ref) == 0u) {
        give(ctx, 0u);
        tail_call(ctx, 0x08AAAB6Cu, {self, word(rt, 0x08CDF804u)});
        return;
    }
    u32 target, handler;
    {
        GuestFrame frame(ctx, 0x20u);
        const FrameRegisters_r2146 saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
        const u32 first = word(rt, ref);
        const u32 value = call_virtual(rt, ctx, first, 0xECu, {first});
        handler = call(rt, ctx, 0x08AA9AC8u, {self, value});
        const u32 second = word(rt, ref);
        if (second == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB30B8u});
        const u32 again = call_virtual(rt, ctx, second, 0xECu, {second});
        (void)call(rt, ctx, 0x08AAAB6Cu, {self, again});
        const u32 table = word(rt, handler);
        give(ctx, table);
        target = word(rt, table + 8u);
    }
    tail_call(ctx, target, {handler, self, ref});
}

// Loads a versioned record (self, out): below 13 name/number pairs into the map at +8, 13 one number, 14 and up a string
// vector at +0x38 read from a position elsewhere in the stream. Then 0x08AA9B68(self, out) and 0x08AA97D4(self).
void func_08AAB0B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    GuestFrame frame(ctx, 0x60u);
    const FrameRegisters_r2146 saved_registers(rt, ctx, frame,
        {{16u, 0x30u}, {17u, 0x34u}, {18u, 0x38u}, {19u, 0x3Cu}, {20u, 0x40u},
         {21u, 0x44u}, {22u, 0x48u}, {23u, 0x4Cu}, {30u, 0x50u}, {31u, 0x54u}});
    put(rt, frame.at(0x24u), out);
    u32 stream = word(rt, self + 4u);
    if (stream == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB30B0u});
    const u32 version = call(rt, ctx, 0x08A71C1Cu, {stream});
    put(rt, self + 0x44u, version);
    if (version < 0xDu) {
        u32 count;
        if (version < 0xCu) {
            call(rt, ctx, 0x08AA9D84u, {self});
            count = word(rt, self + 0x44u);
        } else {
            call(rt, ctx, 0x08AAA2C0u, {self});
            stream = word(rt, self + 4u);
            if (stream == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB30B0u});
            count = call(rt, ctx, 0x08A71C1Cu, {stream});
        }
        if (count != 0u) {
            const u32 map = self + 8u;
            const u32 end = self + 0xCu;
            const u32 key = frame.at(0xCu);
            const u32 pair = frame.at(0x18u);
            put(rt, frame.at(0x28u), end);
            for (u32 i = 0u; i != count; ++i) {
                u32 current = word(rt, self + 4u);
                if (current == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB30B0u});
                call(rt, ctx, 0x08C33360u, {key, current});
                current = word(rt, self + 4u);
                if (current == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB30B0u});
                const u32 number = call(rt, ctx, 0x08A71C1Cu, {current});
                const u32 found = call(rt, ctx, 0x08C316C8u, {map, key});
                if (found == word(rt, frame.at(0x28u))) {
                    const u32 value = call(rt, ctx, 0x08B62344u, {0xCu});
                    put(rt, frame.at(0x20u), value);
                    put(rt, value + 8u, number);
                    put(rt, value + 4u, 0u);
                    put(rt, value, 0x08CD5368u);
                    const u32 position = call(rt, ctx, 0x08C31D6Cu, {map, key});
                    u32 entry = position;
                    bool insert = position == found;
                    if (!insert) {
                        // Shorter length first, then the length difference decides.
                        const u32 text = word(rt, key);
                        const u32 length = word(rt, text - 0xCu);
                        put(rt, frame.at(0x10u), length);
                        const u32 node_text = word(rt, position + 0x10u);
                        const u32 node_length = word(rt, node_text - 0xCu);
                        const u32 shorter_slot = node_length < length ? frame.at(0x14u) : frame.at(0x10u);
                        put(rt, frame.at(0x14u), node_length);
                        const u32 shorter = word(rt, shorter_slot);
                        s32 order = signed_of(call(rt, ctx, guest::memcmp, {text, word(rt, position + 0x10u), shorter}));
                        if (order == 0) order = signed_of(length - node_length);
                        insert = order < 0;
                    }
                    if (insert) {
                        call(rt, ctx, 0x08B88F44u, {pair, key});
                        put(rt, pair + 4u, 0u);
                        entry = call(rt, ctx, 0x08C335FCu, {map, position, pair});
                        const u32 data = word(rt, pair);
                        release_string_r2146(rt, ctx, data, frame.at(3u));
                    }
                    put(rt, entry + 0x14u, word(rt, frame.at(0x20u)));
                }
                const u32 data = word(rt, key);
                release_string_r2146(rt, ctx, data, frame.at(2u));
            }
        }
    } else if (version < 0xEu) {
        call(rt, ctx, 0x08AAA2C0u, {self});
        stream = word(rt, self + 4u);
        if (stream == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB30B0u});
        call(rt, ctx, 0x08A71C1Cu, {stream});
    } else {
        call(rt, ctx, 0x08AAA2C0u, {self});
        stream = word(rt, self + 4u);
        if (stream == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB30B0u});
        const u32 target = call(rt, ctx, 0x08C31354u, {stream});
        stream = word(rt, self + 4u);
        if (stream == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB30B0u});
        const u32 saved = call_virtual(rt, ctx, stream, 0x118u, {stream});
        stream = word(rt, self + 4u);
        if (stream == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB30B0u});
        call_virtual(rt, ctx, stream, 0x114u, {stream, target});
        stream = word(rt, self + 4u);
        if (stream == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB30B0u});
        const u32 count = call(rt, ctx, 0x08A71C1Cu, {stream});
        const u32 vector = self + 0x38u;
        const u32 finish = word(rt, vector + 4u);
        const u32 begin = word(rt, self + 0x38u);
        const u32 size = static_cast<u32>(signed_of(finish - begin) >> 2);
        const u32 fill = frame.at(4u);
        if (count < size) {
            put(rt, fill, 0x08D74FDCu);
            call(rt, ctx, 0x08C311E0u, {vector, begin + count * 4u, word(rt, self + 0x3Cu), begin});
        } else {
            put(rt, fill, 0x08D74FDCu);
            call(rt, ctx, 0x08C30F28u, {vector, word(rt, self + 0x3Cu), count - size, fill});
        }
        release_string_r2146(rt, ctx, word(rt, fill), frame.at(1u));
        const u32 text = frame.at(8u);
        for (u32 i = 0u; i != count; ++i) {
            const u32 first = word(rt, self + 0x38u);
            const u32 stream_inner = word(rt, self + 4u);
            const u32 slot = first + i * 4u;
            if (stream_inner == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB30B0u});
            call(rt, ctx, 0x08C33360u, {text, stream_inner});
            call(rt, ctx, 0x08B855E0u, {slot, text});
            release_string_r2146(rt, ctx, word(rt, text), frame.at(0u));
        }
        const u32 restore = word(rt, self + 4u);
        if (restore == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB30B0u});
        call_virtual(rt, ctx, restore, 0x114u, {restore, saved});
    }
    call(rt, ctx, 0x08AA9B68u, {self, word(rt, frame.at(0x24u))});
    call(rt, ctx, 0x08AA97D4u, {self});
}

// Looks up slot `index` (a0) in the pool table at 0x08D40674 (count at +0x28, base at +0x24, 0x100 bytes per slot): a
// valid index whose slot has bit 0 of +0xC set and bit 1 of +0x8B clear is returned. Otherwise reports through
// 0x08AD83B8 when `report` (a1) is set and the flag word at 0x08CDFB3C has bit 1, then returns 0.
void func_08ADDD88(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kPool = 0x08D40674u;
    const u32 index = argument(ctx, 0);
    const u32 report = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const FrameRegisters_r2146 saved(rt, ctx, frame, {{31u, 0x0u}});
    if (signed_of(index) >= 0 && signed_of(word(rt, kPool + 0x28u) - 1u) >= signed_of(index)) {
        const u32 slot = word(rt, kPool + 0x24u) + index * 0x100u;
        if ((word(rt, slot + 0xCu) & 1u) != 0u && (u8_at(rt, slot + 0x8Bu) & 2u) == 0u) {
            give(ctx, slot);
            return;
        }
    }
    if (report != 0u && (word(rt, 0x08CDFB3Cu) & 2u) != 0u) {
        call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB44u), 0x08C90FE4u, 0x6Au, 0x08C90FF0u, report, index});
    }
    give(ctx, 0u);
}

// Builds a 3-word block {kind, a1, 0} (kind 9 when a2 is zero, else 6) at the bottom of the frame: a nonzero a3 sends it to
// 0x08AE4568(object, block, a1, a3), otherwise to 0x08AE85E8(signed half at object+0x1A, block, a1).
void func_08AE4634(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 kind = argument(ctx, 2) == 0u ? 9u : 6u;
    const u32 direct = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    const FrameRegisters_r2146 saved(rt, ctx, frame, {{31u, 0x40u}});
    const u32 block = frame.at(0u);
    put(rt, block, kind);
    put(rt, block + 4u, value);
    put(rt, block + 8u, 0u);
    if (direct != 0u) {
        call(rt, ctx, 0x08AE4568u, {object, block, value, direct});
    } else {
        call(rt, ctx, 0x08AE85E8u, {static_cast<u32>(s16_at(rt, object + 0x1Au)), block, value, direct});
    }
}

// (group, index, column, key, sub, t1, t2, flag): finds (0x08AE991C when sub and flag == 0 and key >= 0, else 0x08AE9798) and fills
// the 56-byte table entry (pointer at 0x08D40A3C) for the header at 0x08D40AC4 + (group*32 + column)*16; -1 when the index is negative.
void func_08AE9CD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 group = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 column = argument(ctx, 2);
    const u32 key = argument(ctx, 3);
    const u32 sub_id = argument(ctx, 4);
    const u32 extra5 = argument(ctx, 5);
    const u32 extra6 = argument(ctx, 6);
    const u32 flag = argument(ctx, 7);
    GuestFrame frame(ctx, 0x30u);
    const FrameRegisters_r2146 saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u},
                                       {21u, 0x14u}, {22u, 0x18u}, {23u, 0x1Cu}, {30u, 0x20u}, {31u, 0x24u}});
    const u32 header = ((group * 32u) + column) * 16u + 0x08D40AC4u;
    u32 sub = sub_id;
    if (flag != 0u || signed_of(key) < 0) sub = 0u;
    u32 found;
    if (sub != 0u) {
        found = call(rt, ctx, 0x08AE991Cu, {header, key, sub, extra5, extra6});
    } else {
        found = call(rt, ctx, 0x08AE9798u, {header, key, column, extra5, extra6});
    }
    if (signed_of(found) < 0) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    const u32 table = word(rt, 0x08D40A3Cu);
    u32 entry = table + (found * 8u - found) * 8u;
    const u32 id = word(rt, entry);
    put(rt, header + 0xCu, signed_of(word(rt, header + 4u)) < signed_of(id + 1u) ? word(rt, header) : id + 1u);
    u32 flags = u8_at(rt, entry + 4u);
    u32 merged = flags | 1u;
    if ((flags & 1u) != 0u) {
        u32 function = word(rt, entry + 0x10u);
        if (function != 0u) {
            s32 replacement = -1;
            if (sub != 0u) {
                replacement = signed_of(call(rt, ctx, 0x08AE9798u, {header, key}));
                function = word(rt, entry + 0x10u);
            }
            call_pointer(rt, ctx, function, {word(rt, entry), word(rt, entry + 0x14u), static_cast<u32>(~replacement) >> 31});
            if (replacement >= 0) entry = word(rt, 0x08D40A3Cu) + (static_cast<u32>(replacement) * 8u - static_cast<u32>(replacement)) * 8u;
            flags = u8_at(rt, entry + 4u);
            merged = flags | 1u;
        }
    }
    put8(rt, entry + 4u, merged);
    put(rt, entry + 0x28u, 0u);
    put(rt, entry + 0x2Cu, 0u);
    put(rt, entry + 0x30u, 0u);
    put(rt, entry + 0x34u, 0u);
    put16(rt, entry + 6u, key);
    put(rt, entry + 8u, sub);
    put(rt, entry + 0x18u, group);
    put16(rt, entry + 0x20u, index);
    put16(rt, entry + 0x22u, flag);
    put(rt, entry + 0xCu, 0u);
    put(rt, entry + 0x10u, 0u);
    put(rt, entry + 0x14u, 0u);
    give(ctx, word(rt, entry));
}

} // namespace st_08AA0CAC
} // namespace gt::game

GT_DECOMP(0x08AA0CACu, gt::game::st_08AA0CAC::func_08AA0CAC, gt::ReturnKind::Word);
GT_DECOMP(0x08AAACF4u, gt::game::st_08AA0CAC::func_08AAACF4, gt::ReturnKind::Word);
GT_DECOMP(0x08AAB0B4u, gt::game::st_08AA0CAC::func_08AAB0B4, gt::ReturnKind::Word);
GT_DECOMP(0x08ADDD88u, gt::game::st_08AA0CAC::func_08ADDD88, gt::ReturnKind::Word);
GT_DECOMP(0x08AE4634u, gt::game::st_08AA0CAC::func_08AE4634, gt::ReturnKind::Word);
GT_DECOMP(0x08AE9CD8u, gt::game::st_08AA0CAC::func_08AE9CD8, gt::ReturnKind::Word);
