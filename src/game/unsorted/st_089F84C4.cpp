// Structured rewrites of functions from 089F84C4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089F84C4 {

using namespace gt::game::structured;

namespace {

// Copies the 8-byte constant at `constant` to `copy` and hands it to `function` with the object, its name and its parent.
static void register_constant_080(Runtime &rt, AllegrexContext &ctx, u32 function, u32 object, u32 name, u32 copy, u32 parent,
                                  u32 constant) {
    const u32 low = word(rt, constant), high = word(rt, constant + 4u);
    put(rt, copy, low);
    put(rt, copy + 4u, high);
    give(ctx, constant);
    call(rt, ctx, function, {object, name, copy, parent, low, high});
}

} // namespace

// (list, object, mode, point): mode 0 resolves the object's handle, builds a holder from it and stores that in the list;
// mode 1 applies the point to the resolved object. Other modes do nothing and return 1.
void func_089F84C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 list = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 point = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    const auto resolve = [&](u32 handle) {
        call(rt, ctx, 0x089F7E5Cu, {handle, object});
        const u32 target = word(rt, handle);
        if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CA8554u});
        return target;
    };
    if (mode == 0u) {
        const u32 handle = frame.at(4u), holder = frame.at(8u), built = frame.at(0xCu);
        const u32 target = resolve(handle);
        const u32 source = call(rt, ctx, 0x089F7D30u, {target, 0u});
        call(rt, ctx, 0x089FA280u, {built, source});
        call(rt, ctx, 0x08C0C384u, {holder, built});
        const u32 held = word(rt, holder);
        if (list != holder) call(rt, ctx, guest::holder_reset, {list, held});
        call(rt, ctx, guest::holder_destroy, {holder});
        call(rt, ctx, 0x089F9B74u, {built});
        call(rt, ctx, guest::holder_destroy, {handle});
    } else {
        give(ctx, 1u);  // the `mode == 1` constant
        if (mode != 1u) return;
        const u32 handle = frame.at(0u), converted = frame.at(0x1Cu);
        call(rt, ctx, 0x08C0C3C4u, {converted, point});
        const u32 target = resolve(handle);
        call(rt, ctx, 0x089F7C44u, {target, converted});
        call(rt, ctx, guest::holder_destroy, {handle});
        call(rt, ctx, 0x089F9B74u, {converted});
    }
}

// (this, index, value): sends the value to the callback (+0x20) of the 64-byte record `index` of the table at this+0xA8,
// also to the previous record (state 1) when this one is in state 0, and to the next (state 0) when this one is in state 1.
void func_089F8D94(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    u32 next_record = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 offset = index * 64u;
        call(rt, ctx, 0x089FB570u, {word(rt, self + 0xA8u) + offset + 0x20u, value, value});
        const u32 table = word(rt, self + 0xA8u);
        if (word(rt, table + offset + 8u) == 0u) {
            const s32 previous = signed_of(index - 1u);
            if (previous >= 0) {
                const u32 record = table + static_cast<u32>(previous) * 64u;
                if (word(rt, record + 8u) == 1u) call(rt, ctx, 0x089FB570u, {record + 0x20u, value, argument(ctx, 2)});
            }
        }
        const u32 base = word(rt, self + 0xA8u);
        if (word(rt, base + offset + 8u) != 1u) {
            give(ctx, base + offset);
            return;
        }
        const s32 next = signed_of(index + 1u);
        const s32 count = signed_of(word(rt, self + 0xACu) - base) >> 6;
        if (next >= count) {
            give(ctx, 0u);
            return;
        }
        next_record = base + static_cast<u32>(next) * 64u;
        const u32 state = word(rt, next_record + 8u);
        give(ctx, state);
        if (state != 0u) return;
    }
    tail_call(ctx, 0x089FB570u, {next_record + 0x20u, value, argument(ctx, 2)});
}

