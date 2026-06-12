cmake_minimum_required(VERSION 3.20)
project(pokemon_demo)

set(CMAKE_CXX_STANDARD 17)

find_package(SDL3 REQUIRED PATHS ${CMAKE_SOURCE_DIR}/thirdparty/SDL)
find_package(SDL3_image REQUIRED PATHS ${CMAKE_SOURCE_DIR}/thirdparty/SDL)
find_package(SDL3_mixer REQUIRED PATHS ${CMAKE_SOURCE_DIR}/thirdparty/SDL)
find_package(SDL3_ttf REQUIRED PATHS ${CMAKE_SOURCE_DIR}/thirdparty/SDL)
find_package(jsoncpp REQUIRED PATHS ${CMAKE_SOURCE_DIR}/thirdparty/jsoncpp)
find_package(spdlog REQUIRED PATHS ${CMAKE_SOURCE_DIR}/thirdparty/spdlog)

file(GLOB_RECURSE SOURCES src/*.cpp src/*.h main.cpp)
add_executable(pokemon_demo ${SOURCES})

target_include_directories(pokemon_demo PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/glm
    ${CMAKE_CURRENT_SOURCE_DIR}/thirdparty
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(pokemon_demo PRIVATE
    SDL3::SDL3
    SDL3_image::SDL3_image
    SDL3_mixer::SDL3_mixer
    SDL3_ttf::SDL3_ttf
    jsoncpp_lib
    spdlog::spdlog
)