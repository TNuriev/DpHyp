# Собирается только при -DDHPYP_BUILD_TESTS=ON.
foreach(name nodeset hypergraph costmodel plan dphyp plan_print demo parser)
    add_executable(test_${name} test_${name}.cpp)
    target_link_libraries(test_${name} PRIVATE dphyp_core)
    add_test(NAME test_${name} COMMAND test_${name})
endforeach()
