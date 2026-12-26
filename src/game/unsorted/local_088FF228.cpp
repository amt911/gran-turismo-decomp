// Functions that share the helpers of this file.
#include "gt/functions/088F.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void copy_result(Runtime &rt, u32 to, u32 from) {
    for (u32 offset = 0u; offset < 0x3Cu; offset += 4u) put(rt, to + offset, word(rt, from + offset));
}

u32 add_word(Runtime &rt, u32 address, u32 delta) {
    const u32 old = word(rt, address);
    put(rt, address, old + delta);
    return old;
}

void release(Game &game, u32 count) {
    if (count == 0u) return;
    if (add_word(game, count + 4u, ~0u) != 1u) return;
    call_pointer(game, word(game, word(game, count) + 8u), {count});
    if (add_word(game, count + 8u, ~0u) != 1u) return;
    call_pointer(game, word(game, word(game, count) + 0xCu), {count});
}

void fetch_shared(Game &game, u32 self, u32 size, u32 pointer_slot) {
    constexpr u32 kNodeVtable = 0x08CC2F90u;
    const u32 data = word(game, self);
    const u32 manager = func_089624EC(game, data + 0x10u);
    const u32 pool = word(game, manager);
    if (pool == 0u) {
        put(game, pointer_slot, 0u);
        put(game, pointer_slot + 4u, 0u);
        return;
    }
    const u32 lock = pool + 0x6Cu;
    func_08B34888(game, lock);
    const u32 block = func_08B2CB18(game, pool + 8u, size, 0x80u);
    func_08B34B24(game, lock);

    const u32 owner = word(game, manager + 4u);
    const u32 allocator = word(game, manager);
    if (owner != 0u) (void)add_word(game, owner + 4u, 1u);
    put(game, pointer_slot, block);
    if (owner != 0u) {
        (void)add_word(game, owner + 4u, 1u);
        (void)add_word(game, owner + 4u, 1u);
    }
    const u32 node = static_cast<u32>(func_08B62344(game, 0x18u));
    put(game, node + 4u, 1u);
    put(game, node, kNodeVtable);
    put(game, node + 8u, 1u);
    put(game, node + 0xCu, block);
    put(game, node + 0x10u, allocator);
    put(game, node + 0x14u, owner);
    if (owner != 0u) (void)add_word(game, owner + 4u, 1u);
    put(game, pointer_slot + 4u, node);
    release(game, owner);
    if (word(game, pointer_slot + 4u) == 0u) (void)func_08BBD3B4(game, allocator, block);
    release(game, owner);
    func_08B8E380(game, pointer_slot + 4u, block, block);
    release(game, owner);
}

} // namespace

