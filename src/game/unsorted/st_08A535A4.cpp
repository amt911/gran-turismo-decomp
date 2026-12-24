// Structured rewrites of functions from 08A535A4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A535A4 {

using namespace gt::game::structured;

namespace {

// Shared body of the two identical constructors 0x08A582D0 and 0x08A58394.
static void construct_owner_holder_r236(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 owner = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08A76ACCu, {self});
    put(rt, self, 0x08CB7730u);
    give(ctx, 0x08CB7730u);
    call(rt, ctx, 0x08A52A98u, {self + 0x14u, owner});
    const u32 object = word(rt, owner);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF798u});
    const u32 answer = call_virtual(rt, ctx, object, 0x120u, {object});
    const u32 block = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    call(rt, ctx, 0x08A56018u, {block, 0u, answer, 0u, 0u});
    put(rt, frame.at(0u), block);
    call(rt, ctx, 0x08A5BAB8u, {self + 0x18u, frame.at(0u)});
    put(rt, self + 0x1Cu, 0u);
}

} // namespace

// Returns *(self+0x54) unchanged when it is not negative. Otherwise builds a value from
// (key, third, count, extra), wraps it in a 0x18-byte node (vtable 0x08CD1F48) and inserts it into
// the map at self+0x38 under `key`, or copies its payload into the entry already there.
void func_08A535A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 third = argument(ctx, 2);
    const u32 count = argument(ctx, 3);
    const u32 extra = argument(ctx, 4);
    GuestFrame frame(ctx, 0x60u);
    const u32 flag = word(rt, self + 0x54u);
    give(ctx, flag);
    if (signed_of(flag) >= 0) return;
    const u32 value = frame.at(0x10u);
    const u32 handle = frame.at(0x14u);
    call(rt, ctx, 0x08A52A98u, {value, third});
    if (signed_of(count) >= 0) {
        const u32 block = call(rt, ctx, 0x08A5BC20u, {0x44u, 4u});
        call(rt, ctx, 0x08A5B70Cu, {block, value, count});
        put(rt, frame.at(8u), block);
        call(rt, ctx, 0x08A52AB0u, {frame.at(0xCu), frame.at(8u)});
        if (value != frame.at(0xCu))
            call(rt, ctx, 0x08A5BAD8u, {value, word(rt, frame.at(0xCu))});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0xCu)});
    }
    const u32 node = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    call(rt, ctx, 0x08A5B828u, {node});
    put(rt, node, 0x08CD1F48u);
    give(ctx, 0x08CD1F48u);
    call(rt, ctx, 0x08A52A98u, {node + 0xCu, value});
    put(rt, node + 0x10u, extra);
    put(rt, node + 0x14u, 0xFFFFFFFFu);
    const u32 map = self + 0x38u;
    const u32 map_end = self + 0x3Cu;
    put(rt, frame.at(4u), node);
    give(ctx, 0xFFFFFFFFu);
    call(rt, ctx, 0x08A5BAB8u, {handle, frame.at(4u)});
    const u32 entry = call(rt, ctx, 0x08C1D288u, {map, key});
    const u32 holder = word(rt, handle);
    if (map_end != entry) {
        const u32 slot = entry + 0x14u;
        const u32 copy = frame.at(0x18u);
        call(rt, ctx, 0x08A590CCu, {copy, slot});
        const u32 target = word(rt, handle);
        u32 source = word(rt, copy);
        if (target == 0u) {
            call(rt, ctx, 0x08A5BB7Cu, {0x08CAF594u});
            source = word(rt, copy);
        }
        if (source == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF594u});
        const u32 payload = word(rt, source + 0x14u);
        put(rt, target + 0x14u, payload);
        give(ctx, payload);
        if (slot != handle) call(rt, ctx, 0x08A5BAD8u, {slot, word(rt, handle)});
        call(rt, ctx, 0x08A5B9ECu, {copy});
    } else {
        if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF594u});
        const u32 payload = word(rt, map + 0x14u);
        put(rt, holder + 0x14u, payload);
        give(ctx, payload);
        const u32 lower = call(rt, ctx, 0x08C1D250u, {map, key});
        u32 result = lower;
        bool missing = map_end == lower;
        if (!missing) {
            const u32 found = word(rt, lower + 0x10u);
            missing = word(rt, key) < found;
            give(ctx, missing ? 1u : 0u);
        }
        if (missing) {
            const u32 empty = frame.at(0u);
            const u32 inserted = frame.at(0x1Cu);
            const u32 text = frame.at(0x20u);
            call(rt, ctx, 0x08A5BAB8u, {empty, 0x08CF6ED8u});
            call(rt, ctx, 0x08A6972Cu, {inserted, key});
            call(rt, ctx, 0x08A590CCu, {text, empty});
            result = call(rt, ctx, 0x08C1D530u, {map, lower, inserted});
            call(rt, ctx, 0x08A5B9ECu, {text});
            call(rt, ctx, 0x08A69D68u, {inserted});
            call(rt, ctx, 0x08A5B9ECu, {empty});
        }
        const u32 slot = result + 0x14u;
        if (slot != handle) call(rt, ctx, 0x08A5BAD8u, {slot, word(rt, handle)});
    }
    call(rt, ctx, 0x08A5B9ECu, {handle});
    call(rt, ctx, 0x08A5B9ECu, {value});
}

