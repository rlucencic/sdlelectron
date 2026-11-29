# sdlelectron: the Acorn Electron with SDL 3.
#
#   cmake -S . -B build -G Ninja && cmake --build build
#   build/sdlelectron --help
#
# The Electron itself is esp32electron's (../esp32electron/components/electron,
# platform independent), the runtime sdlemu's (../sdlemu), the 6502
# esp32emu's (../esp32emu): all four cloned side by side.
cmake_minimum_required(VERSION 3.20)
project(sdlelectron C)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE RelWithDebInfo CACHE STRING "" FORCE)
endif()

set(ESP32ELECTRON_DIR "${CMAKE_CURRENT_LIST_DIR}/../esp32electron" CACHE PATH "esp32electron checkout: the Electron")
if(NOT EXISTS "${ESP32ELECTRON_DIR}/components/electron/include/electron.h")
    message(FATAL_ERROR "No esp32electron at ${ESP32ELECTRON_DIR}: clone github.com/rlucencic/esp32electron beside sdlelectron")
endif()

add_subdirectory("${CMAKE_CURRENT_LIST_DIR}/../sdlemu" sdlemu)
find_package(ZLIB REQUIRED)         # gzip-compressed UEF tapes (the boards use miniz)

file(GLOB ELK_SOURCES CONFIGURE_DEPENDS "${ESP32ELECTRON_DIR}/components/electron/*.c")
add_executable(sdlelectron
    src/main.c
    src/keymap.c
    src/settings.c
    src/rom_store.c
    ${ELK_SOURCES})
target_include_directories(sdlelectron PRIVATE
    src
    "${ESP32ELECTRON_DIR}/components/electron/include"
    "${ESP32ELECTRON_DIR}/components/electron")
# The 6502's slow pages (the Electron's RAM at 1 MHz), as esp32electron's
# sdkconfig.defaults has them (CONFIG_M6502_SLOW_PAGES); not the host
# build's test hooks (M6502_HOST_HOOK, ELK_HOST_HOOK)
target_compile_definitions(sdlelectron PRIVATE M6502_SLOW_PAGES)
sdlemu_add_cores(sdlelectron m6502)
target_link_libraries(sdlelectron PRIVATE sdlemu ZLIB::ZLIB)
target_compile_options(sdlelectron PRIVATE -Wall -Wextra -Wno-unused-parameter -Wno-unused-result)

install(TARGETS sdlelectron)
