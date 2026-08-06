cmake_minimum_required(VERSION 4.0)
project(3d_engine)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


include(FetchContent)

set(SFML_BUILD_AUDIO OFF)
set(SFML_BUILD_NETWORK OFF)
set(SFML_BUILD_EXAMPLES OFF)
set(SFML_BUILD_DOC OFF)
set(SFML_INSTALL OFF)

FetchContent_Declare(
    SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 2.6.1
    GIT_SHALLOW ON
)

FetchContent_MakeAvailable(SFML)

add_executable(3d_engine main.cpp)
target_link_libraries(3d_engine PRIVATE sfml-graphics sfml-window sfml-system)

if(WIN32)
    add_custom_command(
        TARGET 3d_engine POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_RUNTIME_DLLS:3d_engine> $<TARGET_FILE_DIR:3d_engine>
        COMMAND_EXPAND_LISTS
    )
endif()