// (this, index, value): the same walk with the states swapped and the callbacks at +0x30: the previous record must be in
// state 0 when this one is in state 1, the next one in state 1 when this one is in state 0.
void func_089F8E98(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    u32 next_record = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 offset = index * 64u;
        call(rt, ctx, 0x089FB570u, {word(rt, self + 0xA8u) + offset + 0x30u, value, value});
        const u32 table = word(rt, self + 0xA8u);
        if (word(rt, table + offset + 8u) == 1u) {
            const s32 previous = signed_of(index - 1u);
            if (previous >= 0) {
                const u32 record = table + static_cast<u32>(previous) * 64u;
                if (word(rt, record + 8u) == 0u) call(rt, ctx, 0x089FB570u, {record + 0x30u, value, argument(ctx, 2)});
            }
        }
        const u32 base = word(rt, self + 0xA8u);
        if (word(rt, base + offset + 8u) != 0u) {
            give(ctx, base + offset);
            return;
        }
        const s32 next = signed_of(index + 1u);
        const s32 count = signed_of(word(rt, self + 0xACu) - base) >> 6;
        if (next >= count) {
            give(ctx, 0u);
            return;
        }
        next_record = base + static_cast<u32>(next) * 64u;
        const u32 state = word(rt, next_record + 8u);
        give(ctx, 1u);
        if (state != 1u) return;
    }
    tail_call(ctx, 0x089FB570u, {next_record + 0x30u, value, argument(ctx, 2)});
}

// (object, source): the source writes itself through its virtual +8 into a stream that fills a temporary, and the
// temporary is then applied to the object.
void func_089F9234(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    const u32 temporary = frame.at(4u), stream = frame.at(0x14u);
    constexpr u32 empty_header = 0x08D74FD0u;
    call(rt, ctx, 0x089FA09Cu, {temporary, source});
    const u32 vtable = word(rt, source);
    put(rt, frame.at(0x18u), empty_header + 0xCu);
    put(rt, frame.at(0x1Cu), 0xFFFFFFFFu);
    put(rt, stream, 0x08CCFCB0u);
    put(rt, frame.at(0x20u), temporary);
    call_pointer(rt, ctx, word(rt, vtable + 8u), {source, stream, vtable});

    const u32 text = word(rt, frame.at(0x18u));
    const u32 header = text - 0xCu;
    put(rt, stream, 0x08CCD990u);
    give(ctx, 0x08CCD990u);
    if (header != empty_header) {
        const s32 references = signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}));
        if (references <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    call(rt, ctx, 0x089F7C44u, {object, temporary});
    call(rt, ctx, 0x089F9B74u, {temporary});
}

// (object): constructor. Sets the vtables, makes one block for the three pointers at +0xA8..+0xB0, initialises it from
// temporaries and returns it.
void func_089F967C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x70u);
    const u32 source = frame.at(4u), first = frame.at(0x24u), second = frame.at(0x34u);
    call(rt, ctx, 0x089D8E2Cu, {object});
    put(rt, object, 0x08CC7C38u);
    put(rt, object + 0x38u, 0x08CC7E24u);
    put(rt, object + 0xA8u, 0u);
    put(rt, object + 0xACu, 0u);
    put(rt, object + 0xB0u, 0u);
    const u32 block = call(rt, ctx, 0x08A5BC20u, {0u, 4u});
    put(rt, object + 0xA8u, block);
    put(rt, object + 0xACu, block);
    put(rt, object + 0xB0u, block);
    call(rt, ctx, 0x089D76A8u, {source});
    put(rt, source, 0x08CCFC90u);
    call(rt, ctx, 0x089FA09Cu, {first});
    call(rt, ctx, 0x089FA09Cu, {second});
    call(rt, ctx, 0x08BE834Cu, {block, 0u, source, frame.at(0u)});
    put(rt, source, 0x08CCFC90u);
    call(rt, ctx, 0x089F9B74u, {second});
    call(rt, ctx, 0x089F9B74u, {first});
    call(rt, ctx, 0x089D6684u, {source});
    const u32 begin = word(rt, object + 0xA8u);
    put(rt, object + 0xACu, begin);
    put(rt, object + 0xB4u, 0u);
    give(ctx, begin);
}

