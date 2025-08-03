add_library(ImGui
    imgui/imgui.cpp
    imgui/imgui_draw.cpp
    imgui/imgui_demo.cpp
    imgui/imgui_widgets.cpp
    imgui/imgui_tables.cpp

    backends/imgui_impl_opengl3.cpp
    backends/imgui_impl_glfw.cpp
)


target_include_directories(ImGui PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/imgui
    ${CMAKE_CURRENT_SOURCE_DIR}/backends  
)
