// Functions that share the helpers of this file.
#include "gt/globals/08C99.hpp"
#include "gt/globals/08C9A.hpp"
#include "gt/globals/08C9B.hpp"
#include "gt/globals/08CB7.hpp"
#include "gt/globals/08CB8.hpp"
#include "gt/globals/08CE2.hpp"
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
        Symbol_from_text(game_, at(symbol_slot), symbol);
        const u32 object = allocate_memory(game_, 0x5Cu, 4u);
        stStructure_construct(game_, object, at(symbol_slot), size);
        put(game_, at(object_slot), object);
        Holder_copy_6(game_, handle_slot_, at(object_slot));
        Symbol_release(game_, at(symbol_slot));
    }
    void typed(u32 size, u32 type_slot, u32 type, std::initializer_list<Field> fields,
               u32 object_slot, u32 holder_slot) {
        const u32 object = allocate_memory(game_, size, 4u);
        Symbol_from_text(game_, at(type_slot), type);
        stType_construct_5(game_, object, at(type_slot));
        Symbol_release(game_, at(type_slot));
        for (const Field &field : fields) put(game_, object + field.offset, field.value);
        put(game_, at(object_slot), object);
        hold(holder_slot, object_slot);
    }
    void plain(u32 slot) {
        add_short_node(game_, at(slot));
        held_.push_back(slot);
    }
    void box(u32 inner_slot, u32 n, u32 object_slot, u32 holder_slot) {
        const u32 object = allocate_memory(game_, 0x44u, 4u);
        stArray_construct(game_, object, at(inner_slot), n);
        put(game_, at(object_slot), object);
        hold(holder_slot, object_slot);
    }
    template <typename Build>
    void define(u32 name_slot, u32 name, u32 value_slot, u32 third, u32 flags, const Build &build) {
        const u32 target = word(game_, handle_slot_);
        if (target == 0u) gt_core_null_object_check(game_);
        Symbol_from_text(game_, at(name_slot), name);
        held_.clear();
        build();
        define_member(game_, target, at(name_slot), at(value_slot), third, flags);
        for (auto slot = held_.rbegin(); slot != held_.rend(); ++slot) gt_core_holder_destroy(game_, at(*slot));
        Symbol_release(game_, at(name_slot));
    }
    void finish(u32 owner, u32 global) {
        if (owner == 0u) gt_core_null_object_check(game_);
        define_holder_by_name(game_, owner, handle_slot_);
        put(game_, global, word(game_, handle_slot_));
        gt_core_holder_destroy(game_, handle_slot_);
    }

private:
    u32 at(u32 offset) const { return frame_.at(offset); }
    void hold(u32 holder_slot, u32 object_slot) {
        Holder_copy_6(game_, at(holder_slot), at(object_slot));
        held_.push_back(holder_slot);
    }
    Game &game_;
    const GuestFrame &frame_;
    u32 handle_slot_;
    std::vector<u32> held_;
};

} // namespace

