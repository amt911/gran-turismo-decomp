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

} // namespace

} // namespace big_088072F8
} // namespace gt::game


#define BIG(address, name, kind) GT_DECOMP(address, gt::game::big_088072F8::name, gt::ReturnKind::kind)
