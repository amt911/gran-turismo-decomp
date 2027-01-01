#include "ui/menus.hpp"

#include <imgui.h>
#include <imgui_impl_vulkan.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstring>
#include <iostream>
#include <mutex>
#include <vector>

#include "lcs_display_menu.hpp"
#include "ui/paint.hpp"
#include "ui/theme.hpp"

namespace gt::ui {

namespace {

std::filesystem::path fonts_folder;

// The mouse, from the thread that reads the window's events. Dear ImGui is only for the thread that draws, so it waits here.
struct PointerEvent {
    enum class Kind { Move, Button, Wheel } kind;
    float x = 0.0f, y = 0.0f;
    int button = 0;
    bool down = false;
};
std::mutex pointer_mutex;
std::vector<PointerEvent> pointer_events;
void add(PointerEvent event) {
    const std::lock_guard lock(pointer_mutex);
    pointer_events.push_back(event);
}

// Of the thread that presents, from here on.
bool opened = false;
std::chrono::steady_clock::time_point last_picture{};

bool wanted() {
    const bool now = menus().open();
    if (!now && opened) {  // the next time the mouse starts anew
        opened = false;
        const std::lock_guard lock(pointer_mutex);
        pointer_events.clear();
    }
    return now;
}

extern const lcs::HostPointer kPointer;

bool ready(const lcs::PresentDevice &device) {
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::GetIO().IniFilename = nullptr;
    ImGui::GetIO().LogFilename = nullptr;
    if (!load_fonts(fonts_folder)) std::cerr << "[ui] no Barlow in " << fonts_folder.string() << ": the menus use the library's font\n";
    ImGui_ImplVulkan_InitInfo info{};
    info.ApiVersion = VK_API_VERSION_1_1;  // what the presenter asks for
    info.Instance = static_cast<VkInstance>(device.instance);
    info.PhysicalDevice = static_cast<VkPhysicalDevice>(device.physical);
    info.Device = static_cast<VkDevice>(device.device);
    info.Queue = static_cast<VkQueue>(device.queue);
    info.QueueFamily = device.queue_family;
    info.DescriptorPoolSize = 64u;
    info.MinImageCount = 2u;
    info.ImageCount = std::max(device.image_count, 2u);
    std::memcpy(&info.PipelineInfoMain.RenderPass, &device.render_pass, sizeof info.PipelineInfoMain.RenderPass);
    info.PipelineInfoMain.MSAASamples = VK_SAMPLE_COUNT_1_BIT;
    info.CheckVkResultFn = [](VkResult result) {
        if (result < 0) std::cerr << "[ui] Vulkan error " << static_cast<int>(result) << "\n";
    };
    if (!ImGui_ImplVulkan_Init(&info)) {
        std::cerr << "[ui] the menus cannot be drawn on this card\n";
        ImGui::DestroyContext();
        lcs::host_set_present_painter(nullptr);  // the rasterized menus again
        return false;
    }
    std::cerr << "[ui] the menus are drawn by Dear ImGui " << IMGUI_VERSION << "\n";
    lcs::host_set_pointer(&kPointer);  // only now: when SDL presents, its rasterized menus know nothing of a mouse
    return true;
}

void gone() {
    lcs::host_set_pointer(nullptr);
    ImGui_ImplVulkan_Shutdown();
    ImGui::DestroyContext();
    opened = false;
}

void paint_picture(void *command, std::uint32_t width, std::uint32_t height) {
    ImGuiIO &io = ImGui::GetIO();
    const ImVec2 size(static_cast<float>(width), static_cast<float>(height));
    const auto now = std::chrono::steady_clock::now();
    if (!opened) io.AddMousePosEvent(-FLT_MAX, -FLT_MAX), io.AddMouseButtonEvent(0, false);
    io.DeltaTime = opened ? std::clamp(std::chrono::duration<float>(now - last_picture).count(), 0.0001f, 0.1f) : 1.0f / 60.0f;
    opened = true, last_picture = now;
    io.DisplaySize = size;
    std::vector<PointerEvent> events;
    {
        const std::lock_guard lock(pointer_mutex);
        events.swap(pointer_events);
    }
    for (const PointerEvent &event : events) {
        if (event.kind == PointerEvent::Kind::Move) io.AddMousePosEvent(event.x * size.x, event.y * size.y);
        else if (event.kind == PointerEvent::Kind::Button) io.AddMouseButtonEvent(event.button, event.down);
        else io.AddMouseWheelEvent(0.0f, event.y);
    }
    ImGui_ImplVulkan_NewFrame();
    ImGui::NewFrame();
    paint(menus().shown(), menus(), size);
    ImGui::Render();
    ImGui_ImplVulkan_RenderDrawData(ImGui::GetDrawData(), static_cast<VkCommandBuffer>(command));
}

constexpr lcs::PresentPainter kPainter{&wanted, &ready, &paint_picture, &gone};
const lcs::HostPointer kPointer{[](float x, float y) { add({PointerEvent::Kind::Move, x, y}); },
                                    [](int button, bool down) { add({.kind = PointerEvent::Kind::Button, .button = button, .down = down}); },
                                    [](float lines) { add({PointerEvent::Kind::Wheel, 0.0f, lines}); }, [] { return menus().open(); }};

}  // namespace

Exchange &menus() {
    static Exchange exchange;
    return exchange;
}

void start_menus(const std::filesystem::path &fonts) {
    fonts_folder = fonts;
    lcs::host_set_present_painter(&kPainter);
}

}  // namespace gt::ui
