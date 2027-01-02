#include "ge_state_revision.hpp"

#include "gt/render/commands.hpp"

namespace gt {

using render::Command;

bool GeStateRevision::per_draw_register(std::uint32_t command) noexcept {
    switch (static_cast<Command>(command)) {
    case Command::Vertices: case Command::Indices: case Command::Draw: case Command::Base: case Command::Offset:
    case Command::Jump: case Command::JumpIfHidden: case Command::Call: case Command::Return: case Command::End: case Command::Signal: case Command::Finish:
    case Command::TextureLevel:  // worked out again for each draw (patch 0039 carries the size in the vertices)
        return true;
    default:
        return command == 0x0Du;  // the chip does nothing with it
    }
}

bool GeStateRevision::matrix_stream_register(std::uint32_t command) noexcept {
    // Each of these gives the next number of a matrix, so the value before it says nothing about the number that it takes the place of.
    switch (static_cast<Command>(command)) {
    case Command::BoneMatrix: case Command::WorldMatrix: case Command::ViewMatrix: case Command::LensMatrix: case Command::TextureMatrix: return true;
    default: return false;
    }
}

void GeStateRevision::on_command(std::uint32_t command, std::uint32_t old_data, std::uint32_t data) noexcept {
    if (matrix_stream_register(command) || (old_data != data && !per_draw_register(command))) ++value_;
}

void GeStateRevision::on_list_start() noexcept { ++value_; }

void GeStateRevision::on_block_transfer() noexcept { ++value_; }

} // namespace gt
