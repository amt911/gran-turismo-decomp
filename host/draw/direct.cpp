#include "draw/direct.hpp"

#include "gt/globals/08D6C.hpp"
#include "gt/render/state.hpp"

#include <cstdlib>
#include <map>
#include <unordered_map>
#include <utility>

namespace gt {
namespace {

struct Open {
    u32 start;
    std::shared_ptr<render::Picture> picture;
};

// Only the game's threads touch these, and they take turns.
std::vector<Open> open;
std::unordered_map<u32, std::shared_ptr<const render::Picture>> ended;
std::map<u32, u32> blocks;  // where each one that the game gave begins, and its bytes

void begin(u32 start) {
    blocks[game::render_state->block] = game::render_state->block_bytes;
    ended.erase(start);
    auto picture = std::make_shared<render::Picture>();
    picture->words.reserve(0x4000u);
    render::open_picture = picture.get();
    open.push_back({start, std::move(picture)});
}

void end() {
    if (open.empty()) return;
    ended[open.back().start] = std::move(open.back().picture);
    open.pop_back();
    render::open_picture = open.empty() ? nullptr : open.back().picture.get();
}

}  // namespace

namespace draw {

void use_direct(bool on) {
    render::open_picture = nullptr;
    render::on_begin = on ? &begin : nullptr;
    render::on_end = on ? &end : nullptr;
    open.clear();
    ended.clear();
    blocks.clear();
}
const char *who_reads_lists() {
    for (const char *name : {"GT_LIST_LOG", "GT_GE_LOG"})
        if (const char *value = std::getenv(name); value != nullptr && *value != '\0') return name;
    return nullptr;
}
bool direct() { return render::on_begin != nullptr; }

std::shared_ptr<const render::Picture> picture_of(std::uint32_t start) {
    const auto found = ended.find(start);
    return found == ended.end() ? nullptr : found->second;
}

std::vector<std::pair<std::uint32_t, std::uint32_t>> list_memory() {
    std::vector<std::pair<std::uint32_t, std::uint32_t>> all;
    if (blocks.empty()) return all;
    for (const auto &[block, bytes] : blocks) all.emplace_back(block, block + bytes);
    const auto &state = game::render_state;
    // The library's places in it, and where the last copy of palettes was written (PspLists_make_palette_copies).
    for (const u32 word : {address_of(state->list).address, address_of(state->open_list).address, address_of(state->ended_list).address, 0x08D6CDE4u}) all.emplace_back(word, word + 4u);
    return all;
}

}  // namespace draw
}  // namespace gt
