// Functions from 08B88000 on, in address order.
#include "gt/functions/0880.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08B88008u, func_08B88008, Word, (Game &)) {
    return 240u;
}

GT_FUNCTION(0x08B88010u, func_08B88010, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_0880A4F4(game);
    return value;
}

GT_FUNCTION(0x08B8802Cu, func_08B8802C, Word, (Game &)) {
    return 0x08C87D18u;
}

GT_FUNCTION(0x08B88038u, func_08B88038, Word, (Game &)) {
    return 240u;
}

GT_FUNCTION(0x08B88040u, func_08B88040, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_0880B5CC(game);
    return value;
}

GT_FUNCTION(0x08B8805Cu, func_08B8805C, Word, (Game &)) {
    return 0x08C87D18u;
}

GT_FUNCTION(0x08B88068u, func_08B88068, Word, (Game &)) {
    return 240u;
}

GT_FUNCTION(0x08B88070u, func_08B88070, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_0880AA10(game);
    return value;
}

GT_FUNCTION(0x08B8808Cu, func_08B8808C, Word, (Game &)) {
    return 0x08C87D1Cu;
}

GT_FUNCTION(0x08B88098u, func_08B88098, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08B880A0u, func_08B880A0, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_089F0BF0(game);
    return value;
}

GT_FUNCTION(0x08B880BCu, func_08B880BC, Word, (Game &)) {
    return 0x08C87D1Cu;
}

GT_FUNCTION(0x08B880C8u, func_08B880C8, Word, (Game &)) {
    return 40u;
}

GT_FUNCTION(0x08B880D0u, func_08B880D0, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08973B48(game);
    return value;
}

GT_FUNCTION(0x08B880ECu, func_08B880EC, Word, (Game &)) {
    return 0x08C87D1Cu;
}

GT_FUNCTION(0x08B880F8u, func_08B880F8, Word, (Game &)) {
    return 288u;
}

GT_FUNCTION(0x08B88100u, func_08B88100, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B88108u, func_08B88108, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08A0CF80(game);
    return value;
}

GT_FUNCTION(0x08B88124u, func_08B88124, Word, (Game &)) {
    return 0x08C87D1Cu;
}

GT_FUNCTION(0x08B88130u, func_08B88130, Word, (Game &)) {
    return 288u;
}

GT_FUNCTION(0x08B88138u, func_08B88138, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_089A24E4(game);
    return value;
}

GT_FUNCTION(0x08B88154u, func_08B88154, Word, (Game &)) {
    return 0x08C87D1Cu;
}

GT_FUNCTION(0x08B88160u, func_08B88160, Word, (Game &)) {
    return 400u;
}

GT_FUNCTION(0x08B88168u, func_08B88168, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B88170u, func_08B88170, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_089A2B50(game);
    return value;
}

GT_FUNCTION(0x08B8818Cu, func_08B8818C, Word, (Game &)) {
    return 0x08C87D1Cu;
}

GT_FUNCTION(0x08B88198u, func_08B88198, Word, (Game &)) {
    return 60u;
}

GT_FUNCTION(0x08B881A0u, func_08B881A0, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_089A6920(game);
    return value;
}

GT_FUNCTION(0x08B881BCu, func_08B881BC, Word, (Game &)) {
    return 0x08C87D1Cu;
}

GT_FUNCTION(0x08B881C8u, func_08B881C8, Word, (Game &)) {
    return 288u;
}

GT_FUNCTION(0x08B881D0u, func_08B881D0, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08A0355C(game);
    return value;
}

GT_FUNCTION(0x08B881ECu, func_08B881EC, Word, (Game &)) {
    return 0x08C87D1Cu;
}

GT_FUNCTION(0x08B881F8u, func_08B881F8, Word, (Game &)) {
    return 304u;
}

GT_FUNCTION(0x08B88200u, func_08B88200, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B88208u, func_08B88208, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_089B3404(game);
    return value;
}

GT_FUNCTION(0x08B88224u, func_08B88224, Word, (Game &)) {
    return 0x08C87D1Cu;
}

GT_FUNCTION(0x08B88230u, func_08B88230, Word, (Game &)) {
    return 384u;
}

GT_FUNCTION(0x08B88238u, func_08B88238, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B88240u, func_08B88240, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_089A88B8(game);
    return value;
}

GT_FUNCTION(0x08B8825Cu, func_08B8825C, Word, (Game &)) {
    return 0x08C87D1Cu;
}

GT_FUNCTION(0x08B88268u, func_08B88268, Word, (Game &)) {
    return 528u;
}

GT_FUNCTION(0x08B88270u, func_08B88270, Void, (Game &)) {
}

GT_FUNCTION(0x08B88278u, func_08B88278, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_0897721C(game);
    return value;
}

GT_FUNCTION(0x08B88294u, func_08B88294, Word, (Game &)) {
    return 0x08C87D1Cu;
}

GT_FUNCTION(0x08B882A0u, func_08B882A0, Word, (Game &)) {
    return 128u;
}

GT_FUNCTION(0x08B882A8u, func_08B882A8, Void, (Game &)) {
}

GT_FUNCTION(0x08B882B0u, func_08B882B0, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_089C40A0(game);
    return value;
}

GT_FUNCTION(0x08B882CCu, func_08B882CC, Word, (Game &)) {
    return 0x08C87D1Cu;
}

GT_FUNCTION(0x08B882D8u, func_08B882D8, Word, (Game &)) {
    return 56u;
}

GT_FUNCTION(0x08B882E0u, func_08B882E0, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08A3A2CC(game);
    return value;
}

// func_08B882FC(object): a deleting destructor. The vtable D_08CBAF98 goes into object[0]; the members at +0x34, +0x30, +0x2C, +0x28, +0x24, +0x20 and +0x14 are destroyed by func_08A5B9EC,
// func_08A780B0(object) follows and the tail call is func_08A5BC54(object, 0x3C, 4) (the free).
GT_FUNCTION(0x08B882FCu, func_08B882FC, Void, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        put(game, object, 0x08CBAF98u);
        for (const u32 offset : {0x34u, 0x30u, 0x2Cu, 0x28u, 0x24u, 0x20u, 0x14u}) (void)gt_core_holder_destroy(game, object + offset);
        func_08A780B0(game, object);
    }
    func_08A5BC54(game, object);
}

GT_FUNCTION(0x08B883DCu, func_08B883DC, Word, (Game &)) {
    return 0x08C87D28u;
}

GT_FUNCTION(0x08B883E8u, func_08B883E8, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08B883F0u, func_08B883F0, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08A2A110(game);
    return value;
}

GT_FUNCTION(0x08B8840Cu, func_08B8840C, Word, (Game &)) {
    return 0x08C87D28u;
}

GT_FUNCTION(0x08B88418u, func_08B88418, Word, (Game &)) {
    return 32u;
}

GT_FUNCTION(0x08B88420u, func_08B88420, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_088292D0(game);
    return value;
}

GT_FUNCTION(0x08B8843Cu, func_08B8843C, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBBCE8u);
    return 0x08CBBCE8u;
}

GT_FUNCTION(0x08B8844Cu, func_08B8844C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBBCE8u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B8845Cu, func_08B8845C, Void, (Game &game, u32, u32 a1)) {
    func_08B64654(game, a1);
}

GT_FUNCTION(0x08B884DCu, func_08B884DC, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBBCE8u);
    return 0x08CBBCE8u;
}

