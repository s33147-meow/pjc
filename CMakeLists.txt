cmake_minimum_required(VERSION 3.10.0)

project(pjcproj VERSION 0.1.0 LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD_REQUIRED 20)
set(CMAKE_CXX_STANDARD 20)

# add_compile_options(-fconcepts-diagnostics-depth=2)


include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.0.x
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM
)
FetchContent_MakeAvailable(SFML)


file(GLOB_RECURSE GAME_SOURCES src/*.cpp)

add_executable(pjcproj ${GAME_SOURCES})

target_compile_features(pjcproj PRIVATE cxx_std_17)
target_link_libraries(pjcproj PRIVATE SFML::Graphics)
