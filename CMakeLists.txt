cmake_minimum_required(VERSION 3.16)
project(nativekey CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(IMGUI_DIR ${CMAKE_CURRENT_SOURCE_DIR}/include/imgui)

set(IMGUI_SOURCES
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/backends/imgui_impl_glfw.cpp
    ${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp
)

add_executable(nativekey src/main.cpp src/input_sender.cpp ${IMGUI_SOURCES})

target_include_directories(nativekey PRIVATE
    ${IMGUI_DIR}
    ${IMGUI_DIR}/backends
)

if(WIN32)
    set(GLFW_DIR ${CMAKE_CURRENT_SOURCE_DIR}/include/glfw)
    target_include_directories(nativekey PRIVATE ${GLFW_DIR}/include)
    target_link_libraries(nativekey PRIVATE
        ${GLFW_DIR}/lib-mingw-w64/libglfw3.a
        opengl32
        gdi32
    )
    set_target_properties(nativekey PROPERTIES
        LINK_FLAGS "-mwindows -static -static-libgcc -static-libstdc++"
    )
    target_link_libraries(nativekey PRIVATE ws2_32)
else()
    find_package(OpenGL REQUIRED)
    find_package(glfw3 REQUIRED)
    target_link_libraries(nativekey PRIVATE glfw OpenGL::GL)
endif()
