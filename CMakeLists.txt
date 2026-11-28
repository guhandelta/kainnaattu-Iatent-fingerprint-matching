cmake_minimum_required(VERSION 3.16)
project(kainnaattu_latent_matcher VERSION 0.1.0 LANGUAGES CXX)

option(KAINNAATTU_BUILD_TESTS "Build the C++ unit tests" ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(latent_matcher_core INTERFACE)
target_include_directories(latent_matcher_core INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/core/include
)

if(KAINNAATTU_BUILD_TESTS)
    enable_testing()
    add_executable(latent_matcher_core_tests
        core/tests/types_tests.cpp
    )
    target_link_libraries(latent_matcher_core_tests PRIVATE latent_matcher_core)
    add_test(NAME latent_matcher_core_tests COMMAND latent_matcher_core_tests)

    add_executable(latent_matcher_synthetic_fixture_tests
        core/tests/synthetic_fixtures_tests.cpp
    )
    target_link_libraries(latent_matcher_synthetic_fixture_tests PRIVATE latent_matcher_core)
    add_test(NAME latent_matcher_synthetic_fixture_tests
        COMMAND latent_matcher_synthetic_fixture_tests
    )
endif()
