add_library(EEPROM STATIC
    EEPROM.cpp
)

target_link_libraries(EEPROM PRIVATE zephyr_interface)
add_dependencies(EEPROM zephyr_generated_headers)

target_include_directories(EEPROM
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)
