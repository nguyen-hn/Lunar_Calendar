add_executable(lunar_app ${CMAKE_CURRENT_SOURCE_DIR}/binding.cpp)

target_link_libraries(lunar_app PRIVATE lunar)

target_link_options(lunar_app PRIVATE
    --lembind
    -sMODULARIZE=1
    -sEXPORT_NAME=createLunarModule
    -sALLOW_MEMORY_GROWTH=1
    -sENVIRONMENT=web
    -O2
)

set(WEB_HTML_SRC "${CMAKE_CURRENT_SOURCE_DIR}/web/index.html")
set(WEB_HTML_DST "${CMAKE_CURRENT_BINARY_DIR}/index.html")

add_custom_command(
    OUTPUT ${WEB_HTML_DST}
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${WEB_HTML_SRC}"
        "${WEB_HTML_DST}"
    DEPENDS "${WEB_HTML_SRC}"
    COMMENT "Copying index.html to output directory"
)
add_custom_target(web_assets ALL DEPENDS ${WEB_HTML_DST})
add_dependencies(lunar_app web_assets)
