cmake_minimum_required(VERSION 3.20)
project(gran_turismo_decomp LANGUAGES CXX)

# gt_native: GT's EBOOT recompiled by the lcs-recomp framework (tools/src/lcs-recomp, fetched and
# patched by tools/setup.sh), plus a headless host. The generated C++ in recomp/generated/ is derived
# from the user's game and is never committed. Phase 2a: no graphics, audio or input.

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

set(GT_FRAMEWORK_DIR "${CMAKE_SOURCE_DIR}/tools/src/lcs-recomp")
set(GT_GENERATED_DIR "${CMAKE_SOURCE_DIR}/recomp/generated")
set(GT_LCS_HOST_DIR "${GT_FRAMEWORK_DIR}/lcs/host")

if(NOT EXISTS "${GT_FRAMEWORK_DIR}/src/runtime.cpp")
    message(FATAL_ERROR "Recompiler framework missing: run tools/setup.sh")
endif()
# OFF: the game with our functions only, for playing. The comparison with the original (--decomp off|diff, the gate) needs it ON.
option(GT_RECOMPILED "The game's original code, recompiled, inside the program" ON)
if(GT_RECOMPILED AND NOT EXISTS "${GT_GENERATED_DIR}/generated_registry.cpp")
    message(FATAL_ERROR "Generated code missing: run `.venv/bin/python -m tools.recomp` (after tools.extract)")
endif()

# Optimisation for generated units: measured per-unit peak at -O1 with 0x8000 units is ~372 MB.
set(GT_GENERATED_OPT "-O1" CACHE STRING "Optimisation flag for generated units")

# Profile-guided optimisation (clang): GT_PGO_GENERATE=ON builds an instrumented game whose runs write .profraw files;
# GT_PGO_PROFILE=<merged .profdata> optimises with one. tools/pgo.sh does both. Measured on the laptop in power-saver,
# race route: the game thread 59 % -> 39 % of a core, the GE 508 -> 470 ns per draw (docs/FINDINGS.md, 2026-10-19).
# The profile comes from the user's own runs of the game and stays out of git (recomp/analysis/pgo/).
option(GT_PGO_GENERATE "Instrument the build for profile-guided optimisation (clang)" OFF)
set(GT_PGO_PROFILE "" CACHE FILEPATH "Merged .profdata to optimise with (clang); empty = no PGO")
if(GT_PGO_GENERATE OR GT_PGO_PROFILE)
    if(NOT CMAKE_CXX_COMPILER_ID MATCHES "Clang")
        message(FATAL_ERROR "GT_PGO_GENERATE / GT_PGO_PROFILE need clang (-DCMAKE_CXX_COMPILER=clang++)")
    endif()
endif()
if(GT_PGO_GENERATE AND GT_PGO_PROFILE)
    message(FATAL_ERROR "GT_PGO_GENERATE and GT_PGO_PROFILE are exclusive: generate in one build dir, use in another")
elseif(GT_PGO_GENERATE)
    add_compile_options(-fprofile-instr-generate)
    add_link_options(-fprofile-instr-generate)
elseif(GT_PGO_PROFILE)
    if(NOT EXISTS "${GT_PGO_PROFILE}")
        message(FATAL_ERROR "GT_PGO_PROFILE: ${GT_PGO_PROFILE} does not exist (tools/pgo.sh writes it)")
    endif()
    # A profile from an older build still helps: functions that changed are simply not profiled.
    add_compile_options("-fprofile-instr-use=${GT_PGO_PROFILE}" -Wno-profile-instr-unprofiled
                        -Wno-profile-instr-out-of-date -Wno-backend-plugin)
endif()

add_library(psprecomp_core STATIC
    "${GT_FRAMEWORK_DIR}/src/decoder.cpp"
    "${GT_FRAMEWORK_DIR}/src/deflate.cpp"
    "${GT_FRAMEWORK_DIR}/src/elf32.cpp"
    "${GT_FRAMEWORK_DIR}/src/guest_memory.cpp"
    "${GT_FRAMEWORK_DIR}/src/nid_registry.cpp"
    "${GT_FRAMEWORK_DIR}/src/program_analysis.cpp"
    "${GT_FRAMEWORK_DIR}/src/runtime.cpp"
    "${GT_FRAMEWORK_DIR}/src/sha256.cpp"
)
target_include_directories(psprecomp_core PUBLIC "${GT_FRAMEWORK_DIR}/include")

option(GT_PLAIN_MEMORY "The game's memory at its real addresses, without a check per access" OFF)
# The program that is played, without recompiled code and with the memory at its place, has a runtime of ours: no emulated memory inside. Of the
# recompiler only the readers of the program's file stay. host/own/ comes first, so `psprecomp/runtime.hpp` is ours for every file that asks for it.
add_library(gt_own_core STATIC host/own/runtime.cpp "${GT_FRAMEWORK_DIR}/src/elf32.cpp" "${GT_FRAMEWORK_DIR}/src/nid_registry.cpp"
    "${GT_FRAMEWORK_DIR}/src/sha256.cpp")
target_include_directories(gt_own_core PUBLIC host/own include "${GT_FRAMEWORK_DIR}/include")
target_compile_definitions(gt_own_core PUBLIC GT_OWN_RUNTIME)
if(GT_PLAIN_MEMORY AND NOT GT_RECOMPILED)
    set(GT_CORE gt_own_core)
else()
    set(GT_CORE psprecomp_core)
endif()

if(GT_RECOMPILED)
    file(GLOB GT_GENERATED_SOURCES CONFIGURE_DEPENDS "${GT_GENERATED_DIR}/*.cpp")
    add_library(gt_generated STATIC ${GT_GENERATED_SOURCES})
    target_include_directories(gt_generated PRIVATE "${GT_GENERATED_DIR}")
    target_link_libraries(gt_generated PUBLIC psprecomp_core)
    target_compile_options(gt_generated PRIVATE ${GT_GENERATED_OPT} -w)
    set(GT_FUNCTIONS gt_generated)
else()
    add_library(gt_own_functions STATIC host/own_functions.cpp)  # in its place: what the dispatcher finds at each address
    target_include_directories(gt_own_functions PRIVATE host include)
    target_link_libraries(gt_own_functions PUBLIC ${GT_CORE})
    set(GT_FUNCTIONS gt_own_functions)
endif()

# The original's additions, subtractions and products wrap (MIPS `addu`, `mult`), and the decompiled code writes some of
# them with signed numbers. Without this an overflow is undefined and clang drops the loop test or the range check after it
# (08BAAD9C copied one element too many, 089275B0 took the wrong branch; both found by random inputs). The generated code above only adds unsigned numbers.
if(NOT MSVC)
    add_compile_options(-fwrapv)
    add_compile_options($<$<COMPILE_LANGUAGE:CXX>:-Werror=return-type>)  # a function that gives a value and ends without one goes on into whatever comes after it
endif()
# The console rounds after each product and after each sum, and its compiler gives `char` a sign. ARM has one instruction for both with a single rounding, which
# clang takes when it can, and there `char` has no sign. The third option
# gives a number too large for its integer the largest one, as the console does, instead of whatever the compiler likes. Only for ARM: the PC's program stays as it was.
if(NOT MSVC)
    if(CMAKE_SYSTEM_PROCESSOR MATCHES "^(aarch64|arm64)")
        add_compile_options(-ffp-contract=off -fsigned-char -fno-strict-float-cast-overflow)
    endif()
endif()

# The game's memory at the PSP's addresses, and the structs of include/gt/memory.hpp as plain C++ structs there: for playing. The gate needs
# the checked form. GT_POINTER_BASE is for a system that does not give a program those addresses: the same, with a number added to each.
option(GT_POINTER_BASE "With GT_PLAIN_MEMORY: the memory anywhere, and its place added to each address" OFF)
set(GT_PLAIN_FLAGS -DGT_PLAIN_MEMORY -fno-strict-aliasing -fno-delete-null-pointer-checks
    $<$<CXX_COMPILER_ID:GNU>:--param=min-pagesize=0>)
set(GT_FRAME_PATTERN_FLAGS "SHELL:-include \"${CMAKE_SOURCE_DIR}/host/frame_pattern.hpp\" -DGT_FRAME_PATTERN=gt::frame_pattern")
if(GT_PLAIN_MEMORY)
    add_compile_options(${GT_PLAIN_FLAGS})
    if(GT_POINTER_BASE)
        add_compile_definitions(GT_POINTER_BASE)
    endif()
elseif(GT_POINTER_BASE)
    message(FATAL_ERROR "GT_POINTER_BASE is a kind of GT_PLAIN_MEMORY")
endif()
option(GT_FRAME_PATTERN "Fills each function's local variables with a byte of the environment: shows who reads one before writing it" OFF)
if(GT_FRAME_PATTERN)
    add_compile_options("$<$<COMPILE_LANGUAGE:CXX>:${GT_FRAME_PATTERN_FLAGS}>")
endif()

find_package(PkgConfig REQUIRED)
pkg_check_modules(FFMPEG REQUIRED IMPORTED_TARGET libavcodec libavformat libavutil libswresample libswscale)
pkg_check_modules(LIBCRYPTO REQUIRED IMPORTED_TARGET libcrypto)  # AES for the PSP savedata cipher (OpenSSL, system)
find_package(Threads REQUIRED)

