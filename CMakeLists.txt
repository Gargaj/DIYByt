cmake_minimum_required(VERSION 3.12)
include(pico_sdk_import.cmake)

set(PROJECT_NAME DIYByt)

enable_language(C CXX ASM)

project(${PROJECT_NAME})
pico_sdk_init()

add_executable(${PROJECT_NAME} 
  "src/main.c" 

  "src/gfx.c" 
  "src/gfx.h"
  "src/gfx-util.c" 
  "src/gfx-util.h"
  "src/CP852.c"

  "src/wlan.c" 
  "src/wlan.h"

  "src/panel-clock.c" 
  "src/panel-clock.h"
)

target_include_directories(${PROJECT_NAME} PRIVATE
  ${CMAKE_CURRENT_LIST_DIR}
)

target_link_libraries(${PROJECT_NAME}
  pico_stdlib
  pico_lwip_sntp
  pico_cyw43_arch_lwip_threadsafe_background
)

target_compile_definitions(${PROJECT_NAME} PUBLIC WIFI_SSID=${WIFI_SSID})
target_compile_definitions(${PROJECT_NAME} PUBLIC WIFI_PWD=${WIFI_PWD})

pico_add_extra_outputs(${PROJECT_NAME})

add_custom_command(
  TARGET ${PROJECT_NAME}
  POST_BUILD
  COMMAND copy ${PROJECT_NAME}.uf2 I:\\
  VERBATIM)