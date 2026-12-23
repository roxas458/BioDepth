cmake_minimum_required(VERSION 3.16)
project(BioDepth VERSION 0.2.0 LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
include(FetchContent)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
FetchContent_Declare(raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 5.5
    GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(raylib)
add_executable(BioDepth src/main.cpp src/World.cpp src/Entities.cpp)
target_link_libraries(BioDepth PRIVATE raylib)

FetchContent_Declare(enet GIT_REPOSITORY https://github.com/lsalzman/enet.git GIT_TAG v1.3.18 GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(enet)
target_include_directories(BioDepth PRIVATE ${enet_SOURCE_DIR}/include)
target_link_libraries(BioDepth PRIVATE enet)
if(WIN32)
 target_link_libraries(BioDepth PRIVATE ws2_32 winmm)
endif()
