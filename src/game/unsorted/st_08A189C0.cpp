// Structured rewrites of functions from 08A189C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A189C0 {

using namespace gt::game::structured;

namespace {

// Drops one reference of a copy-on-write string (its header sits 0xC below the text); the shared empty one is left alone.
static void release_string_793(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

// Compares the string at self+4 with two literals: the first ends it at once; the second builds a value on the stream `other`
// and flags the object of self->+0xC; any other name looks up a new object for self->+0xC and offers it the stream's items.
void func_08A189C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 other = argument(ctx, 1);
    GuestFrame frame(ctx, 0x70u);
    const u32 source = self + 4u;
    const u32 empty_text = 0x08D74FD0u + 0xCu;

    call(rt, ctx, 0x08B88F44u, {frame.at(0x24u), source});
    call(rt, ctx, 0x08B85EB8u, {frame.at(0x10u), 0x08CA9C48u, frame.at(9u)});
    s32 difference;
    {
        const u32 name = word(rt, frame.at(0x24u));
        const u32 literal = word(rt, frame.at(0x10u));
        const u32 name_length = word(rt, name - 0xCu);
        put(rt, frame.at(0x2Cu), name_length);
        const u32 literal_length = word(rt, literal - 0xCu);
        put(rt, frame.at(0x28u), literal_length);
        const u32 shorter = literal_length < name_length ? frame.at(0x28u) : frame.at(0x2Cu);
        difference = signed_of(call(rt, ctx, guest::memcmp, {name, literal, word(rt, shorter)}));
        if (difference == 0) difference = signed_of(name_length - literal_length);
        release_string_793(rt, ctx, literal, frame.at(8u));
    }
    release_string_793(rt, ctx, word(rt, frame.at(0x24u)), frame.at(7u));
    if (difference == 0) return;

    call(rt, ctx, 0x08B88F44u, {frame.at(0x20u), source});
    call(rt, ctx, 0x08B85EB8u, {frame.at(0xCu), 0x08CA9C4Cu, frame.at(6u)});
    {
        const u32 name = word(rt, frame.at(0x20u));
        const u32 literal = word(rt, frame.at(0xCu));
        const u32 name_length = word(rt, name - 0xCu);
        put(rt, frame.at(0x28u), name_length);
        const u32 literal_length = word(rt, literal - 0xCu);
        const u32 shorter = literal_length < name_length ? frame.at(0x2Cu) : frame.at(0x28u);
        put(rt, frame.at(0x2Cu), literal_length);
        difference = signed_of(call(rt, ctx, guest::memcmp, {name, literal, word(rt, shorter)}));
        if (difference == 0) difference = signed_of(name_length - literal_length);
        release_string_793(rt, ctx, literal, frame.at(5u));
    }
    release_string_793(rt, ctx, word(rt, frame.at(0x20u)), frame.at(4u));

    const u32 item = frame.at(0x34u);
    if (difference == 0) {
        const u32 text = frame.at(0x30u);
        put(rt, text, empty_text);
        call(rt, ctx, 0x08987A74u, {other, text});
        if (call(rt, ctx, 0x08987A74u, {other, text}) == 0x102u) {
            call(rt, ctx, 0x08AA4748u, {item, other + 4u});
            call(rt, ctx, 0x08BEED1Cu, {item, 0x08CA9C58u, 1u});
            call(rt, ctx, 0x08B89054u, {item, text});
            call(rt, ctx, 0x08BEED1Cu, {item, 0x08CA9C5Cu, 8u});
            if (call(rt, ctx, 0x089C9CE4u, {item, word(rt, self + 0xCu)}) != 0u) {
                const u32 object = word(rt, word(rt, self + 0xCu));
                if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA9C68u});
                put(rt, object + 0x60u, word(rt, object + 0x60u) | 0x10u);
            }
            call(rt, ctx, 0x0898682Cu, {other, 1u});
            release_string_793(rt, ctx, word(rt, item), frame.at(3u));
        }
        release_string_793(rt, ctx, word(rt, text), frame.at(2u));
        return;
    }

    put(rt, item, empty_text);
    call(rt, ctx, 0x08987A74u, {other, item});
    const u32 target = word(rt, self + 0xCu);
    call(rt, ctx, 0x089C9C34u, {frame.at(0x18u)});
    const u32 key = word(rt, frame.at(0x18u));
    if (key == 0u) call(rt, ctx, guest::null_object_check, {0x08CA9C70u});
    call(rt, ctx, 0x08B88F44u, {frame.at(0x14u), source});
    call(rt, ctx, 0x089C719Cu, {frame.at(0x1Cu), key, frame.at(0x14u)});
    if (target != frame.at(0x1Cu)) call(rt, ctx, guest::holder_reset, {target, word(rt, frame.at(0x1Cu))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0x1Cu)});
    release_string_793(rt, ctx, word(rt, frame.at(0x14u)), frame.at(1u));
    call(rt, ctx, guest::holder_destroy, {frame.at(0x18u)});

    const u32 holder = word(rt, self + 0xCu);
    const u32 object = word(rt, holder);
    give(ctx, holder);
    if (object != 0u) {
        call_virtual(rt, ctx, object, 0x128u, {object});
        for (;;) {
            const u32 code = call(rt, ctx, 0x08987A74u, {other, item});
            if (code == 0xFFFFFFFFu || code == 0x7Du) break;
            const u32 current = word(rt, word(rt, self + 0xCu));
            if (current == 0u) call(rt, ctx, guest::null_object_check, {0x08CA9C68u});
            const u32 listener = current + 0x38u;
            if (call_virtual(rt, ctx, listener, 8u, {listener, other, item}) == 0u) call(rt, ctx, 0x0898682Cu, {other, 0u});
        }
    }
    release_string_793(rt, ctx, word(rt, item), frame.at(0u));
}

