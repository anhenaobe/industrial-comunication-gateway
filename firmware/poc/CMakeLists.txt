cmake_minimum_required(VERSION 3.20.0)
if(NOT TARGET app)
    find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
    project(gateway_poc VERSION 0.1.0 LANGUAGES C)
endif()

target_sources(app PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/src/main.c
    ${CMAKE_CURRENT_LIST_DIR}/src/diagnostics.c
    ${CMAKE_CURRENT_LIST_DIR}/src/network.c
    ${CMAKE_CURRENT_LIST_DIR}/src/frame.c
    ${CMAKE_CURRENT_LIST_DIR}/src/rs485.c
)
target_compile_options(app PRIVATE -Wall -Wextra -Werror)