// define_race_display_report_class(holder): defines a script class (symbol 0x08C997C0; a 0x5C-byte object built by stStructure_construct(object, symbol, 0x26D0),
// held at frame +0x1D0) with 25 attributes through define_member (report 0x08C9971C for an empty class), as define_race_display_report_class does;
// then define_holder_by_name(*holder, &class) (report 0x08C99738), the class kept at 0x08CE2B14 and its handle released.
GT_FUNCTION(0x08822920u, define_race_display_report_class, Void, (Game &game, u32 holder)) {
    Frame frame(game, 0x220u);
    put(game, frame.at(0x1E0u), holder);
    ClassBuilder builder(game, frame, frame.at(0x1D0u));
    builder.begin(0xC0u, text_08C997C0, 0x26D0u, 0xC4u);
    builder.define(0x1CC, text_08C997D8, 0x1C8, 0xFFFFFFFFu, 0x0u, [&] {
        builder.typed(0x38, 0xB8, text_08C9977C, {{0x0, methods_of_stByte}}, 0xBC, 0x1C4);
        builder.box(0x1C4, 0x4, 0xB4, 0x1C8);
    });
    builder.define(0x1C0, text_08C99798, 0x1BC, 0x4u, 0x4F8u, [&] { builder.plain(0x1BC); });
    builder.define(0x1B8, text_08C997E4, 0x1B4, 0x4u, 0x4F0u, [&] { builder.plain(0x1B4); });
    builder.define(0x1B0, text_08C997F0, 0x1AC, 0x4u, 0x4E8u, [&] { builder.plain(0x1AC); });
    builder.define(0x1A8, text_08C997FC, 0x1A4, 0x4u, 0x500u, [&] { builder.plain(0x1A4); });
    builder.define(0x1A0, text_08C9980C, 0x19C, 0x4u, 0x508u, [&] { builder.plain(0x19C); });
    builder.define(0x198, text_08C9981C, 0x194, 0x4u, 0x510u, [&] { builder.plain(0x194); });
    builder.define(0x190, text_08C9982C, 0x18C, 0x4u, 0x568u, [&] {
        builder.typed(0x38, 0xAC, text_08C9983C, {{0x0, methods_of_stUInt}}, 0xB0, 0x18C);
    });
    builder.define(0x188, text_08C99844, 0x184, 0x4u, 0x518u, [&] {
        builder.typed(0x38, 0xA4, text_08C997A8, {{0x0, methods_of_stULong}}, 0xA8, 0x184);
    });
    builder.define(0x180, text_08C99858, 0x17C, 0x4u, 0x538u, [&] {
        builder.typed(0x38, 0x9C, text_08C997A8, {{0x0, methods_of_stULong}}, 0xA0, 0x17C);
    });
    builder.define(0x178, text_08C99868, 0x174, 0x4u, 0x368u, [&] {
        builder.plain(0x170);
        builder.box(0x170, 0x10, 0x98, 0x174);
    });
    builder.define(0x16C, text_08C9987C, 0x168, 0x4u, 0x3E8u, [&] {
        builder.plain(0x164);
        builder.box(0x164, 0x10, 0x94, 0x168);
    });
    builder.define(0x160, text_08C99894, 0x15C, 0x4u, 0x468u, [&] {
        builder.plain(0x158);
        builder.box(0x158, 0x10, 0x90, 0x15C);
    });
    builder.define(0x154, text_08C998A8, 0x150, 0x4u, 0x578u, [&] {
        builder.typed(0x3C, 0x88, text_08C99768, {{0x38, 0x4u}, {0x0, methods_of_stString}}, 0x8C, 0x150);
    });
    builder.define(0x14C, text_08C998B8, 0x148, 0x4u, 0x588u, [&] {
        builder.typed(0x3C, 0x80, text_08C99768, {{0x38, 0x80u}, {0x0, methods_of_stString}}, 0x84, 0x148);
    });
    builder.define(0x144, text_08C998C8, 0x140, 0xFFFFFFFFu, 0xA08u, [&] {
        builder.typed(0x3C, 0x78, text_08C99768, {{0x38, 0x20u}, {0x0, methods_of_stString}}, 0x7C, 0x13C);
        builder.box(0x13C, 0x4, 0x74, 0x140);
    });
    builder.define(0x138, text_08C998DC, 0x134, 0xFFFFFFFFu, 0x988u, [&] {
        builder.typed(0x3C, 0x6C, text_08C99768, {{0x38, 0x20u}, {0x0, methods_of_stString}}, 0x70, 0x130);
        builder.box(0x130, 0x4, 0x68, 0x134);
    });
    builder.define(0x12C, text_08C998EC, 0x128, 0x4u, 0x18u, [&] {
        builder.typed(0x38, 0x60, text_08C9983C, {{0x0, methods_of_stUInt}}, 0x64, 0x128);
    });
    builder.define(0x124, text_08C99900, 0x120, 0xFFFFFFFFu, 0x788u, [&] {
        builder.typed(0x3C, 0x58, text_08C99768, {{0x38, 0x20u}, {0x0, methods_of_stString}}, 0x5C, 0x11C);
        builder.box(0x11C, 0x4, 0x54, 0x120);
    });
    builder.define(0x118, text_08C9990C, 0x114, 0xFFFFFFFFu, 0x808u, [&] {
        builder.typed(0x3C, 0x4C, text_08C99768, {{0x38, 0x20u}, {0x0, methods_of_stString}}, 0x50, 0x110);
        builder.box(0x110, 0x4, 0x48, 0x114);
    });
    builder.define(0x10C, text_08C99920, 0x108, 0xFFFFFFFFu, 0x908u, [&] {
        builder.typed(0x3C, 0x40, text_08C99768, {{0x38, 0x20u}, {0x0, methods_of_stString}}, 0x44, 0x104);
        builder.box(0x104, 0x4, 0x3C, 0x108);
    });
    builder.define(0x100, text_08C99930, 0xFC, 0xFFFFFFFFu, 0x888u, [&] {
        builder.typed(0x3C, 0x34, text_08C99768, {{0x38, 0x20u}, {0x0, methods_of_stString}}, 0x38, 0xF8);
        builder.box(0xF8, 0x4, 0x30, 0xFC);
    });
    builder.define(0xF4, text_08C99940, 0xF0, 0xFFFFFFFFu, 0x1288u, [&] {
        builder.typed(0x3C, 0x28, text_08C99768, {{0x38, 0x20u}, {0x0, methods_of_stString}}, 0x2C, 0xE8);
        builder.box(0xE8, 0x10, 0x24, 0xEC);
        builder.box(0xEC, 0x4, 0x20, 0xF0);
    });
    builder.define(0xE4, text_08C99954, 0xE0, 0xFFFFFFFFu, 0x1A88u, [&] {
        builder.typed(0x3C, 0x18, text_08C99768, {{0x38, 0x20u}, {0x0, methods_of_stString}}, 0x1C, 0xD8);
        builder.box(0xD8, 0x10, 0x14, 0xDC);
        builder.box(0xDC, 0x4, 0x10, 0xE0);
    });
    builder.define(0xD4, text_08C99968, 0xD0, 0xFFFFFFFFu, 0xA88u, [&] {
        builder.typed(0x3C, 0x8, text_08C99768, {{0x38, 0x20u}, {0x0, methods_of_stString}}, 0xC, 0xC8);
        builder.box(0xC8, 0x10, 0x4, 0xCC);
        builder.box(0xCC, 0x4, 0x0, 0xD0);
    });
    builder.finish(word(game, word(game, frame.at(0x1E0u))), &g_race_display_report_class);
}

