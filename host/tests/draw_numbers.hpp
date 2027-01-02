// For the tests that write a draw as the graphics chip has it, a value for each of its commands.
#pragma once

#include "gt/render/draw_state.hpp"

#include <array>

inline gt::render::DrawState state_of(const std::array<std::uint32_t, 256> &numbers) {
    gt::render::DrawState state;
    for (std::uint32_t number = 0u; number < numbers.size(); ++number) apply(state, static_cast<gt::render::Command>(number), numbers[number]);
    return state;
}
