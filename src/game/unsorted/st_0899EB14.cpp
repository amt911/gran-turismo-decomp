// Structured rewrites of functions from 0899EB14 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0899EB14 {

using namespace gt::game::structured;

namespace {

// The object a script call acts on, returned through the holder in `holder`; a null one is reported.
static u32 bound_object_064(Runtime &rt, AllegrexContext &ctx, u32 holder) {
    call(rt, ctx, 0x0899DD60u, {holder});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA496Cu});
    return object;
}
// The number held by the script argument at `arguments` (virtual +0x54 of that object).
static float argument_float_064(Runtime &rt, AllegrexContext &ctx, u32 arguments) {
    const u32 value = word(rt, arguments);
    if (value == 0u) call(rt, ctx, guest::null_object_check, {0x08CA485Cu});
    const u32 table = word(rt, value);
    const u32 method = word(rt, table + 0x54u);
    give_pair(ctx, method, table);
    return call_float(rt, ctx, method, {value});
}
// Makes a float object in `holder`, stores it in the holder `out` and drops the temporary reference.
static void return_float_064(Runtime &rt, AllegrexContext &ctx, u32 out, u32 holder, float number) {
    call(rt, ctx, guest::new_float_object, {holder}, {number});
    if (out != holder) call(rt, ctx, guest::holder_reset, {out, word(rt, holder)});
    call(rt, ctx, guest::holder_destroy, {holder});
}
// Releases the string of a stream reader record (its text at +4) after the stream has filled the value.
static void release_reader_064(Runtime &rt, AllegrexContext &ctx, u32 reader, u32 scratch) {
    const u32 text = word(rt, reader + 4u);
    const u32 header = text - 0xCu;
    put(rt, reader, 0x08CCD990u);
    give(ctx, 0x08CCD990u);
    if (header != 0x08D74FD0u && signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, scratch});
    }
}
// Fills a stream reader record: its tag, an empty string and where the value goes.
static void prepare_reader_064(Runtime &rt, u32 reader, u32 tag, u32 destination) {
    put(rt, reader + 4u, 0x08D74FDCu);
    put(rt, reader + 8u, 0xFFFFFFFFu);
    put(rt, reader, tag);
    put(rt, reader + 0xCu, destination);
}
// The constructor shared by the two identical copies at 0x089A1CD0 and 0x089A1DA4.
static void construct_object_064(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 record = self + 0xA8u;
    const u32 name = 0x08CCE6E0u;
    GuestFrame frame(ctx, 0x50u);
    call(rt, ctx, 0x089D8E2Cu, {self});
    put(rt, self, 0x08CCB3F0u);
    put(rt, self + 0x38u, 0x08CCB5DCu);
    put(rt, record, 0u);
    put(rt, record + 4u, 0u);
    put(rt, record + 8u, 0u);
    const u32 block = call(rt, ctx, 0x08A5BC20u, {0u, 4u});
    put(rt, record, block);
    put(rt, record + 4u, block);
    put(rt, record + 8u, block);
    call(rt, ctx, 0x089D76A8u, {frame.at(4u)});
    put(rt, frame.at(4u), name);
    put(rt, frame.at(0x24u), 0u);
    put(rt, frame.at(0x28u), 0u);
    call(rt, ctx, 0x08BE6D44u, {block, 0u, frame.at(4u), frame.at(0u)});
    put(rt, frame.at(4u), name);
    call(rt, ctx, 0x089D6684u, {frame.at(4u)});
    const u32 start = word(rt, record);
    put(rt, record + 4u, start);
    put(rt, self + 0xB4u, 0u);
    give(ctx, start);
}

} // namespace

