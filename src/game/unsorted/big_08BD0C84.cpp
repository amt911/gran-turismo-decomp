// New batch (big functions b9): one function the recompiler emitted and no src/ file defines or registers.
// Written by hand from `tools/disasm` as structured C.
//
// 0x08BD0C84 (a0 = this): a virtual method of a state-machine object that walks a lookup chain through the
// reference-counted holders of the Adhoc bridge. The object's state word is at +4 and one pass of the method
// handles one state (the method also registers itself, 0x08BD0C84, as the continuation of the next one):
//
//   +0 vtable (slot 3 = "step": this->step(shared_ptr *current))   +8 owner (its +0xA8 word is a busy flag)
//   +0x38 the holder pair whose +0x10 is the key of the lookup (0x089624EC / 0x089624F4 answer the pair)
//   +0x7C found flag, shared_ptr {+0x80 object, +0x84 counted block}, {+0x88, +0x8C}, {+0x94, +0x98}, {+0x9C, +0xA0}
//   +0x90 a word; +0x18 the pending request (state 0x69).
//
// The original inlines the boost-style shared_ptr everywhere: the strong count at block+4 and the weak count at
// block+8 are ll/sc loops (plain read-modify-write on one core); the last strong release calls the block's
// vtable slot 2 (dispose), the last weak release slot 3 (destroy). It also inlines the copy-on-write
// std::string destructor (the empty rep at 0x08D75298; exchange_and_add 0x08B60804, destroy 0x08B93554).
// The labels in the comments are the original's basic blocks.
//
// States: 0 (first call: looks the two global names up in the holder), 0x69 (a request is pending: builds the
// shared object, queues it in the owner's vector, steps again), 0x9C and 0xE7 (waiting for a name to resolve),
// 0xBC and 0xCD (resolved: pass the result on, then finish). Every other state just steps.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08BD0C84 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kSelf = 0x08BD0C84u;
constexpr u32 kNameA = 0x08CE1294u;       // word = the chars of the global std::string used as key (states 0, 0x9C, 0xE7)
constexpr u32 kNameB = 0x08CE1290u;       // the second key (states 0 after the first lookup, 0xBC)
constexpr u32 kEmptyRep = 0x08D75298u;    // the shared empty std::string rep (chars - 0xC)
constexpr u32 kPairOf = 0x089624ECu;      // answers its argument: the holder pair {object +0, counted block +4}
constexpr u32 kPairOf2 = 0x089624F4u;
constexpr u32 kStringCopy = 0x08B93CD8u;  // std::string(out, chars, allocator)
constexpr u32 kStringDestroy = 0x08B93554u;
constexpr u32 kExchangeAndAdd = 0x08B60804u;
constexpr u32 kLookup = 0x08BC17C8u;      // (out {found byte, object, counted block}, holder, name)
constexpr u32 kCountedAssign = 0x08BAEF98u;  // (counted block slot *, counted block slot *): *a0 = *a1 with counts

struct Frame {
    Runtime &rt;
    AllegrexContext &ctx;
    GuestFrame &frame;
    u32 self;

    u32 sp(u32 offset) const { return frame.at(offset); }
    u32 rd(u32 address) const { return word(rt, address); }
    void wr(u32 address, u32 value) const { put(rt, address, value); }

    u32 call(u32 target, std::initializer_list<u32> arguments) const {
        ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
        return ctx.gpr[2];
    }
    void call_slot(u32 object, u32 slot, std::initializer_list<u32> arguments) const {
        call_indirect(rt, ctx, rd(rd(object) + slot), arguments);
    }

    // `if (block) ++strong` (ll/sc on block+4).
    void add_ref(u32 block) const {
        if (block != 0u) wr(block + 4u, rd(block + 4u) + 1u);
    }
    // The inlined release: --strong; the last one disposes (slot 2) and --weak; the last weak destroys (slot 3).
    void release(u32 block) const {
        if (block == 0u) return;
        u32 before = rd(block + 4u);
        wr(block + 4u, before - 1u);
        if (before != 1u) return;
        call_slot(block, 8u, {block});
        before = rd(block + 8u);
        wr(block + 8u, before - 1u);
        if (before != 1u) return;
        call_slot(block, 0xCu, {block});
    }
    // The inlined std::string destructor of the string whose chars pointer is in the frame slot.
    void string_free(u32 slot, u32 allocator_slot) const {
        const u32 chars = rd(sp(slot));
        const u32 allocator = sp(allocator_slot);
        if (chars - 0xCu == kEmptyRep) return;
        if (static_cast<s32>(call(kExchangeAndAdd, {chars - 4u, 0xFFFFFFFFu})) > 0) return;
        call(kStringDestroy, {chars - 0xCu, allocator});
    }
    u32 key_pair() const { return call(kPairOf, {rd(self + 0x38u) + 0x10u}); }
    void step(u32 argument) const { call_slot(self, 0xCu, {self, argument}); }

