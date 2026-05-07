cmake_minimum_required(VERSION 3.20)

project(jet_live_example LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)

FetchContent_Declare(
  jet_live
  GIT_REPOSITORY https://github.com/ddovod/jet-live.git
  GIT_TAG master
)

set(JET_LIVE_BUILD_EXAMPLE OFF CACHE BOOL "" FORCE)
set(JET_LIVE_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(JET_LIVE_SHARED OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(jet_live)

add_executable(jet_live_example
  src/greeter.cpp
  src/main.cpp
)

target_compile_options(jet_live_example
  PRIVATE
  $<$<COMPILE_LANGUAGE:CXX>:-fno-rtti>
  $<$<COMPILE_LANGUAGE:CXX>:-fno-exceptions>
  $<$<COMPILE_LANGUAGE:CXX>:-Wall>
  $<$<COMPILE_LANGUAGE:CXX>:-Wextra>
  $<$<COMPILE_LANGUAGE:CXX>:-Wpedantic>
)

target_link_libraries(jet_live_example
  PRIVATE
  jet-live
)
