// 0x08813284 (a0 = screen object, a1 = mode, a2 = data descriptor): the screen's setup. It clears two pointer tables, asks
// 0x08969244 for the root of the widget tree named by the descriptor, then looks every widget up by name under its parent
// (name string made, smart pointer emptied, 0x08A7BFD0(parent, &out, &name), both released) and keeps the pointers in the
// object. Then it fills two vectors of 16 / 32-byte records from the descriptor's lists, hands the descriptor's title string
// to 0x0880DE48, computes four limits when the mode is 5 or more, resets the state bytes and positions four widgets. v0 = 1.
// Hand-written from `tools.disasm`, line by line.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace walls_e9 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u64 = std::uint64_t;

// A guest `jal`: v0 / v1 / f0 afterwards are the callee's.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

constexpr u32 kStringMake = 0x08A69B3Cu;     // (&string, chars)
constexpr u32 kStringDrop = 0x08A69D68u;     // (&string)
constexpr u32 kRefEmpty = 0x08969160u;       // (&ref)
constexpr u32 kRefDrop = 0x08A5B9ECu;        // (&ref)
constexpr u32 kFindChild = 0x08A7BFD0u;      // (parent, &ref, &name)
constexpr u32 kAssert = 0x08A5BB7Cu;         // (message)
constexpr u32 kAssertText = 0x08C986DCu;
constexpr u32 kFirstName = 0x08C988D0u;      // first of the widget name strings in .rodata
constexpr u32 kChildNames = 0x08C87D68u;     // table of ten row names
constexpr u32 kEmptyRep = 0x08D74FD0u;       // the shared empty string body
constexpr u32 kRefOut = 0x18Cu;              // the one smart pointer every lookup fills

struct Screen {
    Runtime &rt;
    AllegrexContext &ctx;
    u32 sp;
    u32 self;

    u32 call(u32 address, std::initializer_list<u32> arguments) { return call_full(rt, ctx, address, arguments).v0; }
    u32 get(u32 address) { return word(rt, address); }
    void set(u32 offset, u32 value) { put(rt, self + offset, value); }
    u32 field(u32 offset) { return get(self + offset); }

    void make(u32 slot, u32 chars) { call(kStringMake, {sp + slot, chars}); }
    void drop(u32 slot) { call(kStringDrop, {sp + slot}); }
    void empty_ref() { call(kRefEmpty, {sp + kRefOut}); }
    void look_up(u32 parent, u32 slot) { call(kFindChild, {parent, sp + kRefOut, sp + slot}); }
    // The pointer a lookup left, with the smart pointer released after it was read.
    u32 take_ref() {
        const u32 value = get(sp + kRefOut);
        call(kRefDrop, {sp + kRefOut});
        return value;
    }
    // make name, look it up under parent, release; `use(value)` runs between the two releases.
    template <class Use>
    u32 find_then(u32 parent, u32 chars, u32 slot, Use use) {
        make(slot, chars);
        empty_ref();
        look_up(parent, slot);
        const u32 value = take_ref();
        use(value);
        drop(slot);
        return value;
    }
    u32 find(u32 parent, u32 chars, u32 slot) {
        return find_then(parent, chars, slot, [](u32) {});
    }
    u32 find_into(u32 parent, u32 chars, u32 slot, u32 offset) {
        return find_then(parent, chars, slot, [this, offset](u32 value) { set(offset, value); });
    }
    // A widget looked up under parent and then, when found, a child of it looked up under that one.
    void find_nested(u32 parent, u32 outer_chars, u32 outer_slot, u32 inner_chars, u32 inner_slot, u32 offset) {
        make(outer_slot, outer_chars);
        make(inner_slot, inner_chars);
        empty_ref();
        look_up(parent, outer_slot);
        u32 value = get(sp + kRefOut);
        if (value != 0u) {
            look_up(value, inner_slot);
            value = get(sp + kRefOut);
        }
        call(kRefDrop, {sp + kRefOut});
        set(offset, value);
        drop(inner_slot);
        drop(outer_slot);
    }

    // A null pointer is reported and then used as it is.
    u32 checked(u32 object) {
        if (object == 0u) call(kAssert, {kAssertText});
        return object;
    }
    GuestResult method(u32 object, u32 slot, std::initializer_list<u32> arguments) {
        return call_full(rt, ctx, get(get(object) + slot), arguments);
    }
    // list->at(index) into the smart pointer at sp + out (virtual +0x84).
    void element(u32 out, u32 list, u32 index) { method(list, 0x84u, {sp + out, list, index}); }
    void flag_bit14(u32 widget, bool on) { put(rt, widget + 0xE0u, (get(widget + 0xE0u) & ~0x4000u) | (on ? 0x4000u : 0u)); }
    void show(u32 widget) { put(rt, widget + 0xE0u, get(widget + 0xE0u) | 0x4000u); }