// (object, key): sets the object's vtable, then walks the registry's tree until the node whose key (+0x14) is `key`,
// which is handled by 0x08B855E0 with the object. Returns the object.
void func_089F9ED4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    put(rt, object, 0x08D74FDCu);
    u32 node = word(rt, call(rt, ctx, 0x089F9E54u) + 0xCu);
    const u32 end = call(rt, ctx, 0x089F9E54u) + 4u;
    while (node != end) {
        if (key == word(rt, node + 0x14u)) {
            call(rt, ctx, 0x08B855E0u, {object, node + 0x10u});
            break;
        }
        node = call(rt, ctx, 0x08B5F100u, {node, node + 0x10u});
    }
    give(ctx, object);
}

// (slot, name, record): resizes the slot's vector of 32-byte elements to one, copies the record into its first element
// and inserts (name, slot) into the registry's tree.
void func_089FAFD4(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    const u32 record = argument(ctx, 2);
    GuestFrame frame(ctx, 0x90u);
    const u32 allocator = frame.at(0u), entry = frame.at(0xCu), filler = frame.at(0x20u), copy = frame.at(0x40u);
    const u32 offset = slot * 12u;
    const u32 elements = word(rt, call(rt, ctx, 0x089F9BFCu)) + offset;
    put(rt, frame.at(0x30u), 0xFFFFFFFFu);
    put_float(rt, filler, 1.0f);
    put_float(rt, filler + 0xCu, 1.0f);
    put_float(rt, filler + 8u, 1.0f);
    put_float(rt, filler + 4u, 1.0f);
    const u32 end = word(rt, elements + 4u), begin = word(rt, elements);
    const u32 count = static_cast<u32>(signed_of(end - begin) >> 5);
    if (count >= 2u) {
        call(rt, ctx, 0x08C0DBBCu, {elements, begin + 0x20u, end, filler});
    } else {
        call(rt, ctx, 0x08C0E3B8u, {elements, end, 1u - count, filler});
    }

    const u32 table = word(rt, call(rt, ctx, 0x089F9BFCu));
    const u32 element = word(rt, table + offset);
    call(rt, ctx, 0x0896418Cu, {copy, record});
    put(rt, copy + 0x10u, word(rt, record + 0x10u));
    if (element != copy) {
        call(rt, ctx, 0x089641C4u, {element, copy});
        put(rt, element + 0x10u, word(rt, copy + 0x10u));
    }

    const u32 tree = call(rt, ctx, 0x089F9E54u);
    call(rt, ctx, 0x08B88F44u, {entry, name});
    put(rt, entry + 4u, slot);
    const u32 node = call(rt, ctx, 0x08C0DEF8u, {tree, entry});
    const u32 inserted = given_high(ctx) & 0xFFu;
    const u32 text = word(rt, entry);
    put(rt, frame.at(4u), node);
    put8(rt, frame.at(8u), inserted);
    give(ctx, 0x08D74FD0u);
    if (text - 0xCu != 0x08D74FD0u) {
        const s32 references = signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}));
        if (references <= 0) call(rt, ctx, 0x08B8542Cu, {text - 0xCu, allocator});
    }
}

