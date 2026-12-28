// Functions from 08B9C000 on, in address order.
#include "gt/types/0887.hpp"
#include "gt/types/08B9.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08B9C038u, func_08B9C038, Word, (Game &game, Ptr<Object_0887CA00> self)) {
    self->f0 = 0x08CBFF08u;
    {
        Frame frame(game, 0x10u);
        func_0887C8E8(game, address_of(self->f4));
    }
    self->f0 = 0x08CD7118u;
    return 0x08CD7118u;
}

// Batch 157: more members of the guarded_zero family (tools.family_rows), verified by synthetic cases.
GT_FUNCTION(0x08B9C130u, func_08B9C130, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D757B8u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D757B8u)) != 0u) {
        put(game, 0x08D7586Cu + 8u, 0u);
        put(game, 0x08D7586Cu + 4u, 0u);
        put(game, 0x08D7586Cu, 0u);
        (void)func_08B64494(game, 0x08D757B8u);
    }
    return 0x08D7586Cu;
}

GT_FUNCTION(0x08B9C194u, func_08B9C194, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D757B8u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D757B8u)) != 0u) {
        put(game, 0x08D7586Cu + 8u, 0u);
        put(game, 0x08D7586Cu + 4u, 0u);
        put(game, 0x08D7586Cu, 0u);
        (void)func_08B64494(game, 0x08D757B8u);
    }
    return 0x08D7586Cu;
}

// func_XXXXXXXX (guarded_zero): see guarded_zero.
GT_FUNCTION(0x08B9C1F8u, func_08B9C1F8, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D757C0u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D757C0u)) != 0u) {
        put(game, 0x08D7583Cu + 8u, 0u);
        put(game, 0x08D7583Cu + 4u, 0u);
        put(game, 0x08D7583Cu, 0u);
        (void)func_08B64494(game, 0x08D757C0u);
    }
    return 0x08D7583Cu;
}

GT_FUNCTION(0x08B9C25Cu, func_08B9C25C, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D757C0u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D757C0u)) != 0u) {
        put(game, 0x08D7583Cu + 8u, 0u);
        put(game, 0x08D7583Cu + 4u, 0u);
        put(game, 0x08D7583Cu, 0u);
        (void)func_08B64494(game, 0x08D757C0u);
    }
    return 0x08D7583Cu;
}

GT_FUNCTION(0x08B9C2C0u, func_08B9C2C0, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D75768u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D75768u)) != 0u) {
        put(game, 0x08D75830u + 8u, 0u);
        put(game, 0x08D75830u + 4u, 0u);
        put(game, 0x08D75830u, 0u);
        (void)func_08B64494(game, 0x08D75768u);
    }
    return 0x08D75830u;
}

GT_FUNCTION(0x08B9C324u, func_08B9C324, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D75768u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D75768u)) != 0u) {
        put(game, 0x08D75830u + 8u, 0u);
        put(game, 0x08D75830u + 4u, 0u);
        put(game, 0x08D75830u, 0u);
        (void)func_08B64494(game, 0x08D75768u);
    }
    return 0x08D75830u;
}

GT_FUNCTION(0x08B9C388u, func_08B9C388, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D75770u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D75770u)) != 0u) {
        put(game, 0x08D75824u + 8u, 0u);
        put(game, 0x08D75824u + 4u, 0u);
        put(game, 0x08D75824u, 0u);
        (void)func_08B64494(game, 0x08D75770u);
    }
    return 0x08D75824u;
}

GT_FUNCTION(0x08B9C3ECu, func_08B9C3EC, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D75770u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D75770u)) != 0u) {
        put(game, 0x08D75824u + 8u, 0u);
        put(game, 0x08D75824u + 4u, 0u);
        put(game, 0x08D75824u, 0u);
        (void)func_08B64494(game, 0x08D75770u);
    }
    return 0x08D75824u;
}

GT_FUNCTION(0x08B9C450u, func_08B9C450, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D75778u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D75778u)) != 0u) {
        put(game, 0x08D75818u + 8u, 0u);
        put(game, 0x08D75818u + 4u, 0u);
        put(game, 0x08D75818u, 0u);
        (void)func_08B64494(game, 0x08D75778u);
    }
    return 0x08D75818u;
}

GT_FUNCTION(0x08B9C4B4u, func_08B9C4B4, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D75778u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D75778u)) != 0u) {
        put(game, 0x08D75818u + 8u, 0u);
        put(game, 0x08D75818u + 4u, 0u);
        put(game, 0x08D75818u, 0u);
        (void)func_08B64494(game, 0x08D75778u);
    }
    return 0x08D75818u;
}

GT_FUNCTION(0x08B9C518u, func_08B9C518, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D75780u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D75780u)) != 0u) {
        put(game, 0x08D7580Cu + 8u, 0u);
        put(game, 0x08D7580Cu + 4u, 0u);
        put(game, 0x08D7580Cu, 0u);
        (void)func_08B64494(game, 0x08D75780u);
    }
    return 0x08D7580Cu;
}

GT_FUNCTION(0x08B9C57Cu, func_08B9C57C, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D75780u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D75780u)) != 0u) {
        put(game, 0x08D7580Cu + 8u, 0u);
        put(game, 0x08D7580Cu + 4u, 0u);
        put(game, 0x08D7580Cu, 0u);
        (void)func_08B64494(game, 0x08D75780u);
    }
    return 0x08D7580Cu;
}

GT_FUNCTION(0x08B9C5E0u, func_08B9C5E0, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D757C8u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D757C8u)) != 0u) {
        put(game, 0x08D757E8u + 8u, 0u);
        put(game, 0x08D757E8u + 4u, 0u);
        put(game, 0x08D757E8u, 0u);
        (void)func_08B64494(game, 0x08D757C8u);
    }
    return 0x08D757E8u;
}

GT_FUNCTION(0x08B9C644u, func_08B9C644, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D757C8u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D757C8u)) != 0u) {
        put(game, 0x08D757E8u + 8u, 0u);
        put(game, 0x08D757E8u + 4u, 0u);
        put(game, 0x08D757E8u, 0u);
        (void)func_08B64494(game, 0x08D757C8u);
    }
    return 0x08D757E8u;
}

GT_FUNCTION(0x08B9C6A8u, func_08B9C6A8, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D75790u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D75790u)) != 0u) {
        put(game, 0x08D757F4u + 8u, 0u);
        put(game, 0x08D757F4u + 4u, 0u);
        put(game, 0x08D757F4u, 0u);
        (void)func_08B64494(game, 0x08D75790u);
    }
    return 0x08D757F4u;
}

