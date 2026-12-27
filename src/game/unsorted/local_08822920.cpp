// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

class ClassBuilder {
public:
    struct Field {
        u32 offset;
        u32 value;
    };
    ClassBuilder(Game &game, const GuestFrame &frame, u32 handle_slot)
        : game_(game), frame_(frame), handle_slot_(handle_slot) {}
    void begin(u32 symbol_slot, u32 symbol, u32 size, u32 object_slot) {
        func_08A69B3C(game_, at(symbol_slot), symbol);
        const u32 object = func_08A5BC20(game_, 0x5Cu, 4u);
        func_08A54F3C(game_, object, at(symbol_slot), size);
        put(game_, at(object_slot), object);
        func_08A52AB0(game_, handle_slot_, at(object_slot));
        func_08A69D68(game_, at(symbol_slot));
    }
    void typed(u32 size, u32 type_slot, u32 type, std::initializer_list<Field> fields,
               u32 object_slot, u32 holder_slot) {
        const u32 object = func_08A5BC20(game_, size, 4u);
        func_08A69B3C(game_, at(type_slot), type);
        func_08A52660(game_, object, at(type_slot));
        func_08A69D68(game_, at(type_slot));
        for (const Field &field : fields) put(game_, object + field.offset, field.value);
        put(game_, at(object_slot), object);
        hold(holder_slot, object_slot);
    }
    void plain(u32 slot) {
        func_08B8C25C(game_, at(slot));
        held_.push_back(slot);
    }
    void box(u32 inner_slot, u32 n, u32 object_slot, u32 holder_slot) {
        const u32 object = func_08A5BC20(game_, 0x44u, 4u);
        func_08A5B70C(game_, object, at(inner_slot), n);
        put(game_, at(object_slot), object);
        hold(holder_slot, object_slot);
    }
    template <typename Build>
    void define(u32 name_slot, u32 name, u32 value_slot, u32 third, u32 flags, const Build &build) {
        const u32 target = word(game_, handle_slot_);
        if (target == 0u) gt_core_null_object_check(game_);
        func_08A69B3C(game_, at(name_slot), name);
        held_.clear();
        build();
        func_08A535A4(game_, target, at(name_slot), at(value_slot), third, flags);
        for (auto slot = held_.rbegin(); slot != held_.rend(); ++slot) gt_core_holder_destroy(game_, at(*slot));
        func_08A69D68(game_, at(name_slot));
    }
    void finish(u32 owner, u32 global) {
        if (owner == 0u) gt_core_null_object_check(game_);
        func_08A7CE50(game_, owner, handle_slot_);
        put(game_, global, word(game_, handle_slot_));
        gt_core_holder_destroy(game_, handle_slot_);
    }

private:
    u32 at(u32 offset) const { return frame_.at(offset); }
    void hold(u32 holder_slot, u32 object_slot) {
        func_08A52AB0(game_, at(holder_slot), at(object_slot));
        held_.push_back(holder_slot);
    }
    Game &game_;
    const GuestFrame &frame_;
    u32 handle_slot_;
    std::vector<u32> held_;
};

} // namespace

