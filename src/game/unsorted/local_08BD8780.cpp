// Functions that share the helpers of this file.
#include "gt/functions/0890.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

constexpr u32 kEmptyRep = 0x08D75298u;

// A shared object's release with the caller's a1 value passed explicitly to the first virtual call (the asm leaves
// a1 as the pre_ref assignment set it until a callee overwrites it).
void release_block_with_a1(Game &game, u32 block, u32 previous_a1) {
    if (block == 0u || !count_down(game, block + 4u)) return;
    call_virtual(game, block, 8u, {block, previous_a1});
    if (count_down(game, block + 8u)) call_virtual(game, block, 0xCu, {block});
}

// The inlined shared_ptr copy assignment: the object word is stored unconditionally, the control word only when it
// changes. `pre_ref` reproduces the assignment whose first use-count increment sits before the self-assignment test.
void assign_shared(Game &game, u32 object_address, u32 control_address, u32 new_object, u32 new_control, bool pre_ref) {
    if (pre_ref && new_control != 0u) count_up(game, new_control + 4u);
    const u32 old_control = word(game, control_address);
    put(game, object_address, new_object);
    if (new_control == old_control) return;
    if (new_control != 0u) count_up(game, new_control + 4u);
    const u32 current_control = word(game, control_address);
    if (current_control != 0u) release_block_with_a1(game, current_control, pre_ref ? object_address : 0u);
    put(game, control_address, new_control);
}

// The release of a COW string cell: nothing for the shared empty rep, otherwise its reference count at data - 4 goes
// down and, when it is no longer positive, the rep is destroyed by func_08B93554(data - 0xC).
void release_string(Game &game, u32 data) {
    if (data - 0xCu == kEmptyRep) return;
    const u32 references = func_08B60804(game, data - 4u, 0xFFFFFFFFu);
    if (static_cast<s32>(references) <= 0) func_08B93554(game, data - 0xCu);
}

// The shared_ptr the object at +0x40 reports: *(this->0x40) = this->0x140 with the standard assignment copy step.
void store_output_shared(Game &game, u32 self, u32 previous_a1) {
    const u32 holder = word(game, self + 0x40u);
    const u32 new_object = word(game, self + 0x140u);
    const u32 new_control = word(game, self + 0x144u);
    const u32 old_control = word(game, holder + 4u);
    put(game, holder, new_object);
    if (new_control == old_control) return;
    if (new_control != 0u) count_up(game, new_control + 4u);
    const u32 current_control = word(game, holder + 4u);
    if (current_control != 0u) release_block_with_a1(game, current_control, previous_a1);
    put(game, holder + 4u, new_control);
}

} // namespace

