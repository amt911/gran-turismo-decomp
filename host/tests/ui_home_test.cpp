// The home screen's pages (host/ui/home.hpp), drawn without a window. `ui_home_tests FONTS FILE.ppm PAGE [WIDTH HEIGHT]` writes a picture of one.
#include "ui/home.hpp"
#include "ui_picture.hpp"

using namespace gt::ui;
using namespace gt::ui::test;
using gt::MenuKey;
using gt::app::Page;
using gt::app::View;

namespace {

void frame(const View &view, Exchange &clicks, ImVec2 size, bool art = false) {
    ImGui_ImplNull_NewFrame();
    ImGui::GetIO().DisplaySize = size;
    ImGui::NewFrame();
    if (art) paint_home(view, clicks, size, ImGui::GetIO().Fonts->TexRef.GetTexID(), {480.0f, 272.0f});
    else paint_home(view, clicks, size);
    ImGui::Render();
    check_places();
}

// What the model itself says in each page.
View page_of(Page page) {
    gt::app::Tools tools{[] { return std::filesystem::path(); }, [](const auto &, const auto &) {}, [] { return std::vector<Row>{from_text("Cheats  ON", false), from_text("Rollover  OFF", false)}; },
                         [](std::size_t, int) { return true; }, [] { return std::string(); }, [](const std::string &) {}};
    gt::app::Launcher app(std::move(tools));
    if (page == Page::AskDisc) return app.view();
    app.choose("/home/player/games/Gran Turismo (Europe) (v2.00).iso");
    if (page == Page::Checking) {
        View view = app.view();
        view.progress = 0.42f;
        return view;
    }
    while (app.view().page == Page::Checking) app.tick();
    for (int row = 0; page != Page::Home && app.view().page != page; ++row) {
        if (row == 5) std::abort();
        app.press(row, MenuKey::Activate);
        if (app.view().page != page && app.view().page != Page::Home) app.press(MenuKey::Close);
    }
    return app.view();
}

std::vector<Act> acts_down(const View &view, Exchange &clicks, ImVec2 size, float x) {
    std::vector<Act> all;
    for (float y = 4.0f; y < size.y; y += 12.0f) {
        ImGui::GetIO().AddMousePosEvent(x, y), frame(view, clicks, size), frame(view, clicks, size);
        ImGui::GetIO().AddMouseButtonEvent(0, true), frame(view, clicks, size);
        ImGui::GetIO().AddMouseButtonEvent(0, false), frame(view, clicks, size);
        for (const Act &act : clicks.take())
            if (std::find(all.begin(), all.end(), act) == all.end()) all.push_back(act);
    }
    return all;
}

}  // namespace

int main(int argc, char **argv) {
    Library library(argc > 1 ? argv[1] : "");
    Exchange clicks;
    if (argc > 3) {
        const int width = argc > 5 ? std::atoi(argv[4]) : 1280, height = argc > 5 ? std::atoi(argv[5]) : 720;
        View view = page_of(static_cast<Page>(std::atoi(argv[3])));
        if (argc > 6) view.message = argv[6], view.message_is_error = true;
        for (int i = 0; i < 3; ++i) frame(view, clicks, {static_cast<float>(width), static_cast<float>(height)});
        write_picture(argv[2], width, height);
        return 0;
    }
    for (const Page page : {Page::AskDisc, Page::Checking, Page::Home, Page::Mods, Page::Settings, Page::About}) {
        const View view = page_of(page);
        check(view.page == page, "the page is the one asked for");
        View worst = view;
        worst.text = worst.message = "/" + std::string(400u, 'W') + " and more words", worst.title = std::string(400u, 'M'), worst.message_is_error = true;
        for (Row &row : worst.rows) row.label = std::string(400u, 'W');
        for (const ImVec2 size : {ImVec2(640.0f, 360.0f), ImVec2(1280.0f, 720.0f), ImVec2(3840.0f, 2160.0f), ImVec2(300.0f, 900.0f)}) {
            for (const float progress : {0.0f, 0.5f, 1.0f}) {
                worst.progress = progress;
                frame(worst, clicks, size), frame(worst, clicks, size, true);
                check(ImGui::GetDrawData()->TotalVtxCount > 0, "a page is drawn");
            }
            // Every row can be reached with the mouse, at each size of a window that somebody uses.
            if (size.x < 640.0f || size.x > 1280.0f) continue;
            std::vector<int> reached;
            for (int selected = 0; selected < static_cast<int>(view.rows.size()); ++selected) {  // the cursor brings its row into the window
                View moved = view;
                moved.selected = selected;
                for (int i = 0; i < 3; ++i) frame(moved, clicks, size);
                for (const Act &act : acts_down(moved, clicks, size, 110.0f))
                    if (act.key == MenuKey::Activate && act.row == selected) reached.push_back(selected);
            }
            check(reached.size() == view.rows.size(), "page " + std::to_string(static_cast<int>(page)) + " at " + std::to_string(static_cast<int>(size.x)) + ": only " + std::to_string(reached.size()) + " rows");
        }
    }
    if (failures == 0) std::printf("ui_home tests passed (%s)\n", library.has_fonts ? "Barlow" : "the library's font");
    return failures != 0;
}
