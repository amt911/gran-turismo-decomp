// big functions batch 7: 0x08A8EF38 (2,836 bytes, 709 instructions; a0 = object, a1 = a {begin, end} list of words, a2 = a byte flag),
// written by hand from `tools.disasm`. Delay slots are read as "before the branch / call". No names: none has evidence beyond the
// access shapes in the comments.
//
// It walks the object's vector at +0x44 backwards, asking 0x08C2AFBC about each element (against the copy of the list's last element
// built at sp+0x1C), and depending on the answer, on the list's size, on the flag and on what the walk found, emits one event
// {value, kind, a refcounted field, a word} into a map (0x08C2BC8C) or just answers. Every emit tears its temporaries down with the
// COW-buffer release the original inlines after each map insert: its second argument is a different stack address at every site, so
// each site carries its own (they are the allocator tag the deallocator gets).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A8EF38 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The shared empty COW buffer the original compares against before releasing a refcounted field.
constexpr u32 kEmptyRep = 0x08D74FD0u;

// Release of a refcounted buffer field: the field's pointer minus 0xC is the body, body+8 the refcount; the empty rep is skipped and
// the deallocator (0x08B8542C, second argument `tag`) only runs when the decrement reaches zero or below.
void release_ref(Runtime &rt, AllegrexContext &ctx, u32 field, u32 tag) {
    const u32 body = word(rt, field) - 0xCu;
    if (body == kEmptyRep) return;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {word(rt, field) - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {body, tag});
}

enum class MapSource { Direct, Nested };

// One emit site. `pair_off` is where the {element, pair} object is built, `slot` the stack word the insert's v0 is spilled to (its v1
// low byte goes to slot + 4), `pair_tag` / `event_tag` the stack offsets the two releases pass as their second argument.
struct Site {
    MapSource source;
    u32 pair_off;
    u32 slot;
    u32 pair_tag;
    u32 event_tag;
};

// The event E = {+0x80 value, +0x84 kind, +0x88 a copy of the object's field at +0x74, +0x8C the word at +0x78}, copied into the pair
// at `pair_off`, inserted into the map (Direct: *(self+0x50), Nested: *(*(self+0x58)+8)) and torn down again.
u32 emit(Runtime &rt, AllegrexContext &ctx, GuestFrame &frame, u32 self, u32 kind, u32 value, const Site &site) {
    put(rt, frame.at(0x80u), value);
    put(rt, frame.at(0x84u), kind);
    const u32 stored = word(rt, self + 0x78u);
    call(rt, ctx, 0x08B88F44u, {frame.at(0x88u), self + 0x74u});
    u32 map;
    if (site.source == MapSource::Direct) {
        map = word(rt, self + 0x50u);
    } else {
        map = word(rt, word(rt, self + 0x58u) + 8u);
    }
    put(rt, frame.at(0x8Cu), stored);
    call(rt, ctx, 0x08C2BB2Cu, {frame.at(site.pair_off), frame.at(0x1Cu), frame.at(0x80u)});
    const GuestResult inserted = call_guest(rt, ctx, 0x08C2BC8Cu, {map, frame.at(site.pair_off)}, {});
    put(rt, frame.at(0x154u), inserted.v1);
    put(rt, frame.at(site.slot), inserted.v0);
    rt.memory().store8(frame.at(site.slot + 4u), static_cast<std::uint8_t>(inserted.v1 & 0xFFu));
    put(rt, frame.at(0x150u), inserted.v0);
    release_ref(rt, ctx, frame.at(site.pair_off + 0xCu), frame.at(site.pair_tag));
    call(rt, ctx, 0x08A69D68u, {frame.at(site.pair_off)});
    release_ref(rt, ctx, frame.at(0x88u), frame.at(site.event_tag));
    return value;
}

