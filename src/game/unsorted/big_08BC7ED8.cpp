// Main-session batch 363 — 0x08BC7ED8, the six-state driver the "coursedata" / "runway" events go through.
//
// The word at +4 selects the step: 0 initialises the two lookups, 0x69 starts from the record at +0x18 (whose
// +0x14 word is a table — u16 kind at +2, word at +4, output word at +8, key at +0xC), 0x9C and 0xE7 read the
// event's value into +0x7C/+0x80/+0x84, 0xBC arms the run (pair at +0x94/+0x98) and 0xCD tears it down (pair at
// +0x9C/+0xA0). The lookups are keyed by the two names in 0x08CE128C ("coursedata") and 0x08CE1288 ("runway")
// and return {byte at +0, word at +4, counted pointer at +8}; the object at +0x38 then receives the run
// through its +0x18/+0x1C/+0x20/+0x24/+0x28/+0x2C/+0x34/+0x528 fields. Every path leaves through
// LAB_003c5738, which releases the counted copy the entry made of this+0x20/+0x24 into the frame (0x08BC0DA8).
//
// Structured C written from tools.disasm (Ghidra's pseudo-C as a reading aid only). The counted-pointer
// sequences are the engine's intrusive ones (strong count +4, weak count +8, dispose = vtable slot 2, delete =
// slot 3 — see src/core/refcount.cpp), inlined by the compiler at every site here; release()/assign() model
// them and leave v0 as the assembly leaves it. A "libstdc++ string body" is the representation at data - 0xC
// with its share count at data - 4; 0x08D75298 is the shared empty one.
#include "decomp_registry.hpp"
#include "guest_call.hpp"
#include "gt/game/hot_common.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08BC7ED8 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kCoursedata = 0x08CE128Cu;  // holds the pointer to "coursedata" (PTR_s_coursedata_004dd28c)
constexpr u32 kRunway = 0x08CE1288u;      // holds the pointer to "runway" (PTR_s_runway_004dd288)
constexpr u32 kEmptyString = 0x08D75298u; // the shared empty std::string representation

// The values the switch at +4 dispatches on (no route reaches this function; the names are the read of each
// block, the numbers are the only proof).
enum State : u32 {
    kInitialise = 0x00u,  // 0x08BC7F80: the two lookups, then state 0x69
    kFromRecord = 0x69u,  // 0x08BC8314: start from the record at +0x18
    kCourseValue = 0x9Cu, // 0x08BC8A30: the "coursedata" value
    kRunwayValue = 0xE7u, // 0x08BC92C4: the "runway" value
    kArmRun = 0xBCu,      // 0x08BC8FA8: the run's pair at +0x94/+0x98
    kTearDown = 0xCDu,    // 0x08BC9188: drops the pair at +0x9C/+0xA0
};

// The register state a guest call leaves, plus the frame the function's locals live in.
struct Run {
    Runtime &rt;
    AllegrexContext &ctx;
    const GuestFrame &frame;
    u32 self;
    u32 v0 = 0u;