# Kernel/IO/media HLE: host/gt_kernel.cpp, our copy of lcs-recomp's lcs_profile.cpp (MIT, notice kept)
# extended for GT. SAS, media decoding and GE list walking compile from the pinned checkout (MIT, not
# vendored). Rendering, audio output, window, menu and language hooks are headless stubs of ours.
# Decompiled functions (src/) register themselves with GT_DECOMP; compiled straight into gt_native so the
# static registrars are never dropped by the linker.
file(GLOB_RECURSE GT_DECOMP_SOURCES CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/src/*.cpp")
add_library(gt_game_objs OBJECT ${GT_DECOMP_SOURCES})
target_include_directories(gt_game_objs PRIVATE host include "${GT_LCS_HOST_DIR}")
target_link_libraries(gt_game_objs PRIVATE ${GT_CORE})
# A word where a float is wanted, or the other way round, is never meant in the decompiled code: the bits have to be kept (`float_of`, `bits_of`),
# and C++ converts the number without a word (docs/FINDINGS.md).
if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    set(GT_NUMBER_FLAGS -Werror=implicit-int-float-conversion -Werror=float-conversion)
    target_compile_options(gt_game_objs PRIVATE ${GT_NUMBER_FLAGS})
endif()

# Nine tenths of the time of a source went to reading headers. Here clang reads those of the whole game once, and the templates and inline
# functions in them are ready too: without that second part (CMAKE_PCH_INSTANTIATE_TEMPLATES, on by default) it saves almost nothing.
# The code that comes out is the same (docs/FINDINGS.md, 2026-12-28).
option(GT_PRECOMPILED_HEADERS "The headers of the game are read once for all its sources (clang)" ON)
if(GT_PRECOMPILED_HEADERS AND CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    file(GLOB GT_GAME_HEADERS CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/include/gt/types/*.hpp" "${CMAKE_SOURCE_DIR}/include/gt/functions/*.hpp"
        "${CMAKE_SOURCE_DIR}/include/gt/globals/*.hpp")
    target_precompile_headers(gt_game_objs PRIVATE "${CMAKE_SOURCE_DIR}/include/gt/game/typed.hpp" "${CMAKE_SOURCE_DIR}/include/gt/vector_math.hpp" ${GT_GAME_HEADERS})
    target_compile_options(gt_game_objs PRIVATE "SHELL:-Xclang -fno-pch-timestamp")  # so that ccache can give one back
endif()

# Everything both executables share. An OBJECT library, so the GT_DECOMP registrars in src/ are
# linked in whole (a static archive would let the linker drop them).
# KIRK slot keys for the PSP savedata cipher (spec docs/superpowers/specs/2026-10-23-savedata-routes-design.md): read as
# data from the pinned pspdecrypt checkout tools/setup.sh fetches, checked against config/kirk_slot_keys.sha256, written
# under the build directory only — never committed.
set(GT_GENERATED_DIR "${CMAKE_BINARY_DIR}/generated")
add_custom_command(
    OUTPUT "${GT_GENERATED_DIR}/kirk_slot_keys.hpp"
    COMMAND ${CMAKE_COMMAND} -E make_directory "${GT_GENERATED_DIR}"
    COMMAND "${CMAKE_SOURCE_DIR}/.venv/bin/python" -I tools/savedata.py keys "${GT_GENERATED_DIR}/kirk_slot_keys.hpp"
    WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
    DEPENDS tools/savedata.py config/kirk_slot_keys.sha256 tools/src/pspdecrypt/libkirk/kirk_engine.c
    VERBATIM)
add_custom_target(gt_kirk_slot_keys DEPENDS "${GT_GENERATED_DIR}/kirk_slot_keys.hpp")
# The host's answers to the PSP's system functions, by name (host/platform/answers.hpp). Their tests use the same objects.
add_library(gt_platform OBJECT
    host/platform/by_number.cpp
    host/platform/channels.cpp
    host/platform/clock.cpp
    host/platform/console.cpp
    host/platform/controls.cpp
    host/platform/dialogs.cpp
    host/first_start.cpp
    host/iso_disc.cpp
    host/platform/files.cpp
    host/platform/films.cpp
    host/platform/fonts.cpp
    host/platform/modules.cpp
    host/platform/network.cpp
    host/platform/saved_games.cpp
    host/platform/screen.cpp
    host/platform/songs.cpp
    host/platform/scheduler.cpp
    host/platform/threads.cpp
    host/platform/turns.cpp
    host/platform/user_memory.cpp
    host/platform/voices.cpp
    host/platform/waits.cpp
    host/atrac_decoder.cpp
    host/audio_dump.cpp
    host/movie_decoder.cpp
    host/own_module.cpp
    host/pgf.cpp
    host/ps_demux.cpp
    host/psmf.cpp
    host/psp_savedata_crypto.cpp
    host/saves_folder.cpp
    host/utility_dialog.cpp
)
target_include_directories(gt_platform PRIVATE host include "${GT_LCS_HOST_DIR}" "${GT_GENERATED_DIR}")
target_link_libraries(gt_platform PRIVATE ${GT_CORE} PkgConfig::FFMPEG PkgConfig::LIBCRYPTO)
add_dependencies(gt_platform gt_kirk_slot_keys)
# PSP fonts fetched by tools/setup.sh (never committed): where host/platform/fonts.cpp looks for them.
target_compile_definitions(gt_platform PRIVATE
    GT_DEFAULT_FONT_DIR="${CMAKE_SOURCE_DIR}/tools/src/ppsspp-fonts/assets/flash0/font")
add_library(gt_main_obj OBJECT host/main.cpp)  # apart: a test has a main of its own
target_include_directories(gt_main_obj PRIVATE host include "${GT_LCS_HOST_DIR}" "${GT_GENERATED_DIR}")
target_link_libraries(gt_main_obj PRIVATE ${GT_CORE} PkgConfig::FFMPEG PkgConfig::LIBCRYPTO)
add_dependencies(gt_main_obj gt_kirk_slot_keys)
if(NOT GT_RECOMPILED)
    target_compile_definitions(gt_main_obj PRIVATE GT_WITHOUT_RECOMPILED)
endif()
add_library(gt_host_objs OBJECT
    host/diff_harness.cpp
    host/type_notes.cpp
    host/synth_case.cpp
    host/synth_report.cpp
    host/import_replay.cpp
    host/unwind_input.cpp
    host/terminal_stop.cpp
    host/diff_compare.cpp
    host/known_difference.cpp
    host/vector_leftovers.cpp
    host/probes.cpp
    host/direct_call.cpp
    host/guest_call.cpp
   
    host/game_window.cpp
    host/kernel_isolation.cpp
    host/ge_trace.cpp
    host/list_log.cpp
    host/dirty_pages.cpp
    host/frame_dump.cpp
    host/image_ppm.cpp
    host/pad_script.cpp
    host/pad_record.cpp
    host/pad_sequence.cpp
    host/gt_kernel.cpp
    host/absent_answers.cpp
    host/gt_ge_exec.cpp
    host/draw/direct.cpp
    host/draw/draw_state.cpp
    host/draw/card_draw.cpp
    host/texture_dump.cpp
    host/texture_name.cpp
    host/texture_coverage.cpp
    host/txs3.cpp
    host/texture_extract.cpp
    host/ge_state_revision.cpp
    host/vblank_pacer.cpp
    host/display_phase.cpp
    host/frame_log.cpp
    "${GT_LCS_HOST_DIR}/ge_renderer.cpp"
)
target_include_directories(gt_host_objs PRIVATE host include "${GT_LCS_HOST_DIR}" "${GT_GENERATED_DIR}")
# GT_TEXTURE_DUMP (host/texture_dump.cpp): stb_image_write and xxHash, header-only, fetched by tools/setup.sh.
set_source_files_properties(host/texture_dump.cpp host/texture_name.cpp host/texture_extract.cpp PROPERTIES
    INCLUDE_DIRECTORIES "${CMAKE_SOURCE_DIR}/tools/src/stb;${CMAKE_SOURCE_DIR}/tools/src/xxhash")
target_link_libraries(gt_host_objs PRIVATE ${GT_CORE} PkgConfig::FFMPEG PkgConfig::LIBCRYPTO)
add_dependencies(gt_host_objs gt_kirk_slot_keys)
# Host UI (lcs patch 0069): Barlow + stb_truetype fetched by tools/setup.sh (never committed); without the font the UI draws in 5x7.
set(GT_UI_FONT_DIR "${CMAKE_SOURCE_DIR}/tools/src/fonts")
set_source_files_properties("${GT_LCS_HOST_DIR}/lcs_host_style.cpp" PROPERTIES
    INCLUDE_DIRECTORIES "${CMAKE_SOURCE_DIR}/tools/src/stb" COMPILE_DEFINITIONS "GT_UI_FONT_DIR=\"${GT_UI_FONT_DIR}\"")

# gt_native: headless (no window, audio or input; GT_PAD scripts the pad). The differential harness
# and the boot checks run this one.
add_executable(gt_native $<TARGET_OBJECTS:gt_main_obj> $<TARGET_OBJECTS:gt_host_objs> $<TARGET_OBJECTS:gt_platform> $<TARGET_OBJECTS:gt_game_objs> host/headless_backends.cpp)
target_include_directories(gt_native PRIVATE host include "${GT_LCS_HOST_DIR}")
target_link_libraries(gt_native PRIVATE ${GT_FUNCTIONS} ${GT_CORE} PkgConfig::FFMPEG PkgConfig::LIBCRYPTO Threads::Threads)

# gt_play: the same game with lcs-recomp's real host backends (SDL2 window and input, audio output,
# Vulkan GE backend), compiled from the pinned checkout (MIT, not vendored), plus our hooks for what
# GT must not get from LCS (host/play_backends.cpp). Design: docs/superpowers/specs/
# 2026-10-10-playable-window-design.md.
pkg_check_modules(SDL2 IMPORTED_TARGET sdl2)
pkg_check_modules(VULKAN IMPORTED_TARGET vulkan)
find_program(GT_GLSLANG NAMES glslangValidator glslang)
if(SDL2_FOUND AND VULKAN_FOUND AND GT_GLSLANG)
    option(GT_PLAY "Build gt_play (window, input, audio)" ON)
else()
    option(GT_PLAY "Build gt_play (window, input, audio)" OFF)
endif()
if(GT_PLAY)
    # The menus over the game (host/ui/): fetched by tools/setup.sh, never committed.
    set(GT_IMGUI_DIR "${CMAKE_SOURCE_DIR}/tools/src/imgui")
    if(NOT EXISTS "${GT_IMGUI_DIR}/imgui.h")
        message(FATAL_ERROR "tools/src/imgui is missing: run tools/setup.sh")
    endif()
    add_library(gt_imgui STATIC "${GT_IMGUI_DIR}/imgui.cpp" "${GT_IMGUI_DIR}/imgui_draw.cpp" "${GT_IMGUI_DIR}/imgui_tables.cpp" "${GT_IMGUI_DIR}/imgui_widgets.cpp"
        "${GT_IMGUI_DIR}/backends/imgui_impl_vulkan.cpp")
    target_include_directories(gt_imgui SYSTEM PUBLIC "${GT_IMGUI_DIR}" "${GT_IMGUI_DIR}/backends")
    if(EXISTS "${CMAKE_SOURCE_DIR}/tools/src/Vulkan-Headers/include/vulkan/vulkan.h")  # tools/setup.sh
        target_include_directories(gt_imgui SYSTEM BEFORE PUBLIC "${CMAKE_SOURCE_DIR}/tools/src/Vulkan-Headers/include")
    endif()
    target_compile_definitions(gt_imgui PUBLIC IMGUI_DISABLE_DEMO_WINDOWS IMGUI_DISABLE_OBSOLETE_FUNCTIONS)
    target_compile_options(gt_imgui PRIVATE -w)
    target_link_libraries(gt_imgui PUBLIC PkgConfig::VULKAN)
    # Its own copy of the library, with the library's assertions on: they are off in a build for playing.
    add_executable(ui_paint_tests host/tests/ui_paint_test.cpp host/ui/paint.cpp host/ui/theme.cpp host/ui/screen.cpp "${GT_IMGUI_DIR}/imgui.cpp"
        "${GT_IMGUI_DIR}/imgui_draw.cpp" "${GT_IMGUI_DIR}/imgui_tables.cpp" "${GT_IMGUI_DIR}/imgui_widgets.cpp" "${GT_IMGUI_DIR}/backends/imgui_impl_null.cpp")
    target_include_directories(ui_paint_tests PRIVATE host include)
    target_include_directories(ui_paint_tests SYSTEM PRIVATE "${GT_IMGUI_DIR}" "${GT_IMGUI_DIR}/backends")
    target_compile_definitions(ui_paint_tests PRIVATE IMGUI_DISABLE_DEMO_WINDOWS IMGUI_DISABLE_OBSOLETE_FUNCTIONS)
    target_compile_options(ui_paint_tests PRIVATE -UNDEBUG)
    add_test(NAME ui_paint COMMAND ui_paint_tests "${CMAKE_SOURCE_DIR}/tools/src/fonts")
    add_test(NAME ui_paint_no_fonts COMMAND ui_paint_tests)
    add_executable(ui_home_tests host/tests/ui_home_test.cpp host/ui/home.cpp host/ui/paint.cpp host/ui/theme.cpp host/ui/screen.cpp host/ui_row.cpp host/app/launcher.cpp host/app/settings.cpp
        "${GT_IMGUI_DIR}/imgui.cpp" "${GT_IMGUI_DIR}/imgui_draw.cpp" "${GT_IMGUI_DIR}/imgui_tables.cpp" "${GT_IMGUI_DIR}/imgui_widgets.cpp" "${GT_IMGUI_DIR}/backends/imgui_impl_null.cpp")
    target_include_directories(ui_home_tests PRIVATE host include)
    target_include_directories(ui_home_tests SYSTEM PRIVATE "${GT_IMGUI_DIR}" "${GT_IMGUI_DIR}/backends")
    target_compile_definitions(ui_home_tests PRIVATE IMGUI_DISABLE_DEMO_WINDOWS IMGUI_DISABLE_OBSOLETE_FUNCTIONS)
    target_compile_options(ui_home_tests PRIVATE -UNDEBUG)
    target_link_libraries(ui_home_tests PRIVATE Threads::Threads)
    add_test(NAME ui_home COMMAND ui_home_tests "${CMAKE_SOURCE_DIR}/tools/src/fonts")
    set(GT_PLAY_GENERATED "${CMAKE_BINARY_DIR}/play_generated")
    set(GT_GE_SPV_HEADER "${GT_PLAY_GENERATED}/vulkan/ge_spv.hpp")
    add_custom_command(
        OUTPUT "${GT_GE_SPV_HEADER}"
        COMMAND ${CMAKE_COMMAND}
            -DGLSLANG=${GT_GLSLANG}
            -DVERT=${GT_LCS_HOST_DIR}/vulkan/ge.vert
            -DFRAG=${GT_LCS_HOST_DIR}/vulkan/ge.frag
            -DPRESENT_VERT=${GT_LCS_HOST_DIR}/vulkan/present.vert
            -DPRESENT_FRAG=${GT_LCS_HOST_DIR}/vulkan/present.frag
            -DOUT=${GT_GE_SPV_HEADER}
            -P ${GT_LCS_HOST_DIR}/vulkan/embed_spirv.cmake
        DEPENDS ${GT_LCS_HOST_DIR}/vulkan/ge.vert ${GT_LCS_HOST_DIR}/vulkan/ge.frag
                ${GT_LCS_HOST_DIR}/vulkan/present.vert ${GT_LCS_HOST_DIR}/vulkan/present.frag
                ${GT_LCS_HOST_DIR}/vulkan/embed_spirv.cmake
        COMMENT "Compiling Vulkan GE shaders"
        VERBATIM)
    add_executable(gt_pack_font5x7 "${GT_LCS_HOST_DIR}/pack_font5x7.cpp")
    set(GT_FONT_HEADER "${GT_PLAY_GENERATED}/host_font_5x7.hpp")
    add_custom_command(
        OUTPUT "${GT_FONT_HEADER}"
        COMMAND ${CMAKE_COMMAND} -E make_directory "${GT_PLAY_GENERATED}"
        COMMAND gt_pack_font5x7 "${GT_LCS_HOST_DIR}/font5x7.txt" "${GT_FONT_HEADER}"
        DEPENDS gt_pack_font5x7 "${GT_LCS_HOST_DIR}/font5x7.txt"
        COMMENT "Packing host menu font"
        VERBATIM)
    add_executable(gt_play
        $<TARGET_OBJECTS:gt_main_obj> $<TARGET_OBJECTS:gt_host_objs> $<TARGET_OBJECTS:gt_platform> $<TARGET_OBJECTS:gt_game_objs>
        host/play_backends.cpp
        host/mod_loader.cpp host/mod_hooks.cpp host/mod_manifest.cpp host/mod_menu.cpp host/mod_services.cpp host/tilt_free.cpp host/mod_camera.cpp host/game_state.cpp host/mesh_blob.cpp host/pad_menu.cpp host/ui_row.cpp host/ui_view.cpp
        host/ui/menus.cpp host/ui/paint.cpp host/ui/screen.cpp host/ui/theme.cpp
        host/cheat_device/bindings.cpp host/cheat_device/menu.cpp host/cheat_device/device.cpp host/cheat_device/keyboard_sdl.cpp
        host/draw_composite.cpp host/draw_log.cpp
        "${GT_LCS_HOST_DIR}/display_window.cpp"
        "${GT_LCS_HOST_DIR}/display_window_sdl.cpp"
        "${GT_LCS_HOST_DIR}/ge_gpu_backend_vulkan.cpp"
        "${GT_LCS_HOST_DIR}/lcs_audio_output.cpp"
        "${GT_LCS_HOST_DIR}/lcs_controls.cpp"
        "${GT_LCS_HOST_DIR}/lcs_display_menu.cpp"
        "${GT_LCS_HOST_DIR}/lcs_host_style.cpp"
        "${GT_LCS_HOST_DIR}/lcs_fps_overlay.cpp"
        "${GT_LCS_HOST_DIR}/lcs_frame_limit.cpp"
        "${GT_LCS_HOST_DIR}/lcs_menu.cpp"
        "${GT_LCS_HOST_DIR}/lcs_render_config.cpp"
        "${GT_LCS_HOST_DIR}/lcs_runtime_log.cpp"
        "${GT_GE_SPV_HEADER}" "${GT_FONT_HEADER}")
    target_compile_definitions(gt_play PRIVATE LCS_VULKAN_GE_BACKEND=1)
    target_include_directories(gt_play PRIVATE include)  # gt_mod/gt_mod_api.h
    target_link_libraries(gt_play PRIVATE gt_imgui)
    set_property(SOURCE host/play_backends.cpp APPEND PROPERTY COMPILE_DEFINITIONS "GT_UI_FONT_DIR=\"${GT_UI_FONT_DIR}\"")
    # Verification only: a trampoline that ignores the mods' `active` flag (tools/mod_pedals_check.sh --toggle-off --sabotage-active must FAIL).
    option(GT_MOD_SABOTAGE_IGNORE_ACTIVE "sabotage: mod hooks ignore the menu's on/off" OFF)
    if(GT_MOD_SABOTAGE_IGNORE_ACTIVE)
        set_source_files_properties(host/mod_hooks.cpp PROPERTIES COMPILE_DEFINITIONS GT_MOD_SABOTAGE_IGNORE_ACTIVE=1)
    endif()
    # Verification only: the pad chord that opens the F9 menu never fires (tools/mod_cheats_check.sh --sabotage-chord must FAIL).
    option(GT_PAD_MENU_SABOTAGE_IGNORE_CHORD "sabotage: the pad chord never opens the mod menu" OFF)
    option(GT_PAD_MENU_SABOTAGE_NO_HIDE "sabotage: the game keeps seeing the pad while the mod menu is open" OFF)
    if(GT_PAD_MENU_SABOTAGE_IGNORE_CHORD)
        set_property(SOURCE host/play_backends.cpp APPEND PROPERTY COMPILE_DEFINITIONS GT_PAD_MENU_SABOTAGE_IGNORE_CHORD=1)
    endif()
    if(GT_PAD_MENU_SABOTAGE_NO_HIDE)
        set_property(SOURCE host/play_backends.cpp APPEND PROPERTY COMPILE_DEFINITIONS GT_PAD_MENU_SABOTAGE_NO_HIDE=1)
    endif()
    # Verification only: SELECT+START opens phase 1's overlay page instead of the panel (mod_cheats_check.sh --pad --sabotage-overlay must FAIL).
    option(GT_PANEL_SABOTAGE_USE_OVERLAY "sabotage: the cheat device opens as the F9 overlay page, not as the host panel" OFF)
    if(GT_PANEL_SABOTAGE_USE_OVERLAY)
        set_property(SOURCE host/play_backends.cpp APPEND PROPERTY COMPILE_DEFINITIONS GT_PANEL_SABOTAGE_USE_OVERLAY=1)
    endif()
    # Verification only (tools/mod_draw_check.sh --sabotage-flush / --sabotage-grade must FAIL): the draw list is never handed to the window / dump;
    # the scene grade never reaches the window / dump.
    option(GT_DRAW_SABOTAGE_NO_FLUSH "sabotage: the mods' draw lists are dropped" OFF)
    if(GT_DRAW_SABOTAGE_NO_FLUSH)
        set_property(SOURCE host/play_backends.cpp APPEND PROPERTY COMPILE_DEFINITIONS GT_DRAW_SABOTAGE_NO_FLUSH=1)
    endif()
    option(GT_GRADE_SABOTAGE_IGNORE "sabotage: the scene grade is ignored" OFF)
    if(GT_GRADE_SABOTAGE_IGNORE)
        set_property(SOURCE host/play_backends.cpp APPEND PROPERTY COMPILE_DEFINITIONS GT_GRADE_SABOTAGE_IGNORE=1)
    endif()
    # Verification only: a held-back button released inside its window never reaches the game (mod_reset_check.sh --tap --sabotage-notap, API 4).
    option(GT_PAD_MENU_SABOTAGE_NO_REPLAY "sabotage: the late tap of a held-back button is swallowed" OFF)
    if(GT_PAD_MENU_SABOTAGE_NO_REPLAY)
        set_property(SOURCE host/play_backends.cpp APPEND PROPERTY COMPILE_DEFINITIONS GT_PAD_MENU_SABOTAGE_NO_REPLAY=1)
    endif()
    # Verification only: the cheat device's bindings accept a combination another action holds (mod_cheats_check.sh --sabotage-conflict must FAIL).
    option(GT_DEVICE_SABOTAGE_ALLOW_CONFLICT "sabotage: the cheat device does not refuse a taken binding" OFF)
    if(GT_DEVICE_SABOTAGE_ALLOW_CONFLICT)
        set_property(SOURCE host/cheat_device/bindings.cpp APPEND PROPERTY COMPILE_DEFINITIONS GT_DEVICE_SABOTAGE_ALLOW_CONFLICT=1)
    endif()
    if(EXISTS "${CMAKE_SOURCE_DIR}/tools/src/Vulkan-Headers/include/vulkan/vulkan.h")  # tools/setup.sh
        target_include_directories(gt_play BEFORE PRIVATE "${CMAKE_SOURCE_DIR}/tools/src/Vulkan-Headers/include")
    endif()
    target_include_directories(gt_play BEFORE PRIVATE "${GT_PLAY_GENERATED}")
    target_include_directories(gt_play PRIVATE host include "${GT_LCS_HOST_DIR}")
    target_link_libraries(gt_play PRIVATE ${GT_FUNCTIONS} ${GT_CORE} PkgConfig::FFMPEG PkgConfig::LIBCRYPTO PkgConfig::SDL2
                          PkgConfig::VULKAN Threads::Threads ${CMAKE_DL_LIBS})
    # The user's settings live in build/gt_play.ini: copy the template only when there is none, so a reconfigure or a
    # pull that changes config/gt_play.ini doesn't wipe them (keys an older copy lacks take the program's defaults).
    if(NOT EXISTS "${CMAKE_BINARY_DIR}/gt_play.ini")
        file(COPY "${CMAKE_SOURCE_DIR}/config/gt_play.ini" DESTINATION "${CMAKE_BINARY_DIR}")
    endif()
endif()

# Host unit tests (plain executables run by CTest): `ctest --test-dir build`.
enable_testing()
add_executable(host_tests host/tests/diff_compare_test.cpp host/diff_compare.cpp)
target_include_directories(host_tests PRIVATE host include)
add_test(NAME diff_compare COMMAND host_tests)
add_executable(texture_name_tests host/tests/texture_name_test.cpp host/texture_name.cpp)
target_include_directories(texture_name_tests PRIVATE host include "${CMAKE_SOURCE_DIR}/tools/src/xxhash")
add_test(NAME texture_name COMMAND texture_name_tests)
add_executable(texture_coverage_tests host/tests/texture_coverage_test.cpp host/texture_coverage.cpp)
target_include_directories(texture_coverage_tests PRIVATE host include)
add_test(NAME texture_coverage COMMAND texture_coverage_tests)
add_executable(txs3_tests host/tests/txs3_test.cpp host/txs3.cpp)
target_include_directories(txs3_tests PRIVATE host include)
add_test(NAME txs3 COMMAND txs3_tests)
add_executable(ge_state_revision_tests host/tests/ge_state_revision_test.cpp host/ge_state_revision.cpp)
target_include_directories(ge_state_revision_tests PRIVATE host include)
add_test(NAME ge_state_revision COMMAND ge_state_revision_tests)
add_executable(vblank_pacer_tests host/tests/vblank_pacer_test.cpp host/vblank_pacer.cpp host/display_phase.cpp)
target_include_directories(vblank_pacer_tests PRIVATE host include)
add_test(NAME vblank_pacer COMMAND vblank_pacer_tests)
add_executable(display_phase_tests host/tests/display_phase_test.cpp host/vblank_pacer.cpp host/display_phase.cpp)
target_include_directories(display_phase_tests PRIVATE host include)
add_test(NAME display_phase COMMAND display_phase_tests)
# The renderer takes the state of a draw with names.
set(GT_DRAW_STATE_SOURCES host/draw/draw_state.cpp host/draw/card_draw.cpp)
add_executable(ge_blend_tests host/tests/ge_blend_test.cpp "${GT_LCS_HOST_DIR}/ge_renderer.cpp" ${GT_DRAW_STATE_SOURCES} host/headless_backends.cpp)
target_include_directories(ge_blend_tests PRIVATE host include "${GT_LCS_HOST_DIR}")
target_link_libraries(ge_blend_tests PRIVATE psprecomp_core)
add_test(NAME ge_blend COMMAND ge_blend_tests)
# What the graphics library asks of the card by name, against the chip's own numbers.
add_executable(gpu_words_tests host/tests/gpu_words_test.cpp)
target_include_directories(gpu_words_tests PRIVATE include)
target_link_libraries(gpu_words_tests PRIVATE psprecomp_core)
add_test(NAME gpu_words COMMAND gpu_words_tests)
# The state of a draw with names, against the reader of numbers that the renderer had before.
add_executable(draw_state_tests host/tests/draw_state_test.cpp host/ge_state_revision.cpp ${GT_DRAW_STATE_SOURCES} "${GT_LCS_HOST_DIR}/ge_renderer.cpp" host/headless_backends.cpp)
target_include_directories(draw_state_tests PRIVATE host include "${GT_LCS_HOST_DIR}")
target_link_libraries(draw_state_tests PRIVATE psprecomp_core)
add_test(NAME draw_state COMMAND draw_state_tests)
add_executable(ge_stencil_tests host/tests/ge_stencil_test.cpp "${GT_LCS_HOST_DIR}/ge_renderer.cpp" ${GT_DRAW_STATE_SOURCES} host/headless_backends.cpp)
target_include_directories(ge_stencil_tests PRIVATE host include "${GT_LCS_HOST_DIR}")
target_link_libraries(ge_stencil_tests PRIVATE psprecomp_core)
add_test(NAME ge_stencil COMMAND ge_stencil_tests)
add_executable(memory_blocks_tests host/tests/memory_blocks_test.cpp)
target_include_directories(memory_blocks_tests PRIVATE host)
add_test(NAME memory_blocks COMMAND memory_blocks_tests)
add_executable(strip_groups_tests host/tests/strip_groups_test.cpp "${GT_LCS_HOST_DIR}/ge_renderer.cpp" ${GT_DRAW_STATE_SOURCES})
target_include_directories(strip_groups_tests PRIVATE host include "${GT_LCS_HOST_DIR}")
target_link_libraries(strip_groups_tests PRIVATE psprecomp_core)
add_test(NAME strip_groups COMMAND strip_groups_tests)
add_executable(ge_trace_tests host/tests/ge_trace_test.cpp host/ge_trace.cpp)
target_include_directories(ge_trace_tests PRIVATE host include)
target_link_libraries(ge_trace_tests PRIVATE psprecomp_core)
add_test(NAME ge_trace COMMAND ge_trace_tests)
add_executable(list_log_tests host/tests/list_log_test.cpp host/list_log.cpp)
target_include_directories(list_log_tests PRIVATE host include)
target_link_libraries(list_log_tests PRIVATE psprecomp_core)
add_test(NAME list_log COMMAND list_log_tests)
add_executable(draw_log_tests host/tests/draw_log_test.cpp host/draw_log.cpp)
target_include_directories(draw_log_tests PRIVATE host include "${GT_LCS_HOST_DIR}")
add_test(NAME draw_log COMMAND draw_log_tests)
add_executable(render_commands_tests host/tests/render_commands_test.cpp)
target_include_directories(render_commands_tests PRIVATE include)
add_test(NAME render_commands COMMAND render_commands_tests)
add_executable(savedata_crypto_tests host/tests/savedata_crypto_test.cpp host/psp_savedata_crypto.cpp)
target_include_directories(savedata_crypto_tests PRIVATE host include)
target_link_libraries(savedata_crypto_tests PRIVATE PkgConfig::LIBCRYPTO)
add_test(NAME savedata_crypto COMMAND savedata_crypto_tests)
add_executable(audio_mixer_tests host/tests/audio_mixer_test.cpp)
target_include_directories(audio_mixer_tests PRIVATE "${GT_LCS_HOST_DIR}")
add_test(NAME audio_mixer COMMAND audio_mixer_tests)
add_executable(frame_log_tests host/tests/frame_log_test.cpp host/frame_log.cpp)
target_include_directories(frame_log_tests PRIVATE host include)
add_test(NAME frame_log COMMAND frame_log_tests)
add_executable(dirty_pages_tests host/tests/dirty_pages_test.cpp host/dirty_pages.cpp)
target_include_directories(dirty_pages_tests PRIVATE host include)
target_link_libraries(dirty_pages_tests PRIVATE Threads::Threads)
add_test(NAME dirty_pages COMMAND dirty_pages_tests)
add_executable(type_notes_tests host/tests/type_notes_test.cpp host/type_notes.cpp)
target_include_directories(type_notes_tests PRIVATE host include)
target_link_libraries(type_notes_tests PRIVATE psprecomp_core)
add_test(NAME type_notes COMMAND type_notes_tests)
add_executable(unwind_input_tests host/tests/unwind_input_test.cpp host/unwind_input.cpp)
target_include_directories(unwind_input_tests PRIVATE host include)
add_test(NAME unwind_input COMMAND unwind_input_tests)

add_executable(known_difference_tests host/tests/known_difference_test.cpp host/known_difference.cpp)
target_include_directories(known_difference_tests PRIVATE host include)
add_test(NAME known_difference COMMAND known_difference_tests)
add_executable(vector_leftovers_tests host/tests/vector_leftovers_test.cpp host/vector_leftovers.cpp)
target_include_directories(vector_leftovers_tests PRIVATE host)
add_test(NAME vector_leftovers COMMAND vector_leftovers_tests)
add_executable(vector_math_tests host/tests/vector_math_test.cpp)
target_include_directories(vector_math_tests PRIVATE host include)
target_link_libraries(vector_math_tests PRIVATE psprecomp_core)
add_test(NAME vector_math COMMAND vector_math_tests)
add_executable(terminal_stop_tests host/tests/terminal_stop_test.cpp host/terminal_stop.cpp)
target_include_directories(terminal_stop_tests PRIVATE host include)
add_test(NAME terminal_stop COMMAND terminal_stop_tests)
add_executable(import_replay_tests host/tests/import_replay_test.cpp host/import_replay.cpp)
target_include_directories(import_replay_tests PRIVATE host include)
add_test(NAME import_replay COMMAND import_replay_tests)
add_executable(import_lists_tests host/tests/import_lists_test.cpp)
target_include_directories(import_lists_tests PRIVATE host include)
add_test(NAME import_lists COMMAND import_lists_tests)
add_executable(image_ppm_tests host/tests/image_ppm_test.cpp host/image_ppm.cpp)
target_include_directories(image_ppm_tests PRIVATE host include)
add_test(NAME image_ppm COMMAND image_ppm_tests)
add_executable(dump_bucket_tests host/tests/dump_bucket_test.cpp)
target_include_directories(dump_bucket_tests PRIVATE host include)
add_test(NAME dump_bucket COMMAND dump_bucket_tests)
add_executable(psmf_tests host/tests/psmf_test.cpp host/psmf.cpp)
target_include_directories(psmf_tests PRIVATE host include)
add_test(NAME psmf COMMAND psmf_tests)
enable_language(C)  # host/tests/mod_api_c_check.c proves the mod SDK header is valid C99
set(CMAKE_C_STANDARD 99)
add_executable(mod_manifest_tests host/tests/mod_manifest_test.cpp host/mod_manifest.cpp host/tests/mod_api_c_check.c)
target_include_directories(mod_manifest_tests PRIVATE host include)
add_test(NAME mod_manifest COMMAND mod_manifest_tests)
add_executable(game_state_tests host/tests/game_state_test.cpp host/game_state.cpp host/mesh_blob.cpp)  # named mod SDK state (API v3)
target_include_directories(game_state_tests PRIVATE host include)
target_link_libraries(game_state_tests PRIVATE psprecomp_core)
add_test(NAME game_state COMMAND game_state_tests)
add_executable(mesh_blob_tests host/tests/mesh_blob_test.cpp host/mesh_blob.cpp)  # GE blobs for the deformation mod (API v5)
target_include_directories(mesh_blob_tests PRIVATE host include)
target_link_libraries(mesh_blob_tests PRIVATE psprecomp_core)
add_test(NAME mesh_blob COMMAND mesh_blob_tests)
# Mod downloader core (host/mod_install.hpp): index, verify, unpack, merge, install. libarchive + OpenSSL (system packages).
find_package(LibArchive)
find_package(OpenSSL COMPONENTS Crypto)
if(LibArchive_FOUND AND OpenSSL_FOUND)
    add_library(gt_mod_install STATIC host/mod_install.cpp host/mini_json.cpp)
    target_include_directories(gt_mod_install PUBLIC host include)
    target_link_libraries(gt_mod_install PUBLIC LibArchive::LibArchive OpenSSL::Crypto)
    add_executable(mod_install_tests host/tests/mod_install_test.cpp host/mod_manifest.cpp)
    target_link_libraries(mod_install_tests PRIVATE gt_mod_install)
    add_test(NAME mod_install COMMAND mod_install_tests)
    find_package(CURL)
    if(CURL_FOUND)
        target_sources(gt_mod_install PRIVATE host/mod_fetch.cpp)
        target_link_libraries(gt_mod_install PUBLIC CURL::libcurl)
        add_executable(mod_fetch_tests host/tests/mod_fetch_test.cpp host/mod_manifest.cpp)
        target_link_libraries(mod_fetch_tests PRIVATE gt_mod_install)
        add_test(NAME mod_fetch COMMAND mod_fetch_tests)  # GT_NET_TEST=1: downloads the real release too
        target_sources(gt_mod_install PRIVATE host/mod_store.cpp)
        add_executable(mod_store_tests host/tests/mod_store_test.cpp host/mod_manifest.cpp)
        target_link_libraries(mod_store_tests PRIVATE gt_mod_install)
        add_test(NAME mod_store COMMAND mod_store_tests)
        if(TARGET gt_play)  # the F9 MODS page gets the GET MODS rows
            target_link_libraries(gt_play PRIVATE gt_mod_install)
            target_compile_definitions(gt_play PRIVATE GT_MOD_DOWNLOADER=1)
        endif()
    endif()
endif()
# Turismo PC's home screen (host/app/): asks for the ISO, and starts gt_play, which is beside it.
add_executable(app_process_tests host/tests/app_process_test.cpp host/app/process.cpp)
target_include_directories(app_process_tests PRIVATE host)
add_test(NAME app_process COMMAND app_process_tests)
add_executable(app_tools_tests host/tests/app_tools_test.cpp host/app/launcher.cpp host/app/process.cpp host/app/tools.cpp host/app/settings.cpp host/first_start.cpp host/iso_disc.cpp host/mod_manifest.cpp host/ui_row.cpp)
target_include_directories(app_tools_tests PRIVATE host)
target_link_libraries(app_tools_tests PRIVATE PkgConfig::LIBCRYPTO Threads::Threads)
add_test(NAME app_tools COMMAND app_tools_tests)
pkg_check_modules(DBUS IMPORTED_TARGET dbus-1)
if(TARGET gt_play AND DBUS_FOUND)
    if(NOT EXISTS "${CMAKE_SOURCE_DIR}/tools/src/nfd/src/nfd_portal.cpp")
        message(FATAL_ERROR "tools/src/nfd is missing: run tools/setup.sh")
    endif()
    add_executable(turismo-pc host/app/main.cpp host/app/launcher.cpp host/app/settings.cpp host/app/process.cpp host/app/tools.cpp host/first_start.cpp host/iso_disc.cpp host/mod_manifest.cpp
        host/ui_row.cpp host/ui/home.cpp host/ui/paint.cpp host/ui/theme.cpp host/ui/screen.cpp
        "${GT_IMGUI_DIR}/backends/imgui_impl_sdl2.cpp" "${GT_IMGUI_DIR}/backends/imgui_impl_sdlrenderer2.cpp" "${CMAKE_SOURCE_DIR}/tools/src/nfd/src/nfd_portal.cpp")
    target_include_directories(turismo-pc PRIVATE host include)
    target_include_directories(turismo-pc SYSTEM PRIVATE "${CMAKE_SOURCE_DIR}/tools/src/nfd/src/include" "${CMAKE_SOURCE_DIR}/tools/src/stb")
    file(STRINGS config/app_version.txt GT_APP_VERSION LIMIT_COUNT 1)
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS config/app_version.txt)
    target_compile_definitions(turismo-pc PRIVATE GT_UI_FONT_DIR="${GT_UI_FONT_DIR}" GT_APP_VERSION="${GT_APP_VERSION}")
    target_link_libraries(turismo-pc PRIVATE gt_imgui PkgConfig::SDL2 PkgConfig::DBUS PkgConfig::LIBCRYPTO Threads::Threads)
    add_dependencies(turismo-pc gt_play)
    if(TARGET gt_mod_install AND CURL_FOUND)
        target_link_libraries(turismo-pc PRIVATE gt_mod_install)
        target_compile_definitions(turismo-pc PRIVATE GT_MOD_DOWNLOADER=1)
    endif()
endif()
# mod_hooks.cpp's API table reaches mod_services.cpp, which calls guest code through gt::call_guest
set(GT_MOD_CORE host/mod_hooks.cpp host/mod_services.cpp host/tilt_free.cpp host/mod_camera.cpp host/game_state.cpp host/mesh_blob.cpp host/direct_call.cpp host/guest_call.cpp host/kernel_isolation.cpp)
add_executable(mod_hooks_tests host/tests/mod_hooks_test.cpp ${GT_MOD_CORE})
target_include_directories(mod_hooks_tests PRIVATE host include)
target_link_libraries(mod_hooks_tests PRIVATE psprecomp_core)
add_test(NAME mod_hooks COMMAND mod_hooks_tests)
add_library(test_mod MODULE host/tests/mods/test_mod.c)
target_include_directories(test_mod PRIVATE include)
set_target_properties(test_mod PROPERTIES PREFIX "" C_VISIBILITY_PRESET default)
add_executable(mod_loader_tests host/tests/mod_loader_test.cpp host/mod_loader.cpp host/mod_manifest.cpp ${GT_MOD_CORE})
target_include_directories(mod_loader_tests PRIVATE host include)
target_link_libraries(mod_loader_tests PRIVATE psprecomp_core ${CMAKE_DL_LIBS})
target_compile_definitions(mod_loader_tests PRIVATE TEST_MOD_LIB="$<TARGET_FILE:test_mod>")
add_dependencies(mod_loader_tests test_mod)
add_test(NAME mod_loader COMMAND mod_loader_tests)
add_executable(mod_menu_tests host/tests/mod_menu_test.cpp host/mod_menu.cpp host/ui_row.cpp host/mod_manifest.cpp ${GT_MOD_CORE})
target_include_directories(mod_menu_tests PRIVATE host include)
target_link_libraries(mod_menu_tests PRIVATE psprecomp_core Threads::Threads)
add_test(NAME mod_menu COMMAND mod_menu_tests)
add_executable(tilt_free_tests host/tests/tilt_free_test.cpp ${GT_MOD_CORE})
target_include_directories(tilt_free_tests PRIVATE host include)
target_link_libraries(tilt_free_tests PRIVATE psprecomp_core)
add_test(NAME tilt_free COMMAND tilt_free_tests)
add_executable(mod_camera_tests host/tests/mod_camera_test.cpp ${GT_MOD_CORE})
target_include_directories(mod_camera_tests PRIVATE host include)
target_link_libraries(mod_camera_tests PRIVATE psprecomp_core)
add_test(NAME mod_camera COMMAND mod_camera_tests)
add_executable(mod_services_tests host/tests/mod_services_test.cpp ${GT_MOD_CORE})
target_include_directories(mod_services_tests PRIVATE host include)
target_link_libraries(mod_services_tests PRIVATE psprecomp_core)
add_test(NAME mod_services COMMAND mod_services_tests)
add_executable(pad_menu_tests host/tests/pad_menu_test.cpp host/pad_menu.cpp host/pad_sequence.cpp)
target_include_directories(pad_menu_tests PRIVATE host include)
add_test(NAME pad_menu COMMAND pad_menu_tests)
add_executable(cheat_device_tests host/tests/cheat_device_test.cpp host/cheat_device/bindings.cpp host/cheat_device/menu.cpp
               host/cheat_device/device.cpp host/pad_sequence.cpp host/ui_row.cpp)
target_include_directories(cheat_device_tests PRIVATE host include)
add_test(NAME cheat_device COMMAND cheat_device_tests)
add_executable(ui_row_tests host/tests/ui_row_test.cpp host/ui_row.cpp)
target_include_directories(ui_row_tests PRIVATE host include)
add_test(NAME ui_row COMMAND ui_row_tests)
add_executable(ps_demux_tests host/tests/ps_demux_test.cpp host/ps_demux.cpp)
target_include_directories(ps_demux_tests PRIVATE host include)
add_test(NAME ps_demux COMMAND ps_demux_tests)
add_executable(movie_decoder_tests host/tests/movie_decoder_test.cpp host/movie_decoder.cpp host/ps_demux.cpp)
target_include_directories(movie_decoder_tests PRIVATE host include)
target_link_libraries(movie_decoder_tests PRIVATE PkgConfig::FFMPEG)
add_test(NAME movie_decoder COMMAND movie_decoder_tests)

add_executable(internal_resolution_tests host/tests/internal_resolution_test.cpp)
target_include_directories(internal_resolution_tests PRIVATE "${GT_LCS_HOST_DIR}")
add_test(NAME internal_resolution COMMAND internal_resolution_tests)
add_executable(pgf_tests host/tests/pgf_test.cpp host/pgf.cpp)
target_include_directories(pgf_tests PRIVATE host include)
add_test(NAME pgf COMMAND pgf_tests)
# Answers of the host to the game's system calls, each unit on its own.
foreach(answers absent_answers saves_folder utility_dialog)
    add_executable(${answers}_tests host/tests/${answers}_test.cpp host/${answers}.cpp)
    target_include_directories(${answers}_tests PRIVATE host include)
    target_link_libraries(${answers}_tests PRIVATE psprecomp_core)
    add_test(NAME ${answers} COMMAND ${answers}_tests)
endforeach()
add_executable(iso_disc_tests host/tests/iso_disc_test.cpp host/iso_disc.cpp)
target_include_directories(iso_disc_tests PRIVATE host)
add_test(NAME iso_disc COMMAND iso_disc_tests)
add_executable(first_start_tests host/tests/first_start_test.cpp host/first_start.cpp host/iso_disc.cpp)
target_include_directories(first_start_tests PRIVATE host)
target_link_libraries(first_start_tests PRIVATE PkgConfig::LIBCRYPTO)
add_test(NAME first_start COMMAND first_start_tests)
foreach(answers own_module platform_console platform_dialogs platform_disc platform_files platform_films platform_fonts platform_screen platform_sound platform_threads platform_waits)
    add_executable(${answers}_tests host/tests/${answers}_test.cpp host/direct_call.cpp host/guest_call.cpp host/game_window.cpp $<TARGET_OBJECTS:gt_platform>)
    target_include_directories(${answers}_tests PRIVATE host include "${GT_LCS_HOST_DIR}")
    target_link_libraries(${answers}_tests PRIVATE ${GT_CORE} PkgConfig::FFMPEG PkgConfig::LIBCRYPTO)
    add_test(NAME ${answers} COMMAND ${answers}_tests)
endforeach()
add_executable(synth_case_tests host/tests/synth_case_test.cpp host/synth_case.cpp host/synth_report.cpp)
target_include_directories(synth_case_tests PRIVATE host include)
add_test(NAME synth_case COMMAND synth_case_tests)
add_executable(ui_screen_tests host/tests/ui_screen_test.cpp host/ui/screen.cpp)
target_include_directories(ui_screen_tests PRIVATE host include)
target_link_libraries(ui_screen_tests PRIVATE Threads::Threads)
add_test(NAME ui_screen COMMAND ui_screen_tests)
add_executable(pad_sequence_tests host/tests/pad_sequence_test.cpp host/pad_sequence.cpp)
target_include_directories(pad_sequence_tests PRIVATE host include)
add_test(NAME pad_sequence COMMAND pad_sequence_tests)
add_executable(guest_clock_tests host/tests/guest_clock_test.cpp)
target_include_directories(guest_clock_tests PRIVATE host include)
add_test(NAME guest_clock COMMAND guest_clock_tests)
add_executable(scripted_run_tests host/tests/scripted_run_test.cpp)
target_include_directories(scripted_run_tests PRIVATE host include)
add_test(NAME scripted_run COMMAND scripted_run_tests)
add_executable(pad_record_tests host/tests/pad_record_test.cpp host/pad_record.cpp)
target_include_directories(pad_record_tests PRIVATE host include)
add_test(NAME pad_record COMMAND pad_record_tests)
# Every route file parses and waits for the game (no route that sleeps on vblank counts alone).
file(GLOB GT_PAD_ROUTES ${CMAKE_SOURCE_DIR}/config/pad_routes/*.pad)
add_test(NAME pad_routes COMMAND pad_sequence_tests ${GT_PAD_ROUTES})
add_executable(guest_call_tests host/tests/guest_call_test.cpp host/guest_call.cpp host/kernel_isolation.cpp)
target_include_directories(guest_call_tests PRIVATE host include)
target_link_libraries(guest_call_tests PRIVATE psprecomp_core)
add_test(NAME guest_call COMMAND guest_call_tests)
# A jump out of the calls that a function is inside of (setjmp and longjmp in the original).
add_executable(jump_out_tests host/tests/jump_out_test.cpp host/guest_call.cpp host/direct_call.cpp host/kernel_isolation.cpp)
target_include_directories(jump_out_tests PRIVATE host include)
target_link_libraries(jump_out_tests PRIVATE psprecomp_core)
add_test(NAME jump_out COMMAND jump_out_tests)
add_executable(game_exception_tests host/tests/game_exception_test.cpp host/guest_call.cpp host/direct_call.cpp host/kernel_isolation.cpp)
target_include_directories(game_exception_tests PRIVATE host include)
target_link_libraries(game_exception_tests PRIVATE psprecomp_core)
add_test(NAME game_exception COMMAND game_exception_tests)
# The handlers of the C++ library's streams, with the whole game linked: they call each other. Not with plain memory: there the functions' variables need the
# stacks of the game's threads.
if(GT_RECOMPILED AND NOT GT_PLAIN_MEMORY)
    add_executable(stream_failures_tests host/tests/stream_failures_test.cpp $<TARGET_OBJECTS:gt_host_objs> $<TARGET_OBJECTS:gt_platform> $<TARGET_OBJECTS:gt_game_objs> host/headless_backends.cpp)
    target_include_directories(stream_failures_tests PRIVATE host include "${GT_LCS_HOST_DIR}")
    target_link_libraries(stream_failures_tests PRIVATE gt_generated psprecomp_core PkgConfig::FFMPEG PkgConfig::LIBCRYPTO Threads::Threads)
    add_test(NAME stream_failures COMMAND stream_failures_tests)
endif()
add_executable(inflate_streams_tests host/tests/inflate_streams_test.cpp src/game/unsorted/inflate_streams.cpp host/game_window.cpp host/guest_call.cpp host/direct_call.cpp host/kernel_isolation.cpp)
target_include_directories(inflate_streams_tests PRIVATE host include)
target_link_libraries(inflate_streams_tests PRIVATE psprecomp_core)
add_test(NAME inflate_streams COMMAND inflate_streams_tests)
# The PSP's addresses in this process, at 0 and with a base.
foreach(place at_zero based)
    add_executable(game_window_${place}_tests host/tests/game_window_test.cpp host/game_window.cpp)
    target_include_directories(game_window_${place}_tests PRIVATE host include)
    target_link_libraries(game_window_${place}_tests PRIVATE psprecomp_core)
    add_test(NAME game_window_${place} COMMAND game_window_${place}_tests)
    add_executable(memory_access_${place}_tests host/tests/memory_access_test.cpp host/game_window.cpp)
    target_include_directories(memory_access_${place}_tests PRIVATE host include)
    target_link_libraries(memory_access_${place}_tests PRIVATE psprecomp_core)
    add_test(NAME memory_access_${place} COMMAND memory_access_${place}_tests)
endforeach()
target_compile_options(game_window_at_zero_tests PRIVATE -UGT_POINTER_BASE)
target_compile_options(game_window_based_tests PRIVATE -DGT_POINTER_BASE)
target_compile_options(memory_access_at_zero_tests PRIVATE -UGT_POINTER_BASE)
target_compile_options(memory_access_based_tests PRIVATE -DGT_POINTER_BASE)
# The same test with the recompiler's runtime and with ours.
foreach(core psprecomp_core gt_own_core)
    add_executable(runtime_${core}_tests host/tests/runtime_test.cpp host/game_window.cpp)
    target_include_directories(runtime_${core}_tests PRIVATE host include)
    target_link_libraries(runtime_${core}_tests PRIVATE ${core})
    add_test(NAME runtime_${core} COMMAND runtime_${core}_tests)
endforeach()
add_executable(guest_view_tests host/tests/guest_view_test.cpp)
target_include_directories(guest_view_tests PRIVATE include)
target_link_libraries(guest_view_tests PRIVATE psprecomp_core)
add_test(NAME guest_view COMMAND guest_view_tests)
# The game's graphics library by name: each function that writes commands, called by its name, against what config/render.tsv says that it writes.
file(GLOB GT_RENDER_SOURCES CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/src/render/psp_lists/*.cpp")
foreach(form checked plain)
    add_executable(render_names_${form}_tests host/tests/render_names_test.cpp ${GT_RENDER_SOURCES} host/game_window.cpp host/direct_call.cpp
        host/guest_call.cpp host/platform/turns.cpp host/kernel_isolation.cpp)
    target_include_directories(render_names_${form}_tests PRIVATE host include "${GT_LCS_HOST_DIR}")
    target_link_libraries(render_names_${form}_tests PRIVATE psprecomp_core)
    target_compile_definitions(render_names_${form}_tests PRIVATE GT_RENDER_TABLE="${CMAKE_SOURCE_DIR}/config/render.tsv"
        GT_COMMANDS_HEADER="${CMAKE_SOURCE_DIR}/include/gt/render/commands.hpp")
    add_test(NAME render_names_${form} COMMAND render_names_${form}_tests)
    # The same calls with lists and without them: the renderer has to get the same draws.
    add_executable(direct_draw_${form}_tests host/tests/direct_draw_test.cpp ${GT_RENDER_SOURCES} host/draw/direct.cpp host/draw/draw_state.cpp host/gt_ge_exec.cpp
        host/ge_state_revision.cpp host/game_window.cpp host/direct_call.cpp host/guest_call.cpp host/platform/turns.cpp host/kernel_isolation.cpp)
    target_include_directories(direct_draw_${form}_tests PRIVATE host include "${GT_LCS_HOST_DIR}")
    target_link_libraries(direct_draw_${form}_tests PRIVATE psprecomp_core)
    add_test(NAME direct_draw_${form} COMMAND direct_draw_${form}_tests)
endforeach()
target_compile_options(render_names_checked_tests PRIVATE -UGT_PLAIN_MEMORY)
target_compile_options(direct_draw_checked_tests PRIVATE -UGT_PLAIN_MEMORY)
target_compile_options(render_names_plain_tests PRIVATE ${GT_PLAIN_FLAGS} -UGT_POINTER_BASE)
target_compile_options(direct_draw_plain_tests PRIVATE ${GT_PLAIN_FLAGS} -UGT_POINTER_BASE)
# Pointers and structs over the game's memory, in their three forms, and the mistakes the compiler refuses.
foreach(form checked plain based)
    add_executable(typed_memory_${form}_tests host/tests/typed_memory_test.cpp host/game_window.cpp)
    target_include_directories(typed_memory_${form}_tests PRIVATE host include)
    target_link_libraries(typed_memory_${form}_tests PRIVATE psprecomp_core)
    add_test(NAME typed_memory_${form} COMMAND typed_memory_${form}_tests)
endforeach()
target_compile_options(typed_memory_checked_tests PRIVATE -UGT_PLAIN_MEMORY)
target_compile_options(typed_memory_plain_tests PRIVATE ${GT_PLAIN_FLAGS} -UGT_POINTER_BASE)
target_compile_options(typed_memory_based_tests PRIVATE ${GT_PLAIN_FLAGS} -DGT_POINTER_BASE)
foreach(form checked plain)
    add_executable(frame_pattern_${form}_tests host/tests/frame_pattern_test.cpp host/game_window.cpp host/direct_call.cpp host/guest_call.cpp host/kernel_isolation.cpp)
    target_include_directories(frame_pattern_${form}_tests PRIVATE host include)
    target_link_libraries(frame_pattern_${form}_tests PRIVATE psprecomp_core)
    target_compile_options(frame_pattern_${form}_tests PRIVATE ${GT_FRAME_PATTERN_FLAGS})
    foreach(byte 0xA5 0x5A)
        add_test(NAME frame_pattern_${form}_${byte} COMMAND frame_pattern_${form}_tests ${byte})
        set_tests_properties(frame_pattern_${form}_${byte} PROPERTIES ENVIRONMENT "GT_FRAME_PATTERN=${byte}")
    endforeach()
endforeach()
target_compile_options(frame_pattern_checked_tests PRIVATE -UGT_PLAIN_MEMORY)
target_compile_options(frame_pattern_plain_tests PRIVATE ${GT_PLAIN_FLAGS} -UGT_POINTER_BASE)
set(GT_NUMBER_MISTAKES)
if(GT_NUMBER_FLAGS)
    set(GT_NUMBER_MISTAKES "6\\;implicit conversion from" "7\\;implicit conversion turns" "11\\;implicit conversion turns")
endif()
foreach(mistake "0;^$" "1;the field late is outside its struct or not aligned" "2;the field crooked is outside its struct or not aligned"
        "3;the field wheel is outside its struct or not aligned" "4;Ptr<Engine>" "5;deleted" "8;deleted" "9;deleted" "10;deleted" "12;deleted" "13;deleted" "14;deleted"
        ${GT_NUMBER_MISTAKES})
    list(GET mistake 0 number)
    list(GET mistake 1 message)
    add_test(NAME typed_memory_wrong_${number} COMMAND ${CMAKE_CXX_COMPILER} -std=c++20 -fsyntax-only -UGT_PLAIN_MEMORY ${GT_NUMBER_FLAGS} -DWRONG=${number}
        -I${CMAKE_SOURCE_DIR}/include -I${GT_FRAMEWORK_DIR}/include ${CMAKE_SOURCE_DIR}/host/tests/typed_memory_wrong.cpp)
    if(number)
        set_tests_properties(typed_memory_wrong_${number} PROPERTIES PASS_REGULAR_EXPRESSION "${message}")
    endif()
endforeach()
add_executable(own_functions_tests host/tests/own_functions_test.cpp host/own_functions.cpp)
target_include_directories(own_functions_tests PRIVATE host include)
target_link_libraries(own_functions_tests PRIVATE psprecomp_core)
add_test(NAME own_functions COMMAND own_functions_tests)
if(NOT GT_RECOMPILED)  # there is nothing to run or to compare with
    foreach(mode off diff)
        add_test(NAME without_recompiled_refuses_${mode} COMMAND gt_native --decomp ${mode})
        set_tests_properties(without_recompiled_refuses_${mode} PROPERTIES PASS_REGULAR_EXPRESSION "this build has no recompiled code")
    endforeach()
endif()
add_executable(direct_call_tests host/tests/direct_call_test.cpp host/game_window.cpp host/direct_call.cpp host/guest_call.cpp host/platform/turns.cpp host/kernel_isolation.cpp)
target_include_directories(direct_call_tests PRIVATE host include)
target_link_libraries(direct_call_tests PRIVATE psprecomp_core)
add_test(NAME direct_call COMMAND direct_call_tests)
add_executable(platform_names_tests host/tests/platform_names_test.cpp host/game_window.cpp host/direct_call.cpp host/guest_call.cpp host/platform/turns.cpp host/kernel_isolation.cpp)
target_include_directories(platform_names_tests PRIVATE host include)
target_link_libraries(platform_names_tests PRIVATE psprecomp_core)
add_test(NAME platform_names COMMAND platform_names_tests)
add_executable(arithmetic_tests host/tests/arithmetic_test.cpp)
target_include_directories(arithmetic_tests PRIVATE include)
add_test(NAME arithmetic COMMAND arithmetic_tests)

add_executable(turns_tests host/tests/turns_test.cpp host/platform/turns.cpp)
target_include_directories(turns_tests PRIVATE host include)
target_link_libraries(turns_tests PRIVATE psprecomp_core)
add_test(NAME turns COMMAND turns_tests)
add_test(NAME turns_placed COMMAND turns_tests placed)

# Branch coverage of chosen decompiled sources (tools.decomp_gate coverage): the listed files (relative to the
# repository root) are compiled with LLVM source-based coverage and the executables link its runtime. Empty
# by default; the tool sets it for one run and resets it.
set(GT_COVERAGE_FILES "" CACHE STRING "Sources built with -fprofile-instr-generate -fcoverage-mapping")
if(GT_COVERAGE_FILES)
    foreach(coverage_file ${GT_COVERAGE_FILES})
        set_source_files_properties("${CMAKE_SOURCE_DIR}/${coverage_file}" PROPERTIES
            COMPILE_OPTIONS "-fprofile-instr-generate;-fcoverage-mapping")
    endforeach()
    target_link_options(gt_native PRIVATE -fprofile-instr-generate)
    if(TARGET gt_play)
        target_link_options(gt_play PRIVATE -fprofile-instr-generate)
    endif()
endif()

# lcs-recomp's host overlay test (the framework's own CMake isn't used here): the F10 settings overlay and the extra page F9 opens.
if(SDL2_FOUND)
add_executable(lcs_host_menu_tests tools/src/lcs-recomp/tests/lcs_host_menu_test.cpp
    "${GT_LCS_HOST_DIR}/lcs_display_menu.cpp" "${GT_LCS_HOST_DIR}/lcs_host_style.cpp" "${GT_LCS_HOST_DIR}/lcs_render_config.cpp" "${GT_LCS_HOST_DIR}/lcs_controls.cpp")
target_include_directories(lcs_host_menu_tests PRIVATE "${GT_LCS_HOST_DIR}")
target_link_libraries(lcs_host_menu_tests PRIVATE psprecomp_core PkgConfig::SDL2)
foreach(mode menu present f10 f9 extra fps delegated panel styled styled_nofont async_picture)
    add_test(NAME lcs_host_menu_${mode} COMMAND lcs_host_menu_tests ${mode})
endforeach()
# The home screen without its window (host/app/launcher.hpp).
add_executable(app_launcher_tests host/tests/app_launcher_test.cpp host/app/launcher.cpp host/app/settings.cpp host/ui_row.cpp)
target_include_directories(app_launcher_tests PRIVATE host)
target_link_libraries(app_launcher_tests PRIVATE Threads::Threads)
add_test(NAME app_launcher COMMAND app_launcher_tests)
# The settings that the home screen changes (host/app/settings.hpp), read back by the game's own reader.
add_executable(app_settings_tests host/tests/app_settings_test.cpp host/app/settings.cpp "${GT_LCS_HOST_DIR}/lcs_render_config.cpp" "${GT_LCS_HOST_DIR}/lcs_controls.cpp")
target_include_directories(app_settings_tests PRIVATE host "${GT_LCS_HOST_DIR}")
target_link_libraries(app_settings_tests PRIVATE psprecomp_core PkgConfig::SDL2)
add_test(NAME app_settings COMMAND app_settings_tests)
# The mod draw layer (lcs patch 0071, API v8): rasterizer pixel checks, the picture store, the CPU composite of the frame dumps.
add_executable(mod_draw_raster_tests host/tests/mod_draw_raster_test.cpp host/draw_composite.cpp
    "${GT_LCS_HOST_DIR}/lcs_display_menu.cpp" "${GT_LCS_HOST_DIR}/lcs_host_style.cpp" "${GT_LCS_HOST_DIR}/lcs_render_config.cpp" "${GT_LCS_HOST_DIR}/lcs_controls.cpp")
target_include_directories(mod_draw_raster_tests PRIVATE host include "${GT_LCS_HOST_DIR}")
target_link_libraries(mod_draw_raster_tests PRIVATE psprecomp_core PkgConfig::SDL2)
add_test(NAME mod_draw_raster COMMAND mod_draw_raster_tests)
# The host UI as PNGs (cheat device Race / Controls capture / F9 MODS / F10): built from the real Device and mod menu code, only
# our own UI text; `ui_panel_dump <dir>` writes them, the ctest checks they are written and show the colours.
add_executable(ui_panel_dump host/tests/ui_panel_dump.cpp host/ui_row.cpp host/ui_view.cpp host/cheat_device/bindings.cpp
    host/cheat_device/menu.cpp host/cheat_device/device.cpp host/pad_sequence.cpp
    "${GT_LCS_HOST_DIR}/lcs_display_menu.cpp" "${GT_LCS_HOST_DIR}/lcs_host_style.cpp" "${GT_LCS_HOST_DIR}/lcs_render_config.cpp"
    "${GT_LCS_HOST_DIR}/lcs_controls.cpp")
target_include_directories(ui_panel_dump PRIVATE host "${GT_LCS_HOST_DIR}")
target_link_libraries(ui_panel_dump PRIVATE psprecomp_core PkgConfig::SDL2)
add_test(NAME ui_panel_dump COMMAND ui_panel_dump ${CMAKE_BINARY_DIR}/ui_png)
endif()