    // Looks `name` up in the holder pair: the original's string temp at `slot`, the result at frame `result`, then
    // keeps {found, object, block} in +0x7C, +0x80, +0x84 (and releases the result's block).
    void lookup_name(u32 name_address, u32 slot, u32 allocator, u32 result) const {
        const u32 pair = key_pair();
        call(kStringCopy, {sp(slot), rd(name_address), sp(allocator)});
        call(kLookup, {sp(result), pair, sp(slot)});
        adopt(result);
    }
    void adopt(u32 result) const {
        rt.memory().store8(self + 0x7Cu, rt.memory().load8(sp(result)));
        const u32 object = rd(sp(result) + 4u);
        u32 block = rd(sp(result) + 8u);
        const u32 old_block = rd(self + 0x84u);
        wr(self + 0x80u, object);
        if (block != old_block) {
            add_ref(block);
            release(rd(self + 0x84u));
            wr(self + 0x84u, block);
            block = rd(sp(result) + 8u);
        }
        release(block);
    }
    bool found() const { return rt.memory().load8(self + 0x7Cu) != 0u; }

    // 08BD1988: {+0x88, +0x8C} = {object, +0x84's block}.
    void assign_88(u32 object) const {
        const u32 block = rd(self + 0x84u);
        add_ref(block);
        const u32 old_block = rd(self + 0x8Cu);
        wr(self + 0x88u, object);
        if (block != old_block) {
            add_ref(block);
            release(rd(self + 0x8Cu));
            wr(self + 0x8Cu, block);
        }
        release(block);
    }

    // 08BD2290: publishes the two pointers into the holder's record.
    void finish() const {
        const u32 owner_object = rd(self + 0x88u);
        const u32 pending = rd(self + 0x94u);
        const u32 target = rd(owner_object + 0x48u);
        const u32 record = rd(self + 0x38u);
        if (pending != 0u) {
            wr(record + 4u, pending);
            wr(record, 0u);
        } else {
            const u32 default_value = rd(target + 0x74u);
            wr(record + 4u, 0u);
            wr(record, default_value);
        }
        wr(record + 8u, rd(self + 0x94u));
        call(kCountedAssign, {record + 0xCu, self + 0x98u});
        wr(record + 0x20u, rd(self + 0x88u));
        call(kCountedAssign, {record + 0x24u, self + 0x8Cu});
    }

    // 08BD21D4: {+0x94, +0x98} = {object, +0x84's block}.
    void adopt_94(u32 object) const {
        const u32 block = rd(self + 0x84u);
        wr(sp(0x34u), object);
        wr(sp(0x38u), block);
        add_ref(block);
        wr(self + 0x94u, rd(sp(0x34u)));
        call(kCountedAssign, {self + 0x98u, sp(0x38u)});
        release(rd(sp(0x38u)));
        finish();
    }

    // 08BD1F8C: the second lookup (name B) found nothing: adopt the object it still produced, or wait on name A
    // (state 0xE7).
    void second_miss() const {
        const u32 object = rd(self + 0x80u);
        if (object != 0u) {
            adopt_94(object);
            return;
        }
        step(sp(0x7Cu));
        wr(self + 4u, 0xE7u);
        const u32 pair = key_pair();
        call(kStringCopy, {sp(0x18u), rd(kNameA), sp(9u)});
        wr(sp(0x3Cu), kSelf);
        wr(sp(0x40u), 0u);
        call(0x08BD0978u, {pair, sp(0x18u), sp(0x3Cu), self});
        string_free(0x18u, 1u);
    }
};

// ---- The states ----

void state_0_found(const Frame &f) {
    // 08BD0EB8: the request is known: remember its record and build the shared object (state 0x69).
    const u32 self = f.self;
    const u32 pair = f.call(kPairOf, {f.rd(self + 0x38u) + 0x10u});
    f.call(0x08BC7744u, {f.sp(0x74u), pair, kNameA});
    f.wr(self + 0x9Cu, f.rd(f.sp(0x74u)));
    f.call(kCountedAssign, {self + 0xA0u, f.sp(0x78u)});
    f.release(f.rd(f.sp(0x78u)));
    const u32 pair2 = f.key_pair();
    f.call(kStringCopy, {f.sp(0x2Cu), f.rd(kNameA), f.sp(0xFu)});
    f.call(0x08BC7948u, {f.sp(0x6Cu), pair2, f.sp(0x2Cu), f.sp(0xEu), 0x10u});
    f.wr(self + 0x88u, f.rd(f.sp(0x6Cu)));
    f.call(kCountedAssign, {self + 0x8Cu, f.sp(0x70u)});
    f.release(f.rd(f.sp(0x70u)));
    f.string_free(0x2Cu, 6u);
    f.call(0x08AC032Cu, {self, self + 0x3Cu, f.rd(self + 0x88u), 0x110u});
    f.wr(self + 4u, 0x69u);
    f.call(0x08AC0388u, {self, f.sp(0x7Cu)});
}

