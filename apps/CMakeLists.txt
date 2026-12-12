include (FetchContent)

FetchContent_Declare(
    argparse
    GIT_REPOSITORY https://github.com/p-ranav/argparse.git
    GIT_TAG v3.2
)

FetchContent_MakeAvailable(argparse)

add_executable(lunar-cli main.cpp)
target_include_directories(lunar-cli PRIVATE "${PROJECT_SOURCE_DIR}/include")
target_link_libraries(lunar-cli PRIVATE lunar argparse)

if (LUNAR_BUILD_TUI)
    FetchContent_Declare(
        ftxui
        GIT_REPOSITORY https://github.com/ArthurSonzogni/FTXUI.git
        GIT_TAG v7.0.3
    )
    FetchContent_MakeAvailable(ftxui)
    add_executable(lunar-tui tui.cpp)
    target_include_directories(lunar-tui PRIVATE "${PROJECT_SOURCE_DIR}/include")
    target_link_libraries(lunar-tui PRIVATE lunar ftxui::screen ftxui::dom ftxui::component)
    target_compile_options(lunar-tui PRIVATE -g -O0)
endif()
