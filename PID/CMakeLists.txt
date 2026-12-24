add_library(pid STATIC
    pid.cpp
)

target_link_libraries(pid PRIVATE zephyr_interface)

add_dependencies(pid zephyr_generated_headers)

target_include_directories(pid
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)
