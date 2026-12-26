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

} // namespace
} // namespace big_08A8EF38
} // namespace gt::game

#define BIG08A8EF38(address, name, kind) GT_DECOMP(address, gt::game::big_08A8EF38::name, gt::ReturnKind::kind)