// 08BD1ABC: the lookup of name B (reached when the object's table has no default yet).
void lookup_b(const Frame &f) {
    const u32 self = f.self;
    f.lookup_name(kNameB, 0x20u, 0xBu, 0x98u);
    f.string_free(0x20u, 3u);
    if (!f.found()) {
        f.second_miss();
        return;
    }
    const u32 pair = f.call(kPairOf, {f.rd(self + 0x38u) + 0x10u});
    f.call(0x08BC7744u, {f.sp(0x54u), pair, kNameB});
    f.wr(self + 0x9Cu, f.rd(f.sp(0x54u)));
    f.call(kCountedAssign, {self + 0xA0u, f.sp(0x58u)});
    f.release(f.rd(f.sp(0x58u)));
    f.call(0x08AC04B4u, {self, 0u, self + 0x5Cu, 1u, 0u});
    f.wr(self + 4u, 0xBCu);
    f.step(f.sp(0x7Cu));
    const u32 owner = f.rd(self + 8u);
    f.call_slot(owner, 8u, {owner});
}

// 08BD1AAC: after {+0x88, +0x8C} changed: when the object's table has a default, publish; else look name B up.
void after_assign(const Frame &f) {
    const u32 object = f.rd(f.self + 0x88u);
    if (f.rd(f.rd(object + 0x48u) + 0x74u) != 0u) {
        f.finish();
        return;
    }
    lookup_b(f);
}

// State 0 (08BD0D2C).
void state_0(const Frame &f) {
    const u32 self = f.self;
    f.lookup_name(kNameA, 0x30u, 0x10u, 0xB0u);
    f.string_free(0x30u, 7u);
    if (f.found()) {
        state_0_found(f);
        return;
    }
    // 08BD1744
    const u32 object = f.rd(self + 0x80u);
    if (object != 0u) {
        f.assign_88(object);
        after_assign(f);
        return;
    }
    f.step(f.sp(0x7Cu));
    f.wr(self + 4u, 0x9Cu);
    const u32 pair = f.key_pair();
    f.call(kStringCopy, {f.sp(0x28u), f.rd(kNameA), f.sp(0xDu)});
    f.wr(f.sp(0x5Cu), kSelf);
    f.wr(f.sp(0x60u), 0u);
    f.call(0x08BD0978u, {pair, f.sp(0x28u), f.sp(0x5Cu), self});
    f.string_free(0x28u, 5u);
}

// State 0x9C (08BD17E8) and 0xE7 (08BD2034): the name resolved (or not) since the request was queued.
void state_9c(const Frame &f) {
    f.lookup_name(kNameA, 0x24u, 0xCu, 0xA4u);
    f.string_free(0x24u, 4u);
    if (f.found()) return;
    const u32 object = f.rd(f.self + 0x80u);
    if (object == 0u) return;
    f.assign_88(object);
    after_assign(f);
}

void state_e7(const Frame &f) {
    f.lookup_name(kNameB, 0x14u, 8u, 0x8Cu);
    f.string_free(0x14u, 0u);
    if (f.found()) return;
    const u32 object = f.rd(f.self + 0x80u);
    if (object == 0u) return;
    f.adopt_94(object);
}

// State 0xBC (08BD1D34).
void state_bc(const Frame &f) {
    const u32 self = f.self;
    const u32 owner = f.rd(self + 8u);
    if (f.rd(owner + 0xA8u) != 0u) return;
    f.wr(self + 0x90u, f.rd(owner + 0xA8u + 0x10u));
    const u32 pair = f.key_pair();
    f.call(kStringCopy, {f.sp(0x1Cu), f.rd(kNameB), f.sp(0xAu)});
    f.call(0x08BC728Cu, {f.sp(0x44u), pair, f.sp(0x1Cu), f.rd(self + 0x90u), 0x80u});
    const u32 block = f.rd(f.sp(0x48u));
    const u32 object = f.rd(f.sp(0x44u));
    f.wr(f.sp(0x50u), block);
    f.wr(f.sp(0x4Cu), object);
    f.add_ref(block);
    f.wr(self + 0x94u, f.rd(f.sp(0x4Cu)));
    f.call(kCountedAssign, {self + 0x98u, f.sp(0x50u)});
    f.release(f.rd(f.sp(0x50u)));
    f.release(f.rd(f.sp(0x48u)));
    f.string_free(0x1Cu, 2u);
    f.wr(self + 4u, 0xCDu);
    f.call(0x08AC0448u, {self, f.rd(self + 0x94u), f.rd(self + 0x90u), f.sp(0x7Cu)});
}

