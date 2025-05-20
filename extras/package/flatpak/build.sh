#!/bin/bash

set -e

THIS_SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
VLC_SRC="$(realpath "$THIS_SCRIPT_DIR/../../../")"

VLC_BRANCH="${1:-$(git branch --show-current)}"

export VLC_PATH="$VLC_SRC"
export BRANCH_NAME="$VLC_BRANCH"

echo VLC SRC at $(realpath $VLC_SRC)
echo BRANCH: $VLC_BRANCH

envsubst < "$VLC_SRC/extras/package/flatpak/vlc-flatpak.yaml.in" > "$VLC_SRC/extras/package/flatpak/vlc-flatpak.yaml"

# Run Flatpak build
flatpak-builder --user --install-deps-from=flathub --install "$VLC_SRC/flatpak-build-dir" "$VLC_SRC/extras/package/flatpak/vlc-flatpak.yaml"

#flatpak-builder --build-shell=hello $VLC_SRC/flatpak-build-dir $VLC_SRC/extras/package/flatpak/vlc-flatpak.yaml
#flatpak-builder --user --install build-dir extras/package/flatpak/vlc-flatpak.yaml

