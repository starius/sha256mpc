cmake_minimum_required(VERSION 3.23)
project(sha256mpc LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(SHA256MPC_ENABLE_EXAMPLES "Build example binaries" ON)
option(SHA256MPC_ENABLE_TESTS "Build tests" ON)

add_library(sha256mpc STATIC
    src/api.cpp
)

target_include_directories(sha256mpc
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

target_compile_features(sha256mpc PUBLIC cxx_std_20)

# Example binary demonstrating setup round-tripping
if(SHA256MPC_ENABLE_EXAMPLES)
    add_executable(sha256mpc_setup_demo examples/setup_demo.cpp)
    target_link_libraries(sha256mpc_setup_demo PRIVATE sha256mpc)
endif()

# Minimal unit tests without external frameworks
if(SHA256MPC_ENABLE_TESTS)
    enable_testing()
    add_executable(sha256mpc_basic_test tests/basic_test.cpp)
    target_link_libraries(sha256mpc_basic_test PRIVATE sha256mpc)
    add_test(NAME sha256mpc_basic_test COMMAND sha256mpc_basic_test)
endif()

install(TARGETS sha256mpc EXPORT sha256mpcTargets)
install(DIRECTORY include/ DESTINATION include)
install(EXPORT sha256mpcTargets NAMESPACE sha256mpc:: DESTINATION lib/cmake/sha256mpc)
