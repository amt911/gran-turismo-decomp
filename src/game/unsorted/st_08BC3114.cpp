// Structured rewrites of functions from 08BC3114 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BC3114 {

using namespace gt::game::structured;

namespace {

// Copies `size` bytes (a multiple of 16) in blocks of four words: each block is read whole before it is written.
static void copy_blocks_881(Runtime &rt, u32 destination, u32 source, u32 size) {
    for (u32 offset = 0u; offset != size; offset += 0x10u) {
        const u32 first = word(rt, source + offset), second = word(rt, source + offset + 4u);
        const u32 third = word(rt, source + offset + 8u), fourth = word(rt, source + offset + 0xCu);
        put(rt, destination + offset, first);
        put(rt, destination + offset + 4u, second);
        put(rt, destination + offset + 8u, third);
        put(rt, destination + offset + 0xCu, fourth);
    }
}

// Assigns a shared control block to the slot: the new one is retained, the one the slot holds then is released.
static void assign_block_881(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 block) {
    if (block == word(rt, slot)) return;
    retain_block(rt, ctx, block);
    release_block(rt, ctx, word(rt, slot));
    put(rt, slot, block);
}

} // namespace

// Clones the object in a0: allocates 0x4B0 bytes, sets the vtable 0x08CC43E8 and copies the 0x4AC bytes after it. Returns the copy.
void func_08BC3114(Runtime &rt, AllegrexContext &ctx) {
    const u32 original = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x08B62344u, {0x4B0u});
    put(rt, object, 0x08CC43E8u);
    copy_blocks_881(rt, object + 4u, original + 4u, 0x4A0u);
    const u32 third = word(rt, original + 0x4ACu);
    const u32 first = word(rt, original + 0x4A4u);
    const u32 second = word(rt, original + 0x4A8u);
    put(rt, object + 0x4ACu, third);
    put(rt, object + 0x4A4u, first);
    put(rt, object + 0x4A8u, second);
    give(ctx, object);
}

// Clones the object in a0: allocates 0x2C bytes, sets the vtable 0x08CC4590 and copies the 0x28 bytes after it. Returns the copy.
void func_08BC3250(Runtime &rt, AllegrexContext &ctx) {
    const u32 original = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x08B62344u, {0x2Cu});
    put(rt, object, 0x08CC4590u);
    copy_blocks_881(rt, object + 4u, original + 4u, 0x20u);
    const u32 second = word(rt, original + 0x28u);
    const u32 first = word(rt, original + 0x24u);
    put(rt, object + 0x28u, second);
    put(rt, object + 0x24u, first);
    give(ctx, object);
}

// Clones the object in a0: allocates 0x10 bytes, sets the vtable 0x08CC5190 and copies the words at +8 and +0xC.
void func_08BC3328(Runtime &rt, AllegrexContext &ctx) {
    const u32 original = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x08B62344u, {0x10u});
    put(rt, object, 0x08CC5190u);
    const u32 field_8 = word(rt, original + 8u);
    const u32 field_C = word(rt, original + 0xCu);
    put(rt, object + 8u, field_8);
    put(rt, object + 0xCu, field_C);
}

// Clones the object in a0: allocates 0x10 bytes, sets the vtable 0x08CC5148 and copies the words at +8 and +0xC.
void func_08BC336C(Runtime &rt, AllegrexContext &ctx) {
    const u32 original = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x08B62344u, {0x10u});
    put(rt, object, 0x08CC5148u);
    const u32 field_8 = word(rt, original + 8u);
    const u32 field_C = word(rt, original + 0xCu);
    put(rt, object + 8u, field_8);
    put(rt, object + 0xCu, field_C);
}

// Makes a shared pointer in a0 (out): a 0xC-byte object {vtable, a1, *a2} and its 0x10-byte control block, both with counts of 1.
// 0x08B8E380 then links the two. Returns out.
void func_08BC7744(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 object = call(rt, ctx, 0x08B62344u, {0xCu});
    put(rt, object + 4u, value);
    put(rt, object, 0x08CC5270u);
    put(rt, object + 8u, word(rt, source));
    put(rt, out, object);
    const u32 block = call(rt, ctx, 0x08B62344u, {0x10u});
    put(rt, block + 4u, 1u);
    put(rt, block + 0xCu, object);
    put(rt, block, 0x08CC52A0u);
    put(rt, block + 8u, 1u);
    put(rt, out + 4u, block);
    call(rt, ctx, 0x08B8E380u, {out + 4u, object, object, 1u});
    give(ctx, out);
}

