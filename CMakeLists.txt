cmake_minimum_required(VERSION 3.25)
project(shim LANGUAGES C CXX)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_LIST_DIR} CACHE STRING "Output directory for runtime files")
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>" CACHE STRING "MSVC runtime library")
set(CMAKE_CXX_STANDARD ${CMAKE_CXX_STANDARD_LATEST} CACHE STRING "C++ standard")

set(SHIM_NAME "ssh_wsl" CACHE STRING "Name of the shim executable")
set(SHIM_TARGET "C:\\\\Windows\\\\System32\\\\wsl.exe" CACHE STRING "Target executable for the shim")
set(SHIM_ARGS "-d;archlinux;ssh" CACHE STRING "Arguments to pass to the target executable")

include(CheckIPOSupported)
check_ipo_supported()
set(CMAKE_INTERPROCEDURAL_OPTIMIZATION ON)

set(SHIM_ARG_LIST "")
set(SHIM_ARGS_COUNT 0)
if(SHIM_ARGS)
  list(LENGTH SHIM_ARGS SHIM_ARGS_COUNT)
  foreach(arg IN LISTS SHIM_ARGS)
    list(APPEND SHIM_ARG_LIST "_T(\"${arg}\"),")
  endforeach()
  list(JOIN SHIM_ARG_LIST "\n  " SHIM_ARG_LIST)
endif()
configure_file(shim_config.h.in ${CMAKE_CURRENT_LIST_DIR}/shim_config.h)

add_executable(${PROJECT_NAME} shim.cpp)

set_target_properties(${PROJECT_NAME} PROPERTIES OUTPUT_NAME ${SHIM_NAME})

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
