#!/usr/bin/env bash

# CORRUPT_01
# Automated SDK dependency build
# REV_00

set -euo pipefail

PROJECT_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

LIBDAISY_DIR="${PROJECT_ROOT}/lib/libDaisy"
DAISYSP_DIR="${PROJECT_ROOT}/lib/DaisySP"

LIBDAISY_REV="08087203debc646d3710ec8caa35bac6cf20ab5e"
DAISYSP_REV="599511b740f8f3a9b8db72a0642aa45b8a23c3a3"

LOG_DIR="${PROJECT_ROOT}/build/logs"
JOBS="${JOBS:-$(nproc)}"
CLEAN_BUILD=0

RED='\033[0;31m'
GREEN='\033[0;32m'
RESET='\033[0m'

info() {
    printf '[*] %s\n' "$*"
}

success() {
    printf "${GREEN}[+] %s${RESET}\n" "$*"
}

fail() {
    printf "${RED}[!] %s${RESET}\n" "$*" >&2
    exit 1
}

case "${1:-}" in
    --clean)
        CLEAN_BUILD=1
        ;;
    --help|-h)
        echo "Usage: $0 [--clean]"
        echo
        echo "  --clean    Remove existing SDK build artifacts"
        echo "  JOBS=N     Override parallel build job count"
        exit 0
        ;;
    "")
        ;;
    *)
        fail "Unknown argument: $1"
        ;;
esac

echo
echo "========================================"
echo " CORRUPT_01 // SDK BUILD SYSTEM"
echo " REV_00"
echo "========================================"
echo

info "Project root: ${PROJECT_ROOT}"
info "Parallel jobs: ${JOBS}"

# Verify required tools

info "Checking build tools"

for tool in \
    git \
    make \
    arm-none-eabi-gcc \
    arm-none-eabi-g++ \
    arm-none-eabi-ar \
    arm-none-eabi-objcopy
do
    command -v "${tool}" >/dev/null 2>&1 \
        || fail "Missing required tool: ${tool}"
done

success "Required build tools available"

# Initialize dependencies

info "Initializing Git submodules"

git -C "${PROJECT_ROOT}" submodule update --init --recursive

# Verify pinned revisions

info "Verifying dependency revisions"

ACTUAL_LIBDAISY_REV="$(git -C "${LIBDAISY_DIR}" rev-parse HEAD)"
ACTUAL_DAISYSP_REV="$(git -C "${DAISYSP_DIR}" rev-parse HEAD)"

[[ "${ACTUAL_LIBDAISY_REV}" == "${LIBDAISY_REV}" ]] \
    || fail "Unexpected libDaisy revision"

[[ "${ACTUAL_DAISYSP_REV}" == "${DAISYSP_REV}" ]] \
    || fail "Unexpected DaisySP revision"

success "libDaisy revision verified"
success "DaisySP revision verified"

mkdir -p "${LOG_DIR}"

# Optional clean build

if [[ "${CLEAN_BUILD}" -eq 1 ]]; then
    info "Cleaning existing dependency artifacts"

    make -C "${LIBDAISY_DIR}" clean
    make -C "${DAISYSP_DIR}" clean

    success "Clean operation complete"
fi

# Build libDaisy

info "Compiling libDaisy"

if make -C "${LIBDAISY_DIR}" -j"${JOBS}" \
    > "${LOG_DIR}/libdaisy.log" 2>&1
then
    success "libDaisy build completed"
else
    tail -n 40 "${LOG_DIR}/libdaisy.log"
    fail "libDaisy compilation failed"
fi

# Build DaisySP
#
# GCC 16 compatibility workaround:
# Preserve -Werror for other warning categories.
# See docs/KNOWN_ISSUES.md, BUILD-002.

info "Compiling DaisySP"

if make -C "${DAISYSP_DIR}" -j"${JOBS}" \
    OPT="-O3 -Wno-error=unused-but-set-variable" \
    > "${LOG_DIR}/daisysp.log" 2>&1
then
    success "DaisySP build completed"
else
    tail -n 40 "${LOG_DIR}/daisysp.log"
    fail "DaisySP compilation failed"
fi

# Verify artifacts

info "Verifying static libraries"

ARTIFACTS=(
    "${LIBDAISY_DIR}/build/libdaisy.a"
    "${DAISYSP_DIR}/build/libdaisysp.a"
    "${DAISYSP_DIR}/DaisySP-LGPL/build/libdaisysp-lgpl.a"
)

for artifact in "${ARTIFACTS[@]}"; do
    [[ -s "${artifact}" ]] \
        || fail "Missing or empty artifact: ${artifact}"

    arm-none-eabi-ar t "${artifact}" >/dev/null \
        || fail "Invalid archive: ${artifact}"

    success "$(basename "${artifact}") verified"
done

echo
echo "=== BUILD ARTIFACTS ==="
ls -lh "${ARTIFACTS[@]}"

echo
echo "=== BUILD LOGS ==="
echo "${LOG_DIR}/libdaisy.log"
echo "${LOG_DIR}/daisysp.log"

echo
echo "========================================"
success "CORRUPT_01 SDK BUILD COMPLETE"
echo "========================================"
