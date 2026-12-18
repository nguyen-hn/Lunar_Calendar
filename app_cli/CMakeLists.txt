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
target_compile_options(lunar-cli PRIVATE -Wall -Wextra -Werror=return-type)

