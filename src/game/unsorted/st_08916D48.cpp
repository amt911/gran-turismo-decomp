// Structured rewrites of functions from 08916D48 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08916D48 {

using namespace gt::game::structured;

namespace {

// Builds the stream reader descriptor: its type, the name 0x08D74FDC (static empty string), no limit, and where the value goes.
static void make_reader_r263(Runtime &rt, u32 reader, u32 type, u32 destination) {
    put(rt, reader + 4u, 0x08D74FDCu);
    put(rt, reader + 8u, 0xFFFFFFFFu);
    put(rt, reader + 0xCu, destination);
    put(rt, reader, type);
}

// Destroys a reader descriptor: drops its reference to the name unless it is the static empty string (0x08D74FD0).
static void destroy_reader_r263(Runtime &rt, AllegrexContext &ctx, u32 reader, u32 scratch) {
    const u32 name = word(rt, reader + 4u);
    const u32 header = name - 0xCu;
    put(rt, reader, 0x08CCD990u);
    give(ctx, 0x08CCD990u);
    if (header == 0x08D74FD0u) return;
    const s32 uses = signed_of(call(rt, ctx, 0x08B60804u, {name - 4u, 0xFFFFFFFFu}));
    if (uses <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

// (a0 = object): tail-calls the virtual slot +0x44 of the object's vtable with the same arguments.
void func_089260C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 table = word(rt, object);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0x44u), {object, argument(ctx, 1), argument(ctx, 2), argument(ctx, 3)});
}

// 0x089277B4() answers an object; tail-calls its virtual slot +8 with the object.
void func_089277BC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{31u, 0x0u}});
    call(rt, ctx, 0x089277B4u);
    const u32 object = given(ctx);
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + 8u);
    give(ctx, target);
    tail_call(ctx, target, {object});
}

// Prepares the object a0 for a1 bytes with parameter a2: 0x08939F4C runs first; when word(a0 + 0x10) is zero the offset
// (a1 - a1 % 8 + 0x18) is stored at +0xC and a buffer of offset * a2 bytes is allocated (0x08B35DA0) into +0x10, with
// a1 at +4 and a2 at +8. Then 0x08939F54 and the tail call to 0x0893A2AC.
void func_0893A31C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const s32 length = signed_of(argument(ctx, 1));
    const u32 param = argument(ctx, 2);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08939F4Cu, {object});
        const u32 offset = static_cast<u32>(length - length % 8 + 0x18);
        if (word(rt, object + 0x10u) == 0u) {
            put(rt, object + 0xCu, offset);
            const u32 buffer = call(rt, ctx, 0x08B35DA0u, {offset * param});
            put(rt, object + 0x10u, buffer);
            put(rt, object + 4u, argument(ctx, 1));
            put(rt, object + 8u, param);
        }
        call(rt, ctx, 0x08939F54u, {object});
    }
    tail_call(ctx, 0x0893A2ACu, {object});
}

// Reads one field from the stream (a1) through its virtual +8; the value stays in the frame and is not used.
void func_08970938(Runtime &rt, AllegrexContext &ctx) {
    const u32 stream = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 table = word(rt, stream);
    const u32 reader = frame.at(0x8u);
    make_reader_r263(rt, reader, 0x08CCD978u, frame.at(0x4u));
    call_pointer(rt, ctx, word(rt, table + 8u), {stream, reader, table});
    destroy_reader_r263(rt, ctx, reader, frame.at(0u));
}

} // namespace st_08916D48
} // namespace gt::game

GT_DECOMP(0x089260C8u, gt::game::st_08916D48::func_089260C8, gt::ReturnKind::Word);
GT_DECOMP(0x089277BCu, gt::game::st_08916D48::func_089277BC, gt::ReturnKind::Word);
GT_DECOMP(0x0893A31Cu, gt::game::st_08916D48::func_0893A31C, gt::ReturnKind::Word);
GT_DECOMP(0x08970938u, gt::game::st_08916D48::func_08970938, gt::ReturnKind::Word);
