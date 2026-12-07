add_executable(lunar_app ${CMAKE_CURRENT_SOURCE_DIR}/binding.cpp)

target_link_libraries(lunar_app PRIVATE lunar)

target_link_options(lunar_app PRIVATE
    --bind
    -sMODULARIZE=1
    -sEXPORT_NAME=createLunarModule
    -sALLOW_MEMORY_GROWTH=1
    -sENVIRONMENT=web
    -O2
)

set(WEB_HTML_SRC "${CMAKE_CURRENT_SOURCE_DIR}/web/index.html")

add_custom_command(OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/index.html
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${WEB_HTML_SRC}"
        "${CMAKE_CURRENT_BINARY_DIR}/index.html"
    DEPENDS "${WEB_HTML_SRC}"
    COMMENT "Copying index.html to output directory"
)
add_custom_target(web_assets ALL DEPENDS ${CMAKE_CURRENT_BINARY_DIR})
