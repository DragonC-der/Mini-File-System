
#!/bin/bash

set -e

# Navigate to the repository root
cd "$(dirname "$0")/.."

echo "=================================="
echo " Building Mini File System Web Demo"
echo "=================================="

# Activate Emscripten
if [ -f "$HOME/emsdk/emsdk_env.sh" ]; then
    source "$HOME/emsdk/emsdk_env.sh"
else
    echo "ERROR: Emscripten SDK not found at ~/emsdk"
    exit 1
fi

# Verify compiler
if ! command -v em++ >/dev/null 2>&1; then
    echo "ERROR: em++ is not available."
    exit 1
fi

echo ""
echo "Using compiler:"
em++ --version

# Create output directory
mkdir -p web-demo

echo ""
echo "Compiling C++ filesystem..."

em++ -std=c++17 -O2 \
    -Iinclude \
    web-demo/browser.cpp \
    src/disk.cpp \
    src/fs_core.cpp \
    src/fs_dir.cpp \
    src/fs_data.cpp \
    src/fs_ops.cpp \
    -o web-demo/minifs.js \
    -s WASM=1 \
    -s ALLOW_MEMORY_GROWTH=1 \
    -s EXPORTED_FUNCTIONS='["_init_fs","_run_command","_reset_fs","_get_current_path"]' \
    -s EXPORTED_RUNTIME_METHODS='["ccall"]'

echo ""
echo "=================================="
echo " BUILD SUCCESSFUL!"
echo "=================================="

echo ""
echo "Generated files:"
ls -lh web-demo/minifs.js web-demo/minifs.wasm

echo ""
echo "To launch the demo:"
echo "cd web-demo && python3 -m http.server 8000"