// State 0xCD (08BD1EF8).
void state_cd(const Frame &f) {
    const u32 self = f.self;
    const u32 owner = f.rd(self + 8u);
    if (f.rd(owner + 0xA8u) != 0u) return;
    f.call(0x0890153Cu, {f.rd(self + 0x94u)});
    const u32 block = f.rd(self + 0xA0u);
    f.wr(self + 0x9Cu, 0u);
    f.wr(self + 0xA0u, 0u);
    f.release(block);
    f.finish();
}

// State 0x69, a request with one argument (08BD1080).
void state_69_single(const Frame &f, u32 request) {
    const u32 self = f.self;
    const u32 pair = f.call(0x089624F4u, {f.rd(self + 0x38u) + 0x10u});
    const u32 object = f.rd(pair);
    const u32 spec = f.rd(request + 0x14u);
    const u32 size = f.rd(spec + 4u);
    const u32 kind = f.rd(spec + 0xCu);
    if (object == 0u) {
        f.wr(f.sp(0x84u), 0u);
        f.wr(f.sp(0x88u), 0u);
    } else {
        const u32 made = f.call(0x089625E0u, {object, kind, size});
        const u32 block = f.rd(pair + 4u);
        const u32 holder = f.rd(pair);
        f.add_ref(block);
        f.wr(f.sp(0x84u), made);
        f.add_ref(block);
        f.add_ref(block);
        const u32 counted = f.call(0x08B62344u, {0x18u});
        f.wr(counted + 4u, 1u);
        f.wr(counted, 0x08CC2FA8u);
        f.wr(counted + 8u, 1u);
        f.wr(counted + 0xCu, made);
        f.wr(counted + 0x10u, holder);
        f.wr(counted + 0x14u, block);
        f.add_ref(block);
        f.wr(f.sp(0x88u), counted);
        f.release(block);
        if (f.rd(f.sp(0x88u)) == 0u) f.call(0x0896264Cu, {holder, made});
        f.release(block);
        f.call(0x08B8E380u, {f.sp(0x88u), made, made});
        f.release(block);
    }
    // 08BD12B8
    f.wr(f.rd(request + 0x14u) + 8u, f.rd(f.sp(0x84u)));
    const u32 owner_object = f.rd(self + 0x88u);
    const u32 vector = owner_object + 0x118u;
    const u32 end = f.rd(vector + 4u);
    if (end == f.rd(vector + 8u)) {
        f.call(0x08BC09ECu, {vector, f.rd(owner_object + 0x11Cu), f.sp(0x84u)});
    } else {
        u32 cursor = end;
        if (cursor != 0u) {
            const u32 value = f.rd(f.sp(0x84u));
            const u32 value_block = f.rd(f.sp(0x88u));
            f.wr(cursor, value);
            f.wr(cursor + 4u, value_block);
            f.add_ref(value_block);
            cursor = f.rd(vector + 4u);
        }
        f.wr(vector + 4u, cursor + 8u);
    }
    f.call(0x08AC0584u, {self, f.rd(f.rd(request + 0x14u) + 8u), 1u});
    f.release(f.rd(f.sp(0x88u)));
    f.step(f.sp(0x7Cu));
}