// Script property (out, -, mode, args): mode 0 returns what 0x0899D100 reads from the bound object as a float object in
// `out`; mode 1 passes the number in `args` to 0x0899D108.
void func_0899EB14(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 mode = argument(ctx, 2);
    const u32 arguments = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (mode == 0u) {
        const u32 object = bound_object_064(rt, ctx, frame.at(4u));
        const float number = call_float(rt, ctx, 0x0899D100u, {object});
        return_float_064(rt, ctx, out, frame.at(0u), number);
        call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
        return;
    }
    give(ctx, 1u);
    if (mode != 1u) return;
    const u32 object = bound_object_064(rt, ctx, frame.at(4u));
    const float number = argument_float_064(rt, ctx, arguments);
    call(rt, ctx, 0x0899D108u, {object}, {number});
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
}

// Script property (out, -, mode, args) over the float at +0x130 of the bound object: mode 0 reads it, mode 1 writes it.
void func_0899EF08(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 mode = argument(ctx, 2);
    const u32 arguments = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (mode == 0u) {
        const u32 object = bound_object_064(rt, ctx, frame.at(4u));
        return_float_064(rt, ctx, out, frame.at(8u), float_at(rt, object + 0x130u));
        call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
        return;
    }
    give(ctx, 1u);
    if (mode != 1u) return;
    const u32 object = bound_object_064(rt, ctx, frame.at(0u));
    const float number = argument_float_064(rt, ctx, arguments);
    put_float(rt, object + 0x130u, number);
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Script property (out, -, mode, args): mode 0 returns what 0x0899D164 reads from the bound object as a float object in
// `out`; mode 1 passes the number in `args` to 0x0899D16C.
void func_0899F2D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 mode = argument(ctx, 2);
    const u32 arguments = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (mode == 0u) {
        const u32 object = bound_object_064(rt, ctx, frame.at(4u));
        const float number = call_float(rt, ctx, 0x0899D164u, {object});
        return_float_064(rt, ctx, out, frame.at(0u), number);
        call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
        return;
    }
    give(ctx, 1u);
    if (mode != 1u) return;
    const u32 object = bound_object_064(rt, ctx, frame.at(4u));
    const float number = argument_float_064(rt, ctx, arguments);
    call(rt, ctx, 0x0899D16Cu, {object}, {number});
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
}

// Script property (out, -, mode, args) over the float at +0x138 of the bound object: mode 0 reads it, mode 1 writes it.
void func_0899F3D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 mode = argument(ctx, 2);
    const u32 arguments = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (mode == 0u) {
        const u32 object = bound_object_064(rt, ctx, frame.at(4u));
        return_float_064(rt, ctx, out, frame.at(0u), float_at(rt, object + 0x138u));
        call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
        return;
    }
    give(ctx, 1u);
    if (mode != 1u) return;
    const u32 object = bound_object_064(rt, ctx, frame.at(4u));
    const float number = argument_float_064(rt, ctx, arguments);
    put_float(rt, object + 0x138u, number);
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
}

