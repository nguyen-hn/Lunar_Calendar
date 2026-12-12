file(GLOB SRC_CPP_FILES CONFIGURE_DEPENDS "*.cpp")

add_library(lunar STATIC ${SRC_CPP_FILES})
target_include_directories(lunar PUBLIC ${PROJECT_SOURCE_DIR}/include)
target_compile_options(lunar PRIVATE -Wall -Wextra -Werror=return-type)