GT_FUNCTION(0x08B884ECu, func_08B884EC, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBBCE8u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B884FCu, func_08B884FC, Word, (Game &game, u32 a0)) {
    return func_0880A048(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08B88504u, func_08B88504, Void, (Game &game, u32 a0)) {
    func_0880A0B4(game, a0 + 0xFFFFFFC8u);
}

// func_XXXXXXXX (new_holder): see new_holder.
GT_FUNCTION(0x08B8850Cu, func_08B8850C, Word, (Game &game, u32 target, u32 source, u32 extra)) {
    Frame frame(game, 0x30u);
    const u32 object = func_08A5BC20(game, 24u, 4u);
    (void)func_08A86BDC(game, object, source);
    put(game, object, 0x08CD4658u);
    put(game, object + 0x14u, extra);
    put(game, frame.at(0u), object);
    (void)func_08A5D414(game, frame.at(4u), frame.at(0u));
    (void)func_08A7C5C8(game, target, frame.at(4u));
    return gt_core_holder_destroy(game, frame.at(4u));
}

GT_FUNCTION(0x08B885A0u, func_08B885A0, Word, (Game &game, u32 a0)) {
    return func_0880A8C0(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08B885A8u, func_08B885A8, Void, (Game &game, u32 a0)) {
    func_0880A8DC(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08B885B0u, func_08B885B0, Word, (Game &)) {
    return 0x08C87D38u;
}

GT_FUNCTION(0x08B885BCu, func_08B885BC, Word, (Game &)) {
    return 32u;
}

GT_FUNCTION(0x08B885C4u, func_08B885C4, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B885CCu, func_08B885CC, Word, (Game &)) {
    return 6u;
}

GT_FUNCTION(0x08B885D4u, func_08B885D4, Word, (Game &game)) {
    return word(game, 0x08CDF7F0u);
}

GT_FUNCTION(0x08B885E0u, func_08B885E0, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B885E8u, func_08B885E8, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08B885F0u, func_08B885F0, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08A82A5C(game);
    return value;
}

GT_FUNCTION(0x08B8860Cu, func_08B8860C, Word, (Game &)) {
    return 0x08C87D38u;
}

GT_FUNCTION(0x08B88618u, func_08B88618, Word, (Game &)) {
    return 64u;
}

GT_FUNCTION(0x08B88620u, func_08B88620, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B88628u, func_08B88628, Word, (Game &)) {
    return 4u;
}

GT_FUNCTION(0x08B88630u, func_08B88630, Void, (Game &)) {
}

GT_FUNCTION(0x08B88638u, func_08B88638, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08A03A78(game);
    return value;
}

GT_FUNCTION(0x08B88654u, func_08B88654, Word, (Game &)) {
    return 0x08C87D38u;
}

GT_FUNCTION(0x08B88660u, func_08B88660, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08B88668u, func_08B88668, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B88670u, func_08B88670, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08B88678u, func_08B88678, Word, (Game &game)) {
    return word(game, 0x08CDF7DCu);
}

GT_FUNCTION(0x08B88684u, func_08B88684, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B8868Cu, func_08B8868C, Word, (Game &)) {
    return 4u;
}

GT_FUNCTION(0x08B88694u, func_08B88694, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08A87684(game);
    return value;
}

GT_FUNCTION(0x08B886B0u, func_08B886B0, Word, (Game &)) {
    return 0x08C87D38u;
}

GT_FUNCTION(0x08B886BCu, func_08B886BC, Word, (Game &)) {
    return 512u;
}

GT_FUNCTION(0x08B88708u, func_08B88708, Float, (Game &game, u32 self)) {
    return float_at(game, self + 268u);
}

// Sets the pair at +0x10C: the float and a -1 index.
GT_FUNCTION(0x08B88710u, func_08B88710, Word, (Game &game, u32 a0, float f0)) {
    const u32 member = a0 + 0x100u;
    put(game, member + 0x10u, 0xFFFFFFFFu);
    put_float(game, member + 0xCu, f0);
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B88724u, func_08B88724, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08988ED8(game);
    return value;
}

GT_FUNCTION(0x08B88740u, func_08B88740, Word, (Game &)) {
    return 0x08C87D38u;
}

GT_FUNCTION(0x08B8874Cu, func_08B8874C, Word, (Game &)) {
    return 432u;
}

GT_FUNCTION(0x08B88754u, func_08B88754, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08A06E14(game);
    return value;
}

GT_FUNCTION(0x08B88770u, func_08B88770, Word, (Game &)) {
    return 0x08C87D38u;
}

GT_FUNCTION(0x08B8877Cu, func_08B8877C, Word, (Game &)) {
    return 560u;
}

GT_FUNCTION(0x08B88784u, func_08B88784, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_089DF9E4(game);
    return value;
}

GT_FUNCTION(0x08B887A0u, func_08B887A0, Word, (Game &)) {
    return 0x08C87D38u;
}

GT_FUNCTION(0x08B887ACu, func_08B887AC, Word, (Game &)) {
    return 448u;
}

GT_FUNCTION(0x08B887B4u, func_08B887B4, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_089DA8B0(game);
    return value;
}

GT_FUNCTION(0x08B887D0u, func_08B887D0, Word, (Game &)) {
    return 0x08C87D38u;
}

GT_FUNCTION(0x08B887DCu, func_08B887DC, Word, (Game &)) {
    return 32u;
}

// func_08B887E4(o) -> whether the virtual +0x114 answers nonzero.
GT_FUNCTION(0x08B887E4u, func_08B887E4, Word, (Game &game, u32 o)) {
    Frame frame(game, 0x10u);
    return call_pointer(game, word(game, word(game, o) + 276u), {o}).v0 != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08B8880Cu, func_08B8880C, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_089B9E60(game);
    return value;
}

GT_FUNCTION(0x08B88828u, func_08B88828, Word, (Game &)) {
    return 0x08C87D38u;
}

GT_FUNCTION(0x08B88834u, func_08B88834, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08B8883Cu, func_08B8883C, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_0899C210(game);
    return value;
}

// The object at +0x20 when it has something at +4, else null.
GT_FUNCTION(0x08B88858u, func_08B88858, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x20u);
    u32 result = 0u;
    if (object != 0u && word(game, object + 0x4u) != 0u) result = object;
    return result;
}

GT_FUNCTION(0x08B8887Cu, func_08B8887C, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBCBE8u);
    return 0x08CBCBE8u;
}

GT_FUNCTION(0x08B8888Cu, func_08B8888C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBCBE8u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B8889Cu, func_08B8889C, Void, (Game &game, u32, u32 a1)) {
    func_08B64654(game, a1);
}

GT_FUNCTION(0x08B888A4u, func_08B888A4, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), a1);
    func_08A76AAC(game, self, frame.at(0u));
    return self;
}

GT_FUNCTION(0x08B888D4u, func_08B888D4, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), a1);
    func_08A76AAC(game, self, frame.at(0u));
    return self;
}

// 0x08B88904
GT_FUNCTION(0x08B88904u, func_08B88904, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D74FF8u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D74FF8u)) != 0u) {
        put(game, 0x08D75000u, 0x08CBCBD0u);
        func_08B64494(game, 0x08D74FF8u);
    }
    return 0x08D75000u;
}

GT_FUNCTION(0x08B88A28u, func_08B88A28, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBCBE8u);
    return 0x08CBCBE8u;
}

GT_FUNCTION(0x08B88A38u, func_08B88A38, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBCBE8u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B88A48u, func_08B88A48, Word, (Game &game, u32 a0)) {
    return func_0880AEC4(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08B88A50u, func_08B88A50, Void, (Game &game, u32 a0)) {
    func_0880AF30(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08B88A58u, func_08B88A58, Word, (Game &)) {
    return 0x08C87D44u;
}

GT_FUNCTION(0x08B88A64u, func_08B88A64, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08B88A6Cu, func_08B88A6C, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B88A74u, func_08B88A74, Word, (Game &game)) {
    return word(game, 0x08CDF800u);
}

GT_FUNCTION(0x08B88A80u, func_08B88A80, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), a1);
    func_08A76AAC(game, self, frame.at(0u));
    return self;
}

// 0x08B88AB0: the object's vtable slot 0x30 gives a flag at +0x14 (1 when non-zero).
GT_FUNCTION(0x08B88AB0u, func_08B88AB0, Word, (Game &game, u32 self, u32 holder)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 result = call_virtual(game, object, 0x30u, {object}).v0;
    const u32 flag = result != 0u ? 1u : 0u;
    put8(game, self + 0x14u, flag);
    return flag;
}

