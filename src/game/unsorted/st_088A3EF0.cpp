// Structured rewrites of functions from 088A3EF0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088A3EF0 {

using namespace gt::game::structured;

namespace {

// Builds the stream reader descriptor: its type, the static empty name (0x08D74FD0 + 0xC), no limit, and where the value goes.
static void make_reader_r2258(Runtime &rt, u32 reader, u32 type, u32 destination) {
    put(rt, reader + 4u, 0x08D74FDCu);
    put(rt, reader + 8u, 0xFFFFFFFFu);
    put(rt, reader + 0xCu, destination);
    put(rt, reader, type);
}

// Destroys a reader descriptor: drops its reference to the name unless it is the static empty string, and gives 0x08CCD990 as v0.
static void destroy_reader_r2258(Runtime &rt, AllegrexContext &ctx, u32 reader, u32 scratch) {
    const u32 name = word(rt, reader + 4u);
    const u32 header = name - 0xCu;
    put(rt, reader, 0x08CCD990u);
    give(ctx, 0x08CCD990u);
    if (header == 0x08D74FD0u) return;
    const s32 uses = signed_of(call(rt, ctx, 0x08B60804u, {name - 4u, 0xFFFFFFFFu}));
    if (uses <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

// Adds one to the count at owner+0x2C, between the calls to 0x08B34888 and 0x08B34B24.
static void add_owner_reference_r2258(Runtime &rt, AllegrexContext &ctx, u32 owner) {
    call(rt, ctx, 0x08B34888u, {owner});
    put(rt, owner + 0x2Cu, word(rt, owner + 0x2Cu) + 1u);
    call(rt, ctx, 0x08B34B24u, {owner});
}

// Drops one from the count at owner+0x2C; a count already at zero tears the owner down instead.
static void release_owner_reference_r2258(Runtime &rt, AllegrexContext &ctx, u32 owner) {
    call(rt, ctx, 0x08B34888u, {owner});
    if (word(rt, owner + 0x2Cu) == 0u) {
        call(rt, ctx, 0x08B34B24u, {owner});
        const u32 held = owner + 0x34u;
        const u32 holder = word(rt, held + 4u);
        if (holder != 0u) {
            call_virtual(rt, ctx, holder, 0u, {holder, word(rt, owner + 0x34u)});
            put(rt, held + 4u, 0u);
            put(rt, owner + 0x34u, 0u);
        }
        call(rt, ctx, 0x08B28BE0u, {owner});
        call(rt, ctx, 0x08B64654u, {owner});
        return;
    }
    put(rt, owner + 0x2Cu, word(rt, owner + 0x2Cu) - 1u);
    u32 item = 0u;
    u32 disposer = 0u;
    if (word(rt, owner + 0x2Cu) == 0u) {
        const u32 pending = word(rt, owner + 0x34u);
        if (pending != 0u) {
            disposer = word(rt, owner + 0x38u);
            item = pending;
            put(rt, owner + 0x34u, 0u);
            put(rt, owner + 0x38u, 0u);
        }
        if (u8_at(rt, owner + 0x30u) != 0u) call(rt, ctx, 0x08B34C1Cu, {owner});
    }
    call(rt, ctx, 0x08B34B24u, {owner});
    if (item != 0u) call_virtual(rt, ctx, item, 8u, {item});
    if (disposer != 0u) call_virtual(rt, ctx, disposer, 0u, {disposer, item});
}

} // namespace

// Forwards to 0x08955AD0(object at a0+0x18, 0.0f) when it exists, otherwise returns the null object value (v0 = 0).
void func_088A3EF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0x18u);
    if (object != 0u) {
        give(ctx, object);
        give_float(ctx, 0.0f);
        tail_call(ctx, 0x08955AD0u, {object});
    }
    give(ctx, 0u);
}