GT_FUNCTION(0x08B9C70Cu, func_08B9C70C, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D75790u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D75790u)) != 0u) {
        put(game, 0x08D757F4u + 8u, 0u);
        put(game, 0x08D757F4u + 4u, 0u);
        put(game, 0x08D757F4u, 0u);
        (void)func_08B64494(game, 0x08D75790u);
    }
    return 0x08D757F4u;
}

GT_FUNCTION(0x08B9C770u, func_08B9C770, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D75798u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D75798u)) != 0u) {
        put(game, 0x08D757DCu + 8u, 0u);
        put(game, 0x08D757DCu + 4u, 0u);
        put(game, 0x08D757DCu, 0u);
        (void)func_08B64494(game, 0x08D75798u);
    }
    return 0x08D757DCu;
}

GT_FUNCTION(0x08B9C8D4u, func_08B9C8D4, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D75798u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D75798u)) != 0u) {
        put(game, 0x08D757DCu + 8u, 0u);
        put(game, 0x08D757DCu + 4u, 0u);
        put(game, 0x08D757DCu, 0u);
        (void)func_08B64494(game, 0x08D75798u);
    }
    return 0x08D757DCu;
}

GT_FUNCTION(0x08B9C938u, func_08B9C938, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D75708u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D75708u)) != 0u) {
        put(game, 0x08D75800u + 8u, 0u);
        put(game, 0x08D75800u + 4u, 0u);
        put(game, 0x08D75800u, 0u);
        (void)func_08B64494(game, 0x08D75708u);
    }
    return 0x08D75800u;
}

GT_FUNCTION(0x08B9C99Cu, func_08B9C99C, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D75708u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D75708u)) != 0u) {
        put(game, 0x08D75800u + 8u, 0u);
        put(game, 0x08D75800u + 4u, 0u);
        put(game, 0x08D75800u, 0u);
        (void)func_08B64494(game, 0x08D75708u);
    }
    return 0x08D75800u;
}

GT_FUNCTION(0x08B9CA00u, func_08B9CA00, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D75788u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D75788u)) != 0u) {
        put(game, 0x08D75848u + 8u, 0u);
        put(game, 0x08D75848u + 4u, 0u);
        put(game, 0x08D75848u, 0u);
        (void)func_08B64494(game, 0x08D75788u);
    }
    return 0x08D75848u;
}

GT_FUNCTION(0x08B9CA64u, func_08B9CA64, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D75788u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D75788u)) != 0u) {
        put(game, 0x08D75848u + 8u, 0u);
        put(game, 0x08D75848u + 4u, 0u);
        put(game, 0x08D75848u, 0u);
        (void)func_08B64494(game, 0x08D75788u);
    }
    return 0x08D75848u;
}

GT_FUNCTION(0x08B9CAC8u, func_08B9CAC8, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D75758u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D75758u)) != 0u) {
        put(game, 0x08D75860u + 8u, 0u);
        put(game, 0x08D75860u + 4u, 0u);
        put(game, 0x08D75860u, 0u);
        (void)func_08B64494(game, 0x08D75758u);
    }
    return 0x08D75860u;
}

GT_FUNCTION(0x08B9CB2Cu, func_08B9CB2C, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D75758u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D75758u)) != 0u) {
        put(game, 0x08D75860u + 8u, 0u);
        put(game, 0x08D75860u + 4u, 0u);
        put(game, 0x08D75860u, 0u);
        (void)func_08B64494(game, 0x08D75758u);
    }
    return 0x08D75860u;
}

GT_FUNCTION(0x08B9CB90u, func_08B9CB90, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D75760u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D75760u)) != 0u) {
        put(game, 0x08D75854u + 8u, 0u);
        put(game, 0x08D75854u + 4u, 0u);
        put(game, 0x08D75854u, 0u);
        (void)func_08B64494(game, 0x08D75760u);
    }
    return 0x08D75854u;
}

GT_FUNCTION(0x08B9CBF4u, func_08B9CBF4, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D75760u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D75760u)) != 0u) {
        put(game, 0x08D75854u + 8u, 0u);
        put(game, 0x08D75854u + 4u, 0u);
        put(game, 0x08D75854u, 0u);
        (void)func_08B64494(game, 0x08D75760u);
    }
    return 0x08D75854u;
}

// func_XXXXXXXX (handle init): see handle_init.
GT_FUNCTION(0x08B9CC58u, func_08B9CC58, Void, (Game &game, Ptr<Object_08B9BD70> self, u32 a1)) {
    Frame frame(game, 0x10u);
    self->f0 = 0u;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)func_08B9BD70(game, self, a1, 0u);
}

// 0x08B9CC90 (a0 = the object, a1 = the string argument; v0 = 0 or the last virtual's result): 0x08B9BD68 gives the source (none: return) and 0x08B19154(list, source) fills a
// list on the frame (+0x34, its count at +0x38). For each index the object's virtual +0xC is asked (object, a slot word on the frame, the word at +8 of the list's
// element holder +0x40); an answer makes a string from the argument (0x08B9CC58, 0x08B196B8) and a second string through the holder's virtual +0xC and that object's virtual +0xC
// (0x08B18A58 / 0x08B18BF0 combine them; every temporary goes through 0x08B18A98). The list's cursor 0x08B18CEC then decides: more elements release the slot word through
// its virtual +4 (when set) and go on; none releases it the same way and ends.
GT_FUNCTION(0x08B9CC90u, func_08B9CC90, Void, (Game &game, Ptr<Object_0887CC34_1> object, u32 argument_value)) {
    Frame frame(game, 0x80u);
    const u32 source = func_08B9BD68(game);
    if (source == 0u) return;
    const u32 list = frame.at(0x34u);
    const u32 slot = frame.at(0u);
    const u32 text = frame.at(0x10u);
    const u32 joined = frame.at(0x1Cu);
    const u32 piece = frame.at(0x4u);
    const u32 combined = frame.at(0x28u);
    func_08B19154(game, list, source);
    const u32 count = word(game, frame.at(0x38u));
    if (static_cast<s32>(count) <= 0) return;
    const auto release_slot = [&](Ptr<Object_08B9CC90_value_release_slot> value) { call_pointer(game, value->f0->f4, {value}); };
    for (s32 index = 0;;) {
        const Ptr<Object_08B9CC90_vtable> vtable = object->f0;
        const Ptr<Object_08B9CC90_holder> holder = word(game, frame.at(0x40u));
        put(game, slot, 0u);
        const u32 holder_word = holder->f8;
        const u32 found = call_pointer(game, vtable->fC, {object, slot, holder_word}).v0;
        if (found != 0u) {
            func_08B9CC58(game, text, argument_value);
            func_08B196B8(game, joined, text, word(game, word(game, frame.at(0x40u)) + 8u), 0u);
            func_08B18A98(game, text);
            const Ptr<Object_08B9CC90_element> element = word(game, frame.at(0x40u));
            const Ptr<Object_08B9CC90_first> first = call_pointer(game, element->f0->fC, {element}).v0;
            call_pointer(game, first->f0->fC, {piece, first, slot});
            func_08B18A58(game, combined, piece);
            func_08B18A98(game, piece);
            func_08B18BF0(game, joined, combined);
            func_08B18A98(game, combined);
            func_08B18A98(game, joined);
        }
        if (func_08B18CEC(game, list) == 0u) {
            const u32 value = word(game, slot);
            if (value != 0u) release_slot(value);
            return;
        }
        const u32 value = word(game, slot);
        if (value != 0u) release_slot(value);
        ++index;
        const u32 limit = word(game, frame.at(0x38u));
        if (index >= static_cast<s32>(limit)) return;
    }
}