// func_08822920(holder): defines a script class (symbol 0x08C997C0; a 0x5C-byte object built by func_08A54F3C(object, symbol, 0x26D0),
// held at frame +0x1D0) with 25 attributes through func_08A535A4 (report 0x08C9971C for an empty class), as func_08822920 does;
// then func_08A7CE50(*holder, &class) (report 0x08C99738), the class kept at 0x08CE2B14 and its handle released.
GT_FUNCTION(0x08822920u, func_08822920, Void, (Game &game, u32 holder)) {
    Frame frame(game, 0x220u);
    put(game, frame.at(0x1E0u), holder);
    ClassBuilder builder(game, frame, frame.at(0x1D0u));
    builder.begin(0xC0u, 0x08C997C0u, 0x26D0u, 0xC4u);
    builder.define(0x1CC, 0x08C997D8u, 0x1C8, 0xFFFFFFFFu, 0x0u, [&] {
        builder.typed(0x38, 0xB8, 0x08C9977Cu, {{0x0, 0x08CB7840u}}, 0xBC, 0x1C4);
        builder.box(0x1C4, 0x4, 0xB4, 0x1C8);
    });
    builder.define(0x1C0, 0x08C99798u, 0x1BC, 0x4u, 0x4F8u, [&] { builder.plain(0x1BC); });
    builder.define(0x1B8, 0x08C997E4u, 0x1B4, 0x4u, 0x4F0u, [&] { builder.plain(0x1B4); });
    builder.define(0x1B0, 0x08C997F0u, 0x1AC, 0x4u, 0x4E8u, [&] { builder.plain(0x1AC); });
    builder.define(0x1A8, 0x08C997FCu, 0x1A4, 0x4u, 0x500u, [&] { builder.plain(0x1A4); });
    builder.define(0x1A0, 0x08C9980Cu, 0x19C, 0x4u, 0x508u, [&] { builder.plain(0x19C); });
    builder.define(0x198, 0x08C9981Cu, 0x194, 0x4u, 0x510u, [&] { builder.plain(0x194); });
    builder.define(0x190, 0x08C9982Cu, 0x18C, 0x4u, 0x568u, [&] {
        builder.typed(0x38, 0xAC, 0x08C9983Cu, {{0x0, 0x08CB7B30u}}, 0xB0, 0x18C);
    });
    builder.define(0x188, 0x08C99844u, 0x184, 0x4u, 0x518u, [&] {
        builder.typed(0x38, 0xA4, 0x08C997A8u, {{0x0, 0x08CB7E20u}}, 0xA8, 0x184);
    });
    builder.define(0x180, 0x08C99858u, 0x17C, 0x4u, 0x538u, [&] {
        builder.typed(0x38, 0x9C, 0x08C997A8u, {{0x0, 0x08CB7E20u}}, 0xA0, 0x17C);
    });
    builder.define(0x178, 0x08C99868u, 0x174, 0x4u, 0x368u, [&] {
        builder.plain(0x170);
        builder.box(0x170, 0x10, 0x98, 0x174);
    });
    builder.define(0x16C, 0x08C9987Cu, 0x168, 0x4u, 0x3E8u, [&] {
        builder.plain(0x164);
        builder.box(0x164, 0x10, 0x94, 0x168);
    });
    builder.define(0x160, 0x08C99894u, 0x15C, 0x4u, 0x468u, [&] {
        builder.plain(0x158);
        builder.box(0x158, 0x10, 0x90, 0x15C);
    });
    builder.define(0x154, 0x08C998A8u, 0x150, 0x4u, 0x578u, [&] {
        builder.typed(0x3C, 0x88, 0x08C99768u, {{0x38, 0x4u}, {0x0, 0x08CB8288u}}, 0x8C, 0x150);
    });
    builder.define(0x14C, 0x08C998B8u, 0x148, 0x4u, 0x588u, [&] {
        builder.typed(0x3C, 0x80, 0x08C99768u, {{0x38, 0x80u}, {0x0, 0x08CB8288u}}, 0x84, 0x148);
    });
    builder.define(0x144, 0x08C998C8u, 0x140, 0xFFFFFFFFu, 0xA08u, [&] {
        builder.typed(0x3C, 0x78, 0x08C99768u, {{0x38, 0x20u}, {0x0, 0x08CB8288u}}, 0x7C, 0x13C);
        builder.box(0x13C, 0x4, 0x74, 0x140);
    });
    builder.define(0x138, 0x08C998DCu, 0x134, 0xFFFFFFFFu, 0x988u, [&] {
        builder.typed(0x3C, 0x6C, 0x08C99768u, {{0x38, 0x20u}, {0x0, 0x08CB8288u}}, 0x70, 0x130);
        builder.box(0x130, 0x4, 0x68, 0x134);
    });
    builder.define(0x12C, 0x08C998ECu, 0x128, 0x4u, 0x18u, [&] {
        builder.typed(0x38, 0x60, 0x08C9983Cu, {{0x0, 0x08CB7B30u}}, 0x64, 0x128);
    });
    builder.define(0x124, 0x08C99900u, 0x120, 0xFFFFFFFFu, 0x788u, [&] {
        builder.typed(0x3C, 0x58, 0x08C99768u, {{0x38, 0x20u}, {0x0, 0x08CB8288u}}, 0x5C, 0x11C);
        builder.box(0x11C, 0x4, 0x54, 0x120);
    });
    builder.define(0x118, 0x08C9990Cu, 0x114, 0xFFFFFFFFu, 0x808u, [&] {
        builder.typed(0x3C, 0x4C, 0x08C99768u, {{0x38, 0x20u}, {0x0, 0x08CB8288u}}, 0x50, 0x110);
        builder.box(0x110, 0x4, 0x48, 0x114);
    });
    builder.define(0x10C, 0x08C99920u, 0x108, 0xFFFFFFFFu, 0x908u, [&] {
        builder.typed(0x3C, 0x40, 0x08C99768u, {{0x38, 0x20u}, {0x0, 0x08CB8288u}}, 0x44, 0x104);
        builder.box(0x104, 0x4, 0x3C, 0x108);
    });
    builder.define(0x100, 0x08C99930u, 0xFC, 0xFFFFFFFFu, 0x888u, [&] {
        builder.typed(0x3C, 0x34, 0x08C99768u, {{0x38, 0x20u}, {0x0, 0x08CB8288u}}, 0x38, 0xF8);
        builder.box(0xF8, 0x4, 0x30, 0xFC);
    });
    builder.define(0xF4, 0x08C99940u, 0xF0, 0xFFFFFFFFu, 0x1288u, [&] {
        builder.typed(0x3C, 0x28, 0x08C99768u, {{0x38, 0x20u}, {0x0, 0x08CB8288u}}, 0x2C, 0xE8);
        builder.box(0xE8, 0x10, 0x24, 0xEC);
        builder.box(0xEC, 0x4, 0x20, 0xF0);
    });
    builder.define(0xE4, 0x08C99954u, 0xE0, 0xFFFFFFFFu, 0x1A88u, [&] {
        builder.typed(0x3C, 0x18, 0x08C99768u, {{0x38, 0x20u}, {0x0, 0x08CB8288u}}, 0x1C, 0xD8);
        builder.box(0xD8, 0x10, 0x14, 0xDC);
        builder.box(0xDC, 0x4, 0x10, 0xE0);
    });
    builder.define(0xD4, 0x08C99968u, 0xD0, 0xFFFFFFFFu, 0xA88u, [&] {
        builder.typed(0x3C, 0x8, 0x08C99768u, {{0x38, 0x20u}, {0x0, 0x08CB8288u}}, 0xC, 0xC8);
        builder.box(0xC8, 0x10, 0x4, 0xCC);
        builder.box(0xCC, 0x4, 0x0, 0xD0);
    });
    builder.finish(word(game, word(game, frame.at(0x1E0u))), 0x08CE2B14u);
}

