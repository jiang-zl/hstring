cmake_minimum_required(VERSION 3.16)

project(hstring LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(hstring_lib
    hstring.cc
)

target_include_directories(hstring_lib
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/utils
)

target_compile_features(hstring_lib
    PUBLIC
        cxx_std_17
)

add_executable(test_hstring
    tests/test_hstring.cpp
)

target_link_libraries(test_hstring
    PRIVATE
        hstring_lib
)

if (MSVC)
    target_compile_options(hstring_lib PRIVATE /W4)
    target_compile_options(test_hstring PRIVATE /W4)
else()
    target_compile_options(hstring_lib PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(test_hstring PRIVATE -Wall -Wextra -Wpedantic)
endif()