// Checks the object at self+0x14: if its virtual +0x160 holds, calls the held object's virtual +0x4C
// and tail-calls self's virtual +0x88(self, result, x); else if its virtual +0x164 holds, tail-calls self's +0xA0(self, holder, x).
// Arguments: a0 = self, a1 = holder, a2 = x.
void func_08A56CD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    const u32 x = argument(ctx, 2);
    u32 target = 0u;
    u32 second = holder;
    {
        GuestFrame frame(ctx, 0x20u);
        u32 object = word(rt, self + 0x14u);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF798u});
        if (call_virtual(rt, ctx, object, 0x160u, {object}) != 0u) {
            const u32 source = word(rt, holder);
            target = word(rt, word(rt, self) + 0x88u);
            if (source == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF778u});
            second = call_virtual(rt, ctx, source, 0x4Cu, {source});
        } else {
            object = word(rt, self + 0x14u);
            if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF798u});
            if (call_virtual(rt, ctx, object, 0x164u, {object}) == 0u) return;
            const u32 table = word(rt, self);
            give(ctx, table);
            target = word(rt, table + 0xA0u);
        }
    }
    tail_call(ctx, target, {self, second, x});
}

// Constructor (self, owner): sets the vtable 0x08CB7730, initialises the member at +0x14 with `owner`, stores the result of the
// owner's virtual +0x120 in a 0x18-byte block built by 0x08A56018 and holds it through 0x08A5BAB8 at self+0x18.
void func_08A582D0(Runtime &rt, AllegrexContext &ctx) {
    construct_owner_holder_r236(rt, ctx);
}

// Constructor variant (self, owner), identical to 08A582D0: vtable 0x08CB7730, member +0x14, and the owner's virtual +0x120
// answer wrapped in a 0x18-byte block held at self+0x18 with self+0x1C cleared.
void func_08A58394(Runtime &rt, AllegrexContext &ctx) {
    construct_owner_holder_r236(rt, ctx);
}

