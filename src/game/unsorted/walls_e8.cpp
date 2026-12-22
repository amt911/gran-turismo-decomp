// Functions behind blocking imports, batch walls-e8. Hand-written from `tools.disasm`, line by line.
//
// 0x088FF228 (a0 = controller, a1 = name string): the controller's "load by name" step, run under the lock at +0x10 while the
// flag +0xB is set and +0xA is clear. The name's first four characters build four resource paths. When the last of them equals
// the name already loaded (word +0 -> +0x44) only the flag +0x8 is set. Otherwise the old state is dropped (func_088FE6BC when
// +0xC), two shared resources are fetched and handed to the controller's data block (+0x28 / +0x2C and +0x34 / +0x38), a new
// 0x3C-byte request object is built and submitted, and finally it is waited for, or its count is taken down.
//
// 0x08BEFE30 (a0 = object): func_0896418C(object, 0) runs, then the word at address 0x10 goes to object + 0x10; v0 = object.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace walls_e8 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest `jal`: v0 / v1 / f0 afterwards are the callee's.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

constexpr u32 kMutexLock = 0x08B344E0u;
constexpr u32 kMutexUnlock = 0x08B3457Cu;
constexpr u32 kLockObject = 0x08B34888u;
constexpr u32 kUnlockObject = 0x08B34B24u;
constexpr u32 kStringLength = 0x08B35F60u;
constexpr u32 kStringCopyN = 0x08B79A88u;
constexpr u32 kSprintf = 0x08B37640u;
constexpr u32 kSnprintf = 0x08B3767Cu;
constexpr u32 kStringCompare = 0x08B35FD8u;
constexpr u32 kReset = 0x088FE6BCu;
constexpr u32 kResultInit = 0x08B0EC60u;
constexpr u32 kResultLookup = 0x08B10170u;
constexpr u32 kManagerOf = 0x089624ECu;
constexpr u32 kAllocateBlock = 0x08B2CB18u;
constexpr u32 kNew = 0x08B62344u;
constexpr u32 kDelete = 0x08B64654u;
constexpr u32 kFreeBlock = 0x08BBD3B4u;
constexpr u32 kEnableShared = 0x08B8E380u;
constexpr u32 kAssignCount = 0x08BAEF98u;
constexpr u32 kDestroyCount = 0x08BAEC80u;
constexpr u32 kStartFirst = 0x0890778Cu;
constexpr u32 kStartSecond = 0x088FDDF8u;
constexpr u32 kRequestInit = 0x08B28D34u;
constexpr u32 kRequestDestroy = 0x08B28BE0u;
constexpr u32 kRequestPrepare = 0x08BD25E4u;
constexpr u32 kRequestStart = 0x08BD0C84u;
constexpr u32 kRequestSubmit = 0x08BCF9E4u;
constexpr u32 kRequestWake = 0x08B34B2Cu;
constexpr u32 kRequestCancel = 0x08B34C1Cu;
constexpr u32 kStopPrevious = 0x08900058u;
constexpr u32 kRememberName = 0x08B7C830u;
constexpr u32 kFindPart = 0x08907694u;
constexpr u32 kResolvePart = 0x08BCF6F4u;

constexpr u32 kPathFormat1 = 0x08CA1228u;
constexpr u32 kPathFormat2 = 0x08CA1234u;
constexpr u32 kPathFormat3 = 0x08CA1240u;
constexpr u32 kPathFormat4 = 0x08CA124Cu;
constexpr u32 kPathFormat5 = 0x08CA1254u;
constexpr u32 kNodeVtable = 0x08CC2F90u;

// The `lw`/`sw` loop that moves one of the 0x3C-byte result records between two stack buffers.
void copy_result(Runtime &rt, u32 to, u32 from) {
    for (u32 offset = 0u; offset < 0x3Cu; offset += 4u) put(rt, to + offset, word(rt, from + offset));
}

u32 add_word(Runtime &rt, u32 address, u32 delta) {
    const u32 old = word(rt, address);
    put(rt, address, old + delta);
    return old;
}

// Drops one reference of a shared count block (use count at +4, weak count at +8; vtable slots +8 dispose, +0xC destroy).
void release(Runtime &rt, AllegrexContext &ctx, u32 count) {
    if (count == 0u) return;
    if (add_word(rt, count + 4u, ~0u) != 1u) return;
    (void)call_full(rt, ctx, word(rt, word(rt, count) + 8u), {count});
    if (add_word(rt, count + 8u, ~0u) != 1u) return;
    (void)call_full(rt, ctx, word(rt, word(rt, count) + 0xCu), {count});
}