GT_FUNCTION(0x08B88B08u, func_08B88B08, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B88B10u, func_08B88B10, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B88B18u, func_08B88B18, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08A97338(game);
    return value;
}

GT_FUNCTION(0x08B88B34u, func_08B88B34, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBCDC0u);
    return 0x08CBCDC0u;
}

GT_FUNCTION(0x08B88B44u, func_08B88B44, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBCDC0u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B88B54u, func_08B88B54, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBCD78u);
    return func_08B1E11C(game, self);
}

// Clears a2 to a byte, calls 0x08B1E334 on the object (a0, kept in s0), sets its vtable to 0x08CBCD78 and the word at +0x14
// to 0, then tail-jumps to 0x08B1E1C0 with a0 = the object.
GT_FUNCTION(0x08B88B64u, func_08B88B64, Void, (Game &game, u32 self, u32 second, u32 a2)) {
    const u32 flag = a2 & 0xFFu;
    {
        Frame frame(game, 0x10u);
        func_08B1E334(game, self, second, flag);
        put(game, self, 0x08CBCD78u);
        put(game, self + 0x14u, 0u);
    }
    func_08B1E1C0(game, self);
}

// func_XXXXXXXX (construct with a base): see construct_with_base.
GT_FUNCTION(0x08B88BA0u, func_08B88BA0, Void, (Game &game, u32 self, u32 a1, u32 extra)) {
    Frame frame(game, 0x10u);
    (void)func_08B88B64(game, self, a1, 1u);
    put(game, self + 0x18u, extra);
    put(game, self, 0x08CBCD30u);
}

GT_FUNCTION(0x08B88BE4u, func_08B88BE4, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBCD78u);
    return func_08B1E11C(game, self);
}

GT_FUNCTION(0x08B88BF4u, func_08B88BF4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBCD78u);
    {
        Frame frame(game, 0x10u);
        func_08B1E11C(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B88C28u, func_08B88C28, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBCDA8u);
    return 0x08CBCDA8u;
}

GT_FUNCTION(0x08B88C38u, func_08B88C38, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBCDA8u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B88C48u, func_08B88C48, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBCD30u);
    return func_08B88B54(game, self);
}

GT_FUNCTION(0x08B88C58u, func_08B88C58, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBCD30u);
    {
        Frame frame(game, 0x10u);
        func_08B88B54(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B88C8Cu, func_08B88C8C, Void, (Game &game, u32 self, u32 value)) {
    put(game, self + 20u, value);
}

GT_FUNCTION(0x08B88C94u, func_08B88C94, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08B1E364(game, self, a1);
    put(game, self, 0x08CBCD60u);
}

GT_FUNCTION(0x08B88CC4u, func_08B88CC4, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBCD60u);
    return func_08B1E0EC(game, self);
}

GT_FUNCTION(0x08B88D68u, func_08B88D68, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBCD60u);
    return func_08B1E0EC(game, self);
}

GT_FUNCTION(0x08B88D78u, func_08B88D78, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBCD60u);
    {
        Frame frame(game, 0x10u);
        func_08B1E0EC(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B88DACu, func_08B88DAC, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBCD48u);
    return func_08B88CC4(game, self);
}

GT_FUNCTION(0x08B88DBCu, func_08B88DBC, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBCD48u);
    {
        Frame frame(game, 0x10u);
        func_08B88CC4(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B88DF0u, func_08B88DF0, Word, (Game &game, u32 self)) {
    return word(game, self + 16u);
}

GT_FUNCTION(0x08B88DF8u, func_08B88DF8, Void, (Game &game, u32 self, u32 value)) {
    put(game, self + 16u, value);
}

GT_FUNCTION(0x08B88E00u, func_08B88E00, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B88E08u, func_08B88E08, Void, (Game &)) {
}

GT_FUNCTION(0x08B88E10u, func_08B88E10, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    {
        const u32 source = word(game, a0 + 0xCu);
        const u32 object = static_cast<u32>(func_08B62344(game, 0x14u));
        func_08B88CD4(game, object, source, 0u);
        return object;
    }
}

// 0x08B88E58
GT_FUNCTION(0x08B88E58u, func_08B88E58, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D750F8u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D750F8u)) != 0u) {
        put(game, 0x08D75100u, 0x08CBCD90u);
        func_08B64494(game, 0x08D750F8u);
    }
    return 0x08D75100u;
}

GT_FUNCTION(0x08B88ED0u, func_08B88ED0, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBCDA8u);
    return 0x08CBCDA8u;
}

GT_FUNCTION(0x08B88EE0u, func_08B88EE0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBCDA8u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B88EF0u, func_08B88EF0, Word, (Game &game, u32 a0)) {
    return func_0880BDC8(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08B88EF8u, func_08B88EF8, Void, (Game &game, u32 a0)) {
    func_0880BE34(game, a0 + 0xFFFFFFC8u);
}

// func_08B88F44(out, p): out = the string *p shared (copy on write): a representation with a negative count (word +8 of
// data - 12) is copied by func_08B854DC; the empty string is taken as it is; any other gets its count (data - 4) incremented.
// Branches the routes do not take (checked against the asm by hand): a negative count (func_08B854DC copies), the empty representation (taken as it
// is).
GT_FUNCTION(0x08B88F44u, func_08B88F44, Word, (Game &game, u32 out, u32 a1)) {
    u32 result = 0u;
    u32 answer = 0u;
    constexpr u32 kEmptyStringRep = 0x08D74FD0u;
    const u32 data = word(game, a1);
    const u32 rep = data - 12u;
    Frame frame(game, 0x20u);
    if (static_cast<s32>(word(game, rep + 8u)) < 0) {
        answer = func_08B854DC(game, rep, frame.at(0u), 0u); result = answer;
    } else {
        if (rep != kEmptyStringRep) (void)func_08B6085C(game, data - 4u, 1u);
        answer = data; result = answer;
    }
    put(game, out, answer);
    return result;
}

GT_FUNCTION(0x08B88FB8u, func_08B88FB8, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_0880BC78(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

// func_08B88FF8(p): marks the string *p unshareable: unless it is the empty string, a positive count (word -4 of the data) first has the string
// copied by func_08B8634C(p, 0, 0, 0), then the count is set to -1. v0 = -1, or 0x08D74FD0 (the empty representation's address) for the empty string.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): the empty string, a positive count (the copy call).
GT_FUNCTION(0x08B88FF8u, func_08B88FF8, Void, (Game &game, u32 p)) {
    u32 data = word(game, p);
    if (data - 12u == 0x08D74FD0u) return;
    if (static_cast<s32>(word(game, data - 4u)) > 0) {
        Frame frame(game, 0x10u);
        (void)func_08B8634C(game, p, 0u, 0u, 0u);
        data = word(game, p);
    }
    put(game, data - 4u, 0xFFFFFFFFu);
}

// func_08B89124(a0, a1, a2): func_08B88F44(a0, a1); func_08B89054(a0, a2). v0 = a0.
GT_FUNCTION(0x08B89124u, func_08B89124, Void, (Game &game, u32 self, u32 a1, u32 third)) {
    const Frame original_frame(game, 0x10u);
    (void)func_08B88F44(game, self, a1);
    (void)func_08B89054(game, self, third);
}

GT_FUNCTION(0x08B89164u, func_08B89164, Word, (Game &game, u32 a0)) {
    return func_0880D9F8(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08B8916Cu, func_08B8916C, Void, (Game &game, u32 a0)) {
    func_0880DA14(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08B89174u, func_08B89174, Word, (Game &)) {
    return 0x08C87D54u;
}

GT_FUNCTION(0x08B89180u, func_08B89180, Word, (Game &)) {
    return 168u;
}

GT_FUNCTION(0x08B89188u, func_08B89188, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 140u);
}

GT_FUNCTION(0x08B89190u, func_08B89190, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_089D8374(game);
    return value;
}

GT_FUNCTION(0x08B891ACu, func_08B891AC, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x20u;
}

GT_FUNCTION(0x08B891BCu, func_08B891BC, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x10u;
}

GT_FUNCTION(0x08B891CCu, func_08B891CC, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBD000u);
    return 0x08CBD000u;
}

GT_FUNCTION(0x08B891DCu, func_08B891DC, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBD000u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B892A0u, func_08B892A0, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x20u;
}

// 0x08B892B0
GT_FUNCTION(0x08B892B0u, func_08B892B0, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D75108u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D75108u)) != 0u) {
        put(game, 0x08D75110u, 0x08CBCFE8u);
        func_08B64494(game, 0x08D75108u);
    }
    return 0x08D75110u;
}

