// Structured rewrites of functions from 0886F2DC on, in address order (each was a register-style body before; same address, same behaviour).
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

// Resets `self` (a0): sets the vtable 0x08CBF948, calls virtual slot 0x2C of the child at self[0xC][0x80] and clears
// it, calls virtual slot 0 with (object, self[0xC]) for the object at self[0x10] and clears both fields, then sets the
// vtable 0x08CBF428. Leaves 0x08CBF428 in v0.
void func_0887104C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
    put(rt, self, 0x08CBF948u);
    const u32 child = word(rt, word(rt, self + 0xCu) + 0x80u);
    if (child != 0u) {
        call_virtual(rt, ctx, child, 0x2Cu, {child});
        put(rt, word(rt, self + 0xCu) + 0x80u, 0u);
    }
    const u32 object = word(rt, self + 0x10u);
    if (object != 0u) {
        call_virtual(rt, ctx, object, 0u, {object, word(rt, self + 0xCu)});
        put(rt, self + 0xCu, 0u);
        put(rt, self + 0x10u, 0u);
    }
    give(ctx, 0x08CBF428u);
    put(rt, self, 0x08CBF428u);
}

// Resets `self` (a0): sets the vtable 0x08CBFA98, calls 0x088740A8(self[0xC]), calls virtual slot 0 with
// (object, self[0xC]) for the object at self[0x10] and clears both fields, then sets the vtable 0x08CBF428.
void func_088742C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
    call(rt, ctx, 0x088740A8u, {word(rt, self + 0xCu)});
    put(rt, self, 0x08CBFA98u);
    const u32 object = word(rt, self + 0x10u);
    if (object != 0u) {
        call_virtual(rt, ctx, object, 0u, {object, word(rt, self + 0xCu)});
        put(rt, self + 0xCu, 0u);
        put(rt, self + 0x10u, 0u);
    }
    give(ctx, 0x08CBF428u);
    put(rt, self, 0x08CBF428u);
}

// Walks the 0x14-byte records from 0x08C891F0 while their first word (a name) is non-null, calling 0x08B7B8C4(name, a1)
// for each; returns the first record whose call gives 0, or 0 when the walk ends.
void func_08875330(Runtime &rt, AllegrexContext &ctx) {
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {31u, 0xCu}, {16u, 0x0u}});
    u32 record = 0x08C891F0u;
    u32 name = word(rt, record);
    while (name != 0u) {
        const u32 result = call(rt, ctx, 0x08B7B8C4u, {name, key});
        if (result == 0u) {
            give(ctx, record);
            return;
        }
        record += 0x14u;
        name = word(rt, record);
    }
    give(ctx, 0u);
}

// Looks up `name` (a1) in `self` (a0) with 0x088756F0; when found and not tagged by 0x08C9FF94 nor 0x08C9FF90 (each test
// through 0x0886A950), tail-calls 0x0886AB7C(found).
void func_088757EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    u32 found = 0u;
    bool release = false;
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        found = call(rt, ctx, 0x088756F0u, {self, 0u, name});
        if (found == 0u) return;
        if (call(rt, ctx, 0x0886A950u, {found, 0x08C9FF94u}) != 0u) return;
        if (call(rt, ctx, 0x0886A950u, {found, 0x08C9FF90u}) != 0u) return;
        release = true;
    }
    if (release) tail_call(ctx, 0x0886AB7Cu, {found});
}