// Fetches a block from the manager of the controller's data (+0x10) and wraps it in a shared pointer at sp+0x34 / sp+0x38.
void fetch_shared(Runtime &rt, AllegrexContext &ctx, u32 self, u32 size, u32 pointer_slot) {
    const u32 data = word(rt, self);
    const u32 manager = call_full(rt, ctx, kManagerOf, {data + 0x10u}).v0;
    const u32 pool = word(rt, manager);
    if (pool == 0u) {
        put(rt, pointer_slot, 0u);
        put(rt, pointer_slot + 4u, 0u);
        return;
    }
    const u32 lock = pool + 0x6Cu;
    (void)call_full(rt, ctx, kLockObject, {lock});
    const u32 block = call_full(rt, ctx, kAllocateBlock, {pool + 8u, size, 0x80u}).v0;
    (void)call_full(rt, ctx, kUnlockObject, {lock});

    const u32 owner = word(rt, manager + 4u);
    const u32 allocator = word(rt, manager);
    if (owner != 0u) (void)add_word(rt, owner + 4u, 1u);
    put(rt, pointer_slot, block);
    if (owner != 0u) {
        (void)add_word(rt, owner + 4u, 1u);
        (void)add_word(rt, owner + 4u, 1u);
    }
    const u32 node = call_full(rt, ctx, kNew, {0x18u}).v0;
    put(rt, node + 4u, 1u);
    put(rt, node, kNodeVtable);
    put(rt, node + 8u, 1u);
    put(rt, node + 0xCu, block);
    put(rt, node + 0x10u, allocator);
    put(rt, node + 0x14u, owner);
    if (owner != 0u) (void)add_word(rt, owner + 4u, 1u);
    put(rt, pointer_slot + 4u, node);
    release(rt, ctx, owner);
    if (word(rt, pointer_slot + 4u) == 0u) (void)call_full(rt, ctx, kFreeBlock, {allocator, block});
    release(rt, ctx, owner);
    (void)call_full(rt, ctx, kEnableShared, {pointer_slot + 4u, block, block});
    release(rt, ctx, owner);
}

// Puts the shared pointer at sp+0x34 / sp+0x38 into the data block's pair at `member`, through a temporary copy at `temp`.
void publish(Runtime &rt, AllegrexContext &ctx, u32 self, u32 member, u32 shared, u32 temp) {
    const u32 target = word(rt, self) + member;
    const u32 count = word(rt, shared + 4u);
    const u32 pointer = word(rt, shared);
    put(rt, temp + 4u, count);
    put(rt, temp, pointer);
    if (count != 0u) (void)add_word(rt, count + 4u, 1u);
    put(rt, target, word(rt, temp));
    (void)call_full(rt, ctx, kAssignCount, {target + 4u, temp + 4u});
    release(rt, ctx, word(rt, temp + 4u));
}

// Empties the data block's pair at `member` and drops the reference it held.
void clear_member(Runtime &rt, AllegrexContext &ctx, u32 data, u32 member) {
    const u32 count = word(rt, data + member + 4u);
    put(rt, data + member, 0u);
    put(rt, data + member + 4u, 0u);
    release(rt, ctx, count);
}

