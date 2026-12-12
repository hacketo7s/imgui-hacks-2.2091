cmake_minimum_required(VERSION 3.10.0)
project(imgui_hacks VERSION 0.1.0 LANGUAGES C CXX)

add_library(imgui_hacks SHARED 
    src/imgui_hook.cpp 
    src/playerobject_hooks.cpp 
    src/playlayer_hooks.cpp
    src/gamemanager_hooks.cpp
    src/CCAction.cpp
    src/CCArray.cpp 
    src/CCCallFunc.cpp 
    src/CCDelayTime.cpp 
    src/CCNode.cpp 
    src/CCObject.cpp 
    src/CCSequence.cpp 
    imgui/imgui.cpp
    imgui/imgui_draw.cpp
    imgui/imgui_tables.cpp
    imgui/imgui_widgets.cpp
    imgui/imgui_impl_win32.cpp
    imgui/imgui_impl_opengl3.cpp
    proxy.def
)

set_target_properties(imgui_hacks PROPERTIES OUTPUT_NAME libcocos2d PREFIX "")

add_subdirectory(minhook)

target_link_libraries(imgui_hacks PUBLIC minhook dwmapi)

target_include_directories(imgui_hacks PUBLIC imgui ${CMAKE_CURRENT_SOURCE_DIR}/include)
