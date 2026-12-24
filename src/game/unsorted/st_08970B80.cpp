// Structured rewrites of functions from 08970B80 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08970B80 {

using namespace gt::game::structured;

namespace {

// Builds the stream reader descriptor: its type, the static empty name (0x08D74FD0 + 0xC), no limit, and where the value goes.
static void make_reader_r264(Runtime &rt, u32 reader, u32 type, u32 destination) {
    put(rt, reader + 4u, 0x08D74FDCu);
    put(rt, reader + 8u, 0xFFFFFFFFu);
    put(rt, reader + 0xCu, destination);
    put(rt, reader, type);
}

// Destroys a reader descriptor: drops its reference to the name unless it is the static empty string, and gives 0x08CCD990 as v0.
static void destroy_reader_r264(Runtime &rt, AllegrexContext &ctx, u32 reader, u32 scratch) {
    const u32 name = word(rt, reader + 4u);
    const u32 header = name - 0xCu;
    put(rt, reader, 0x08CCD990u);
    give(ctx, 0x08CCD990u);
    if (header == 0x08D74FD0u) return;
    const s32 uses = signed_of(call(rt, ctx, 0x08B60804u, {name - 4u, 0xFFFFFFFFu}));
    if (uses <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

// Reads a word from the stream (a1) through its vtable +8 reader and passes it to 0x08965DF8(object, 2, value); marks flag 0x20
// of object+0xE4, and the first time sets bits 4-7 of object+0xE0. Returns the flags word.
void func_08970B80(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 stream = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    if ((word(rt, object + 0xE4u) & 0x20u) == 0u) {
        put(rt, object + 0xE0u, with_bit_field(word(rt, object + 0xE0u), 0xFu, 4u, 4u));
    }
    const u32 table = word(rt, stream);
    const u32 reader = frame.at(0x8u);
    make_reader_r264(rt, reader, 0x08CCD978u, frame.at(0x4u));
    call_pointer(rt, ctx, word(rt, table + 8u), {stream, reader, table});
    destroy_reader_r264(rt, ctx, reader, frame.at(0u));
    call(rt, ctx, 0x08965DF8u, {object, 2u, word(rt, frame.at(0x4u))});
    const u32 flags = word(rt, object + 0xE4u) | 0x20u;
    put(rt, object + 0xE4u, flags);
    give(ctx, flags);
}

// (out, a1, count, holder, source, offset): opens a block from 0x08ABC2B8(source) filled by 0x08ABC608; with count > 0
// stores virtual +0x54 of *holder's object into block+offset (and notifies 0x08ABBE30 when it changed), else makes a float
// object from that slot and assigns it to `out`.
void func_08A22CF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 holder = argument(ctx, 3);
    const u32 source = argument(ctx, 4);
    const u32 offset = argument(ctx, 5);
    GuestFrame frame(ctx, 0x40u);
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(8u), 0u);
    put(rt, frame.at(0xCu), 0u);
    put(rt, frame.at(0x10u), 0u);
    put(rt, frame.at(0x14u), 0u);
    const u32 handle = call(rt, ctx, 0x08ABC2B8u, {source});
    if (handle == 0u) return;
    const u32 block = frame.at(4u);
    if (call(rt, ctx, 0x08ABC608u, {handle, block}) == 0u) return;
    const u32 slot = block + offset;
    if (count > 0) {
        const u32 object = word(rt, holder);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAAA48u});
        const u32 table = word(rt, object);
        const u32 method = word(rt, table + 0x54u);
        give(ctx, table);
        const float answer = call_float(rt, ctx, method, {object});
        if (answer == float_at(rt, slot)) return;
        put_float(rt, slot, answer);
        call(rt, ctx, 0x08ABBE30u, {handle, block});
        return;
    }
    const u32 result = frame.at(0u);
    call(rt, ctx, guest::new_float_object, {result}, {float_at(rt, slot)});
    if (out != result) call(rt, ctx, guest::holder_reset, {out, word(rt, result)});
    call(rt, ctx, guest::holder_destroy, {result});
}

} // namespace st_08970B80
} // namespace gt::game

GT_DECOMP(0x08970B80u, gt::game::st_08970B80::func_08970B80, gt::ReturnKind::Word);
GT_DECOMP(0x08A22CF0u, gt::game::st_08970B80::func_08A22CF0, gt::ReturnKind::Word);
