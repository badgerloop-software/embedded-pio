add_library(dac STATIC
    dac.cpp
)

target_link_libraries(dac PRIVATE zephyr_interface)

add_dependencies(dac zephyr_generated_headers)

target_include_directories(dac
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)
