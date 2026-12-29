// The one place where the graphics library's commands go out. A function of the library works out its commands and gives them to `write`; nobody else adds to
// the list that is open. Without lists they go to the picture that is open (picture.hpp), and the list stays as it is. What is kept to be read many times (the lists of a model, of a texture and of a material) is data of its owner and does not pass here.
#pragma once

#include "gt/globals/08D6C.hpp"
#include "gt/render/commands.hpp"
#include "gt/render/picture.hpp"
#include "gt/render/state.hpp"

#include <concepts>

namespace gt::render {

// Commands whose number is not known beforehand, one after another at the end of the open list. They are in it when `end` is called.
class Output {
public:
    explicit Output(Ptr<State> state) : state_(state), at_(state->list) {}
    void add(u32 word) {
        if (picture_ != nullptr) return picture_->words.push_back(word);
        at_->word[0] = word;
        at_ = at_ + 4u;
    }
    Ptr<List> end() const {  // where the next one will go
        state_->list = at_;
        return at_;
    }

private:
    Ptr<State> state_;
    Ptr<List> at_;
    Picture *picture_ = picture();
};

// Writes some commands (`command(...)`, `draw(...)`) and gives where the first one is.
template <std::same_as<u32>... Words> inline Ptr<List> write(Ptr<State> state, Words... words) {
    const Ptr<List> list = state->list;
    if (Picture *const open = picture()) {
        open->words.insert(open->words.end(), {words...});
        return list;
    }
    u32 count = 0u;
    ((list->word[count++] = words), ...);
    state->list = list + 4u * count;
    return list;
}
template <std::same_as<u32>... Words> inline Ptr<List> write(Words... words) { return write(&game::render_state, words...); }

// The chip goes on with another list and comes back.
inline Ptr<List> write_call(Ptr<State> state, u32 list) { return write(state, base_of(list), command(Command::Call, list)); }

// Draws `count` vertices, which are at `vertices` in the form `format`.
inline Ptr<List> write_draw(Ptr<State> state, u32 vertices, u32 format, u32 shape, u32 count) {
    return write(state, base_of(vertices), command(Command::Vertices, vertices), command(Command::VertexFormat, format), draw(shape, count));
}

}  // namespace gt::render