// define_seven_attribute_class(holder): defines a script class (symbol 0x08C9A214; a 0x5C-byte object built by stStructure_construct(object, symbol, 0x1C),
// held at frame +0x78) with 7 attributes through define_member (report 0x08C9A1A8 for an empty class), as define_race_display_report_class does;
// then define_holder_by_name(*holder, &class) (report 0x08C9A28C), the class kept at 0x08CE2B3C and its handle released.
GT_FUNCTION(0x08828D74u, define_seven_attribute_class, Void, (Game &game, Ptr<u32> holder)) {
    Frame frame(game, 0xB0u);
    ClassBuilder builder(game, frame, frame.at(0x78u));
    builder.begin(0x38u, text_08C9A214, 0x1Cu, 0x3Cu);
    builder.define(0x74, text_08C9A224, 0x70, 0xFFFFFFFFu, 0x0u, [&] {
        builder.typed(0x38, 0x30, text_08C9A230, {{0x0, methods_of_stInt}}, 0x34, 0x70);
    });
    builder.define(0x6C, text_08C9A238, 0x68, 0xFFFFFFFFu, 0x4u, [&] {
        builder.typed(0x38, 0x28, text_08C9A244, {{0x0, methods_of_stUInt}}, 0x2C, 0x68);
    });
    builder.define(0x64, text_08C9A24C, 0x60, 0xFFFFFFFFu, 0x8u, [&] {
        builder.typed(0x38, 0x20, text_08C9A244, {{0x0, methods_of_stUInt}}, 0x24, 0x60);
    });
    builder.define(0x5C, text_08C9A258, 0x58, 0xFFFFFFFFu, 0xCu, [&] {
        builder.typed(0x38, 0x18, text_08C9A244, {{0x0, methods_of_stUInt}}, 0x1C, 0x58);
    });
    builder.define(0x54, text_08C9A268, 0x50, 0xFFFFFFFFu, 0x10u, [&] {
        builder.typed(0x38, 0x10, text_08C9A244, {{0x0, methods_of_stUInt}}, 0x14, 0x50);
    });
    builder.define(0x4C, text_08C9A274, 0x48, 0xFFFFFFFFu, 0x14u, [&] {
        builder.typed(0x38, 0x8, text_08C9A244, {{0x0, methods_of_stUInt}}, 0xC, 0x48);
    });
    builder.define(0x44, text_08C9A280, 0x40, 0xFFFFFFFFu, 0x18u, [&] {
        builder.typed(0x38, 0x0, text_08C9A244, {{0x0, methods_of_stUInt}}, 0x4, 0x40);
    });
    builder.finish(*holder, &g_seven_attribute_class);
}

