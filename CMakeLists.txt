cmake_minimum_required(VERSION 3.20)
project(VideoSplitter LANGUAGES CXX RC)
enable_testing()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_WIN32_EXECUTABLE ON)

add_executable(VideoSplitter WIN32
  src/main.cpp
  src/core.cpp
  src/core.h
  resources/app.rc
)
target_compile_definitions(VideoSplitter PRIVATE UNICODE _UNICODE NOMINMAX WIN32_LEAN_AND_MEAN)
if(MSVC)
  target_compile_options(VideoSplitter PRIVATE /W4 /permissive-)
else()
  target_compile_options(VideoSplitter PRIVATE -Wall -Wextra -Wpedantic)
  target_link_options(VideoSplitter PRIVATE -municode -static-libgcc -static-libstdc++)
endif()
target_link_libraries(VideoSplitter PRIVATE comctl32 shell32 shlwapi)
if(MSVC)
  set_property(TARGET VideoSplitter PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

add_executable(VideoSplitterCoreTests tests/core_tests.cpp src/core.cpp src/core.h)
target_compile_definitions(VideoSplitterCoreTests PRIVATE NOMINMAX)
if(NOT MSVC)
  target_link_options(VideoSplitterCoreTests PRIVATE -static-libgcc -static-libstdc++)
endif()
add_test(NAME VideoSplitterCoreTests COMMAND VideoSplitterCoreTests)
