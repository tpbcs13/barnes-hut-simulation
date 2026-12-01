cmake_minimum_required(VERSION 3.18)
project(BarnesHutSim LANGUAGES CXX)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(PYBIND11_FINDPYTHON ON)
find_package(Python COMPONENTS Interpreter Development REQUIRED)

include(FetchContent)

FetchContent_Declare(
  pybind11
  GIT_REPOSITORY https://github.com/pybind/pybind11.git
  GIT_TAG v3.0.1
)

FetchContent_MakeAvailable(pybind11)

pybind11_add_module(barneshut
    src/bhnode.cpp
    src/bindings.cpp
    src/body.cpp
    src/sim.cpp
)

target_link_libraries(barneshut PRIVATE pybind11::module)

set_target_properties(barneshut PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/python
)