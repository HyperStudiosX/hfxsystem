
#!/usr/bin/env bash
set -Eeuo pipefail

# HFXSystem Debian package builder

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

VERSION="1.0.0"
ARCH="$(dpkg --print-architecture)"

BUILD_DIR="${ROOT_DIR}/build"
PKG_DIR="${ROOT_DIR}/pkgroot"
CONTROL_FILE="${ROOT_DIR}/packaging/control"
OUTPUT_FILE="${ROOT_DIR}/hfxsystem_${VERSION}_${ARCH}.deb"

echo "======================================"
echo "       HFXSystem Package Builder"
echo "======================================"
echo "Version: ${VERSION}"
echo "Architecture: ${ARCH}"
echo

# Check required tools
for cmd in cmake g++ dpkg-deb dpkg; do
    if ! command -v "$cmd" >/dev/null 2>&1; then
        echo "ERROR: Required command not found: $cmd"
        exit 1
    fi
done

# Check project files
if [[ ! -f "${ROOT_DIR}/CMakeLists.txt" ]]; then
    echo "ERROR: CMakeLists.txt not found."
    exit 1
fi

if [[ ! -f "${ROOT_DIR}/src/main.cpp" ]]; then
    echo "ERROR: src/main.cpp not found."
    exit 1
fi

if [[ ! -f "${CONTROL_FILE}" ]]; then
    echo "ERROR: packaging/control not found."
    exit 1
fi

if [[ ! -f "${ROOT_DIR}/packaging/hfxsystem.1" ]]; then
    echo "ERROR: packaging/hfxsystem.1 not found."
    exit 1
fi

# Clean previous generated files
rm -rf "$BUILD_DIR" "$PKG_DIR"
rm -f "$OUTPUT_FILE"

# Configure and compile
echo "[1/4] Configuring project..."

cmake -S "$ROOT_DIR" -B "$BUILD_DIR" \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_INSTALL_PREFIX=/usr

echo "[2/4] Compiling HFXSystem..."

cmake --build "$BUILD_DIR" --parallel

# Install into temporary package directory
echo "[3/4] Preparing package..."

DESTDIR="$PKG_DIR" cmake --install "$BUILD_DIR"

mkdir -p "${PKG_DIR}/DEBIAN"
chmod 0755 "${PKG_DIR}/DEBIAN"

# Generate valid Debian control metadata
sed \
    -e "s/^Version:.*/Version: ${VERSION}/" \
    -e "s/^Architecture:.*/Architecture: ${ARCH}/" \
    "$CONTROL_FILE" > "${PKG_DIR}/DEBIAN/control"

chmod 0644 "${PKG_DIR}/DEBIAN/control"

# Build Debian package
echo "[4/4] Building .deb package..."

dpkg-deb --root-owner-group --build "$PKG_DIR" "$OUTPUT_FILE"

echo
echo "======================================"
echo "       BUILD COMPLETED!"
echo "======================================"
echo "Package: ${OUTPUT_FILE}"
echo "Version: ${VERSION}"
echo "Architecture: ${ARCH}"
echo
echo "Install locally with:"
echo "sudo apt install ./${OUTPUT_FILE##*/}"