// Templates of their families (the members are the batch 144 rows below).
GT_FUNCTION(0x08B9CE3Cu, func_08B9CE3C, Word, (Game &game, Ptr<Object_08B9BD70> out, u32, u32 a2)) {
    Frame frame(game, 0x10u);
    const u32 found = func_08B9C7D4(game, a2);
    out->f0 = 0u;
    out->f4 = 0u;
    out->f8 = 0u;
    if (found != 0u) func_08B9BD70(game, out, found, 0u);
    return out;
}

GT_FUNCTION(0x08B9CE9Cu, func_08B9CE9C, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CBFF88u;
    return 0x08CBFF88u;
}

GT_FUNCTION(0x08B9CEACu, func_08B9CEAC, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CBFF88u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B9CFC0u, func_08B9CFC0, Word, (Game &game, Ptr<Object_08B9B0B4> a0, Ptr<Object_08B9CFC0_1> a1, u32 a2, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    {
        const Ptr<Object_08B9B0B4> self = a0;
        const u32 begin = a1->fC + a2;
        self->f0 = 0u;
        self->f4 = 0u;
        self->f8 = 0u;
        func_08B9CF6C(game, pointer_cast<Object_08B9BD70>(self), begin, 0u);
        return self;
    }
}

GT_FUNCTION(0x08B9D000u, func_08B9D000, Word, (Game &game, Ptr<Object_08B9BD70> out)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_08B9D000_object> object = static_cast<u32>(func_08B62344(game, 8u));
    object->f4 = 0u;
    out->f0 = 0u;
    out->f4 = 0u;
    out->f8 = 0u;
    func_08B9CF6C(game, out, object, 0u);
    out->f8 = 1u;
    return out;
}

GT_FUNCTION(0x08B9D054u, func_08B9D054, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9CEBC(game);
}

GT_FUNCTION(0x08B9D070u, func_08B9D070, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CBFF88u;
    return 0x08CBFF88u;
}

GT_FUNCTION(0x08B9D080u, func_08B9D080, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CBFF88u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B9D140u, func_08B9D140, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9D090(game);
}

GT_FUNCTION(0x08B9D1B0u, func_08B9D1B0, Word, (Game &game, Ptr<Object_08B9BD70> a0, Ptr<Object_08B9D1B0_1> a1, u32 a2, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    {
        const Ptr<Object_08B9BD70> self = a0;
        const u32 begin = a1->fC + a2;
        self->f0 = 0u;
        self->f4 = 0u;
        self->f8 = 0u;
        func_08B9D15C(game, self, begin, 0u);
        return self;
    }
}

GT_FUNCTION(0x08B9D280u, func_08B9D280, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9D090(game);
}

GT_FUNCTION(0x08B9D29Cu, func_08B9D29C, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CBFF88u;
    return 0x08CBFF88u;
}

GT_FUNCTION(0x08B9D2ACu, func_08B9D2AC, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CBFF88u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B9D36Cu, func_08B9D36C, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9D2BC(game);
}

GT_FUNCTION(0x08B9D3DCu, func_08B9D3DC, Word, (Game &game, Ptr<Object_08B9BD70> a0, Ptr<Object_08B9D3DC_1> a1, u32 a2, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    {
        const Ptr<Object_08B9BD70> self = a0;
        const u32 begin = a1->fC + a2;
        self->f0 = 0u;
        self->f4 = 0u;
        self->f8 = 0u;
        func_08B9D388(game, self, begin, 0u);
        return self;
    }
}

GT_FUNCTION(0x08B9D4ACu, func_08B9D4AC, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9D2BC(game);
}

GT_FUNCTION(0x08B9D4C8u, func_08B9D4C8, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CBFF88u;
    return 0x08CBFF88u;
}

GT_FUNCTION(0x08B9D4D8u, func_08B9D4D8, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CBFF88u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B9D598u, func_08B9D598, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9D4E8(game);
}

// func_XXXXXXXX (init handle): clears the first nine bytes of a0 and calls the initialiser CALLEE.
GT_FUNCTION(0x08B9D608u, func_08B9D608, Word, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_08B9D608_1> a1, u32 a2, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    const u32 offset = a1->fC;
    self->f0 = 0u;
    const u32 where = a2 + offset;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)func_08B9D5B4(game, self, where, 0u);
    return self;
}

GT_FUNCTION(0x08B9D6D8u, func_08B9D6D8, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9D4E8(game);
}

GT_FUNCTION(0x08B9D6F4u, func_08B9D6F4, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CBFF88u;
    return 0x08CBFF88u;
}

GT_FUNCTION(0x08B9D704u, func_08B9D704, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CBFF88u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B9D7C4u, func_08B9D7C4, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9D714(game);
}

GT_FUNCTION(0x08B9D91Cu, func_08B9D91C, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9D714(game);
}

GT_FUNCTION(0x08B9D938u, func_08B9D938, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CBFF88u;
    return 0x08CBFF88u;
}

GT_FUNCTION(0x08B9D948u, func_08B9D948, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CBFF88u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B9DA08u, func_08B9DA08, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9D958(game);
}

// func_XXXXXXXX (init handle: clears the first nine bytes of a0 and calls the initialiser CALLEE.)
GT_FUNCTION(0x08B9DA78u, func_08B9DA78, Word, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_08B9DA78_1> a1, u32 a2, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    const u32 offset = a1->fC;
    self->f0 = 0u;
    const u32 where = a2 + offset;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)func_08B9DA24(game, self, where, 0u);
    return self;
}

GT_FUNCTION(0x08B9DB48u, func_08B9DB48, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9D958(game);
}

GT_FUNCTION(0x08B9DB64u, func_08B9DB64, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CBFF88u;
    return 0x08CBFF88u;
}

GT_FUNCTION(0x08B9DB74u, func_08B9DB74, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CBFF88u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B9DC34u, func_08B9DC34, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9DB84(game);
}

GT_FUNCTION(0x08B9DCA4u, func_08B9DCA4, Word, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_08B9DCA4_1> a1, u32 a2, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    const u32 offset = a1->fC;
    self->f0 = 0u;
    const u32 where = a2 + offset;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)func_08B9DC50(game, self, where, 0u);
    return self;
}

