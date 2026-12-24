// Structured rewrites of functions from 08A7951C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A7951C {

using namespace gt::game::structured;

namespace {

// Drops one reference to the string whose characters are at `data` (header 12 bytes before; the empty one is never freed).
static void release_string_r399(Runtime &rt, AllegrexContext &ctx, u32 data, u32 allocator) {
    const u32 header = data - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, allocator});
}

// True when the string at `key` sorts before the string at +0x10 of the map node (shorter length first, then the lengths).
static bool key_before_node_r399(Runtime &rt, AllegrexContext &ctx, u32 key, u32 node) {
    const u32 mine = word(rt, key);
    const u32 length = word(rt, mine - 0xCu);
    const u32 theirs = word(rt, node + 0x10u);
    const u32 their_length = word(rt, theirs - 0xCu);
    const u32 shorter = their_length < length ? their_length : length;
    const u32 compared = call(rt, ctx, guest::memcmp, {mine, theirs, shorter});
    return signed_of(compared != 0u ? compared : length - their_length) < 0;
}

} // namespace

// Copies the element array of `holder`'s object (virtual +0x7C count, +0x84 get) into a fresh array and passes it to
// `table`'s object virtual +0xCC(owner, count, begin) after a 0x08B856B0 pass; frees the array. Mode 0 (or a count of 0)
// only calls +0xCC(owner, 0, 0); any other mode returns 1.
void func_08A7951C(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 table = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    const u32 array = frame.at(4u);
    const u32 spare = frame.at(8u);
    if (mode == 0u) {
        u32 object = word(rt, table);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB0E38u});
        call_virtual(rt, ctx, object, 0xCCu, {object, owner, 0u, 0u});
        return;
    }
    if (mode != 1u) {
        give(ctx, 1u);
        return;
    }
    const u32 source = word(rt, holder);
    if (source == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB0E38u});
    const u32 count = call_virtual(rt, ctx, source, 0x7Cu, {source});
    if (count == 0u) {
        u32 object = word(rt, table);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB0E38u});
        call_virtual(rt, ctx, object, 0xCCu, {object, owner, 0u, 0u});
        return;
    }
    const u32 bytes = count << 2;
    put(rt, frame.at(0xCu), 0u);
    put(rt, frame.at(0x10u), 0u);
    put(rt, frame.at(0x14u), 0u);
    const u32 base = call(rt, ctx, 0x08A5BC20u, {bytes, 4u});
    put(rt, frame.at(0x14u), base + bytes);
    put(rt, frame.at(0xCu), base);
    put(rt, frame.at(0x10u), base);
    call(rt, ctx, 0x08A76AA0u, {array});
    call(rt, ctx, 0x08B85AF4u, {base, count, array, frame.at(1u)});
    call(rt, ctx, 0x08A5B9ECu, {array});
    const u32 begin = word(rt, frame.at(0xCu));
    put(rt, frame.at(0x10u), begin + bytes);
    for (u32 index = 0u; index != count; ++index) {
        const u32 element = begin + index * 4u;
        u32 current = word(rt, holder);
        if (current == 0u) {
            call(rt, ctx, 0x08A5BB7Cu, {0x08CB0E38u});
            current = word(rt, holder);
        }
        call_virtual(rt, ctx, current, 0x84u, {spare, current, index});
        if (element != spare) call(rt, ctx, 0x08A5BAD8u, {element, word(rt, spare)});
        call(rt, ctx, 0x08A5B9ECu, {spare});
    }
    u32 target = word(rt, table);
    if (target == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB0E38u});
    call_virtual(rt, ctx, target, 0xCCu, {target, owner, count, begin});
    call(rt, ctx, 0x08B856B0u, {word(rt, frame.at(0xCu)), word(rt, frame.at(0x10u)), frame.at(0u)});
    const u32 start = word(rt, frame.at(0xCu));
    const s32 elements = signed_of(word(rt, frame.at(0x14u)) - start) >> 2;
    if (start == 0u) {
        give(ctx, static_cast<u32>(elements));
        return;
    }
    call(rt, ctx, 0x08A5BC54u, {start, static_cast<u32>(elements) << 2, 4u});
}

