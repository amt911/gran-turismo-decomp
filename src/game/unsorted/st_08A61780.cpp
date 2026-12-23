// Structured rewrites of functions from 08A61780 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A61780 {

using namespace gt::game::structured;

namespace {

// The callee-saved registers as the original holds them across its calls (some callees spill them and a later read finds
// them on the dead stack); the caller's values are restored on exit.
struct KeptRegisters_r20 {
    AllegrexContext &ctx;
    u32 before[8];
    explicit KeptRegisters_r20(AllegrexContext &context) : ctx(context) {
        for (unsigned i = 0u; i < 8u; ++i) before[i] = ctx.gpr[16u + i];
    }
    ~KeptRegisters_r20() {
        for (unsigned i = 0u; i < 8u; ++i) ctx.gpr[16u + i] = before[i];
    }
    KeptRegisters_r20(const KeptRegisters_r20 &) = delete;
    KeptRegisters_r20 &operator=(const KeptRegisters_r20 &) = delete;
    void saved(unsigned n, u32 value) { ctx.gpr[16u + n] = value; }  // $s0 + n
};

// Drops one reference on the text whose header is 0xC bytes before `data`; the shared empty string (0x08D74FD0) is never
// counted. v0 is the empty string's header address when nothing was called.
static void release_text_r20(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    constexpr u32 kEmptyString = 0x08D74FD0u;
    const u32 header = data - 0xCu;
    give(ctx, kEmptyString);
    if (header == kEmptyString) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

// Constructs the base at self+8 from `other`, then tail-calls 0x08AA6404(other, self+0x14) to read the member there.
void func_08A61780(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 other = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        Saved prologue(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        KeptRegisters_r20 kept(ctx);
        kept.saved(0, other);
        kept.saved(1, self);
        call(rt, ctx, 0x08A75F54u, {self + 0x8u, other});
    }
    tail_call(ctx, 0x08AA6404u, {other, self + 0x14u});
}

// The same as 0x08A61780: constructs the base at self+8 from `other`, then tail-calls 0x08AA6404(other, self+0x14).
void func_08A617C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 other = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        Saved prologue(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        KeptRegisters_r20 kept(ctx);
        kept.saved(0, other);
        kept.saved(1, self);
        call(rt, ctx, 0x08A75F54u, {self + 0x8u, other});
    }
    tail_call(ctx, 0x08AA6404u, {other, self + 0x14u});
}

// Reads `self` (and its member at +8) from the stream, then the text member at +0x14 and, when the stream version at
// stream+0x28 is 10 or more, the text member at +0x18.
void func_08A625E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 stream = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    Saved prologue(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u}, {21u, 0x24u}, {31u, 0x28u}});
    KeptRegisters_r20 kept(ctx);
    const u32 text = frame.at(0xCu);
    kept.saved(1, self + 0x14u);
    kept.saved(2, stream);
    kept.saved(3, self + 0x18u);
    kept.saved(4, text);
    call(rt, ctx, 0x08A75F54u, {self + 8u, stream});
    kept.saved(5, 0x08D74FD0u);
    put(rt, text, 0x08D74FD0u + 0xCu);
    const u32 first = frame.at(8u);
    kept.saved(0, first);
    call(rt, ctx, 0x08AA69A0u, {stream, text});
    call(rt, ctx, 0x08A69654u, {first, text});
    call(rt, ctx, 0x08A6A23Cu, {self + 0x14u, first});
    call(rt, ctx, 0x08A69D68u, {first});
    const u32 second = frame.at(4u);
    kept.saved(0, second);
    if (s32_at(rt, stream + 0x28u) >= 10) {
        call(rt, ctx, 0x08AA69A0u, {stream, text});
        call(rt, ctx, 0x08A69654u, {second, text});
        call(rt, ctx, 0x08A6A23Cu, {self + 0x18u, second});
        call(rt, ctx, 0x08A69D68u, {second});
    }
    const u32 data = word(rt, text);
    kept.saved(0, data - 0xCu);
    release_text_r20(rt, ctx, data, frame.at(0u));
}