// Advances the stream of `self` (a0) with the owner held by `holder` (a1): notifies 0x0886B30C, then while
// 0x0886BAEC says 0 either walks the owner's cursor (0x08875AD8 then +0x28 until the end or a zero byte) or releases
// the owner's slot item (counts +4/+8, virtual slots 8 and 0xC) and drops self's counter at +0x82C; v0 = counter - 1.
void func_08875DB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
    call(rt, ctx, 0x0886B30Cu, {word(rt, self), word(rt, word(rt, holder) + 0x30u)});
    for (;;) {
        if (call(rt, ctx, 0x0886BAECu, {word(rt, self)}) != 0u) return;
        const u32 owner = word(rt, holder);
        if (word(rt, owner + 0x28u) != word(rt, owner + 0x2Cu)) {
            call(rt, ctx, 0x08875AD8u, {self, word(rt, owner + 0x28u)});
            const u32 stream = word(rt, holder);
            put(rt, stream + 0x28u, word(rt, stream + 0x28u) + 1u);
            if (s8_at(rt, word(rt, stream + 0x28u)) != 0) {
                while (word(rt, stream + 0x28u) != word(rt, stream + 0x2Cu)) {
                    put(rt, stream + 0x28u, word(rt, stream + 0x28u) + 1u);
                    if (s8_at(rt, word(rt, stream + 0x28u)) == 0) break;
                }
            }
            continue;
        }
        const u32 slot = owner + u8_at(rt, owner + 0x25u) * 8u + 0x10u;
        const u32 item = word(rt, slot + 8u);
        put(rt, slot + 4u, 0u);
        put(rt, slot + 8u, 0u);
        if (item != 0u && count_down(rt, ctx, item + 4u)) {
            call_virtual(rt, ctx, item, 8u, {item});
            if (count_down(rt, ctx, item + 8u)) call_virtual(rt, ctx, item, 0xCu, {item});
        }
        call(rt, ctx, 0x0886BB1Cu, {word(rt, self)});
        const s32 pending = signed_of(word(rt, self + 0x82Cu));
        give(ctx, static_cast<u32>(pending - 1));
        if (pending > 0) put(rt, self + 0x82Cu, static_cast<u32>(pending - 1));
        return;
    }
}

// Initialises the stream `self` (a0) with the word (a1) at +0, clears +4 and +8, constructs the members at +0x10,
// +0x3E0 and +0x814, then tail-calls 0x088763E8(self+0x82C).
void func_0887661C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    put(rt, self, value);
    put(rt, self + 4u, 0u);
    put(rt, self + 8u, 0u);
    call(rt, ctx, 0x08AD07B8u, {self + 0x10u});
    call(rt, ctx, 0x08AD04ACu, {self + 0x3E0u});
    call(rt, ctx, 0x0887BE64u, {self + 0x814u});
    tail_call(ctx, 0x088763E8u, {self + 0x82Cu});
}

// Reads the temporary text at frame+4 (built by 0x08AB85F0, its key by 0x08AB856C) into a float through 0x08B77BF4 and
// 0x08B71EC8; when the temporary's count at +0xC is positive, finds 0x08CA0074 in the `factory` (a0) with 0x088757B0
// and applies the float to its +0xC through 0x08AF4458. Then releases the temporary.
void func_08877354(Runtime &rt, AllegrexContext &ctx) {
    const u32 factory = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const Saved saved(rt, ctx, frame, {{16u, 0x20u}, {17u, 0x24u}, {31u, 0x28u}});
    call(rt, ctx, 0x08AB85F0u, {frame.at(4u)});
    const u32 key = call(rt, ctx, 0x08AB856Cu, {frame.at(4u)});
    const u64 pair = call_wide(rt, ctx, 0x08B77BF4u, {key});
    const float value = call_float(rt, ctx, 0x08B71EC8u, {static_cast<u32>(pair), static_cast<u32>(pair >> 32)});
    if (signed_of(word(rt, frame.at(0xCu))) > 0) {
        const u32 found = call(rt, ctx, 0x088757B0u, {factory, 0x08CA0074u});
        if (found != 0u) call_float(rt, ctx, 0x08AF4458u, {found + 0xCu}, {value});
    }
    release_text_514(rt, ctx, word(rt, frame.at(4u)), frame.at(0u));
}

} // namespace st_0886F2DC
} // namespace gt::game

GT_DECOMP(0x0886F2DCu, gt::game::st_0886F2DC::func_0886F2DC, gt::ReturnKind::Word);
GT_DECOMP(0x0887104Cu, gt::game::st_0886F2DC::func_0887104C, gt::ReturnKind::Word);
GT_DECOMP(0x088742C8u, gt::game::st_0886F2DC::func_088742C8, gt::ReturnKind::Word);
GT_DECOMP(0x08875330u, gt::game::st_0886F2DC::func_08875330, gt::ReturnKind::Word);
GT_DECOMP(0x088757ECu, gt::game::st_0886F2DC::func_088757EC, gt::ReturnKind::Word);
GT_DECOMP(0x08875DB0u, gt::game::st_0886F2DC::func_08875DB0, gt::ReturnKind::Word);
GT_DECOMP(0x0887661Cu, gt::game::st_0886F2DC::func_0887661C, gt::ReturnKind::Word);
GT_DECOMP(0x08877354u, gt::game::st_0886F2DC::func_08877354, gt::ReturnKind::Word);