    void build_widgets(u32 root, u32 record);
    void build_rows(u32 list);
    void load_points(u32 data);
    void load_colours(u32 data);
    void load_title(u32 data);
    void load_limits(u32 data);
    void reset_state(u32 root);
};

void Screen::build_widgets(u32 root, u32 record) {
    const u32 main = find_into(root, kFirstName, 0x184u, 0x164u);
    if (main != 0u) {
        find_into(main, 0x08C988D8u, 0x180u, 0x104u);
        find_into(field(0x104u), 0x08C988E0u, 0x17Cu, 0x24u);
        const u32 bar = find(main, 0x08C988ECu, 0x178u);
        find_then(bar, 0x08C988F8u, 0x174u, [&](u32 widget) { flag_bit14(widget, rt.memory().load8(record + 0x13Au) != 0u); });
        find_then(bar, 0x08C98900u, 0x170u, [&](u32 widget) { flag_bit14(widget, rt.memory().load8(record + 0x13Au) == 0u); });
        find_into(bar, 0x08C9890Cu, 0x16Cu, 0x28u);
        find_into(main, 0x08C98910u, 0x168u, 0x108u);
        find_into(field(0x108u), 0x08C9891Cu, 0x164u, 0x2Cu);
        find_into(field(0x108u), 0x08C9892Cu, 0x160u, 0x30u);
        find_into(field(0x108u), 0x08C98934u, 0x15Cu, 0x34u);
        find_nested(main, 0x08C98948u, 0x158u, 0x08C98954u, 0x154u, 0x38u);
        find_nested(main, 0x08C98960u, 0x150u, 0x08C98968u, 0x14Cu, 0x3Cu);
        find_nested(main, 0x08C98974u, 0x148u, 0x08C9897Cu, 0x144u, 0x40u);
        find_nested(main, 0x08C98988u, 0x140u, 0x08C98990u, 0x13Cu, 0x11Cu);
        find_nested(main, 0x08C98988u, 0x138u, 0x08C989A0u, 0x134u, 0x120u);
        find_nested(main, 0x08C98988u, 0x130u, 0x08C989B0u, 0x12Cu, 0x124u);
        find_into(main, 0x08C989C0u, 0x128u, 0xA4u);
        find_into(field(0xA4u), 0x08C989C8u, 0x124u, 0xA8u);
    }

    const u32 panel = find_into(root, 0x08C989D4u, 0x120u, 0x10Cu);
    if (field(0x10Cu) != 0u) {
        find_into(panel, 0x08C989DCu, 0x11Cu, 0x44u);
        find_into(panel, 0x08C989ECu, 0x118u, 0x48u);
        find_into(panel, 0x08C989F8u, 0x114u, 0x110u);
        find_into(panel, 0x08C98A0Cu, 0x110u, 0x114u);
        find_into(panel, 0x08C989DCu, 0x10Cu, 0x118u);
    }

    find_into(root, 0x08C98A1Cu, 0x108u, 0x4Cu);
    const u32 help = find_into(root, 0x08C98A28u, 0x104u, 0x128u);
    if (help != 0u) {
        show(help);
        find_into(help, 0x08C98A38u, 0x100u, 0x50u);
        find_into(help, 0x08C98A40u, 0xFCu, 0x54u);
        find_into(help, 0x08C98A48u, 0xF8u, 0x58u);
    }

    const u32 lower = find_into(root, 0x08C98A54u, 0xF4u, 0x12Cu);
    if (lower != 0u) {
        show(lower);
        find_into(lower, 0x08C98A60u, 0xF0u, 0x130u);
        find_into(lower, 0x08C98A68u, 0xECu, 0x140u);
        find_into(field(0x130u), 0x08C98A60u, 0xE8u, 0x5Cu);
        find_into(field(0x140u), 0x08C98A68u, 0xE4u, 0x60u);
        find_into(field(0x140u), 0x08C98A70u, 0xE0u, 0x64u);
        find_into(field(0x140u), 0x08C98A78u, 0xDCu, 0x68u);
        find_into(field(0x140u), 0x08C98A80u, 0xD8u, 0x6Cu);
        find_into(field(0x130u), 0x08C98A88u, 0xD4u, 0x134u);
        find_into(field(0x130u), 0x08C98A98u, 0xD0u, 0x138u);
        find_into(field(0x130u), 0x08C98AA4u, 0xCCu, 0x13Cu);
        find_into(field(0x140u), 0x08C98AB4u, 0xC8u, 0x144u);
        find_into(field(0x140u), 0x08C98AC4u, 0xC4u, 0x148u);
        find_into(lower, 0x08C98AD4u, 0xC0u, 0x178u);
        find_into(lower, 0x08C98ADCu, 0xBCu, 0x88u);
    }

    const u32 tabs = find_into(root, 0x08C98AE8u, 0xB8u, 0x168u);
    if (tabs != 0u) {
        find_into(tabs, 0x08C98AF4u, 0xB4u, 0x16Cu);
        find_into(tabs, 0x08C98AFCu, 0xB0u, 0x170u);
        find_into(tabs, 0x08C98B04u, 0xACu, 0x174u);
        find_into(field(0x16Cu), 0x08C98B0Cu, 0xA8u, 0x70u);
        find_into(field(0x170u), 0x08C98B0Cu, 0xA4u, 0x74u);
        find_into(field(0x174u), 0x08C98B0Cu, 0xA0u, 0x78u);
        find_into(field(0x16Cu), 0x08C98B14u, 0x9Cu, 0x7Cu);
        find_into(field(0x170u), 0x08C98B14u, 0x98u, 0x80u);
        find_into(field(0x174u), 0x08C98B14u, 0x94u, 0x84u);
    }

    find_into(root, 0x08C98B20u, 0x90u, 0x150u);
    find_into(field(0x150u), 0x08C98B24u, 0x8Cu, 0x8Cu);
    find_into(root, 0x08C98B30u, 0x88u, 0x154u);
    find_into(field(0x154u), 0x08C98B38u, 0x84u, 0x90u);
    find_into(root, 0x08C98B48u, 0x80u, 0x14Cu);
    find_into(field(0x14Cu), 0x08C98B54u, 0x7Cu, 0x94u);

    const u32 footer = find_into(root, 0x08C98B60u, 0x78u, 0x158u);
    if (footer != 0u) {
        find_into(footer, 0x08C98B60u, 0x74u, 0x98u);
        find_into(footer, 0x08C98B6Cu, 0x70u, 0x9Cu);
        find_into(footer, 0x08C98B78u, 0x6Cu, 0xA0u);
    }

    const u32 options = find_into(root, 0x08C98B80u, 0x68u, 0xACu);
    if (options != 0u) {
        find_into(options, 0x08C98B80u, 0x64u, 0xB0u);
        find_into(options, 0x08C98B8Cu, 0x60u, 0xB4u);
        find_into(options, 0x08C98B98u, 0x5Cu, 0xB8u);
        find_into(options, 0x08C98BA4u, 0x58u, 0xBCu);
        find_into(options, 0x08C98BB0u, 0x54u, 0xC0u);
    }

    const u32 list = find(root, 0x08C98BBCu, 0x50u);
    if (list != 0u) {
        set(0x15Cu, list);
        find_into(list, 0x08C98BC8u, 0x4Cu, 0xD0u);
        find_into(list, 0x08C98BD0u, 0x48u, 0xD4u);
        const u32 first = get(field(0xD4u) + 0x90u);
        set(0x180u, first);
        const u32 second = get(first + 0x54u);
        set(0x184u, second);
        set(0x188u, get(second + 0x54u));
        find_into(list, 0x08C98BDCu, 0x44u, 0xD8u);
        const u32 third = get(list + 0x90u);
        set(0x18Cu, third);
        set(0x190u, get(third + 0x54u));
        build_rows(list);
    }
}