    // The value the assembly still has in $a1 at the next call (a callee never reads it here, but it is what the register holds).
    void a1(u32 value) const { ctx.gpr[5] = value; }
    u32 load(u32 address) const { return word(rt, address); }
    void store(u32 address, u32 value) const { put(rt, address, value); }
    u32 load8(u32 address) const { return rt.memory().load8(address); }
    u32 load16(u32 address) const { return rt.memory().load16(address); }
    void store8(u32 address, u32 value) const { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

    u32 call(u32 target, std::initializer_list<u32> arguments) {
        v0 = call_guest(rt, ctx, target, arguments);
        ctx.gpr[2] = v0;
        return v0;
    }
    // A `lw v0, slot(vtable); jalr v0`: v0 already holds the callee's address when it starts.
    u32 call_virtual(u32 target, std::initializer_list<u32> arguments) {
        v0 = call_indirect(rt, ctx, target, arguments);
        return v0;
    }

    void retain(u32 object) const {
        if (object != 0u) store(object + 4u, load(object + 4u) + 1u);
    }

    // The engine's intrusive release: the last strong reference runs the object's dispose (vtable slot 2) and
    // then the last weak release deletes it (slot 3). Returns the value the assembly leaves in v0; `object` must
    // not be null (every site here is guarded by the `beqz` the assembly has in front of its own sequence).
    u32 release(u32 object) {
        const u32 before = load(object + 4u);
        store(object + 4u, before - 1u);
        if (before != 1u) return 1u;
        (void)call_virtual(load(load(object) + 8u), {object});
        const u32 weak = load(object + 8u);
        store(object + 8u, weak - 1u);
        if (weak != 1u) return 1u;
        return call_virtual(load(load(object) + 0xCu), {object});
    }

    // *field = value: retain the new one, release the old one, store. v0 ends as the sequence leaves it.
    void assign(u32 field, u32 value) {
        if (load(field) == value) return;
        if (value != 0u) {
            retain(value);
            v0 = 1u;  // the success flag the increment's ll/sc loop leaves
        }
        const u32 previous = load(field);  // read again after the increment (lw s0,0(s3), 0x08BC7FF0)
        if (previous != 0u) v0 = release(previous);
        store(field, value);
    }

    // 0x08BAEC80: the out-of-line release of a counted slot (the compiler's destructor body), called as the original does.
    void release_slot(u32 slot) { (void)call(0x08BAEC80u, {slot}); }

    // A libstdc++ string body: the shared empty one is never touched, otherwise 0x08B60804 drops the share and
    // 0x08B93554 collects the body once its count is not positive.
    void release_string(u32 data, u32 scratch) {
        if (data - 0xCu == kEmptyString) return;
        v0 = call(0x08B60804u, {data - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(v0) > 0) return;
        v0 = call(0x08B93554u, {data - 0xCu, scratch});
    }

    // The epilogue (LAB_003c5738): drop the counted copy the entry made of this+0x24.
    void finish() {
        const u32 temporary = load(frame.at(0x78u));
        if (temporary != 0u) v0 = release(temporary);
        ctx.gpr[2] = v0;
    }
};

// LAB_003c559c: hands the gathered run over to the object at +0x38 (its +0x18..+0x2C pair and +0x528).
u32 commit_run(Run &run) {
    const u32 self = run.self;
    const u32 runner = run.load(self + 0x88u);
    const u32 scene = run.load(self + 0x38u);
    const u32 value = run.load(self + 0x94u);
    if (value != 0u) {
        run.store(scene + 0x24u, value);
        run.store(scene + 0x20u, 0u);
    } else {
        run.store(scene + 0x24u, 0u);
        run.store(scene + 0x20u, run.load(run.load(runner + 0x48u) + 0x74u));
    }
    (void)run.call(0x0890673Cu, {scene + 0x34u, self + 0x88u});
    const u32 runner_now = run.load(self + 0x88u);
    (void)run.call(0x08910C7Cu, {scene + 0x528u, run.load(run.load(runner_now + 0x48u) + 0x4Cu), scene + 0x20u});
    run.store(scene + 0x18u, run.load(self + 0x88u));
    run.assign(scene + 0x1Cu, run.load(self + 0x8Cu));  // lw s2,4(s1), s1 = this+0x88
    run.v0 = run.load(self + 0x94u);
    run.store(scene + 0x28u, run.v0);
    run.assign(scene + 0x2Cu, run.load(self + 0x98u));
    return run.v0;
}

// The word at +0x80 and the holder at +0x84 moved into +0x88/+0x8C (one reference kept, a temporary one taken
// and dropped around the assignment, as the assembly does).
void move_pair_to_88(Run &run) {
    const u32 self = run.self;
    const u32 holder = run.load(self + 0x84u);
    run.retain(holder);
    run.a1(run.load(self + 0x80u));  // lw a1,0x80(s2): the word stays in $a1 through the calls below and into the "runway" read
    run.store(self + 0x88u, run.load(self + 0x80u));
    run.assign(self + 0x8Cu, holder);
    if (holder != 0u) run.v0 = run.release(holder);
}

// 0x08BC8CF4: the "runway" read. The runner's word at +0x74 decides whether the run starts here; otherwise the
// value is looked up, and either the run's own pair at +0x9C/+0xA0 is filled (state 0xBC), the pair at
// +0x94/+0x98 is filled from it and handed over, or state 0xE7 is entered with this object registered.
u32 read_runway(Run &run) {
    const u32 self = run.self;
    if (run.load(run.load(run.load(self + 0x88u) + 0x48u) + 0x74u) != 0u) return commit_run(run);

    const u32 lookup = run.call(0x089624ECu, {run.load(self + 0x38u) + 8u});
    (void)run.call(0x08B93CD8u, {run.frame.at(0x20u), run.load(kRunway), run.frame.at(0xBu)});
    (void)run.call(0x08BC17C8u, {run.frame.at(0x90u), lookup, run.frame.at(0x20u)});
    const u32 flag = run.load8(run.frame.at(0x90u));
    const u32 value = run.load(run.frame.at(0x94u));
    const u32 holder = run.load(run.frame.at(0x98u));
    run.store8(self + 0x7Cu, flag);
    run.store(self + 0x80u, value);
    run.a1(value);  // lw a1,..(sp): the release calls below still see it in $a1
    run.assign(self + 0x84u, holder);
    // lw s0,..(sp) again after the assignment's calls (the equal path jumps past it, with no call in between)
    if (const u32 kept = run.load(run.frame.at(0x98u)); kept != 0u) run.v0 = run.release(kept);
    run.release_string(run.load(run.frame.at(0x20u)), run.frame.at(3u));
    run.v0 = run.load8(self + 0x7Cu);

    if (run.v0 != 0u) {
        const u32 handle = run.call(0x089624ECu, {run.load(self + 0x38u) + 8u});
        (void)run.call(0x08BC7744u, {run.frame.at(0x4Cu), handle, kRunway});
        const u32 run_value = run.load(run.frame.at(0x4Cu));
        const u32 run_holder = run.load(run.frame.at(0x50u));
        run.store(self + 0x9Cu, run_value);
        run.assign(self + 0xA0u, run_holder);
        run.release_slot(run.frame.at(0x50u));
        (void)run.call(0x08AC04B4u, {self, 0u, self + 0x5Cu, 1u, 0u});
        run.store(self + 4u, State::kArmRun);
        (void)run.call_virtual(run.load(run.load(self) + 0xCu), {self, run.frame.at(0x74u)});
        const u32 handle_now = run.load(self + 8u);
        return run.call_virtual(run.load(run.load(handle_now) + 8u), {handle_now});
    }
    if (run.load(self + 0x80u) != 0u) {
        const u32 holder84 = run.load(self + 0x84u);
        run.retain(holder84);
        run.store(self + 0x94u, run.load(self + 0x80u));
        run.assign(self + 0x98u, holder84);
        if (holder84 != 0u) run.v0 = run.release(holder84);
        return commit_run(run);
    }
    // 0x09224: no value at all — state 0xE7, and this object registered for the "coursedata" event.
    (void)run.call_virtual(run.load(run.load(self) + 0xCu), {self, run.frame.at(0x74u)});
    run.store(self + 4u, State::kRunwayValue);
    const u32 made = run.call(0x089624ECu, {run.load(self + 0x38u) + 8u});
    (void)run.call(0x08B93CD8u, {run.frame.at(0x18u), run.load(kCoursedata), run.frame.at(9u)});
    run.store(run.frame.at(0x3Cu), 0x08BC7ED8u);
    run.store(run.frame.at(0x40u), 0u);
    (void)run.call(0x08BC1AFCu, {made, run.frame.at(0x18u), run.frame.at(0x3Cu), self});
    run.release_string(run.load(run.frame.at(0x18u)), run.frame.at(1u));
    return run.v0;
}

// 0x08BC8314, record word 0 at +0x14: the value node pushed on the runner's vector at +0x118.
u32 start_from_value(Run &run, u32 record, u32 data) {  // `data` as the dispatch read it; read again after the call below
    const u32 self = run.self;
    const u32 found = run.call(0x089624F4u, {run.load(self + 0x38u) + 8u});
    data = run.load(record + 0x14u);  // lw v0,0x14(s7) after the call (0x08BC833C)
    if (run.load(found) != 0u) {
        const u32 made = run.call(0x089625E0u, {run.load(found), run.load(data + 0xCu), run.load(data + 4u)});
        const u32 holder = run.load(found + 4u);
        const u32 object = run.load(found);
        const u32 value = made;
        // Three temporary references for the node, dropped again below; one stays on its holder.
        run.retain(holder);
        run.store(run.frame.at(0x7Cu), value);
        run.retain(holder);
        run.retain(holder);
        const u32 node = run.call(0x08B62344u, {0x18u});
        run.store(node + 4u, 1u);
        run.store(node + 0u, 0x08CC2FA8u);
        run.store(node + 8u, 1u);
        run.store(node + 0xCu, value);
        run.store(node + 0x10u, object);
        run.store(node + 0x14u, holder);
        run.retain(holder);
        run.store(run.frame.at(0x80u), node);
        if (holder != 0u) run.v0 = run.release(holder);
        if (run.load(run.frame.at(0x80u)) == 0u) (void)run.call(0x0896264Cu, {object, value});
        if (holder != 0u) run.v0 = run.release(holder);
        (void)run.call(0x08B8E380u, {run.frame.at(0x80u), value, value});
        if (holder != 0u) run.v0 = run.release(holder);
    } else {
        run.store(run.frame.at(0x7Cu), 0u);
        run.store(run.frame.at(0x80u), 0u);
    }
    run.store(run.load(record + 0x14u) + 8u, run.load(run.frame.at(0x7Cu)));
    const u32 container = run.load(self + 0x88u) + 0x118u;
    u32 end = run.load(container + 4u);
    if (end == run.load(container + 8u)) {
        (void)run.call(0x08BC09ECu, {container, end, run.frame.at(0x7Cu)});
    } else {
        if (end != 0u) {
            run.store(end + 0u, run.load(run.frame.at(0x7Cu)));
            const u32 held = run.load(run.frame.at(0x80u));
            run.store(end + 4u, held);
            run.retain(held);
            end = run.load(container + 4u);
        }
        run.store(container + 4u, end + 8u);
    }
    (void)run.call(0x08AC0584u, {self, run.load(run.load(record + 0x14u) + 8u), 1u});
    run.release_slot(run.frame.at(0x80u));
    return run.call_virtual(run.load(run.load(self) + 0xCu), {self, run.frame.at(0x74u)});
}

// 0x08BC85FC, record word at +2 not 1: the name read from the object behind the record's key goes into the
// runner's pair at +0x110/+0x114.
u32 start_from_name(Run &run, u32 record, u32 data) {  // `data` as the dispatch read it; read again after the call below
    const u32 self = run.self;
    const u32 pair = run.load(self + 0x88u) + 0x110u;  // addiu s5,v0,0x110 sits in the delay slot of the jal below: read before the call
    const u32 found = run.call(0x089624ECu, {run.load(self + 0x38u) + 8u});
    const u32 object = run.load(found);
    data = run.load(record + 0x14u);  // lw v0,0x14(s7) after the call (0x08BC8614)
    const u32 key = run.load(data + 0xCu);
    if (object != 0u) {
        (void)run.call(0x08B34888u, {object + 0x6Cu});
        const u32 value = run.call(0x08B2CB18u, {object + 8u, key, 0x80u});
        (void)run.call(0x08B34B24u, {object + 0x6Cu});
        const u32 holder = run.load(found + 4u);
        const u32 source = run.load(found);
        run.retain(holder);
        run.store(run.frame.at(0x5Cu), value);
        run.retain(holder);
        run.retain(holder);
        const u32 node = run.call(0x08B62344u, {0x18u});
        run.store(node + 4u, 1u);
        run.store(node + 0u, 0x08CC2F90u);
        run.store(node + 8u, 1u);
        run.store(node + 0xCu, value);
        run.store(node + 0x10u, source);
        run.store(node + 0x14u, holder);
        run.retain(holder);
        run.store(run.frame.at(0x60u), node);
        if (holder != 0u) run.v0 = run.release(holder);
        if (run.load(run.frame.at(0x60u)) == 0u) (void)run.call(0x08BBD3B4u, {source, value});
        if (holder != 0u) run.v0 = run.release(holder);
        (void)run.call(0x08B8E380u, {run.frame.at(0x60u), value, value});
        if (holder != 0u) run.v0 = run.release(holder);
    } else {
        run.store(run.frame.at(0x5Cu), 0u);
        run.store(run.frame.at(0x60u), 0u);
    }
    const u32 value_now = run.load(run.frame.at(0x5Cu));
    const u32 node_now = run.load(run.frame.at(0x60u));
    run.store(pair, value_now);
    run.assign(pair + 4u, node_now);
    run.release_slot(run.frame.at(0x60u));
    run.store(run.load(record + 0x14u) + 8u, run.load(run.load(self + 0x88u) + 0x110u));
    (void)run.call(0x08AC0584u, {self, run.load(run.load(record + 0x14u) + 8u), 0u});
    return run.call_virtual(run.load(run.load(self) + 0xCu), {self, run.frame.at(0x74u)});
}

// 0x08BC8944, no record: the run's pair at +0x9C/+0xA0 is dropped and the "runway" read follows.
u32 finish_after_record(Run &run) {
    const u32 self = run.self;
    const u32 handle = run.load(self + 8u);
    if (run.load(handle + 0xA8u) != 0u) return handle;
    (void)run.call(0x08905D18u, {run.load(self + 0x88u)});
    (void)run.call(0x089061D0u, {run.load(self + 0x88u)});
    const u32 value = run.load(self + 0x9Cu);
    const u32 holder = run.load(self + 0xA0u);
    run.store(self + 0x9Cu, 0u);
    run.store(self + 0xA0u, 0u);
    run.store(run.frame.at(0x34u), value);
    run.store(run.frame.at(0x38u), holder);
    run.release_slot(run.frame.at(0x38u));
    return read_runway(run);
}

// 0x08BC8314: state 0x69.
u32 from_record(Run &run) {
    const u32 record = run.load(run.self + 0x18u);
    if (record == 0u) return finish_after_record(run);
    const u32 data = run.load(record + 0x14u);
    if (run.load16(data + 2u) != 1u) return start_from_name(run, record, data);
    return start_from_value(run, record, data);
}

// 0x08BC7F80: state 0 — the "coursedata" value, then the runner's pair and the 0x69 state, or (with no value)
// either the 0x88/0x8C pair from +0x80/+0x84 followed by the "runway" read, or state 0x9C and a registration.
u32 initialise(Run &run) {
    const u32 self = run.self;
    const u32 lookup = run.call(0x089624ECu, {run.load(self + 0x38u) + 8u});
    (void)run.call(0x08B93CD8u, {run.frame.at(0x30u), run.load(kCoursedata), run.frame.at(0x10u)});
    (void)run.call(0x08BC17C8u, {run.frame.at(0xA8u), lookup, run.frame.at(0x30u)});
    const u32 flag = run.load8(run.frame.at(0xA8u));
    const u32 value = run.load(run.frame.at(0xACu));
    const u32 holder = run.load(run.frame.at(0xB0u));
    run.store8(self + 0x7Cu, flag);
    run.store(self + 0x80u, value);
    run.a1(value);  // lw a1,0xAC(sp) (0x08BC7FB8) is what the release calls below still see in $a1
    run.assign(self + 0x84u, holder);
    run.release_slot(run.frame.at(0xB0u));
    run.release_string(run.load(run.frame.at(0x30u)), run.frame.at(7u));

    run.v0 = run.load8(self + 0x7Cu);  // 0x08BC80A0: the flag is read back from the object (the release calls could change it)
    if (run.v0 == 0u) {
        if (run.load(self + 0x80u) != 0u) {
            move_pair_to_88(run);
            return read_runway(run);
        }
        (void)run.call_virtual(run.load(run.load(self) + 0xCu), {self, run.frame.at(0x74u)});
        run.store(self + 4u, State::kCourseValue);
        const u32 made = run.call(0x089624ECu, {run.load(self + 0x38u) + 8u});
        (void)run.call(0x08B93CD8u, {run.frame.at(0x28u), run.load(kCoursedata), run.frame.at(0xDu)});
        run.store(run.frame.at(0x54u), 0x08BC7ED8u);
        run.store(run.frame.at(0x58u), 0u);
        (void)run.call(0x08BC1AFCu, {made, run.frame.at(0x28u), run.frame.at(0x54u), self});
        run.release_string(run.load(run.frame.at(0x28u)), run.frame.at(5u));
        return run.v0;
    }

    // the run's own pair at +0x9C/+0xA0, then the pair from the record's key at +0x88/+0x8C
    const u32 handle = run.call(0x089624ECu, {run.load(self + 0x38u) + 8u});
    (void)run.call(0x08BC7744u, {run.frame.at(0x6Cu), handle, kCoursedata});
    const u32 run_value = run.load(run.frame.at(0x6Cu));
    const u32 run_holder = run.load(run.frame.at(0x70u));
    run.store(self + 0x9Cu, run_value);
    run.assign(self + 0xA0u, run_holder);
    run.release_slot(run.frame.at(0x70u));

    const u32 lookup88 = run.call(0x089624ECu, {run.load(self + 0x38u) + 8u});
    (void)run.call(0x08B93CD8u, {run.frame.at(0x2Cu), run.load(kCoursedata), run.frame.at(0xFu)});
    (void)run.call(0x08BC7948u, {run.frame.at(0x64u), lookup88, run.frame.at(0x2Cu), run.frame.at(0xEu), 0x10u});
    const u32 value88 = run.load(run.frame.at(0x64u));
    const u32 holder88 = run.load(run.frame.at(0x68u));
    run.store(self + 0x88u, value88);
    run.assign(self + 0x8Cu, holder88);
    if (const u32 kept = run.load(run.frame.at(0x68u)); kept != 0u) run.v0 = run.release(kept);  // lw s0,0x68(sp) again (0x08BC824C)
    run.release_string(run.load(run.frame.at(0x2Cu)), run.frame.at(6u));

    (void)run.call(0x08AC032Cu, {self, self + 0x3Cu, run.load(self + 0x88u), 0x110u});
    run.store(self + 4u, State::kFromRecord);
    return run.call(0x08AC0388u, {self, run.frame.at(0x74u)});
}

// 0x08BC8A30: state 0x9C — the "coursedata" value into +0x7C/+0x80/+0x84, then the "runway" read.
u32 course_value(Run &run) {
    const u32 self = run.self;
    const u32 lookup = run.call(0x089624ECu, {run.load(self + 0x38u) + 8u});
    (void)run.call(0x08B93CD8u, {run.frame.at(0x24u), run.load(kCoursedata), run.frame.at(0xCu)});
    (void)run.call(0x08BC17C8u, {run.frame.at(0x9Cu), lookup, run.frame.at(0x24u)});
    const u32 flag = run.load8(run.frame.at(0x9Cu));
    const u32 value = run.load(run.frame.at(0xA0u));
    const u32 holder = run.load(run.frame.at(0xA4u));
    run.store8(self + 0x7Cu, flag);
    run.store(self + 0x80u, value);
    run.a1(value);  // lw a1,..(sp): the release calls below still see it in $a1
    run.assign(self + 0x84u, holder);
    // lw s0,..(sp) again after the assignment's calls (the equal path jumps past it, with no call in between)
    if (const u32 kept = run.load(run.frame.at(0xA4u)); kept != 0u) run.v0 = run.release(kept);
    run.release_string(run.load(run.frame.at(0x24u)), run.frame.at(4u));
    run.v0 = run.load8(self + 0x7Cu);
    if (run.v0 != 0u) return run.v0;
    run.a1(run.load(self + 0x80u));  // lw a1,0x80(s2): what $a1 holds at the exit below
    if (run.load(self + 0x80u) == 0u) return run.v0;
    move_pair_to_88(run);
    return read_runway(run);
}

// 0x08BC92C4: state 0xE7 — the "runway" value into +0x7C/+0x80/+0x84, then the pair at +0x94/+0x98.
u32 runway_value(Run &run) {
    const u32 self = run.self;
    const u32 lookup = run.call(0x089624ECu, {run.load(self + 0x38u) + 8u});
    (void)run.call(0x08B93CD8u, {run.frame.at(0x14u), run.load(kRunway), run.frame.at(8u)});
    (void)run.call(0x08BC17C8u, {run.frame.at(0x84u), lookup, run.frame.at(0x14u)});
    const u32 flag = run.load8(run.frame.at(0x84u));
    const u32 value = run.load(run.frame.at(0x88u));
    const u32 holder = run.load(run.frame.at(0x8Cu));
    run.store8(self + 0x7Cu, flag);
    run.store(self + 0x80u, value);
    run.a1(value);  // lw a1,..(sp): the release calls below still see it in $a1
    run.assign(self + 0x84u, holder);
    // lw s0,..(sp) again after the assignment's calls (the equal path jumps past it, with no call in between)
    if (const u32 kept = run.load(run.frame.at(0x8Cu)); kept != 0u) run.v0 = run.release(kept);
    run.release_string(run.load(run.frame.at(0x14u)), run.frame.at(0u));
    run.v0 = run.load8(self + 0x7Cu);
    if (run.v0 != 0u) return run.v0;
    run.a1(run.load(self + 0x80u));  // lw a1,0x80(s2): what $a1 holds at the exit below
    if (run.load(self + 0x80u) == 0u) return run.v0;
    const u32 holder84 = run.load(self + 0x84u);
    run.retain(holder84);
    run.store(self + 0x94u, run.load(self + 0x80u));
    run.assign(self + 0x98u, holder84);
    if (holder84 != 0u) run.v0 = run.release(holder84);
    return commit_run(run);
}

// 0x08BC9188: state 0xCD — the run's pair at +0x9C/+0xA0 is dropped and the run committed.
u32 tear_down(Run &run) {
    const u32 self = run.self;
    const u32 handle = run.load(self + 8u);
    if (run.load(handle + 0xA8u) != 0u) return handle;
    (void)run.call(0x0890153Cu, {run.load(self + 0x94u)});
    const u32 holder = run.load(self + 0xA0u);
    run.store(self + 0x9Cu, 0u);
    run.store(self + 0xA0u, 0u);
    if (holder != 0u) run.v0 = run.release(holder);
    return commit_run(run);
}

// 0x08BC8FA8: state 0xBC — the run's pair at +0x94/+0x98 from the runner's word at +0xB8, then state 0xCD.
u32 arm_run(Run &run) {
    const u32 self = run.self;
    const u32 handle = run.load(self + 8u);
    if (run.load(handle + 0xA8u) != 0u) return handle;
    run.store(self + 0x90u, run.load(handle + 0xB8u));
    const u32 lookup = run.call(0x089624ECu, {run.load(self + 0x38u) + 8u});
    (void)run.call(0x08B93CD8u, {run.frame.at(0x1Cu), run.load(kRunway), run.frame.at(0xAu)});
    (void)run.call(0x08BC728Cu,
                   {run.frame.at(0x44u), lookup, run.frame.at(0x1Cu), run.load(self + 0x90u), 0x80u});
    const u32 holder = run.load(run.frame.at(0x48u));
    run.retain(holder);
    run.store(self + 0x94u, run.load(run.frame.at(0x44u)));
    run.a1(run.load(run.frame.at(0x44u)));  // lw a1,0x44(sp) (0x08BC9008) stays in $a1 through the calls below
    run.assign(self + 0x98u, holder);
    if (holder != 0u) run.v0 = run.release(holder);
    run.release_slot(run.frame.at(0x48u));
    run.release_string(run.load(run.frame.at(0x1Cu)), run.frame.at(2u));
    run.store(self + 4u, State::kTearDown);
    return run.call(0x08AC0448u, {self, run.load(self + 0x94u), run.load(self + 0x90u), run.frame.at(0x74u)});
}

void func_08BC7ED8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0xF0u);
    Run run{rt, ctx, frame, self};
    // 0x08BC0DA8: this+0x20/+0x24 copied into the frame, the counted one retained; the epilogue drops it.
    (void)run.call(0x08BC0DA8u, {frame.at(0x74u), self});
    (void)run.call_virtual(run.load(run.load(self) + 0xCu), {self, 0u});

    const u32 state = run.load(self + 4u);
    if (state == State::kCourseValue) {
        run.v0 = course_value(run);
    } else if (static_cast<s32>(state) < 0x9D) {  // slti: the dispatch's own signed test
        if (state == State::kInitialise) {
            run.v0 = initialise(run);
        } else if (state == State::kFromRecord) {
            run.v0 = from_record(run);
        } else {
            run.v0 = 0x69u;  // the last `addiu v0` the dispatch compared against
        }
    } else if (state == State::kTearDown) {
        run.v0 = tear_down(run);
    } else if (state == State::kRunwayValue) {
        run.v0 = runway_value(run);
    } else if (state == State::kArmRun) {
        run.v0 = arm_run(run);
    } else {
        run.v0 = 0xBCu;  // the last `addiu v0` the dispatch compared against
    }
    run.finish();
}

} // namespace
} // namespace big_08BC7ED8
} // namespace gt::game

GT_DECOMP(0x08BC7ED8u, gt::game::big_08BC7ED8::func_08BC7ED8, gt::ReturnKind::Word);
