cmake_minimum_required(VERSION 3.20)
 
project(Chess LANGUAGES CXX)
 
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
 

add_compile_options(-Wall -Wextra)

include(FetchContent)

FetchContent_Declare(
    json
    URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz
)

FetchContent_MakeAvailable(json)

set(FLTK_ROOT "C:/FLTK/bin" CACHE PATH "Путь к установленному FLTK")
find_package(FLTK REQUIRED)
 

set(CHESS_ASSETS_DIR "${CMAKE_SOURCE_DIR}/assets" CACHE PATH "Папка с картинками фигур")
 
add_subdirectory(logic)
add_subdirectory(doc-driver)
add_subdirectory(gui)