// Hands the value at self+0x14 to the smart pointer `destination`, unless that is the member itself.
void func_08A18E28(Runtime &rt, AllegrexContext &ctx) {
    const u32 member = argument(ctx, 0) + 0x14u;
    const u32 destination = argument(ctx, 1);
    give(ctx, member);
    if (member != destination) tail_call(ctx, guest::holder_reset, {destination, word(rt, member)});
}

// Calls 0x08A19834 with (1, 0xFFFF).
void func_08A19A90(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A19834u, {1u, 0xFFFFu});
}

// Runs 0x0897D66C on the object when word +0x14 of what 0x08C18ECC returns is zero.
void func_08A19EE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 state = call(rt, ctx, 0x08C18ECCu, {self});
        if (word(rt, state + 0x14u) != 0u) return;
    }
    tail_call(ctx, 0x0897D66Cu, {self});
}

// Calls 0x08A4D300 on the object held by the global at 0x08CF68E8.
void func_08A1AA18(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08A4D300u, {word(rt, 0x08CF68E8u)});
}

// Stores `value` at self+0x64 while holding the lock at self+0x68.
void func_08A1AA24(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 lock = self + 0x68u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, guest::heap_lock, {lock});
        put(rt, self + 0x64u, value);
    }
    tail_call(ctx, guest::heap_unlock, {lock});
}

// Calls 0x08A1B3D4 with (1, 0xFFFF).
void func_08A1B424(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A1B3D4u, {1u, 0xFFFFu});
}

// Calls 0x08A1BCC4 on the object held by the global at 0x08CF6428.
void func_08A1BE64(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08A1BCC4u, {word(rt, 0x08CF6428u)});
}

// Classifies the state of 0x08B2D2B4: 0 gives 2, other than 1 gives -1; for 1 the state of 0x08B2D2C0 decides:
// 1 gives 0, 5 or 0 gives 1, anything else -2.
void func_08A1C11C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 state = call(rt, ctx, 0x08B2D2B4u);
    s32 result;
    if (state == 0u) {
        result = 2;
    } else if (state != 1u) {
        result = -1;
    } else {
        const u32 detail = call(rt, ctx, 0x08B2D2C0u);
        if (detail == 1u) {
            result = 0;
        } else if (detail == 5u || detail == 0u) {
            result = 1;
        } else {
            result = -2;
        }
    }
    give(ctx, static_cast<u32>(result));
}

// Calls 0x08A1C184 with (1, 0xFFFF).
void func_08A1C1D4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A1C184u, {1u, 0xFFFFu});
}

// Calls 0x08A1C5CC on the object held by the global at 0x08CF6444.
void func_08A1C6F8(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08A1C5CCu, {word(rt, 0x08CF6444u)});
}

// Calls 0x08A1CD60 with (1, 0xFFFF).
void func_08A1CDB0(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A1CD60u, {1u, 0xFFFFu});
}

} // namespace st_08A189C0
} // namespace gt::game

GT_DECOMP(0x08A189C0u, gt::game::st_08A189C0::func_08A189C0, gt::ReturnKind::Word);
GT_DECOMP(0x08A18E28u, gt::game::st_08A189C0::func_08A18E28, gt::ReturnKind::Word);
GT_DECOMP(0x08A19A90u, gt::game::st_08A189C0::func_08A19A90, gt::ReturnKind::Word);
GT_DECOMP(0x08A19EE4u, gt::game::st_08A189C0::func_08A19EE4, gt::ReturnKind::Word);
GT_DECOMP(0x08A1AA18u, gt::game::st_08A189C0::func_08A1AA18, gt::ReturnKind::Word);
GT_DECOMP(0x08A1AA24u, gt::game::st_08A189C0::func_08A1AA24, gt::ReturnKind::Word);
GT_DECOMP(0x08A1B424u, gt::game::st_08A189C0::func_08A1B424, gt::ReturnKind::Word);
GT_DECOMP(0x08A1BE64u, gt::game::st_08A189C0::func_08A1BE64, gt::ReturnKind::Word);
GT_DECOMP(0x08A1C11Cu, gt::game::st_08A189C0::func_08A1C11C, gt::ReturnKind::Word);
GT_DECOMP(0x08A1C1D4u, gt::game::st_08A189C0::func_08A1C1D4, gt::ReturnKind::Word);
GT_DECOMP(0x08A1C6F8u, gt::game::st_08A189C0::func_08A1C6F8, gt::ReturnKind::Word);
GT_DECOMP(0x08A1CDB0u, gt::game::st_08A189C0::func_08A1CDB0, gt::ReturnKind::Word);