// Adds a1 to the word at a0 when it is not zero and passes the new value to 0x088FBACC. Returns the old word if it was zero.
void func_08BD2CB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = argument(ctx, 0);
    const u32 delta = argument(ctx, 1);
    const u32 value = word(rt, slot);
    give(ctx, value);
    if (value == 0u) return;
    put(rt, slot, value + delta);
    tail_call(ctx, 0x088FBACCu, {value + delta, delta, slot});
}

// Adds a1 to the word at a0 when it is not zero and passes the new value to 0x08908F54. Returns the old word if it was zero.
void func_08BD2D24(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = argument(ctx, 0);
    const u32 delta = argument(ctx, 1);
    const u32 value = word(rt, slot);
    give(ctx, value);
    if (value == 0u) return;
    put(rt, slot, value + delta);
    tail_call(ctx, 0x08908F54u, {value + delta, delta, slot});
}

// Passes a non-null object in a0 to 0x08AF8AB0, with 0 as the second argument.
void func_08BD2D48(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    const u32 object = argument(ctx, 0);
    if (object == 0u) return;
    tail_call(ctx, 0x08AF8AB0u, {object, 0u});
}

// When a1 is negative, calls 0x08AF2954 with the word at a0 and a1. Returns a1 otherwise.
void func_08BD2DDC(Runtime &rt, AllegrexContext &ctx) {
    const u32 handle = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    give(ctx, value);
    if (signed_of(value) >= 0) return;
    tail_call(ctx, 0x08AF2954u, {word(rt, handle), value});
}

// Calls 0x08BD3008 with the word at +4 of a0, a1 unchanged and the halfword at +8 of a0.
void func_08BD307C(Runtime &rt, AllegrexContext &ctx) {
    const u32 pair = argument(ctx, 0);
    const u32 kind = u16_at(rt, pair + 8u);
    tail_call(ctx, 0x08BD3008u, {word(rt, pair + 4u), argument(ctx, 1), kind});
}

// One step of the task object in a0, chosen by the state at +4: 0 starts it, 0xFA builds the shared holder at +0x80 / +0x84 once
// the worker at +8 is idle, 0x107 hands that pair to the owner at +0x38. A scoped reference built in the frame is released at the end.
void func_08BD4A8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const u32 reference = frame.at(8u);
    call(rt, ctx, 0x08BD3C3Cu, {reference, object});

    const u32 table = word(rt, object);
    const u32 update = word(rt, table + 0xCu);
    give(ctx, table);  // what an empty override of slot 0xC returns
    call(rt, ctx, update, {object, 0u});

    const u32 state = word(rt, object + 4u);
    if (state == 0xFAu) {
        const u32 worker = word(rt, object + 8u);
        const u32 busy = word(rt, worker + 0xA8u);
        give(ctx, worker + 0xA8u);
        if (busy == 0u) {
            const u32 request = word(rt, worker + 0xB8u);
            const u32 manager = word(rt, object + 0x38u);
            put(rt, object + 0x7Cu, request);
            give(ctx, request);
            const u32 found = call(rt, ctx, 0x089624ECu, {manager + 4u});
            const u32 record = word(rt, found);
            u32 data = word(rt, object + 0x7Cu);
            if (record != 0u) {
                const u32 lock = record + 0x6Cu;
                call(rt, ctx, 0x08B34888u, {lock});
                data = call(rt, ctx, 0x08B2CB18u, {record + 8u, data, 0x80u});
                call(rt, ctx, 0x08B34B24u, {lock});

                const u32 member = word(rt, found + 4u);
                const u32 source = word(rt, found);
                retain_block(rt, ctx, member);
                put(rt, frame.at(0u), data);
                retain_block(rt, ctx, member);
                retain_block(rt, ctx, member);

                const u32 created = call(rt, ctx, 0x08B62344u, {0x18u});
                put(rt, created + 4u, 1u);
                put(rt, created, 0x08CC2F90u);
                put(rt, created + 8u, 1u);
                put(rt, created + 0xCu, data);
                put(rt, created + 0x10u, source);
                put(rt, created + 0x14u, member);
                retain_block(rt, ctx, member);
                put(rt, frame.at(4u), created);
                release_block(rt, ctx, member);

                const u32 allocated = word(rt, frame.at(4u));
                give(ctx, allocated);
                if (allocated == 0u) {  // no holder: the record is given the data back under its lock
                    const u32 source_lock = source + 0x6Cu;
                    const u32 queue = source + 8u;
                    call(rt, ctx, 0x08B34888u, {source_lock});
                    call(rt, ctx, 0x08B2CE7Cu, {queue, data});
                    const u32 amount = call(rt, ctx, 0x08B2D1A8u, {queue});
                    if (amount == word(rt, source + 0x68u)) call(rt, ctx, 0x08B34CA0u, {source_lock});
                    call(rt, ctx, 0x08B34B24u, {source_lock});
                }
                release_block(rt, ctx, member);
                call(rt, ctx, 0x08B8E380u, {frame.at(4u), data, data});
                release_block(rt, ctx, member);
            } else {
                put(rt, frame.at(0u), 0u);
                put(rt, frame.at(4u), 0u);
            }

            const u32 holder = word(rt, frame.at(4u));
            const u32 value = word(rt, frame.at(0u));
            retain_block(rt, ctx, holder);
            put(rt, object + 0x80u, value);
            assign_block_881(rt, ctx, object + 0x84u, holder);
            release_block(rt, ctx, holder);
            release_block(rt, ctx, word(rt, frame.at(4u)));
            put(rt, object + 4u, 0x107u);
            give(ctx, 0x107u);
            call(rt, ctx, 0x08AC0448u, {object, word(rt, object + 0x80u), word(rt, object + 0x7Cu), reference});
        }
    } else if (state == 0x107u) {
        const u32 worker = word(rt, object + 8u);
        const u32 busy = word(rt, worker + 0xA8u);
        give(ctx, worker);
        if (busy == 0u) {
            call(rt, ctx, 0x08AF771Cu, {word(rt, object + 0x80u), 0u});
            call(rt, ctx, 0x08AF7B0Cu, {word(rt, object + 0x80u), 0xFFFFFFFFu});
            const u32 owner = word(rt, object + 0x38u);
            put(rt, owner + 0x13Cu, word(rt, object + 0x80u));
            give(ctx, owner);
            assign_block_881(rt, ctx, owner + 0x140u, word(rt, object + 0x84u));
        }
    } else if (state == 0u) {
        give(ctx, 0x107u);  // left over from the state test
        call(rt, ctx, 0x08AC04B4u, {object, 0u, object + 0x3Cu, 1u, 0u});
        put(rt, object + 4u, 0xFAu);
        call_virtual(rt, ctx, object, 0xCu, {object, reference});
        const u32 worker = word(rt, object + 8u);
        call_virtual(rt, ctx, worker, 8u, {worker});
    } else {
        give(ctx, 0x107u);
    }
    release_block(rt, ctx, word(rt, frame.at(0xCu)));
}

