#include "ui/screen.hpp"

#include <utility>

namespace gt::ui {

void Exchange::show(Screen screen) {
    const std::lock_guard lock(mutex_);
    std::swap(screen_, screen);  // the old one is freed without the lock
}

Screen Exchange::shown() const {
    const std::lock_guard lock(mutex_);
    return screen_;
}

bool Exchange::open() const {
    const std::lock_guard lock(mutex_);
    return screen_.page != Screen::Page::None;
}

void Exchange::act(Act act) {
    const std::lock_guard lock(mutex_);
    acts_.push_back(act);
}

std::vector<Act> Exchange::take() {
    const std::lock_guard lock(mutex_);
    return std::exchange(acts_, {});
}

std::vector<MenuKey> steps_to(int selected, int wanted, int count) {
    if (wanted < 0 || wanted >= count || selected < 0 || selected >= count) return {};
    const int down = (wanted - selected + count) % count, up = (selected - wanted + count) % count;
    const bool goes_down = down <= up;
    return std::vector<MenuKey>(static_cast<std::size_t>(goes_down ? down : up), goes_down ? MenuKey::Down : MenuKey::Up);
}

}  // namespace gt::ui
