// The words of the graphics chip's commands (include/gt/render/commands.hpp), one of each group, against the numbers that the original program has.
#include "gt/render/commands.hpp"

#include <cstdio>

namespace {
using gt::render::base_of;
using gt::render::Command;
using gt::render::command;

int failures = 0;
void check(bool condition, const char *what) {
    if (!condition) {
        std::fprintf(stderr, "FAIL: %s\n", what);
        ++failures;
    }
}
} // namespace

int main() {
    check(command(Command::End) == 0x0C000000u && command(Command::Finish) == 0x0F000000u, "the end of a list (08B58EE4)");
    check(command(Command::VertexFormat, 0x80011Cu) == 0x1280011Cu && command(Command::Draw, 0x060002u) == 0x04060002u, "two vertices (08B58218)");
    check(command(Command::ViewMatrixRow) == 0x3C000000u && command(Command::ViewMatrix, 1.0f) == 0x3D3F8000u, "a matrix (08B58F84)");
    check(command(Command::LightPosition0X + 3u, 0x3F8000u) == 0x663F8000u, "the second light (08B5985C)");
    check(command(Command::FogColour, 0xFF123456u) == 0xCF123456u, "the fog: only 24 bits of the value (08B57D40)");
    check(command(Command::Texture0 + 7u, 0x123450u) == 0xA7123450u, "the smallest of the textures (08B55AF8)");
    check(command(Command::CopyStart) == 0xEA000000u && command(Command::CopySize, 15u) == 0xEE00000Fu, "a copy (08B544B0)");
    check(command(Command::Blend, 0x32u) == 0xDF000032u, "the mix of colours (08B5927C)");
    check(gt::render::draw(9u, 0x10003u) == 0x04010003u, "a shape is three bits, and a count sixteen (08B54FA4)");
    check(base_of(0x08D6CE00u) == 0x10080000u && command(Command::Call, 0x08D6CE00u) == 0x0AD6CE00u, "an address in two words (08B550A8)");
    if (failures == 0) std::puts("render_commands: all checks passed");
    return failures == 0 ? 0 : 1;
}