// Runs 0x08BD5B3C, then 0x08BD5B54(a0, &array[i]) for the a2 words of the array named by the pointer at a1, if it is not null.
void func_08BD5B6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    const u32 slot = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08BD5B3Cu, {target, slot, count});
    u32 array = word(rt, slot);
    give(ctx, array);
    if (array == 0u || count == 0u) return;
    u32 index = 0u;
    for (;;) {
        call(rt, ctx, 0x08BD5B54u, {target, array + index * 4u});
        ++index;
        if (index == count) break;
        array = word(rt, slot);
        give(ctx, array);
    }
}

} // namespace st_08BC3114
} // namespace gt::game

GT_DECOMP(0x08BC3114u, gt::game::st_08BC3114::func_08BC3114, gt::ReturnKind::Word);
GT_DECOMP(0x08BC3250u, gt::game::st_08BC3114::func_08BC3250, gt::ReturnKind::Word);
GT_DECOMP(0x08BC3328u, gt::game::st_08BC3114::func_08BC3328, gt::ReturnKind::Word);
GT_DECOMP(0x08BC336Cu, gt::game::st_08BC3114::func_08BC336C, gt::ReturnKind::Word);
GT_DECOMP(0x08BC7744u, gt::game::st_08BC3114::func_08BC7744, gt::ReturnKind::Word);
GT_DECOMP(0x08BD2CB8u, gt::game::st_08BC3114::func_08BD2CB8, gt::ReturnKind::Word);
GT_DECOMP(0x08BD2D24u, gt::game::st_08BC3114::func_08BD2D24, gt::ReturnKind::Word);
GT_DECOMP(0x08BD2D48u, gt::game::st_08BC3114::func_08BD2D48, gt::ReturnKind::Word);
GT_DECOMP(0x08BD2DDCu, gt::game::st_08BC3114::func_08BD2DDC, gt::ReturnKind::Word);
GT_DECOMP(0x08BD307Cu, gt::game::st_08BC3114::func_08BD307C, gt::ReturnKind::Word);
GT_DECOMP(0x08BD4A8Cu, gt::game::st_08BC3114::func_08BD4A8C, gt::ReturnKind::Word);
GT_DECOMP(0x08BD5B6Cu, gt::game::st_08BC3114::func_08BD5B6C, gt::ReturnKind::Word);
