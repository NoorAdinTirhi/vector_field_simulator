set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Needed so clangd can resolve include paths/flags per file.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE RelWithDebInfo CACHE STRING "Build type" FORCE)
endif()

option(FLG_BUILD_TESTS "Build the test suite" ON)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}")

find_package(OpenMP REQUIRED COMPONENTS CXX)
find_package(SDL3 CONFIG REQUIRED)
find_package(SDL3_ttf CONFIG REQUIRED)

file(GLOB_RECURSE FLG_SOURCES CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/src/*.cpp")
file(GLOB_RECURSE FLG_HEADERS CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/include/*.hpp")
set(FLG_PUBLIC_HEADERS
    "${CMAKE_SOURCE_DIR}/include/definitions.hpp"
)
list(REMOVE_ITEM FLG_HEADERS ${FLG_PUBLIC_HEADERS})

add_executable(${PROJECT_NAME}
    "${CMAKE_SOURCE_DIR}/main.cpp"
    ${FLG_SOURCES}
    ${FLG_PUBLIC_HEADERS}
    ${FLG_HEADERS}
)

target_link_libraries(${PROJECT_NAME} PRIVATE SDL3::SDL3 SDL3_ttf::SDL3_ttf OpenMP::OpenMP_CXX)

target_include_directories(${PROJECT_NAME} PRIVATE
    "${CMAKE_SOURCE_DIR}"
    "${CMAKE_SOURCE_DIR}/include"
)

target_compile_options(${PROJECT_NAME} PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall -Wextra -Wpedantic>
    $<$<CXX_COMPILER_ID:MSVC>:/W4>
)

if(EXISTS "${CMAKE_SOURCE_DIR}/extern/CMakeLists.txt")
    add_subdirectory("${CMAKE_SOURCE_DIR}/extern" "${CMAKE_BINARY_DIR}/extern")
endif()

if(FLG_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/tests/CMakeLists.txt")
    enable_testing()
    add_subdirectory("${CMAKE_SOURCE_DIR}/tests" "${CMAKE_BINARY_DIR}/tests")
endif()