// Ten rows: the pointer itself at +0xDC + 4n, three of its parts at +0x194 + 12n. Stops at the first missing row.
void Screen::build_rows(u32 list) {
    u32 names[10];
    for (u32 n = 0u; n < 10u; ++n) names[n] = get(kChildNames + 4u * n);
    for (u32 n = 0u; n < 10u; ++n) put(rt, sp + 0x194u + 4u * n, names[n]);
    for (u32 n = 0u; n < 10u; ++n) {
        make(0x40u, get(sp + 0x194u + 4u * n));
        empty_ref();
        look_up(list, 0x40u);
        const u32 row = take_ref();
        set(0xDCu + 4u * n, row);
        drop(0x40u);
        if (row == 0u) break;
        const u32 label = find(row, 0x08C98BE8u, 0x3Cu);
        const u32 value = find(row, 0x08C98BF4u, 0x38u);
        const u32 label_part = get(label + 0x90u);
        set(0x19Cu - 8u + 12u * n, label_part);
        set(0x19Cu - 4u + 12u * n, get(label_part + 0x54u));
        set(0x19Cu + 12u * n, get(value + 0x90u));
    }
}

// Descriptor +4: a list of (x, y, width, height) entries; a negative fourth value sets the scale the later ones divide by.
void Screen::load_points(u32 data) {
    const u32 list_at = data + 4u;
    const u32 list = checked(get(list_at));
    const s32 count = static_cast<s32>(method(list, 0x7Cu, {list}).v0);
    const u32 vector = self + 0x230u;
    call(0x08B894E4u, {vector, static_cast<u32>(count)});
    call(0x08B89338u, {vector, get(vector), get(vector + 4u)});
    if (count <= 0) return;
    float scale_x = 1.0f;
    float scale_y = 1.0f;
    u32 negatives = self + 0x210u;
    for (s32 n = 0; n != count; ++n) {
        const u32 offset = static_cast<u32>(n) * 16u;
        element(kRefOut, checked(get(list_at)), static_cast<u32>(n));
        s32 value[3];
        constexpr u32 kSlot[3] = {0x2Cu, 0x28u, 0x24u};
        for (u32 part = 0u; part < 3u; ++part) {
            const u32 outer = checked(get(sp + kRefOut));
            element(kSlot[part], outer, part);
            const u32 item = checked(get(sp + kSlot[part]));
            value[part] = static_cast<s32>(method(item, 0x3Cu, {item}).v0);
            call(kRefDrop, {sp + kSlot[part]});
        }
        const u32 outer = checked(get(sp + kRefOut));
        element(0x20u, outer, 3u);
        const u32 item = checked(get(sp + 0x20u));
        const s32 fourth = static_cast<s32>(method(item, 0x3Cu, {item}).v0);
        call(kRefDrop, {sp + 0x20u});
        if (fourth < 0) {
            const u32 entry = get(vector) + offset;
            scale_x = static_cast<float>(value[0]);
            scale_y = static_cast<float>(value[1]);
            const float third = static_cast<float>(value[2]);
            put(rt, entry + 0xCu, 0u);
            put_float(rt, entry + 8u, third);
            put_float(rt, entry, scale_x);
            put_float(rt, entry + 4u, scale_y);
            put(rt, negatives, get(vector) + offset);
            negatives += 4u;
        } else {
            const float x = static_cast<float>(value[0]) / scale_x;
            const float y = static_cast<float>(value[1]) / scale_y;
            const float width = static_cast<float>(value[2]) / scale_x;
            const float height = static_cast<float>(fourth) / scale_y;
            const u32 entry = get(vector) + offset;
            put_float(rt, entry, x);
            put_float(rt, entry + 0xCu, height);
            put_float(rt, entry + 4u, y);
            put_float(rt, entry + 8u, width);
        }
        call(kRefDrop, {sp + kRefOut});
    }
}

