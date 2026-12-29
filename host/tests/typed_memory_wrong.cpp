// Each case is a mistake the compiler has to refuse (include/gt/memory.hpp). CTest compiles the file once per case, with WRONG set to its
// number, and looks for the message; with WRONG=0 it must compile.
#include "gt/globals.hpp"
#include "gt/memory.hpp"

using gt::Ptr;

GT_STRUCT(Wheel, 0x10) {
    GT_STRUCT_BEGIN(Wheel, 0x10)
    GT_MEMBER(float, load, 0x4);
#if WRONG == 1
    GT_MEMBER(gt::u32, late, 0x10);
#elif WRONG == 2
    GT_MEMBER(gt::u32, crooked, 0x6);
#endif
};
GT_STRUCT(Engine, 0x8) {
    GT_STRUCT_BEGIN(Engine, 0x8)
    GT_MEMBER(gt::u32, torque, 0x0);
#if WRONG == 3
    GT_MEMBER(Wheel, wheel, 0x0);
#endif
};

GT_GLOBAL(float, g_grip, 0x08810000u);

gt::u32 torque(Ptr<Engine> engine) { return engine->torque; }  // a struct is checked where it is used

float use(Ptr<Wheel> wheel) {
#if WRONG == 4
    const Ptr<Engine> engine = wheel;
    return static_cast<float>(engine->torque);
#elif WRONG == 5
    auto load = wheel->load;
    return load;
#elif WRONG == 6
    return Ptr<Engine>(wheel.address)->torque;
#elif WRONG == 7
    const gt::u32 word = wheel->load;
    return static_cast<float>(word);
#elif WRONG == 8
    wheel->load = 0x3F000000u;  // the bits of 0.5: a constant that a float holds exactly converts without a warning
    return wheel->load;
#elif WRONG == 9
    return wheel->load == 0u ? 1.0f : 2.0f;  // -0.0 is a word that is not zero
#elif WRONG == 10
    return wheel->load + 1u;
#elif WRONG == 11
    return wheel->load ? 1.0f : 2.0f;
#elif WRONG == 12
    Ptr<Engine>(wheel.address)->torque = 1.0f;
    return wheel->load;
#elif WRONG == 13
    g_grip = 0x3F000000u;
    return g_grip;
#elif WRONG == 14
    return g_grip == 0u ? 1.0f : 2.0f;
#else
    g_grip = 0.5f;
    gt::bits(wheel->load) = 0x3F000000u;
    wheel->load = wheel->load + 1.0f;
    return gt::bits(wheel->load) == 0u || wheel->load == 0.0f ? 0.0f : -wheel->load;
#endif
}
