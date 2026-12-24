// Structured rewrites of functions from 08970B80 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08970B80 {

using namespace gt::game::structured;

namespace {

// Builds the stream reader descriptor: its type, the static empty name (0x08D74FD0 + 0xC), no limit, and where the value goes.
static void make_reader_r264(Runtime &rt, u32 reader, u32 type, u32 destination) {
    put(rt, reader + 4u, 0x08D74FDCu);
    put(rt, reader + 8u, 0xFFFFFFFFu);
    put(rt, reader + 0xCu, destination);
    put(rt, reader, type);
}

// Destroys a reader descriptor: drops its reference to the name unless it is the static empty string, and gives 0x08CCD990 as v0.
static void destroy_reader_r264(Runtime &rt, AllegrexContext &ctx, u32 reader, u32 scratch) {
    const u32 name = word(rt, reader + 4u);
    const u32 header = name - 0xCu;
    put(rt, reader, 0x08CCD990u);
    give(ctx, 0x08CCD990u);
    if (header == 0x08D74FD0u) return;
    const s32 uses = signed_of(call(rt, ctx, 0x08B60804u, {name - 4u, 0xFFFFFFFFu}));
    if (uses <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

// Reads a word from the stream (a1) through its vtable +8 reader and passes it to 0x08965DF8(object, 2, value); marks flag 0x20
// of object+0xE4, and the first time sets bits 4-7 of object+0xE0. Returns the flags word.
void func_08970B80(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 stream = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    if ((word(rt, object + 0xE4u) & 0x20u) == 0u) {
        put(rt, object + 0xE0u, with_bit_field(word(rt, object + 0xE0u), 0xFu, 4u, 4u));
    }
    const u32 table = word(rt, stream);
    const u32 reader = frame.at(0x8u);
    make_reader_r264(rt, reader, 0x08CCD978u, frame.at(0x4u));
    call_pointer(rt, ctx, word(rt, table + 8u), {stream, reader, table});
    destroy_reader_r264(rt, ctx, reader, frame.at(0u));
    call(rt, ctx, 0x08965DF8u, {object, 2u, word(rt, frame.at(0x4u))});
    const u32 flags = word(rt, object + 0xE4u) | 0x20u;
    put(rt, object + 0xE4u, flags);
    give(ctx, flags);
}

// Draws the object `self` when `count` (a1) is not negative: a rich path when `flags` (t0) is set, `self[0x118]` is non-zero
// and `self[0x152]` is 1, a table-driven path when the scale at +0x170/+0x174 is positive, else the plain draw with the
// second argument (t1) passed along. a2/a3 are forwarded to the draw helpers. v0 is the last call's.
void func_089C5FE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 arg2 = argument(ctx, 2);
    const u32 arg3 = argument(ctx, 3);
    const u32 flags = argument(ctx, 4);
    const u32 extra = argument(ctx, 5);
    GuestFrame frame(ctx, 0x100u);
    if (signed_of(count) < 0) return;
    if (flags == 0u || u8_at(rt, self + 0x118u) == 0u) {
        call(rt, ctx, 0x08B54FB8u, {2u});
        call(rt, ctx, 0x08B59838u);
        call(rt, ctx, 0x089A8B20u, {self});
        const float value = call_float(rt, ctx, 0x089A8BF4u, {self});
        call(rt, ctx, 0x08B53978u, {count, given(ctx), arg2, arg3, flags, extra}, {value});
        return;
    }
    if (s8_at(rt, self + 0x152u) == 1) {
        const u32 record = 0x08C8CC54u;
        put(rt, frame.at(0xCu), word(rt, record + 0xCu));
        put(rt, frame.at(8u), word(rt, record + 8u));
        put(rt, frame.at(4u), word(rt, record + 4u));
        put(rt, frame.at(0u), word(rt, record));
        const float value = call_float(rt, ctx, 0x089A8BF4u, {self});
        const u32 handle = call(rt, ctx, 0x08964254u, {self + 0x160u}, {value});
        call(rt, ctx, 0x08B58874u, {0x64u});
        call(rt, ctx, 0x08B57744u, {0u, 0xFF000000u});
        call(rt, ctx, 0x08B57750u, {3u, 1u});
        call(rt, ctx, 0x08B58874u, {0x65u});
        call(rt, ctx, 0x08B57820u, {0x65u, 0u, 0xFF000000u});
        call(rt, ctx, 0x08B57820u, {0x65u, 1u, 0xFF000000u});
        call(rt, ctx, 0x08B57820u, {0x65u, 4u, 0xFFFFFFFFu});
        call(rt, ctx, 0x08B57AB8u, {0x65u, 0xDu, frame.at(0u)});
        call(rt, ctx, 0x08B5730Cu, {1u, 1u, handle & 0xFF000000u});
        call(rt, ctx, 0x08B5730Cu, {1u, 4u, handle});
        call(rt, ctx, 0x08B572C8u, {1u, 0xBu}, {0.0f});
        call(rt, ctx, 0x08B58874u, {2u});
        call(rt, ctx, 0x089A8C40u, {self, 0u});
        call(rt, ctx, 0x089C5148u, {self, count, arg2, arg3, flags});
        call(rt, ctx, 0x08B54FB8u, {2u});
        call(rt, ctx, 0x08B57750u, {3u, 0u});
        call(rt, ctx, 0x08B54FB8u, {0x65u});
        call(rt, ctx, 0x08B54FB8u, {0x64u});
        return;
    }
    call(rt, ctx, 0x08B58874u, {2u});
    call(rt, ctx, 0x089A8C40u, {self, 0u});
    if (0.0f < float_at(rt, self + 0x170u) || 0.0f < float_at(rt, self + 0x174u)) {
        const u32 sink = call(rt, ctx, 0x08AFAA04u);
        call(rt, ctx, 0x08AFB4B4u, {frame.at(0u)});
        call(rt, ctx, 0x08AFAD8Cu, {frame.at(0u), 0x40u, 1u, 2u, 0u, 0u});
        call(rt, ctx, 0x08AFA5C0u, {frame.at(0u)});
        const u32 entry = call(rt, ctx, 0x08AFAA78u, {frame.at(0u), 0u});
        put_float(rt, entry + 0xCu, 1.0f);
        put_float(rt, entry + 8u, 1.0f);
        call(rt, ctx, 0x08B52578u, {entry});
        const u32 table = call_virtual(rt, ctx, frame.at(0u), 0x48u, {frame.at(0u), 0u, 0u, 0u, 0u});
        for (u32 i = 0u; i != 0x40u; ++i) put16(rt, table + 2u * i, 0xFFFFFFFFu);
        call(rt, ctx, 0x08B55B90u, {table + 2u * 0x40u, 0x40u, 0x40u, 0xFFFFFFFFu});
        call_virtual(rt, ctx, sink, 0x18u, {sink});
        call(rt, ctx, 0x08B57DE8u, {0xFFFFFFFFu});
        call(rt, ctx, 0x089C4810u, {self, word(rt, self + 0x184u)});
        call(rt, ctx, 0x08B55AACu, {2u, 0x8000u});
        call(rt, ctx, 0x089C5394u, {}, {0.0f, 0.0f, 100.0f, 100.0f, 0.0f, 0.0f, 64.0f, 1.0f});
        call(rt, ctx, 0x08AFB0F8u, {frame.at(0u)});
        call(rt, ctx, 0x08B54FB8u, {2u});
        return;
    }
    call(rt, ctx, 0x08B59838u);
    call(rt, ctx, 0x089A8B20u, {self});
    const float value = call_float(rt, ctx, 0x089A8BF4u, {self});
    call(rt, ctx, 0x08B53978u, {count, given(ctx), arg2, arg3, flags, extra}, {value});
    call(rt, ctx, 0x08B54FB8u, {2u});
}

// Destructor part like 0x089C69FC: stores the vtable 0x08CCD338, releases the member at this+0x240 through its first virtual
// unless it is the inline object at this+0x4D0, destroys this+0x208, calls 0x08978B04(this), then tail-calls
// 0x08A5BC54(this, 0x4D0, 4).
void func_089C6AB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 inline_member = self + 0x4D0u;
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CCD338u);
        const u32 member = self + 0x240u;
        if (member != 0u && member != inline_member) {
            const u32 object = word(rt, member);
            call_virtual(rt, ctx, object, 0u, {member});
        }
        call(rt, ctx, 0x08B22AF0u, {self + 0x208u});
        call(rt, ctx, 0x08978B04u, {self});
    }
    tail_call(ctx, 0x08A5BC54u, {self, 0x4D0u, 4u});
}