// Descriptor +8: a list of colours, four 0..255 components each, kept as floats in 32-byte records.
void Screen::load_colours(u32 data) {
    const u32 list_at = data + 8u;
    const u32 list = checked(get(list_at));
    const s32 count = static_cast<s32>(method(list, 0x7Cu, {list}).v0);
    const u32 vector = self + 0x23Cu;
    call(0x08B893E8u, {vector, static_cast<u32>(count)});
    call(0x08B895E0u, {vector, get(vector), get(vector + 4u)});
    if (count <= 0) return;
    constexpr u32 kSlot[4] = {0x1Cu, 0x18u, 0x14u, 0x10u};
    for (s32 n = 0; n != count; ++n) {
        const u32 offset = static_cast<u32>(n) << 5;
        element(kRefOut, checked(get(list_at)), static_cast<u32>(n));
        for (u32 part = 0u; part < 4u; ++part) {
            const u32 entry = offset + field(0x23Cu);
            const u32 outer = checked(get(sp + kRefOut));
            element(kSlot[part], outer, part);
            const u32 item = checked(get(sp + kSlot[part]));
            const float component = method(item, 0x54u, {item}).f0 / 255.0f;
            put(rt, entry + 0x10u, 0xFFFFFFFFu);
            put_float(rt, entry + 4u * part, component);
            call(kRefDrop, {sp + kSlot[part]});
        }
        call(kRefDrop, {sp + kRefOut});
    }
}