// Input step of a widget (self, context, event): the key at event+0x28 may toggle bit 4 of the flags at +0x13C, then
// 0x0896ED94 gets the event; if it declines, 0x0899D214 / 0x0899D174 get +0x134 plus the scaled +0x138 and 0x08A34DA8 is told.
void func_0899FED4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 context = argument(ctx, 1);
    const u32 event = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    const bool active = word(rt, self + 0x154u) != 0u;
    const u32 key = word(rt, event + 0x28u);
    if (active && key == 0xFF0Du) {
        const u32 flags = word(rt, self + 0x13Cu);
        if ((flags & 8u) != 0u) {
            put(rt, self + 0x13Cu, flags & ~0x10u);
            call(rt, ctx, 0x0899FD68u, {self});
        } else {
            call(rt, ctx, 0x0899FAB0u, {self});
        }
        give(ctx, 1u);
        return;
    }
    if (active && key == 0xFF1Bu) {
        const u32 flags = word(rt, self + 0x13Cu);
        if ((flags & 8u) != 0u) {
            put(rt, self + 0x13Cu, flags | 0x10u);
            call(rt, ctx, 0x0899FD68u, {self});
            give(ctx, 1u);
            return;
        }
    }
    if (call(rt, ctx, 0x0899D3D8u, {self, key}) != 0u || call(rt, ctx, 0x0899D48Cu, {self, key}) != 0u) {
        if (u8_at(rt, event + 0x3Cu) == 0u) {
            call(rt, ctx, 0x0899D108u, {self, context}, {float_at(rt, self + 0x120u)});
        }
    }
    const u32 handled = call(rt, ctx, 0x0896ED94u, {self, context, event});
    if (handled != 0u) {
        give(ctx, handled);
        return;
    }
    u32 flags = word(rt, self + 0x13Cu);
    if ((flags & 8u) == 0u && word(rt, self + 0x154u) != 0u) {
        give(ctx, 0u);
        return;
    }
    const float upper = call_float(rt, ctx, 0x0899D064u, {self});
    const float lower = call_float(rt, ctx, 0x0899D100u, {self});
    float span = upper - lower;
    if (span < 0.0f) span = -span;
    const float end = call_float(rt, ctx, 0x0899D144u, {self});
    const float start = call_float(rt, ctx, 0x0899D0A8u, {self});
    const float length = end - start;
    if (length == 0.0f) {
        give(ctx, bit_field(flags, 3u, 1u));
        return;
    }
    const float ratio = span / length;
    u32 moved = 0u;
    if (call(rt, ctx, 0x0899D3D8u, {self, key}) != 0u) {
        const float step = psp_mul(ratio, float_at(rt, self + 0x138u));
        moved = call(rt, ctx, 0x0899D214u, {self, key}, {float_at(rt, self + 0x134u) + step});
        flags = word(rt, self + 0x13Cu);
    } else if (call(rt, ctx, 0x0899D48Cu, {self, key}) != 0u) {
        const float step = psp_mul(ratio, float_at(rt, self + 0x138u));
        moved = call(rt, ctx, 0x0899D174u, {self, key}, {float_at(rt, self + 0x134u) + step});
        flags = word(rt, self + 0x13Cu);
    }
    if (moved == 0u) {
        give(ctx, bit_field(flags, 3u, 1u));
        return;
    }
    call(rt, ctx, 0x08A36C3Cu, {frame.at(0u)});
    const u32 player = word(rt, frame.at(0u));
    if (player == 0u) call(rt, ctx, guest::null_object_check, {0x08CA4A0Cu});
    call(rt, ctx, 0x08A34DA8u, {player, 0x08CA4A1Cu});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    give(ctx, 1u);
}

// Reads the float at self+0x128 from the stream in a1 and copies it to self+0x130.
void func_089A01F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 stream = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 table = word(rt, stream);
    prepare_reader_064(rt, frame.at(4u), 0x08CCD9F0u, self + 0x128u);
    call_virtual(rt, ctx, stream, 8u, {stream, frame.at(4u), self + 0x128u, table});
    release_reader_064(rt, ctx, frame.at(4u), frame.at(0u));
    put(rt, self + 0x130u, word(rt, self + 0x128u));
}

// Reads the float at self+0x124 from the stream in a1 and copies it to self+0x12C.
void func_089A02AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 stream = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 table = word(rt, stream);
    prepare_reader_064(rt, frame.at(4u), 0x08CCD9F0u, self + 0x124u);
    call_virtual(rt, ctx, stream, 8u, {stream, frame.at(4u), self + 0x124u, table});
    release_reader_064(rt, ctx, frame.at(4u), frame.at(0u));
    put(rt, self + 0x12Cu, word(rt, self + 0x124u));
}

// Reads a byte from the stream in a1 and gives it to 0x0899D5C0 for the object in a0.
void func_089A04A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 stream = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 table = word(rt, stream);
    prepare_reader_064(rt, frame.at(4u), 0x08CCD9C0u, frame.at(1u));
    call_virtual(rt, ctx, stream, 8u, {stream, frame.at(4u), table});
    release_reader_064(rt, ctx, frame.at(4u), frame.at(0u));
    call(rt, ctx, 0x0899D5C0u, {self, u8_at(rt, frame.at(1u))});
}