// Creates the object named by a1 into the shared pointer at a0, wraps it, queues a task for it on the owner *a3, then
// releases the shared references and calls 0x0890A78C with the object's +0x144, the name, a format, 0, the owner and the object.
void func_0890703C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    const u32 owner_pointer = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);

    const u32 object = call(rt, ctx, 0x08B62344u, {0x15Cu});
    call(rt, ctx, 0x08BD5870u, {object, name});
    const u32 object_block = call(rt, ctx, 0x08B62344u, {0x10u});
    put(rt, self, object);
    put(rt, object_block + 4u, 1u);
    put(rt, object_block, 0x08CC5518u);
    put(rt, object_block + 8u, 1u);
    put(rt, object_block + 0xCu, object);
    put(rt, self + 4u, object_block);
    if (object_block == 0u && object != 0u) call_virtual(rt, ctx, object, 4u, {object, object});
    call(rt, ctx, 0x08B8E380u, {self + 4u, object, object});

    const u32 target = word(rt, self);
    const u32 task = call(rt, ctx, 0x08B62344u, {0x88u});
    call(rt, ctx, 0x08AC0640u, {task});
    put(rt, task + 0x30u, 0x08BD4A8Cu);
    put(rt, task + 0x38u, target);
    put(rt, task, 0x08CC5530u);
    for (const u32 offset : {0x20u, 0x24u, 0x28u, 0x2Cu, 0x34u, 0x80u, 0x84u}) put(rt, task + offset, 0u);
    // The task's 13-byte name.
    const u32 text = 0x08CA16CCu;
    put_unaligned(rt, task + 0x3Cu, word(rt, text));
    put_unaligned(rt, task + 0x40u, word(rt, text + 4u));
    put_unaligned(rt, task + 0x44u, word(rt, text + 8u));
    put8(rt, task + 0x48u, u8_at(rt, text + 0xCu));

    const u32 owner = word(rt, owner_pointer);
    add_owner_reference_r2258(rt, ctx, owner);
    put(rt, frame.at(8u), task);
    add_owner_reference_r2258(rt, ctx, owner);
    add_owner_reference_r2258(rt, ctx, owner);
    const u32 task_block = call(rt, ctx, 0x08B62344u, {0x14u});
    put(rt, task_block + 4u, 1u);
    put(rt, task_block + 8u, 1u);
    put(rt, task_block, 0x08CC5570u);
    put(rt, task_block + 0xCu, task);
    put(rt, task_block + 0x10u, owner);
    add_owner_reference_r2258(rt, ctx, owner);
    put(rt, frame.at(0xCu), task_block);
    release_owner_reference_r2258(rt, ctx, owner);
    if (word(rt, frame.at(0xCu)) == 0u) call_virtual(rt, ctx, task, 4u, {task});
    release_owner_reference_r2258(rt, ctx, owner);
    call(rt, ctx, 0x08BD368Cu, {frame.at(0xCu), task + 0x20u});
    call(rt, ctx, 0x08BD4A8Cu, {word(rt, frame.at(8u))});
    release_block(rt, ctx, word(rt, frame.at(0xCu)));
    release_owner_reference_r2258(rt, ctx, owner);

    const u32 made = word(rt, self);
    const u32 made_block = word(rt, self + 4u);
    put(rt, frame.at(4u), made_block);
    put(rt, frame.at(0u), made);
    give(ctx, made);
    retain_block(rt, ctx, made_block);
    call(rt, ctx, 0x0890A78Cu, {made + 0x144u, name, 0x08CA16DCu, 0u, owner_pointer, frame.at(0u)});
    release_block(rt, ctx, word(rt, frame.at(4u)));
}

// Weighted sum of squares over count (byte at a0 + 0x149D) floats: sum of weight[i] * (x[i]^2 + y[i]^2), x = a1, y = a2,
// weight = a3. Returns (f13 - sum) * f12 + sum, with the products kept as the asm orders them.
void func_089424EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 count = u8_at(rt, argument(ctx, 0) + 0x149Du);
    const u32 xs = argument(ctx, 1), ys = argument(ctx, 2), weights = argument(ctx, 3);
    const float scale = float_argument(ctx, 0), target = float_argument(ctx, 1);
    float sum = 0.0f;
    if (signed_of(count) > 0) {
        for (u32 index = 0u; index != count; ++index) {
            const float x = float_at(rt, xs + index * 4u);
            const float y = float_at(rt, ys + index * 4u);
            const float weight = float_at(rt, weights + index * 4u);
            sum = sum + weight * (x * x + y * y);
        }
    }
    give_float(ctx, (target - sum) * scale + sum);
}

// Reads one value from the stream (a1) through its virtual +8 into a frame slot with a temporary reader, then drops the reader.
void func_08970938(Runtime &rt, AllegrexContext &ctx) {
    const u32 stream = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 table = word(rt, stream);
    const u32 reader = frame.at(0x8u);
    make_reader_r2258(rt, reader, 0x08CCD978u, frame.at(0x4u));
    call_pointer(rt, ctx, word(rt, table + 8u), {stream, reader, table});
    destroy_reader_r2258(rt, ctx, reader, frame.at(0u));
}

// Reads a word from the stream (a1) through its vtable +8 reader and passes it to 0x08965DF8(object, 2, value); marks flag
// 0x20 of object+0xE4, and the first time sets bits 4-7 of object+0xE0. Returns the flags word.
void func_08970B80(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 stream = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    if ((word(rt, object + 0xE4u) & 0x20u) == 0u) {
        put(rt, object + 0xE0u, with_bit_field(word(rt, object + 0xE0u), 0xFu, 4u, 4u));
    }
    const u32 table = word(rt, stream);
    const u32 reader = frame.at(0x8u);
    make_reader_r2258(rt, reader, 0x08CCD978u, frame.at(0x4u));
    call_pointer(rt, ctx, word(rt, table + 8u), {stream, reader, table});
    destroy_reader_r2258(rt, ctx, reader, frame.at(0u));
    call(rt, ctx, 0x08965DF8u, {object, 2u, word(rt, frame.at(4u))});
    const u32 flags = word(rt, object + 0xE4u) | 0x20u;
    put(rt, object + 0xE4u, flags);
    give(ctx, flags);
}

} // namespace st_088A3EF0
} // namespace gt::game

GT_DECOMP(0x088A3EF0u, gt::game::st_088A3EF0::func_088A3EF0, gt::ReturnKind::Word);
GT_DECOMP(0x0890703Cu, gt::game::st_088A3EF0::func_0890703C, gt::ReturnKind::Word);
GT_DECOMP(0x089424ECu, gt::game::st_088A3EF0::func_089424EC, gt::ReturnKind::Float);
GT_DECOMP(0x08970938u, gt::game::st_088A3EF0::func_08970938, gt::ReturnKind::Word);
GT_DECOMP(0x08970B80u, gt::game::st_088A3EF0::func_08970B80, gt::ReturnKind::Word);
