# Собирается только при -DDHPYP_BUILD_TESTS=ON.
set(DHPYP_TEST_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/../hypergraph.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../costmodel.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../dphyp.cpp
)

foreach(name nodeset hypergraph costmodel plan dphyp)
    add_executable(test_${name} test_${name}.cpp ${DHPYP_TEST_SOURCES})
    target_include_directories(test_${name} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/..)
    add_test(NAME test_${name} COMMAND test_${name})
endforeach()
