#!/usr/bin/env bash
# Builds the optional standalone Skia plugin (`dist/libarca_skia.{dylib,so}`)
# against prebuilt `JetBrains/skia-pack` static archives (zero local gn/ninja needed).
#
# Usage:
#   ./skia-backend/build.sh
#   SKIA_DIR=/path/to/skia ./skia-backend/build.sh
set -euo pipefail

SKIA_TAG="${SKIA_TAG:-m144-e2e6623374-4}"
SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
DIST_DIR="${SCRIPT_DIR}/dist"
CACHE_DIR="${SCRIPT_DIR}/.skia-cache"
mkdir -p "${DIST_DIR}" "${CACHE_DIR}"

OS="$(uname -s)"
ARCH="$(uname -m)"

case "${OS}:${ARCH}" in
  Darwin:arm64)
    ASSET="Skia-${SKIA_TAG}-macos-Release-arm64.zip"
    OUT_LIB="libarca_skia.dylib"
    ;;
  Darwin:x86_64)
    ASSET="Skia-${SKIA_TAG}-macos-Release-x64.zip"
    OUT_LIB="libarca_skia.dylib"
    ;;
  Linux:x86_64)
    ASSET="Skia-${SKIA_TAG}-linux-Release-x64.zip"
    OUT_LIB="libarca_skia.so"
    ;;
  Linux:aarch64|Linux:arm64)
    ASSET="Skia-${SKIA_TAG}-linux-Release-arm64.zip"
    OUT_LIB="libarca_skia.so"
    ;;
  *)
    echo "[skia-backend] Unsupported host: ${OS}/${ARCH}" >&2
    exit 1
    ;;
esac

if [[ -z "${SKIA_DIR:-}" ]]; then
  SKIA_DIR="${CACHE_DIR}/${SKIA_TAG}-${OS}-${ARCH}"
  if [[ ! -d "${SKIA_DIR}/include" ]]; then
    URL="https://github.com/JetBrains/skia-pack/releases/download/${SKIA_TAG}/${ASSET}"
    ZIP="${CACHE_DIR}/${ASSET}"
    echo "[skia-backend] Downloading ${URL}"
    curl -fSL --retry 3 -o "${ZIP}" "${URL}"
    rm -rf "${SKIA_DIR}"
    mkdir -p "${SKIA_DIR}"
    unzip -q -o "${ZIP}" -d "${SKIA_DIR}"
    rm -f "${ZIP}"
  fi
fi

# Locate libskia.a (skia-pack layout: out/Release-<os>-<arch>/libskia.a)
LIBSKIA="$(find "${SKIA_DIR}" -maxdepth 4 -name 'libskia.a' | head -n 1 || true)"
if [[ -z "${LIBSKIA}" ]]; then
  echo "[skia-backend] Could not find libskia.a under ${SKIA_DIR}" >&2
  exit 1
fi
LIBDIR="$(dirname "${LIBSKIA}")"

# Collect optional companion static libs if bundled
EXTRA_LIBS=()
for lib in libskparagraph.a libskshaper.a libskunicode_core.a libskunicode_icu.a libharfbuzz.a; do
  if [[ -f "${LIBDIR}/${lib}" ]]; then
    EXTRA_LIBS+=("${LIBDIR}/${lib}")
  fi
done

CXX="${CXX:-clang++}"
if [[ "${OS}" == "Darwin" ]]; then
  echo "[skia-backend] Compiling ${DIST_DIR}/${OUT_LIB} (CPU + Ganesh Metal)..."
  "${CXX}" -std=c++17 -O3 -fPIC -shared -fobjc-arc \
    -DSK_GANESH -DSK_METAL -DSK_ENABLE_PARAGRAPH \
    -I"${SKIA_DIR}" \
    -I"${SCRIPT_DIR}/.." \
    -x objective-c++ "${SCRIPT_DIR}/arca_skia_shim.cpp" -x none \
    "${EXTRA_LIBS[@]}" "${LIBSKIA}" \
    -framework Metal -framework Foundation -framework CoreGraphics \
    -framework CoreText -framework CoreFoundation -framework QuartzCore -framework ApplicationServices \
    -install_name "@rpath/${OUT_LIB}" \
    -o "${DIST_DIR}/${OUT_LIB}"
else
  echo "[skia-backend] Compiling ${DIST_DIR}/${OUT_LIB} (CPU + Ganesh EGL/GLESv3)..."
  "${CXX}" -std=c++17 -O3 -fPIC -shared \
    -DSK_GANESH -DSK_GL -DSK_ENABLE_PARAGRAPH \
    -I"${SKIA_DIR}" \
    -I"${SCRIPT_DIR}/.." \
    -x c++ "${SCRIPT_DIR}/arca_skia_shim.cpp" -x none \
    -Wl,--start-group "${EXTRA_LIBS[@]}" "${LIBSKIA}" -Wl,--end-group \
    -lfontconfig -lfreetype -lEGL -lGLESv2 -lpthread -ldl -lm \
    -Wl,-rpath,'$ORIGIN' \
    -o "${DIST_DIR}/${OUT_LIB}"
fi

ls -lh "${DIST_DIR}/${OUT_LIB}"
echo "[skia-backend] Done! Run with:"
echo "  ARCAMOTION_SKIA_LIB=${DIST_DIR}/${OUT_LIB} ./build/arcamotion doctor"