// push_back of a 12-byte element into the vector at object+0x24: the element is built at copy_off (a copy of the entry element) with
// the scalar at value_off and the iterator at iter_off.
void push_element(Runtime &rt, AllegrexContext &ctx, GuestFrame &frame, u32 object, u32 value, u32 empty_off, u32 copy_off,
                  u32 value_off, u32 iter_off) {
    call(rt, ctx, 0x08A76AA0u, {frame.at(empty_off)});
    call(rt, ctx, 0x08A6972Cu, {frame.at(copy_off), frame.at(0x1Cu)});
    put(rt, frame.at(value_off), value);
    call(rt, ctx, 0x08A76ABCu, {frame.at(iter_off), frame.at(empty_off)});
    const u32 vector = object + 0x24u;
    u32 end = word(rt, vector + 4u);
    if (end == word(rt, vector + 8u)) {
        call(rt, ctx, 0x08C2B7F0u, {vector, word(rt, object + 0x28u), frame.at(copy_off)});
    } else {
        if (end != 0u) {
            call(rt, ctx, 0x08A6972Cu, {end, frame.at(copy_off)});
            const u32 stored = word(rt, frame.at(value_off));
            put(rt, end + 4u, stored);
            call(rt, ctx, 0x08A76ABCu, {end + 8u, frame.at(iter_off)});
            end = word(rt, vector + 4u);
        }
        put(rt, vector + 4u, end + 0xCu);
    }
    call(rt, ctx, 0x08A5B9ECu, {frame.at(iter_off)});
    call(rt, ctx, 0x08A69D68u, {frame.at(copy_off)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(empty_off)});
}

// The "answer's kind is 3, found, fewer than two list entries" path: push a fresh element into the object at self+0x30 and emit it
// with kind 3. The pushed scalar is ~((end - begin) / 4 * 0xAAAAAAAB), computed from the object read *before* the null check's
// reload (the original keeps the stale pointer in s0 and refreshes only s1).
u32 push_and_emit(Runtime &rt, AllegrexContext &ctx, GuestFrame &frame, u32 self, u32 empty_off, u32 copy_off, u32 value_off,
                  u32 iter_off, const Site &site) {
    u32 fresh = word(rt, self + 0x30u);
    const u32 stale = fresh;
    if (fresh == 0u) {
        call(rt, ctx, 0x08A5BB7Cu, {0x08CB1CC0u});
        fresh = word(rt, self + 0x30u);
    }
    const u32 span = static_cast<u32>(static_cast<s32>(word(rt, stale + 0x28u) - word(rt, stale + 0x24u)) >> 2);
    const u32 value = ~(span * 0xAAAAAAABu);
    if (fresh == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB1CC0u});
    push_element(rt, ctx, frame, fresh, value, empty_off, copy_off, value_off, iter_off);
    return emit(rt, ctx, frame, self, 3u, value, site);
}

