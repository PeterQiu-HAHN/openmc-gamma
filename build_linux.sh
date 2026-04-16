#!/bin/bash
# ============================================================
# OpenMC Gamma-Only Linux/WSL Build Script
# ============================================================

set -e

BUILD_DIR="build_gamma"
INSTALL_DIR="$HOME/.local"

echo "============================================================"
echo " OpenMC Gamma-Only - Linux/WSL Build"
echo "============================================================"

# ---- Install dependencies (Ubuntu/Debian) ----
if command -v apt-get &> /dev/null; then
    echo "[0/3] Installing dependencies..."
    sudo apt-get update -qq
    sudo apt-get install -y -qq g++ cmake libhdf5-dev 2>/dev/null || true
fi

# ---- Configure ----
echo ""
echo "[1/3] Configuring with CMake..."
cmake -B ${BUILD_DIR} \
  -DOPENMC_GAMMA_ONLY=ON \
  -DOPENMC_USE_OPENMP=ON \
  -DOPENMC_BUILD_TESTS=OFF \
  -DOPENMC_USE_DAGMC=OFF \
  -DOPENMC_USE_MPI=OFF \
  -DOPENMC_USE_LIBMESH=OFF \
  -DOPENMC_USE_UWUW=OFF \
  -DOPENMC_FORCE_VENDORED_LIBS=ON \
  -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_INSTALL_PREFIX=${INSTALL_DIR}

# ---- Build ----
echo ""
echo "[2/3] Building..."
cmake --build ${BUILD_DIR} -j$(nproc)

# ---- Install ----
echo ""
echo "[3/3] Installing..."
cmake --install ${BUILD_DIR}

echo ""
echo "============================================================"
echo " Build SUCCESS!"
echo " Installed to: ${INSTALL_DIR}"
echo "============================================================"
echo ""
echo " Next steps:"
echo " 1. Install Python package: cd openmc-gamma && pip install ."
echo " 2. Set: export OPENMC_CROSS_SECTIONS=/path/to/cross_sections.xml"
echo " 3. Run: openmc"
