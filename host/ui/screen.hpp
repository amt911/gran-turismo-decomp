// What the menus over the game show, as data, and what the player did in them. The game's thread gives the first and takes the second once per
// vblank; the thread that presents draws (host/ui/paint.hpp). Nothing here knows of a window or of Dear ImGui.
#pragma once

#include <mutex>
#include <string>
#include <vector>

#include "pad_menu.hpp"
#include "ui_row.hpp"

namespace gt::ui {

struct Screen {
    enum class Page { None, Device, Mods, Settings };
    Page page = Page::None;
    std::string title;
    std::string crumb;    // "Cheats > Race"
    std::string message;  // a refusal or a note
    std::string binding;  // what opens and closes this page: "SELECT + START | F7"
    bool message_is_error = false;
    bool capturing = false;  // waits for the key or the buttons of an action
    int selected = 0;        // a place in `rows`
    int position = 0, count = 0;  // the same in the whole page: "3 / 6"
    std::vector<Row> rows;
};

// A key of the menu. `row`: where the cursor goes first; -1 leaves it where it is.
struct Act {
    MenuKey key = MenuKey::Activate;
    int row = -1;
    bool operator==(const Act &) const = default;
};

// Between the two threads.
class Exchange {
public:
    void show(Screen screen);
    [[nodiscard]] Screen shown() const;
    [[nodiscard]] bool open() const;  // is there a page?
    void act(Act act);
    std::vector<Act> take();

private:
    mutable std::mutex mutex_;
    Screen screen_;
    std::vector<Act> acts_;
};

// The presses of Up or Down that take the cursor from one row to another. The lists go round, so the shorter way counts.
std::vector<MenuKey> steps_to(int selected, int wanted, int count);

}  // namespace gt::ui