// Constructor of the object in a0: vtables at +0 and +0x38, an empty container at +0xA8 and a cleared word at +0xB4.
void func_089A1CD0(Runtime &rt, AllegrexContext &ctx) {
    construct_object_064(rt, ctx);
}

// Constructor of the object in a0, the same code as 0x089A1CD0.
void func_089A1DA4(Runtime &rt, AllegrexContext &ctx) {
    construct_object_064(rt, ctx);
}

// Reads a float from the stream in a1 and gives it to 0x089A0AB4 for the object in a0.
void func_089A2234(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 stream = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 table = word(rt, stream);
    prepare_reader_064(rt, frame.at(8u), 0x08CCD9F0u, frame.at(4u));
    call_virtual(rt, ctx, stream, 8u, {stream, frame.at(8u), table});
    release_reader_064(rt, ctx, frame.at(8u), frame.at(0u));
    call(rt, ctx, 0x089A0AB4u, {self}, {float_at(rt, frame.at(4u))});
}

// Event handler (self, a1, event): after 0x0896F1BC declines, event kinds 1 and 2 build an action and run it (virtual
// +0x108). Returns the first handler's result, or 2 when the action reports success, else 0.
void func_089A3744(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 context = argument(ctx, 1);
    const u32 event = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 handled = call(rt, ctx, 0x0896F1BCu, {self, context, event});
    if (handled != 0u) {
        give(ctx, handled);
        return;
    }
    const u32 kind = word(rt, event + 0x24u);
    if (kind != 1u && kind != 2u) {
        give(ctx, 0u);
        return;
    }
    const u32 found = call(rt, ctx, 0x089A3130u, {self});
    const u32 target = found != 0u ? found : self;
    call(rt, ctx, kind == 1u ? 0x08A11BF0u : 0x08A0BE48u, {frame.at(0u), context, target});
    const u32 action = word(rt, frame.at(0u));
    if (action == 0u) call(rt, ctx, guest::null_object_check, {kind == 1u ? 0x08CA4D34u : 0x08CA4D44u});
    const u32 result = call_virtual(rt, ctx, action, 0x108u, {action}) != 0u ? 2u : 0u;
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    give(ctx, result);
}

} // namespace st_0899EB14
} // namespace gt::game

GT_DECOMP(0x0899EB14u, gt::game::st_0899EB14::func_0899EB14, gt::ReturnKind::Word);
GT_DECOMP(0x0899EF08u, gt::game::st_0899EB14::func_0899EF08, gt::ReturnKind::Word);
GT_DECOMP(0x0899F2D4u, gt::game::st_0899EB14::func_0899F2D4, gt::ReturnKind::Word);
GT_DECOMP(0x0899F3D4u, gt::game::st_0899EB14::func_0899F3D4, gt::ReturnKind::Word);
GT_DECOMP(0x0899FED4u, gt::game::st_0899EB14::func_0899FED4, gt::ReturnKind::Word);
GT_DECOMP(0x089A01F8u, gt::game::st_0899EB14::func_089A01F8, gt::ReturnKind::Word);
GT_DECOMP(0x089A02ACu, gt::game::st_0899EB14::func_089A02AC, gt::ReturnKind::Word);
GT_DECOMP(0x089A04A0u, gt::game::st_0899EB14::func_089A04A0, gt::ReturnKind::Word);
GT_DECOMP(0x089A1CD0u, gt::game::st_0899EB14::func_089A1CD0, gt::ReturnKind::Word);
GT_DECOMP(0x089A1DA4u, gt::game::st_0899EB14::func_089A1DA4, gt::ReturnKind::Word);
GT_DECOMP(0x089A2234u, gt::game::st_0899EB14::func_089A2234, gt::ReturnKind::Word);
GT_DECOMP(0x089A3744u, gt::game::st_0899EB14::func_089A3744, gt::ReturnKind::Word);