GT_FUNCTION(0x08B89328u, func_08B89328, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x10u;
}

GT_FUNCTION(0x08B896B4u, func_08B896B4, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBD000u);
    return 0x08CBD000u;
}

GT_FUNCTION(0x08B896C4u, func_08B896C4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBD000u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B896D4u, func_08B896D4, Word, (Game &game, u32 a0)) {
    return func_0880F5C8(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08B896DCu, func_08B896DC, Void, (Game &game, u32 a0)) {
    func_0880F634(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08B897A4u, func_08B897A4, Word, (Game &)) {
    return 0x08C87DA4u;
}

GT_FUNCTION(0x08B897B0u, func_08B897B0, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08B897B8u, func_08B897B8, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_0884D394(game);
    return value;
}

GT_FUNCTION(0x08B897D4u, func_08B897D4, Word, (Game &)) {
    return 0x08C87DA4u;
}

GT_FUNCTION(0x08B897E0u, func_08B897E0, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08B897E8u, func_08B897E8, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_088586B4(game);
    return value;
}

GT_FUNCTION(0x08B89804u, func_08B89804, Word, (Game &)) {
    return 0x08C87DA4u;
}

GT_FUNCTION(0x08B89810u, func_08B89810, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08B89818u, func_08B89818, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08854634(game);
    return value;
}

GT_FUNCTION(0x08B89834u, func_08B89834, Word, (Game &)) {
    return 0x08C87DA4u;
}

GT_FUNCTION(0x08B89840u, func_08B89840, Word, (Game &)) {
    return 40u;
}

GT_FUNCTION(0x08B89848u, func_08B89848, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_0884C458(game);
    return value;
}

GT_FUNCTION(0x08B89864u, func_08B89864, Word, (Game &)) {
    return 0x08C87DA4u;
}

GT_FUNCTION(0x08B89870u, func_08B89870, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08B89878u, func_08B89878, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_0882462C(game);
    return value;
}

GT_FUNCTION(0x08B89894u, func_08B89894, Word, (Game &)) {
    return 0x08C87DA4u;
}

GT_FUNCTION(0x08B898A0u, func_08B898A0, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08B898A8u, func_08B898A8, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08846E0C(game);
    return value;
}

GT_FUNCTION(0x08B898C4u, func_08B898C4, Word, (Game &)) {
    return 0x08C87DA4u;
}

GT_FUNCTION(0x08B898D0u, func_08B898D0, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08B898D8u, func_08B898D8, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08845754(game);
    return value;
}

GT_FUNCTION(0x08B898F4u, func_08B898F4, Word, (Game &)) {
    return 0x08C87DA4u;
}

GT_FUNCTION(0x08B89900u, func_08B89900, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08B89908u, func_08B89908, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_088445F0(game);
    return value;
}

GT_FUNCTION(0x08B89924u, func_08B89924, Word, (Game &)) {
    return 0x08C87DA4u;
}

GT_FUNCTION(0x08B89930u, func_08B89930, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08B89938u, func_08B89938, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_088433C0(game);
    return value;
}

GT_FUNCTION(0x08B89954u, func_08B89954, Word, (Game &)) {
    return 0x08C87DA4u;
}

GT_FUNCTION(0x08B89960u, func_08B89960, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08B89968u, func_08B89968, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08841738(game);
    return value;
}

GT_FUNCTION(0x08B89984u, func_08B89984, Word, (Game &)) {
    return 0x08C87DA4u;
}

GT_FUNCTION(0x08B89990u, func_08B89990, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08B89998u, func_08B89998, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08838D64(game);
    return value;
}

GT_FUNCTION(0x08B899B4u, func_08B899B4, Word, (Game &)) {
    return 0x08C87DA4u;
}

GT_FUNCTION(0x08B899C0u, func_08B899C0, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08B899C8u, func_08B899C8, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_088373F4(game);
    return value;
}

GT_FUNCTION(0x08B899E4u, func_08B899E4, Word, (Game &)) {
    return 0x08C87DA4u;
}

GT_FUNCTION(0x08B899F0u, func_08B899F0, Word, (Game &)) {
    return 192u;
}

GT_FUNCTION(0x08B899F8u, func_08B899F8, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08835934(game);
    return value;
}

GT_FUNCTION(0x08B89A14u, func_08B89A14, Word, (Game &)) {
    return 0x08C87DA4u;
}

GT_FUNCTION(0x08B89A20u, func_08B89A20, Word, (Game &)) {
    return 136u;
}

GT_FUNCTION(0x08B89A28u, func_08B89A28, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_088350A0(game);
    return value;
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08B89A44u, func_08B89A44, Void, (Game &game, u32 a0)) {
    func_08B89A4C(game, a0 - 0x38u);
}

// Thunk (this - 0x38) of a destructor: vtables, members, base, then release of 0x88 bytes.
GT_FUNCTION(0x08B89A4Cu, func_08B89A4C, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CBDDE8u);
        put(game, self + 0x38u, 0x08CBDFB4u);
        gt_core_holder_destroy(game, self + 0x7Cu);
        func_08A101F8(game, self);
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08B89AA0u, func_08B89AA0, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBD348u);
    return func_08A780B0(game, self);
}

GT_FUNCTION(0x08B89AB0u, func_08B89AB0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBD348u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    func_08A5BC54(game, self);
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08B89AECu, func_08B89AEC, Void, (Game &game, u32 a0)) {
    func_08B89AF4(game, a0 - 0x38u);
}

// Thunk destructor (this - 0x38): sets the vtables, releases the member at +0x7C and goes on to 0x08A101F8.
GT_FUNCTION(0x08B89AF4u, func_08B89AF4, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self + 0x0u, 0x08CBDDE8u);
        put(game, self + 0x38u, 0x08CBDFB4u);
        gt_core_holder_destroy(game, self + 0x7Cu);
    }
    func_08A101F8(game, self);
}

GT_FUNCTION(0x08B89B38u, func_08B89B38, Word, (Game &)) {
    return 0x08C87DF8u;
}

GT_FUNCTION(0x08B89B44u, func_08B89B44, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08B89B4Cu, func_08B89B4C, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B89B54u, func_08B89B54, Word, (Game &)) {
    return 5u;
}

GT_FUNCTION(0x08B89B5Cu, func_08B89B5C, Word, (Game &game)) {
    return word(game, 0x08CDF7E4u);
}

GT_FUNCTION(0x08B89B68u, func_08B89B68, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B89B70u, func_08B89B70, Word, (Game &)) {
    return 4u;
}

GT_FUNCTION(0x08B89B78u, func_08B89B78, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08A5F374(game);
    return value;
}

GT_FUNCTION(0x08B89B94u, func_08B89B94, Word, (Game &)) {
    return 0x08C87DF8u;
}

GT_FUNCTION(0x08B89BA0u, func_08B89BA0, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08B89BA8u, func_08B89BA8, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B89C2Cu, func_08B89C2C, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B89C34u, func_08B89C34, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A948A8(game, a0, a1);
}

GT_FUNCTION(0x08B89C3Cu, func_08B89C3C, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B89C44u, func_08B89C44, Word, (Game &game, u32 self)) {
    return word(game, self + 28u);
}

GT_FUNCTION(0x08B89C4Cu, func_08B89C4C, Word, (Game &game)) {
    return word(game, 0x08CDF7D4u);
}

GT_FUNCTION(0x08B89C58u, func_08B89C58, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), a1);
    func_08A76AAC(game, self, frame.at(0u));
    return self;
}

GT_FUNCTION(0x08B89C88u, func_08B89C88, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08A94454(game);
    return value;
}

