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

# Тесты по умолчанию выключены, чтобы в дереве проекта был один таргет.
# Включаются отдельной сборкой:
#   cmake -S . -B build-tests -G Ninja -DDHPYP_BUILD_TESTS=ON
option(DHPYP_BUILD_TESTS "Build unit tests" OFF)

add_executable(DpHyp
    main.cpp
    nodeset.h
    hypergraph.h
    hypergraph.cpp
    query.h
    costmodel.h
    costmodel.cpp
    plan.h
    dphyp.h
    dphyp.cpp
    plan_print.h
    plan_print.cpp
    demo.h
    demo.cpp
    parser.h
    parser.cpp
)

if (DHPYP_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
