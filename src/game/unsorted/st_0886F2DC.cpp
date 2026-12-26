// Structured rewrites of functions from 0886F2DC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0886F2DC {

using namespace gt::game::structured;

namespace {

// Drops the text at `data` whose header sits 0xC bytes before it (0x08D75298 is the shared empty text and is never
// counted); `scratch` is the caller's frame base handed to 0x08B93554. Leaves 0x08D75298 in v0 unless 0x08B93554 runs.
static void release_text_514(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    constexpr u32 kEmptyText = 0x08D75298u;
    const u32 header = data - 0xCu;
    give(ctx, kEmptyText);
    if (header == kEmptyText) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B93554u, {header, scratch});
}

} // namespace

// Reads the resource tagged 0x52455346 ("FSER") named by `key` (a1) through the handle slots in the frame of `object`
// (a0): when the tagged text 0x08C9F7B0 is missing, builds a record from the object's field at +0x1C, binds it and
// releases it through 0x08B60804 / 0x08B93554. The slot at frame+0x10 is destroyed on every path.
void func_0886F2DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const Saved saved(rt, ctx, frame,
                      {{31u, 0x3Cu}, {22u, 0x38u}, {21u, 0x34u}, {20u, 0x30u}, {19u, 0x2Cu}, {18u, 0x28u}, {17u, 0x24u}, {16u, 0x20u}});
    const u32 slot0 = frame.at(0x0u);
    const u32 slot4 = frame.at(0x4u);
    const u32 slot8 = frame.at(0x8u);
    const u32 slot12 = frame.at(0xCu);
    const u32 slot16 = frame.at(0x10u);
    const u32 slot20 = frame.at(0x14u);
    call(rt, ctx, 0x08AC26D4u, {slot16, 0u});
    const u32 tag = call(rt, ctx, 0x08AC2690u, {key});
    if (tag == 0x52455346u) {
        call(rt, ctx, 0x08AC2730u, {slot12, key, 0u});
        call(rt, ctx, 0x08AC2900u, {slot12});
        const u32 path = call(rt, ctx, 0x08AC26DCu, {slot12});
        const u32 other = call(rt, ctx, 0x08B7B8C4u, {path, 0x08C9F7B0u});
        if (other == 0u) {
            call(rt, ctx, 0x08AC2730u, {slot8, key, 2u});
            put(rt, slot16, word(rt, slot8));
            call(rt, ctx, 0x08AC26DCu, {slot8});
            const u32 field = word(rt, object + 0x1Cu);
            const u32 size = call(rt, ctx, 0x08AC2900u, {slot16});
            call(rt, ctx, 0x0886C798u, {slot20, field, size, 0u, 0u});
            const u32 record = word(rt, slot20);
            call(rt, ctx, 0x08AC2730u, {slot4, key, 1u});
            const u32 value = call(rt, ctx, 0x08AC28B8u, {slot4});
            call(rt, ctx, 0x0886EB48u, {object, record, value});
            call(rt, ctx, 0x08AC26DCu, {slot4});
            release_text_514(rt, ctx, word(rt, slot20), slot0);
        }
    }
    call(rt, ctx, 0x08AC26DCu, {slot16});
}

} // namespace st_0886F2DC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0886F2DC;

// Resets `self` (a0): sets the vtable 0x08CBF948, calls virtual slot 0x2C of the child at self[0xC][0x80] and clears
// it, calls virtual slot 0 with (object, self[0xC]) for the object at self[0x10] and clears both fields, then sets the
// vtable 0x08CBF428. Leaves 0x08CBF428 in v0.
GT_FUNCTION(0x0887104Cu, func_0887104C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
    put(game, self, 0x08CBF948u);
    const u32 child = word(game, word(game, self + 0xCu) + 0x80u);
    if (child != 0u) {
        call_virtual(game, child, 0x2Cu, {child});
        put(game, word(game, self + 0xCu) + 0x80u, 0u);
    }
    const u32 object = word(game, self + 0x10u);
    if (object != 0u) {
        call_virtual(game, object, 0u, {object, word(game, self + 0xCu)});
        put(game, self + 0xCu, 0u);
        put(game, self + 0x10u, 0u);
    }
    put(game, self, 0x08CBF428u);
    return 0x08CBF428u;
}