// func_08828D74(holder): defines a script class (symbol 0x08C9A214; a 0x5C-byte object built by func_08A54F3C(object, symbol, 0x1C),
// held at frame +0x78) with 7 attributes through func_08A535A4 (report 0x08C9A1A8 for an empty class), as func_08822920 does;
// then func_08A7CE50(*holder, &class) (report 0x08C9A28C), the class kept at 0x08CE2B3C and its handle released.
GT_FUNCTION(0x08828D74u, func_08828D74, Void, (Game &game, Ptr<u32> holder)) {
    Frame frame(game, 0xB0u);
    ClassBuilder builder(game, frame, frame.at(0x78u));
    builder.begin(0x38u, 0x08C9A214u, 0x1Cu, 0x3Cu);
    builder.define(0x74, 0x08C9A224u, 0x70, 0xFFFFFFFFu, 0x0u, [&] {
        builder.typed(0x38, 0x30, 0x08C9A230u, {{0x0, 0x08CB79B8u}}, 0x34, 0x70);
    });
    builder.define(0x6C, 0x08C9A238u, 0x68, 0xFFFFFFFFu, 0x4u, [&] {
        builder.typed(0x38, 0x28, 0x08C9A244u, {{0x0, 0x08CB7B30u}}, 0x2C, 0x68);
    });
    builder.define(0x64, 0x08C9A24Cu, 0x60, 0xFFFFFFFFu, 0x8u, [&] {
        builder.typed(0x38, 0x20, 0x08C9A244u, {{0x0, 0x08CB7B30u}}, 0x24, 0x60);
    });
    builder.define(0x5C, 0x08C9A258u, 0x58, 0xFFFFFFFFu, 0xCu, [&] {
        builder.typed(0x38, 0x18, 0x08C9A244u, {{0x0, 0x08CB7B30u}}, 0x1C, 0x58);
    });
    builder.define(0x54, 0x08C9A268u, 0x50, 0xFFFFFFFFu, 0x10u, [&] {
        builder.typed(0x38, 0x10, 0x08C9A244u, {{0x0, 0x08CB7B30u}}, 0x14, 0x50);
    });
    builder.define(0x4C, 0x08C9A274u, 0x48, 0xFFFFFFFFu, 0x14u, [&] {
        builder.typed(0x38, 0x8, 0x08C9A244u, {{0x0, 0x08CB7B30u}}, 0xC, 0x48);
    });
    builder.define(0x44, 0x08C9A280u, 0x40, 0xFFFFFFFFu, 0x18u, [&] {
        builder.typed(0x38, 0x0, 0x08C9A244u, {{0x0, 0x08CB7B30u}}, 0x4, 0x40);
    });
    builder.finish(*holder, 0x08CE2B3Cu);
}