GT_FUNCTION(0x08B9DD74u, func_08B9DD74, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9DB84(game);
}

GT_FUNCTION(0x08B9DD90u, func_08B9DD90, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CBFF88u;
    return 0x08CBFF88u;
}

GT_FUNCTION(0x08B9DDA0u, func_08B9DDA0, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CBFF88u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B9DEB4u, func_08B9DEB4, Word, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_08B9DEB4_1> a1, u32 a2, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    const u32 offset = a1->fC;
    self->f0 = 0u;
    const u32 where = a2 + offset;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)func_08B9DE60(game, self, where, 0u);
    return self;
}

GT_FUNCTION(0x08B9DEF4u, func_08B9DEF4, Word, (Game &game, Ptr<Object_08B9BD70> out)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_08B9DEF4_object> object = static_cast<u32>(func_08B62344(game, 8u));
    object->f4 = 0u;
    out->f0 = 0u;
    out->f4 = 0u;
    out->f8 = 0u;
    func_08B9DE60(game, out, object, 0u);
    out->f8 = 1u;
    return out;
}

GT_FUNCTION(0x08B9DF48u, func_08B9DF48, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9DDB0(game);
}

GT_FUNCTION(0x08B9DF64u, func_08B9DF64, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9DDB0(game);
}

GT_FUNCTION(0x08B9DF80u, func_08B9DF80, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9DDB0(game);
}

GT_FUNCTION(0x08B9DF9Cu, func_08B9DF9C, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9DDB0(game);
}

GT_FUNCTION(0x08B9DFB8u, func_08B9DFB8, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9DDB0(game);
}

GT_FUNCTION(0x08B9DFD4u, func_08B9DFD4, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9DDB0(game);
}

GT_FUNCTION(0x08B9DFF0u, func_08B9DFF0, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9DDB0(game);
}

GT_FUNCTION(0x08B9E00Cu, func_08B9E00C, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9DDB0(game);
}

GT_FUNCTION(0x08B9E028u, func_08B9E028, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9DDB0(game);
}

GT_FUNCTION(0x08B9E044u, func_08B9E044, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9DDB0(game);
}

GT_FUNCTION(0x08B9E060u, func_08B9E060, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9DDB0(game);
}

GT_FUNCTION(0x08B9E07Cu, func_08B9E07C, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9DDB0(game);
}

GT_FUNCTION(0x08B9E098u, func_08B9E098, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9DDB0(game);
}

GT_FUNCTION(0x08B9E0B4u, func_08B9E0B4, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9DDB0(game);
}

GT_FUNCTION(0x08B9E0D0u, func_08B9E0D0, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9DDB0(game);
}

GT_FUNCTION(0x08B9E0ECu, func_08B9E0EC, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9DDB0(game);
}

GT_FUNCTION(0x08B9E108u, func_08B9E108, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9DDB0(game);
}

GT_FUNCTION(0x08B9E124u, func_08B9E124, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9DDB0(game);
}

GT_FUNCTION(0x08B9E140u, func_08B9E140, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9DDB0(game);
}

GT_FUNCTION(0x08B9E15Cu, func_08B9E15C, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9DDB0(game);
}

GT_FUNCTION(0x08B9E178u, func_08B9E178, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9DDB0(game);
}

GT_FUNCTION(0x08B9E194u, func_08B9E194, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9DDB0(game);
}

GT_FUNCTION(0x08B9E1B0u, func_08B9E1B0, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9DDB0(game);
}

GT_FUNCTION(0x08B9E1CCu, func_08B9E1CC, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9DDB0(game);
}

GT_FUNCTION(0x08B9E1E8u, func_08B9E1E8, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CBFF88u;
    return 0x08CBFF88u;
}

GT_FUNCTION(0x08B9E1F8u, func_08B9E1F8, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CBFF88u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B9E2B8u, func_08B9E2B8, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9E208(game);
}

GT_FUNCTION(0x08B9E45Cu, func_08B9E45C, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CBFF88u;
    return 0x08CBFF88u;
}

GT_FUNCTION(0x08B9E46Cu, func_08B9E46C, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CBFF88u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B9E52Cu, func_08B9E52C, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9E47C(game);
}

GT_FUNCTION(0x08B9E59Cu, func_08B9E59C, Word, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_08B9E59C_1> a1, u32 a2, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    const u32 offset = a1->fC;
    self->f0 = 0u;
    const u32 where = a2 + offset;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)func_08B9E548(game, self, where, 0u);
    return self;
}

GT_FUNCTION(0x08B9E66Cu, func_08B9E66C, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9E47C(game);
}

GT_FUNCTION(0x08B9E688u, func_08B9E688, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CBFF88u;
    return 0x08CBFF88u;
}

GT_FUNCTION(0x08B9E698u, func_08B9E698, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CBFF88u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B9E758u, func_08B9E758, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9E6A8(game);
}

GT_FUNCTION(0x08B9E7C8u, func_08B9E7C8, Word, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_08B9E7C8_1> a1, u32 a2, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    const u32 offset = a1->fC;
    self->f0 = 0u;
    const u32 where = a2 + offset;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)func_08B9E774(game, self, where, 0u);
    return self;
}

GT_FUNCTION(0x08B9E898u, func_08B9E898, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9E6A8(game);
}

GT_FUNCTION(0x08B9E8B4u, func_08B9E8B4, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CBFF88u;
    return 0x08CBFF88u;
}

GT_FUNCTION(0x08B9E8C4u, func_08B9E8C4, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CBFF88u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B9E9D8u, func_08B9E9D8, Word, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_08B9E9D8_1> a1, u32 a2, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    const u32 offset = a1->fC;
    self->f0 = 0u;
    const u32 where = a2 + offset;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)func_08B9E984(game, self, where, 0u);
    return self;
}

