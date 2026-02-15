#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
AUR_DIR="${ROOT_DIR}/packaging/aur/notepad-plus-plus-linux-bin"
PKGBUILD_PATH="${AUR_DIR}/PKGBUILD"
SRCINFO_PATH="${AUR_DIR}/.SRCINFO"

if [[ $# -ne 3 ]]; then
  echo "usage: $0 <tag> <tarball_sha256> <license_sha256>" >&2
  exit 2
fi

TAG_RAW="$1"
TARBALL_SHA256="$2"
LICENSE_SHA256="$3"

if [[ -z "${TAG_RAW}" ]]; then
  echo "tag must not be empty" >&2
  exit 2
fi

VERSION="${TAG_RAW#v}"

if [[ ! "${VERSION}" =~ ^[0-9][0-9A-Za-z._-]*$ ]]; then
  echo "invalid version: ${VERSION}" >&2
  exit 2
fi

if [[ ! "${TARBALL_SHA256}" =~ ^[a-f0-9]{64}$ ]]; then
  echo "invalid tarball sha256: ${TARBALL_SHA256}" >&2
  exit 2
fi

if [[ ! "${LICENSE_SHA256}" =~ ^[a-f0-9]{64}$ ]]; then
  echo "invalid license sha256: ${LICENSE_SHA256}" >&2
  exit 2
fi

awk \
  -v pkgver="${VERSION}" \
  -v tar_sha="${TARBALL_SHA256}" \
  -v license_sha="${LICENSE_SHA256}" '
  BEGIN {
    in_sha_block = 0;
    sha_line_index = 0;
  }
  /^pkgver=/ {
    print "pkgver=" pkgver;
    next;
  }
  /^sha256sums=\(/ {
    in_sha_block = 1;
    sha_line_index = 0;
    print;
    next;
  }
  in_sha_block == 1 {
    if ($0 ~ /^\)/) {
      in_sha_block = 0;
      print;
      next;
    }

    sha_line_index += 1;
    if (sha_line_index == 1) {
      print "  '\''" tar_sha "'\''";
      next;
    }
    if (sha_line_index == 2) {
      print "  '\''" license_sha "'\''";
      next;
    }
    next;
  }
  { print; }
' "${PKGBUILD_PATH}" > "${PKGBUILD_PATH}.tmp"
mv "${PKGBUILD_PATH}.tmp" "${PKGBUILD_PATH}"

awk \
  -v pkgver="${VERSION}" \
  -v tar_sha="${TARBALL_SHA256}" \
  -v license_sha="${LICENSE_SHA256}" '
  BEGIN {
    source_index = 0;
    sha_index = 0;
  }
  $1 == "pkgver" && $2 == "=" {
    print "\tpkgver = " pkgver;
    next;
  }
  $1 == "source" && $2 == "=" {
    source_index += 1;
    if (source_index == 1) {
      print "\tsource = notepad-plus-plus-linux-v" pkgver "-x86_64.tar.xz::https://github.com/RossEngineering/notepad-plus-plus-linux/releases/download/v" pkgver "/notepad-plus-plus-linux-v" pkgver "-x86_64.tar.xz";
      next;
    }
    if (source_index == 2) {
      print "\tsource = LICENSE::https://raw.githubusercontent.com/RossEngineering/notepad-plus-plus-linux/v" pkgver "/LICENSE";
      next;
    }
  }
  $1 == "sha256sums" && $2 == "=" {
    sha_index += 1;
    if (sha_index == 1) {
      print "\tsha256sums = " tar_sha;
      next;
    }
    if (sha_index == 2) {
      print "\tsha256sums = " license_sha;
      next;
    }
  }
  { print; }
' "${SRCINFO_PATH}" > "${SRCINFO_PATH}.tmp"
mv "${SRCINFO_PATH}.tmp" "${SRCINFO_PATH}"

echo "Updated AUR metadata to v${VERSION}"
