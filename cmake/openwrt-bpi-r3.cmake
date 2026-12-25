# Файл настройки кросс-компиляции для OpenWrt SDK.
# Целевая платформа: Banana Pi BPI-R3.
# OpenWrt 24.10.2 / MediaTek Filogic / ARM64 / musl.

set(OPENWRT_SDK
    "$ENV{HOME}/toolchains/openwrt/openwrt-sdk-24.10.2-mediatek-filogic_gcc-13.3.0_musl.Linux-x86_64"
)

set(OPENWRT_STAGING_DIR
    "${OPENWRT_SDK}/staging_dir"
)

set(OPENWRT_TOOLCHAIN_DIR
    "${OPENWRT_STAGING_DIR}/toolchain-aarch64_cortex-a53_gcc-13.3.0_musl"
)

set(OPENWRT_TARGET_STAGING_DIR
    "${OPENWRT_STAGING_DIR}/target-aarch64_cortex-a53_musl"
)

set(CMAKE_SYSTEM_NAME Linux)
set(CMAKE_SYSTEM_PROCESSOR aarch64)

set(CMAKE_CXX_COMPILER
    "${OPENWRT_TOOLCHAIN_DIR}/bin/aarch64-openwrt-linux-musl-g++"
)

set(CMAKE_CXX_COMPILER_TARGET aarch64-openwrt-linux-musl)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Обёртка компилятора OpenWrt уже содержит настройки toolchain.
# Не задавать CMAKE_SYSROOT без отдельной проверки SDK.

set(CMAKE_FIND_ROOT_PATH
    "${OPENWRT_TARGET_STAGING_DIR}/usr"
)

set(CMAKE_PREFIX_PATH
    "${OPENWRT_TARGET_STAGING_DIR}/usr"
)

set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)

set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

message(STATUS "OpenWrt SDK: ${OPENWRT_SDK}")
message(STATUS "Каталог toolchain: ${OPENWRT_TOOLCHAIN_DIR}")
message(STATUS "Каталог целевой среды: ${OPENWRT_TARGET_STAGING_DIR}")
