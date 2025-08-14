cmake_minimum_required(VERSION 3.17)
project(sdl_test)

set(CMAKE_CXX_STANDARD 14)

set(SDL2_INCLUDE_DIR D:/libs/SDL2/include)
set(SDL2_LIB_DIR D:/libs/SDL2/lib/x64)
set(SDL2ttf_LIB_DIR D:/libs/SDL2_ttf/lib/x64)
set(SDL2image_LIB_DIR D:/libs/SDL2_image/lib/x64)
set(SDL2mixer_LIB_DIR D:/libs/SDL2_mixer/lib/x64)

include_directories(${SDL2_INCLUDE_DIR})
include_directories(D:/libs/SDL2_ttf/include)
include_directories(D:/libs/SDL2_image/include)
include_directories(D:/libs/SDL2_mixer/include)

link_directories(${SDL2_LIB_DIR})
link_directories(${SDL2ttf_LIB_DIR})
link_directories(${SDL2image_LIB_DIR})
link_directories(${SDL2mixer_LIB_DIR})

add_executable(sdl_test main.cpp
        Slide.h
        UI.h
        mynumeric.h
        Shapes.h
        tinyfiledialogs.cpp)

target_link_libraries(${PROJECT_NAME} SDL2main SDL2
        SDL2_image
        SDL2_ttf
        SDL2_mixer)