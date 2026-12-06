cmake_minimum_required(VERSION 3.10)
include(FetchContent)
project(terrain)

set(CMAKE_CXX_STANDARD 17)

FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 6.2
)

FetchContent_MakeAvailable(
    raylib
)

file(GLOB_RECURSE FILES src/**.cpp)

add_executable(${PROJECT_NAME} ${FILES})
target_include_directories(${PROJECT_NAME} PUBLIC src/vendor)

target_link_libraries(${PROJECT_NAME} raylib)

# Replace assets directory on every build of ${PROJECT_NAME}
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E rm -rf "$<TARGET_FILE_DIR:${PROJECT_NAME}>/assets"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_SOURCE_DIR}/assets"
            "$<TARGET_FILE_DIR:${PROJECT_NAME}>/assets"
    COMMENT "Replacing assets in $<TARGET_FILE_DIR:${PROJECT_NAME}>/assets"
)