GT_FUNCTION(0x08B9EA18u, func_08B9EA18, Word, (Game &game, Ptr<Object_08B9BD70> out)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_08B9EA18_object> object = static_cast<u32>(func_08B62344(game, 8u));
    object->f4 = 0u;
    out->f0 = 0u;
    out->f4 = 0u;
    out->f8 = 0u;
    func_08B9E984(game, out, object, 0u);
    out->f8 = 1u;
    return out;
}

GT_FUNCTION(0x08B9EA6Cu, func_08B9EA6C, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9E8D4(game);
}

GT_FUNCTION(0x08B9EA88u, func_08B9EA88, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CBFF88u;
    return 0x08CBFF88u;
}

GT_FUNCTION(0x08B9EA98u, func_08B9EA98, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CBFF88u;
    func_08B64654(game, self);
}

// 0x08B9EC14 (a0 = a 16-byte source; v0 = the copy): allocates 16 bytes through 0x08B62344, writes the vtable 0x08CC0D38 and
// the source's words at +4, +8 and +0xC.
GT_FUNCTION(0x08B9EC14u, func_08B9EC14, Word, (Game &game, Ptr<Object_08B9C938> source)) {
    {
        Frame frame(game, 0x10u);
        const Ptr<Object_08B9C938> block = static_cast<u32>(func_08B62344(game, 0x10u));
        const u32 second = source->f4;
        const u32 third = source->f8;
        const u32 fourth = source->fC;
        block->f0 = 0x08CC0D38u;
        block->f4 = second;
        block->f8 = third;
        block->fC = fourth;
        return block;
    }
}

GT_FUNCTION(0x08B9EE08u, func_08B9EE08, Word, (Game &game, Ptr<Object_08B9CB90> a0)) {
    Ptr<Object_08B9CB90> result = 0u;
    Frame frame(game, 0x10u);
    {
        const Ptr<Object_08B9CB90> self = a0;
        const Ptr<Object_08B9CB90> object = static_cast<u32>(func_08B62344(game, 8u)); result = object;
        object->f0 = 0x08CC0140u;
        if (false) put8(game, object + 4u, u8_at(game, self + 4u));
        else object->f4 = self->f4;
    }
    return result;
}

GT_FUNCTION(0x08B9EE44u, func_08B9EE44, Word, (Game &game, Ptr<Object_08B9CAC8> a0)) {
    Ptr<Object_08B9CAC8> result = 0u;
    Frame frame(game, 0x10u);
    {
        const Ptr<Object_08B9CAC8> self = a0;
        const Ptr<Object_08B9CAC8> object = static_cast<u32>(func_08B62344(game, 8u)); result = object;
        object->f0 = 0x08CC0058u;
        if (false) put8(game, object + 4u, u8_at(game, self + 4u));
        else object->f4 = self->f4;
    }
    return result;
}

GT_FUNCTION(0x08B9EEBCu, func_08B9EEBC, Word, (Game &game, Ptr<Object_08B9C130> a0)) {
    Ptr<Object_08B9C130> result = 0u;
    Frame frame(game, 0x10u);
    {
        const Ptr<Object_08B9C130> self = a0;
        const Ptr<Object_08B9C130> object = static_cast<u32>(func_08B62344(game, 8u)); result = object;
        object->f0 = 0x08CC0010u;
        if (false) put8(game, object + 4u, u8_at(game, self + 4u));
        else object->f4 = self->f4;
    }
    return result;
}

GT_FUNCTION(0x08B9EEF8u, func_08B9EEF8, Word, (Game &game, Ptr<Object_08B9C5E0> a0)) {
    Ptr<Object_08B9C5E0> result = 0u;
    Frame frame(game, 0x10u);
    {
        const Ptr<Object_08B9C5E0> self = a0;
        const Ptr<Object_08B9C5E0> object = static_cast<u32>(func_08B62344(game, 8u)); result = object;
        object->f0 = 0x08CC0EB8u;
        if (true) object->f4 = self->f4;
        else put(game, object + 4u, word(game, self + 4u));
    }
    return result;
}

GT_FUNCTION(0x08B9EF34u, func_08B9EF34, Word, (Game &game, Ptr<Object_08B9C5E0> a0)) {
    a0->f0 = 0x08CBFF70u;
    return 0x08CBFF70u;
}

GT_FUNCTION(0x08B9EF44u, func_08B9EF44, Void, (Game &game, Ptr<Object_08B9C5E0> self)) {
    self->f0 = 0x08CBFF70u;
    func_08B64654(game, self);
}

// Replaces the slot's holder with a new one of a byte value; the old one is deleted through its vtable.
GT_FUNCTION(0x08B9EF54u, func_08B9EF54, Word, (Game &game, u32, Ptr<Object_08B9EF54_1> slot, Ptr<u8> source)) {
    u32 previous;
    u32 table;
    u32 destructor;
    {
        Frame frame(game, 0x10u);
        const Ptr<Object_08B9C5E0> object = static_cast<u32>(func_08B62344(game, 0x8u));
        object->f0 = 0x08CC0EB8u;
        object->f4 = *source;
        previous = slot->f0;
        slot->f0 = object;
        if (previous == 0u) return object;
        table = Ptr<Object_08B9C5E0>(previous)->f0;
        destructor = Ptr<Object_08B9EF54_table>(table)->f4;
    }
    low_word_before(game, table);
    return call_address(game, destructor, {previous}).v0;
}

GT_FUNCTION(0x08B9EFC8u, func_08B9EFC8, Word, (Game &game, Ptr<Object_08B9C6A8> a0)) {
    a0->f0 = 0x08CBFF70u;
    return 0x08CBFF70u;
}

GT_FUNCTION(0x08B9EFD8u, func_08B9EFD8, Void, (Game &game, Ptr<Object_08B9C6A8> self)) {
    self->f0 = 0x08CBFF70u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B9F074u, func_08B9F074, Word, (Game &game, Ptr<Object_08B9C938> a0)) {
    a0->f0 = 0x08CBFF70u;
    return 0x08CBFF70u;
}

GT_FUNCTION(0x08B9F084u, func_08B9F084, Void, (Game &game, Ptr<Object_08B9C938> self)) {
    self->f0 = 0x08CBFF70u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B9F094u, func_08B9F094, Word, (Game &game, u32, Ptr<Object_08B9F094_1> slot, Ptr<Object_08B9F094_2> source)) {
    // Allocates a holder object, fills it from the source and puts it in the slot; the previous one is released.
    Frame frame(game, 0x10);
    const Ptr<Object_08B9C938> object = static_cast<u32>(func_08B62344(game, 0x10));
    object->f0 = 0x08CC0D38u;
    const u32 third = source->f8;
    const u32 first = source->f0;
    const u32 second = source->f4;
    object->fC = third;
    object->f4 = first;
    object->f8 = second;
    const Ptr<Object_08B9C938> previous = slot->f0;
    slot->f0 = object;
    if (previous != 0) {
        const u32 table = previous->f0;
        low_word_before(game, table);
        frame.close();
        return call_table(game, table, 0x4, {previous}).v0;
    }
    return object;
}

