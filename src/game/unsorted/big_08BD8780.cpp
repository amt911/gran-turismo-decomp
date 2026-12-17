// Main-session batch 333: a state-machine method written from `tools.disasm` (structured C, not an emitter draft).
//
// 0x08BD8780 is a virtual method of the 0x16C-byte state object built by func_0890A188 (its slot at +0x30 is this
// function; the object's own vtable is 0x08CC5588). `this` at +0 holds a vtable and +4 holds a state word the method
// dispatches on: 0 processes one step, 0xF5 advances a prepared frame and 0x144 retries it; any other value returns.
// The body is dominated by the standard library's refcounted strings (COW rep 12 bytes before the data, empty rep
// 0x08D75298) and shared objects (use count at +4, weak count at +8, virtual slots 8 and 0xC), plus the object's
// shared_ptr members at 0x20, 0x40, 0x44, 0x140, 0x148, 0x150, 0x15C, 0x164 and 0x168. The recurring blocks are
// modelled with the helpers below (single-threaded ll/sc == plain load/store; the harness never preempts inside one).
//
// Fixed against the asm after the fuzzer found it DIFFERENT (batch 333 draft): func_08BD7828 and 0x089624EC are real calls (not
// inlined), the shared_ptr releases re-read the frame slots the asm re-reads after a call, s4 / s0 are the values the asm keeps in
// registers across calls, +0xE8 reaches +0x74 in a delay slot, calls pass a0-a3 and leave v0 / v1 / a1 as the callee left them,
// and the method has no result (Void). Verified by hand-built synthetic cases (config/synth_corpus/08BD8780.txt): the early state
// returns, the 0x144 retry with an empty box and the 0xF5 exits before the first read; the state 0 body and the 0xF5 body past the
// first read need the game's object registry and pool allocator and are not reached.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08BD8780 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// A guest call the way the original makes it: the arguments are written to a0-a3 / t0-t3 first, and v0, v1 and a1 are
// left as the callee left them (a1 is caller-saved, but the next call of the original reads it when it sets no a1).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    return result.v0;
}

// `lw v1, 0(object); lw v0, slot(v1); jalr v0`: v1 / v0 hold the table and the slot target like the original.
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + slot);
    ctx.gpr[3] = table;
    ctx.gpr[2] = target;
    return call(rt, ctx, target, arguments);
}

// One reference-count step of a shared object (`ll/sc` increment of the use count at `address`, single-threaded here).
// Leaves v1 = the address and v0 = the new count, as the emitted loop leaves them.
u32 count_up(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    const u32 next = old + 1u;
    ctx.gpr[3] = address;
    ctx.gpr[2] = next;
    put(rt, address, next);
    return next;
}

// The `ll/sc` decrement: leaves a0 = the old value, v1 = the address, v0 = 1 (the successful `sc`); true when the old
// value was 1, i.e. the count reached zero.
bool count_down(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    put(rt, address, old - 1u);
    return old == 1u;
}

// A shared object's release: the use count goes down; at zero the virtual slot 8 runs, then the weak count goes down
// and at zero slot 0xC runs (a0 = the object for both). A null control block does nothing.
void release_shared(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) return;
    if (count_down(rt, ctx, object + 4u)) {
        (void)call_virtual(rt, ctx, object, 8u, {object});
        if (count_down(rt, ctx, object + 8u)) (void)call_virtual(rt, ctx, object, 0xCu, {object});
    }
}

// The inlined shared_ptr copy assignment: the object word is stored unconditionally, the control word only when it
// changes. `pre_ref` reproduces the assignment whose first use-count increment sits before the self-assignment test
// (the object's +0x140 / +0x148 members); the other one increments after it.
void assign_shared(Runtime &rt, AllegrexContext &ctx, u32 object_address, u32 control_address, u32 new_object,
                   u32 new_control, bool pre_ref) {
    const u32 old_control = word(rt, control_address);
    if (pre_ref) {  // `lw a0, 0x15C(s2); addiu a1, s2, 0x140`: the inlined operator= takes (object, this) in a0 / a1
        ctx.gpr[4] = new_object;
        ctx.gpr[5] = object_address;
    }
    put(rt, object_address, new_object);
    if (pre_ref && new_control != 0u) (void)count_up(rt, ctx, new_control + 4u);
    if (new_control == old_control) return;
    if (new_control != 0u) (void)count_up(rt, ctx, new_control + 4u);
    if (old_control != 0u) release_shared(rt, ctx, old_control);
    put(rt, control_address, new_control);
}

