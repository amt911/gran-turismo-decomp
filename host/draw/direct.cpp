#include "draw/direct.hpp"

#include <unordered_map>
#include <utility>

namespace gt {
namespace {

struct Open {
    u32 start;
    std::shared_ptr<render::Picture> picture;
};

// Only the game's threads touch these, and they take turns.
bool is_direct = false;
std::vector<Open> open;
std::unordered_map<u32, std::shared_ptr<const render::Picture>> ended;

}  // namespace

namespace render {

Picture *picture() { return open.empty() ? nullptr : open.back().picture.get(); }

void begin_picture(u32 start) {
    if (!is_direct) return;
    ended.erase(start);
    auto picture = std::make_shared<Picture>();
    picture->words.reserve(0x4000u);
    open.push_back({start, std::move(picture)});
}

void end_picture() {
    if (open.empty()) return;
    ended[open.back().start] = std::move(open.back().picture);
    open.pop_back();
}

}  // namespace render

namespace draw {

void use_direct(bool on) {
    is_direct = on;
    open.clear();
    ended.clear();
}
bool direct() { return is_direct; }

std::shared_ptr<const render::Picture> picture_of(std::uint32_t start) {
    const auto found = ended.find(start);
    return found == ended.end() ? nullptr : found->second;
}

}  // namespace draw
}  // namespace gt