GT_FUNCTION(0x08B9F118u, func_08B9F118, Word, (Game &game, Ptr<Object_08B9C518> a0)) {
    a0->f0 = 0x08CBFF70u;
    return 0x08CBFF70u;
}

GT_FUNCTION(0x08B9F128u, func_08B9F128, Void, (Game &game, Ptr<Object_08B9C518> self)) {
    self->f0 = 0x08CBFF70u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B9F1C4u, func_08B9F1C4, Word, (Game &game, Ptr<Object_08B9C450> a0)) {
    a0->f0 = 0x08CBFF70u;
    return 0x08CBFF70u;
}

GT_FUNCTION(0x08B9F1D4u, func_08B9F1D4, Void, (Game &game, Ptr<Object_08B9C450> self)) {
    self->f0 = 0x08CBFF70u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B9F1E4u, func_08B9F1E4, Void, (Game &game, u32, Ptr<Object_08B9F1E4_1> slot, u32 from)) {
    // Boxes a copy of the structure in a2 and swaps the box into the slot at a1, deleting the old one.
    Ptr<Object_08B9C450> old = 0u;
    u32 last = 0u;
    {
        Frame frame(game, 0x10u);
        const Ptr<Object_08B9C450> box = static_cast<u32>(func_08B62344(game, 0x78u));
        box->f0 = 0x08CC07F8u;
        Ptr<Object_08B9ECB4_from> to = address_of(box->f4);
        const u32 end = from + 0x70u;
        do {
            const u32 w0 = word(game, from);
            const u32 w1 = word(game, from + 4u);
            const u32 w2 = word(game, from + 8u);
            const u32 w3 = word(game, from + 0xCu);
            to->f0 = w0;
            to->f4 = w1;
            to->f8 = w2;
            to->fC = w3;
            from += 0x10u;
            ++to;
        } while (from != end);
        last = word(game, from);
        to->f0 = last;
        old = slot->f0;
        slot->f0 = box;
    }
    if (old != 0u) {
        const Ptr<Object_08B9F1E4_table> table = old->f0;
        call_address(game, table->f4, {old});
    }
}

GT_FUNCTION(0x08B9F28Cu, func_08B9F28C, Word, (Game &game, Ptr<Object_08B9C388> a0)) {
    a0->f0 = 0x08CBFF70u;
    return 0x08CBFF70u;
}

GT_FUNCTION(0x08B9F29Cu, func_08B9F29C, Void, (Game &game, Ptr<Object_08B9C388> self)) {
    self->f0 = 0x08CBFF70u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B9F2ACu, func_08B9F2AC, Void, (Game &game, u32, Ptr<Object_08B9F2AC_1> slot, Ptr<Object_08B9F2AC_2> source)) {
    // Boxes the seven words of a2 and swaps the box into the slot at a1, deleting the old one.
    Ptr<Object_08B9C388> old = 0u;
    {
        Frame frame(game, 0x10u);
        const Ptr<Object_08B9C388> box = static_cast<u32>(func_08B62344(game, 0x20u));
        box->f0 = 0x08CC05F8u;
        const u32 w0 = source->f0;
        const u32 w1 = source->f4;
        const u32 w6 = source->f18;
        const u32 w2 = source->f8;
        const u32 w3 = source->fC;
        const u32 w4 = source->f10;
        const u32 w5 = source->f14;
        box->f4[1u] = w1;
        box->f4[0u] = w0;
        box->f4[2u] = w2;
        box->f4[3u] = w3;
        box->f4[4u] = w4;
        box->f4[5u] = w5;
        box->f1C = w6;
        old = slot->f0;
        slot->f0 = box;
    }
    if (old != 0u) {
        const Ptr<Object_08B9F2AC_table> table = old->f0;
        call_address(game, table->f4, {old});
    }
}

GT_FUNCTION(0x08B9F350u, func_08B9F350, Word, (Game &game, Ptr<Object_08B9C2C0> a0)) {
    a0->f0 = 0x08CBFF70u;
    return 0x08CBFF70u;
}

GT_FUNCTION(0x08B9F360u, func_08B9F360, Void, (Game &game, Ptr<Object_08B9C2C0> self)) {
    self->f0 = 0x08CBFF70u;
    func_08B64654(game, self);
}

// func_08B9F2AC with other constants:
GT_FUNCTION(0x08B9F370u, func_08B9F370, Void, (Game &game, u32, Ptr<Object_08B9F370_1> slot, Ptr<Object_08B9F370_2> source)) {
    // Boxes the seven words of a2 and swaps the box into the slot at a1, deleting the old one.
    Ptr<Object_08B9C2C0> old = 0u;
    {
        Frame frame(game, 0x10u);
        const Ptr<Object_08B9C2C0> box = static_cast<u32>(func_08B62344(game, 0x20u));
        box->f0 = 0x08CC0308u;
        const u32 w0 = source->f0;
        const u32 w1 = source->f4;
        const u32 w6 = source->f18;
        const u32 w2 = source->f8;
        const u32 w3 = source->fC;
        const u32 w4 = source->f10;
        const u32 w5 = source->f14;
        box->f8 = w1;
        box->f4 = w0;
        box->fC = w2;
        box->f10 = w3;
        box->f14 = w4;
        box->f18 = w5;
        box->f1C = w6;
        old = slot->f0;
        slot->f0 = box;
    }
    if (old != 0u) {
        const Ptr<Object_08B9F370_table> table = old->f0;
        call_address(game, table->f4, {old});
    }
}

GT_FUNCTION(0x08B9F414u, func_08B9F414, Word, (Game &game, Ptr<Object_08B9C1F8> a0)) {
    a0->f0 = 0x08CBFF70u;
    return 0x08CBFF70u;
}

GT_FUNCTION(0x08B9F424u, func_08B9F424, Void, (Game &game, Ptr<Object_08B9C1F8> self)) {
    self->f0 = 0x08CBFF70u;
    func_08B64654(game, self);
}