GT_FUNCTION(0x08B89CA4u, func_08B89CA4, Word, (Game &)) {
    return 0x08C87DF8u;
}

GT_FUNCTION(0x08B89CB0u, func_08B89CB0, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08B89CB8u, func_08B89CB8, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08817918(game);
    return value;
}

// func_08B89CD4(object): the vtable D_08CBE300 and three zero words: object[0] = vtable, [3] = 0, [1] = 0, [2] = 0 (that order). v0 = the vtable.
GT_FUNCTION(0x08B89CD4u, func_08B89CD4, Void, (Game &game, u32 object)) {
    put(game, object, 0x08CBE300u);
    put(game, object + 0xCu, 0u);
    put(game, object + 4u, 0u);
    put(game, object + 8u, 0u);
}

// 0x08B89CF0: stores the vtable 0x08CBE300 at *this; v0 = it.
GT_FUNCTION(0x08B89CF0u, func_08B89CF0, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBE300u);
    return 0x08CBE300u;
}

GT_FUNCTION(0x08B89D00u, func_08B89D00, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBE300u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B89D10u, func_08B89D10, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBE328u);
    return 0x08CBE328u;
}

GT_FUNCTION(0x08B89D20u, func_08B89D20, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBE328u);
    func_08B64654(game, self);
}

// Deletes a non-null object: destroys it and its member at +4, then frees it.
GT_FUNCTION(0x08B89D30u, func_08B89D30, Void, (Game &game, u32, u32 object)) {
    {
        Frame frame(game, 0x10u);
        if (object == 0u) return;
        func_08817988(game, object);
        func_08B89CF0(game, object + 0x4u);
    }
    func_08B64654(game, object);
}

GT_FUNCTION(0x08B89D7Cu, func_08B89D7C, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), a1);
    func_08A76AAC(game, self, frame.at(0u));
    return self;
}

GT_FUNCTION(0x08B89DFCu, func_08B89DFC, Word, (Game &game, u32 self)) {
    return word(game, self + 28u);
}

// 0x08B89E04
GT_FUNCTION(0x08B89E04u, func_08B89E04, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D75118u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D75118u)) != 0u) {
        put(game, 0x08D75120u, 0x08CBE310u);
        func_08B64494(game, 0x08D75118u);
    }
    return 0x08D75120u;
}

// 0x08B89E7C (a0 = result object, a1 = argument whose word 0 holds the callee table, a2 = holder whose word 0 is the object):
// the object's virtual at 0x4C with (object), then entry 0x84 of the a1 word's table with (result, argument, first result);
// v0 = the result object.
GT_FUNCTION(0x08B89E7Cu, func_08B89E7C, Word, (Game &game, u32 out, u32 argument_value, u32 a2)) {
    const u32 callee = word(game, argument_value);
    const u32 object = word(game, a2);
    Frame frame(game, 0x20u);
    const u32 entry = word(game, callee + 0x84u);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 table = word(game, object);
    const u32 first = call_pointer(game, word(game, table + 0x4Cu), {object}).v0;
    call_pointer(game, entry, {out, argument_value, first});
    return out;
}

GT_FUNCTION(0x08B89F50u, func_08B89F50, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBE328u);
    return 0x08CBE328u;
}

GT_FUNCTION(0x08B89F60u, func_08B89F60, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBE328u);
    func_08B64654(game, self);
}

// func_08B8A004(a, b, c) (14 instructions): func_08B89F70(a, b, &frame, c, static[0], static[1]) with the frame = {static[0], static[1]} and the static pair at 0x08C87E04
// (a2 = the frame, a3 = the old a2, t0 = static[0], t1 = static[1]). v0 = the call's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): none (straight line).
GT_FUNCTION(0x08B8A004u, func_08B8A004, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    Frame frame(game, 0x20u);
    const u32 second = word(game, 0x08C87E04u + 4u);
    const u32 first = word(game, 0x08C87E04u);
    put(game, frame.at(0u), first);
    put(game, frame.at(4u), second);
    return func_08B89F70(game, a0, a1, frame.at(0u), a2);
}

// func_08B8A03C(vector, position, value): the libstdc++ vector::_M_insert_aux for 4-byte value objects (copied by
// func_08A76ABC, assigned by func_08A5BAD8, destroyed by func_08A5B9EC): with room, the last element is copy-constructed one
// past the end, the others move up by assignment (from the back) and *position = a frame copy of value; full, a block of
// twice the size (one element at least; func_08B5ADDC(0x08C98DA4) at the maximum) from func_08A5BC20 gets the halves
// around a copy of value (func_08B859C4), the old range is destroyed (func_08B85754) and freed (func_08A5BC54).
GT_FUNCTION(0x08B8A03Cu, func_08B8A03C, Word, (Game &game, u32 vector, u32 position, u32 value)) {
    Frame frame(game, 0x30u);
    u32 end = word(game, vector + 4u);
    if (end != word(game, vector + 8u)) {
        if (end != 0u) {
            func_08A76ABC(game, end, end - 4u);
            end = word(game, vector + 4u);
        }
        put(game, vector + 4u, end + 4u);
        const u32 copy = frame.at(4u);
        func_08A76ABC(game, copy, value);
        const u32 top = word(game, vector + 4u);
        u32 from = top - 8u;
        const s32 count = signed_of(from - position) >> 2;
        u32 to = top - 4u;
        for (s32 index = 0; index < count; ++index) {
            to -= 4u;
            from -= 4u;
            if (to != from) gt_core_holder_reset(game, to, word(game, from));
        }
        if (position != copy) gt_core_holder_reset(game, position, word(game, copy));
        return gt_core_holder_destroy(game, copy);
    }
    const u32 count = static_cast<u32>(signed_of(end - word(game, vector)) >> 2);
    if (count == 0x3FFFFFFFu) func_08B5ADDC(game, 0x08C98DA4u);
    u32 bytes;
    if (count == 0u) bytes = 4u;
    else bytes = count * 2u < count ? 0xFFFFFFFCu : (count * 2u) << 2;
    const u32 block = func_08A5BC20(game, bytes, 4u);
    const u32 middle = func_08B859C4(game, word(game, vector), position, block);
    if (middle != 0u) func_08A76ABC(game, middle, value);
    const u32 finish = func_08B859C4(game, position, word(game, vector + 4u), middle + 4u);
    func_08B85754(game, word(game, vector), word(game, vector + 4u), frame.at(0u));
    const u32 begin = word(game, vector);
    if (begin != 0u) func_08A5BC54(game, begin);
    put(game, vector + 8u, block + bytes);
    put(game, vector + 4u, finish);
    put(game, vector, block);    return block + bytes;
}

GT_FUNCTION(0x08B8A1FCu, func_08B8A1FC, Word, (Game &)) {
    return 0x08C87E14u;
}

GT_FUNCTION(0x08B8A208u, func_08B8A208, Word, (Game &)) {
    return 32u;
}

GT_FUNCTION(0x08B8A210u, func_08B8A210, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B8A218u, func_08B8A218, Word, (Game &game)) {
    return word(game, 0x08CDF7D4u);
}

GT_FUNCTION(0x08B8A224u, func_08B8A224, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), a1);
    func_08A76AAC(game, self, frame.at(0u));
    return self;
}

GT_FUNCTION(0x08B8A254u, func_08B8A254, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08A443E0(game);
    return value;
}

GT_FUNCTION(0x08B8A270u, func_08B8A270, Word, (Game &)) {
    return 0x08C87E14u;
}

GT_FUNCTION(0x08B8A27Cu, func_08B8A27C, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08B8A284u, func_08B8A284, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_0881A768(game);
    return value;
}

GT_FUNCTION(0x08B8A2A0u, func_08B8A2A0, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBE578u);
    return 0x08CBE578u;
}

GT_FUNCTION(0x08B8A2B0u, func_08B8A2B0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBE578u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B8A3BCu, func_08B8A3BC, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBE578u);
    return 0x08CBE578u;
}

