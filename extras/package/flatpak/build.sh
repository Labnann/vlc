#!/bin/bash

set -e

## TODO: Add more usability args
for arg in "$@"; do
  if [ "$arg" = "-f" ]; then
    FORCE_CLEAN="--force-clean"
    break
  fi
done


THIS_SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
export VLC_SRC="$(realpath "$THIS_SCRIPT_DIR/../../../")"

VLC_BRANCH="${1:-$(git branch --show-current)}"
export BRANCH_NAME="$VLC_BRANCH"

echo VLC SRC at $(realpath $VLC_SRC)
echo BRANCH: $VLC_BRANCH


# Run Flatpak build
#flatpak-builder --user --install-deps-from=flathub --install "$VLC_SRC/flatpak-build-dir" "$VLC_SRC/extras/package/flatpak/vlc-flatpak.yaml"

BUILD_DIR=$VLC_SRC/flatpak-build
mkdir -p $BUILD_DIR/build $BUILD_DIR/contrib


echo TESTING > $BUILD_DIR/contrib/testing
envsubst < "$VLC_SRC/extras/package/flatpak/vlc-flatpak.yaml.in" > "$VLC_SRC/extras/package/flatpak/vlc-flatpak.yaml"


date > $THIS_SCRIPT_DIR/timestamp

flatpak-builder --user \
  --state-dir="$BUILD_DIR/flatpak-state-dir" \
  --keep-build-dirs \
  --install-deps-from=flathub \
  --install \
  $FORCE_CLEAN \
  "$BUILD_DIR/flatpak-build-dir" \
  "$VLC_SRC/extras/package/flatpak/vlc-flatpak.yaml"

#flatpak-builder --build-shell=hello $VLC_SRC/flatpak-build-dir $VLC_SRC/extras/package/flatpak/vlc-flatpak.yaml
#flatpak-builder --user --install build-dir extras/package/flatpak/vlc-flatpak.yaml