// The release of a COW string cell: nothing when data - 0xC is the shared empty rep `empty`, otherwise the reference
// count at data - 4 goes down and, when it is no longer positive, the rep is destroyed by `dispose`(data - 0xC, flag).
void release_string(Runtime &rt, AllegrexContext &ctx, u32 data, u32 flag, u32 empty, u32 dispose) {
    if (data - 0xCu == empty) return;
    const u32 references = call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
    if (static_cast<std::int32_t>(references) <= 0) (void)call(rt, ctx, dispose, {data - 0xCu, flag});
}

// The shared_ptr the object at +0x40 reports: *(this->0x40) = this->0x140 with the standard assignment copy step.
void store_output_shared(Runtime &rt, AllegrexContext &ctx, u32 self) {
    const u32 holder = word(rt, self + 0x40u);
    assign_shared(rt, ctx, holder, holder + 4u, word(rt, self + 0x140u), word(rt, self + 0x144u), false);
}

// 0x08BD8780 (a0 = the state object): one dispatch step of a 0x16C-byte state machine. It copies the object's
// {+0x20, +0x24} shared_ptr into a local, calls the object's virtual slot 3 with the local, then dispatches on the
// state word at +4: 0 runs the next step (a flag at +0x158 and a string/shared pair decide whether it schedules a
// callback or reports a shared object), 0xF5 advances a prepared frame through the graphics library, 0x144 retries a
// callback, anything else returns. Every exit releases the local copy's control block.
void func_08BD8780(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0xA0u);
    const auto sp = [&](u32 offset) { return frame.at(offset); };
    const u32 self = ctx.gpr[4];
    const u32 s5 = self + 0x44u;

    // func_08BD7828(dst, src): dst = a shared_ptr copy of the object's {+0x20, +0x24}.
    (void)call(rt, ctx, 0x08BD7828u, {sp(0x44), self});
    (void)call_virtual(rt, ctx, self, 0xCu, {self, 0u});

    const auto step = [&]() {
        const u32 state = word(rt, self + 4u);

        if (state == 0x144u) {
            const u32 s1 = call(rt, ctx, 0x089624ECu, {s5});
            (void)call(rt, ctx, 0x08B93CD8u, {sp(0x0C), word(rt, self + 0x58u), sp(0x4)});
            (void)call(rt, ctx, 0x08BC17C8u, {sp(0x4C), s1, sp(0x0C)});
            const u32 byte = rt.memory().load8(sp(0x4C));
            const u32 object = word(rt, sp(0x50));
            const u32 control = word(rt, sp(0x54));
            rt.memory().store8(self + 0x158u, static_cast<std::uint8_t>(byte));
            assign_shared(rt, ctx, self + 0x15Cu, self + 0x160u, object, control, false);
            release_shared(rt, ctx, word(rt, sp(0x54)));
            release_string(rt, ctx, word(rt, sp(0x0C)), sp(0u), 0x08D75298u, 0x08B93554u);
            ctx.gpr[2] = rt.memory().load8(self + 0x158u);
            if (ctx.gpr[2] != 0u) return;
            if (word(rt, self + 0x15Cu) == 0u) return;
            const u32 kept = word(rt, self + 0x160u);   // s0: the register the release reads after the calls
            assign_shared(rt, ctx, self + 0x140u, self + 0x144u, word(rt, self + 0x15Cu), kept, true);
            release_shared(rt, ctx, kept);
            store_output_shared(rt, ctx, self);
            return;
        }

        if (state == 0xF5u) {
            const u32 owner = word(rt, self + 0x8u);
            if (word(rt, owner + 0xA8u) != 0u) {
                ctx.gpr[2] = owner + 0xA8u;
                return;
            }
            put(rt, self + 0x70u, word(rt, owner + 0xA8u + 0x10u));
            const u32 source = self + 0x7Cu;
            if (call(rt, ctx, 0x08AC03E0u, {self, source, 0xC4u, 0u}) == 0u) return;
            // `lw v0, 0xE8(s2)` goes to +0x74 in a delay slot whatever it is; only a zero one is replaced by +0x70.
            const u32 reserve = word(rt, self + 0xE8u);
            put(rt, self + 0x74u, reserve);
            const u32 base = word(rt, self + 0x70u);
            if (reserve == 0u) put(rt, self + 0x74u, base);
            put(rt, self + 0x78u, base - word(rt, self + 0x74u));

            const u32 box = call(rt, ctx, 0x089624ECu, {self + 0x44u});   // s3 = the answer; its word 0 is the object, word 4 the control
            const u32 object0 = word(rt, box);
            const u32 length = word(rt, self + 0x74u);   // s4, loaded in the delay slot before the calls
            u32 control;
            if (object0 == 0u) {
                put(rt, sp(0x2C), 0u);
                put(rt, sp(0x30), 0u);
                control = 0u;
            } else {
                (void)call(rt, ctx, 0x08B34888u, {object0 + 0x6Cu});
                const u32 found = call(rt, ctx, 0x08B2CB18u, {object0 + 8u, length, 0x80u});
                (void)call(rt, ctx, 0x08B34B24u, {object0 + 0x6Cu});
                control = word(rt, box + 4u);
                if (control != 0u) (void)count_up(rt, ctx, control + 4u);
                put(rt, sp(0x2C), found);
                if (control != 0u) {
                    (void)count_up(rt, ctx, control + 4u);
                    (void)count_up(rt, ctx, control + 4u);
                }
                const u32 holder = call(rt, ctx, 0x08B62344u, {0x18u});
                put(rt, holder + 0x00u, 0x08CC2F90u);
                put(rt, holder + 0x04u, 1u);
                put(rt, holder + 0x08u, 1u);
                put(rt, holder + 0x0Cu, found);
                put(rt, holder + 0x10u, object0);
                put(rt, holder + 0x14u, control);
                if (control != 0u) (void)count_up(rt, ctx, control + 4u);
                put(rt, sp(0x30), holder);
                if (control != 0u) release_shared(rt, ctx, control);
                if (holder == 0u) (void)call(rt, ctx, 0x08BBD3B4u, {object0, found});
                if (control != 0u) release_shared(rt, ctx, control);
                (void)call(rt, ctx, 0x08B8E380u, {sp(0x30), found, found});
                if (control != 0u) release_shared(rt, ctx, control);
                control = word(rt, sp(0x30));
            }
            assign_shared(rt, ctx, self + 0x148u, self + 0x148u + 4u, word(rt, sp(0x2C)), control, true);
            release_shared(rt, ctx, control);
            release_shared(rt, ctx, word(rt, sp(0x30)));

            if (word(rt, self + 0x78u) != 0u) {
                const u32 offset = call(rt, ctx, 0x089624F4u, {s5});   // a0 = self + 0x44 (s5), not the answer of 0x089624EC
                (void)call(rt, ctx, 0x08BD75B4u, {sp(0x24), offset, word(rt, self + 0x78u), 0x80u});
                const u32 object = word(rt, sp(0x24));
                const u32 control2 = word(rt, sp(0x28));
                assign_shared(rt, ctx, self + 0x150u, self + 0x154u, object, control2, false);
                release_shared(rt, ctx, word(rt, sp(0x28)));
            }

            // The prepared frame (0xC4 bytes from +0x7C) is copied onto the shared object at +0x148.
            u32 from = self + 0x7Cu;
            u32 to = word(rt, self + 0x148u);
            const u32 end = self + 0x13Cu;
            for (; from != end; from += 0x10u, to += 0x10u) {
                put(rt, to + 0x0u, word(rt, from + 0x0u));
                put(rt, to + 0x4u, word(rt, from + 0x4u));
                put(rt, to + 0x8u, word(rt, from + 0x8u));
                put(rt, to + 0xCu, word(rt, from + 0xCu));
            }
            put(rt, to, word(rt, from));

            if (call(rt, ctx, 0x08AC03E0u, {self, word(rt, self + 0x148u) + 0xC4u, word(rt, self + 0x74u) - 0xC4u, 0u}) == 0u)
                return;
            if (word(rt, self + 0x78u) != 0u) {
                if (call(rt, ctx, 0x08AC03E0u, {self, word(rt, self + 0x150u), word(rt, self + 0x78u), 1u}) == 0u) return;
            }
            (void)call(rt, ctx, 0x08AC0618u, {self});
            if (word(rt, self + 0x6Cu) != 0u) {
                if (call(rt, ctx, 0x0890AE00u,
                         {word(rt, self + 0x6Cu), word(rt, self + 0x148u), word(rt, self + 0x74u),
                          word(rt, self + 0x150u), word(rt, self + 0x78u)}) == 0u)
                    return;
            }
            (void)call(rt, ctx, 0x08909FC8u, {word(rt, self + 0x140u), self + 0x148u, self + 0x150u});
            const u32 stale = word(rt, self + 0x168u);
            put(rt, self + 0x164u, 0u);
            put(rt, self + 0x168u, 0u);
            release_shared(rt, ctx, stale);
            store_output_shared(rt, ctx, self);
            return;
        }

        if (state != 0u) {
            ctx.gpr[2] = 0x144u;
            return;
        }

        // state 0: build a {flag, shared_ptr} from the object's +0x58 string, keep it at +0x158/+0x15C.
        const u32 s1 = call(rt, ctx, 0x089624ECu, {s5});
        (void)call(rt, ctx, 0x08B93CD8u, {sp(0x18), word(rt, self + 0x58u), sp(0x8)});
        (void)call(rt, ctx, 0x08BC17C8u, {sp(0x58), s1, sp(0x18)});
        const u32 byte = rt.memory().load8(sp(0x58));
        const u32 object = word(rt, sp(0x5C));
        const u32 control = word(rt, sp(0x60));
        rt.memory().store8(self + 0x158u, static_cast<std::uint8_t>(byte));
        assign_shared(rt, ctx, self + 0x15Cu, self + 0x160u, object, control, false);
        release_shared(rt, ctx, word(rt, sp(0x60)));
        release_string(rt, ctx, word(rt, sp(0x18)), sp(0x3u), 0x08D75298u, 0x08B93554u);
        ctx.gpr[2] = rt.memory().load8(self + 0x158u);

        if (ctx.gpr[2] == 0u) {
            // Nothing to report: the object's +0x15C shared object decides between scheduling a callback (state 0x144)
            // and reporting the already-built shared object.
            if (word(rt, self + 0x15Cu) != 0u) {
                const u32 kept = word(rt, self + 0x160u);   // s0: the register the release reads after the calls
                assign_shared(rt, ctx, self + 0x140u, self + 0x144u, word(rt, self + 0x15Cu), kept, true);
                release_shared(rt, ctx, kept);
                store_output_shared(rt, ctx, self);
                return;
            }
            (void)call_virtual(rt, ctx, self, 0xCu, {self, sp(0x44)});
            const u32 string_address = sp(0x10);
            put(rt, self + 4u, 0x144u);
            const u32 owner = call(rt, ctx, 0x089624ECu, {s5});   // s0 took this answer in the next jal's delay slot
            (void)call(rt, ctx, 0x08B93CD8u, {string_address, word(rt, self + 0x58u), sp(0x5)});
            put(rt, sp(0x1C), 0x08BD8780u);
            put(rt, sp(0x20), 0u);
            (void)call(rt, ctx, 0x08BD5F20u, {owner, string_address, sp(0x1C), self});
            release_string(rt, ctx, word(rt, sp(0x10)), sp(0x1u), 0x08D75298u, 0x08B93554u);
            return;
        }

        // A value was produced: build the frame at +0x140 and advance the state to 0xF5.
        const u32 value = call(rt, ctx, 0x089624ECu, {s5});
        (void)call(rt, ctx, 0x08BC7744u, {sp(0x3C), value, self + 0x58u});
        put(rt, self + 0x164u, word(rt, sp(0x3C)));
        (void)call(rt, ctx, 0x08BAEF98u, {self + 0x168u, sp(0x40)});
        release_shared(rt, ctx, word(rt, sp(0x40)));

        const u32 source = call(rt, ctx, 0x089624ECu, {s5});
        (void)call(rt, ctx, 0x08B93CD8u, {sp(0x14), word(rt, self + 0x58u), sp(0x7)});
        (void)call(rt, ctx, 0x08BD837Cu, {sp(0x34), source, sp(0x14), sp(0x6), 0x10u});
        const u32 frame_object = word(rt, sp(0x34));
        const u32 frame_control = word(rt, sp(0x38));
        assign_shared(rt, ctx, self + 0x140u, self + 0x144u, frame_object, frame_control, false);
        release_shared(rt, ctx, word(rt, sp(0x38)));
        release_string(rt, ctx, word(rt, sp(0x14)), sp(0x2u), 0x08D75298u, 0x08B93554u);
        put(rt, self + 4u, 0xF5u);
        (void)call(rt, ctx, 0x08AC0764u,
                   {self, 0u, word(rt, self + 0x54u), 1u, word(rt, self + 0x68u), sp(0x44)});
    };
    step();

    release_shared(rt, ctx, word(rt, sp(0x48)));
}
} // namespace
} // namespace big_08BD8780
} // namespace gt::game


#define BIG_08BD8780(address, name, kind) GT_DECOMP(address, gt::game::big_08BD8780::name, gt::ReturnKind::kind)
// A virtual method with no result: every exit leaves a scratch v0 (the last ll/sc success flag or callee answer), never a value.
BIG_08BD8780(0x08BD8780u, func_08BD8780, Void);
