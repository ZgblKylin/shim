cmake_minimum_required(VERSION 3.25)
project(ssh_wsl LANGUAGES C CXX)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_LIST_DIR} CACHE STRING "Output directory for runtime files")
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>" CACHE STRING "MSVC runtime library")
set(CMAKE_CXX_STANDARD ${CMAKE_CXX_STANDARD_LATEST} CACHE STRING "C++ standard")

include(CheckIPOSupported)
check_ipo_supported()
set(CMAKE_INTERPROCEDURAL_OPTIMIZATION ON)

add_executable(${PROJECT_NAME} ssh_wsl.cpp)

set(WSL_DISTRIBUTION "archlinux" CACHE STRING "WSL distribution name")
target_compile_definitions(${PROJECT_NAME} PRIVATE WSL_DISTRIBUTION=${WSL_DISTRIBUTION})

target_compile_options(${PROJECT_NAME} PRIVATE /utf-8)

target_compile_definitions(${PROJECT_NAME} PRIVATE
  NOMINMAX
  WIN32_LEAN_AND_MEAN
  UNICODE
  _UNICODE
  _WIN32_WINNT=0x0601  # Windows 7
)

find_package(Boost
  COMPONENTS
    asio
    filesystem
    process
    system
  CONFIG REQUIRED
)
target_link_libraries(${PROJECT_NAME} PRIVATE
  Boost::boost
  Boost::asio
  Boost::filesystem
  Boost::process
  Boost::system
)
