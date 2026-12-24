// Structured rewrites of functions from 08A8964C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A8964C {

using namespace gt::game::structured;

namespace {

// Drops one reference to the reference-counted string whose characters are at `data` (its header is 0xC bytes before; the
// shared empty string is never freed). `allocator` is the scratch address the free helper may read.
static void release_string_r2083(Runtime &rt, AllegrexContext &ctx, u32 data, u32 allocator) {
    const u32 header = data - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, allocator});
}

// True when the string at `key` sorts before the string at +0x10 of the map node: the shorter length first, then the
// length difference decides.
static bool key_before_node_r2083(Runtime &rt, AllegrexContext &ctx, u32 key, u32 node) {
    const u32 mine = word(rt, key);
    const u32 length = word(rt, mine - 0xCu);
    const u32 theirs = word(rt, node + 0x10u);
    const u32 their_length = word(rt, theirs - 0xCu);
    const u32 shorter = their_length < length ? their_length : length;
    const u32 compared = call(rt, ctx, guest::memcmp, {mine, theirs, shorter});
    return signed_of(compared != 0u ? compared : length - their_length) < 0;
}

} // namespace

// Builds a node at frame+4 through 0x08B85EB8, runs the virtual +0x108(self, frame+4), releases the node (0x08B60804 and
// maybe 0x08B8542C) unless it is the empty marker, calls 0x08A719AC, keeps the result in self+0x38 after 0x08A5BA08 on
// it and 0x08A5B930 on the old one, then registers two callbacks (0x08B8850C, 0x08B87108).
void func_08A8964C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 node = frame.at(4u);
    call(rt, ctx, 0x08B85EB8u, {node, 0x08CB1A40u, frame.at(0x1Cu)});
    call_virtual(rt, ctx, self, 0x108u, {self, node});
    const u32 head = word(rt, node);
    const u32 base = head - 0xCu;
    if (base != 0x08D74FD0u) {
        if (signed_of(call(rt, ctx, 0x08B60804u, {head - 4u, 0xFFFFFFFFu})) <= 0)
            call(rt, ctx, 0x08B8542Cu, {base, frame.at(0u)});
    }
    const u32 result = call(rt, ctx, 0x08A719ACu);
    if (result != 0u) call(rt, ctx, guest::object_retain_weak, {result});
    const u32 old = word(rt, self + 0x38u);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});
    put(rt, self + 0x38u, result);
    call(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x08A89528u});
    call(rt, ctx, 0x08B87108u, {self, 0x08CB1A4Cu, 0x08A89750u});
}

// Map assignment under the lock at self + 0x4C: stores `value` in the node of the string `key` in the tree at self + 0xC,
// inserting a node when the key is not there.
void func_08A9CB38(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x50u);
    call(rt, ctx, guest::heap_lock, {self + 0x4Cu});
    const u32 node = call(rt, ctx, 0x08C2FB58u, {self + 0xCu, key});
    if (self + 0x10u != node) {  // the lower bound is not the end node
        const u32 text = word(rt, key);
        const u32 length = word(rt, text - 0xCu);
        put(rt, frame.at(4u), length);
        const u32 node_text = word(rt, node + 0x10u);
        const u32 node_length = word(rt, node_text - 0xCu);
        put(rt, frame.at(8u), node_length);
        const u32 shorter = node_length < length ? node_length : length;
        s32 order = signed_of(call(rt, ctx, guest::memcmp, {text, node_text, shorter}));
        if (order == 0) order = signed_of(length - node_length);
        if (order >= 0) {
            put(rt, node + 0x14u, value);
            call(rt, ctx, guest::heap_unlock, {self + 0x4Cu});
            return;
        }
    }
    const u32 holder = frame.at(0xCu);
    call(rt, ctx, 0x08B88F44u, {holder, key});
    put(rt, frame.at(0x10u), 0u);
    const u32 fresh = call(rt, ctx, 0x08C2FED8u, {self + 0xCu, node, holder});
    const u32 data = word(rt, holder);
    release_string_r2083(rt, ctx, data, frame.at(0u));
    put(rt, fresh + 0x14u, value);
    call(rt, ctx, guest::heap_unlock, {self + 0x4Cu});
}

