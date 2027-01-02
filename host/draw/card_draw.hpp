// The state of a draw (gt/render/draw_state.hpp) in the form that the graphics card's code takes.
#pragma once

#include "ge_gpu_backend.hpp"
#include "gt/render/draw_state.hpp"

namespace gt::draw {

// Every byte of `draw` is written, also the ones between fields: the card's code compares draws by their bytes. What is of each draw (how many vertices, its
// shape, what the texture holds) is left at 0.
void card_draw(const render::DrawState &state, lcs::GeGpuDrawDescriptor &draw);

// Which of the texture's sizes is always used; 0 when it depends on the distance.
std::uint32_t fixed_texture_size(const render::DrawState::Texture &texture);

} // namespace gt::draw