// Destructor of self: sets vtable 0x08CCB980, destroys the elements of the vector at +0x24 from the end down (virtual
// +0xC then +4 on each), releases the objects at +0x3C, +0x54 and +0x4C, frees the vector storage, releases +0x1C and
// calls 0x08A780B0(self).
void func_08A63A6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    Saved prologue(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {31u, 0x1Cu}});
    KeptRegisters_r20 kept(ctx);
    const u32 vector = self + 0x24u;
    kept.saved(1, vector);
    kept.saved(2, self);
    put(rt, self, 0x08CCB980u);
    for (;;) {
        const u32 end = word(rt, vector + 4u);
        const u32 remaining = static_cast<u32>(signed_of(end - word(rt, self + 0x24u)) >> 2);
        give_pair(ctx, remaining, end);
        if (remaining == 0u) break;
        const u32 element = word(rt, end - 4u);
        kept.saved(0, element);
        const u32 table = word(rt, element);
        const u32 destroy = word(rt, table + 0xCu);
        give_pair(ctx, table, destroy);
        // The loop test leaves self in a1; the second virtual gets a1 as the first one left it.
        const u32 left = call_full(rt, ctx, destroy, {element, self}).a1;
        const u32 second_table = word(rt, element);
        const u32 release = word(rt, second_table + 4u);
        give_pair(ctx, second_table, release);
        call_full(rt, ctx, release, {element, left});
        put(rt, vector + 4u, word(rt, vector + 4u) - 4u);
    }
    call(rt, ctx, 0x08A72B94u, {word(rt, self + 0x3Cu), self});
    call(rt, ctx, guest::holder_destroy, {self + 0x54u});
    call(rt, ctx, guest::holder_destroy, {self + 0x4Cu});
    call(rt, ctx, 0x08C1FBC4u, {word(rt, self + 0x24u), word(rt, vector + 4u), frame.at(0u)});
    const u32 base = word(rt, self + 0x24u);
    const u32 capacity = static_cast<u32>(signed_of(word(rt, vector + 8u) - base) >> 2);
    give(ctx, capacity);
    if (base != 0u) call(rt, ctx, 0x08A5BC54u, {base, capacity * 4u, 4u});
    const u32 buffer = word(rt, self + 0x1Cu);
    if (buffer != 0u) call(rt, ctx, guest::object_release_weak, {buffer});
    call(rt, ctx, 0x08A780B0u, {self});
}

// Reads a text from the source in *a2 (virtual +0xC into a text slot) and, when it is non-empty, stores its first byte
// at offset a1 of the text at self+0x14, making either text unique with 0x08B88FF8 first; releases the read text.
void func_08A6FD00(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 offset = argument(ctx, 1);
    const u32 holder = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    Saved prologue(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {31u, 0x20u}});
    KeptRegisters_r20 kept(ctx);
    const u32 text_slot = frame.at(4u);
    const u32 source = word(rt, holder);
    kept.saved(0, source);
    kept.saved(1, self);
    kept.saved(2, offset);
    if (source == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB06B8u});
    kept.saved(3, text_slot);
    call_virtual(rt, ctx, source, 0xCu, {text_slot, source});
    u32 text = word(rt, text_slot);
    if (word(rt, text - 0xCu) != 0u) {
        u32 table = word(rt, self + 0x14u);
        u32 left = self + 0x14u;
        if (s32_at(rt, table - 4u) >= 0) {
            left = call_full(rt, ctx, 0x08B88FF8u, {self + 0x14u, self + 0x14u}).a1;
            table = word(rt, self + 0x14u);
            text = word(rt, text_slot);
        }
        const u32 target = table + offset;
        kept.saved(0, target);
        if (s32_at(rt, text - 4u) >= 0) {
            call(rt, ctx, 0x08B88FF8u, {text_slot, left});
            text = word(rt, text_slot);
        }
        put8(rt, target, static_cast<u32>(s8_at(rt, text)));
        text = word(rt, text_slot);
    }
    kept.saved(0, text - 0xCu);
    release_text_r20(rt, ctx, text, frame.at(0u));
}

// (self, -, source): when word(source) is zero, releases the slot self+0x14 (holder_reset with 0, unless source is that
// slot). Otherwise, if the child at self+0x14 answers virtual +0x28 non-zero, tail-calls its virtual +0x64(child, source);
// else resets the slot with word(source) unless source is that slot.
void func_08A74758(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 2);
    const u32 slot = self + 0x14u;
    const u32 value = word(rt, source);
    give(ctx, value);
    u32 target = 0u, first = 0u, second = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        Saved prologue(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        KeptRegisters_r20 kept(ctx);
        kept.saved(0, self);
        kept.saved(1, source);
        bool answered = false;
        if (value != 0u) {
            const u32 child = word(rt, slot);
            if (child != 0u) answered = call_virtual(rt, ctx, child, 0x28u, {child}) != 0u;
        }
        if (answered) {
            const u32 object = word(rt, slot);
            kept.saved(0, object);
            if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB0C20u});
            const u32 table = word(rt, object);
            give(ctx, table);
            target = word(rt, table + 0x64u);
            first = object;
            second = source;
        } else if (source != slot) {
            target = guest::holder_reset;
            first = slot;
            second = value != 0u ? word(rt, source) : 0u;
        }
    }
    if (target != 0u) tail_call(ctx, target, {first, second});
}

} // namespace st_08A61780
} // namespace gt::game

GT_DECOMP(0x08A61780u, gt::game::st_08A61780::func_08A61780, gt::ReturnKind::Word);
GT_DECOMP(0x08A617C4u, gt::game::st_08A61780::func_08A617C4, gt::ReturnKind::Word);
GT_DECOMP(0x08A625E8u, gt::game::st_08A61780::func_08A625E8, gt::ReturnKind::Void);
GT_DECOMP(0x08A63A6Cu, gt::game::st_08A61780::func_08A63A6C, gt::ReturnKind::Word);
GT_DECOMP(0x08A6FD00u, gt::game::st_08A61780::func_08A6FD00, gt::ReturnKind::Word);
GT_DECOMP(0x08A74758u, gt::game::st_08A61780::func_08A74758, gt::ReturnKind::Word);
