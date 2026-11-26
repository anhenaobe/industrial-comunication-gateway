# PlatformIO's Zephyr entry point; reuse the native application and configuration.
cmake_minimum_required(VERSION 3.20.0)
set(CONF_FILE "${CMAKE_CURRENT_LIST_DIR}/../prj.conf")
set(KCONFIG_ROOT "${CMAKE_CURRENT_LIST_DIR}/../Kconfig")
set(USER_CACHE_DIR "${CMAKE_BINARY_DIR}/.cache")
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(gateway_poc VERSION 0.2.0 LANGUAGES C)
include("${CMAKE_CURRENT_LIST_DIR}/../CMakeLists.txt")

# Zephyr 4.3 lists offsets_h as a direct dependency in the CMake code model.
# PlatformIO's 3.40300.0 adapter only translates the older
# zephyr_generated_headers* dependency into SCons object dependencies.
# Restore that marker locally so parallel builds wait for offsets.h.
add_custom_target(zephyr_generated_headers_platformio)
add_dependencies(zephyr_generated_headers_platformio offsets_h)
get_property(pio_zephyr_libraries GLOBAL PROPERTY ZEPHYR_LIBS)
list(APPEND pio_zephyr_libraries app kernel isr_tables)
foreach(pio_library IN LISTS pio_zephyr_libraries)
    if(TARGET ${pio_library} AND NOT pio_library STREQUAL "offsets")
        get_target_property(pio_library_type ${pio_library} TYPE)
        if(pio_library_type STREQUAL "STATIC_LIBRARY" OR
           pio_library_type STREQUAL "OBJECT_LIBRARY")
            add_dependencies(${pio_library} zephyr_generated_headers_platformio)
        endif()
    endif()
endforeach()