// Replaces the slot's holder with a new one of a float value; the old one is deleted through its vtable.
GT_FUNCTION(0x08B9F434u, func_08B9F434, Word, (Game &game, u32, Ptr<Object_08B9F434_1> slot, Ptr<Object_08B9F434_2> source)) {
    u32 previous;
    u32 table;
    u32 destructor;
    {
        Frame frame(game, 0x10u);
        const Ptr<Object_08B9C1F8> object = static_cast<u32>(func_08B62344(game, 0x8u));
        object->f0 = 0x08CC02C0u;
        const u32 bits = source->f0;
        object->f4 = bits;
        previous = slot->f0;
        slot->f0 = object;
        if (previous == 0u) return object;
        table = Ptr<Object_08B9C1F8>(previous)->f0;
        destructor = Ptr<Object_08B9F434_table>(table)->f4;
    }
    low_word_before(game, table);
    return call_address(game, destructor, {previous}).v0;
}

GT_FUNCTION(0x08B9F4A8u, func_08B9F4A8, Word, (Game &game, Ptr<Object_08B9CA00> a0)) {
    a0->f0 = 0x08CBFF70u;
    return 0x08CBFF70u;
}

GT_FUNCTION(0x08B9F4B8u, func_08B9F4B8, Void, (Game &game, Ptr<Object_08B9CA00> self)) {
    self->f0 = 0x08CBFF70u;
    func_08B64654(game, self);
}

// func_08BBC804 with other constants:
GT_FUNCTION(0x08B9F4C8u, func_08B9F4C8, Word, (Game &game, u32, Ptr<Object_08B9F4C8_1> holder_address, Ptr<Object_08B9F4C8_2> source)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_08B9CA00> object = static_cast<u32>(func_08B62344(game, 0x3F0u));
    object->f0 = 0x08CC0200u;
    Ptr<Object_08B9EB88_from> at = address_of(object->f4);
    const Ptr<Object_08B9F4C8_end> end = address_of(source->f3E0);
    for (u32 from = source; from != end; from += 0x10u, ++at) {
        for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(game, at + offset, word(game, from + offset));
    }
    at->f0 = end->f0;
    at->f4 = end->f4;
    at->f8 = end->f8;
    const Ptr<Object_08B9CA00> previous = holder_address->f0;
    holder_address->f0 = object;
    if (previous == 0u) {
        low_word_before(game, end->f8); return end->f8;
    }
    frame.close();
    return call_slot(game, previous, 4u, {previous}).v0;
}

GT_FUNCTION(0x08B9F580u, func_08B9F580, Word, (Game &game, Ptr<Object_08B9CB90> a0)) {
    a0->f0 = 0x08CBFF70u;
    return 0x08CBFF70u;
}

GT_FUNCTION(0x08B9F590u, func_08B9F590, Void, (Game &game, Ptr<Object_08B9CB90> self)) {
    self->f0 = 0x08CBFF70u;
    func_08B64654(game, self);
}

// Replaces the slot's holder with a new one of a word value; the old one is deleted through its vtable.
GT_FUNCTION(0x08B9F5A0u, func_08B9F5A0, Word, (Game &game, u32, Ptr<Object_08B9F5A0_1> slot, Ptr<Object_08B9F5A0_2> source)) {
    u32 previous;
    u32 table;
    u32 destructor;
    {
        Frame frame(game, 0x10u);
        const Ptr<Object_08B9CB90> object = static_cast<u32>(func_08B62344(game, 0x8u));
        object->f0 = 0x08CC0140u;
        object->f4 = source->f0;
        previous = slot->f0;
        slot->f0 = object;
        if (previous == 0u) return object;
        table = Ptr<Object_08B9CB90>(previous)->f0;
        destructor = Ptr<Object_08B9F5A0_table>(table)->f4;
    }
    low_word_before(game, table);
    return call_address(game, destructor, {previous}).v0;
}

GT_FUNCTION(0x08B9F614u, func_08B9F614, Word, (Game &game, Ptr<Object_08B9CAC8> a0)) {
    a0->f0 = 0x08CBFF70u;
    return 0x08CBFF70u;
}

GT_FUNCTION(0x08B9F624u, func_08B9F624, Void, (Game &game, Ptr<Object_08B9CAC8> self)) {
    self->f0 = 0x08CBFF70u;
    func_08B64654(game, self);
}

// func_08B9F5A0 with other constants:
GT_FUNCTION(0x08B9F634u, func_08B9F634, Word, (Game &game, u32, Ptr<Object_08B9F634_1> slot, Ptr<Object_08B9F634_2> source)) {
    u32 previous;
    u32 table;
    u32 destructor;
    {
        Frame frame(game, 0x10u);
        const Ptr<Object_08B9CAC8> object = static_cast<u32>(func_08B62344(game, 0x8u));
        object->f0 = 0x08CC0058u;
        object->f4 = source->f0;
        previous = slot->f0;
        slot->f0 = object;
        if (previous == 0u) return object;
        table = Ptr<Object_08B9CAC8>(previous)->f0;
        destructor = Ptr<Object_08B9F634_table>(table)->f4;
    }
    low_word_before(game, table);
    return call_address(game, destructor, {previous}).v0;
}

GT_FUNCTION(0x08B9F6A8u, func_08B9F6A8, Word, (Game &game, Ptr<Object_08B9C130> a0)) {
    a0->f0 = 0x08CBFF70u;
    return 0x08CBFF70u;
}

GT_FUNCTION(0x08B9F6B8u, func_08B9F6B8, Void, (Game &game, Ptr<Object_08B9C130> self)) {
    self->f0 = 0x08CBFF70u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B9F6C8u, func_08B9F6C8, Word, (Game &game, u32, Ptr<Object_08B9F6C8_1> slot, Ptr<Object_08B9F6C8_2> source)) {
    u32 previous;
    u32 table;
    u32 destructor;
    {
        Frame frame(game, 0x10u);
        const Ptr<Object_08B9C130> object = static_cast<u32>(func_08B62344(game, 0x8u));
        object->f0 = 0x08CC0010u;
        object->f4 = source->f0;
        previous = slot->f0;
        slot->f0 = object;
        if (previous == 0u) return object;
        table = Ptr<Object_08B9C130>(previous)->f0;
        destructor = Ptr<Object_08B9F6C8_table>(table)->f4;
    }
    low_word_before(game, table);
    return call_address(game, destructor, {previous}).v0;
}

GT_FUNCTION(0x08B9F73Cu, func_08B9F73C, Word, (Game &game, Ptr<Object_08B9C770> a0)) {
    a0->f0 = 0x08CBFF70u;
    return 0x08CBFF70u;
}

