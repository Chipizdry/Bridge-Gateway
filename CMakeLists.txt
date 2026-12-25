cmake_minimum_required(VERSION 3.20)

project(chzdr_bridge
    VERSION 0.2.0
    DESCRIPTION "CHZDR-BRIDGE — сетевой шлюз для OpenWrt"
    LANGUAGES CXX
)

add_executable(chzdr-bridge
    src/main.cpp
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

install(TARGETS chzdr-bridge
    RUNTIME DESTINATION bin
)