// Builds a node at frame+4 through 0x08B85EB8, runs the virtual +0x108(self, frame+4), releases the node (0x08B60804
// and maybe 0x08B8542C) unless it is the empty marker, calls 0x08A719AC, keeps the result in self+0x38 after
// 0x08A5BA08 on it and 0x08A5B930 on the old one, then registers two callbacks (0x08B8850C, 0x08B87108).
void func_08A8964C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 node = frame.at(4u);
    call(rt, ctx, 0x08B85EB8u, {node, 0x08CB1A40u, frame.at(0x1Cu)});
    call_virtual(rt, ctx, self, 0x108u, {self, node});
    const u32 head = word(rt, node);
    const u32 base = head - 0xCu;
    if (base != 0x08D74FD0u) {
        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {head - 4u, 0xFFFFFFFFu})) <= 0)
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
    release_string_r399(rt, ctx, data, frame.at(0u));
    put(rt, fresh + 0x14u, value);
    call(rt, ctx, guest::heap_unlock, {self + 0x4Cu});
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
            give(ctx, 1u);
            call(rt, ctx, 0x08AA9D84u, {self});
            count = word(rt, self + 0x44u);
        } else {
            give(ctx, 0u);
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
                    if (position == found || key_before_node_r399(rt, ctx, key, position)) {
                        call(rt, ctx, 0x08B88F44u, {pair, key});
                        put(rt, pair + 4u, 0u);
                        entry = call(rt, ctx, 0x08C335FCu, {map, position, pair});
                        const u32 data = word(rt, pair);
                        release_string_r399(rt, ctx, data, frame.at(3u));
                    }
                    put(rt, entry + 0x14u, word(rt, frame.at(0x20u)));
                }
                const u32 data = word(rt, key);
                release_string_r399(rt, ctx, data, frame.at(2u));
            }
        }
    } else if (version < 0xEu) {
        give(ctx, 1u);
        call(rt, ctx, 0x08AAA2C0u, {self});
        stream = word(rt, self + 4u);
        if (stream == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB30B0u});
        call(rt, ctx, 0x08A71C1Cu, {stream});
    } else {
        give(ctx, 0u);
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
        release_string_r399(rt, ctx, word(rt, fill), frame.at(1u));
        const u32 text = frame.at(8u);
        for (u32 i = 0u; i != count; ++i) {
            const u32 first = word(rt, self + 0x38u);
            const u32 stream_inner = word(rt, self + 4u);
            const u32 slot = first + i * 4u;
            if (stream_inner == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB30B0u});
            call(rt, ctx, 0x08C33360u, {text, stream_inner});
            call(rt, ctx, 0x08B855E0u, {slot, text});
            release_string_r399(rt, ctx, word(rt, text), frame.at(0u));
        }
        const u32 restore = word(rt, self + 4u);
        if (restore == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB30B0u});
        call_virtual(rt, ctx, restore, 0x114u, {restore, saved});
    }
    call(rt, ctx, 0x08AA9B68u, {self, word(rt, frame.at(0x24u))});
    call(rt, ctx, 0x08AA97D4u, {self});
}

} // namespace st_08A7951C
} // namespace gt::game

GT_DECOMP(0x08A7951Cu, gt::game::st_08A7951C::func_08A7951C, gt::ReturnKind::Word);
GT_DECOMP(0x08A8964Cu, gt::game::st_08A7951C::func_08A8964C, gt::ReturnKind::Word);
GT_DECOMP(0x08A9CB38u, gt::game::st_08A7951C::func_08A9CB38, gt::ReturnKind::Word);
GT_DECOMP(0x08AAB0B4u, gt::game::st_08A7951C::func_08AAB0B4, gt::ReturnKind::Word);
