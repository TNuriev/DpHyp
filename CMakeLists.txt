cmake_minimum_required(VERSION 3.20)

project(DpHyp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if (NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

if (CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra)
endif()

# Тесты по умолчанию выключены, чтобы в дереве проекта был один исполняемый файл.
# Включаются отдельной сборкой:
#   cmake -S . -B build-tests -G Ninja -DDHPYP_BUILD_TESTS=ON
option(DHPYP_BUILD_TESTS "Build unit tests" OFF)

add_library(dphyp_core STATIC
    src/hypergraph.cpp
    src/costmodel.cpp
    src/dphyp.cpp
    src/plan_print.cpp
    src/demo.cpp
    src/parser.cpp
)

target_sources(dphyp_core PRIVATE
    include/nodeset.h
    include/hypergraph.h
    include/query.h
    include/costmodel.h
    include/plan.h
    include/dphyp.h
    include/plan_print.h
    include/parser.h
    include/demo.h
)

target_include_directories(dphyp_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

add_executable(DpHyp src/main.cpp)
target_link_libraries(DpHyp PRIVATE dphyp_core)

if (DHPYP_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
