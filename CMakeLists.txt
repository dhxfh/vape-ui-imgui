cmake_minimum_required(VERSION 3.16)
project(vapeui LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Dear ImGui 根目录：需包含 imgui.h 与 imgui.cpp
set(IMGUI_DIR "${CMAKE_CURRENT_SOURCE_DIR}/third_party/imgui"
    CACHE PATH "Path to dear imgui")

if(NOT TARGET imgui)
    if(NOT EXISTS "${IMGUI_DIR}/imgui.cpp")
        message(FATAL_ERROR "找不到 imgui.cpp，请设置 -DIMGUI_DIR=<imgui 目录>")
    endif()
    add_library(imgui STATIC
        ${IMGUI_DIR}/imgui.cpp
        ${IMGUI_DIR}/imgui_draw.cpp
        ${IMGUI_DIR}/imgui_tables.cpp
        ${IMGUI_DIR}/imgui_widgets.cpp)
    target_include_directories(imgui PUBLIC ${IMGUI_DIR})
endif()

add_library(vapeui STATIC
    src/vape_ui.cpp
    src/vape_settings.cpp)

target_include_directories(vapeui PUBLIC include)
target_link_libraries(vapeui PUBLIC imgui)
