// New batch 710 (main session): func_088072F8, a 4640-byte routine that fills a fresh registry
// (a0 is a pointer to the handle) with ~30 string/value entries and 3 method bindings, then publishes
// the built handle through a global. Structured C from tools.disasm.
//
// The body is a straight-line run of two repeated idioms, each written once as a helper:
//   register_entry — builds a 0x38-byte entry ("name" string + "value" string + vtable word) and hands
//                    it to the manager's registrar with a priority; the manager comes from a stack
//                    descriptor slot and is null-checked (an assert reporter runs when it is zero).
//   copy_entry     — builds a 0x44-byte entry from a name plus a byte range copied out of one of the
//                    prepared descriptors (length and priority vary) and registers it with the manager
//                    living in another descriptor slot.
// Every stack descriptor the two helpers touch lives in this function's 0x1C0 frame, so the helpers
// take the GuestFrame and the slot offsets the asm uses, and the slot arithmetic is spelled out
// (name slot = value slot + 0xB8, pointer slot = value slot + 4, wrapper slot = value slot + 0xB4).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088072F8 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The address the routine works on: the word at +0 of the caller's object, re-read from the saved
// argument slot each time like the asm does (lw v0,0x180(sp); lw s0,0(v0); bnez; assert).
u32 target_object(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame) {
    const u32 object = word(rt, word(rt, frame.at(0x180u)));
    if (object == 0u) {
        call(rt, ctx, 0x08A5BB7Cu, {0x08C97E68u});
    }
    return object;
}

// A manager pulled out of one of the stack descriptors; zero is reported before use.
u32 manager_at(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 slot) {
    const u32 manager = word(rt, frame.at(slot));
    if (manager == 0u) {
        call(rt, ctx, 0x08A5BB7Cu, {0x08C97DCCu});
    }
    return manager;
}

// name slot, value slot, the pointer slot right above the value temp and the wrapper slot the registrar
// takes are fixed relative to the value slot in every instance of this idiom.
void register_entry(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 manager_slot,
                    u32 name_slot, u32 name, u32 value_slot, u32 value, u32 wrapper_slot, u32 vtable,
                    u32 priority) {
    const u32 manager = manager_at(rt, ctx, frame, manager_slot);
    const u32 pointer_slot = value_slot + 4u;
    call(rt, ctx, 0x08A69B3Cu, {frame.at(name_slot), name});
    const u32 entry = call(rt, ctx, 0x08A5BC20u, {0x38u, 4u});
    call(rt, ctx, 0x08A69B3Cu, {frame.at(value_slot), value});
    call(rt, ctx, 0x08A52660u, {entry, frame.at(value_slot)});
    call(rt, ctx, 0x08A69D68u, {frame.at(value_slot)});
    put(rt, entry, vtable);
    put(rt, frame.at(pointer_slot), entry);
    call(rt, ctx, 0x08A52AB0u, {frame.at(wrapper_slot), frame.at(pointer_slot)});
    call(rt, ctx, 0x08A535A4u,
         {manager, frame.at(name_slot), frame.at(wrapper_slot), 0xFFFFFFFFu, priority});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(wrapper_slot)});
    call(rt, ctx, 0x08A69D68u, {frame.at(name_slot)});
}

// The other idiom: a 0x44-byte entry built from a copied byte range (source descriptor, length) instead
// of a value string, and a different registrar; the pointer slot sits 0xB4 below the wrapper slot.
void copy_entry(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 manager_slot, u32 name,
                u32 source, u32 length, u32 wrapper_slot, u32 priority) {
    const u32 manager = manager_at(rt, ctx, frame, manager_slot);
    const u32 pointer_slot = wrapper_slot - 0xB4u;
    const u32 entry = call(rt, ctx, 0x08A5BC20u, {0x44u, 4u});
    call(rt, ctx, 0x08A5B70Cu, {entry, source, length});
    put(rt, frame.at(pointer_slot), entry);
    call(rt, ctx, 0x08A52AB0u, {frame.at(wrapper_slot), frame.at(pointer_slot)});
    call(rt, ctx, 0x08B86BE8u,
         {manager, name, frame.at(wrapper_slot), 0xFFFFFFFFu, priority});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(wrapper_slot)});
}