// Dispatches on the mode (a1): 0 calls 0x08B77D5C(0); 1 calls the object at *a2's vtable slot 0x3C and passes its
// result to 0x08B77D5C. v0 is 1 unless the last call left another value.
void func_08AA0CAC(Runtime &rt, AllegrexContext &ctx) {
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
    u32 target, handler;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 first = word(rt, ref);
        if (first == 0u) {
            give(ctx, 0u);
            tail_call(ctx, 0x08AAAB6Cu, {self, word(rt, 0x08CDF804u)});
        }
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
                if (found == end) {
                    const u32 value = call(rt, ctx, 0x08B62344u, {0xCu});
                    put(rt, frame.at(0x20u), value);
                    put(rt, value + 8u, number);
                    put(rt, value + 4u, 0u);
                    put(rt, value, 0x08CD5368u);
                    const u32 position = call(rt, ctx, 0x08C31D6Cu, {map, key});
                    u32 entry = position;
                    if (position == found || key_before_node_r2083(rt, ctx, key, position)) {
                        call(rt, ctx, 0x08B88F44u, {pair, key});
                        put(rt, pair + 4u, 0u);
                        entry = call(rt, ctx, 0x08C335FCu, {map, position, pair});
                        const u32 data = word(rt, pair);
                        release_string_r2083(rt, ctx, data, frame.at(3u));
                    }
                    put(rt, entry + 0x14u, word(rt, frame.at(0x20u)));
                }
                const u32 data = word(rt, key);
                release_string_r2083(rt, ctx, data, frame.at(2u));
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
        release_string_r2083(rt, ctx, word(rt, fill), frame.at(1u));
        const u32 text = frame.at(8u);
        for (u32 i = 0u; i != count; ++i) {
            const u32 first = word(rt, self + 0x38u);
            const u32 stream_inner = word(rt, self + 4u);
            const u32 slot = first + i * 4u;
            if (stream_inner == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB30B0u});
            call(rt, ctx, 0x08C33360u, {text, stream_inner});
            call(rt, ctx, 0x08B855E0u, {slot, text});
            release_string_r2083(rt, ctx, word(rt, text), frame.at(0u));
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
    if (signed_of(index) >= 0 && signed_of(word(rt, kPool + 0x28u) - 1u) >= signed_of(index)) {
        const u32 slot = word(rt, kPool + 0x24u) + index * 0x100u;
        if ((word(rt, slot + 0xCu) & 1u) != 0u && (u8_at(rt, slot + 0x8Bu) & 2u) == 0u) {
            give(ctx, slot);
            return;
        }
    }
    if (report != 0u && (word(rt, 0x08CDFB3Cu) & 2u) != 0u) {
        call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB44u), 0x08C90FE4u, 0x6Au, 0x08C90FF0u, index});
    }
    give(ctx, 0u);
}

} // namespace st_08A8964C
} // namespace gt::game

GT_DECOMP(0x08A8964Cu, gt::game::st_08A8964C::func_08A8964C, gt::ReturnKind::Word);
GT_DECOMP(0x08A9CB38u, gt::game::st_08A8964C::func_08A9CB38, gt::ReturnKind::Word);
GT_DECOMP(0x08AA0CACu, gt::game::st_08A8964C::func_08AA0CAC, gt::ReturnKind::Word);
GT_DECOMP(0x08AAACF4u, gt::game::st_08A8964C::func_08AAACF4, gt::ReturnKind::Word);
GT_DECOMP(0x08AAB0B4u, gt::game::st_08A8964C::func_08AAB0B4, gt::ReturnKind::Word);
GT_DECOMP(0x08ADDD88u, gt::game::st_08A8964C::func_08ADDD88, gt::ReturnKind::Word);
