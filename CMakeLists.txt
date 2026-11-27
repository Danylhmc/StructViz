cmake_minimum_required(VERSION 3.20)

project(StructViz LANGUAGES C CXX)

add_executable(StructViz
  src/main.cpp
  src/shader.cpp
  src/sphere.cpp
  src/cylinder.cpp
  src/tree.cpp
  src/list.cpp
  src/array.cpp
  src/textRenderer.cpp
  src/cube.cpp
  src/benchMark.cpp

  src/treeLib.c
  src/listLib.c

  external/imgui/imgui.cpp
  external/imgui/imgui_draw.cpp
  external/imgui/imgui_tables.cpp
  external/imgui/imgui_widgets.cpp

  external/imgui/backends/imgui_impl_glfw.cpp
  external/imgui/backends/imgui_impl_opengl3.cpp

  external/implot/implot.cpp
  external/implot/implot_items.cpp

  external/glad/src/glad.c
)

target_include_directories(StructViz
  PRIVATE
    include
    external/imgui
    external/implot
    external/glad/include
)

target_compile_features(StructViz
  PRIVATE
    cxx_std_20
)

target_compile_definitions(StructViz
  PRIVATE
    TREE_VISUALIZER_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}"
)

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)
find_package(glm REQUIRED)
find_package(Freetype REQUIRED)

target_link_libraries(StructViz
  PRIVATE
    OpenGL::GL
    glfw
    glm::glm
    Freetype::Freetype
)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