GT_FUNCTION(0x08B9F74Cu, func_08B9F74C, Void, (Game &game, Ptr<Object_08B9C770> self)) {
    self->f0 = 0x08CBFF70u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B9F75Cu, func_08B9F75C, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CC00C0u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B9F76Cu, func_08B9F76C, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CC00C0u;
    return 0x08CC00C0u;
}

GT_FUNCTION(0x08B9F77Cu, func_08B9F77C, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CC00C0u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B9F78Cu, func_08B9F78C, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CC00C0u;
    return 0x08CC00C0u;
}

GT_FUNCTION(0x08B9F79Cu, func_08B9F79C, Word, (Game &game, Ptr<Object_08B9B0B4> a0)) {
    a0->f0 = 0x08CC00C0u;
    return 0x08CC00C0u;
}

GT_FUNCTION(0x08B9F7ACu, func_08B9F7AC, Void, (Game &game, Ptr<Object_08B9B0B4> self)) {
    self->f0 = 0x08CC00C0u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B9F7BCu, func_08B9F7BC, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CC00C0u;
    return 0x08CC00C0u;
}

GT_FUNCTION(0x08B9F7CCu, func_08B9F7CC, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CC00C0u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B9F7DCu, func_08B9F7DC, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CC00C0u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B9F7ECu, func_08B9F7EC, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CC00C0u;
    return 0x08CC00C0u;
}

GT_FUNCTION(0x08B9F7FCu, func_08B9F7FC, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CC00C0u;
    return 0x08CC00C0u;
}

GT_FUNCTION(0x08B9F80Cu, func_08B9F80C, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CC00C0u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B9F81Cu, func_08B9F81C, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CC00C0u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B9F82Cu, func_08B9F82C, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CC00C0u;
    return 0x08CC00C0u;
}

GT_FUNCTION(0x08B9F83Cu, func_08B9F83C, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CC00C0u;
    return 0x08CC00C0u;
}

GT_FUNCTION(0x08B9F84Cu, func_08B9F84C, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CC00C0u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B9F85Cu, func_08B9F85C, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CC00C0u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B9F86Cu, func_08B9F86C, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CC00C0u;
    return 0x08CC00C0u;
}

GT_FUNCTION(0x08B9F87Cu, func_08B9F87C, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CC00C0u;
    return 0x08CC00C0u;
}

GT_FUNCTION(0x08B9F88Cu, func_08B9F88C, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CC00C0u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B9F89Cu, func_08B9F89C, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CC00C0u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B9F8ACu, func_08B9F8AC, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CC00C0u;
    return 0x08CC00C0u;
}

GT_FUNCTION(0x08B9F8BCu, func_08B9F8BC, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CC00C0u;
    return 0x08CC00C0u;
}

GT_FUNCTION(0x08B9F8CCu, func_08B9F8CC, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CC00C0u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B9F8DCu, func_08B9F8DC, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CC00C0u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B9F8ECu, func_08B9F8EC, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CC00C0u;
    return 0x08CC00C0u;
}

GT_FUNCTION(0x08B9F8FCu, func_08B9F8FC, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CC00C0u;
    return 0x08CC00C0u;
}

GT_FUNCTION(0x08B9F90Cu, func_08B9F90C, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CC00C0u;
    func_08B64654(game, self);
}

// Guarded static object, constructor with a size of 12 (35 instructions; batch 76's "no size" shape with the constructor's third argument 0xC):
// `static T x(source, 0xC);` inside a function. If the guard byte is 0 and func_08B6441C(guard) lets this caller build it, object != 0: constructor(object,
// source, 0xC), object[0] = vtable (stored before the next call runs), registrar() (the accessor of another function-local static; it reads no argument);
// then the tail call func_08B64494(guard).
// v0 is hi(guard) when the guard byte is already set, 0 when the acquire fails, else whatever the release leaves.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): func_08B6441C answering 0 (the beqz lands on the epilogue with v0 = 0; its delay slot
// only sets v1 = the object's address).
GT_FUNCTION(0x08B9F960u, func_08B9F960, Void, (Game &game)) {
    constexpr Ptr<s8> guard = 0x08D754A8u;
    constexpr Ptr<Object_08B9B0B4> object = 0x08D75B8Cu;
    {
        Frame frame(game, 0x10u);
        if (*guard != 0) {
            return;
        }
        if (static_cast<u32>(func_08B6441C(game, guard)) == 0u) {
            return;
        }
        func_08B9F91C(game, object, 0x08CA016Cu, 0xCu);
        object->f0 = 0x08CC0E60u;
        func_08B9D1F0(game);
    }
    func_08B64494(game, pointer_cast<Object_08B64494>(guard));
}

GT_FUNCTION(0x08B9F9ECu, func_08B9F9EC, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CC00C0u;
    return 0x08CC00C0u;
}

GT_FUNCTION(0x08B9F9FCu, func_08B9F9FC, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CC00C0u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B9FADCu, func_08B9FADC, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CC00C0u;
    return 0x08CC00C0u;
}

GT_FUNCTION(0x08B9FAECu, func_08B9FAEC, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CC00C0u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B9FBCCu, func_08B9FBCC, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CC00C0u;
    return 0x08CC00C0u;
}

GT_FUNCTION(0x08B9FBDCu, func_08B9FBDC, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CC00C0u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B9FD44u, func_08B9FD44, Word, (Game &game, Ptr<Object_08B9BD70> handle)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_08B9FD44_node> node = static_cast<u32>(func_08B62344(game, 0x14u));
    func_08B9FC30(game);
    node->f8 = 0u;
    node->f4 = 0u;
    node->f0 = 0u;
    func_08B9FB40(game);
    func_08B9F960(game);
    node->fC = 1u;
    node->f0 = 0u;
    node->f4 = 0u;
    node->f8 = 0u;
    node->f10 = 0u;
    handle->f0 = 0u;
    handle->f4 = 0u;
    handle->f8 = 0u;
    func_08B9D15C(game, handle, node, 0u);
    handle->f8 = 1u;
    return handle;
}

GT_FUNCTION(0x08B9FDE0u, func_08B9FDE0, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CC00C0u;
    return 0x08CC00C0u;
}

GT_FUNCTION(0x08B9FDF0u, func_08B9FDF0, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CC00C0u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B9FF4Cu, func_08B9FF4C, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CC00C0u;
    return 0x08CC00C0u;
}

GT_FUNCTION(0x08B9FF5Cu, func_08B9FF5C, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CC00C0u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B9FFB0u, func_08B9FFB0, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CC00C0u;
    return 0x08CC00C0u;
}

GT_FUNCTION(0x08B9FFC0u, func_08B9FFC0, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CC00C0u;
    func_08B64654(game, self);
}

} // namespace gt::game