// Deleting destructor of self: vtable 0x08CCB980, pops the frames of the vector at +0x24 (virtual +0xC then +0x4 each),
// 0x08A72B94(self+0x3C), destroys the holders at +0x54 and +0x4C, empties the vector (0x08C1FBC4) and frees its storage,
// releases the weak reference at +0x1C, runs the base destructor 0x08A780B0 and frees self (0x5C bytes).
void func_08A63B5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, 0x08CCB980u);
    const u32 vector = self + 0x24u;
    while (signed_of(word(rt, vector + 4u) - word(rt, self + 0x24u)) >> 2 != 0) {
        const u32 object = word(rt, word(rt, vector + 4u) - 4u);
        call_virtual(rt, ctx, object, 0xCu, {object, self});
        call_virtual(rt, ctx, object, 4u, {object});
        put(rt, vector + 4u, word(rt, vector + 4u) - 4u);
    }
    give(ctx, 0u);
    call(rt, ctx, 0x08A72B94u, {word(rt, self + 0x3Cu), self});
    call(rt, ctx, 0x08A5B9ECu, {self + 0x54u});
    call(rt, ctx, 0x08A5B9ECu, {self + 0x4Cu});
    call(rt, ctx, 0x08C1FBC4u, {word(rt, self + 0x24u), word(rt, vector + 4u), frame.at(0u)});
    const u32 storage_end = word(rt, vector + 8u);
    const u32 data = word(rt, self + 0x24u);
    const s32 capacity = signed_of(storage_end - data) >> 2;
    give(ctx, static_cast<u32>(capacity));
    if (data != 0u) call(rt, ctx, 0x08A5BC54u, {data, static_cast<u32>(capacity) * 4u, 4u});
    const u32 weak = word(rt, self + 0x1Cu);
    if (weak != 0u) call(rt, ctx, 0x08A5B930u, {weak});
    call(rt, ctx, 0x08A780B0u, {self});
    call(rt, ctx, 0x08A5BC54u, {self, 0x5Cu, 4u});
}

// Builds a description string in a local stream: fixed labels, 0x08A5D454(object) and the word at +4 of the object at
// +0x14, then 0x08B88F44(out, stream) writes it to `out`. Releases the temporary string and frees it when
// 0x08B60804(header - 4, -1) answers <= 0 via 0x08B8542C(inner, sp). Arguments: out, object. Returns out.
void func_08A7531C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {31u, 0x1Cu}});
    const u32 local = frame.at(4u);
    call(rt, ctx, 0x08AAB5DCu, {local});
    call(rt, ctx, 0x08AABA8Cu, {local, 0x08CB0D5Cu});
    const u32 name = call(rt, ctx, 0x08A5D454u, {object});
    const u32 named = call(rt, ctx, 0x08AABA8Cu, {local, name});
    call(rt, ctx, 0x08AABA8Cu, {named, 0x08CB0D70u});
    u32 stream = call(rt, ctx, 0x08AABA8Cu, {local, 0x08CB0D74u});
    const u32 field = word(rt, word(rt, object + 0x14u) + 4u);
    stream = call(rt, ctx, 0x08AABA8Cu, {stream, field});
    call(rt, ctx, 0x08AABA8Cu, {stream, 0x08CB0D78u});
    const u32 finished = call(rt, ctx, 0x08AAB540u, {local});
    call(rt, ctx, 0x08B88F44u, {out, finished});
    const u32 header = word(rt, local);
    const u32 inner = header - 0xCu;
    if (inner != 0x08D74FD0u) {
        if (signed_of(call(rt, ctx, 0x08B60804u, {header - 4u, 0xFFFFFFFFu})) <= 0)
            call(rt, ctx, 0x08B8542Cu, {inner, frame.at(0u)});
    }
    give(ctx, out);
}

} // namespace st_08A535A4
} // namespace gt::game

GT_DECOMP(0x08A535A4u, gt::game::st_08A535A4::func_08A535A4, gt::ReturnKind::Word);
GT_DECOMP(0x08A56CD8u, gt::game::st_08A535A4::func_08A56CD8, gt::ReturnKind::Void);
GT_DECOMP(0x08A582D0u, gt::game::st_08A535A4::func_08A582D0, gt::ReturnKind::Word);
GT_DECOMP(0x08A58394u, gt::game::st_08A535A4::func_08A58394, gt::ReturnKind::Word);
GT_DECOMP(0x08A63B5Cu, gt::game::st_08A535A4::func_08A63B5C, gt::ReturnKind::Void);
GT_DECOMP(0x08A7531Cu, gt::game::st_08A535A4::func_08A7531C, gt::ReturnKind::Word);