// Descriptor +0xC: the title string, set on the screen and then released (reference count at the body's -4).
void Screen::load_title(u32 data) {
    const u32 holder = checked(get(data + 0xCu));
    method(holder, 0xCu, {sp + 0xCu, holder});
    call(0x0880DE48u, {self, get(sp + 0xCu)});
    const u32 chars = get(sp + 0xCu);
    const u32 body = chars - 12u;
    if (body != kEmptyRep) {
        const s32 before = static_cast<s32>(call(0x08B60804u, {chars - 4u, 0xFFFFFFFFu}));
        if (before <= 0) call(0x08B8542Cu, {body, sp});
    }
}

// Mode 5 and up: four limits from descriptor +0x10, each scaled and capped at 99999999.
void Screen::load_limits(u32 data) {
    const u32 language = call(0x08ABDC28u, {});
    const bool differs = call(0x08B35FD8u, {language, 0x08C98C18u}) != 0u;
    const u32 factor = differs ? 1u : 0x64u;
    const u32 list_at = data + 0x10u;
    for (u32 n = 0u; n != 4u; ++n) {
        const u32 list = checked(get(list_at));
        element(8u, list, n);
        const u32 item = checked(get(sp + 8u));
        const u32 raw = method(item, 0x4Cu, {item}).v0;
        call(kRefDrop, {sp + 8u});
        const u64 product = static_cast<u64>(raw) * factor;
        const u32 limit = product > 99999999u ? 99999999u : static_cast<u32>(product);
        set(0x280u + 4u * n, limit);
    }
}

void Screen::reset_state(u32 root) {
    rt.memory().store8(self + 0xCu, 0xFFu);
    set(0x27Cu, 0xFFFFFFFFu);
    rt.memory().store8(self + 0xBu, 0xFFu);
    rt.memory().store8(self + 0xAu, 0xFFu);
    rt.memory().store8(self + 0xDu, 0xFFu);
    set(0x294u, 0u);
    set(0x20u, 0u);
    rt.memory().store8(self + 0xEu, 0u);
    for (u32 n = 0u; n != 4u; ++n) {
        const u32 widgets = self + 0xB0u + 4u * n;
        const u32 pairs = self + 0x2A8u + 8u * n;
        const u32 widget = get(widgets);
        put(rt, widgets + 0x1E8u, 0x481907FFu);
        put_float(rt, sp + 0x190u, static_cast<float>(static_cast<s32>(n << 4)));
        call(0x0896A9C4u, {widget, 0u, sp + 0x190u, 0u, 0u});
        put(rt, pairs, 0u);
        put(rt, pairs + 4u, 0u);
    }
    make(4u, 0x08C98C1Cu);
    call(kFindChild, {root, self + 0x2D8u, sp + 4u});
    drop(4u);
    rt.memory().store8(self + 8u, 1u);
}

void func_08813284(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 mode = ctx.gpr[5];
    const u32 data = ctx.gpr[6];
    GuestFrame frame(ctx, 0x230u);
    Screen screen{rt, ctx, ctx.gpr[29], self};

    for (u32 n = 0u; n != 0x57u; ++n) screen.set(0x24u + 4u * n, 0u);
    for (u32 n = 0u; n != 0x24u; ++n) screen.set(0x180u + 4u * n, 0u);
    const u32 record = screen.call(0x08893730u, {screen.field(4u), 0u});
    screen.call(0x08969244u, {screen.sp + 0x188u, data});
    const u32 root = screen.get(screen.sp + 0x188u);
    screen.call(kRefDrop, {screen.sp + 0x188u});
    screen.set(0x17Cu, root);

    screen.build_widgets(root, record);

    for (u32 n = 0u; n != 4u; ++n) {
        const u32 widget = screen.field(0xB0u + 4u * n);
        const u32 child = screen.find(widget, 0x08C98C00u, 0x34u);
        screen.call(0x08A0F114u, {screen.get(child + 0x90u)});
    }
    screen.find_into(root, 0x08C98C08u, 0x30u, 0x160u);

    screen.load_points(data);
    screen.load_colours(data);
    screen.load_title(data);
    if (static_cast<s32>(mode) >= 5) screen.load_limits(data);
    screen.reset_state(root);
    ctx.gpr[2] = 1u;
}

}  // namespace
}  // namespace walls_e9
}  // namespace gt::game

GT_DECOMP(0x08813284u, gt::game::walls_e9::func_08813284, gt::ReturnKind::Word);