void func_088FF228(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 name = ctx.gpr[5];
    const u32 lock = self + 0x10u;
    GuestFrame frame(ctx, 0x300u);
    (void)call_full(rt, ctx, kMutexLock, {lock});
    if (rt.memory().load8(self + 0xBu) == 0u || rt.memory().load8(self + 0xAu) != 0u) {
        (void)call_full(rt, ctx, kMutexUnlock, {lock});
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

    put(rt, full_length, 4u);
    rt.memory().store8(self + 0xAu, 1u);
    const u32 length = call_full(rt, ctx, kStringLength, {name}).v0;
    put(rt, length_slot, length);
    put(rt, length_slot, word(rt, length < 4u ? length_slot : full_length));
    (void)call_full(rt, ctx, kStringCopyN, {key, name, word(rt, length_slot)});
    rt.memory().store8(key + word(rt, length_slot), 0u);
    (void)call_full(rt, ctx, kSprintf, {first_path, kPathFormat1, key});
    (void)call_full(rt, ctx, kSprintf, {second_path, kPathFormat2, key});
    (void)call_full(rt, ctx, kSprintf, {third_path, kPathFormat3, key});
    (void)call_full(rt, ctx, kSnprintf, {name_path, 0x40u, kPathFormat4, name});

    if (call_full(rt, ctx, kStringCompare, {name_path, word(rt, self) + 0x44u}).v0 == 0u) {
        rt.memory().store8(self + 0x8u, 1u);
        rt.memory().store8(self + 0xAu, 0u);
        rt.memory().store8(self + 0xCu, 0u);
        (void)call_full(rt, ctx, kMutexUnlock, {lock});
        return;
    }
    if (rt.memory().load8(self + 0xCu) != 0u) (void)call_full(rt, ctx, kReset, {self});
    rt.memory().store8(self + 0x9u, 1u);
    rt.memory().store8(self + 0x8u, 0u);
    (void)call_full(rt, ctx, kResultInit, {frame.at(0x1C0u), first_path});
    copy_result(rt, second_result, frame.at(0x1C0u));

    if (word(rt, second_result) == 0u) {
        const u32 size = word(rt, frame.at(0x190u));
        put(rt, frame.at(0x2C0u), size);
        fetch_shared(rt, ctx, self, size, shared);
        (void)call_full(rt, ctx, kResultLookup, {frame.at(0x200u), first_path, word(rt, shared), word(rt, frame.at(0x2C0u)), 1u});
        copy_result(rt, first_result, frame.at(0x200u));
        if (word(rt, first_result) == 0u) {
            publish(rt, ctx, self, 0x28u, shared, frame.at(0x2Cu));
            (void)call_full(rt, ctx, kStartFirst, {word(rt, word(rt, self) + 0x28u)});
        } else {
            clear_member(rt, ctx, word(rt, self), 0x28u);
        }
        (void)call_full(rt, ctx, kDestroyCount, {shared + 4u});
    }

    (void)call_full(rt, ctx, kResultInit, {frame.at(0x240u), second_path});
    copy_result(rt, first_result, frame.at(0x240u));
    const u32 second_size = word(rt, frame.at(0x150u));
    if (word(rt, first_result) == 0u) {
        fetch_shared(rt, ctx, self, second_size, shared);
        (void)call_full(rt, ctx, kResultLookup, {frame.at(0x280u), second_path, word(rt, shared), second_size, 1u});
        copy_result(rt, second_result, frame.at(0x280u));
        if (word(rt, second_result) == 0u) {
            publish(rt, ctx, self, 0x34u, shared, frame.at(0x24u));
            (void)call_full(rt, ctx, kStartSecond, {word(rt, word(rt, self) + 0x34u)});
        } else {
            clear_member(rt, ctx, word(rt, self), 0x34u);
        }
        release(rt, ctx, word(rt, shared + 4u));
    }

    const u32 request = call_full(rt, ctx, kNew, {0x3Cu}).v0;
    (void)call_full(rt, ctx, kRequestInit, {request});
    put(rt, request + 0x2Cu, 0u);
    rt.memory().store8(request + 0x30u, 0u);
    put(rt, request + 0x34u, 0u);
    put(rt, request + 0x38u, 0u);
    put(rt, request_slot, request);
    (void)call_full(rt, ctx, kRequestPrepare, {frame.at(0x1Cu), word(rt, self), name_path, third_path, request_slot});
    (void)call_full(rt, ctx, kRequestStart, {word(rt, frame.at(0x1Cu))});
    (void)call_full(rt, ctx, kDestroyCount, {frame.at(0x20u)});
    (void)call_full(rt, ctx, kSnprintf, {second_result, 0x40u, kPathFormat5, key});
    put(rt, frame.at(0x14u), 0u);
    put(rt, frame.at(0x18u), 0u);
    const u32 data = word(rt, self);
    (void)call_full(rt, ctx, kRequestSubmit,
                    {data + 0x3Cu, data + 0x10u, second_result, request_slot, 0x10u, frame.at(0x14u)});
    release(rt, ctx, word(rt, frame.at(0x18u)));

    const u32 submitted = word(rt, request_slot);
    (void)call_full(rt, ctx, kLockObject, {submitted});
    if (word(rt, submitted + 0x2Cu) != 0u && rt.memory().load8(submitted + 0x30u) == 0u) {
        rt.memory().store8(submitted + 0x30u, 1u);
        (void)call_full(rt, ctx, kRequestWake, {submitted});
        rt.memory().store8(submitted + 0x30u, 0u);
    }
    (void)call_full(rt, ctx, kUnlockObject, {submitted});
    if (word(rt, word(rt, self) + 0x3Cu) != 0u) (void)call_full(rt, ctx, kStopPrevious, {word(rt, word(rt, self) + 0x3Cu)});

    if (word(rt, word(rt, self) + 0x20u) == 0u || rt.memory().load8(self + 0x9u) == 0u) {
        rt.memory().store8(self + 0x9u, 1u);
    } else {
        (void)call_full(rt, ctx, kRememberName, {word(rt, self) + 0x44u, name_path, 0x20u});
        const u32 block = word(rt, self);
        if (word(rt, block + 0x28u) != 0u) {
            const u32 model = word(rt, block + 0x20u);
            const u32 parts = model != 0u ? word(rt, model + 0x48u) : 0u;
            const u32 first_part = call_full(rt, ctx, kFindPart, {word(rt, block + 0x28u), 1u}).v0;
            const u32 first_model = word(rt, word(rt, self) + 0x20u);
            const u32 first_source = first_model != 0u ? word(rt, first_model + 0x48u) : 0u;
            const u32 first = call_full(rt, ctx, kResolvePart, {first_part, word(rt, first_source + 0x64u)}).v0;
            put(rt, parts + 0x64u, first);
            const u32 again = word(rt, self);
            const u32 second_model = word(rt, again + 0x20u);
            const u32 second_parts = second_model != 0u ? word(rt, second_model + 0x48u) : 0u;
            const u32 second_part = call_full(rt, ctx, kFindPart, {word(rt, again + 0x28u), 4u}).v0;
            const u32 third_model = word(rt, word(rt, self) + 0x20u);
            const u32 second_source = third_model != 0u ? word(rt, third_model + 0x48u) : 0u;
            const u32 second = call_full(rt, ctx, kResolvePart, {second_part, word(rt, second_source + 0x68u)}).v0;
            put(rt, second_parts + 0x68u, second);
        }
        rt.memory().store8(self + 0x8u, 1u);
    }

    const u32 pending = word(rt, request_slot);
    (void)call_full(rt, ctx, kLockObject, {pending});
    if (word(rt, pending + 0x2Cu) == 0u) {
        (void)call_full(rt, ctx, kUnlockObject, {pending});
        const u32 callback_pair = pending + 0x34u;
        const u32 callback = word(rt, callback_pair + 4u);
        if (callback != 0u) {
            (void)call_full(rt, ctx, word(rt, word(rt, callback)), {callback, word(rt, pending + 0x34u)});
            put(rt, callback_pair + 4u, 0u);
            put(rt, pending + 0x34u, 0u);
        }
        (void)call_full(rt, ctx, kRequestDestroy, {pending});
        (void)call_full(rt, ctx, kDelete, {pending});
    } else {
        u32 object = 0u;
        u32 owner = 0u;
        put(rt, pending + 0x2Cu, word(rt, pending + 0x2Cu) - 1u);
        if (word(rt, pending + 0x2Cu) == 0u) {
            const u32 queued = word(rt, pending + 0x34u);
            if (queued != 0u) {
                owner = word(rt, pending + 0x38u);
                object = queued;
                put(rt, pending + 0x34u, 0u);
                put(rt, pending + 0x38u, 0u);
            }
            if (rt.memory().load8(pending + 0x30u) != 0u) (void)call_full(rt, ctx, kRequestCancel, {pending});
        }
        (void)call_full(rt, ctx, kUnlockObject, {pending});
        if (object != 0u) (void)call_full(rt, ctx, word(rt, word(rt, object) + 8u), {object});
        if (owner != 0u) (void)call_full(rt, ctx, word(rt, word(rt, owner)), {owner, object});
    }
    rt.memory().store8(self + 0xAu, 0u);
    rt.memory().store8(self + 0xCu, 0u);
    (void)call_full(rt, ctx, kMutexUnlock, {lock});
}

constexpr u32 kLoadVector = 0x0896418Cu;

void func_08BEFE30(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    (void)call_full(rt, ctx, kLoadVector, {self, 0u});
    const u32 tail = word(rt, 0x10u);
    put(rt, self + 0x10u, tail);
    ctx.gpr[2] = self;
    ctx.gpr[3] = tail;
}

}  // namespace
}  // namespace walls_e8
}  // namespace gt::game

GT_DECOMP(0x088FF228u, gt::game::walls_e8::func_088FF228, gt::ReturnKind::Word);
GT_DECOMP(0x08BEFE30u, gt::game::walls_e8::func_08BEFE30, gt::ReturnKind::Word);
