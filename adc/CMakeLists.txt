add_library(adc STATIC
    adc.cpp
)

target_link_libraries(adc PRIVATE zephyr_interface)

add_dependencies(adc zephyr_generated_headers)

target_include_directories(adc
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)