// State 0x69, any other request (08BD13A8).
void state_69_other(const Frame &f, u32 request) {
    const u32 self = f.self;
    const u32 owner_object = f.rd(self + 0x88u);
    const u32 sink = owner_object + 0x110u;
    const u32 pair = f.call(kPairOf, {f.rd(self + 0x38u) + 0x10u});
    u32 holder = f.rd(pair);
    const u32 arg = f.rd(f.rd(request + 0x14u) + 0xCu);
    u32 result;
    if (holder != 0u) {
        const u32 lock = holder + 0x6Cu;
        f.call(0x08B34888u, {lock});
        // 08BD13E0: the object is 0x08B2CB18's answer. `addu $s1, $v0` at 08BD13F0 sits in the delay slot of the
        // call to 0x08B34B24 (the unlock), so it runs before that call, whose own return value is dropped.
        const u32 made = f.call(0x08B2CB18u, {holder + 8u, arg, 0x80u});
        f.call(0x08B34B24u, {lock});
        const u32 block = f.rd(pair + 4u);
        holder = f.rd(pair);
        f.add_ref(block);
        f.wr(f.sp(0x64u), made);
        f.add_ref(block);
        f.add_ref(block);
        const u32 counted = f.call(0x08B62344u, {0x18u});
        f.wr(counted + 4u, 1u);
        f.wr(counted, 0x08CC2F90u);
        f.wr(counted + 8u, 1u);
        f.wr(counted + 0xCu, made);
        f.wr(counted + 0x10u, holder);
        f.wr(counted + 0x14u, block);
        f.add_ref(block);
        f.wr(f.sp(0x68u), counted);
        f.release(block);
        if (f.rd(f.sp(0x68u)) == 0u) f.call(0x08BBD3B4u, {holder, made});
        f.release(block);
        f.call(0x08B8E380u, {f.sp(0x68u), made, made});
        f.release(block);
        result = f.rd(f.sp(0x64u));
    } else {
        f.wr(f.sp(0x64u), 0u);
        f.wr(f.sp(0x68u), 0u);
        result = f.rd(f.sp(0x64u));
    }
    f.wr(sink, result);
    f.call(kCountedAssign, {sink + 4u, f.sp(0x68u)});
    f.release(f.rd(f.sp(0x68u)));
    const u32 spec = f.rd(request + 0x14u);
    f.wr(spec + 8u, f.rd(f.rd(self + 0x88u) + 0x110u));
    f.call(0x08AC0584u, {self, f.rd(f.rd(request + 0x14u) + 8u), 0u});
    f.step(f.sp(0x7Cu));
}

// State 0x69 (08BD1068): a request is pending.
void state_69(const Frame &f) {
    const u32 self = f.self;
    const u32 request = f.rd(self + 0x18u);
    if (request == 0u) {
        // 08BD16C4
        const u32 owner = f.rd(self + 8u);
        if (f.rd(owner + 0xA8u) != 0u) return;
        f.call(0x08905D18u, {f.rd(self + 0x88u)});
        f.call(0x089061D0u, {f.rd(self + 0x88u)});
        const u32 block = f.rd(self + 0xA0u);
        f.wr(self + 0x9Cu, 0u);
        f.wr(self + 0xA0u, 0u);
        f.release(block);
        after_assign(f);
        return;
    }
    const u32 spec = f.rd(request + 0x14u);
    if (f.rt.memory().load16(spec + 2u) == 1u) state_69_single(f, request);
    else state_69_other(f, request);
}

// The callee-saved registers the prologue stores at sp+0xC0.. and the epilogue reloads, and ra at sp+0xE0.
struct FrameSaves {
    FrameSaves(Runtime &runtime, AllegrexContext &context, GuestFrame &stack_frame)
        : rt(runtime), ctx(context), frame(stack_frame) {
        for (u32 i = 0u; i < 8u; ++i) put(rt, frame.at(0xC0u + 4u * i), ctx.gpr[16u + i]);
        put(rt, frame.at(0xE0u), ctx.gpr[31]);
    }
    ~FrameSaves() {
        for (u32 i = 0u; i < 8u; ++i) ctx.gpr[16u + i] = word(rt, frame.at(0xC0u + 4u * i));
        ctx.gpr[31] = word(rt, frame.at(0xE0u));
    }
    Runtime &rt;
    AllegrexContext &ctx;
    GuestFrame &frame;
};

void func_08BD0C84(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0xF0u);
    FrameSaves saves(rt, ctx, frame);
    const Frame f{rt, ctx, frame, ctx.gpr[4]};
    const u32 self = f.self;

    f.call(0x08BD0310u, {frame.at(0x7Cu), self});  // the shared pointer to the current event, at sp+0x7C
    f.step(0u);
    switch (f.rd(self + 4u)) {
    case 0x00u: state_0(f); break;
    case 0x69u: state_69(f); break;
    case 0x9Cu: state_9c(f); break;
    case 0xBCu: state_bc(f); break;
    case 0xCDu: state_cd(f); break;
    case 0xE7u: state_e7(f); break;
    default: break;
    }
    f.release(f.rd(frame.at(0x80u)));  // 08BD22E8: the event pointer's block
}

} // namespace
} // namespace big_08BD0C84
} // namespace gt::game

GT_DECOMP(0x08BD0C84u, gt::game::big_08BD0C84::func_08BD0C84, gt::ReturnKind::Void);