GT_FUNCTION(0x08B8A3CCu, func_08B8A3CC, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBE578u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B8A3DCu, func_08B8A3DC, Word, (Game &)) {
    return 0x08C87E74u;
}

GT_FUNCTION(0x08B8A3E8u, func_08B8A3E8, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08B8A3F0u, func_08B8A3F0, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08A2DDA0(game);
    return value;
}

GT_FUNCTION(0x08B8A40Cu, func_08B8A40C, Word, (Game &)) {
    return 0x08C87E74u;
}

GT_FUNCTION(0x08B8A418u, func_08B8A418, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08B8A420u, func_08B8A420, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08A2D108(game);
    return value;
}

// func_08B8A4C0(self, text, count) -> self: the libstdc++ copy-on-write string assign(text, count). Over the maximum size
// func_08B5ADDC(0x08C99400) reports the length error. When text lies outside the buffer or the rep is shared, a tail
// jump to func_08B8A43C(self, 0, length, text, count) (the general replace); otherwise in place: count bytes moved from
// text (one inline; func_08B79A88 when they cannot overlap, func_08B79BAC when they can; nothing when text is the start),
// then the rep's count and length are set and the terminator byte at 0x08CB7430 written.
GT_FUNCTION(0x08B8A4C0u, func_08B8A4C0, Void, (Game &game, u32 self, u32 text, u32 count)) {
    Frame frame(game, 0x10u);
    if (0x3FFFFFFCu < count) func_08B5ADDC(game, 0x08C99400u);
    const u32 data = word(game, self);
    const u32 length = word(game, data - 0xCu);
    if (text < data || data + length < text || signed_of(word(game, data - 4u)) > 0) {
        { frame.close();
          func_08B8A43C(game, self, 0u, word(game, data - 0xCu), text, count); return; }
    }
    const u32 offset = text - data;
    if (!(offset < count)) {
        if (count == 1u) put8(game, data, u8_at(game, text));
        else gt_libc_memcpy(game, data, text, count);
    } else if (offset != 0u) {
        if (count == 1u) put8(game, data, u8_at(game, text));
        else gt_libc_memmove(game, data, text, count);
    }
    const u32 current = word(game, self);
    put(game, current - 4u, 0u);
    put(game, current - 0xCu, count);
    put8(game, current + count, u8_at(game, 0x08CB7430u));
}

GT_FUNCTION(0x08B8A5E0u, func_08B8A5E0, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBE7C8u);
    return 0x08CBE7C8u;
}

GT_FUNCTION(0x08B8A5F0u, func_08B8A5F0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBE7C8u);
    func_08B64654(game, self);
}

// Calls the function pointer at +4 with the other two arguments.
GT_FUNCTION(0x08B8A600u, func_08B8A600, Word, (Game &game, u32 a0, u32 first, u32 second)) {
    const u32 function = word(game, a0 + 0x4u);
    const Frame frame(game, 0x10u);
    return call_pointer(game, function, {first, second}).v0;
}

GT_FUNCTION(0x08B8A644u, func_08B8A644, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x2u;
}

// func_08B8A654(first, last, dest) -> dest after: copies each halfword of [first, last) to dest (a null dest only advancing).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a null dest (the copy is skipped, dest still advances in the loop branch's delay slot).
GT_FUNCTION(0x08B8A654u, func_08B8A654, Word, (Game &game, u32 source, u32 last, u32 destination)) {
    if (source != last) {
        do {
            if (destination != 0u) put16(game, destination, static_cast<u16>(u16_at(game, source)));
            source += 2u;
            destination += 2u;
        } while (source != last);
    }
    return destination;
}

// Compares the u16 ranges [a0, a1) and [a2, a3) lexicographically: v0 = 1 when the first is smaller (a shorter prefix counts as
// smaller), 0 when it is equal or larger.
GT_FUNCTION(0x08B8A72Cu, func_08B8A72C, Word, (Game &game, u32 first, u32 first_end, u32 second, u32 second_end)) {
    u32 result = 0u;
    if (first == first_end) {
        result = second == second_end ? 0u : 1u;
    } else if (second == second_end) {
        result = 0u;
    } else {
        for (;;) {
            const u32 a = u16_at(game, first);
            const u32 b = u16_at(game, second);
            if (a < b) {
                result = 1u;
                break;
            }
            if (b < a) {
                result = 0u;
                break;
            }
            first += 2u;
            second += 2u;
            if (first == first_end) {
                result = second == second_end ? 0u : 1u;
                break;
            }
            if (second == second_end) {
                result = 0u;
                break;
            }
        }
    }
    return result;
}

GT_FUNCTION(0x08B8A7C0u, func_08B8A7C0, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x2u;
}

GT_FUNCTION(0x08B8A9A0u, func_08B8A9A0, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBE7C8u);
    return 0x08CBE7C8u;
}

GT_FUNCTION(0x08B8A9B0u, func_08B8A9B0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBE7C8u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B8A9C0u, func_08B8A9C0, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBE7C8u);
    return 0x08CBE7C8u;
}

GT_FUNCTION(0x08B8A9D0u, func_08B8A9D0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBE7C8u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B8B0BCu, func_08B8B0BC, Void, (Game &game, u32 first, u32 last)) {
    constexpr u32 kElement = 0x18u;
    Frame frame(game, 0x80u);
    if (first == last) return;
    u32 current = first + kElement;
    if (current == last) return;
    do {
        // The value: the element's two words and a copy of its vector (frame + 0x28: begin, end, capacity).
        put(game, frame.at(0x20u), word(game, current));
        put(game, frame.at(0x24u), word(game, current + 4u));
        put(game, frame.at(0x2Cu), 0u);
        put(game, frame.at(0x28u), 0u);
        put(game, frame.at(0x30u), 0u);
        const u32 bytes = (word(game, current + 0xCu) - word(game, current + 8u)) & ~1u;
        const u32 block = func_08A5BC20(game, bytes, 4u);
        put(game, frame.at(0x28u), block);
        put(game, frame.at(0x2Cu), block);
        put(game, frame.at(0x30u), block + bytes);
        const u32 block_end = func_08B8A654(game, word(game, current + 8u), word(game, current + 0xCu), block);
        put(game, frame.at(0x2Cu), block_end);
        const u32 below = func_08B8A72C(game, word(game, frame.at(0x28u)), block_end, word(game, first + 8u), word(game, first + 0xCu));
        u32 next = current + kElement;
        if (below != 0u) {
            // Smaller than the first element: slide [first, current) up by one, the value takes the first slot.
            const s32 count = static_cast<s32>(static_cast<u32>(static_cast<s32>(current - first) >> 3) * 0xAAAAAAABu);
            u32 destination = current;
            for (s32 done = 0; done < count; ++done) {
                const u32 source = destination - kElement;
                put(game, destination, word(game, source));
                put(game, destination + 4u, word(game, source + 4u));
                if (destination + 8u != source + 8u) (void)func_08B8AD88(game, destination + 8u, source + 8u);
                destination -= kElement;
            }
            put(game, first, word(game, frame.at(0x20u)));
            put(game, first + 4u, word(game, frame.at(0x24u)));
            if (first + 8u != frame.at(0x28u)) (void)func_08B8AD88(game, first + 8u, frame.at(0x28u));
        } else {
            // A second copy of the value at frame + 8, then the unguarded linear insert against it.
            put(game, frame.at(8u), word(game, frame.at(0x20u)));
            put(game, frame.at(0xCu), word(game, frame.at(0x24u)));
            put(game, frame.at(0x10u), 0u);
            put(game, frame.at(0x14u), 0u);
            put(game, frame.at(0x18u), 0u);
            const u32 copy_bytes = (word(game, frame.at(0x2Cu)) - word(game, frame.at(0x28u))) & ~1u;
            const u32 copy_block = func_08A5BC20(game, copy_bytes, 4u);
            const u32 copy_capacity = copy_block + copy_bytes;
            put(game, frame.at(0x18u), copy_capacity);
            put(game, frame.at(0x10u), copy_block);
            put(game, frame.at(0x14u), copy_block);
            const u32 copy_end = func_08B8A654(game, word(game, frame.at(0x28u)), word(game, frame.at(0x2Cu)), copy_block);
            put(game, frame.at(0x14u), copy_end);
            func_08B8AFE8(game, current, frame.at(8u));
            func_08B8A644(game, word(game, frame.at(0x10u)), word(game, frame.at(0x14u)));
            const u32 begin = word(game, frame.at(0x10u));
            if (begin != 0u) (void)func_08A5BC54(game, begin);
        }
        // The value's block is released.
        func_08B8A644(game, word(game, frame.at(0x28u)), word(game, frame.at(0x2Cu)));
        const u32 value_begin = word(game, frame.at(0x28u));
        if (value_begin != 0u) (void)func_08A5BC54(game, value_begin);
        current = next;
    } while (current != last);
}

