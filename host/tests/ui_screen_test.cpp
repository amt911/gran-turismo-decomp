// host/ui/screen.hpp: what the two threads of the menus give each other.
#include "ui/screen.hpp"

#include <cstdio>
#include <thread>

using namespace gt::ui;
using gt::MenuKey;

namespace {
int failures = 0;
void check(bool good, const char *what) {
    if (good) return;
    std::fprintf(stderr, "FAIL: %s\n", what);
    ++failures;
}
}  // namespace

int main() {
    Exchange between;
    check(between.shown().page == Screen::Page::None && between.take().empty(), "nothing is open at first");
    Screen screen;
    screen.page = Screen::Page::Mods, screen.title = "Mods", screen.selected = 1, screen.rows.resize(2u);
    screen.rows[1].label = "Nitro";
    between.show(screen);
    check(between.shown().page == Screen::Page::Mods && between.shown().rows[1].label == "Nitro", "what was given last is shown");
    check(between.open(), "and is open");
    between.show({});
    check(!between.open(), "not open any more");
    check(between.shown().page == Screen::Page::None && between.shown().rows.empty(), "closed");

    between.act({MenuKey::Down}), between.act({MenuKey::Activate, 4});
    check(between.take() == std::vector<Act>{{MenuKey::Down, -1}, {MenuKey::Activate, 4}}, "what the player did, in order");
    check(between.take().empty(), "and only once");

    using Keys = std::vector<MenuKey>;
    check(steps_to(1, 4, 6) == Keys(3u, MenuKey::Down), "three down");
    check(steps_to(4, 1, 20) == Keys(3u, MenuKey::Up), "three up");
    check(steps_to(0, 5, 6) == Keys{MenuKey::Up}, "round the top");
    check(steps_to(5, 0, 6) == Keys{MenuKey::Down}, "round the end");
    check(steps_to(2, 2, 6).empty() && steps_to(0, 6, 6).empty() && steps_to(0, -1, 6).empty() && steps_to(0, 0, 0).empty(), "nowhere to go");

    // Both at once: each screen comes out whole (its title says how many rows it has), and no act is lost.
    constexpr int kTimes = 100000;
    int wrong = 0, torn = 0, taken = 0;  // `torn` is the other thread's
    std::thread paints([&] {
        for (int i = 0; i < kTimes; ++i) {
            const Screen now = between.shown();
            torn += now.page != Screen::Page::None && now.title != std::to_string(now.rows.size());
            between.act({MenuKey::Activate, i});
        }
    });
    for (int i = 0; i < kTimes; ++i) {
        Screen next;
        next.page = Screen::Page::Device, next.rows.resize(static_cast<std::size_t>(i % 5)), next.title = std::to_string(i % 5);
        between.show(std::move(next));
        for (const Act &act : between.take()) wrong += act.row != taken++;
    }
    paints.join();
    for (const Act &act : between.take()) wrong += act.row != taken++;
    check(wrong == 0 && torn == 0 && taken == kTimes, "two threads");

    if (failures == 0) std::puts("ui_screen tests passed");
    return failures != 0;
}