// (vector, value): stores the value at +0xC. A value >= 0 selects a source vector to copy and, if one 32-byte entry
// results, applies the value to it and resets it to -1 (returns -1, else 1). A negative value resizes to one white entry.
void func_089FB25C(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    put(rt, vector + 0xCu, value);
    if (signed_of(value) >= 0) {
        const u32 found = call(rt, ctx, 0x089F9CA8u, {value});
        if (vector != found) call(rt, ctx, 0x08C0E654u, {vector, found});
        const u32 begin = word(rt, vector), end = word(rt, vector + 4u);
        if (signed_of(end - begin) >> 5 != 1) {
            give(ctx, 1u);
            return;
        }
        call(rt, ctx, 0x08A0B050u, {begin, word(rt, vector + 0xCu)});
        put(rt, vector + 0xCu, 0xFFFFFFFFu);
        give(ctx, 0xFFFFFFFFu);
    } else {
        const u32 end = word(rt, vector + 4u), begin = word(rt, vector);
        const u32 filler = frame.at(0u);
        const u32 count = static_cast<u32>(signed_of(end - begin) >> 5);
        give(ctx, 0xFFFFFFFFu);
        put_float(rt, filler, 1.0f);
        put(rt, filler + 0x10u, 0xFFFFFFFFu);
        put_float(rt, filler + 0xCu, 1.0f);
        put_float(rt, filler + 8u, 1.0f);
        put_float(rt, filler + 4u, 1.0f);
        if (count >= 2u) {
            call(rt, ctx, 0x08C0DBBCu, {vector, begin + 0x20u, end, filler});
        } else {
            call(rt, ctx, 0x08C0E3B8u, {vector, end, 1u - count, filler});
        }
        call(rt, ctx, 0x08A0B050u, {word(rt, vector), word(rt, vector + 0xCu)});
    }
}

// (size): resizes the vector of 12-byte elements of 0x089F9BFC to `size`, destroys the temporary the resize filled and
// empties the registry's tree. Returns the tree's header node.
void func_089FB3A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 size = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 container = call(rt, ctx, 0x089F9BFCu, {size});
    const u32 filler = frame.at(4u);
    put(rt, filler, 0u);
    put(rt, filler + 4u, 0u);
    put(rt, filler + 8u, 0u);
    const u32 end = word(rt, container + 4u), begin = word(rt, container);
    const u32 current = static_cast<u32>(signed_of(end - begin) / 12);
    if (size < current) {
        call(rt, ctx, 0x08C0EBC0u, {container, begin + size * 12u, end, filler});
    } else {
        call(rt, ctx, 0x08C0E874u, {container, end, size - current, filler});
    }
    call(rt, ctx, 0x08BE5888u, {word(rt, filler), word(rt, filler + 4u), frame.at(0u)});
    const u32 block = word(rt, filler);
    if (block != 0u) call(rt, ctx, guest::free, {block});
    const u32 tree = call(rt, ctx, 0x089F9E54u);
    call(rt, ctx, 0x08C0DD50u, {tree, word(rt, tree + 8u)});
    put(rt, tree + 0x10u, tree + 4u);
    put(rt, tree + 0x14u, 0u);
    put(rt, tree + 0xCu, tree + 4u);
    put(rt, tree + 8u, 0u);
    give(ctx, tree + 4u);
}

// (initialize, priority): static initialiser, run for (1, 0xFFFF). Registers one class and one entry under it.
void func_089FC944(Runtime &rt, AllegrexContext &ctx) {
    const u32 initialize = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    give(ctx, 1u);
    if (initialize != 1u) return;
    give(ctx, 0xFFFFu);
    if (priority != 0xFFFFu) return;
    call(rt, ctx, 0x08A92114u, {0x08CF5B74u, 0x08CA8720u, 0x6Cu, 0x089FC8D0u, 0x089FD2B4u, 0x089FC8F4u});
    call(rt, ctx, 0x0897D534u, {0x08CF5B64u, 0x08CA8720u, 0x089FD478u, 0x089FD434u});
    register_constant_080(rt, ctx, 0x08C0ECD0u, 0x08CF5B90u, 0x08CA8730u, frame.at(0u), 0x08CF5B64u, 0x08C8DAFCu);
}