// Walks the 0x14-byte records from 0x08C891F0 while their first word (a name) is non-null, calling 0x08B7B8C4(name, a1)
// for each; returns the first record whose call gives 0, or 0 when the walk ends.
GT_FUNCTION(0x08875330u, func_08875330, Word, (Game &game, u32, u32 key)) {
    Frame frame(game, 0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {31u, 0xCu}, {16u, 0x0u}});
    u32 record = 0x08C891F0u;
    u32 name = word(game, record);
    while (name != 0u) {
        const u32 result = static_cast<u32>(func_08B7B8C4(game, name, key));
        if (result == 0u) {
            return record;
        }
        record += 0x14u;
        name = word(game, record);
    }
    return 0u;
}

// Looks up `name` (a1) in `self` (a0) with 0x088756F0; when found and not tagged by 0x08C9FF94 nor 0x08C9FF90 (each test
// through 0x0886A950), tail-calls 0x0886AB7C(found).
GT_FUNCTION(0x088757ECu, func_088757EC, Void, (Game &game, u32 self, u32 name)) {
    u32 found = 0u;
    bool release = false;
    {
        Frame frame(game, 0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        found = func_088756F0(game, self, 0u, name);
        if (found == 0u) return;
        if (func_0886A950(game, found, 0x08C9FF94u) != 0u) return;
        if (func_0886A950(game, found, 0x08C9FF90u) != 0u) return;
        release = true;
    }
    if (release) func_0886AB7C(game, found);
}

// Initialises the stream `self` (a0) with the word (a1) at +0, clears +4 and +8, constructs the members at +0x10,
// +0x3E0 and +0x814, then tail-calls 0x088763E8(self+0x82C).
GT_FUNCTION(0x0887661Cu, func_0887661C, Word, (Game &game, u32 self, u32 value)) {
    Frame frame(game, 0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    put(game, self, value);
    put(game, self + 4u, 0u);
    put(game, self + 8u, 0u);
    func_08AD07B8(game, self + 0x10u);
    func_08AD04AC(game, self + 0x3E0u);
    func_0887BE64(game, self + 0x814u);
    frame.close();
    return func_088763E8(game, self + 0x82Cu);
}

// Reads the temporary text at frame+4 (built by 0x08AB85F0, its key by 0x08AB856C) into a float through 0x08B77BF4 and
// 0x08B71EC8; when the temporary's count at +0xC is positive, finds 0x08CA0074 in the `factory` (a0) with 0x088757B0
// and applies the float to its +0xC through 0x08AF4458. Then releases the temporary.
GT_FUNCTION(0x08877354u, func_08877354, Void, (Game &game, u32 factory, u32 a1)) {
    Frame frame(game, 0x40u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x20u}, {17u, 0x24u}, {31u, 0x28u}});
    func_08AB85F0(game, frame.at(4u), a1);
    const u32 key = func_08AB856C(game, frame.at(4u));
    const u64 pair = func_08B77BF4(game, key);
    const float value = func_08B71EC8(game, static_cast<u32>(pair), static_cast<u32>(pair >> 32));
    if (signed_of(word(game, frame.at(0xCu))) > 0) {
        const u32 found = func_088757B0(game, factory, 0x08CA0074u);
        if (found != 0u) func_08AF4458(game, found + 0xCu, value);
    }
    release_text_514(game.rt, game.ctx, word(game, frame.at(4u)), frame.at(0u));
}

} // namespace gt::game

GT_DECOMP(0x0886F2DCu, gt::game::st_0886F2DC::func_0886F2DC, gt::ReturnKind::Word);