// Sets the object (a1) up from the settings (a0), the source (a2, width/height at +0x18/+0x1C) and an extra argument (a3):
// computes the rectangle in the frame, calls the virtual +0x110, copies flags, positions and the source pointer, then
// runs 0x089A932C, 0x089A8C24 and the virtual +0x114. Returns the last callee's v0.
void func_089E02C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 settings = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    const u32 extra = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    const float width = float_at(rt, source + 0x18u);
    const float height = float_at(rt, source + 0x1Cu);
    call(rt, ctx, 0x089A8B68u, {object});
    const float first = call_float(rt, ctx, 0x089A8B80u, {object});
    const float left = psp_mul(width, float_at(rt, settings + 0x1E8u));
    const float bottom = psp_mul(height, float_at(rt, settings + 0x1FCu));
    const float right = psp_mul(width, float_at(rt, settings + 0x1F8u));
    const float top = psp_mul(height, float_at(rt, settings + 0x1ECu));
    const u32 table = word(rt, object);
    put_float(rt, frame.at(0x10u), left);
    put_float(rt, frame.at(0x1Cu), bottom);
    put_float(rt, frame.at(0xCu), first);
    put_float(rt, frame.at(8u), first);
    put_float(rt, frame.at(0x14u), top);
    put_float(rt, frame.at(0x18u), right);
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    call_pointer(rt, ctx, word(rt, table + 0x110u), {object, extra, table});
    put8(rt, object + 0x118u, 1u);
    const u32 flags = word(rt, settings + 0x1B0u);
    put8(rt, object + 0x150u, bit_field(flags, 7u, 1u));
    put8(rt, object + 0x151u, bit_field(flags, 8u, 1u));
    put8(rt, object + 0x152u, bit_field(flags, 9u, 1u));
    call(rt, ctx, 0x089641C4u, {object + 0x160u, settings + 0x1C0u});
    put(rt, object + 0x170u, word(rt, settings + 0x1E0u));
    put(rt, object + 0x11Cu, source);
    put(rt, object + 0x174u, word(rt, settings + 0x1E4u));
    call(rt, ctx, 0x089A932Cu, {object, frame.at(0u), frame.at(0x10u)});
    call(rt, ctx, 0x089A8C24u, {object});
    call_virtual(rt, ctx, object, 0x114u, {object});
}