// (initialize, priority): static initialiser, run for (1, 0xFFFF). Registers one class and two entries under it.
void func_089FE61C(Runtime &rt, AllegrexContext &ctx) {
    const u32 initialize = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    give(ctx, 1u);
    if (initialize != 1u) return;
    give(ctx, 0xFFFFu);
    if (priority != 0xFFFFu) return;
    call(rt, ctx, 0x08A92114u, {0x08CF5BF4u, 0x08CA88BCu, 0x140u, 0x089FE428u, 0x089FEAD8u, 0x089FE44Cu});
    call(rt, ctx, 0x0897D534u, {0x08CF5BE4u, 0x08CA88BCu, 0x089FEC9Cu, 0x089FEC58u});
    register_constant_080(rt, ctx, 0x08C0EE7Cu, 0x08CF5C20u, 0x08CA88C4u, frame.at(8u), 0x08CF5BE4u, 0x08C8DB44u);
    register_constant_080(rt, ctx, 0x08C0EE7Cu, 0x08CF5C10u, 0x08CA88D0u, frame.at(0u), 0x08CF5BE4u, 0x08C8DB3Cu);
}

// (initialize, priority): static initialiser, run for (1, 0xFFFF). Registers one class and three entries under it.
void func_089FF260(Runtime &rt, AllegrexContext &ctx) {
    const u32 initialize = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    give(ctx, 1u);
    if (initialize != 1u) return;
    give(ctx, 0xFFFFu);
    if (priority != 0xFFFFu) return;
    call(rt, ctx, 0x08A92114u, {0x08CF5C5Cu, 0x08CA89B0u, 0x9Cu, 0x089FF13Cu, 0x08A001C8u, 0x089FF160u});
    call(rt, ctx, 0x0897D534u, {0x08CF5C4Cu, 0x08CA89B0u, 0x089FFFF0u, 0x089FFFACu});
    register_constant_080(rt, ctx, 0x08C0EF64u, 0x08CF5C98u, 0x08CA89C0u, frame.at(0x10u), 0x08CF5C4Cu, 0x08C8DB6Cu);
    register_constant_080(rt, ctx, 0x08C0EF64u, 0x08CF5C88u, 0x08CA89CCu, frame.at(8u), 0x08CF5C4Cu, 0x08C8DB64u);
    register_constant_080(rt, ctx, 0x08C0EF64u, 0x08CF5C78u, 0x08CA89D8u, frame.at(0u), 0x08CF5C4Cu, 0x08C8DB5Cu);
}

} // namespace st_089F84C4
} // namespace gt::game

GT_DECOMP(0x089F84C4u, gt::game::st_089F84C4::func_089F84C4, gt::ReturnKind::Word);
GT_DECOMP(0x089F8D94u, gt::game::st_089F84C4::func_089F8D94, gt::ReturnKind::Word);
GT_DECOMP(0x089F8E98u, gt::game::st_089F84C4::func_089F8E98, gt::ReturnKind::Word);
GT_DECOMP(0x089F9234u, gt::game::st_089F84C4::func_089F9234, gt::ReturnKind::Word);
GT_DECOMP(0x089F967Cu, gt::game::st_089F84C4::func_089F967C, gt::ReturnKind::Word);
GT_DECOMP(0x089F9ED4u, gt::game::st_089F84C4::func_089F9ED4, gt::ReturnKind::Word);
GT_DECOMP(0x089FAFD4u, gt::game::st_089F84C4::func_089FAFD4, gt::ReturnKind::Word);
GT_DECOMP(0x089FB25Cu, gt::game::st_089F84C4::func_089FB25C, gt::ReturnKind::Word);
GT_DECOMP(0x089FB3A4u, gt::game::st_089F84C4::func_089FB3A4, gt::ReturnKind::Word);
GT_DECOMP(0x089FC944u, gt::game::st_089F84C4::func_089FC944, gt::ReturnKind::Word);
GT_DECOMP(0x089FE61Cu, gt::game::st_089F84C4::func_089FE61C, gt::ReturnKind::Word);
GT_DECOMP(0x089FF260u, gt::game::st_089F84C4::func_089FF260, gt::ReturnKind::Word);