// std::__push_heap over 24-byte elements: base is the element array, hole the index to fill, top the top index and value
// the element to place. Moves parents down while the parent compares less than value, then puts value in the hole; the
// final vector assignment is a tail call when the addresses differ.
GT_FUNCTION(0x08B8B630u, func_08B8B630, Void, (Game &game, u32 base, u32 hole, u32 top, u32 value)) {
    Frame frame(game, 0x30u);
    s32 parent = static_cast<s32>(hole - 1u) / 2;
    const auto slot = [&](u32 index) { return base + index * 24u; };
    u32 tail_destination = 0u;
    u32 tail_source = 0u;
    bool tail = false;
    const auto assign_vector = [&](u32 destination, u32 source) {
        if (destination != source) func_08B8AD88(game, destination, source);
    };
    const auto place_value = [&]() -> bool {
        const u32 first = word(game, value);
        const u32 second = word(game, value + 4u);
        put(game, slot(hole), first);
        put(game, slot(hole) + 4u, second);
        tail_destination = slot(hole) + 8u;
        tail_source = value + 8u;
        return tail_destination != tail_source;
    };
    bool done = false;
    if (static_cast<s32>(top) >= static_cast<s32>(hole)) {
        tail = place_value();
        done = true;
    }
    while (!done) {
        const u32 parent_slot = slot(static_cast<u32>(parent));
        const bool parent_less = func_08B8A72C(game, word(game, parent_slot + 8u), word(game, parent_slot + 0xCu),
                                                word(game, value + 8u), word(game, value + 0xCu)) != 0u;
        if (!parent_less) {
            tail = place_value();
            break;
        }
        const u32 parent_first = word(game, parent_slot);
        const u32 parent_second = word(game, parent_slot + 4u);
        put(game, slot(hole), parent_first);
        put(game, slot(hole) + 4u, parent_second);
        assign_vector(slot(hole) + 8u, parent_slot + 8u);
        hole = static_cast<u32>(parent);
        if (static_cast<s32>(top) >= static_cast<s32>(hole)) {
            tail = place_value();
            break;
        }
        parent = static_cast<s32>(hole - 1u) / 2;
    }
    if (tail) {
        frame.close();
        func_08B8AD88(game, tail_destination, tail_source);
    }
}

// 0x08B8B7B4: the sift-down of a heap of 24-byte records
// ---------------------------------------------------------------------------------------------------------------------------------------------------
// The records are 24 bytes: two words at +0 / +4 and a three-word vector at +8 (begin, end, capacity end); the comparator
// 0x08B8A72C reads the [begin, end) words of two of them. a1 is the hole the value must reach, a2 the count (the end index), a3
// the value (a record: its two words and its vector). The caller (0x08B8BC08) copies the value to a temporary and passes its
// address.
//
// The loop: while 2 * hole + 2 < count (signed `slt`), the two children are 2 * hole + 1 (left) and 2 * hole + 2 (right); when
// 0x08B8A72C(right, left) answers 0 the right child goes into the hole, else the left one: the chosen record's two words are
// copied and its vector move-assigned (0x08B8AD88) unless the destination tail is the source tail; the hole becomes that child.
// When the loop stops because the child index equals count, a lone left child (count - 1) is moved up the same way.
// Then the value a3 becomes a temporary record on the frame (its words copied, its vector copied with 0x08A5BC20 +
// 0x08B8A654 into sp + 0x10..0x18), pushed by 0x08B8B630(first, hole, a1, &temporary, capacity end), destroyed (0x08B8A644) and
// its storage freed (0x08A5BC54(begin, bytes, 4)).
// v0: the last call's, or - when nothing was allocated - the `sra` of (capacity end - begin) by one that the asm leaves in v0.
GT_FUNCTION(0x08B8B7B4u, func_08B8B7B4, Void, (Game &game, u32 first, u32 start, s32 count, u32 value)) {
    Frame frame(game, 0x60u);
    u32 hole = start;          // s5
    u32 position = start;      // s2: the hole index, and inside the loop body the chosen record's tail address
    u32 child = 2u * start + 2u;
    while (signed_of(child) < count) {
        const u32 left_index = child - 1u;
        const u32 left = first + 24u * left_index;    // s1
        const u32 right = first + 24u * child;        // s0
        // The four argument loads sit before the jal (a3 in its delay slot); the comparator gets right first.
        const bool left_chosen = func_08B8A72C(game, word(game, right + 8u), word(game, right + 0xCu), word(game, left + 8u), word(game, left + 0xCu)) != 0u;
        const u32 chosen = left_chosen ? left : right;
        const u32 chosen_tail = chosen + 8u;
        const u32 destination = first + 24u * hole;
        put(game, destination, word(game, chosen));
        put(game, destination + 4u, word(game, chosen + 4u));
        if (destination + 8u != chosen_tail) (void)func_08B8AD88(game, destination + 8u, chosen_tail);
        position = left_chosen ? left_index : child;
        hole = position;
        child = 2u * hole + 2u;
    }
    if (count == signed_of(child)) {  // a lone left child: the loop's child index reached count exactly
        const u32 single = child - 1u;
        const u32 source = first + 24u * single;
        const u32 destination = first + 24u * position;
        put(game, destination, word(game, source));
        put(game, destination + 4u, word(game, source + 4u));
        if (destination + 8u != source + 8u) (void)func_08B8AD88(game, destination + 8u, source + 8u);
        position = single;
    }
    const u32 record = frame.at(8u);           // sp + 8: the temporary record, its vector at +8 (sp + 0x10)
    const u32 source_tail = value + 8u;
    const u32 bytes = (word(game, source_tail + 4u) - word(game, source_tail)) & ~1u;
    put(game, record + 0x10u, 0u);               // the `sw zero, 0x18(sp)` before the allocation
    put(game, record + 4u, word(game, value + 4u));
    put(game, record, word(game, value));
    put(game, record + 8u, 0u);
    put(game, record + 0xCu, 0u);
    const u32 storage = func_08A5BC20(game, bytes, 4u);
    const u32 capacity_end = storage + bytes;
    put(game, record + 0x10u, capacity_end);
    put(game, record + 8u, storage);
    put(game, record + 0xCu, storage);
    const u32 filled = func_08B8A654(game, word(game, value + 8u), word(game, source_tail + 4u), storage);
    put(game, record + 0xCu, filled);            // the delay slot of the push below
    func_08B8B630(game, first, position, start, record);
    func_08B8A644(game, word(game, record + 8u), word(game, record + 0xCu));
    const u32 base = word(game, record + 8u);
    if (base != 0u) {
        func_08A5BC54(game, base);
    } else {
          // the `sra v0, v0, 1` the asm leaves in v0 when nothing is freed
    }
}

