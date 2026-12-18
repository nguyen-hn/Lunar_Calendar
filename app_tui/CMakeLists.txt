include (FetchContent)

FetchContent_Declare(
    ftxui
    GIT_REPOSITORY https://github.com/ArthurSonzogni/FTXUI.git
    GIT_TAG v7.0.3
)
FetchContent_MakeAvailable(ftxui)
add_executable(lunar-tui main.cpp)
target_include_directories(lunar-tui PRIVATE "${PROJECT_SOURCE_DIR}/include")
target_link_libraries(lunar-tui PRIVATE lunar ftxui::screen ftxui::dom ftxui::component)
target_compile_options(lunar-tui PRIVATE -Wall -Wextra -Werror=return-type)