void func_088072F8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x1C0u);
    put(rt, frame.at(0x180u), ctx.gpr[4]);

    // descriptor 0x168: built from (0x08C97E60, 0x488) and handed to the target's setup call
    call(rt, ctx, 0x08B86F3Cu, {frame.at(0x168u), 0x08C97E60u, 0x10488u});
    const u32 object = target_object(rt, ctx, frame);
    call(rt, ctx, 0x08A7CE50u, {object, frame.at(0x168u)});
    // descriptors 0x16C and 0x17C hold the managers used by the entry blocks below
    call(rt, ctx, 0x08B86F3Cu, {frame.at(0x16Cu), 0x08C97E70u, 0xF0u});
    call(rt, ctx, 0x08B86F3Cu, {frame.at(0x17Cu), 0x08C97E7Cu, 0x18u});

    register_entry(rt, ctx, frame, 0x17Cu, 0x164u, 0x08C97E88u, 0xACu, 0x08C97E8Cu, 0x160u, 0x08CB7E20u, 0u);
    register_entry(rt, ctx, frame, 0x17Cu, 0x15Cu, 0x08C97E94u, 0xA4u, 0x08C97E9Cu, 0x158u, 0x08CB79B8u, 8u);
    register_entry(rt, ctx, frame, 0x17Cu, 0x154u, 0x08C97EA4u, 0x9Cu, 0x08C97EACu, 0x150u, 0x08CB7840u, 0xCu);
    register_entry(rt, ctx, frame, 0x17Cu, 0x14Cu, 0x08C97EB4u, 0x94u, 0x08C97EACu, 0x148u, 0x08CB7840u, 0xDu);
    register_entry(rt, ctx, frame, 0x17Cu, 0x144u, 0x08C97EBCu, 0x8Cu, 0x08C97EACu, 0x140u, 0x08CB7840u, 0xEu);
    register_entry(rt, ctx, frame, 0x17Cu, 0x13Cu, 0x08C97EC8u, 0x84u, 0x08C97EACu, 0x138u, 0x08CB7840u, 0xFu);
    register_entry(rt, ctx, frame, 0x17Cu, 0x134u, 0x08C97ED0u, 0x7Cu, 0x08C97ED8u, 0x130u, 0x08CB7CA8u, 0x10u);

    // a copied entry into the 0x16C manager, then its method binding
    copy_entry(rt, ctx, frame, 0x16Cu, 0x08C97EE0u, frame.at(0x17Cu), 0xAu, 0x12Cu, 0u);
    call(rt, ctx, 0x08B87108u, {manager_at(rt, ctx, frame, 0x16Cu), 0x08C97EE8u, 0x08806C44u});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x17Cu)});

    // rebuild 0x170 (0x1E0) and 0x17C (0x18), then hand 0x17C to the new manager
    call(rt, ctx, 0x08B86F3Cu, {frame.at(0x170u), 0x08C97EF0u, 0x1E0u});
    call(rt, ctx, 0x08B86F3Cu, {frame.at(0x17Cu), 0x08C97E7Cu, 0x18u});
    call(rt, ctx, 0x08A7CE50u, {manager_at(rt, ctx, frame, 0x170u), frame.at(0x17Cu)});

    register_entry(rt, ctx, frame, 0x17Cu, 0x128u, 0x08C97E88u, 0x70u, 0x08C97E8Cu, 0x124u, 0x08CB7E20u, 0u);
    register_entry(rt, ctx, frame, 0x17Cu, 0x120u, 0x08C97EFCu, 0x68u, 0x08C97E9Cu, 0x11Cu, 0x08CB79B8u, 8u);
    register_entry(rt, ctx, frame, 0x17Cu, 0x118u, 0x08C97EA4u, 0x60u, 0x08C97EACu, 0x114u, 0x08CB7840u, 0xCu);
    register_entry(rt, ctx, frame, 0x17Cu, 0x110u, 0x08C97EB4u, 0x58u, 0x08C97EACu, 0x10Cu, 0x08CB7840u, 0xDu);
    register_entry(rt, ctx, frame, 0x17Cu, 0x108u, 0x08C97EBCu, 0x50u, 0x08C97EACu, 0x104u, 0x08CB7840u, 0xEu);
    register_entry(rt, ctx, frame, 0x17Cu, 0x100u, 0x08C97EC8u, 0x48u, 0x08C97EACu, 0xFCu, 0x08CB7840u, 0xFu);
    register_entry(rt, ctx, frame, 0x17Cu, 0xF8u, 0x08C97ED0u, 0x40u, 0x08C97ED8u, 0xF4u, 0x08CB7CA8u, 0x10u);

    // copied entries into the 0x170 manager (priorities 0 and 0xF0), then its method binding
    copy_entry(rt, ctx, frame, 0x170u, 0x08C97EE0u, frame.at(0x17Cu), 0xAu, 0xF0u, 0u);
    copy_entry(rt, ctx, frame, 0x170u, 0x08C97F04u, frame.at(0x17Cu), 0xAu, 0xECu, 0xF0u);
    call(rt, ctx, 0x08B87108u, {manager_at(rt, ctx, frame, 0x170u), 0x08C97EE8u, 0x088068B0u});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x17Cu)});

    // descriptor 0x174 (8 bytes) and the entries registered through it
    call(rt, ctx, 0x08B86F3Cu, {frame.at(0x174u), 0x08C97F14u, 8u});
    register_entry(rt, ctx, frame, 0x174u, 0xE8u, 0x08C97F20u, 0x30u, 0x08C97E9Cu, 0xE4u, 0x08CB79B8u, 0u);
    register_entry(rt, ctx, frame, 0x174u, 0xE0u, 0x08C97F28u, 0x28u, 0x08C97E9Cu, 0xDCu, 0x08CB79B8u, 4u);
    call(rt, ctx, 0x08B87108u, {manager_at(rt, ctx, frame, 0x174u), 0x08C97F34u, 0x08806730u});

    // descriptor 0x178 (0xC bytes) and the entries registered through it
    call(rt, ctx, 0x08B86F3Cu, {frame.at(0x178u), 0x08C97F40u, 0xCu});
    register_entry(rt, ctx, frame, 0x178u, 0xD8u, 0x08C97F4Cu, 0x20u, 0x08C97E9Cu, 0xD4u, 0x08CB79B8u, 0u);
    register_entry(rt, ctx, frame, 0x178u, 0xD0u, 0x08C97EFCu, 0x18u, 0x08C97E9Cu, 0xCCu, 0x08CB79B8u, 0u);
    register_entry(rt, ctx, frame, 0x178u, 0xC8u, 0x08C97F54u, 0x10u, 0x08C97E9Cu, 0xC4u, 0x08CB79B8u, 0u);
    call(rt, ctx, 0x088061D8u, {frame.at(0x178u)});

    // the last group goes through the manager in 0x168, copying from the other descriptors
    copy_entry(rt, ctx, frame, 0x168u, 0x08C97E48u, frame.at(0x16Cu), 0x5Au, 0xC0u, 0u);
    copy_entry(rt, ctx, frame, 0x168u, 0x08C97E54u, frame.at(0x170u), 0x5Au, 0xBCu, 0x5460u);
    copy_entry(rt, ctx, frame, 0x168u, 0x08C97F68u, frame.at(0x174u), 0x66u, 0xB8u, 0xFD20u);
    copy_entry(rt, ctx, frame, 0x168u, 0x08C97DE4u, frame.at(0x178u), 0x5Au, 0xB4u, 0x10050u);

    // publish the built handle, then bind the three methods on the target object
    call(rt, ctx, 0x088062D0u, {frame.at(0x168u)});
    put(rt, 0x08CE28E4u, word(rt, frame.at(0x168u)));
    call(rt, ctx, 0x08B86FB0u, {target_object(rt, ctx, frame), 0x08C97F74u, 0x08805EFCu});
    call(rt, ctx, 0x08B86FB0u, {target_object(rt, ctx, frame), 0x08C97F8Cu, 0x08805FD0u});
    call(rt, ctx, 0x08B86FB0u, {target_object(rt, ctx, frame), 0x08C97FA8u, 0x08806384u});

    // tear the five descriptors down in reverse order; the last callee's v0 is this function's result
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x178u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x174u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x170u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x16Cu)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x168u)});
}

} // namespace

} // namespace big_088072F8
} // namespace gt::game


#define BIG(address, name, kind) GT_DECOMP(address, gt::game::big_088072F8::name, gt::ReturnKind::kind)
BIG(0x088072F8u, func_088072F8, Word);