// 0x08BD8780 (a0 = the state object): one dispatch step of a 0x16C-byte state machine. It copies the object's
// {+0x20, +0x24} shared_ptr into a local, calls the object's virtual slot 3 with the local, then dispatches on the
// state word at +4: 0 runs the next step (a flag at +0x158 and a string/shared pair decide whether it schedules a
// callback or reports a shared object), 0xF5 advances a prepared frame through the graphics library, 0x144 retries a
// callback, anything else returns. Every exit releases the local copy's control block.
GT_FUNCTION(0x08BD8780u, func_08BD8780, Void, (Game &game, u32 self)) {
    Frame frame(game, 0xA0u);
    const auto slot = [&](u32 offset) { return frame.at(offset); };
    const u32 member = self + 0x44u;

    // func_08BD7828(dst, src): dst = a shared_ptr copy of the object's {+0x20, +0x24}.
    func_08BD7828(game, slot(0x44u), self);
    call_virtual(game, self, 0xCu, {self, 0u});

    const auto step = [&]() {
        const u32 state = word(game, self + 4u);

        if (state == 0x144u) {
            const u32 key = func_089624EC(game, member);
            func_08B93CD8(game, slot(0x0Cu), word(game, self + 0x58u), slot(0x4u));
            func_08BC17C8(game, slot(0x4Cu), key, slot(0x0Cu));
            const u32 byte = u8_at(game, slot(0x4Cu));
            const u32 object = word(game, slot(0x50u));
            const u32 control = word(game, slot(0x54u));
            put8(game, self + 0x158u, byte);
            assign_shared(game, self + 0x15Cu, self + 0x160u, object, control, false);
            release_block(game, word(game, slot(0x54u)));
            release_string(game, word(game, slot(0x0Cu)));
            if (u8_at(game, self + 0x158u) != 0u) return;
            if (word(game, self + 0x15Cu) == 0u) return;
            const u32 kept = word(game, self + 0x160u);   // s0: the register the release reads after the calls
            assign_shared(game, self + 0x140u, self + 0x144u, word(game, self + 0x15Cu), kept, true);
            release_block_with_a1(game, kept, self + 0x140u);
            store_output_shared(game, self, self + 0x140u);
            return;
        }

        if (state == 0xF5u) {
            const u32 owner = word(game, self + 0x8u);
            if (word(game, owner + 0xA8u) != 0u) return;
            put(game, self + 0x70u, word(game, owner + 0xA8u + 0x10u));
            const u32 source = self + 0x7Cu;
            if (func_08AC03E0(game, self, source, 0xC4u, 0u) == 0u) return;
            // `lw v0, 0xE8(s2)` goes to +0x74 in a delay slot whatever it is; only a zero one is replaced by +0x70.
            const u32 reserve = word(game, self + 0xE8u);
            put(game, self + 0x74u, reserve);
            const u32 base = word(game, self + 0x70u);
            if (reserve == 0u) put(game, self + 0x74u, base);
            put(game, self + 0x78u, base - word(game, self + 0x74u));

            // s3 = the answer; its word 0 is the object, word 4 the control.
            const u32 box = func_089624EC(game, self + 0x44u);
            const u32 object0 = word(game, box);
            const u32 length = word(game, self + 0x74u);   // s4, loaded in the delay slot before the calls
            u32 control;
            if (object0 == 0u) {
                put(game, slot(0x2Cu), 0u);
                put(game, slot(0x30u), 0u);
                control = 0u;
            } else {
                func_08B34888(game, object0 + 0x6Cu);
                const u32 found = func_08B2CB18(game, object0 + 8u, length, 0x80u);
                (void)func_08B34B24(game, object0 + 0x6Cu);
                control = word(game, box + 4u);
                if (control != 0u) count_up(game, control + 4u);
                put(game, slot(0x2Cu), found);
                if (control != 0u) {
                    count_up(game, control + 4u);
                    count_up(game, control + 4u);
                }
                const u32 holder = static_cast<u32>(func_08B62344(game, 0x18u));
                put(game, holder + 0x00u, 0x08CC2F90u);
                put(game, holder + 0x04u, 1u);
                put(game, holder + 0x08u, 1u);
                put(game, holder + 0x0Cu, found);
                put(game, holder + 0x10u, object0);
                put(game, holder + 0x14u, control);
                if (control != 0u) count_up(game, control + 4u);
                put(game, slot(0x30u), holder);
                if (control != 0u) release_block(game, control);
                if (holder == 0u) (void)func_08BBD3B4(game, object0, found);
                if (control != 0u) release_block(game, control);
                func_08B8E380(game, slot(0x30u), found, found);
                if (control != 0u) release_block(game, control);
                control = word(game, slot(0x30u));
            }
            assign_shared(game, self + 0x148u, self + 0x148u + 4u, word(game, slot(0x2Cu)), control, true);
            release_block_with_a1(game, control, self + 0x148u);
            release_block_with_a1(game, word(game, slot(0x30u)), self + 0x148u);

            if (word(game, self + 0x78u) != 0u) {
                const u32 offset = func_089624F4(game, member);
                func_08BD75B4(game, slot(0x24u), offset, word(game, self + 0x78u), 0x80u);
                const u32 object = word(game, slot(0x24u));
                const u32 control2 = word(game, slot(0x28u));
                assign_shared(game, self + 0x150u, self + 0x154u, object, control2, false);
                release_block(game, word(game, slot(0x28u)));
            }

            // The prepared frame (0xC4 bytes from +0x7C) is copied onto the shared object at +0x148.
            u32 from = self + 0x7Cu;
            u32 to = word(game, self + 0x148u);
            const u32 end = self + 0x13Cu;
            for (; from != end; from += 0x10u, to += 0x10u) {
                put(game, to + 0x0u, word(game, from + 0x0u));
                put(game, to + 0x4u, word(game, from + 0x4u));
                put(game, to + 0x8u, word(game, from + 0x8u));
                put(game, to + 0xCu, word(game, from + 0xCu));
            }
            put(game, to, word(game, from));

            if (func_08AC03E0(game, self, word(game, self + 0x148u) + 0xC4u,
                              word(game, self + 0x74u) - 0xC4u, 0u) == 0u)
                return;
            if (word(game, self + 0x78u) != 0u) {
                if (func_08AC03E0(game, self, word(game, self + 0x150u), word(game, self + 0x78u), 1u) == 0u)
                    return;
            }
            func_08AC0618(game, self);
            if (word(game, self + 0x6Cu) != 0u) {
                if (func_0890AE00(game, word(game, self + 0x6Cu), word(game, self + 0x148u),
                                  word(game, self + 0x74u), word(game, self + 0x150u),
                                  word(game, self + 0x78u)) == 0u)
                    return;
            }
            func_08909FC8(game, word(game, self + 0x140u), self + 0x148u, self + 0x150u);
            const u32 stale = word(game, self + 0x168u);
            put(game, self + 0x164u, 0u);
            put(game, self + 0x168u, 0u);
            release_block(game, stale);
            store_output_shared(game, self, 0u);
            return;
        }

        if (state != 0u) return;

        // state 0: build a {flag, shared_ptr} from the object's +0x58 string, keep it at +0x158/+0x15C.
        const u32 key = func_089624EC(game, member);
        func_08B93CD8(game, slot(0x18u), word(game, self + 0x58u), slot(0x8u));
        func_08BC17C8(game, slot(0x58u), key, slot(0x18u));
        const u32 byte = u8_at(game, slot(0x58u));
        const u32 object = word(game, slot(0x5Cu));
        const u32 control = word(game, slot(0x60u));
        put8(game, self + 0x158u, byte);
        assign_shared(game, self + 0x15Cu, self + 0x160u, object, control, false);
        release_block(game, word(game, slot(0x60u)));
        release_string(game, word(game, slot(0x18u)));

        if (u8_at(game, self + 0x158u) == 0u) {
            // Nothing to report: the object's +0x15C shared object decides between scheduling a callback (state 0x144)
            // and reporting the already-built shared object.
            if (word(game, self + 0x15Cu) != 0u) {
                const u32 kept = word(game, self + 0x160u);   // s0: the register the release reads after the calls
                assign_shared(game, self + 0x140u, self + 0x144u, word(game, self + 0x15Cu), kept, true);
                release_block_with_a1(game, kept, self + 0x140u);
                store_output_shared(game, self, self + 0x140u);
                return;
            }
            call_virtual(game, self, 0xCu, {self, slot(0x44u)});
            const u32 string_address = slot(0x10u);
            put(game, self + 4u, 0x144u);
            const u32 owner = func_089624EC(game, member);   // s0 took this answer in the next jal's delay slot
            func_08B93CD8(game, string_address, word(game, self + 0x58u), slot(0x5u));
            put(game, slot(0x1Cu), 0x08BD8780u);
            put(game, slot(0x20u), 0u);
            func_08BD5F20(game, owner, string_address, slot(0x1Cu), self);
            release_string(game, word(game, slot(0x10u)));
            return;
        }

        // A value was produced: build the frame at +0x140 and advance the state to 0xF5.
        const u32 value = func_089624EC(game, member);
        func_08BC7744(game, slot(0x3Cu), value, self + 0x58u);
        put(game, self + 0x164u, word(game, slot(0x3Cu)));
        func_08BAEF98(game, self + 0x168u, slot(0x40u));
        release_block(game, word(game, slot(0x40u)));

        const u32 source = func_089624EC(game, member);
        func_08B93CD8(game, slot(0x14u), word(game, self + 0x58u), slot(0x7u));
        func_08BD837C(game, slot(0x34u), source, slot(0x14u), slot(0x6u), 0x10u);
        const u32 frame_object = word(game, slot(0x34u));
        const u32 frame_control = word(game, slot(0x38u));
        assign_shared(game, self + 0x140u, self + 0x144u, frame_object, frame_control, false);
        release_block(game, word(game, slot(0x38u)));
        release_string(game, word(game, slot(0x14u)));
        put(game, self + 4u, 0xF5u);
        (void)func_08AC0764(game, self, 0u, word(game, self + 0x54u), 1u, word(game, self + 0x68u),
                            slot(0x44u));
    };
    step();

    release_block(game, word(game, slot(0x48u)));
}

} // namespace gt::game
