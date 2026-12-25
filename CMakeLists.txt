cmake_minimum_required(VERSION 3.20)

project(chzdr_bridge
    VERSION 0.2.1
    DESCRIPTION "CHZDR-BRIDGE — сетевой шлюз для OpenWrt"
    LANGUAGES CXX
)

add_executable(chzdr-bridge
    src/main.cpp
    src/device_identity.cpp
)

target_compile_features(chzdr-bridge PRIVATE cxx_std_17)

set_target_properties(chzdr-bridge PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)

target_compile_options(chzdr-bridge PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

option(CHZDR_BUILD_TESTS "Собирать модульные тесты" OFF)
if(CHZDR_BUILD_TESTS)
    enable_testing()
    add_executable(device-identity-test
        tests/device_identity_test.cpp
        src/device_identity.cpp
    )
    target_include_directories(device-identity-test PRIVATE src)
    target_compile_features(device-identity-test PRIVATE cxx_std_17)
    set_target_properties(device-identity-test PROPERTIES
        CXX_STANDARD 17
        CXX_STANDARD_REQUIRED ON
        CXX_EXTENSIONS OFF
    )
    target_compile_options(device-identity-test PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )
    add_test(NAME device-identity COMMAND device-identity-test)
endif()

install(TARGETS chzdr-bridge
    RUNTIME DESTINATION bin
)
