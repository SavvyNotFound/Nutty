#!/usr/bin/env bash

set -e

# This script assumes that some things are set up in a specific way
# Such as MSVC compiler being in the folder that I have it in

PROJECT_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$PROJECT_ROOT"

BUILD_TYPE=${1:-Debug}

mkdir -p build-windows
cd build-windows

cmake .. \
    -DCMAKE_BUILD_TYPE="$BUILD_TYPE" \
    -DCMAKE_SYSTEM_NAME=Windows \
    -DCMAKE_SYSTEM_PROCESSOR=AMD64 \
    -DCMAKE_C_COMPILER="$HOME/opt/msvc/bin/x64/cl" \
    -DCMAKE_CXX_COMPILER="$HOME/opt/msvc/bin/x64/cl" \
    -DVulkan_INCLUDE_DIR="$HOME/.wine/drive_c/VulkanSDK/1.4.363.1/Include" \
    -DVulkan_LIBRARY="$HOME/.wine/drive_c/VulkanSDK/1.4.363.1/Lib/vulkan-1.lib"