GT_FUNCTION(0x088FF228u, func_088FF228, Void, (Game &game, u32 self, u32 name)) {
    constexpr u32 kPathFormat1 = 0x08CA1228u;
    constexpr u32 kPathFormat2 = 0x08CA1234u;
    constexpr u32 kPathFormat3 = 0x08CA1240u;
    constexpr u32 kPathFormat4 = 0x08CA124Cu;
    constexpr u32 kPathFormat5 = 0x08CA1254u;
    const u32 lock = self + 0x10u;
    Frame frame(game, 0x300u);
    gt_libc_page_heap_heap_lock(game, lock);
    if (u8_at(game, self + 0xBu) == 0u || u8_at(game, self + 0xAu) != 0u) {
        gt_libc_page_heap_heap_unlock(game, lock);
        return;
    }

    const u32 full_length = frame.at(0x0u);
    const u32 length_slot = frame.at(0x4u);
    const u32 request_slot = frame.at(0x8u);
    const u32 key = frame.at(0xCu);
    const u32 shared = frame.at(0x34u);        // {pointer, count}
    const u32 first_path = frame.at(0x3Cu);
    const u32 second_path = frame.at(0x7Cu);
    const u32 third_path = frame.at(0xBCu);
    const u32 name_path = frame.at(0xFCu);
    const u32 first_result = frame.at(0x140u);
    const u32 second_result = frame.at(0x180u);

    put(game, full_length, 4u);
    put8(game, self + 0xAu, 1u);
    const u32 length = gt_libc_strlen(game, name);
    put(game, length_slot, length);
    put(game, length_slot, word(game, length < 4u ? length_slot : full_length));
    gt_libc_memcpy(game, key, name, word(game, length_slot));
    put8(game, key + word(game, length_slot), 0u);
    gt_libc_sprintf(game, first_path, kPathFormat1, key);
    gt_libc_sprintf(game, second_path, kPathFormat2, key);
    gt_libc_sprintf(game, third_path, kPathFormat3, key);
    gt_libc_snprintf(game, name_path, 0x40u, kPathFormat4, name);

    if (gt_libc_strcmp(game, name_path, word(game, self) + 0x44u) == 0u) {
        put8(game, self + 0x8u, 1u);
        put8(game, self + 0xAu, 0u);
        put8(game, self + 0xCu, 0u);
        gt_libc_page_heap_heap_unlock(game, lock);
        return;
    }
    if (u8_at(game, self + 0xCu) != 0u) (void)func_088FE6BC(game, self);
    put8(game, self + 0x9u, 1u);
    put8(game, self + 0x8u, 0u);
    func_08B0EC60(game, frame.at(0x1C0u), first_path);
    copy_result(game, second_result, frame.at(0x1C0u));

    if (word(game, second_result) == 0u) {
        const u32 size = word(game, frame.at(0x190u));
        put(game, frame.at(0x2C0u), size);
        fetch_shared(game, self, size, shared);
        func_08B10170(game, frame.at(0x200u), first_path, word(game, shared), word(game, frame.at(0x2C0u)), 1u);
        copy_result(game, first_result, frame.at(0x200u));
        if (word(game, first_result) == 0u) {
            {
                u32 temp = frame.at(0x2Cu);
                const u32 target = word(game, self) + 0x28u;
                const u32 count = word(game, shared + 4u);
                const u32 pointer = word(game, shared);
                put(game, temp + 4u, count);
                put(game, temp, pointer);
                if (count != 0u) (void)add_word(game, count + 4u, 1u);
                put(game, target, word(game, temp));
                func_08BAEF98(game, target + 4u, temp + 4u);
                release(game, word(game, temp + 4u));
            }
            func_0890778C(game, word(game, word(game, self) + 0x28u));
        } else {
            {
                u32 data = word(game, self);
                const u32 count = word(game, data + 0x28u + 4u);
                put(game, data + 0x28u, 0u);
                put(game, data + 0x28u + 4u, 0u);
                release(game, count);
            }
        }
        func_08BAEC80(game, shared + 4u);
    }

    func_08B0EC60(game, frame.at(0x240u), second_path);
    copy_result(game, first_result, frame.at(0x240u));
    const u32 second_size = word(game, frame.at(0x150u));
    if (word(game, first_result) == 0u) {
        fetch_shared(game, self, second_size, shared);
        func_08B10170(game, frame.at(0x280u), second_path, word(game, shared), second_size, 1u);
        copy_result(game, second_result, frame.at(0x280u));
        if (word(game, second_result) == 0u) {
            {
                u32 temp = frame.at(0x24u);
                const u32 target = word(game, self) + 0x34u;
                const u32 count = word(game, shared + 4u);
                const u32 pointer = word(game, shared);
                put(game, temp + 4u, count);
                put(game, temp, pointer);
                if (count != 0u) (void)add_word(game, count + 4u, 1u);
                put(game, target, word(game, temp));
                func_08BAEF98(game, target + 4u, temp + 4u);
                release(game, word(game, temp + 4u));
            }
            func_088FDDF8(game, word(game, word(game, self) + 0x34u));
        } else {
            {
                u32 data = word(game, self);
                const u32 count = word(game, data + 0x34u + 4u);
                put(game, data + 0x34u, 0u);
                put(game, data + 0x34u + 4u, 0u);
                release(game, count);
            }
        }
        release(game, word(game, shared + 4u));
    }

    const u32 request = static_cast<u32>(func_08B62344(game, 0x3Cu));
    func_08B28D34(game, request);
    put(game, request + 0x2Cu, 0u);
    put8(game, request + 0x30u, 0u);
    put(game, request + 0x34u, 0u);
    put(game, request + 0x38u, 0u);
    put(game, request_slot, request);
    func_08BD25E4(game, frame.at(0x1Cu), word(game, self), name_path, third_path, request_slot);
    func_08BD0C84(game, word(game, frame.at(0x1Cu)));
    func_08BAEC80(game, frame.at(0x20u));
    gt_libc_snprintf(game, second_result, 0x40u, kPathFormat5, key);
    put(game, frame.at(0x14u), 0u);
    put(game, frame.at(0x18u), 0u);
    const u32 data = word(game, self);
    func_08BCF9E4(game, data + 0x3Cu, data + 0x10u, second_result, request_slot, 0x10u, frame.at(0x14u));
    release(game, word(game, frame.at(0x18u)));

    const u32 submitted = word(game, request_slot);
    func_08B34888(game, submitted);
    if (word(game, submitted + 0x2Cu) != 0u && u8_at(game, submitted + 0x30u) == 0u) {
        put8(game, submitted + 0x30u, 1u);
        func_08B34B2C(game, submitted);
        put8(game, submitted + 0x30u, 0u);
    }
    func_08B34B24(game, submitted);
    if (word(game, word(game, self) + 0x3Cu) != 0u) (void)func_08900058(game, word(game, word(game, self) + 0x3Cu));

    if (word(game, word(game, self) + 0x20u) == 0u || u8_at(game, self + 0x9u) == 0u) {
        put8(game, self + 0x9u, 1u);
    } else {
        func_08B7C830(game, word(game, self) + 0x44u, name_path, 0x20u);
        const u32 block = word(game, self);
        if (word(game, block + 0x28u) != 0u) {
            const u32 model = word(game, block + 0x20u);
            const u32 parts = model != 0u ? word(game, model + 0x48u) : 0u;
            const u32 first_part = func_08907694(game, word(game, block + 0x28u), 1u);
            const u32 first_model = word(game, word(game, self) + 0x20u);
            const u32 first_source = first_model != 0u ? word(game, first_model + 0x48u) : 0u;
            const u32 first = func_08BCF6F4(game, first_part, word(game, first_source + 0x64u));
            put(game, parts + 0x64u, first);
            const u32 again = word(game, self);
            const u32 second_model = word(game, again + 0x20u);
            const u32 second_parts = second_model != 0u ? word(game, second_model + 0x48u) : 0u;
            const u32 second_part = func_08907694(game, word(game, again + 0x28u), 4u);
            const u32 third_model = word(game, word(game, self) + 0x20u);
            const u32 second_source = third_model != 0u ? word(game, third_model + 0x48u) : 0u;
            const u32 second = func_08BCF6F4(game, second_part, word(game, second_source + 0x68u));
            put(game, second_parts + 0x68u, second);
        }
        put8(game, self + 0x8u, 1u);
    }

    const u32 pending = word(game, request_slot);
    func_08B34888(game, pending);
    if (word(game, pending + 0x2Cu) == 0u) {
        func_08B34B24(game, pending);
        const u32 callback_pair = pending + 0x34u;
        const u32 callback = word(game, callback_pair + 4u);
        if (callback != 0u) {
            call_pointer(game, word(game, word(game, callback)), {callback, word(game, pending + 0x34u)});
            put(game, callback_pair + 4u, 0u);
            put(game, pending + 0x34u, 0u);
        }
        func_08B28BE0(game);
        func_08B64654(game, pending);
    } else {
        u32 object = 0u;
        u32 owner = 0u;
        put(game, pending + 0x2Cu, word(game, pending + 0x2Cu) - 1u);
        if (word(game, pending + 0x2Cu) == 0u) {
            const u32 queued = word(game, pending + 0x34u);
            if (queued != 0u) {
                owner = word(game, pending + 0x38u);
                object = queued;
                put(game, pending + 0x34u, 0u);
                put(game, pending + 0x38u, 0u);
            }
            if (u8_at(game, pending + 0x30u) != 0u) (void)func_08B34C1C(game, pending);
        }
        func_08B34B24(game, pending);
        if (object != 0u) (void)call_pointer(game, word(game, word(game, object) + 8u), {object});
        if (owner != 0u) (void)call_pointer(game, word(game, word(game, owner)), {owner, object});
    }
    put8(game, self + 0xAu, 0u);
    put8(game, self + 0xCu, 0u);
    gt_libc_page_heap_heap_unlock(game, lock);
}

} // namespace gt::game