// func_08834670(holder): defines a script class (symbol 0x08C9B490; a 0x5C-byte object built by func_08A54F3C(object, symbol, 0x8),
// held at frame +0x58) with 5 attributes through func_08A535A4 (report 0x08C9B1D4 for an empty class), as func_08822920 does;
// then func_08A7CE50(*holder, &class) (report 0x08C9B4F8), the class kept at 0x08CE2B90 and its handle released.
GT_FUNCTION(0x08834670u, func_08834670, Void, (Game &game, Ptr<u32> holder)) {
    Frame frame(game, 0x90u);
    ClassBuilder builder(game, frame, frame.at(0x58u));
    builder.begin(0x28u, 0x08C9B490u, 0x8u, 0x2Cu);
    builder.define(0x54, 0x08C9B49Cu, 0x50, 0xFFFFFFFFu, 0x1u, [&] {
        builder.typed(0x38, 0x20, 0x08C9B4A8u, {{0x0, 0x08CB7840u}}, 0x24, 0x50);
    });
    builder.define(0x4C, 0x08C9B4B0u, 0x48, 0xFFFFFFFFu, 0x2u, [&] {
        builder.typed(0x38, 0x18, 0x08C9B4A8u, {{0x0, 0x08CB7840u}}, 0x1C, 0x48);
    });
    builder.define(0x44, 0x08C9B4BCu, 0x40, 0xFFFFFFFFu, 0x3u, [&] {
        builder.typed(0x38, 0x10, 0x08C9B4A8u, {{0x0, 0x08CB7840u}}, 0x14, 0x40);
    });
    builder.define(0x3C, 0x08C9B4CCu, 0x38, 0xFFFFFFFFu, 0x4u, [&] {
        builder.typed(0x38, 0x8, 0x08C9B4E0u, {{0x0, 0x08CB7F98u}}, 0xC, 0x38);
    });
    builder.define(0x34, 0x08C9B4E8u, 0x30, 0xFFFFFFFFu, 0x6u, [&] {
        builder.typed(0x38, 0x0, 0x08C9B4E0u, {{0x0, 0x08CB7F98u}}, 0x4, 0x30);
    });
    builder.finish(*holder, 0x08CE2B90u);
}

// func_08834A8C(holder): defines a script class (symbol 0x08C9B500; a 0x5C-byte object built by func_08A54F3C(object, symbol, 0x18),
// held at frame +0x88) with 8 attributes through func_08A535A4 (report 0x08C9B1D4 for an empty class), as func_08822920 does;
// then func_08A7CE50(*holder, &class) (report 0x08C9B4F8), the class kept at 0x08CE2B8C and its handle released.
GT_FUNCTION(0x08834A8Cu, func_08834A8C, Void, (Game &game, u32 holder)) {
    Frame frame(game, 0xD0u);
    put(game, frame.at(0x90u), holder);
    ClassBuilder builder(game, frame, frame.at(0x88u));
    builder.begin(0x40u, 0x08C9B500u, 0x18u, 0x44u);
    builder.define(0x84, 0x08C9B510u, 0x80, 0xFFFFFFFFu, 0x9u, [&] {
        builder.typed(0x38, 0x38, 0x08C9B4A8u, {{0x0, 0x08CB7840u}}, 0x3C, 0x80);
    });
    builder.define(0x7C, 0x08C9B51Cu, 0x78, 0xFFFFFFFFu, 0x0u, [&] {
        builder.typed(0x38, 0x30, 0x08C9B520u, {{0x0, 0x08CB7E20u}}, 0x34, 0x78);
    });
    builder.define(0x74, 0x08C9B528u, 0x70, 0xFFFFFFFFu, 0xCu, [&] {
        builder.typed(0x38, 0x28, 0x08C9B530u, {{0x0, 0x08CB79B8u}}, 0x2C, 0x70);
    });
    builder.define(0x6C, 0x08C9B538u, 0x68, 0xFFFFFFFFu, 0x10u, [&] {
        builder.typed(0x38, 0x20, 0x08C9B4E0u, {{0x0, 0x08CB7F98u}}, 0x24, 0x68);
    });
    builder.define(0x64, 0x08C9B53Cu, 0x60, 0xFFFFFFFFu, 0x12u, [&] {
        builder.typed(0x38, 0x18, 0x08C9B4E0u, {{0x0, 0x08CB7F98u}}, 0x1C, 0x60);
    });
    builder.define(0x5C, 0x08C9B540u, 0x58, 0xFFFFFFFFu, 0x14u, [&] {
        builder.typed(0x38, 0x10, 0x08C9B4E0u, {{0x0, 0x08CB7F98u}}, 0x14, 0x58);
    });
    builder.define(0x54, 0x08C9B550u, 0x50, 0xFFFFFFFFu, 0x16u, [&] {
        builder.typed(0x38, 0x8, 0x08C9B4A8u, {{0x0, 0x08CB7840u}}, 0xC, 0x50);
    });
    builder.define(0x4C, 0x08C9B560u, 0x48, 0xFFFFFFFFu, 0x17u, [&] {
        builder.typed(0x38, 0x0, 0x08C9B4A8u, {{0x0, 0x08CB7840u}}, 0x4, 0x48);
    });
    builder.finish(word(game, word(game, frame.at(0x90u))), 0x08CE2B8Cu);
}

} // namespace gt::game