// define_five_attribute_class(holder): defines a script class (symbol 0x08C9B490; a 0x5C-byte object built by stStructure_construct(object, symbol, 0x8),
// held at frame +0x58) with 5 attributes through define_member (report 0x08C9B1D4 for an empty class), as define_race_display_report_class does;
// then define_holder_by_name(*holder, &class) (report 0x08C9B4F8), the class kept at 0x08CE2B90 and its handle released.
GT_FUNCTION(0x08834670u, define_five_attribute_class, Void, (Game &game, Ptr<u32> holder)) {
    Frame frame(game, 0x90u);
    ClassBuilder builder(game, frame, frame.at(0x58u));
    builder.begin(0x28u, text_08C9B490, 0x8u, 0x2Cu);
    builder.define(0x54, text_08C9B49C, 0x50, 0xFFFFFFFFu, 0x1u, [&] {
        builder.typed(0x38, 0x20, text_08C9B4A8, {{0x0, methods_of_stByte}}, 0x24, 0x50);
    });
    builder.define(0x4C, text_08C9B4B0, 0x48, 0xFFFFFFFFu, 0x2u, [&] {
        builder.typed(0x38, 0x18, text_08C9B4A8, {{0x0, methods_of_stByte}}, 0x1C, 0x48);
    });
    builder.define(0x44, text_08C9B4BC, 0x40, 0xFFFFFFFFu, 0x3u, [&] {
        builder.typed(0x38, 0x10, text_08C9B4A8, {{0x0, methods_of_stByte}}, 0x14, 0x40);
    });
    builder.define(0x3C, text_08C9B4CC, 0x38, 0xFFFFFFFFu, 0x4u, [&] {
        builder.typed(0x38, 0x8, text_08C9B4E0, {{0x0, methods_of_stShort}}, 0xC, 0x38);
    });
    builder.define(0x34, text_08C9B4E8, 0x30, 0xFFFFFFFFu, 0x6u, [&] {
        builder.typed(0x38, 0x0, text_08C9B4E0, {{0x0, methods_of_stShort}}, 0x4, 0x30);
    });
    builder.finish(*holder, &g_five_attribute_class);
}

// define_eight_attribute_class(holder): defines a script class (symbol 0x08C9B500; a 0x5C-byte object built by stStructure_construct(object, symbol, 0x18),
// held at frame +0x88) with 8 attributes through define_member (report 0x08C9B1D4 for an empty class), as define_race_display_report_class does;
// then define_holder_by_name(*holder, &class) (report 0x08C9B4F8), the class kept at 0x08CE2B8C and its handle released.
GT_FUNCTION(0x08834A8Cu, define_eight_attribute_class, Void, (Game &game, u32 holder)) {
    Frame frame(game, 0xD0u);
    put(game, frame.at(0x90u), holder);
    ClassBuilder builder(game, frame, frame.at(0x88u));
    builder.begin(0x40u, text_08C9B500, 0x18u, 0x44u);
    builder.define(0x84, text_08C9B510, 0x80, 0xFFFFFFFFu, 0x9u, [&] {
        builder.typed(0x38, 0x38, text_08C9B4A8, {{0x0, methods_of_stByte}}, 0x3C, 0x80);
    });
    builder.define(0x7C, text_08C9B51C, 0x78, 0xFFFFFFFFu, 0x0u, [&] {
        builder.typed(0x38, 0x30, text_08C9B520, {{0x0, methods_of_stULong}}, 0x34, 0x78);
    });
    builder.define(0x74, text_08C9B528, 0x70, 0xFFFFFFFFu, 0xCu, [&] {
        builder.typed(0x38, 0x28, text_08C9B530, {{0x0, methods_of_stInt}}, 0x2C, 0x70);
    });
    builder.define(0x6C, text_08C9B538, 0x68, 0xFFFFFFFFu, 0x10u, [&] {
        builder.typed(0x38, 0x20, text_08C9B4E0, {{0x0, methods_of_stShort}}, 0x24, 0x68);
    });
    builder.define(0x64, text_08C9B53C, 0x60, 0xFFFFFFFFu, 0x12u, [&] {
        builder.typed(0x38, 0x18, text_08C9B4E0, {{0x0, methods_of_stShort}}, 0x1C, 0x60);
    });
    builder.define(0x5C, text_08C9B540, 0x58, 0xFFFFFFFFu, 0x14u, [&] {
        builder.typed(0x38, 0x10, text_08C9B4E0, {{0x0, methods_of_stShort}}, 0x14, 0x58);
    });
    builder.define(0x54, text_08C9B550, 0x50, 0xFFFFFFFFu, 0x16u, [&] {
        builder.typed(0x38, 0x8, text_08C9B4A8, {{0x0, methods_of_stByte}}, 0xC, 0x50);
    });
    builder.define(0x4C, text_08C9B560, 0x48, 0xFFFFFFFFu, 0x17u, [&] {
        builder.typed(0x38, 0x0, text_08C9B4A8, {{0x0, methods_of_stByte}}, 0x4, 0x48);
    });
    builder.finish(word(game, word(game, frame.at(0x90u))), &g_personal_status_class);
}

} // namespace gt::game