// 0x08A8EF38 (a0 = object, a1 = a {begin, end} list, a2 = a byte flag): v0 = the emitted value, or the answer's +0x14 word, or 0.
void func_08A8EF38(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x190u);
    const u32 self = ctx.gpr[4];
    const u32 list = ctx.gpr[5];
    const u32 flag = ctx.gpr[6] & 0xFFu;

    // The entry element: a copy of the list's last element (0x08A75A14(sp+0x1C, list)).
    call(rt, ctx, 0x08A75A14u, {frame.at(0x1Cu), list});

    u32 result = 0u;  // s4
    const auto finish = [&]() {
        call(rt, ctx, 0x08A69D68u, {frame.at(0x1Cu)});
        ctx.gpr[2] = result;
    };

    const s32 count = static_cast<s32>(word(rt, self + 0x48u) - word(rt, self + 0x44u)) >> 2;
    const s32 last = count - 1;
    u32 found = 0u;     // s7
    u32 answer = 0u;    // s3
    bool answered = false;
    if (last >= 0) {
        u32 offset = static_cast<u32>(last) << 2;
        s32 index = 0;
        for (;;) {
            const u32 element = word(rt, word(rt, self + 0x44u) + offset);
            answer = call(rt, ctx, 0x08C2AFBCu, {element, frame.at(0x1Cu)});
            const u32 again = word(rt, word(rt, self + 0x44u) + offset);
            const u32 differ = static_cast<u32>(last) ^ static_cast<u32>(index);
            ++index;
            offset -= 4u;
            if (answer != again + 4u) {
                // The answer is not the element's own node: from here everything works on answer + 0x14.
                answered = (answer + 0x14u) != 0u;
                break;
            }
            if (rt.memory().load8(again + 0x21u) != 0u) found = differ != 0u ? 1u : 0u;
            if (index == count) break;
        }
    }

    if (!answered) {
        u32 end = word(rt, list + 4u);
        u32 begin = word(rt, list + 0u);
        if ((static_cast<u32>(static_cast<s32>(end - begin) >> 2) < 2u) && flag != 0u) {
            call(rt, ctx, 0x08A75ED8u, {list});
            end = word(rt, list + 4u);
            begin = word(rt, list + 0u);
        }
        const bool fewer_than_two = static_cast<u32>(static_cast<s32>(end - begin) >> 2) < 2u;
        u32 kind = fewer_than_two ? 3u : 8u;
        const u32 control = word(rt, self + 0x70u);
        if (rt.memory().load8(control + 8u) != 0u && !fewer_than_two) {
            call(rt, ctx, 0x08A8CE2Cu, {frame.at(0x80u), self, list});
            const u32 node = word(rt, frame.at(0x80u));
            if (node != 0u) kind = word(rt, node + 0x14u);
            call(rt, ctx, 0x08A5B9ECu, {frame.at(0x80u)});
        }
        if (kind == 3u) {
            const u32 value = call(rt, ctx, 0x08A8C424u, {self});
            result = emit(rt, ctx, frame, self, 3u, value, Site{MapSource::Direct, 0x130u, 0x60u, 0x11u, 0x10u});
        } else {
            const u32 value = call(rt, ctx, 0x08A8C384u, {self});
            result = emit(rt, ctx, frame, self, kind, value, Site{MapSource::Nested, 0x11Cu, 0x58u, 0x0Fu, 0x0Eu});
        }
        finish();
        return;
    }

    const u32 node = answer + 0x14u;
    const u32 node_kind = word(rt, node + 4u);
    const s32 list_count = static_cast<s32>(word(rt, list + 4u) - word(rt, list + 0u)) >> 2;
    if (static_cast<u32>(list_count) < 2u) {
        if (found == 0u) {
            if (node_kind != 3u) call(rt, ctx, 0x08A75ED8u, {list});
            result = word(rt, node);
        } else if (node_kind == 3u) {
            if (flag != 0u) {
                result = push_and_emit(rt, ctx, frame, self, 0x18u, 0x74u, 0x78u, 0x7Cu,
                                       Site{MapSource::Direct, 0x108u, 0x50u, 0x0Du, 0x0Cu});
            } else {
                result = push_and_emit(rt, ctx, frame, self, 0x14u, 0x68u, 0x6Cu, 0x70u,
                                       Site{MapSource::Direct, 0xF4u, 0x48u, 0x0Bu, 0x0Au});
            }
        } else {
            call(rt, ctx, 0x08A75ED8u, {list});
            const u32 value = call(rt, ctx, 0x08A8C384u, {self});
            // The kind is read again after the calls (0x08A8F5BC).
            result = emit(rt, ctx, frame, self, word(rt, node + 4u), value, Site{MapSource::Nested, 0xE0u, 0x40u, 0x09u, 0x08u});
        }
    } else if (found == 0u) {
        result = node_kind == 3u ? 0u : word(rt, node);
    } else {
        const u32 value = call(rt, ctx, 0x08A8C384u, {self});
        Site site{MapSource::Nested, 0u, 0u, 0u, 0u};
        if (node_kind == 3u) {
            site = flag != 0u ? Site{MapSource::Nested, 0xCCu, 0x38u, 0x07u, 0x06u} : Site{MapSource::Nested, 0xB8u, 0x30u, 0x05u, 0x04u};
        } else {
            site = flag != 0u ? Site{MapSource::Nested, 0xA4u, 0x28u, 0x03u, 0x02u} : Site{MapSource::Nested, 0x90u, 0x20u, 0x01u, 0x00u};
        }
        result = emit(rt, ctx, frame, self, 8u, value, site);
    }
    finish();
}

} // namespace
} // namespace big_08A8EF38
} // namespace gt::game

#define BIG08A8EF38(address, name, kind) GT_DECOMP(address, gt::game::big_08A8EF38::name, gt::ReturnKind::kind)
BIG08A8EF38(0x08A8EF38u, func_08A8EF38, Word);