// 0x08B8B9E8 (a0 = first element, a1 = one past the last; 24 bytes each): the destructor of an array of elements. For
// every element but the last (the count is (byte length >> 3) / 3 through the 0xAAAAAAAB magic) it copies the pair at
// 0x08B8B9E8's own words 0/4 into the element's words 0/4, runs 0x08B8A654 over a fresh 0x08A5BC20 block, destroys the
// element with 0x08B8AD88, and finally 0x08B8A644 / 0x08A5BC54 release the two blocks. v0 = the loop test that ended it.
GT_FUNCTION(0x08B8B9E8u, func_08B8B9E8, Void, (Game &game, u32 begin, u32 end)) {
    Frame frame(game, 0x70u);
    u32 s4 = end - begin;
    const u32 s7 = begin + 8u;
    const u32 s6 = begin;
    u32 s5 = s4 - 0x18u;
    u32 s3 = end - 0x18u;
    u32 s2 = end;
    u32 v0 = 0u;
    constexpr u32 kMagic = 0xAAAAAAABu;
    for (;;) {
        s2 -= 0x18u;
        const u32 element = s2 + 8u;
        const u32 quotient = (static_cast<u32>(static_cast<s64>(static_cast<s32>(static_cast<u32>(static_cast<s32>(s4) >> (3u & 31u)))) *
                            static_cast<s64>(static_cast<s32>(kMagic))));
        v0 = (static_cast<s32>(quotient) < 2) ? 1u : 0u;
        if (v0 != 0u) break;
        s4 -= 0x18u;
        const u32 low = word(game, s3);
        const u32 high = word(game, s3 + 4u);
        put(game, frame.at(0x30u), 0u);
        put(game, frame.at(0x24u), high);
        put(game, frame.at(0x20u), low);
        const u32 from = word(game, s2 + 8u);
        const u32 to = word(game, element + 4u);
        put(game, frame.at(0x2Cu), 0u);
        const u32 size = (to - from) & ~1u;
        put(game, frame.at(0x28u), 0u);
        const u32 block = func_08A5BC20(game, size, 4u);
        put(game, frame.at(0x28u), block);
        put(game, frame.at(0x2Cu), block);
        put(game, frame.at(0x30u), block + size);
        const u32 copied = func_08B8A654(game, word(game, s2 + 8u), word(game, element + 4u), block);
        const u32 own = word(game, s6);
        const u32 own_high = word(game, s6 + 4u);
        put(game, s3, own);
        put(game, s3 + 4u, own_high);
        s3 -= 0x18u;
        put(game, frame.at(0x2Cu), copied);
        if (element != s7) func_08B8AD88(game, element, s7);
        const u32 count = (static_cast<u32>(static_cast<s64>(static_cast<s32>(static_cast<u32>(static_cast<s32>(s5) >> (3u & 31u)))) *
                            static_cast<s64>(static_cast<s32>(kMagic))));
        const u32 base = word(game, frame.at(0x28u));
        const u32 held = word(game, frame.at(0x2Cu));
        const u32 third = word(game, frame.at(0x24u));
        const u32 first = word(game, frame.at(0x20u));
        const u32 inner = (held - base) & ~1u;
        put(game, frame.at(0xCu), third);
        s5 -= 0x18u;
        put(game, frame.at(8u), first);
        put(game, frame.at(0x10u), 0u);
        put(game, frame.at(0x14u), 0u);
        put(game, frame.at(0x18u), 0u);
        const u32 block2 = func_08A5BC20(game, inner, 4u);
        put(game, frame.at(0x18u), block2 + inner);
        put(game, frame.at(0x10u), block2);
        put(game, frame.at(0x14u), block2);
        const u32 copied2 = func_08B8A654(game, word(game, frame.at(0x28u)), word(game, frame.at(0x2Cu)), block2);
        put(game, frame.at(0x14u), copied2);
        // The end stays `copied2` (saved above): 0x08B8B7B4 answers nothing the original keeps.
        func_08B8B7B4(game, s6, 0u, count, frame.at(8u));
        func_08B8A644(game, word(game, frame.at(0x10u)), word(game, frame.at(0x14u)));
        const u32 live2 = word(game, frame.at(0x10u));
        if (live2 != 0u) func_08A5BC54(game, live2);
        const u32 held2 = word(game, frame.at(0x28u));
        func_08B8A644(game, held2, word(game, frame.at(0x2Cu)));
        const u32 live = word(game, frame.at(0x28u));
        if (live != 0u) func_08A5BC54(game, live);
    }
}

// Introsort over 24-byte elements {word, word, vector at +8} compared by vectors (0x08B8A72C), [first, last) with depth limit.
// Fewer than 17 elements returns; at depth 0 falls back to heap sort; otherwise copies the median of first/middle/last, partitions
// with 0x08B8B4A4, frees the copy, recurses on the upper part and loops on the lower one.
GT_FUNCTION(0x08B8BF44u, func_08B8BF44, Void, (Game &game, u32 first, u32 last, u32 limit)) {
    Frame frame(game, 0x60u);
    const auto count_between = [](u32 high, u32 low) {
        return static_cast<u32>(signed_of(high - low) >> 3) * 0xAAAAAAABu;
    };
    u32 count = count_between(last, first);
    put(game, frame.at(0x24u), limit);  // the original keeps the limit in this slot for the loop
    put(game, frame.at(0x20u), first);
    if (signed_of(count) < 17) return;
    if (word(game, frame.at(0x24u)) == 0u) {
        func_08B8BC08(game, first, last, last);
        return;
    }
    put(game, frame.at(0x28u), first + 8u);  // first element's vector, kept in this slot
    const auto less = [&](u32 left, u32 left_end, u32 right, u32 right_end) {
        return func_08B8A72C(game, left, left_end, right, right_end) != 0u;
    };
    const auto first_end = [&]() { return word(game, word(game, frame.at(0x28u)) + 4u); };
    u32 depth = limit;
    u32 iterations = 0u;
    for (;;) {
        const u32 half = static_cast<u32>(signed_of(count + (count >> 31)) >> 1);
        const u32 middle = first + half * 24u;
        const u32 tail = last - 0x18u;
        const auto middle_less_tail = [&]() {
            return less(word(game, middle + 8u), word(game, middle + 0xCu), word(game, tail + 8u), word(game, tail + 0xCu));
        };
        const auto first_less_tail = [&]() {
            return less(word(game, first + 8u), first_end(), word(game, tail + 8u), word(game, tail + 0xCu));
        };
        --depth;
        u32 pivot;
        if (less(word(game, first + 8u), first_end(), word(game, middle + 8u), word(game, middle + 0xCu))) {
            if (middle_less_tail()) pivot = middle;
            else if (first_less_tail()) pivot = tail;
            else pivot = first;
        } else {
            if (first_less_tail()) pivot = first;
            else if (middle_less_tail()) pivot = tail;
            else pivot = middle;
        }
        const u32 pivot_copy = frame.at(8u);
        const u32 pivot_high = word(game, pivot + 4u);
        const u32 pivot_low = word(game, pivot);
        put(game, pivot_copy + 4u, pivot_high);
        put(game, pivot_copy, pivot_low);
        const u32 bytes = (word(game, pivot + 0xCu) - word(game, pivot + 8u)) & ~1u;
        put(game, frame.at(0x14u), 0u);
        put(game, frame.at(0x10u), 0u);
        put(game, frame.at(0x18u), 0u);
        const u32 block = func_08A5BC20(game, bytes, 4u);
        const u32 capacity = block + bytes;
        put(game, frame.at(0x10u), block);
        put(game, frame.at(0x14u), block);
        const u32 source_begin = word(game, pivot + 8u);
        const u32 source_end = word(game, pivot + 0xCu);
        put(game, frame.at(0x18u), capacity);
        const u32 end = func_08B8A654(game, source_begin, source_end, block);
        put(game, frame.at(0x14u), end);
        const u32 split = func_08B8B4A4(game, first, last, pivot_copy);
        func_08B8A644(game, word(game, frame.at(0x10u)), word(game, frame.at(0x14u)));
        const u32 begin = word(game, frame.at(0x10u));
        if (begin != 0u) func_08A5BC54(game, begin);
        func_08B8BF44(game, split, last, depth);
        count = count_between(split, word(game, frame.at(0x20u)));
        last = split;
        if (signed_of(count) < 17) break;
        const u32 stop_at = word(game, frame.at(0x24u));
        ++iterations;
        if (stop_at == iterations) {
            func_08B8BC08(game, first, last, last);
            break;
        }
    }
}

} // namespace gt::game