// self, object: runs object's virtual slot 8 with (object, &record, self+0x11C, vtable) where record is
// {0x08CCD9F0, empty string 0x08D74FD0+0xC, -1, self+0x11C}; then replaces the record's first word with
// 0x08CCD990 and releases the record's string (unless it is the empty one, when func_08B60804(text-4, -1) is not
// positive, func_08B8542C(rep, &record) frees it).
void func_08A0A398(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kEmpty = 0x08D74FD0u;
    const u32 self = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 record = frame.at(4u);
    put(rt, record, 0x08CCD9F0u);
    put(rt, frame.at(8u), kEmpty + 0xCu);
    put(rt, frame.at(0xCu), 0xFFFFFFFFu);
    put(rt, frame.at(0x10u), self + 0x11Cu);
    call_virtual(rt, ctx, object, 8u, {object, record, self + 0x11Cu, word(rt, object)});
    const u32 text = word(rt, frame.at(8u));
    put(rt, record, 0x08CCD990u);
    const u32 rep = text - 0xCu;
    if (rep == kEmpty) {
        give(ctx, 0x08CCD990u);
        return;
    }
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) > 0) {
        give(ctx, 0x08CCD990u);
        return;
    }
    call(rt, ctx, 0x08B8542Cu, {rep, frame.at(0u)});
    give(ctx, 0x08CCD990u);
}

// (out, a1, count, holder, source, offset): opens a block from 0x08ABC2B8(source) filled by 0x08ABC608; with count > 0
// stores virtual +0x54 of *holder's object into block+offset (and notifies 0x08ABBE30 when it changed), else makes a float
// object from that slot and assigns it to `out`.
void func_08A22CF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 holder = argument(ctx, 3);
    const u32 source = argument(ctx, 4);
    const u32 offset = argument(ctx, 5);
    GuestFrame frame(ctx, 0x40u);
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(8u), 0u);
    put(rt, frame.at(0xCu), 0u);
    put(rt, frame.at(0x10u), 0u);
    put(rt, frame.at(0x14u), 0u);
    const u32 handle = call(rt, ctx, 0x08ABC2B8u, {source});
    if (handle == 0u) return;
    const u32 block = frame.at(4u);
    if (call(rt, ctx, 0x08ABC608u, {handle, block}) == 0u) return;
    const u32 slot = block + offset;
    if (count > 0) {
        const u32 object = word(rt, holder);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAAA48u});
        const u32 table = word(rt, object);
        const u32 method = word(rt, table + 0x54u);
        give(ctx, table);
        const float answer = call_float(rt, ctx, method, {object});
        if (answer == float_at(rt, slot)) return;
        put_float(rt, slot, answer);
        call(rt, ctx, 0x08ABBE30u, {handle, block});
        return;
    }
    const u32 result = frame.at(0u);
    call(rt, ctx, guest::new_float_object, {result}, {float_at(rt, slot)});
    if (out != result) call(rt, ctx, guest::holder_reset, {out, word(rt, result)});
    call(rt, ctx, guest::holder_destroy, {result});
}

} // namespace st_08970B80
} // namespace gt::game

GT_DECOMP(0x08970B80u, gt::game::st_08970B80::func_08970B80, gt::ReturnKind::Word);
GT_DECOMP(0x089C5FE0u, gt::game::st_08970B80::func_089C5FE0, gt::ReturnKind::Word);
GT_DECOMP(0x089C6AB4u, gt::game::st_08970B80::func_089C6AB4, gt::ReturnKind::Word);
GT_DECOMP(0x089E02C4u, gt::game::st_08970B80::func_089E02C4, gt::ReturnKind::Word);
GT_DECOMP(0x08A0A398u, gt::game::st_08970B80::func_08A0A398, gt::ReturnKind::Word);
GT_DECOMP(0x08A22CF0u, gt::game::st_08970B80::func_08A22CF0, gt::ReturnKind::Word);
